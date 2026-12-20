#pragma once
// All distances in metres. +z looks down the valley, +y points up.
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <chrono>
#include <vector>
#include <utility>
using std::min, std::max, std::abs, std::vector, std::array;
constexpr float pi=3.14159265359f, tau=2*pi;
constexpr int W=1920,H=1080;
constexpr float focal=2570, eye=1.565f;
inline float sq(float t){return t*t;}
inline int clip(int x,int a,int b){return min(max(x,a),b);}
inline float clip(float x,float a,float b){return min(max(x,a),b);}
inline float sat(float x){return clip(x,0.f,1.f);}
inline float frac(float x){return x-floorf(x);}
inline float herm(float x){return x*x*(3-2*x);}
inline float step(float a,float b,float x){return herm(sat((x-a)/(b-a)));}
inline float gauss(float x){return expf(-x*x);}
inline float ease(float t){return (.5f-.5f*cosf(t*pi));}
inline float lerp(float a,float b,float t){return a+t*(b-a);}
inline float safeSqrt(float x){return sqrtf(max(0.f,x));}
inline float bump(float a,float b,float x){return sat(1.f-sq((x-a)/b));}
struct V{
 float x,y,z;
 constexpr V(float r=0):x(r),y(r),z(r){}
 constexpr V(float a,float b,float c):x(a),y(b),z(c){}
 constexpr V operator-() const {return V(-x,-y,-z);}
 constexpr V operator+(V a) const {return V(x+a.x,y+a.y,z+a.z);}
 constexpr V operator-(V a) const {return V(x-a.x,y-a.y,z-a.z);}
 constexpr V operator*(V a) const {return V(x*a.x,y*a.y,z*a.z);}
 constexpr V operator*(float a) const {return V(x*a,y*a,z*a);}
 constexpr V operator/(float a) const {return (*this)*(1/a);}
 V& operator+=(V a){return *this=*this+a;}
 V& operator-=(V a){return *this=*this-a;}
 V& operator*=(float a){return *this=*this*a;}
};
inline V operator*(float k,V a){return a*k;}
inline V lerp(V a,V b,float k){return a+(b-a)*k;}
inline V vmul(V a,V b){return a*b;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float norm2(V a){return dot(a,a);}
inline float norm(V a){return sqrtf(norm2(a));}
inline V normalized(V a){return a*(1/sqrtf(norm2(a)+1e-22f));}
inline V cross(V a,V b){return V(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
inline V rotXY(V v,float a){float c=cosf(a),s=sinf(a);return {v.x*c-v.y*s,v.x*s+v.y*c,v.z};}
inline V rotXZ(V v,float a){float c=cosf(a),s=sinf(a);return {v.x*c-v.z*s,v.y,v.x*s+v.z*c};}
inline V rotYZ(V v,float a){float c=cosf(a),s=sinf(a);return {v.x,v.y*c-v.z*s,v.y*s+v.z*c};}
inline V slerp(V a,V b,float k){return normalized(lerp(a,b,k));}
inline V gray(float v){return V(v);}
inline V tone(V a){return {clip(a.x,0.f,255.f),clip(a.y,0.f,255.f),clip(a.z,0.f,255.f)};}
inline float lum(V a){return a.x*.25f+a.y*.65f+a.z*.1f;}
struct RGB {
 uint8_t r,g,b;
 RGB()=default;
 explicit RGB(V a){a=tone(a);r=(uint8_t)(a.x+.5f);g=(uint8_t)(a.y+.5f);b=(uint8_t)(a.z+.5f);}
 V get()const{return {(float)r,(float)g,(float)b};}
};
template<typename T>struct Bitmap {
 int w,h;
 vector<T> data;
 Bitmap(int w=0,int h=0):w(w),h(h),data(w*h){}
 void resize(int W,int H){w=W;h=H;data.resize(w*h);}
 void fill(T t){std::fill(data.begin(),data.end(),t);}
 void free(){w=h=0;data.clear();data.shrink_to_fit();}
 T& operator()(int x,int y){return data[y*w+x];}
 const T& operator()(int x,int y)const{return data[y*w+x];}
 const T& bound(int x,int y)const{return data[clip(y,0,h-1)*w+clip(x,0,w-1)];}
 T interp(float x,float y)const{
  x=clip(x,0.f,w-1.001f);y=clip(y,0.f,h-1.001f);int i=(int)x,j=(int)y;
  auto a=data.data()+j*w+i;
  return lerp(lerp(a[0],a[1],x-i),lerp(a[w],a[w+1],x-i),y-j);
 }
};
using Image=Bitmap<V>;
using Grid=Bitmap<float>;
struct Pixel {V c; float z,alpha; Pixel(V c=V(),float z=1e5f):c(c),z(z),alpha(z<9000?1.f:0.f){}};
using Film=Bitmap<Pixel>;
inline uint32_t mixbits(uint32_t u){u=(u^(u>>16))*0x7feb352du;u=(u^(u>>15))*0x846ca68bu;return u^(u>>16);}
inline float unit(uint32_t bits){return (bits>>8)*(1.f/16777216.f);}
inline float rand2(int x,int y,int seed=1){return unit(mixbits((uint32_t)x*0xabe59u+(uint32_t)y*0x76db21au+seed));}
inline float rand3(int x,int y,int z){return unit(mixbits((uint32_t)x*0xabe59u+(uint32_t)y*0x76db21au+(uint32_t)z*1209043u));}
struct Rng {
 uint32_t seed;
 Rng(uint32_t s):seed(s?s:13){}
 uint32_t gen(){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
 float get(){return unit(gen());}
 float signed1(){return 2*get()-1;}
 float between(float a,float b){return lerp(a,b,get());}
 int index(int n){return gen()%n;}
};
inline float noise(float x,float y,int seed=1) {
 int ix=(int)floorf(x),iy=(int)floorf(y);float a=herm(x-ix),b=herm(y-iy);
 return lerp(lerp(rand2(ix,iy,seed),rand2(ix+1,iy,seed),a),lerp(rand2(ix,iy+1,seed),rand2(ix+1,iy+1,seed),a),b);
}
inline float ns(float x,float y,int seed=1){return 2*noise(x,y,seed)-1;}
inline float fb(float x,float y,int N=5,float fall=.5f,int seed=1) {
 float a=1,sum=0;for(int i=0;i<N;i++){
  sum+=a*ns(x,y,seed+i);
  float t=x*1.69f+y*1.115f+2.642f;y=y*1.69f-x*1.115f+17.23f;x=t;a*=fall;
 }return sum;
}
inline float ns3(V p) {
 int x=(int)floorf(p.x),y=(int)floorf(p.y),z=(int)floorf(p.z);
 float a=herm(p.x-x),b=herm(p.y-y),c=herm(p.z-z);
 auto slice=[&](int k){
  return lerp(lerp(rand3(x,y,k),rand3(x+1,y,k),a),lerp(rand3(x,y+1,k),rand3(x+1,y+1,k),a),b);
 };
 return lerp(slice(z),slice(z+1),c)*2-1;
}
template<typename T>inline T cat(T a,T b,T c,T d,float t){
 return b+(c-a+((a*2-b*5+c*4-d)+(b*3-a-c*3+d)*t)*t)*(.5f*t);
}
template<typename T>inline T spline(float x,std::initializer_list<T> knots) {
 int n=(int)knots.size()-1;const T *p=knots.begin();x=clip(x,0.f,(float)n);int i=min(n-1,(int)x);
 return cat(p[max(0,i-1)],p[i],p[i+1],p[min(n,i+2)],x-i);
}
inline float curve(float x,std::initializer_list<float> knots){return spline(x,knots);}
template<typename T>inline T keyed(float x,std::initializer_list<std::pair<float,T>> knots,bool linear=false) {
 auto a=knots.begin(),b=knots.end()-1;
 if(x<=a->first)return a->second;
 if(x>=b->first)return b->second;
 auto p=a;while(x>(p+1)->first)++p;auto q=p+1;
 float dt=q->first-p->first,k=(x-p->first)/dt;
 if(linear)return lerp(p->second,q->second,k);
 auto prev=max(p-(p!=a),a),next=min(q+(q!=b),b);
 T in=(q->second-prev->second)*(dt/(q->first-prev->first)),out=(next->second-p->second)*(dt/(next->first-p->first));
 return lerp(p->second,q->second,herm(k))+(in*(1-k)-out*k)*(k*(1-k));
}
using Key=std::pair<float,float>;
inline float path(float x,std::initializer_list<Key> knots){return keyed<float>(x,knots);}
inline float lin(float x,std::initializer_list<Key> knots){return keyed<float>(x,knots,true);}
inline V path3(float x,std::initializer_list<std::pair<float,V>> knots){return keyed<V>(x,knots);}
struct Camera {
 float frame,seconds,phase,dx,dy,shift,dyPeak,horizon;
 explicit Camera(float f):frame(f),seconds(f/30),phase(f*.1f),dx(path(f,{{0,0},{60,-4},{140,4},{210,15},{300,24}})),
 dy(path(f,{{0,0},{45,-15},{80,-23},{150,-34},{230,-40},{299,-43}})),
 shift(path(f,{{0,0},{50,1},{140,16},{200,27},{299,39}})),
 dyPeak(path(f,{{0,0},{50,-17},{110,-26},{180,-32},{299,-35}})),horizon(669+dy){}
 // Poses are defined at the centre of projection. Aperture and subpixel
 // offsets affect the emitted rays, leaving the world transforms untouched.
 V pupil,sensor;
 float focus=17.f;
 V project(V v)const{
  float k=focal/v.z;
  return V(960+shift+k*v.x,horizon+(eye-v.y)*k,v.z);
 }
 V unproject(float x,float y,float z)const{return V((x-960-shift)*z/focal,eye+(horizon-y)*z/focal,z);}
 V shiftAt(float z)const{return sensor+pupil*(focal*(1/focus-1/z));}
 V image(V p)const{return project(p)+shiftAt(p.z);}
 V point(float x,float y,float z)const{
   V d=shiftAt(z);
   return unproject(x-d.x,y-d.y,z);
 }
 V from()const{return {pupil.x,eye-pupil.y,0};}
 V ray(float x,float y)const{
   return {(x-960-shift-sensor.x)/focal-pupil.x/focus,
           (horizon-y+sensor.y)/focal+pupil.y/focus,1};
 }
};
const V sun=normalized(V(1,.53f,.15f));
struct Timer{
 std::chrono::steady_clock::time_point t=std::chrono::steady_clock::now();
 double elapsed()const{return std::chrono::duration<double>(std::chrono::steady_clock::now()-t).count();}
};
