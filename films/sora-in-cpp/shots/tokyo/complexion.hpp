#pragma once
#include "performance.hpp"

// Incident street light at the skin. Units on the subject are millimetres.
// Each luminous bank has a shadow camera and a finite angular diameter.
namespace tissue {
struct Bank {
    V a,b,n,energy;
    float scale,spread,radius;
    int dim;
    vector<float> depth;
    void aim(V from,V color,float angular,int size) {
        n=unit(from);a=unit(cross(Y,n));b=cross(n,a);energy=color;
        dim=size;scale=dim/338.f;radius=.5f*dim;spread=angular;
        depth.assign(dim*dim,-1000.f);
    }
    V project(V p)const{
        return V(radius+scale*dot(p,a),radius+scale*dot(p,b),dot(p,n));
    }
    void tri(V v,V w,V x) {
        V d=w-v,e=x-v;
        float z=d.x*e.y-d.y*e.x;
        if(abs(z)<.00001f)return;
        int x0=max(0,int(ceilf(min({v.x,w.x,x.x})-.5f))),x1=min(dim-1,int(floorf(max({v.x,w.x,x.x})-.5f)));
        int y0=max(0,int(ceilf(min({v.y,w.y,x.y})-.5f))),y1=min(dim-1,int(floorf(max({v.y,w.y,x.y})-.5f)));
        if(x1<x0||y1<y0)return;
        float ax=e.y/z,ay=-e.x/z,bx=-d.y/z,by=d.x/z;
        for(int j=y0;j<=y1;j++) {
            float u=ax*(x0+.5f-v.x)+ay*(j+.5f-v.y);
            float t=bx*(x0+.5f-v.x)+by*(j+.5f-v.y);
            float *q=depth.data()+j*dim+x0;
            for(int i=x0;i<=x1;i++,++q,u+=ax,t+=bx)
                if(u>=-.00003f&&t>=-.00003f&&u+t<=1.00003f)*q=max(*q,v.z+u*d.z+t*e.z);
        }
    }
    float obstruction(V p,V normal,float cosine)const {
        // Soft coverage of nearby geometry in the direction of this
        // solid-angle sample. Thresholds and distances are in millimetres.
        V q=project(p+(.68f+.51f*(1-cosine))*normal+.36f*n);
        float fx=q.x-.5f,fy=q.y-.5f;
        int i=int(fx),j=int(fy);
        if(i<0||j<0||i>dim-2||j>dim-2)return 0;
        float inv=1.f/(scale*max(.29f,cosine));
        float sx=dot(normal,a)*inv,sy=dot(normal,b)*inv;
        auto occludes=[&](int u,int v){
            float h=depth[v*dim+u]-q.z+clamp((u-fx)*sx+(v-fy)*sy,-3.6f,3.6f);
            return smooth(.32f,2.19f,h)*(1-.47f*smooth(18,114,h));
        };
        return mix(mix(occludes(i,j),occludes(i+1,j),fx-i),
                   mix(occludes(i,j+1),occludes(i+1,j+1),fx-i),fy-j);
    }
    float visibility(V p,V norm,float cosine)const{
        // First estimate blocker distance. Then sample a cone subtended by
        // the corresponding diffuser, compensating for local surface slope.
        V q=project(p+.51f*norm+.23f*n);
        if(q.x<1||q.y<1||q.x>=dim-2||q.y>=dim-2)return 1;
        const float cz=depth[int(q.y)*dim+int(q.x)]-q.z;
        float block=pos(cz)*1.6f,weight=cz>.04f?1.6f:0;
        constexpr float probe[][2]={{.24f,.1f},{-.19f,-.27f},{.9f,-.2f},{-.81f,.41f},{.31f,.71f},{.19f,-.86f}};
        float s=scale*spread*21;
        float den=1.f/(scale*max(cosine,.32f));
        float sx=dot(norm,a)*den,sy=dot(norm,b)*den;
        for(auto& pt:probe){
            float dx=s*pt[0],dy=s*pt[1];
            int x=int(q.x+dx),y=int(q.y+dy);
            if(x<0||x>=dim||y<0||y>=dim)continue;
            float t=depth[y*dim+x]-q.z+.51f*(dx*sx+dy*sy);
            if(t>.75f){block+=t;++weight;}
        }
        if(weight==0)return 1;
        float cone=min(26.f,.52f+spread*block/weight)*scale;
        float blocked=0;
        constexpr float ring[][2]={{.03f,.07f},{-.26f,.12f},{.09f,-.33f},{.25f,.32f},{-.48f,-.12f},{.49f,-.27f},{-.19f,.54f},{-.31f,-.54f},{.67f,.19f},{-.58f,.41f},{.17f,-.71f},{.41f,.65f},{-.82f,-.2f},{.75f,-.45f},{-.28f,.87f},{-.42f,-.84f}};
        for(auto& pt:ring){
            float dx=cone*pt[0],dy=cone*pt[1];
            int x=int(q.x+dx),y=int(q.y+dy);
            if(x<0||x>=dim||y<0||y>=dim) continue;
            float z=depth[y*dim+x]-q.z;
            float slope=clamp(dx*sx+dy*sy,-4.5f,4.5f);
            blocked+=smooth(-.1f,1.15f,z+slope);
        }
        return 1-blocked/16.f;
    }
};

// A sample on the moving surface. The stratum corneum returns its
// highlight directly. Only the light transmitted into tissue diffuses.
struct Sample { V fluence,gloss,albedo; };
struct Field {
    int columns,rows;
    vector<V> result,delta,work,broad;
    vector<Sample> samples;
    Field(int n,int m):columns(n+1),rows(m+1),result(rows*columns),
        delta(rows*columns),work(rows*columns),broad(rows*columns),samples(rows*columns){}
    void spread(const vector<V>& in,vector<V>& out,bool along,float meanFreePath) {
        int count=along?columns:rows;
        int step=along?1:columns;
        int lines=along?rows:columns;
        for(int i=0;i<lines;i++) {
            int from=along?i*columns:i;
            // Integrate a linearly varying source against an exponential
            // with the actual length of each interval in millimetres. A
            // uniform sequence in the surface parameters would broaden
            // the ears and fail around the tip and underside of the nose.
            for(int direction=0;direction<2;direction++){
                int t=direction?from+(count-1)*step:from;
                int inc=direction?-step:step;
                V flux=in[t];
                if(!direction)out[t]=flux*.5f;
                else out[t]+=flux*.5f;
                for(int j=1;j<count;j++){
                    int before=t;t+=inc;
                    V edge=delta[direction?before:t];
                    float h=max(.001f,(along?edge.x:edge.y)/meanFreePath);
                    float tr=expf(-h);
                    float w=(1.f-tr)/h;
                    flux=flux*tr+in[before]*(w-tr)+in[t]*(1.f-w);
                    if(!direction)out[t]=flux*.5f;
                    else out[t]+=flux*.5f;
                }
            }
        }
    }
    void integrate(const vector<V>& p) {
        const int total=rows*columns;
        vector<V> close(total);
        for(int k=0;k<total;k++){
            float du=k%columns?length(p[k]-p[k-1]):0;
            float dv=k>=columns?length(p[k]-p[k-columns]):0;
            delta[k]=V(du,dv,0);
            close[k]=samples[k].fluence;
            result[k]=close[k]*V(.175f,.279f,.367f);
        }
        // Short epidermal return, a broader shallow dermal response,
        // then long predominantly red transport through the dermis.
        // The coefficients sum to one in each channel.
        static constexpr float lobes[][4]={{.336f,.264f,.434f,.491f},
            {1.047f,.326f,.241f,.127f},{2.797f,.235f,.046f,.015f}};
        for(auto& b:lobes) {
            spread(close,work,true,b[0]);
            spread(work,broad,false,b[0]);
            V k(b[1],b[2],b[3]);
            for(int j=0;j<total;j++)result[j]+=broad[j]*k;
        }
    }
};

struct Skin {
    array<Bank,6> lamps;
    vector<Bank> canopy;
    bool ready=false;
    Mat head;
    float t=0;
    bool farCamera=false;
    template<class F>void cast(int M,int N,F point) {
        vector<V> grid((M+1)*(N+1));
        for(int j=0;j<=N;j++)for(int i=0;i<=M;i++)
            grid[j*(M+1)+i]=point(float(i)/M,float(j)/N);
        for(size_t id=0;id<lamps.size()+canopy.size();id++){
            Bank& light=id<lamps.size()?lamps[id]:canopy[id-lamps.size()];
            vector<V> buf[2];buf[0].resize(M+1);buf[1].resize(M+1);
            for(int j=0;j<=N;j++){
                auto now=buf[j&1].data(),last=buf[(j&1)^1].data();
                for(int i=0;i<=M;i++){
                    now[i]=light.project(grid[j*(M+1)+i]);
                    if(i&&j){
                        light.tri(last[i-1],last[i],now[i]);
                        light.tri(now[i],now[i-1],last[i-1]);
                    }
                }
            }
        }
    }
    template<class Face> void prepare(const Face& model) {
        if(ready||model.lod<2)return;
        ready=true;head=model.H;t=model.time;farCamera=!model.s.close;
        const int dim=model.lod==3?704:384;
        float sweep=.7f*sinf(.85f*t)+.3f*sinf(2.45f*t+.3f);
        float drift=sinf(.69f*t-.37f),slow=sinf(.33f*t+.61f);
        // A moving family of cooler arcade lights, a soft face-on return
        // from the shop windows and a warmer rim from the last entrance.
        lamps[0].aim({-.84f,.65f,.63f+.12f*sweep},V(.505f,.557f,.602f)*(1+.087f*sweep),.52f,dim);
        lamps[1].aim({.51f+.18f*slow,.43f,1.f},V(.326f,.333f,.408f)*(1-.074f*sweep),.62f,dim);
        lamps[2].aim({-1.05f,.18f+.16f*drift,-.52f},V(.57f,.446f,.347f),.35f,dim);
        lamps[3].aim({.94f,.15f,-.68f},V(.121f,.181f,.274f),.33f,dim);
        lamps[4].aim({-.94f+.064f*slow,-.17f,.72f},V(.102f,.104f,.115f)*(.91f+.14f*drift),.47f,dim);
        lamps[5].aim({.19f,.96f+.21f*drift,.18f},V(.167f,.187f,.199f),.38f,dim);
        // A uniform set of solid angles for local sky occlusion.
        // Rebuild the visibility from the moving cartilage and the
        // visible silhouettes of the glasses, brows and hair at each pose.
        canopy.resize(model.lod==3?34:18);
        for(int i=0;i<int(canopy.size());i++){
            float angle=2.39996323f*i+.83f;
            float up=1.f-2*(i+.5f)/canopy.size();
            float horizontal=sqrtf(1.f-up*up);
            V dir{horizontal*sinf(angle),up,horizontal*cosf(angle)};
            canopy[i].aim(dir,V(1),.0f,model.lod==3?265:176);
        }
        model.castActor([&](int m,int n,auto surface){cast(m,n,surface);});
        for(float side:{-1.f,1.f}){
            cast(56,9,[&](float u,float v){
                constexpr V rim[]={{7,3},{16,8.4f},{30,12},{46,13.7f},{61,13.7f},{70,13.2f},
                {70.7f,7},{70,-.8f},{66,-6},{61,-16},{54,-24.5f},{45,-28.7f},{31,-29.5f},
                {21,-26.5f},{14.2f,-19},{9.2f,-8},{6,-2}};
                V q=mix(V(38,-7,0),spline(u,rim,true),v);
                return head(side*q.x,q.y,104-.00256f*q.x*q.x-.0034f*sq(q.y+6));
            });
            cast(16,2,[&](float u,float v){
                return head(side*(70+4*sinf(PI*u)),8-11*u-v*(10-4*u),91-100*u);
            });
            model.castPinna(side,[&](int m,int n,auto surface){cast(m,n,surface);});
            cast(20,24,[&](float u,float v){
                float a=TAU*u,r=sinf(PI*v);
                return head(side*(62+18*r*sinf(a)),40+64*cosf(PI*v),15+49*r*cosf(a));
            });
        }
    }
    static float shoulder(float a){
        float x=sqrtf(pos(a));
        return 255*(x<.8f?x:.8f+.22f*(1-expf(-4.55f*(x-.8f))));
    }
    static float glossy(float facing,float nl,float nh,float lh,float roughness){
        float a=roughness*roughness,k=.5f*a;
        float distribution=(a*a)/sq(1.f+(a*a-1)*nh*nh);
        float schlick=.027f+.973f*pow4(1-lh)*(1-lh);
        float shadow=1/(4.f*(facing*(1-k)+k)*(nl*(1-k)+k));
        return distribution*schlick*shadow*nl;
    }
    Sample illuminate(V p,V normal,V toEye)const{
        V q=head.local(p);
        float x=q.x,y=q.y,z=q.z,ax=abs(x),u=x*.86f-copysignf(.62f,x)*(z-85)*smooth(14,59,ax);
        float face=smooth(14,72,z),neck=smooth(-82,-125,p.y);
        float bridge=face*gauss(x/17,(y+26)/19);
        float cheeks=face*gauss((ax-43)/20,(y+31-.21f*(ax-40))/14);
        float eyes=face*gauss((ax-31)/14,(y+16.4f-.18f*(ax-30))/9.5f);
        float ear=smooth(47,71,ax)*smooth(49,22,z);
        float chin=gauss(x/21,(y+87)/17)*face;
        float gland=gauss(x/19,(y-21)/21)*face+bridge+.61f*chin;
        // Small differences in melanin and blood absorption are attached
        // to the tissue. A mostly colour-neutral foundation covers the
        // forehead and chin, with less coverage along the cheek.
        float pores=sn(1.01f*u+.31f*y,1.05f*y,121);
        float mottle=sn(.144f*u+.035f*y,.131f*y+.124f*pores,234)
                   +.47f*sn(.37f*u-.18f*y,.34f*y,749);
        float vascular=sn(.091f*u+.15f*y,.047f*y,96);
        float pigment=sn(.042f*u+.073f*y,.05f*y-.026f*u,467);
        float dry=gauss((ax-38)/24,(y+52)/21);
        V tissue=V(1.079f,.974f,.929f)
             +V(.025f,-.091f,-.11f)*(.41f*cheeks+.5f*eyes+.44f*bridge+.61f*ear)
             +V(.02f,-.031f,-.049f)*neck
             +V(.03f,.012f,.002f)*pigment
             +V(.013f,-.026f,-.037f)*vascular
             +V(.035f,.031f,.032f)*mottle;
        V albedo(sqrtf(tissue.x),sqrtf(tissue.y),sqrtf(tissue.z));
        // Light returning from the wet pavement is cooler than the
        // bounce from the near side of the red shirt.
        float sky=clamp01(normal.y*.54f+.5f),bounce=pos(-normal.y+.04f);
        float low=pos(dot(normal,unit(V(-.51f,-.66f,.54f))));
        float under=face*smooth(-83,-104,y);
        V indirect=V(.044f,.057f,.079f)+V(.064f,.071f,.099f)*sky;
        indirect+=V(.047f,.055f,.067f)*low*(.61f+.11f*sinf(t*3.1f)+.31f*neck);
        indirect+=V(.06f,.039f,.033f)*neck*(.31f+.52f*bounce);
        indirect+=V(.063f,.028f,.027f)*bounce*(1-.56f*under);
        indirect+=V(.042f,.05f,.055f)*neck*low;
        // A normal projected onto the tangent plane perturbs only the
        // oily clear layer. The dermal response retains the larger planes.
        V bump=head.dir(V(sn(u*.86f,y*.94f,148),pores,sn(u*.77f,y*.83f,284)));
        V n=unit(normal+bump*(.034f+.021f*dry));
        float facing=clamp01(dot(n,toEye));
        float rough=clamp(.513f-.066f*gland+.053f*dry-.034f*cheeks+.033f*mottle,.354f,.71f);
        float total=0,hidden=0,upper=0,sideLoss=0;
        for(auto& sky:canopy) {
            float cosine=dot(normal,sky.n);
            if(cosine<.01f)continue;
            float w=cosine*(1+.33f*sky.n.y-.21f*sky.n.x);
            float density=sky.obstruction(p,normal,cosine)*w;
            total+=w;hidden+=density;upper+=density*pos(sky.n.y);sideLoss+=density*pos(-sky.n.x);
        }
        float occluded=hidden/max(total,.001f);
        float covered=(upper+.61f*sideLoss)/max(total,.001f);
        float travel=min(1.f,occluded+.47f*covered);
        float ombre=clamp(1-.83f*travel,.21f,1.f);
        // The red diffuse return from tissue is weaker than the blue
        // sky, with the blue falling away first in a crease.
        V occlusion=V(1.f)-V(.68f,.91f,1.01f)*travel;
        V diffuse=indirect*occlusion,spec{};

        for(auto& lamp:lamps){
            float nl=dot(normal,lamp.n);
            float w=lamp.spread*.74f;
            if(nl<=-w)continue;
            float vis=lamp.visibility(p,normal,nl);
            float L=nl>w?nl:sq(nl+w)/(4*w);
            V visibility=V(.158f,.111f,.103f)+V(.842f,.889f,.897f)*vis;
            // Broad window irradiance. Account for the finite angle of
            // the diffuser as it wraps around a convex surface.
            diffuse+=lamp.energy*visibility*L;
            float incident=pos(dot(n,lamp.n));
            if(incident<=0||vis<.01f)continue;
            V h=unit(toEye+lamp.n);
            float nh=clamp01(dot(n,h)),lh=clamp01(dot(lamp.n,h));
            float soft=glossy(facing,incident,nh,lh,rough+.073f*lamp.spread);
            float spot=glossy(facing,incident,nh,lh,rough*.69f+.128f*lamp.spread);
            spec+=lamp.energy*((soft*.72f+spot*(.081f+.084f*gland))*vis);
        }
        // Surface fuzz scatters grazing light over the cheek and jaw.
        float velvet=pow4(1-facing)*pos(.36f-.7f*n.x+.45f*n.y);
        spec+=V(.092f,.096f,.125f)*velvet*(.47f+.62f*dry+.29f*cheeks);
        return {diffuse*albedo*mix(.74f+.26f*ombre,ombre,neck),spec*(1-.37f*travel),albedo};
    }
    void transport(Field& field,const vector<V>& points,const Camera& camera,float orientation=1.f)const{
        const int m=field.columns,n=field.rows;
        for(int j=0;j<n;j++){
            for(int i=0;i<m;i++){
                int k=i+j*m;
                const V p=points[k];
                V da=points[k+(i<m-1?1:2-m)]-points[k+(i?-1:m-2)];
                V db=points[k+(j<n-1?m:0)]-points[k-(j?m:0)];
                V nml=unit(cross(da,db))*orientation;
                field.samples[k]=illuminate(p,nml,camera.view(p));
            }
        }
        field.integrate(points);
    }
    V finish(V p,V n,float occ,float blush,const Sample& src,V flux)const{
        V q=head.local(p);
        float y=q.y,z=q.z,x=q.x,ax=abs(x);
        float front=smooth(8,66,z),neck=smooth(-94,-127,p.y);
        float under=front*smooth(-86,-100,y);
        float fold=smooth(19,54,z)*gauss((ax-26)/8.f,(y+57.f)/6.f);
        float socket=gauss((ax-32)/28.f,(y+4)/17.f)*front;
        float recess=gauss((ax-53)/10,(y+21)/27);
        float masseter=gauss((ax-51.3f)/9.f,(y+56)/19.f);
        // The dense tissue below the mandible and in front of the ear
        // has a stronger absorption than the cheeks.
        float ao=clamp(.08f+.92f*occ,.066f,1.14f);
        ao*=1-.064f*fold-.074f*socket-.085f*recess-.047f*masseter;
        ao*=1-.27f*under*g((y+99)/6.16f);
        // The underside of the mandible faces the dark jacket, with
        // less fill light as it approaches the sternocleidomastoid.
        float along=smooth(0,55,z);
        float boneY=-101.f+11.f*smooth(68,33,z)+28.f*smooth(36,-3,z);
        float lower=g((y-boneY+1.58f)/8.92f);
        float turn=abs(head.z.x);
        float below=smooth(-.01f,-.63f,n.y);
        float underCheek=lower*smooth(-14,31,z)*smooth(-123,-93,p.y);
        ao*=1-(.083f+.19f*below+.183f*turn)*underCheek;
        ao*=1-.189f*neck*(.81f+.19f*(1-along));
        ao*=1+.067f*neck*pos(-n.x-.21f);
        ao*=1-.07f*underCheek*smooth(.44f,.93f,turn);
        ao*=1-.073f*gauss(x/17,(y+26)/15)*front;
        ao*=1-.091f*gauss((ax-25)/8.f,(y+78.f-.23f*(ax-22))/11.f)*front;
        float tint=clamp01(1-ao);
        V makeup=V(1.f)+V(.041f,-.046f,-.059f)*blush+V(.11f,.013f,-.045f)*tint;
        V c=flux*src.albedo*makeup+src.gloss*1.36f;
        c*=ao*ao;
        V rgb=V(shoulder(c.x),shoulder(c.y),shoulder(c.z));
        float arch=gauss((ax-40)/17,(y+32.94f-(ax-36)*.24f)/13.f);
        float hollow=gauss((ax-43)/17,(y+47.34f-(ax-39.f)*.37f)/12.77f);
        float angle=abs(head.z.x);
        // The upper window catches the cheek just below the frames
        // when she turns to study the street. The lower jaw stays in shade.
        float nearSide=smooth(-16,43,copysignf(1.f,-head.z.x)*x);
        float roll=smooth(.05f,.89f,angle);
        float window=gauss((ax-44.5f)/22.f,(y+24.32f-.22f*(ax-44.f))/26.2f);
        float hinge=gauss((ax-59.f)/17.f,(y+11.5f)/15.63f);
        float wash=roll*nearSide*smooth(6,45,z);
        float rightward=smooth(-.41f,.32f,head.z.x);
        rgb+=V(27,25,19)*window*wash*(.63f+.37f*rightward);
        rgb+=V(24,28,26)*hinge*wash;
        rgb+=V(9,4,1)*wash*gauss((ax-41.37f)/23.1f,(y+64.5f)/17.1f);
        rgb+=V(6,12,19)*front*gauss((x+29.3f)/16.f,(y+44.62f)/20.1f);
        rgb+=V(17,15,16)*front*gauss(x/16.f,(y+35.53f)/3.8f);
        rgb+=V(8,8,7)*gauss(x/21.f,(y+94.31f)/6.66f)*front*(1-turn);
        rgb+=V(9,8,9)*neck*(1-turn);
        // The blue overhang keeps the lower half of the face out of
        // direct neon. Its soft reflected image moves across the cheek.
        float pass=sinf(1.91f*t+.29f*sinf(7.f*t));
        float flare=gauss((x+28.f+8.f*pass)/29.f,(y+44.3f-4.f*pass)/28.f);
        float dim=smooth(18,61,z)*smooth(-102,-76,y)*smooth(29,-1,y);
        rgb+=V(4,4.9f,5.4f)*flare*dim;
        rgb+=V(4,6,8)*dim*smooth(-31,48,x);
        rgb+=V(3,6,11)*gauss((ax-46)/22,(y+68.1f)/21)*dim;
        rgb+=V(11,9,11)*neck*pos(-n.x*.74f)*g((p.y+105.f)/29.1f);
        rgb-=V(12,12,10)*front*gauss((ax-8.f)/19.f,(y+81.3f)/14.f);
        rgb+=V(7,10,11)*arch*front*(.91f+.23f*angle);
        rgb+=V(4,3,1)*hollow*front;
        // Reflected burgundy shopfront on the part of the jaw that
        // turns toward it. The upper portion of the cheek catches sky.
        float bay=gauss((ax-52)/23.3f,(y+43.5f-.37f*(ax-42))/29.7f);
        float temple=gauss((ax-61)/16.7f,(y+35)/26.7f);
        rgb+=V(22,7,-3)*bay*wash*(.48f+.52f*rightward);
        rgb+=V(14,1,-7)*temple*nearSide*roll*rightward;
        rgb+=V(13,0,-6)*nearSide*roll*underCheek;
        rgb-=V(13,18,22)*gauss((ax-17+(y+30)*.404f)/3.14f,(y+51.6f)/18.6f)*front*(.68f+.44f*roll);
        rgb-=V(4,13,15)*gauss((ax-23+(y+32)*.32f)/5.34f,(y+60.6f)/21.6f)*front;
        rgb-=V(3,13,17)*gauss((ax-51)/21.f,(y+72.5f)/16.7f)*wash;
        rgb-=V(9,8,5)*gauss(x/30,(y-36)/18)*front;
        rgb-=V(9,12,14)*gauss((ax-12.f)/14,(y+72.1f)/5.2f)*front;
        rgb+=V(3,4,4)*gauss((ax-29.1f)/8,(y+54.2f)/14)*front;
        rgb+=V(8,11,16)*gauss(x/12,(y+23.4f)/11)*front;
        rgb-=V(5,6,9)*neck;
        rgb+=V(4,5,8)*neck*pos(-n.x)*smooth(-154,-114,p.y);
        rgb-=V(11,15,16)*underCheek*turn;
        float curb=gauss((y+100.6f)/12.87f,x/31.7f)*smooth(14,51,z)*g((t-52.21f)/.83f);
        rgb+=V(32,26,18)*curb;
        rgb+=V(15,6,-3)*wash*gauss((ax-47.3f)/21.7f,(y+72.f)/20.1f)*rightward;
        rgb-=V(14,13,10)*wash*gauss((ax-40.f)/18.1f,(y+62.f)/21.1f)*rightward;
        rgb-=V(6,12,16)*nearSide*roll*gauss((ax-49.f)/22.3f,(y+79.1f)/17.5f)*rightward;
        rgb+=V(7,8,10)*smooth(-.22f,.62f,n.x)*smooth(.2f,.83f,turn)*arch;
        rgb-=V(8,9,10)*front*gauss((ax-8.f)/32.5f,(y+45.1f)/21.6f);
        rgb-=V(6,8,9)*front*gauss((ax-17.f)/24.91f,(y+84.f)/13.1f)*roll;
        rgb-=V(21,20,21)*nearSide*roll*gauss((ax-34.f)/18.5f,(y+61.5f)/24.f)*(1-.58f*rightward);
        rgb-=V(4,6,7)*front*gauss((ax-24.f)/26.f,(y+68.62f)/20.8f);
        rgb+=V(6,6,5)*gauss((ax-56.f)/11.f,(y+55.17f)/23.4f)*roll;
        // Ambient light recedes toward the sideburn and behind the
        // mandible. Use eye direction so a profile presents a dark edge
        // in the street while the face in front of the windows stays lit.
        float cheekPlane=gauss((ax-46)/21.4f,(y+59.9f-.12f*(ax-46))/25.6f);
        float edgeWall=smooth(10,40,z)*cheekPlane;
        float templeTurn=smooth(.49f,.95f,-head.z.x)*smooth(9,44,x);
        float shade=gauss((z-36.3f)/32.6f,(y+32.6f)/27.8f);
        float occSide=gauss((z-16.7f)/12.f,(y+28.8f-.16f*z)/24.1f);
        rgb-=V(10,16,22)*edgeWall;
        rgb-=V(6,5,2)*edgeWall*templeTurn;
        rgb-=V(14,21,28)*shade*templeTurn;
        rgb-=V(28,34,37)*occSide*templeTurn;
        rgb-=V(15,10,9)*templeTurn*gauss((z-70)/23.6f,(y+54)/23.6f);
        rgb-=V(11,12,14)*smooth(17,55,z)*gauss(x/52,(y-39)/27.7f)*(1-roll);
        rgb-=V(16,22,27)*gauss((ax-29.f)/12.f,(y+75.94f)/17.6f)*front*(1-roll);
        rgb-=V(15,17,16)*gauss(x/15.4f,(y+90.91f)/9.f)*front*(1-roll);
        rgb-=V(6,12,17)*gauss((ax-22.f)/6.4f,(y+47.1f)/8.1f)*front*(1-roll);
        rgb-=V(9,12,14)*gauss(x/19.f,(y+32.7f)/4.7f)*front*(1-roll);
        rgb-=V(32,25,17)*underCheek*templeTurn;
        float lowerPlane=gauss((z-39.8f)/23.5f,(y+72.7f-.42f*(39.8f-z))/16.8f);
        rgb+=V(23,29,33)*lowerPlane*templeTurn;
        rgb+=V(17,24,28)*gauss((ax-27)/11.9f,(y+62.7f)/11.3f)*front*templeTurn;
        rgb+=V(11,15,17)*gauss((ax-38)/12.9f,(y+80.7f)/10.8f)*front*templeTurn;
        rgb-=V(9,23,27)*gauss((ax-14.7f)/3.33f,(y+34.1f)/5.18f)*front*roll;
        rgb-=V(7,16,17)*gauss((ax-9.7f)/7.55f,(y+33.4f)/4.68f)*front*roll;
        rgb-=V(11,14,14)*gauss((ax-26.3f)/4.2f,(y+77.34f)/14.6f)*front*(1-roll);
        rgb+=V(5,8,9)*gauss((ax-50.7f)/10.6f,(y+21.1f)/8.1f)*front*templeTurn;
        rgb+=V(9,7,7)*front*gauss(x/21.f,(y+60.6f)/24.f)*smooth(.51f,.92f,-head.z.x);
        rgb-=V(11,9,5)*templeTurn*gauss((z-57.f)/20.1f,(y+64.9f)/9.43f);
        rgb-=V(1,10,11)*templeTurn*gauss((z-50.f)/18.3f,(y+45.1f)/7.31f);
        rgb-=V(11,13,17)*roll*gauss((ax-9.41f)/6.5f,(y+35.93f)/2.63f)*front;
        float archSide=gauss((ax-55.5f)/11.3f,(y+25.7f)/12.12f);
        rgb+=V(8,11,15)*archSide*templeTurn;
        rgb+=V(9,14,16)*templeTurn*gauss((z-45.1f)/19.1f,(y+51.6f)/17.3f);
        rgb-=V(21,24,29)*templeTurn*gauss((z-68.4f)/22.3f,(y+71.7f)/8.68f);
        rgb-=V(14,18,19)*templeTurn*gauss((z-34.9f)/30.7f,(y+.4f)/9.31f);
        rgb+=V(9,12,14)*templeTurn*gauss((z-72.f)/16.f,(y+89.2f)/9.8f);
        rgb-=V(9,12,14)*front*gauss((ax-10.32f)/6.7f,(y+31.5f)/1.99f)*(1-turn);
        // The low canopy directs broad light along the tragus and away from
        // the prominence of the cheek. Diminish the cheek bounce on rotation.
        rgb+=V(17,23,26)*gauss((z-24.9f)/14.71f,(y+47.1f+.07f*z)/17.36f)*templeTurn;
        rgb-=V(11,15,19)*gauss((z-57.69f)/24.7f,(y+35.f+.11f*z)/10.43f)*templeTurn;
        rgb+=V(13,18,22)*front*gauss((ax-22.f)/7.44f,(y+50.13f)/13.16f)*turn;
        rgb-=V(7,10,8)*front*gauss((ax-29.1f+.16f*(y+57.8f))/4.26f,(y+68.4f)/13.06f)*(1-turn);
        rgb-=V(11,15,13)*front*gauss((ax-12.7f)/6.41f,(y+86.73f)/9.8f)*(1-turn);
        rgb-=V(9,11,13)*front*gauss((ax-19.3f)/7.81f,(y+88.5f)/7.83f)*turn;
        float rotate=smooth(.08f,.62f,head.z.x);
        float tension=rotate*smooth(9,-26,x)*smooth(5,38,z);
        rgb-=V(17,21,24)*tension*gauss((ax-41.8f)/18.3f,(y+66.2f)/16.71f);
        rgb-=V(12,11,6)*tension*gauss((ax-30.1f+.23f*(y+66.1f))/3.26f,(y+62.7f)/16.83f);
        rgb+=V(11,13,18)*tension*gauss((ax-21.5f)/8.73f,(y+84.6f)/7.45f);
        rgb+=V(7,13,16)*tension*gauss((z-68.6f)/17.21f,(y+88.1f)/9.16f);
        rgb-=V(8,17,24)*rotate*front*gauss((x+3.1f)/12.84f,(y+76.1f)/8.13f);
        if(farCamera)rgb=rgb*V(.865f,.841f,.807f)+V(2,2,3);
        return rgb;
    }
    V shade(V p,V n,V toEye,float occ,float blush)const{
        if(dot(toEye,n)<0)n=-n;
        auto sample=illuminate(p,n,toEye);
        return finish(p,n,occ,blush,sample,sample.fluence);
    }

};
}
