#pragma once
#include "math.hpp"

namespace wake {
// Camera-space drift of capillary waves on the cup's spinning surface.
// Three moving masses describe the backwash at the left, lateral rush
// past the far vessel, and slower roll over the lip in the foreground.
struct Swash {
 float wx,wz,ex,ez,fx,fz;
 explicit Swash(float t){
  // Integrated current displacements. Units are 1/560 of the finder.
  static constexpr float paths[][7]={
   { 0,   0,   0,    0,   0,    0,  0},
   { 1, -47, -14,  -27, -14,  -29,  7},
   { 2,-108, -20,  -75, -27,  -50,  9},
   { 3,-162, -34, -118, -37,  -60, 16},
   { 4,-216, -46, -130, -44,  -65, 17},
   { 5,-261, -54, -111, -47,  -62, 25},
   { 6,-302, -61,  -80, -44,  -56, 44},
   { 7,-333, -73,  -49, -35,  -61, 59},
   { 8,-363, -67,  -29, -26,  -67, 54},
   { 9,-404, -62,  -26, -17,  -75, 62},
   {10,-436, -49,  -28,  -9,  -90, 73},
   {11,-457, -51,  -35,   0, -102, 87},
   {12,-478, -69,  -47,   6, -112, 98},
   {13,-490, -75,  -68,  12, -132,106},
   {14,-485, -95,  -94,  23, -159,113},
   {15,-493,-104, -128,  37, -174, 96},
   {18,-533,-131, -182,  43, -196, 82}
  };
  auto p=interpolate(paths,t);
  wx=p[0];wz=p[1];ex=p[2];ez=p[3];fx=p[4];fz=p[5];
 }
};
struct Puff{
 float longLift,capillary,crimp,salt,drag;
};
struct Parcel{
 Swash origin;
 float x0,z0;
 Parcel(int k,const Swash& now):origin(k*3.f),x0(k*193.1f),z0(-k*144.9f){
  origin.wx=(origin.wx-now.wx)*1.36f;
  origin.wz-=now.wz;
  origin.ex=(origin.ex-now.ex)*1.37f;
  origin.ez-=now.ez;
  origin.fx-=now.fx;origin.fz-=now.fz;
 }
 Puff sampleAt(float x,float z,float west,float front,float t)const{
  float lateral=mix(origin.ex,origin.wx,west),approach=mix(origin.ez,origin.wz,west);
  // On the return pass the current changes sign on the far side of the
  // basin. It runs behind the stationary patch of foam on the inside
  // bend, pulling the surface to the right while the near side drains.
  float back=step(8.36f,9.48f,t);
  float far=step(156,101,z)*back;
  float eddy=step(135,179,z)*step(262,187,z)*back;
  float scud=step(49,143,x)*step(361,246,x);
  float wake=step(245,313,z)*back;
  float pass=step(5.01f,6.54f,t)*step(9.27f,8.62f,t);
  float center=step(422,275,x)*step(239,128,z);
  float brakes=step(421,482,x)*pass*step(184,122,z);
  lateral=mix(lateral,1.18f*origin.wx,center*pass);
  approach=mix(approach,.81f*origin.wz,center*pass);
  lateral*=1-.39f*brakes;
  lateral=mix(lateral,-.97f*origin.ex,far);
  approach=mix(approach,origin.ez*.13f,far);
  lateral=mix(lateral,1.37f*origin.wx,scud*eddy);
  approach=mix(approach,origin.wz*.81f,scud*eddy);
  float u=x+x0+mix(lateral,origin.fx*(1-.71f*wake),front);
  float v=z+z0+mix(approach,origin.fz*(1-.76f*wake),front);
  u*=1.04f;v*=1.12f;
  // Down-current faces broaden into pale streaks as the film thins. Two
  // narrow opposing swells force them apart and curl their leading edges.
  float shear=waveNoise(.0049f*u+.0043f*v,.0084f*v-.0018f*u+.13f*t);
  float shoal=sinf(.021f*u-.072f*v-.52f*t+.91f*shear);
  u+=4.72f*shear+3.11f*shoal;
  v+=3.36f*shear+1.9f*shoal;
  float curl=waveNoise(.0069f*u+.0038f*v,.0131f*v-.0011f*u);
  float depth=waveNoise(.0138f*u-.0011f*v,.021f*v+.0065f*u);
  // The component parallel to a stretched filament travels with it.
  float a=u+8.1f*curl+2.4f*depth+3.2f*sinf(.022f*v+.53f*t);
  float b=v+4.28f*curl-1.73f*depth+2.51f*sinf(.031f*u+.25f*t);
  float lift=waveNoise(.0071f*a+.0012f*b,.0189f*b-.0026f*a);
  float sharp=waveNoise(.0147f*a-.009f*b,.029f*b+.009f*a+.083f*t);
  float crimp=waveNoise(.026f*a+.026f*b,.061f*b-.003f*a+.11f*t);
  float salt=waveNoise(.063f*a-.039f*b,.123f*b+.014f*a+.23f*t);
  // Two oblique wave trains refract through the moving filaments. These
  // provide the longer, smooth faces between short, steep capillary waves.
  float low=sinf(.041f*a+.079f*b+1.17f*t+1.32f*curl);
  float crest=.41f*sinf(.061f*a-.11f*b-1.78f*t+.91f*depth);
  return {.77f*lift+.63f*curl+.26f*depth+.87f*low+crest+.34f*shoal,sharp,crimp,salt,depth};
 }
};
struct Convection {
 Swash now;
 int k;
 Parcel prior,later;
 float f,scale;
 explicit Convection(float t):now(t),k(int(t/3)),prior(k,now),later(k+1,now){
  f=smooth(t/3-k);
  scale=1.f/sqrt(sq(1-f)+sq(f));
 }
 Puff flow(float x,float v,float t)const{
  float pass=step(5.29f,6.93f,t)*step(9.42f,8.67f,t);
  float west=step(323+108*pass,87+153*pass,x+.17f*(v-150));
  float front=step(174,279,v+.067f*(x-281));
  auto a=prior.sampleAt(x,v,west,front,t);
  auto b=later.sampleAt(x,v,west,front,t);
  auto merge=[&](float p,float q){return mix(p,q,f)*scale;};
  return {merge(a.longLift,b.longLift),merge(a.capillary,b.capillary),merge(a.crimp,b.crimp),
    merge(a.salt,b.salt),merge(a.drag,b.drag)};
 }
};
} // wake
