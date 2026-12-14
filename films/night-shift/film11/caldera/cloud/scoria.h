#pragma once
#include "axis.h"
namespace vesuvio {
// A periodic library of folded filaments. Start with several bands of
// continuous random density, strain along the local curl, and transport
// light across the fine shadows before sampling in the large-scale flow.
// Only absorption and a local ratio of incident light are tabulated.
struct Scoria{
    static constexpr int W=128,N=W+1,P=N*N;
    using Pair=cxxext::Float2;
    vector<Pair> f;
    static inline vec noiseAt(V p,int period,int seed){
        int i=floorf(p.x),j=floorf(p.y),k=floorf(p.z),m=period-1;
        float a=sm(p.x-i),b=sm(p.y-j),c=sm(p.z-k);
        auto r=[&](int x,int y,int z){
            return eddy().b[((x&m)+seed)%64+65*(((y&m)+seed*3)%64+65*(((z&m)+seed*7)%64))];
        };
        return blend(blend(blend(r(i,j,k),r(i+1,j,k),a),blend(r(i,j+1,k),r(i+1,j+1,k),a),b),
                     blend(blend(r(i,j,k+1),r(i+1,j,k+1),a),blend(r(i,j+1,k+1),r(i+1,j+1,k+1),a),b),c);
    }
    inline Pair at(V p)const{
        int i=floorf(p.x),j=floorf(p.y),k=floorf(p.z);
        return eight(f.data()+(i&(W-1))+N*(j&(W-1))+P*(k&(W-1)),N,P,p.x-i,p.y-j,p.z-k);
    }
    Scoria():f(P*N){
        for(int z=0;z<N;z++)for(int y=0;y<N;y++)for(int x=0;x<N;x++){
            V p(x%W,y%W,z%W);
            vec warp=noiseAt(p*(4.f/W),4,7);
            V q=p+v3(warp)*3.66f;
            vec a=noiseAt(q*(8.f/W),8,18);
            V s=q+v3(a)*4.38f;
            vec b=noiseAt(s*(16.f/W),16,25);
            V u=s+v3(b)*1.581f;
            vec c=noiseAt(u*(32.f/W),32,6);
            vec d=noiseAt((u+v3(c)*.81f)*(64.f/W),64,15);
            float w=a.x*.68f+b.y*.65f+c.z*.48f+d.w*.31f+.2f*warp.z;
            float r=ss(-1.376f,1.15f,w+.427f*(.73f-abs(b.z+.71f*c.y+.25f*d.x)));
            float rho=.012f+2.87f*r*r;
            f[x+y*N+z*P]=Pair{rho,1.f};
        }
        V toLight(-.898f,.61f,.316f);
        for(int z=0;z<N;z++)for(int y=0;y<N;y++)for(int x=0;x<N;x++){
            auto& q=f[x+y*N+z*P];
            V p(x,y,z);
            float depth=.328f*at(p+toLight*1.7f).x+.236f*at(p+toLight*3.24f).x+
                        .24f*at(p+toLight*5.77f).x+.196f*at(p+toLight*9.13f).x;
            q.y=.113f+1.99f/(.75f+depth*1.88f)-.12f*q.x;
        }
    }
};
inline const Scoria& grit(){static Scoria atlas;return atlas;}
}
