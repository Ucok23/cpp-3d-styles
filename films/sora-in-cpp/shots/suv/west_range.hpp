#pragma once
#include "ground.hpp"

// Three separate ranges are visible over the last bend. The nearest falls
// steeply through the frame. Crags on the blue divide peek over it. Height
// is taken in the same world as the camera, so the saddles have parallax.
struct WestRange {
    struct Crest {
        float x,z,dz,fall,amplitude,stepSize;
        int rows,cols,first;
        V soil;
    };
    struct Tree {V p;float h,w;V color;};
    vector<Crest> peaks;
    vector<Vertex> terrain;
    vector<Tree> fringe;
    static float crossSection(int layer,float q){
        constexpr float north[]={-614,-579,-548,-512,-495,-505,-527,-557,-531,-506,-481,-473,-477,-495,-514,-523,-540,-596,-612,-586,-571,-540};
        constexpr float blue[]={-303,-311,-323,-338,-348,-327,-318,-331,-344,-356,-383,-439,-460,-493,-508,-530,-520};
        constexpr float near[]={-126,-138,-144,-165,-176,-199,-213,-229,-248,-271,-288,-299,-327,-365,-400};
        return layer==0?sample(north,q):(layer==1?sample(blue,q):sample(near,q));
    }
    // A wooded promontory directly below the snags. Soft rolls of soil
    // give way to the talus on its outer face.
    static V saddle(float x,float z){
        float crest=304.f-.214f*x+9.4f*noise(.043f*x,76);
        float q=x+71.f,t=z-crest;
        float rough=fbm(.086f*x,.067f*z,5,.61f);
        float high=-33.8f+q*.58f-.0061f*q*q;
        high-=.43f*fabsf(t);
        high-=step(-52.f,-33.f,x)*.89f*max(0.f,x+55.f);
        high+=rough*5.05f+.81f*noise(x*.52f,z*.63f);
        return {x,high,z};
    }
    WestRange(){
        peaks={{-2240.f,300.f,80.f,.58f,21.f,7.9f,234,71,0,{68,82,113}},
               {-1250.f,240.f,55.f,.73f,17.f,5.74f,207,63,0,{49,57,72}},
               {-588.f,142.f,42.f,.83f,11.8f,2.62f,221,76,0,{39,39,32}}};
        RNG random(13786);
        for(int k=0;k<3;k++){
            Crest& q=peaks[k];
            q.first=int(terrain.size());
            for(int j=0;j<q.rows;j++){
                float z=q.z+q.stepSize*j;
                float u=(z-q.z)/q.dz;
                float rush=fbm(u*.63f,147*k+46,5,.53f);
                float crest=q.x+q.amplitude*3.6f*rush;
                float center=crossSection(k,u)+q.amplitude*.22f*noise(u*4.1f,12.f);
                for(int i=0;i<q.cols;i++){
                    float run=(i-7)*q.stepSize;
                    float x=crest+run;
                    float strike=run*.012f;
                    float erosion=fbm(strike+.09f*u,u*1.88f+.19f*strike,5,.61f);
                    float shrink=step(.14f,2.68f,strike);
                    float scour=step(.41f,.023f,fabsf(erosion));
                    float channel=step(.117f,.039f,fabsf(noise(strike*.9f,u*.95f+.61f*strike)));
                    float relief=q.amplitude*(.94f*erosion-.11f*scour-.67f*channel);
                    float wave=run*.0082f;
                    float ledge=step(.048f,.007f,fabsf(noise(u*3.73f,wave*1.44f)));
                    float y=center-fabsf(run)*q.fall+relief*shrink+q.amplitude*.049f*ledge;
                    float dry=step(.17f,.031f,fabsf((u-3.89f)+.31f*wave+.31f*erosion))
                             *window(-.12f,.1f,.92f,1.61f,wave);
                    float green=fbm(run*.25f,z*.29f,4,.52f);
                    float damp=step(.17f,.029f,fabsf(erosion+.2f*green));
                    float grain=(k==0?6.f:k==1?13.f:22.f)*green;
                    V tint=q.soil;
                    if(k==0){
                        tint+=V(16,17,24)*step(5.1f,10.4f,u);
                        tint+=V(62,48,36)*(dry*(.78f+.44f*green+.24f*erosion));
                        tint+=V(23,24,24)*step(7.37f,12.43f,u);
                    }
                    tint+=V(1,.98f,.94f)*(grain+17.f*erosion-damp*6.7f+.7f*ledge);
                    V position{x,y,z};
                    terrain.push_back({position,tint});
                    if(k&&i>=7&&random.f()<(k==2?.79f:.64f)){
                        float h=random(2.7f,8.8f);
                        if(i<10)h*=.72f;
                        float wind=random(.083f,.181f);
                        V color=tint*random(.71f,1.29f)+V(2,4.4f,1);
                        fringe.push_back({position-Y*1.06f,h,wind,color});
                    }
                }
            }
        }
        Crest spur={-161.f,257.f,0,0,0,1.15f,132,112,int(terrain.size()),{28,28,21}};
        peaks.push_back(spur);
        for(int j=0;j<spur.rows;j++)for(int i=0;i<spur.cols;i++){
            float x=spur.x+i*spur.stepSize,z=spur.z+j*spur.stepSize;
            V p=saddle(x,z);
            float soil=.86f+.97f*noise(x*.49f,z*.41f)+.39f*noise(x*.19f,z*.08f);
            V color=spur.soil*soil+V(1,3,5);
            terrain.push_back({p,color});
            if(random.f()<.21f){
                float h=random(3.91f,10.43f)+3.4f*noise(x*.48f,z*.27f);
                h*=.66f+.14f*step(-39.f,-67.f,x);
                if(z<281.f)h*=.57f;
                V hue=V(20,23,14)*random(.54f,1.07f)+V(1,1,4);
                fringe.push_back({p-Y*2.17f,h,random(.094f,.19f),hue});
            }
        }
    }
    void render(Camera const& cam,Buffer& g)const{
        for(auto& range:peaks){
            int n=range.cols,first=range.first;
            vector<Vertex> a(n),b(n);
            for(int row=0;row<range.rows;row++){
                for(int col=0;col<n;col++){
                    auto p=terrain[first+row*n+col];
                    p.p=cam.from(p.p);b[col]=p;
                    if(!col||!row)continue;
                    if(p.p.z<12.f||fabsf(p.p.x)>.87f*p.p.z+72.f||fabsf(p.p.y)>.49f*p.p.z+53.f)continue;
                    g.triangle(cam,a[col-1],a[col],b[col],BRUSH);
                    g.triangle(cam,a[col-1],b[col],b[col-1],BRUSH);
                }
                a.swap(b);
            }
        }
        V up=cam.local(Y);
        for(auto const& t:fringe){
            V p=cam.from(t.p);
            if(p.z<36||fabsf(p.x)>.816f*p.z+6.f||fabsf(p.y)>.468f*p.z+t.h)continue;
            V stem=up*t.h;
            V root=cam.projectCam(p),tip=cam.projectCam(p+stem);
            float width=cam.f*root.z*t.h*t.w;
            if(width<1.1f){
                g.line(root,tip,max(.43f,width),.178f,t.color);
                continue;
            }
            // On the nearer promontory these are 3D rangy cedars.
            // The slope breaks through between the crowns. Lower branches
            // die off first along the exposed northern edge.
            u32 seed=hash32(93u+u32(int(t.p.x*364.f)+int(t.p.z*959.f)));
            RNG rng(seed);
            float age=rng(.11f,.37f),lean=rng(-.13f,.037f);
            V base=p;
            V axis=cam.local(unit(V(lean,1.f,rng(-.07f,.07f))))*t.h;
            V a0=cam.projectCam(base),a1=cam.projectCam(base+axis);
            g.line(a0,a1,max(.34f,width*.103f),.12f,t.color*.64f);
            int n=width>3.1f?19:11;
            float phase=rng(0,tau);
            for(int i=0;i<n;i++){
                float u=age+(1.f-age)*((i+rng(.13f,.84f))/n);
                float size=t.h*t.w*powf(1.f-u,.65f)*rng(.79f,1.54f);
                float w=max(.29f,width*(1.f-u)*.47f);
                float lum=.76f+.297f*u+.53f*rng.tri();
                V m=base+axis*u;
                for(int k=0;k<3;k++){
                    float az=phase+k*(tau/3)+rng.tri()*.49f;
                    V limb=cam.local(V(cosf(az),rng(-.46f,.193f),sinf(az)))*size*rng(.66f,1.14f);
                    V q=cam.projectCam(m+limb);
                    V c=t.color*(lum*(1.f+.29f*sinf(az)));
                    g.line(cam.projectCam(m),q,w,.187f,c);
                    if(width>3.f){
                        V bud=m+limb*.67f;
                        g.line(cam.projectCam(bud),cam.projectCam(bud+limb*.16f+up*size*.294f),
                               w*.67f,.116f,c*1.16f);
                    }
                }
                phase+=2.39996f;
            }
        }
    }
};
