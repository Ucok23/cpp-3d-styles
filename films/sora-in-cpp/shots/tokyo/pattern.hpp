#pragma once
#include "material.hpp"
// Pattern pieces on the moving thorax, in millimetres. Local x increases
// away from the sternum on both halves of the coat. Weight from the right
// shoulder draws its facing down, while the other shoulder carries the strap.
struct RiderPattern {
    Draw& d;
    const Performance& s;
    const WardrobeLight& light;
    Mat B;
    float side,heavy,turned,fit,open,tilt,pull;
    V inside[5],outside[5],snap,under;
    V shoulderLag{},hemLag{};
    // The two corners of a facing are fastened to different parts of the
    // leather. The shoulder reacts first, then the heavier bottom corner.
    // Integrate a short history to make the response reproducible on seeks.
    void relax(){
        if(!s.close||open<.0001f)return;
        V point[2]={V(side*103,-196,117),V(side*137,-276,141)};
        V x[2]{},v[2]{};
        constexpr float dt=1.f/120;
        constexpr int steps=94;
        for(int k=0;k<=steps;k++){
            Performance history(s.frame-.25f*(steps-k));
            const Mat& body=history.torso;
            V upper{};
            for(int j=0;j<2;j++){
                float spring=j?17.1f:27.6f;
                float ratio=j?.57f:.79f;
                V target=body(point[j]);
                target.y+=history.weight*(j?2.7f:1.4f);
                target.z+=side*history.turnRate*(j?.0161f:.0081f);
                if(!k)x[j]=target;
                V force=(target-x[j]+upper*.26f)*sq(spring)-v[j]*(2*ratio*spring);
                v[j]+=force*dt;
                x[j]+=dt*v[j];
                upper=x[j]-target;
            }
        }
        auto relative=[&](int j){
            V p=B.local(x[j]-B.o)-point[j];
            p*=open/(1.f+.116f*length(p));
            return V(side*p.x,p.y,p.z);
        };
        shoulderLag=relative(0);
        hemLag=relative(1);
    }
    RiderPattern(Draw& draw,const Performance& pose,const WardrobeLight& lighting,float sign):
        d(draw),s(pose),light(lighting),B(pose.torso),side(sign){
        heavy=.5f+.5f*side;
        turned=smooth(1596,1652,s.frame);
        fit=smooth(1542,1589,s.frame)*smooth(1679,1653,s.frame);
        open=smooth(1516,1568,s.frame)*smooth(1692,1661,s.frame);
        tilt=.21f*s.weight+.41f*sinf(3.17f*s.t+1.13f*side)+.61f*sinf(.87f*s.phase+.15f*side);
        pull=side*tilt*1.41f-.027f*s.turnRate;
        relax();
        tilt+=.19f*shoulderLag.y-.081f*hemLag.x;
        pull+=.17f*hemLag.y;
        if(side<0){
            inside[0]={44.f+7*turned,-114,43};
            inside[1]={38.f+3*turned,-173+3*turned,114};
            inside[2]={37.f,-212+6*turned,145};
            inside[3]={39.f,-266+11*turned,159};
            inside[4]={46.f,-357+18*turned,167};
            outside[0]={53.f+7*turned,-123,18};
            outside[1]={110.f+4*turned,-203+4*turned,119};
            outside[2]={69.f,-213+4*turned,150};
            outside[3]={155.f+2*turned,-263+4*turned,137};
            outside[4]={128.f+2*turned,-357+18*turned,145};
            snap={136+turned,-264+4*turned,147};
            under={107+3*turned,-222+4*turned,120};
        }else{
            inside[0]={46-8*turned,-129+2*turned,46};
            inside[1]={40-7*turned,-174+7*turned,109};
            inside[2]={36-7*turned,-214+3*turned,143};
            inside[3]={19-10*turned,-293+8*turned,155};
            inside[4]={6-9*turned,-368+19*turned,173};
            outside[0]={61-2*turned,-137+3*turned,21};
            outside[1]={118.f-2*turned,-211+3*turned,113};
            outside[2]={68.f+3*turned,-224+3*turned,145};
            outside[3]={168.f+3*turned,-298+3*turned,135};
            outside[4]={124.f,-368+19*turned,142};
            snap={141+4*turned,-298+2*turned,147};
            under={116-2*turned,-235+2*turned,121};
        }
        for(int k=1;k<5;k++){
            float f=k*.25f;
            inside[k].x+=f*tilt*.83f;
            inside[k].y+=.44f*pull;
            inside[k].z+=1.81f*f*tilt;
            outside[k].x+=f*tilt*1.37f;
            outside[k].y+=pull*(1-.23f*f);
            outside[k].z+=2.41f*f*tilt;
            V drift=mix(shoulderLag,hemLag,smooth(.17f,.94f,f));
            outside[k]+=drift*(.69f+.29f*f);
            inside[k]+=drift*(.31f*f);
        }
        under+=V(tilt*.73f,pull*.91f,1.26f*tilt)+shoulderLag*.74f;
        snap+=V(tilt,pull*.83f,1.79f*tilt)+hemLag*.93f;
    }
    V local(V q)const{return {q.x*side,q.y,q.z};}
    V world(V q)const{return B(local(q));}
    // A compression fold has a concave core flanked by a rounded lip.
    static float wrinkle(float distance,float w){
        float f=distance/w;
        return .57f*g((f-1.24f)*1.03f)-g(f*1.41f)+.27f*g((f+1.41f)*1.17f);
    }
    V paper(float u,float v)const{
        int i=clamp(int(v*4),0,3);
        float r=v*4-i;
        V a=spline(v,inside);
        V b=mix(spline(v,outside),mix(outside[i],outside[i+1],r),.921f);
        float slack=u*(1-u)*4,turn=4*r*(1-r);
        V p=mix(a,b,u);
        p.x+=slack*(1.49f+.71f*tilt)*cosf(5.11f*v);
        p.y+=turn*u*(i==2?-3.4f:i==1?1.1f:1.61f);
        p.x+=turn*u*(i==0?-3.7f:i==3?-2.8f:.41f);
        p.z+=slack*(5.81f+2.26f*cosf(7.1f*v+side)+1.17f*tilt*sinf(4.9f*v));
        p.z+=turn*(i==0?6.f:i==2?-1.31f:1.1f)*u;
        return p;
    }
    V surface(V original,float u,float v)const{
        V base=local(original);
        // Keep the exact throat fit at the rolled opening. The angled lower
        // piece is carried by the breast and moves freely below the collar.
        float weight=fit*(1-.93f*smooth(.174f,.026f,v)*smooth(.64f,.01f,u));
        V p=weight>.0001f?mix(base,paper(u,v),weight):base;
        if(!s.close)return original;
        V q=local(p);
        float height=-p.y;
        float opening=smooth(.01f,.323f,v);
        float crease=smooth(.643f,.381f,v);
        float width=32.f+45*g((v-.26f)*8)+94*smooth(.53f,.762f,v);
        float out=(1-u)*width;
        float in=u*width;
        float weave=sn(q.x*.053f,q.y*.067f);
        float bias=sn(q.x*.047f+q.y*.053f,q.y*.083f,side>0?31:11);
        float edge=g(out*.071f);
        float arc=1.6f*.71f*weave+.26f*sn(q.x*.17f,q.y*.13f);
        float ab=height+p.x*.41f;
        float creaseLine=height-.19f*p.x-173-11*heavy+.37f*tilt-.31f*shoulderLag.y;
        float relief=-2.11f*wrinkle(in-11.41f+2.f*weave+arc,5.7f)*crease;
        relief+=1.31f*wrinkle(creaseLine+3.41f*sin(p.x*.11f)+arc,3.2f)*crease;
        relief+=.87f*wrinkle(creaseLine-8.f+.076f*p.x+arc,1.91f)*crease;
        relief+=.69f*wrinkle(creaseLine-13.4f+.094f*p.x+1.43f*arc,1.76f)*crease;
        relief+=1.13f*wrinkle(ab-189.3f-.017f*sq(p.x-61.f)+2.21f*bias,4.49f)*crease;
        float turn=smooth(.41f,.62f,v);
        float rings=0;
        if(v>.38f&&fit>0){
            V r=p-snap;
            float l=sqrtf(sq(r.x-.22f*r.y)+sq(r.y*.72f)+.13f);
            float angle=.28f*r.x+.89f*r.y;
            float tension=smooth(77,15,l);
            rings-=3.47f*g((l-1)/12.7f);
            rings-=1.02f*g((l-14)/2.11f);
            rings+=1.93f*wrinkle(l-18.f+1.71f*bias,4.7f)*tension;
            rings+=1.71f*wrinkle(angle+7.4f+.0043f*sq(r.x)+2.51f*weave,4.31f)*smooth(81,11,l);
            rings+=1.36f*wrinkle(angle+13.4f+.0039f*sq(r.x)+1.81f*weave,3.61f)*smooth(72.f,12.f,l);
            float radius=abs(p.x-outside[2].x);
            float reach=height+outside[2].y+.147f*radius+1.61f*bias;
            rings+=2.07f*wrinkle(reach-2.11f,3.71f)*g(radius*.036f);
            rings+=1.37f*wrinkle(reach-8.4f+.21f*radius,2.33f)*g(radius*.043f);
        }
        float leather=.47f*sn(p.x*.091f,height*.103f)+.31f*sn(p.x*.187f,height*.163f);
        float compressed=smooth(.5f,1.f,abs(sinf(q.y*.84f+.16f*q.x)));
        float lip=1.7f*g((out-2.41f)*.51f)-1.12f*g((out-5.57f)*.81f);
        lip-=2.74f*g(out*1.16f);
        lip+=.36f*(compressed-.51f)*g((out-5.f)*.31f);
        lip+=.76f*g((out-7.39f)*.71f);
        p.z+=(.81f+.17f*opening)*relief+.88f*fit*rings;
        float slack=.91f-.71f*smooth(.57f,.71f,v)*smooth(.94f,.67f,u);
        p.z+=lip+slack*(leather+.56f*weave*(1-.51f*edge));
        p.z+=.81f*turn*sinf(.068f*p.x+.016f*height+side+.21f*bias);
        p.z-=3.24f*g(in*.21f)*smooth(.64f,.09f,v);
        p.x+=.29f*edge*weave;
        p.y+=.51f*bias*edge;
        float collar=g((s.frame-1565.7f)/6.31f);
        float behind=g((s.frame-1588.3f)/13.71f);
        p.x-=(side<0?10.8f*collar+4*behind:2*collar)*smooth(.37f,.06f,v)*smooth(.51f,.04f,u);
        float settled=smooth(1576,1590,s.frame);
        p.z+=4.37f*settled*crease*smooth(.62f,.91f,u);
        float brush=smooth(.59f,.06f,v)*smooth(.63f,.94f,u);
        p.y-=.81f*brush*pull;
        return local(p);
    }
    // The short tongue beneath the turned corner bends into the snap. It is
    // a second thickness of black leather and catches its own strip of sky.
    V tongue(float u,float v)const{
        float edge=2*u-1;
        float end=smooth(.714f,1.f,v);
        float fall=(v-.719f)*60.f-4.7f*end*pow4(edge);
        float across=edge*(20.7f-3.11f*end-1.71f*pow4(v));
        V longAxis=unit(V(.691f,-.73f,-.01f));
        V shortAxis=unit(V(.73f,.691f,-.117f));
        V p=under+longAxis*fall+shortAxis*across;
        p.z+=3.1f*cosf(PI*edge*.61f)*(1-v);
        p.z+=1.17f*sn(4*u,7*v)+3.71f*g((v-.21f)*4.1f);
        p.z-=3.1f*pow4(edge)+1.63f*pow8(v);
        p.z-=2.27f*gauss(edge/.44f,(v-.719f)/.131f);
        p.z+=1.13f*g((edge-.73f)*13)+.91f*g((edge+.77f)*11);
        p.z+=.48f*g((v-.89f)*33);
        return world(p);
    }
    // Build a continuous rounded welt at the edge. Thread spacing follows
    // physical arclength including the changes of direction at both notches.
    template<class Shape>
    void welt(const Shape& panel)const{
        if(!s.close)return;
        constexpr int N=256;
        V position[N+1],toward[N+1],up[N+1],sewn[N+1];
        V seam1[N+1],seam2[N+1];
        float links[N+1];
        for(int i=0;i<=N;i++){
            float v=i/float(N);
            V p=panel(1,v),a=panel(.946f,v);
            position[i]=p;
            toward[i]=unit(p-a);
            float span=clamp(length(p-a)/.054f,18.f,189.f);
            seam1[i]=panel(1-5.27f/span,v)+B.z*.63f;
            seam2[i]=panel(1-7.43f/span,v)+B.z*.48f;
        }
        links[0]=0;
        for(int i=0;i<=N;i++){
            V tangent=unit(position[min(i+1,N)]-position[max(i-1,0)]);
            V normal=unit(cross(tangent,toward[i]));
            if(dot(normal,d.cam.view(position[i]))<0)normal=-normal;
            up[i]=unit(normal+B.z*.46f);
            toward[i]=unit(toward[i]-tangent*dot(toward[i],tangent));
            sewn[i]=seam1[i]+up[i]*.73f+B.z*.27f;
            if(i)links[i]=links[i-1]+length(sewn[i]-sewn[i-1]);
        }
        d.patch(9,N,[&](float u,float v){
            int i=clamp(int(v*N+.5f),0,N);
            float a=mix(-.18f*PI,1.21f*PI,u);
            float scuff=1.31f+.13f*sn(13*u,58*v);
            return position[i]+(up[i]*(cosf(a)-.37f)+toward[i]*sinf(a))*scuff;
        },[&](V p,V n,float u,float v){
            V rim=light.leather(p,n,d.cam.view(p),.71f,1.43f,.071f);
            float key=pos(dot(n,unit(V(-.83f,.94f,.31f))));
            return rim+V(72,87,104)*pow4(key);
        });
        if(d.receiver)return;
        auto stitch=[&](V a,V b,V c,V e){
            d.line(a,b,V(3,6,13),V(4,9,17),1.41f,.91f);
            d.line(c,e,V(6,14,21),V(5,10,19),.82f,.74f);
        };
        float interval=4.41f;
        for(int i=1;i<=N;i++){
            stitch(seam1[i-1],seam1[i],seam2[i-1],seam2[i]);
            float a=links[i-1],b=links[i];
            if(b-a<.001f)continue;
            float lead=floorf(a/interval)*interval;
            for(;lead<b;lead+=interval){
                float x=clamp01((lead-a)/(b-a)),y=clamp01((lead+3.06f-a)/(b-a));
                if(y<=x)continue;
                V p=mix(sewn[i-1],sewn[i],x);
                V q=mix(sewn[i-1],sewn[i],y);
                float bright=.63f+.51f*abs(dot(up[i],unit(V(-.41f,.69f,.37f))));
                V c=V(39,72,98)*bright;
                d.line(p,q,c*.84f,c,.71f,.97f);
                d.line(p+B.y*.37f,q+B.y*.37f,c*1.31f,c*.73f,.36f,.86f);
            }
        }
    }
    // Translucent coating over a dark blue dyed substrate. The broad bank of
    // cool lamps is interrupted by mullions and an unlit lower strip.
    V finish(V p,V normal,V base,float u,float v)const{
        V q=B.local(p-B.o);
        V eye=d.cam.view(p);
        V t=unit(cross(normal,Y)),b=cross(t,normal);
        float grain=sn(.19f*q.x,.17f*q.y,131);
        float fold=sn(.067f*q.x+.019f*q.y,.096f*q.y,149);
        float crossgrain=sn(.153f*q.x,.087f*q.y+.023f*q.x,317);
        V n=unit(normal+t*(.052f*grain+.071f*crossgrain)+b*(.073f*fold+.033f*grain));
        V R=n*(2*dot(n,eye))-eye;
        float nv=clamp01(dot(n,eye));
        float lateral=.17f*sinf(1.43f*s.t)+.047f*tilt;
        float left=pow4(pos(dot(R,unit(V(-.37f+lateral,.41f,.91f)))));
        float high=pow8(pos(dot(R,unit(V(.47f,.77f,.23f)))));
        float front=pow4(pos(dot(R,unit(V(.11f+lateral,-.17f,.91f)))));
        float sky=pow8(pos(dot(R,unit(V(-.87f,.23f,.18f)))));
        float strip=g((R.x+.47f+.11f*R.y-lateral)*16)*smooth(-.31f,.23f,R.z);
        float lamp=g((R.x-.81f-.34f*lateral)*19)*smooth(-.51f,.41f,R.z);
        float edge=pow4(1-nv);
        float lobe=1-.57f*smooth(.48f,.23f,v);
        float line=smooth(.89f,.99f,u)*smooth(.67f,.38f,v);
        float roll=smooth(.103f,.34f,u)*smooth(.79f,.38f,u)*smooth(.58f,.06f,v);
        float neck=smooth(.29f,.03f,v)*smooth(.49f,.04f,u);
        float strand=.69f+.31f*smooth(.19f,.61f,fract(R.y*6.7f+.1f*lateral));
        V color=base*V(.76f,.93f,.914f);
        V reflect=V(28,48,68)*left+V(11,23,31)*front;
        reflect+=V(31,63,101)*high+V(49,68,94)*sky;
        reflect+=V(41,58,69)*strip*strand+V(27,41,61)*lamp;
        reflect+=V(51,68,91)*(edge*(.74f+.26f*grain));
        reflect+=V(43,55,79)*line*pos(-side);
        float satin=.73f+.09f*grain+.12f*fold+.094f*crossgrain;
        float cover=light.transmittance(p,n,0);
        color+=reflect*V(.69f,.81f,1.f)*(.56f+.44f*cover)*satin*(1.12f-.47f*lobe);
        color*=1-.25f*roll-.26f*neck+.071f*fold;
        float lower=fit*smooth(.47f,.69f,v);
        color+=V(7,11,13)*lower;
        // The lapel turns the shop strip away from the shoulder. The lower
        // panel presents a broad, soft image of the pale blue pavement.
        float wash=smooth(.61f,.79f,v)*smooth(.946f,.64f,u);
        V field=mix(V(43,102,151),V(32,87,137),heavy);
        field+=V(9,14,17)*(fold*.19f+crossgrain*.14f+.61f*sky+.49f*left);
        float shadow=.78f+.17f*cover+.05f*front;
        color=color*mix(V(1.07f,1.12f,1.043f),V(.96f-.14f*heavy,.92f-.09f*heavy,.843f-.081f*heavy),lower);
        color=mix(color,field*shadow,fit*wash*(.28f+.31f*heavy));
        color+=V(17,29,48)*smooth(.22f,.015f,v)*g((u-.41f)*6.7f)*pos(-side);
        return color;
    }
};
