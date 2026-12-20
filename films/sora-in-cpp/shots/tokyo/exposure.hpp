#pragma once
#include "lens.hpp"
#include <optional>

// Integrate a finite exposure. Project visible scenery and articulated surfaces
// with poses at the opening and closing of the same shutter. Neither neighbouring
// images nor a reusable frame cache are involved.
struct Exposure {
    Film& f;
    vector<V> plate;
    vector<float> density;
    explicit Exposure(Film& f):f(f),plate(f.w*f.h),density(f.w*f.h){}
    static float interval(const Performance& p){
        return p.close?.218f+.207f*g((p.t-51.97f)*3.69f)+.049f*g((p.t-52.53f)*6.1f):.22f;
    }
    static V linear(V q){return q*q;}
    static V expose(V q){return {sqrtf(pos(q.x)),sqrtf(pos(q.y)),sqrtf(pos(q.z))};}
    void begin(const Performance& p,const District& l,vector<V>& work,float len){
        Performance pa(p.frame-len),pb(p.frame+len);
        District a(pa),b(pb);
        WetRoad r1(f,f,a,pa),r2(f,f,b,pb);
        float slip=r2.shift-r1.shift;
        float ddepth=(r2.drift-r1.drift)/950;
        // Farmost direction, near shop corners and downstream posts describe
        // the changing angle of the arcaded street, including the camera tilt.
        for(int i=0;i<f.w;i++){
            float x=(i+.5f)/f.s;
            float dx,dy,dolly;
            if(p.close){
                float q=clamp01((x-l.banner)/(l.exit-l.banner));
                dx=mix(b.banner-a.banner,b.exit-a.exit,q);
                dy=mix(b.bottom-a.bottom,b.sky-a.sky,q);
                dolly=(b.crossline-a.crossline)-(b.sky-a.sky);
            }else{
                float west=smooth(l.lane,l.corner,x);
                float east=smooth(l.corner,l.other,x);
                float bay=smooth(l.other,l.banner,x);
                dx=mix(mix(mix(b.lane-a.lane,b.corner-a.corner,west),b.other-a.other,east),b.banner-a.banner,bay);
                dy=b.sky-a.sky;
                dolly=(b.k-a.k)*150;
            }
            for(int j=0;j<f.h;j++){
                int k=j*f.w+i;
                float horizon=(j+.5f)/f.s-l.sky;
                float row=clamp01(horizon*.005f);
                float v=mix(dy,b.sky-a.sky,smooth(-110,6,horizon))+dolly*row;
                float u=dx;
                if(!p.close&&f.label[k]==Part::water){
                    float distance=horizon/1.11f;
                    float du=slip*distance-(x-480)*distance*ddepth;
                    float dv=-horizon*distance*ddepth+(b.sky-a.sky);
                    float footprint=smooth(41,119,horizon);
                    u=mix(u,du,footprint);v=mix(v,dv,footprint);
                }
                u*=f.s;v*=f.s;
                if(u*u+v*v<.48f){work[k]=f.rgb[k];continue;}
                V energy=linear(f.rgb[k]);
                for(float t:{-.376f,-.184f,.184f,.376f})energy+=linear(f.sample(i+t*u,j+t*v));
                work[k]=expose(energy*.2f);
            }
        }
        f.rgb.swap(work);
        plate=f.rgb;
    }
    struct Actor {
        const Performance& p;
        Camera portrait;
        Wardrobe::Step leg[2];
        Wardrobe::Elbow arm[2];
        Mat bag;V grip;
        Actor(Draw& d,const Performance& s):p(s),portrait(s.portraitOptic()){
            Wardrobe figure(d,s);
            for(int i=0;i<2;i++){
                leg[i]=figure.footprints(i*2-1);
                arm[i]=figure.armPose(i*2-1);
            }
            if(!p.close){
                Satchel satchel(d,figure.light,p,figure.handPose(-1,arm[0]));
                bag=satchel.box;grip=satchel.grip;
            }
        }
        V unproject(int x,int y,float inv,float scale,Part part) const{
            auto& c=(part==Part::head||part==Part::hair)?portrait:p.cam;
            return c.eye+V(((x+.5f)/scale-c.sx)/c.lens,(c.sy-(y+.5f)/scale)/c.lens,-1)*(1000.f/inv);
        }
        V motion(const Actor& a,const Actor& b,V world,Part part,const Drape* fabric)const{
            if(part==Part::bag){
                float lock=smooth(grip.y-21,bag.o.y,world.y);
                V panel=bag.local(world-bag.o);
                V qa=mix(world+a.grip-grip,a.bag(panel),lock);
                V qb=mix(world+b.grip-grip,b.bag(panel),lock);
                return b.p.cam.project(qb)-a.p.cam.project(qa);
            }
            float face=(part==Part::head||part==Part::hair)?smooth(-159,-76,world.y):0.f;
            if(part==Part::hair)face=smooth(-289,-81,world.y);
            V near;
            if(face>0){
                V local=p.head.local(world-p.head.o);
                near=b.portrait.project(b.p.head(local))-a.portrait.project(a.p.head(local));
                if(face>.999f)return near;
            }
            V local=p.torso.local(world-p.torso.o);
            V qa=a.p.torso(local),qb=b.p.torso(local);
            float shoulder=smooth(125,223,abs(local.x))*smooth(-217,-376,local.y);
            if(shoulder>0&&part==Part::body){
                int k=local.x>0;
                auto center=[&](const Actor& t){
                    auto& r=t.arm[k];
                    float u=smooth(-222,-509,local.y),v=smooth(-509,-752,local.y);
                    return mix(mix(r.start,r.mid,u),r.end,v);
                };
                V current=center(*this);
                qa=mix(qa,world+center(a)-current,shoulder);
                qb=mix(qb,world+center(b)-current,shoulder);
            }
            if(part==Part::hair){
                float angle=local.x*.035f;
                auto bend=[&](const Performance& e){
                    return .18f*e.turnRate+5.64f*sinf(3.59f*e.t+angle+world.y*.061f);
                };
                qa.x+=bend(a.p)-bend(p);qb.x+=bend(b.p)-bend(p);
            }
            if((part==Part::coat||part==Part::satin)&&fabric){
                bool coat=part==Part::coat;
                float phi=atan2f(local.x,local.z+22);
                float u=coat?clamp01((abs(phi)-.58f)/(PI-.58f)):fract(phi/TAU);
                float v=clamp01((-local.y-547)/(coat?726.f:689.f));
                auto& sheet=coat?(phi<0?fabric->left:fabric->right):fabric->satin;
                V displacement=sheet.at(u,v,true)*((b.p.t-a.p.t)*.5f);
                V speed=p.torso.dir(V(displacement.z+.36f*displacement.x*sinf(phi),
                                             displacement.y,displacement.x*cosf(phi)));
                qa-=speed;qb+=speed;
            }
            if(!p.close&&part==Part::leg){
                auto nearest=[&](int k){
                    auto& r=leg[k];
                    V d=r.ankle-r.knee;
                    V q=world-r.knee-d*clamp01(dot(world-r.knee,d)/dot(d,d));
                    return dot(q,q);
                };
                int k=nearest(1)<nearest(0);
                auto& r=leg[k];
                float u=smooth(-930,-1310,world.y);
                float v=clamp01((world.y-r.knee.y)/(r.ankle.y-r.knee.y));
                float w=smooth(71,-24,world.y-r.ankle.y);
                auto boot=[&](const Actor& t){
                    auto& e=t.leg[k];
                    V ankle=e.ankle-r.ankle;
                    V knee=e.knee-r.knee;
                    return mix(world+mix(knee,ankle,v),e.foot(r.foot.local(world-r.ankle)),w);
                };
                qa=mix(qa,boot(a),u);
                qb=mix(qb,boot(b),u);
            }
            return mix(b.p.cam.project(qb)-a.p.cam.project(qa),near,face);
        }
    };
    void develop(const Performance& p,vector<V>& work,float len){
        Draw d(f,p.cam);
        const Performance start(p.frame-len),end(p.frame+len);
        Actor a(d,start),center(d,p),b(d,end);
        std::optional<Drape> fabric;
        if(!p.close)fabric.emplace(p.t);
        fill(work.begin(),work.end(),V());
        fill(density.begin(),density.end(),0.f);
        auto exposePixel=[&](int k,V c,float w){work[k]+=c*w;density[k]+=w;};
        for(int j=0;j<f.h;j++)for(int i=0;i<f.w;i++){
            int k=j*f.w+i;
            float z=f.z[k];
            if(z<=0)continue;
            Part part=f.label[k];
            V world=center.unproject(i,j,z,f.s,part);
            V dv=center.motion(a,b,world,part,fabric?&*fabric:nullptr)*f.s;
            V c=linear(f.rgb[k]);
            float m=max(abs(dv.x),abs(dv.y));
            if(m<.35f){exposePixel(k,c,1.f);continue;}
            int n=clamp(int(ceilf(m*1.21f)),3,29);
            float inv=1.f/n;
            for(int s=0;s<n;s++){
                float phase=(s+.5f)*inv-.5f;
                float x=i+dv.x*phase,y=j+dv.y*phase;
                if(x<0||x>=f.w-1||y<0||y>=f.h-1)continue;
                int a=int(x),b=int(y),idx=b*f.w+a;
                float u=x-a,v=y-b;
                float w=inv*(1-v),q=inv*v;
                exposePixel(idx,c,w*(1-u));exposePixel(idx+1,c,w*u);
                exposePixel(idx+f.w,c,q*(1-u));exposePixel(idx+f.w+1,c,q*u);
            }
        }
        for(int k=0;k<(int)f.rgb.size();k++){
            float m=density[k];if(m<.0001f)continue;
            V back=f.z[k]>0?plate[k]:f.rgb[k];
            int y=k/f.w,x=k-y*f.w;
            bool edgeOfSensor=(x<24||x>=f.w-24||y<24||y>=f.h-24);
            bool interior=f.z[k]>0&&(edgeOfSensor||
                (f.z[k-4]>0&&f.z[k+4]>0&&f.z[k-4*f.w]>0&&f.z[k+4*f.w]>0));
            if(m>=1||interior)f.rgb[k]=expose(work[k]/m);
            else f.rgb[k]=expose(work[k]+linear(back)*(1-m));
        }
    }
};
