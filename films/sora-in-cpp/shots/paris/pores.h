#pragma once
#include "atelier.h"
namespace face {
// Pore geometry in a local frame stretched along tension lines. Offsets,
// diameters and asymmetry come from an irregular cell field in skin space.
inline float pores(float x,float y,float axis,float scale=1.f) {
 float a=x*.50f/scale,b=(y+axis*x)*.41f/scale;
 a+=.22f*noise(.16f*x,.14f*y,811u);
 b+=.28f*noise(.081f*x,.12f*y,823u);
 int ix=int(floorf(a)),iy=int(floorf(b));
 float distance=2.f,px=0,py=0,seed=0;
 for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
  float dx=a-ix-i-.5f-.45f*randCell(ix+i,iy+j,76);
  float dy=b-iy-j-.5f-.44f*randCell(ix+i,iy+j,79);
  float q=sq(dx)+sq(dy);
  if(q<distance){distance=q;px=dx;py=dy;seed=randCell(ix+i,iy+j,154);}
 }
 float d2=distance/(.034f+.019f*seed);
 float depression=expf(-d2);
 float meniscus=(px-py)*6.3f*expf(-.76f*d2);
 return (meniscus-.9f*depression+.15f*expf(-.31f*d2))*(1+.61f*seed);
}
inline float roughness(float x,float y){
 float jaw=smooth(105,197,y);
 float axis=.72f*jaw+.17f*noise(.027f*x,.028f*y,533u);
 float pore=pores(x,y,axis);
 float fold=0;
 for(int i=0;i<2;i++){
  float u=x*(i?.58f:.72f)+(i?.32f:-.24f)*y;
  float v=y*(i?.21f:.18f)+(i?-.03f:.05f)*x;
  float spread=noise(x*.22f,y*.19f,72u+i);
  float thread=noise(u+.46f*spread,v,289u+i)-.5f*noise(u+.81f,v,289u+i);
  fold+=(thread-.9f*smooth(.51f,.87f,thread))*(.4f+.7f*spread);
 }
 return pore+.75f*fold;
}
}
