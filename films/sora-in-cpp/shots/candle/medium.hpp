#pragma once
#include "core.hpp"

// Geometry of the fibre volume. The coat is many strands deep in the
// hollows of the face. Each patch distributes its root area along a short
// family of curves. Rays from the emerged tips see much less of this
// optical thickness than rays from the roots. Hair colour, hand tissue and
// even the top of the bench can all query the same field.
struct FurVolume {
 static constexpr float spacing=3.4f;
 static constexpr int W=218,H=174,D=181,SLICE=W*H;
 static constexpr V origin{-41,-52,-285};
 vector<float> field;
 void prepare(){field.assign(size_t(W)*H*D,0.f);}
 static V address(V p){return (p-origin)/spacing;}
 // Deposit in volume units. Trilinear splats are fixed to world space, so
 // moving the subject by a fraction of a voxel changes attenuation smoothly.
 void splat(V p,float k){
  V s=address(p);int i=int(s.x),j=int(s.y),l=int(s.z);
  if((unsigned)i>=W-1||(unsigned)j>=H-1||(unsigned)l>=D-1)return;
  float x=s.x-i,y=s.y-j,z=s.z-l;
  float* a=&field[i+j*W+l*SLICE];
  auto layer=[&](float* d,float f){
   d[0]+=f*(1-x)*(1-y);d[1]+=f*x*(1-y);
   d[W]+=f*(1-x)*y;d[W+1]+=f*x*y;
  };
  layer(a,(1-z)*k);layer(a+SLICE,z*k);
 }
 void add(V p,V n,V direction,float length,float area,float width){
  if(length<.5f||area<.0001f||field.empty())return;
  float tau=area*length*width*(.125f/(spacing*spacing*spacing));
  float step=1.f/6;
  for(int k=0;k<6;++k){
   float u=(k+.5f)*step;
   V q=p+(direction*u+n*(.19f*u*(1.f-u)))*length;
   splat(q,tau*(1.f-.51f*u));
  }
  splat(p+(direction*.86f+n*.29f)*length,.16f*tau);
 }
 float density(V p)const{
  V s=address(p);int i=int(s.x),j=int(s.y),l=int(s.z);
  if((unsigned)i>=W-1||(unsigned)j>=H-1||(unsigned)l>=D-1)return 0;
  float x=s.x-i,y=s.y-j,z=s.z-l;
  const float* a=&field[i+j*W+l*SLICE];
  auto layer=[&](const float* d){return mix(mix(d[0],d[1],x),mix(d[W],d[W+1],x),y);};
  return mix(layer(a),layer(a+SLICE),z);
 }
 float transmittance(V p,V l)const{
  if(field.empty())return 1.f;
  float tau=1.95f*density(p+l*1.24f)+2.5f*density(p+l*3.45f)+3.2f*density(p+l*6.4f);
  tau+=3.64f*density(p+l*9.74f)+4.75f*density(p+l*14.f)+5.27f*density(p+l*19.18f);
  return expf(-.103f*tau);
 }
};
