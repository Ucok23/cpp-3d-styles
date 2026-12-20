#pragma once
#include "shot.hpp"
// Orthographic solar footprints for the branch tips that hang over the
// road. A branch is grown in the sun's projection plane. Chassis, roof,
// powder and ground sample that plane at their own projected positions.
struct Boughs {
    static constexpr int scale=42;
    static constexpr int w=17*scale,h=348*scale;
    vector<unsigned char> shade;
    struct P {
        float x,z;
        P operator+(P p)const{return {x+p.x,z+p.z};}
        P operator-(P p)const{return {x-p.x,z-p.z};}
        P operator*(float v)const{return {x*v,z*v};}
        float dot(P p)const{return x*p.x+z*p.z;}
        float len2()const{return dot(*this);}
        P perp()const{return {-z,x};}
    };
    void beam(P a,P b,float ra,float rb,float opacity,float blur){
        P limit{9.f,12.f};
        float cut=max(ra,rb)+blur;
        int x0=max(0,int((min(a.x,b.x)+limit.x-cut)*scale));
        int x1=min(w-1,int((max(a.x,b.x)+limit.x+cut)*scale+1));
        int y0=max(0,int((min(a.z,b.z)+limit.z-cut)*scale));
        int y1=min(h-1,int((max(a.z,b.z)+limit.z+cut)*scale+1));
        P delta=b-a;float inv=1.f/max(.00001f,delta.len2());
        for(int v=y0;v<=y1;v++)for(int u=x0;u<=x1;u++){
            P d=P{u/float(scale),v/float(scale)}-limit-a;
            float frac=sat(d.dot(delta)*inv);
            float r=mix(ra,rb,frac);
            float dsq=(d-delta*frac).len2();
            if(dsq>sq(r+blur))continue;
            float light=step(r+blur,r-blur,sqrtf(dsq));
            auto& value=shade[v*w+u];
            int alpha=int(light*opacity*255.f);
            value=(unsigned char)min(255,max(alpha,int(value))+min(alpha,int(value))*(255-max(alpha,int(value)))/433);
        }
    }
    void limb(float x,float s,float dx,float dz,float breadth,RNG& rnd,float thickness=1.f,float tone=1.f){
        P root{x,s};
        P v{dx,dz},n=v.perp()*(1.f/sqrtf(v.len2()));
        float swell=rnd(-.26f,.26f);
        auto along=[&](float f){return root+v*f+n*(f*(1-f)*swell*4.f);};
        for(int k=0;k<13;k++){
            float t=k/13.f;
            P a=along(t),b=along((k+1)/13.f);
            float w0=thickness*.109f*(1.f-.89f*t);
            beam(a,b,w0,w0*.89f,tone,.073f);
            for(int sd:{-1,1}){
                float grow=rnd(.21f,.92f);
                float size=(1.f-.69f*t)*breadth*rnd(.5f,1.19f);
                P l=a+(b-a)*grow;
                P f=v*rnd(.048f,.24f)+n*(sd*size);
                beam(l,l+f,.032f,.008f,tone*.94f,.073f);
                for(int j=0;j<9;j++){
                    float u=rnd(.28f,1.08f);
                    P base=l+f*u;
                    P tip=base+n*rnd(-.22f,.21f)+v*rnd(.025f,.089f);
                    float weight=rnd(.59f,.94f);
                    float r=rnd(.037f,.144f)*(.98f-.34f*u)*thickness;
                    beam(base,tip,r,r*.57f,tone*weight,.068f+.026f*thickness);
                }
            }
        }
    }
    Boughs():shade(w*h){
        RNG gen(217704321);
        auto branch=[&](float t,float x,float dx,float dz,float breadth,float width,float tone=1.f){
            limb(x,road.distance(t),dx,dz,breadth,gen,width,tone);
        };
        branch(4.26f,1.8f,-3.3f,.69f,1.06f,1.06f);
        branch(4.29f,.15f,-3.86f,1.59f,1.62f,1.17f);
        branch(4.47f,1.57f,-3.77f,.72f,1.28f,1.27f);
        // Sunlight through the lower branches in the hairpin. The width
        // and angle of each bough determine the timing of the highlights.
        for(int i=0;i<23;i++){
            float seconds=8.69f+i*.111f;
            float x=gen(-1.34f,2.01f);
            float reach=gen(-4.8f,-1.46f)-x*.41f;
            if(i==6||i==7||i==16||i==17)x-=1.88f;
            branch(seconds,x,reach,gen(.34f,2.06f),gen(.67f,1.47f),gen(.81f,1.31f),gen(.54f,.98f));
        }
        branch(12.559f,1.87f,-4.62f,.72f,.77f,1.19f);
        branch(12.635f,-.28f,-2.76f,-.44f,.72f,1.04f);
        branch(14.827f,2.1f,-4.6f,1.13f,1.06f,1.29f,.93f);
        branch(14.965f,-1.36f,-5.27f,-.2f,1.38f,1.09f,.72f);
        branch(15.096f,1.91f,-5.12f,1.36f,.97f,1.16f);
        branch(15.098f,.48f,-5.67f,2.61f,.92f,.82f);
        // A fork above the road at the notch. It crosses both the sunlit
        // shoulder and the dust in the gully on the opposite side.
        branch(18.423f,2.16f,-6.55f,-6.16f,1.76f,1.38f);
        branch(18.318f,.81f,-5.42f,-3.70f,1.85f,1.29f);
        branch(18.269f,.54f,-4.89f,-2.86f,1.41f,1.09f,.93f);
        branch(18.411f,1.28f,-3.38f,-1.72f,.73f,.82f,.87f);
        branch(18.773f,2.02f,-4.52f,-.07f,.57f,.81f,.87f);
        branch(18.72f,1.57f,-2.71f,.11f,.49f,.77f,.84f);
        // Sparse fork tips over the inside of the climbing bend.
        branch(19.664f,1.89f,-3.67f,.89f,1.53f,1.09f,.97f);
        branch(19.707f,1.8f,-4.19f,-.23f,1.52f,1.31f,.98f);
        branch(19.778f,2.29f,-4.82f,1.41f,1.28f,1.28f);
        branch(19.914f,1.8f,-4.08f,-.74f,1.54f,1.3f);
        branch(20.057f,.66f,-2.42f,-.21f,.78f,.89f);
        branch(20.163f,1.63f,-3.01f,.33f,.68f,.74f,.81f);
        branch(20.492f,2.71f,-2.71f,.17f,.49f,.59f,.81f);
        branch(20.797f,2.9f,-2.51f,.62f,.63f,.72f,.67f);
        branch(21.025f,2.08f,-3.06f,-1.01f,.46f,.87f);
        branch(21.39f,2.6f,-5.13f,.43f,.71f,1.28f);
        branch(21.443f,2.34f,-3.77f,.17f,.68f,.97f);
        // Higher forks cast smaller disconnected shadows over the left
        // running board and windrow as the back wheels leave the gully.
        branch(18.183f,-.51f,-3.51f,-2.61f,1.37f,.92f,.77f);
        branch(18.158f,.34f,-4.49f,-3.62f,1.29f,.87f,.83f);
        branch(18.354f,.69f,-3.17f,-2.93f,1.02f,.79f,.71f);
        branch(19.619f,.84f,-4.41f,1.17f,1.09f,1.04f,.74f);
        branch(19.848f,1.91f,-3.93f,-1.63f,.77f,.87f,.76f);
        branch(20.17f,.33f,-2.46f,.83f,.83f,.91f,.89f);
    }
    float operator()(float x,float s)const{
        float u=(x+9)*scale,v=(s+12)*scale;
        int i=int(u),j=int(v);
        if(unsigned(i)>=w-1||unsigned(j)>=h-1)return 0;
        const auto* p=shade.data()+j*w+i;
        return mix(mix(float(p[0]),float(p[1]),u-i),mix(float(p[w]),float(p[w+1]),u-i),v-j)/255.f;
    }
} boughs;
