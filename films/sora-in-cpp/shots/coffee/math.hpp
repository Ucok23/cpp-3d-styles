#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cmath>
#include <cstring>
#include <vector>

namespace wake {
using std::min, std::max, std::sqrt, std::fabs, std::vector;
constexpr float pi = 3.14159265359f;
constexpr float rad = pi/180.0f;
constexpr float sw = 560, sh = 315;
constexpr float se = .408f;
constexpr float ce = .91298193f;
inline float clamp(float x, float l=0, float h=1){return min(max(x,l),h);}
inline float smooth(float x){x=clamp(x);return x*x*(3-2*x);}
inline float step(float a,float b,float v){return smooth((v-a)/(b-a));}
inline float sq(float a){return a*a;}
inline float fourth(float a){a*=a;return a*a;}
inline float eighth(float a){a=fourth(a);return a*a;}
inline float peak(float a){a=clamp(1-fabs(a));return a*a*(3-2*a);}
inline float bell(float a){float v=1+sq(a)*.25f;return 1/fourth(v);}
inline float fract(float x){return x-floorf(x);}
inline float sgn(float x){return x>=0?1.f:-1.f;}
template <typename T> inline T mix(T a,T b,float x){return a+(b-a)*x;}
struct V {
 float x,y,z;
 constexpr V():x(0),y(0),z(0){}
 constexpr V(float l):x(l),y(l),z(l){}
 constexpr V(float x,float y,float z):x(x),y(y),z(z){}
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator*(float s)const{return {x*s,y*s,z*s};}
 V operator/(float s)const{return *this*(1/s);}
 V& operator+=(V b){return *this=*this+b;}
 V& operator*=(V b){return *this=*this*b;}
 V& operator-=(V b){return *this=*this-b;}
};
inline V operator*(float s,V a){return a*s;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float mag(V a){return sqrt(dot(a,a));}
inline V unit(V a){return a*(1/sqrt(dot(a,a)+1e-13f));}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline V rotY(V a,float b){float c=cosf(b),s=sinf(b); return {a.x*c-a.z*s,a.y,a.z*c+a.x*s};}
inline V rotZ(V a,float b){float c=cosf(b),s=sinf(b); return {a.x*c-a.y*s,a.y*c+a.x*s,a.z};}
inline V rotX(V a,float b){float c=cosf(b),s=sinf(b); return {a.x,a.y*c-a.z*s,a.y*s+a.z*c};}
inline V view(V p){return {p.x,p.z*se-p.y*ce,p.z*ce+p.y*se};}
inline V unview(V p){return {p.x,p.z*se-p.y*ce,p.z*ce+p.y*se};}
constexpr V eye={0,se,ce};
inline V reflected(V n,V v=eye){return n*(2*dot(n,v))-v;}
inline V capped(V a,float h=255){return {clamp(a.x,0,h),clamp(a.y,0,h),clamp(a.z,0,h)};}
inline uint32_t hash32(uint32_t s){
 s=(s^(s>>16))*0x7feb352dU;
 s=(s^(s>>15))*0x846ca68bU;
 return s^(s>>16);
}
inline float uniform(uint32_t s){return hash32(s)*(1.f/4294967296.f);}
struct Noise {
 float table[256*256];
 Noise(){for(int i=0;i<256*256;++i)table[i]=uniform(13417+i)*2-1;}
 inline float operator()(float x,float y) const{
  int u=int(floorf(x)),v=int(floorf(y));
  float f=x-u,g=y-v;
  f=f*f*(3-2*f); g=g*g*(3-2*g);
  int a=(v&255)<<8, b=((v+1)&255)<<8, c=u&255,d=(u+1)&255;
  return mix(mix(table[a+c],table[a+d],f),mix(table[b+c],table[b+d],f),g);
 }
};
inline const Noise noise;
// Isotropic height perturbation for the liquid. Skewing the lattice and
// differentiating its compact kernels avoids flat, axis-locked wave cells.
struct Undulation {
 struct Gradient {float x,z;};
 Gradient gradients[256];
 uint8_t p[512];
 Undulation(){
  for(int i=0;i<256;i++){
   float a=uniform(i+9335755u)*pi*2;
   gradients[i]={cosf(a),sinf(a)};
   p[i]=p[i+256]=uint8_t(hash32(i+9516u)&255u);
  }
 }
 float operator()(float a,float b)const{
  constexpr float F=.3660254038f,G=.2113248654f;
  float offset=(a+b)*F;
  int i=int(floorf(a+offset)),j=int(floorf(b+offset));
  float s=G*(i+j);
  float x=a-i+s,z=b-j+s;
  bool branch=x>z;
  int u=branch?1:0,v=1-u;
  auto kernel=[&](int ia,int ib,float X,float Z){
   const auto& d=gradients[p[(ia&255)+p[ib&255]]];
   float w=max(0.f,.5f-X*X-Z*Z);
   return fourth(w)*(d.x*X+d.z*Z);
  };
  return 94.f*(kernel(i,j,x,z)+kernel(i+u,j+v,x-u+G,z-v+G)
        +kernel(i+1,j+1,x-1+2*G,z-1+2*G));
 }
};
inline const Undulation waveNoise;
inline float fbm(float x,float y){return noise(x,y)+.52f*noise(2*x+y,2*y-x)+.28f*noise(5*x,5*y)+.11f*noise(11*x,11*y);}
// Uniformly timed cubic animation. Neighbours hold the tangent at each knot.
template<size_t N,size_t M> inline std::array<float,M> sample(const float (&p)[N][M],float u) {
 u=clamp(u,0,float(N-1));int i=int(u);
 auto a=p[max(i-1,0)], b=p[i], c=p[min(i+1,int(N)-1)], d=p[min(i+2,int(N)-1)];
 float t=u-i;
 std::array<float,M> out;
 for(int j=0;j<int(M);++j)
  out[j]=b[j]+.5f*t*((c[j]-a[j])+t*((2*a[j]-5*b[j]+4*c[j]-d[j])+t*(3*(b[j]-c[j])+d[j]-a[j])));
 return out;
}
template <size_t N> inline float track(const float (&p)[N][2],float t){
 int i=0;while(i+1<int(N)&&p[i+1][0]<t)++i;
 if(i+1==N)return p[i][1];
 auto a=p[max(i-1,0)],b=p[i],c=p[i+1],d=p[min(i+2,int(N)-1)];
 float h=c[0]-b[0],f=clamp((t-b[0])/h);
 float m=(c[1]-a[1])/(c[0]-a[0]),n=(d[1]-b[1])/(d[0]-b[0]);
 return mix(b[1],c[1],smooth(f))+f*(1-f)*h*(m*(1-f)-n*f);
}
} // wake
