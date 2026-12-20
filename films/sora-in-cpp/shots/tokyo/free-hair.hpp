#pragma once
#include "performance.hpp"

// Low-mass guide locks carry motion across the shoulder. Control positions
// come from the rotating skull and the moving coat, both in the same 3D space.
// Loose fibres share their neighbouring locks' displacement, not their shape.
struct FreeHair {
    static constexpr int spans=9, strips=6;
    struct Chain {
        V rest[spans+1]{},position[spans+1]{},previous[spans+1]{};
        float strength=1;
        void advance(const Performance& p,float side,float u,bool first){
            float t=p.t;
            float angle=side*1.7f+u*13.71f;
            float wave=sinf(3.71f*t-angle);
            float tide=.57f*wave+.43f*sinf(5.13f*t+.71f*angle);
            constexpr float dt=1.f/120.f;
            float vertical=smooth(1547,1567,p.frame)*smooth(1599,1583,p.frame);
            for(int i=0;i<=spans;i++){
                float v=float(i)/spans;
                float curl=sinf(9.1f*v+angle)*v;
                float fall=-11.1f*u+4.11f*curl;
                V neck=p.head((75+17*u+42*v*v+3*curl)*side,32-206*v+fall,32-88*u-71*v);
                V lob=p.torso((88+36*v+11*u+7*curl)*side,33-208*v+fall,-18-54*u-13*v);
                rest[i]=mix(neck,lob,smooth(.31f,1.09f,v));
                if(first||!i){previous[i]=position[i]=rest[i];continue;}
                float k=32-16*v+3*cosf(angle);
                float drag=.88f+.052f*v;
                float wind=1011.f*tide+1341.f*sin(2.1f*t+2.71f*side-4.37f*v);
                V acc=(rest[i]-position[i])*sq(k);
                acc+=V(wind-1153.f*vertical,-1071.f+1513.f*vertical*(1.16f+tide),
                       -691.f+1324.f*sin(3.8f*t-2.34f*v+angle))*v;
                V next=position[i]+(position[i]-previous[i])*drag+acc*(dt*dt);
                previous[i]=position[i];position[i]=next;
            }
            // Limit the extension of each link and feed the correction back
            // into the next step. Near the root the hair is firmly secured.
            for(int cycle=0;cycle<4;cycle++){
                for(int i=1;i<=spans;i++){
                    float base=length(rest[i]-rest[i-1]);
                    V span=position[i]-position[i-1];
                    float r=length(span);
                    float pull=r-clamp(r,.89f*base,1.069f*base);
                    if(abs(pull)<.0001f)continue;
                    V d=span*(pull/max(.01f,r));
                    float amount=i==1?1.f:.56f;
                    position[i]-=amount*d;
                    position[i-1]+=(1-amount)*d;
                }
            }
        }
        V at(float v)const{
            v=clamp01(v);
            V delta=spline(v,position)-spline(v,rest);
            return delta*(.91f/(1.f+.027f*length(delta)));
        }
    };
    Chain trails[2][strips];
    void advance(const Performance& p,bool first){
        for(int s=0;s<2;s++)for(int lane=0;lane<strips;lane++)
            trails[s][lane].advance(p,s?1.f:-1.f,lane/float(strips-1),first);
    }
    V offset(float side,float u,float v)const{
        float f=clamp01(u)*(strips-1);
        int b=min(strips-2,int(f));
        const auto& g=trails[side>0];
        return mix(g[b].at(v),g[b+1].at(v),f-b);
    }
};
