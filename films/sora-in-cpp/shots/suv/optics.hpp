#pragma once
#include "dust.hpp"

struct Sample {V rgb;float z;int kind;};
inline V bounded(V c){return {clamp(c.x,0.f,255.f),clamp(c.y,0.f,255.f),clamp(c.z,0.f,255.f)};}
struct Optics {
    int w,h,aa;
    vector<Sample> scene;
    vector<V> film,integral;
    vector<float> flare;
    Optics(int w_,int h_,int aa_):w(w_),h(h_),aa(aa_),scene(w*h),film(w*h),integral(w*h),flare(w*h){}
    void shade(Shot const& sh,Buffer const& g,Truck const& car){
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            V tone;
            float near=0;int tag=EMPTY;bool movingShadow=false;
            for(int j=0;j<aa;j++)for(int i=0;i<aa;i++){
                int u=x*aa+i,v=y*aa+j;
                auto const& p=g.pix[v*g.w+u];
                V ray=sh.cam.ray(u+.5f,v+.5f);
                V color;
                if(p.iz>near){near=p.iz;tag=p.tag;}
                if(p.tag>=PAINT)color=car.paint(sh.cam.origin+ray/p.iz,p.a,p.tag);
                else if(p.tag==EARTH||p.tag>=SCHIST)color=groundColor(p.a,sh.cam.origin+ray/p.iz,sh,car,movingShadow,p.tag);
                else if(p.tag==BRUSH)color=p.a;
                else if(p.tag==FIR||p.tag==SAGE)color=clusterTint(p.a,sh.cam.origin+ray/p.iz,p.tag,1.f/p.iz);
                else color=skyline(ray);
                if(p.iz>0&&p.iz<.035f)color=mix(color,V(105,139,188),.019f*step(.035f,.007f,p.iz));
                if(p.tag==BRUSH||p.tag==SAGE||p.tag==FIR){
                    float green=step(11.f,68.f,color.y);
                    float light=step(184.f,112.f,color.y);
                    V treated=(color-V(6.7f,8.1f,7.6f))*(1.11f+.15f*green);
                    color=mix(color,treated,light);
                }
                tone+=irradiance(color);
            }
            float dz=near>0?1.f/near:730.f;
            if(tag==EARTH&&movingShadow)tag=SHADOW;
            scene[y*w+x]={tone/(aa*aa),dz,tag};
        }
    }
    // Resolve the small residual motion within one shutter interval.
    // The major changes in visibility, parallax, highlights and dust are
    // integrated from independent scene renders at different sub-times.
    void expose(Shot const& sh,Truck const& truck,float halfTime=.0051f,int count=1,int sample=0){
        Shot before(sh.t-halfTime,w,h),after(sh.t+halfTime,w,h);
        Plume plume(sh,truck);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int index=y*w+x;
            auto const& sm=scene[index];
            V ray=sh.cam.ray(aa*(x+.5f),aa*(y+.5f));
            V p=sh.cam.origin+ray*sm.z;
            V accum=sm.rgb;
            if(sm.kind<PAINT&&sm.kind!=SHADOW){
                V a=before.cam.project(p),b=after.cam.project(p);
                float dx=b.x-a.x,dy=b.y-a.y;
                float width=sqrtf(dx*dx+dy*dy);
                int taps=min(27,int(width*.83f+.59f));
                if(taps>=2){
                    V sum;
                    float weight=0;
                    for(int j=0;j<taps;j++){
                        float q=(j+.5f)/taps-.5f;
                        int u=clamp(int(x+.5f+dx*q),0,w-1),v=clamp(int(y+.5f+dy*q),0,h-1);
                        auto const& other=scene[v*w+u];
                        if(other.kind>=PAINT||other.kind==SHADOW)continue;
                        float e=1.f-.41f*q*q;
                        sum+=other.rgb*e;weight+=e;
                    }
                    if(weight>0)accum=sum/weight;
                }
            }
            if(y>h*.32f)accum=plume.tint(accum,ray,sm.z,aa*x+aa/2,aa*y+aa/2);
            if(!sample)integral[index]=accum;
            else integral[index]+=accum;
            if(sample+1!=count)continue;
            accum=record(integral[index]/count);
            film[index]=accum;
            flare[index]=max(0.f,(accum.x+2.f*accum.y+accum.z)*.25f-175.f);
        }
    }
    // Short separable diffusion in the lens. Edge contrast is deliberately
    // preserved on the black roof tubing, while the road blooms gently.
    void finish(vector<unsigned char>& out,int frame){
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=y*w+x;
            int L=x?i-1:i,R=x+1<w?i+1:i,U=y?i-w:i,D=y+1<h?i+w:i;
            // At the focus plane the finite entrance pupil already
            // integrates the vehicle contours. Scattering broadens the
            // line-spread function in the distant, hazy timber.
            float focus=scene[i].kind>=PAINT?1.f:0.f;
            float air=step(12.f,51.f,scene[i].z);
            float radius=mix(.103f+.084f*air,.022f,focus);
            V soft=(film[L]+film[R]+film[U]+film[D])*.193f;
            soft+=(film[y?L-w:L]+film[y?R-w:R]+film[y+1<h?L+w:L]+film[y+1<h?R+w:R])*.057f;
            V c=mix(film[i],soft,radius*4.1f);
            float glow=0;
            for(int j=-2;j<=2;j++)for(int k=-2;k<=2;k++){
                int u=clamp(x+k*3,0,w-1),v=clamp(y+j*3,0,h-1);
                glow+=flare[v*w+u];
            }
            c+=V(1,.95f,.87f)*(glow*.0028f);
            float d=sq((x+.5f)/w-.5f)+sq((y+.5f)/h-.5f);
            float vig=1.041f-.25f*d-.21f*d*d;
            c*=vig;
            float grit=(rand01(u32(i)+u32(frame)*2339901u)-.5f)*2.15f;
            c+=V(grit+.42f);
            c=bounded(c);
            auto d8=&out[i*3];d8[0]=c.x;d8[1]=c.y;d8[2]=c.z;
        }
    }
};
