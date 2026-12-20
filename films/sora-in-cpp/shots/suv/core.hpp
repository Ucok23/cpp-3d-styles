#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <utility>
#include <cstdint>
#include <cassert>
#include <chrono>
#include <cstring>

using std::vector;
using std::min;
using std::max;
using std::clamp;
using u32=uint32_t;
constexpr float pi=3.14159265359f, tau=2*pi;
struct V {
    float x,y,z;
    constexpr V(float v=0):x(v),y(v),z(v){}
    constexpr V(float x_,float y_,float z_):x(x_),y(y_),z(z_){}
    V operator+(V b) const {return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b) const {return {x-b.x,y-b.y,z-b.z};}
    V operator-() const {return {-x,-y,-z};}
    V operator*(V b) const {return {x*b.x,y*b.y,z*b.z};}
    V operator*(float f) const {return {x*f,y*f,z*f};}
    V operator/(float f) const {return *this*(1.f/f);}
    V& operator+=(V b){x+=b.x;y+=b.y;z+=b.z;return *this;}
    V& operator-=(V b){x-=b.x;y-=b.y;z-=b.z;return *this;}
    V& operator*=(float b){x*=b;y*=b;z*=b;return *this;}
};
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
inline V operator*(float f,V a){return a*f;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float norm2(V a){return dot(a,a);}
inline float len(V a){return sqrtf(norm2(a));}
inline V unit(V a){return a*(1.f/sqrtf(norm2(a)+1e-16f));}
inline V perp(V a){return unit(cross(a,fabsf(a.y)>.92f?Z:Y));}
inline V reflect(V eye,V n){return n*(2*dot(n,eye))-eye;}
inline float sq(float a){return a*a;}
inline float sat(float a){return min(1.f,max(0.f,a));}
inline float sm(float t){return t*t*(3-2*t);}
inline float step(float a,float b,float x){return sm(sat((x-a)/(b-a)));}
inline float window(float a,float b,float c,float d,float t){return step(a,b,t)*step(d,c,t);}
template<class T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
template<class T> inline T cubic(T a,T b,T c,T d,float t){
    T m=(c-a)*.5f,n=(d-b)*.5f;
    return b+(m+(((c-b)*3.f-m*2.f-n)+((b-c)*2.f+m+n)*t)*t)*t;
}
template<class T,int N> inline T sample(const T (&p)[N],float t){
    t=clamp(t,0.f,float(N-1));
    int i=min(N-2,int(t));
    return cubic(p[max(0,i-1)],p[i],p[i+1],p[min(N-1,i+2)],t-i);
}
inline float frac(float t){return t-floorf(t);}
inline u32 hash32(u32 n){
    n^=n>>16; n*=0x7feb352d; n^=n>>15; n*=0x846ca68b; n^=n>>16; return n;
}
inline float rand01(u32 n){return (hash32(n)>>8)*5.96046447754e-8f;}
struct RNG {
    u32 n;
    RNG(u32 k):n(k){}
    float f(){n=n*1664525u+1013904223u;return (n>>8)*5.96046447754e-8f;}
    float operator()(float a,float b){return mix(a,b,f());}
    float tri(){float a=f();return a-f();}
    int i(int n){return int(f()*n);}
};
struct Noise {
    static constexpr u32 size=1024,mask=size-1;
    vector<float> values;
    Noise():values(size*size){
        for(u32 i=0;i<values.size();i++)values[i]=rand01(i+22378)-.5f;
    }
    inline float fetch(int i,int j)const{return values[(u32(j)&mask)*size+(u32(i)&mask)];}
    inline float bilerp(int i,int j,float a,float b)const{
        return mix(mix(fetch(i,j),fetch(i+1,j),a),mix(fetch(i,j+1),fetch(i+1,j+1),a),b);
    }
    inline float operator()(float x,float y)const{
        float ix=floorf(x),iy=floorf(y);
        return bilerp(int(ix),int(iy),sm(x-ix),sm(y-iy));
    }
    inline float operator()(V q)const{
        float ix=floorf(q.x),iy=floorf(q.y),iz=floorf(q.z);
        float a=sm(q.x-ix),b=sm(q.y-iy),c=sm(q.z-iz);
        int i=int(ix)+int(iz)*37,j=int(iy)+int(iz)*223;
        return mix(bilerp(i,j,a,b),bilerp(i+37,j+223,a,b),c);
    }
} noise;
inline float fbm(float x,float y,int n=4,float g=.54f){
    float s=0,amp=1;
    for(int k=0;k<n;++k){
        s+=amp*noise(x,y);
        float tmp=x;
        x=x*1.81f+y*.94f+31; y=y*1.81f-tmp*.94f+159;
        amp*=g;
    }return s;
}
struct Basis {
    V x=X,y=Y,z=Z;
    V world(V q)const{return x*q.x+y*q.y+z*q.z;}
    V local(V q)const{return {dot(x,q),dot(y,q),dot(z,q)};}
    Basis rolled(float t)const{
        float a=cosf(t),b=sinf(t);return {x*a+y*b,y*a-x*b,z};
    }
    Basis pitch(float t)const{
        float a=cosf(t),b=sinf(t);return {x,y*a+z*b,z*a-y*b};
    }
    Basis yaw(float t)const{
        float a=cosf(t),b=sinf(t);return {x*a-z*b,y,z*a+x*b};
    }
};
struct Space:Basis {
    V origin;
    Space(Basis b={},V o={}):Basis(b),origin(o){}
    V at(V q)const{return origin+world(q);}
    V from(V q)const{return local(q-origin);}
};
struct Camera:Space {
    int w,h;
    float f,scale;
    float cx=0.f,cy=0.f;
    // A sample through a finite aperture. Shift the entrance pupil and film
    // in opposite directions to keep the subject plane stationary.
    void aperture(float jitterX,float jitterY,float pupilX,float pupilY,float focus){
        origin+=x*pupilX+y*pupilY;
        cx=jitterX+pupilX*f/focus;cy=jitterY-pupilY*f/focus;
    }
    Camera(int width=1280,int height=720,float focal=790):w(width),h(height),f(focal*width/1280.f),scale(width/1280.f){}
    V projectCam(V q)const{
        float inv=1.f/q.z;
        return {w*.5f+cx+f*q.x*inv,h*.5f+cy-f*q.y*inv,inv};
    }
    V project(V p)const{return projectCam(from(p));}
    V ray(float px,float py)const{return world({(px-w*.5f-cx)/f,(h*.5f+cy-py)/f,1});}
};
struct Texel {float iz=0; V a; int tag=0;};
struct Vertex {V p,a;};
struct Buffer {
    int w,h;
    vector<Texel> pix;
    Buffer(int W=0,int H=0):w(W),h(H),pix(w*h){}
    Texel& at(int x,int y){return pix[y*w+x];}
    inline void draw(int x,int y,float z,V a,int tag){
        Texel& t=pix[y*w+x];if(z>t.iz)t={z,a,tag};
    }
    // Projected vertices are x, y, inverse depth. Inputs are divided by z
    // before rasterization to preserve track coordinates on grazing faces.
    void projected(Vertex a,Vertex b,Vertex c,int tag,bool linear=false){
        V u=b.p-a.p,v=c.p-a.p;
        float area=u.x*v.y-u.y*v.x;
        if(fabsf(area)<1.e-6f)return;
        int x0=max(0,int(ceilf(min(a.p.x,min(b.p.x,c.p.x))-.5f))),
            y0=max(0,int(ceilf(min(a.p.y,min(b.p.y,c.p.y))-.5f))),
            x1=min(w-1,int(floorf(max(a.p.x,max(b.p.x,c.p.x))-.5f))),
            y1=min(h-1,int(floorf(max(a.p.y,max(b.p.y,c.p.y))-.5f)));
        if(x1<x0||y1<y0)return;
        if(!linear){a.a*=a.p.z;b.a*=b.p.z;c.a*=c.p.z;}
        float ia=1.f/area;
        V dx{(u.y-v.y)*ia,v.y*ia,-u.y*ia},
          dy{(v.x-u.x)*ia,-v.x*ia,u.x*ia};
        V z{a.p.z,b.p.z,c.p.z};
        for(int y=y0;y<=y1;++y){
            V bary=X+dx*(x0+.5f-a.p.x)+dy*(y+.5f-a.p.y);
            Texel* p=&at(x0,y);
            for(int x=x0;x<=x1;++x,++p,bary+=dx){
                if(min(bary.x,min(bary.y,bary.z))<-.00003f)continue;
                float iz=dot(z,bary);
                if(iz<=p->iz)continue;
                V d=a.a*bary.x+b.a*bary.y+c.a*bary.z;
                *p={iz,linear?d:d/iz,tag};
            }
        }
    }
    void triangle(Camera const& cam,Vertex a,Vertex b,Vertex c,int tag){
        constexpr float cut=.43f;
        if(max(a.p.z,max(b.p.z,c.p.z))<cut)return;
        if(min(a.p.z,min(b.p.z,c.p.z))>=cut){
            projected({cam.projectCam(a.p),a.a},{cam.projectCam(b.p),b.a},{cam.projectCam(c.p),c.a},tag);return;
        }
        Vertex q[4],p[3]={a,b,c}; int n=0;
        for(int i=0;i<3;i++){
            Vertex d=p[i],e=p[(i+1)%3];
            if(d.p.z>=cut)q[n++]=d;
            if((d.p.z>=cut)!=(e.p.z>=cut)){
                float t=(cut-d.p.z)/(e.p.z-d.p.z);
                q[n++]={mix(d.p,e.p,t),mix(d.a,e.a,t)};
            }
        }
        for(int i=0;i<n;i++)q[i].p=cam.projectCam(q[i].p);
        for(int i=2;i<n;i++)projected(q[0],q[i-1],q[i],tag);
    }
    void dot3(V p,float r,V color,int kind=1){
        int xc=int(p.x),yc=int(p.y);
        if(r<=.65f){if(unsigned(xc)<unsigned(w)&&unsigned(yc)<unsigned(h))draw(xc,yc,p.z,color,kind);return;}
        int x0=max(0,int(p.x-r)),x1=min(w-1,int(p.x+r));
        int y0=max(0,int(p.y-r)),y1=min(h-1,int(p.y+r));
        for(int y=y0;y<=y1;y++){
            float d=sq(r)-sq(y+.5f-p.y);
            for(int x=x0;x<=x1;x++)if(sq(x+.5f-p.x)<d)draw(x,y,p.z,color,kind);
        }
    }
    // A rough ellipsoidal cluster. Coarse leaves sit behind the growing
    // tips. Project a broken lobed boundary and a rounded front surface,
    // with the depth of the near needles written into the z buffer.
    void foliage(V p,float r,float invF,V color,int kind,float seed,float recess){
        if(r<1.22f){dot3(p,r,color,kind);return;}
        int x0=max(0,int(p.x-r)),x1=min(w-1,int(p.x+r));
        int y0=max(0,int(p.y-r)),y1=min(h-1,int(p.y+r));
        float dz=r*invF*p.z;
        float inv=1/r,dx=.95f*inv,dy=1.13f*inv;
        for(int y=y0;y<=y1;y++){
            float b=(y+.5f-p.y)*dy;
            for(int x=x0;x<=x1;x++){
                float a=(x+.5f-p.x)*dx;
                float z=1.f-a*a-b*b;
                if(z<-.08f)continue;
                auto& px=at(x,y);
                if(px.iz>p.z+dz*.78f)continue;
                float n=noise(seed+a*3.4f+b*1.7f,b*3.70f-a*.33f);
                float m=noise(seed+a*8.1f,b*8.74f+seed);
                z+=n*.95f+m*.49f;
                if(z<.33f)continue;
                float front=sqrtf(z);
                float invZ=p.z+dz*(front*.64f-recess);
                if(invZ>px.iz){
                    float facet=.77f+.48f*n+.72f*m-.21f*b+.091f*a+.16f*front;
                    px={invZ,color*facet,kind};
                }
            }
        }
    }
    void line(V a,V b,float r0,float r1,V color){
        float length=max(fabsf(b.x-a.x),fabsf(b.y-a.y));
        int samples=max(1,int(ceilf(length/max(.9f,(r0+r1)*.45f))));
        for(int i=0;i<=samples;i++){
            float t=i/float(samples);
            dot3(mix(a,b,t),mix(r0,r1,t),color);
        }
    }
};
