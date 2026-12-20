#pragma once
#include "shot.hpp"

// A curved orthographic solar projection on the station coordinate of
// the pass. Each depth is measured above the local road plane. Both sides
// of the valley, the rock, trunks and individual boughs share one atlas.
struct SunSpace {
    static constexpr int samples=24;   // samples per metre
    static constexpr int W=72*samples,H=394*samples;
    static constexpr float x0=-31.f,s0=-16.f;
    static constexpr float bias=78.f,dScale=320.f;
    using Depth=uint16_t;
    vector<Depth> hard,soft;
    SunSpace():hard(W*H),soft(W*H){}
    struct Projection {
        float u,v,bank;
        Projection(float s){
            V l=sunlight(s);
            u=l.x/l.y;v=l.z/l.y;bank=road.bank(s);
        }
        V at(float x,float s,float h)const{
            float z=h-x*bank;
            return {(x-x0-u*z)*samples,(s-s0-v*z)*samples,(z+bias)*dScale};
        }
    };
    struct Stem {
        Projection proj;
        V right,forward,anchor;
        float s;
        Stem(float station):proj(station),right(road.right(station)),
            forward(road.slope(station)),anchor(road.center(station)),s(station){}
        V point(V p)const{
            V d=p-anchor;
            float z=dot(d,forward);
            return proj.at(dot(d,right),s+z,d.y-z*forward.y);
        }
    };
    static Depth code(float depth){
        return Depth(clamp(depth,1.f,65534.f));
    }
    void triangle(V a,V b,V c){
        V ab=b-a,ac=c-a;
        float area=ab.x*ac.y-ab.y*ac.x;
        if(fabsf(area)<.0001f)return;
        int l=max(0,int(ceilf(min(a.x,min(b.x,c.x))-.5f))),
            r=min(W-1,int(floorf(max(a.x,max(b.x,c.x))-.5f))),
            t=max(0,int(ceilf(min(a.y,min(b.y,c.y))-.5f))),
            d=min(H-1,int(floorf(max(a.y,max(b.y,c.y))-.5f)));
        if(l>r||t>d)return;
        V du=V{ab.y-ac.y,ac.y,-ab.y}/area;
        V dv=V{ac.x-ab.x,-ac.x,ab.x}/area;
        for(int j=t;j<=d;j++){
            V q=X+du*(l+.5f-a.x)+dv*(j+.5f-a.y);
            Depth* p=&hard[j*W+l];
            for(int i=l;i<=r;i++,p++,q+=du){
                if(min(q.x,min(q.y,q.z))<-.0001f)continue;
                *p=max(*p,code(a.z+ab.z*q.y+ac.z*q.z));
            }
        }
    }
    // A tapered cylinder projected in sunlight. Narrow sprays are separate
    // from the opaque depth so that ambient light transmits through them.
    void wood(V a,V b,float ra,float rb,bool leaf=false){
        ra=max(.58f,ra*samples);rb=max(.53f,rb*samples);
        float margin=max(ra,rb);
        int l=max(0,int(min(a.x,b.x)-margin)),r=min(W-1,int(max(a.x,b.x)+margin));
        int t=max(0,int(min(a.y,b.y)-margin)),d=min(H-1,int(max(a.y,b.y)+margin));
        if(l>r||t>d)return;
        float x=b.x-a.x,y=b.y-a.y,z=b.z-a.z;
        float factor=1.f/max(.0001f,x*x+y*y);
        vector<Depth>& grid=leaf?soft:hard;
        for(int j=t;j<=d;j++){
            auto *p=&grid[j*W+l];
            float dy=j+.5f-a.y;
            for(int i=l;i<=r;i++,p++){
                float dx=i+.5f-a.x,u=sat((dx*x+dy*y)*factor);
                if(sq(dx-u*x)+sq(dy-u*y)>sq(mix(ra,rb,u)))continue;
                *p=max(*p,code(a.z+u*z));
            }
        }
    }
    void spray(V p,float r){
        float size=clamp(r*samples,.72f,32.f);
        int l=max(0,int(p.x-size)),h=min(W-1,int(p.x+size));
        int t=max(0,int(p.y-size)),b=min(H-1,int(p.y+size));
        if(l>h||t>b)return;
        Depth q=code(p.z);
        for(int j=t;j<=b;++j){
            float dx2=size*size-sq(j+.5f-p.y);
            auto *a=&soft[j*W+l];
            for(int i=l;i<=h;i++,a++)if(sq(i+.5f-p.x)<dx2)*a=max(*a,q);
        }
    }
    // Approximate solar-disc integration. The radius of the penumbra grows
    // with the distance between the receiver and the intervening material.
    float transmittance(V p,float offset=.066f,float needles=.91f)const{
        float x=p.x-.5f,y=p.y-.5f;
        int i=int(x),j=int(y);
        if(i<5||j<5||i>=W-6||j>=H-6)return 1;
        int idx=i+j*W;
        float limit=p.z+dScale*offset;
        const Depth *stones=&hard[idx],*stems=&soft[idx];
        auto light=[&](int k){
            float dense=step(-3.f,2.f,limit-stones[k]);
            return stems[k]<limit?dense:dense*(1.f-needles);
        };
        auto filter=[&](float u,float v){
            int k=int(floorf(u)),l=int(floorf(v)),p=k+W*l;
            return mix(mix(light(p),light(p+1),u-k),mix(light(p+W),light(p+1+W),u-k),v-l);
        };
        float u=x-i,v=y-j;
        float avg=filter(u,v);
        float elevation=max(float(max(stones[0],stems[0])),float(max(stones[1+W],stems[1+W])))-p.z;
        if(elevation<.91f*dScale&&avg>.99f)return 1.f;
        float r=clamp(.44f+elevation*(.0045f*samples/dScale),.45f,3.3f);
        avg+=filter(u+.92f*r,v+.39f*r)+filter(u-.92f*r,v-.39f*r);
        avg+=filter(u-.39f*r,v+.92f*r)+filter(u+.39f*r,v-.92f*r);
        return .2f*avg;
    }
    float direct(float x,float s,float altitude,float offset=.066f,float needles=.91f)const{
        return transmittance(Projection(s).at(x,s,altitude),offset,needles);
    }
    float atDatum(float x,float s,float h=0)const{
        return transmittance({(x-x0)*samples,(s-s0)*samples,(bias+h)*dScale},.094f,.96f);
    }
} sunSpace;
