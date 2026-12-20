#pragma once
#include "base.hpp"
// Before the train starts, integrate soft sky visibility over the architecture.
// Each sample is an oblique orthographic light camera in world metres. The map
// only lives while the static geometry is built. No precomputed inputs.
struct Visibility {
    static constexpr int width=2448,height=1416;
    Image<float> depth{width,height};
    float slopeX=0,slopeZ=0;
    V project(V p)const{
        float x=(p.x-slopeX*p.y+33.f)*17.2f;
        float y=(p.z-slopeZ*p.y+14.f)*17.2f;
        return {x,y,p.y};
    }
    void tri(V a,V b,V c){
        float y0=min(a.y,min(b.y,c.y)),y1=max(a.y,max(b.y,c.y));
        int lo=max(0,int(ceilf(y0))),hi=min(height-1,int(floorf(y1)));
        if(lo>hi)return;
        float x0=min(a.x,min(b.x,c.x)),x1=max(a.x,max(b.x,c.x));
        int left=max(0,int(ceilf(x0))),right=min(width-1,int(floorf(x1)));
        if(left>right)return;
        V u=b-a,v=c-a;
        float det=u.x*v.y-v.x*u.y;
        if(fabsf(det)<1e-6f)return;
        float dx=v.y/det,dy=-v.x/det,ex=-u.y/det,ey=u.x/det;
        float dz=dx*u.z+ex*v.z;
        for(int y=lo;y<=hi;++y){
            float w1=(left-a.x)*dx+(y-a.y)*dy;
            float w2=(left-a.x)*ex+(y-a.y)*ey;
            float z=a.z+u.z*w1+v.z*w2;
            int idx=left+y*width;
            for(int x=left;x<=right;++x,++idx){
                if(w1>=-.0001f&&w2>=-.0001f&&w1+w2<=1.0001f)depth.data[idx]=max(depth.data[idx],z);
                w1+=dx;w2+=ex;z+=dz;
            }
        }
    }
    template<class Lots>void light(Lots& lots){
        size_t n=0;
        for(auto& l:lots)if(l.z<67)n+=l.m.vertices.size();
        vector<float> sky(n);
        vector<V> projected;
        constexpr int directions=19;
        for(int k=0;k<directions;++k){
            float phase=.55f+2.39996323f*k;
            float elevation=mix(.26f,2.11f,(k+.5f)/directions);
            slopeX=cosf(phase)*elevation;slopeZ=sinf(phase)*elevation-.44f;
            depth.fill(-100);
            for(auto& l:lots)if(l.z<67){
                projected.resize(l.m.vertices.size());
                for(size_t i=0;i<projected.size();++i)projected[i]=project(l.m.vertices[i].p);
                for(auto t:l.m.faces)tri(projected[t.a],projected[t.b],projected[t.c]);
            }
            size_t i=0;
            for(auto& l:lots)if(l.z<67)for(auto& a:l.m.vertices){
                V p=project(a.p);
                float exposed=1;
                if(p.x>=1&&p.y>=1&&p.x<width-2&&p.y<height-2){
                    int x=int(p.x),y=int(p.y);
                    float l0=mix(smooth(.36f,.062f,depth(x,y)-p.z),smooth(.36f,.062f,depth(x+1,y)-p.z),p.x-x);
                    float l1=mix(smooth(.36f,.062f,depth(x,y+1)-p.z),smooth(.36f,.062f,depth(x+1,y+1)-p.z),p.x-x);
                    exposed=mix(l0,l1,p.y-y);
                }
                sky[i++]+=exposed/directions;
            }
        }
        size_t i=0;
        for(auto& l:lots)if(l.z<67)for(auto& a:l.m.vertices){
            float v=sky[i++];
            float day=.495f+.74f*v;
            float ambient=mix(day,1.f,smooth(49,67,a.p.z));
            a.c*=V(.96f+.04f*v,1.f,1.06f-.07f*v)*ambient;
        }
    }
};
