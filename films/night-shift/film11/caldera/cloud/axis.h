#pragma once
#include "../base.h"

// World coordinates in metres.  W runs *up* the flow, U along the
// leading edge.  The working volume translates relative to the shore.
namespace vesuvio {
constexpr V upflow(.5270462767f,0,.8498365856f), span(.8498365856f,0,-.5270462767f);
constexpr float touchdown=78.135f,speed=66.375f;
inline float origin(float seconds){return (touchdown-seconds)*speed;}
inline V swath(V p){return {dot(p,span),p.y,dot(p,upflow)};}
inline V world(V p){return p.x*span+p.y*Y+p.z*upflow;}
inline float land(float x,float z){
    float slope=max(0.f,z-21)*.097f;
    float hill=ss(32,114,z)*(.19f*sinf(x*.08f)+.81f*sinf(z*.073f+.91f)+1.32f*sinf(x*.055f+z*.046f));
    float frost=ss(86.f,271.f,abs(x))*(2.73f*sinf(x*.037f-z*.014f)+3.9f*noise(x*.0153f,z*.0213f,51));
    return (8.392f+slope+hill+frost)*ss(4,12,z);
}
inline float shear(float u,float t){
    return 13.f*sinf(.0432f*u-.412f*t)+4.2f*cosf(.133f*u+.57f*t)+3.4f*sinf(.078f*u-1.39f*t);
}
// Broad front runners come down the ravines east of the boathouses.
// Heights of the aquifer gullies are an interpretation, not a survey.
inline float channel(float u,float t){
    float a=(u-151.f+3.8f*t)/73.8f,b=(u-359.f-7.7f*t)/96.4f;
    float c=(u+133.f-4.17f*t)/41.f;
    return 69.f*expf(-a*a)+53.f*expf(-b*b)+23.f*expf(-c*c);
}
inline float at(V p){
    V b=swath(p);
    float t=touchdown-b.z/speed;
    return t+(.49f*shear(b.x,t-71.f)-.88f*channel(b.x,t-71.f))/speed;
}
struct Bank{static float frontZ(float s){return origin(s)/upflow.z;}};
inline float headwind(float x,float t){
    float w=(origin(t+71.f)-x*upflow.x)/upflow.z;
    float u=x*span.x+w*span.z;
    return (.45f*shear(u,t)-channel(u,t)-x*upflow.x-23.f)/upflow.z;
}

using vec=cxxext::Float4;
inline vec v4(V a,float k=0){return {a.x,a.y,a.z,k};}
inline V v3(vec u){return {u[0],u[1],u[2]};}
template<typename T>inline T blend(T a,T b,float f){return a+(b-a)*f;}
template<typename T>inline T four(const T* a,int row,float x,float y){
    return blend(blend(a[0],a[1],x),blend(a[row],a[row+1],x),y);
}
template<typename T>inline T eight(const T* a,int row,int slice,float x,float y,float z){
    return blend(four(a,row,x,y),four(a+slice,row,x,y),z);
}

// Continuous, shared texture of entrained small eddies. Each sample is
// a zero-mean field in three spatial dimensions. Never reseed a frame.
struct Eddies{
    static constexpr int N=64,K=N+1;
    vector<vec> b;
    Eddies():b(K*K*K){
        for(int z=0;z<=N;z++)for(int y=0;y<=N;y++)for(int x=0;x<=N;x++){
            U s=key(x%N,y%N,z%N);
            b[x+K*(y+K*z)]=vec{hash(s)-.5f,hash(s+701)-.5f,hash(s+83)-.5f,hash(s+33)-.5f}*3.368f;
        }
    }
    inline vec field(V p)const{
        int x=floorf(p.x),y=floorf(p.y),z=floorf(p.z);
        float u=p.x-x,v=p.y-y,w=p.z-z;
        u=u*u*(3.f-2.f*u);v=v*v*(3.f-2.f*v);w=w*w*(3.f-2.f*w);
        int i=(x&(N-1))+K*((y&(N-1))+K*(z&(N-1)));
        return eight(b.data()+i,K,K*K,u,v,w);
    }
    inline vec sample(V p)const{
        return field(p)+.552f*field(V(1.26f*p.x+1.801f*p.z,2.2f*p.y,1.801f*p.x-1.26f*p.z));
    }
};
inline const Eddies& eddy(){static const Eddies tex;return tex;}
}
