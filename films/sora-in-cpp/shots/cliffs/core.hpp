#pragma once
// World coordinates in metres: X along the bluff, Y inland, Z up.
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <utility>
#include <chrono>
using std::vector;
using std::min;
using std::max;
using u32=uint32_t;
constexpr float PI=3.14159265358979323846f;
constexpr float TAU=2.f*PI;
inline float sq(float a){return a*a;}
inline float cub(float a){return a*a*a;}
inline float sat(float a){return max(0.f,min(a,1.f));}
inline float cubic(float x){return (3-2*x)*x*x;}
inline float S(float l,float h,float x){return cubic(sat((x-l)/(h-l)));}
inline float bell(float x){return sq(sat(1.f-x*x));}
inline float frac(float x){return x-floorf(x);}
inline float gate(float x,float lo,float hi,float d=1){return S(lo-d,lo,x)*S(hi+d,hi,x);}
inline float pulse(float x,float mid,float rad){return bell((x-mid)/rad);}
template<class V> inline V mix(V a,V b,float t){return a+(b-a)*t;}
template<class V> inline V spline(V a,V b,V c,V d,float t){
 return b+((c-a)+((a*2.f-b*5.f+c*4.f-d)+(b*3.f-a-c*3.f+d)*t)*t)*(.5f*t);
}
struct V{
 float x,y,z;
 V()=default;
 constexpr V(float X,float Y,float Z):x(X),y(Y),z(Z){}
 explicit constexpr V(float x):x(x),y(x),z(x){}
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator*(float b)const{return {x*b,y*b,z*b};}
 V operator/(float b)const{return (*this)*(1.f/b);}
 V& operator+=(V b){return *this=*this+b;}
 V& operator-=(V b){return *this=*this-b;}
 V& operator*=(float b){return *this=*this*b;}
};
inline V operator*(float x,V a){return a*x;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline V xy(V a){return {a.x,a.y,0};}
inline float len2(V a){return dot(a,a);}
inline float len(V a){return sqrtf(dot(a,a));}
inline V norm(V a){return a*(1.f/sqrtf(dot(a,a)+1.e-20f));}
inline float spot(V p,float x,float y,float rx,float ry){return sq(sat(1-sq((p.x-x)/rx)-sq((p.y-y)/ry)));}
inline V clamped(V c){return {max(0.f,min(255.f,c.x)),max(0.f,min(255.f,c.y)),max(0.f,min(255.f,c.z))};}
constexpr V up{0,0,1};
constexpr V white{1,1,1};
inline u32 hash32(u32 x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;}
inline float randf(u32 x){return float(hash32(x)>>8)*(1.f/(1<<24));}
struct Dice{
 u32 i;
 float pick(){return randf(i++);}
 float range(float a,float b){return mix(a,b,pick());}
};
constexpr int NT=512, NM=NT-1;
struct Field{
 float d[NT+1][NT+1];
 Field(){
  for(int i=0;i<=NT;i++)for(int j=0;j<=NT;j++)d[i][j]=2*randf((i&NM)*NT+(j&NM)+71)-1;
 }
 inline float noise(float x,float y)const{
  float x0=floorf(x),y0=floorf(y);
  int u=int(x0)&NM,v=int(y0)&NM;
  float a=cubic(x-x0),b=cubic(y-y0);
  return mix(mix(d[v][u],d[v][u+1],a),mix(d[v+1][u],d[v+1][u+1],a),b);
 }
 inline float noise(V p)const{
  float k=floorf(p.z),x=p.x+37*k,y=p.y+109*k;
  return mix(noise(x,y),noise(x+37,y+109),cubic(p.z-k));
 }
}field;
inline float N(float x,float y){return field.noise(x,y);}
inline float N(V p){return field.noise(p);}
inline float fb(float x,float y,int n=4){
 float v=0,a=.65f;
 for(int i=0;i<n;i++){
  v+=a*N(x,y);a*=.55f;
  float q=1.75f*x+1.12f*y;
  y=-1.12f*x+1.75f*y+34.7f;x=q+87.21f;
 }
 return v;
}
inline float fb(V p,int n=4,float r=.52f){
 float v=0,a=.62f;
 for(int i=0;i<n;++i){
  v+=a*N(p);a*=r;
  p={1.7f*p.y+1.19f*p.z+34,-1.19f*p.y+1.7f*p.z-17,p.x*2.047f+94};
 }
 return v;
}
inline float ridges(float a){return fabsf(frac(a+.5f)-.5f);}
inline float atan_step(float x){return x/(1+fabsf(x));}
struct Stopwatch {
 using clock=std::chrono::steady_clock;
 clock::time_point t=clock::now();
 double sec()const{return std::chrono::duration<double>(clock::now()-t).count();}
};
struct Camera{
 int w,h;
 float f;
 V o,F,R,U;
 Camera(float t,int W,int H):w(W),h(H){
  // Five manually registered views of the lighthouse, reefs, right stack and winding road.
  struct Key{V pos;float yaw,tilt;};
  const Key k[]={
   {{0,0,80},0,.300564f},
   {{46.111f,3.472f,81.939f},.15991f,.30708f},
   {{87.555f,17.619f,81.690f},.31776f,.30791f},
   {{125.457f,39.057f,81.053f},.48566f,.30654f},
   {{157.864f,68.034f,77.475f},.66349f,.29463f}
  };
  auto curve=[&](auto member){
   float s=sat(t)*4;int i=min(3,int(s));
   auto b=k[i].*member,c=k[i+1].*member;
   auto a=i?k[i-1].*member:b*3.f-c*3.f+k[2].*member;
   auto d=i<3?k[i+2].*member:c*3.f-b*3.f+k[2].*member;
   // Keep the end acceleration continuous.
   return spline(a,b,c,d,s-i);
  };
  o=curve(&Key::pos);float y=curve(&Key::yaw),p=curve(&Key::tilt);
  f=1746.419f*w/1920.f;
  R={cosf(y),sinf(y),0};
  F={-sinf(y)*cosf(p),cosf(y)*cosf(p),-sinf(p)};
  U=cross(R,F);
 }
 V project(V p)const{
  V q=p-o;
  float z=dot(F,q),r=f/max(.1f,z);
  return {w*.5f+dot(R,q)*r,h*.5f-dot(U,q)*r,z};
 }
 V ray(float x,float y)const{return F+R*((x-.5f*w)/f)+U*((.5f*h-y)/f);}
 V plane(float x,float y,float z=0.f)const{
  V d=ray(x,y);
  return o+d*min(20000.f,(o.z-z)/max(.00001f,-d.z));
 }
};
