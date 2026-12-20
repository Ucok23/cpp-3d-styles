#pragma once
// The small single-worker renderer used by both cameras. Units are metres in the town,
// millimetres in the carriage and native pixels at the curved image plane.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <vector>
#include <string>
#include <chrono>
#include <utility>

using std::max;
using std::min;
using std::vector;
using std::array;
using U = uint32_t;
constexpr float PI = 3.14159265359f;
constexpr int W=1280,H=720,N=W*H;
inline float sq(float a){return a*a;}
inline float sat(float v){return std::clamp(v,0.f,1.f);}
inline float fade(float v){return v*v*(3-2*v);}
inline float smooth(float a,float b,float x){return fade(sat((x-a)/(b-a)));}
inline float fract(float x){return x-std::floor(x);}
inline float ga(float a){return std::exp(-a*a);}
inline float ga(float a,float b){return std::exp(-a*a-b*b);}
inline float gxy(float x,float y,float x0,float y0,float w,float h){return ga((x-x0)/w,(y-y0)/h);}
struct V{
    float x=0,y=0,z=0;
    constexpr V()=default;
    constexpr V(float x,float y,float z):x(x),y(y),z(z){}
    constexpr explicit V(float v):x(v),y(v),z(v){}
    V operator-() const{return {-x,-y,-z};}
    V operator+(V b) const{return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b) const{return {x-b.x,y-b.y,z-b.z};}
    V operator*(V b) const{return {x*b.x,y*b.y,z*b.z};}
    V operator*(float b) const{return {x*b,y*b,z*b};}
    V operator/(float b) const{return (*this)*(1/b);}
    V& operator+=(V b){return *this=(*this)+b;}
    V& operator-=(V b){return *this=(*this)-b;}
    V& operator*=(float v){return *this=(*this)*v;}
    V& operator*=(V v){return *this=(*this)*v;}
};
inline V operator*(float b,V a){return a*b;}
inline V cross(V a,V b){return V(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float len(V a){return sqrtf(dot(a,a));}
inline V norm(V a){return a*(1/sqrtf(dot(a,a)+1e-16f));}
inline V vmin(V a,V b){return {min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
inline V vmax(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
template<class T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
template<class T> inline T bez(T a,T b,T c,float t){return mix(mix(a,b,t),mix(b,c,t),t);}
template<class T> inline T bez(T a,T b,T c,T d,float t){return mix(bez(a,b,c,t),bez(b,c,d,t),t);}
inline U hash32(U n){
    n^=n>>16;n*=0x7feb352du;n^=n>>15;n*=0x846ca68bu;n^=n>>16;return n;
}
inline float rnd(U n){return float(hash32(n)>>8)*(1.f/16777216.f);}
struct RNG{
    U n;
    explicit RNG(U seed):n(seed){}
    float operator()(){return rnd(n++);}
    float operator()(float a,float b){return mix(a,b,(*this)());}
    int pick(int num){return int((*this)()*num);}
    bool chance(float p){return (*this)()<p;}
};
inline float noise(float x,float y){
    int i=std::floor(x),j=std::floor(y);
    U n=U(i)+U(j)*532307u;
    float dx=fade(x-i),dy=fade(y-j);
    return mix(mix(rnd(n),rnd(n+1),dx),mix(rnd(n+532307),rnd(n+532308),dx),dy);
}
inline float fbm(float x,float y,int steps=5){
    float f=0,k=.5f;
    for(int j=0;j<steps;++j){
        f+=k*noise(x,y);
        float t=x;
        x=1.73f*x+1.07f*y+714.85f;
        y=1.73f*y-1.07f*t+.7f;
        k*=.53f;
    }
    return f;
}
// C1 interpolator for sparse measured shot landmarks, with clamped ends.
struct Key{float t,v;};
inline float through(float f,std::initializer_list<Key> keys){
    auto a=keys.begin(),b=keys.end()-1;
    if(f<=a->t)return a->v;
    if(f>=b->t)return b->v;
    auto l=a;
    while(l[1].t<f)++l;
    auto r=l+1;
    auto p=(l==a?l:l-1),q=(r==b?r:r+1);
    float span=r->t-l->t,t=(f-l->t)/span;
    float d0=(r->v-p->v)*span/(r->t-p->t);
    float d1=(q->v-l->v)*span/(q->t-l->t);
    return mix(l->v,r->v,fade(t))+t*(1-t)*((1-t)*d0-t*d1);
}
template<class T> struct Image {
    int w,h;
    vector<T> data;
    Image(int w=W,int h=H):w(w),h(h),data(w*h){}
    T& operator()(int x,int y){return data[x+w*y];}
    const T& operator()(int x,int y)const{return data[x+w*y];}
    T sample(float x,float y)const{
        x=std::clamp(x,0.f,float(w-1)-.001f);y=std::clamp(y,0.f,float(h-1)-.001f);
        int i=int(x),j=int(y);
        auto p=data.data()+i+j*w;
        x-=i;y-=j;
        return mix(mix(p[0],p[1],x),mix(p[w],p[w+1],x),y);
    }
    void fill(T c){std::fill(data.begin(),data.end(),c);}
};
using RGB=Image<V>;
// The optional surface ordinate is zero for plaster, negative for the
// various glazing and metal finishes, positive for a roof's tile coordinate.
// Rasterize it divided by distance for perspective-correct interpolation.
struct Node{V p,c;float finish=0,crossfall=0;};
struct Triangle{U a,b,c;};
struct Mesh{
    vector<Node> vertices;
    vector<Triangle> faces;
    U add(V p,V c){vertices.push_back({p,c});return vertices.size()-1;}
    void tri(U a,U b,U c){faces.push_back({a,b,c});}
    void quad(U a,U b,U c,U d){tri(a,b,c);tri(a,c,d);}
    void tri(V a,V b,V c,V col){tri(add(a,col),add(b,col),add(c,col));}
    void quad(V a,V b,V c,V d,V col){quad(add(a,col),add(b,col),add(c,col),add(d,col));}
    void shade(V a,V b,V c,V d,V ca,V cb,V cc,V cd){quad(add(a,ca),add(b,cb),add(c,cc),add(d,cd));}
    template<class F> void grid(int nx,int ny,F fn){
        U start=vertices.size();
        for(int j=0;j<=ny;++j)for(int i=0;i<=nx;++i){
            Node v=fn(float(i)/nx,float(j)/ny);
            U n=add(v.p,v.c);vertices[n].finish=v.finish;vertices[n].crossfall=v.crossfall;if(i&&j)quad(n-nx-2,n-nx-1,n,n-1);
        }
        (void)start;
    }
};
struct Raster{
    Raster(int w=W,int h=H):rgb(w,h),invZ(w,h){}
    RGB rgb;
    Image<float> invZ;
    Image<float> finish{1,1},crossfall{1,1};
    vector<Node> projected;
    float jitterX=.5f,jitterY=.5f;
    void clear(V back={}){
        rgb.fill(back);invZ.fill(-1);
    }
    // Pixel-centre samples in screen space with reciprocal camera distance for visibility.
    // Intersect scanlines for very long, narrow triangles such as wires and eyelashes.
    void tri(Node A,Node B,Node C){
        const int W=rgb.w,H=rgb.h;
        V a=A.p,b=B.p,c=C.p;
        if(a.z<=0||b.z<=0||c.z<=0)return;
        float y0=min(a.y,min(b.y,c.y)),ym=max(a.y,max(b.y,c.y));
        if(y0>=H||ym<0)return;
        float x0=min(a.x,min(b.x,c.x)),xm=max(a.x,max(b.x,c.x));
        if(x0>=W||xm<0)return;
        int lo=max(0,int(std::ceil(y0-jitterY))),hi=min(H-1,int(std::floor(ym-jitterY)));
        int left=max(0,int(std::ceil(x0-jitterX))),right=min(W-1,int(std::floor(xm-jitterX)));
        if(lo>hi||left>right)return;
        V u=b-a,v=c-a;
        float det=u.x*v.y-v.x*u.y;
        if(fabsf(det)<1e-7f)return;
        float dx=v.y/det,dy=-v.x/det,ex=-u.y/det,ey=u.x/det;
        float dz=dx*u.z+ex*v.z;
        float ds=B.finish-A.finish,dt=C.finish-A.finish;
        float dsx=dx*ds+ex*dt;
        float dr=B.crossfall-A.crossfall,du=C.crossfall-A.crossfall;
        float drx=dx*dr+ex*du;
        const bool hasFinish=finish.w>1,hasTile=crossfall.w>1;
        V dc=B.c-A.c,ec=C.c-A.c;
        V gradient=dc*dx+ec*ex;
        for(int y=lo;y<=hi;++y){
            float fy=y+jitterY;
            int l=left,r=right;
            if(right-left>=8){
                float l0=xm,r0=x0;
                auto xedge=[&](V p,V q){
                    if((p.y<=fy&&q.y>fy)||(p.y>fy&&q.y<=fy)){
                        float xx=p.x+(q.x-p.x)*(fy-p.y)/(q.y-p.y);
                        l0=min(l0,xx);r0=max(r0,xx);
                    }
                };
                xedge(a,b);xedge(b,c);xedge(c,a);
                l=max(l,int(std::ceil(l0-jitterX-.0003f)));
                r=min(r,int(std::floor(r0-jitterX+.0003f)));
                if(l>r)continue;
            }
            float fx=l+jitterX;
            float w1=(fx-a.x)*dx+(fy-a.y)*dy;
            float w2=(fx-a.x)*ex+(fy-a.y)*ey;
            float z=a.z+u.z*w1+v.z*w2;
            float t=A.finish+ds*w1+dt*w2;
            float v0=A.crossfall+dr*w1+du*w2;
            V col=A.c+dc*w1+ec*w2;
            int idx=l+y*W;
            if(right-left>=8){
                for(int x=l;x<=r;++x,++idx){
                    if(z>=invZ.data[idx]){
                        invZ.data[idx]=z;rgb.data[idx]=col;
                        if(hasFinish)finish.data[idx]=t;
                        if(hasTile)crossfall.data[idx]=v0;
                    }
                    col+=gradient;z+=dz;t+=dsx;v0+=drx;
                }
            } else {
                for(int x=l;x<=r;++x,++idx){
                    if(w1>=-1e-5f&&w2>=-1e-5f&&w1+w2<=1.00001f&&z>=invZ.data[idx]){
                        invZ.data[idx]=z;rgb.data[idx]=col;
                        if(hasFinish)finish.data[idx]=t;
                        if(hasTile)crossfall.data[idx]=v0;
                    }
                    w1+=dx;w2+=ex;col+=gradient;z+=dz;t+=dsx;v0+=drx;
                }
            }
        }
    }
    template<class Projector>void draw(const Mesh& m,Projector proj){
        projected.resize(m.vertices.size());
        for(size_t i=0;i<m.vertices.size();++i)projected[i]=proj(m.vertices[i]);
        for(auto t:m.faces)tri(projected[t.a],projected[t.b],projected[t.c]);
    }
};
// A compact separable lens diffusion filter. Data stays floating point until the encoder.
inline void blur(const RGB& src,RGB& tmp,RGB& dst,int rx,int ry){
    int w=src.w,h=src.h;
    float ix=1.f/(2*rx+1),iy=1.f/(2*ry+1);
    for(int y=0;y<h;++y){
        V s=src(0,y)*(rx+1);
        for(int i=1;i<=rx;++i)s+=src(i,y);
        for(int x=0;x<w;++x){tmp(x,y)=s*ix;s+=src(min(w-1,x+rx+1),y)-src(max(0,x-rx),y);}
    }
    vector<V> sums(w);
    for(int x=0;x<w;++x){
        sums[x]=tmp(x,0)*(ry+1);
        for(int j=1;j<=ry;++j)sums[x]+=tmp(x,j);
    }
    for(int y=0;y<h;++y)for(int x=0;x<w;++x){
        dst(x,y)=sums[x]*iy;
        sums[x]+=tmp(x,min(h-1,y+ry+1))-tmp(x,max(0,y-ry));
    }
}
