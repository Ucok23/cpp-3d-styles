#pragma once
#include "blocking.hpp"
namespace wake {
// The camera sees a large overhead softbox flanked by black cards.
// Reflections travel across the rough liquid as the finder moves past it.
struct Skylight {
 float x,y,w,h,weight;
 float left,front,ceiling,second,lift,current;
 explicit Skylight(float t){
  static constexpr float card[][6]={
   {0,370,153,83,37,1},{1,389,171,79,37,.72f},{2.2f,401,172,91,36,.61f},
   {3.7f,402,130,65,42,.13f},{4.5f,427,129,53,40,.48f},{5.4f,449,182,59,49,1},
   {6.4f,475,191,58,51,1},{7.4f,517,203,66,55,1},{8.4f,541,224,72,55,1},
   {9.45f,570,164,66,37,.73f},{10.4f,560,130,54,35,.95f},
   {11.1f,517,142,58,46,.7f},{12.1f,478,157,75,43,.41f},
   {13.13f,437,191,69,42,.64f},{13.9f,449,187,55,60,.71f},
   {14.6f,477,184,64,45,.69f},{15,499,178,78,40,.74f}
  };
  auto c=interpolate(card,t);
  x=c[0];y=c[1];w=c[2];h=c[3];weight=c[4];
  left=step(6.5f,1.1f,t);
  current=step(.76f,1.97f,t)*step(7.16f,5.69f,t);
  front=step(6.44f,7.66f,t)*step(8.95f,8.2f,t);
  ceiling=step(6.85f,8.06f,t)*step(10.78f,9.31f,t);
  second=step(9.3f,10.33f,t)*step(12.75f,11.68f,t);
  lift=step(11.33f,13.7f,t);
 }
 // Image of the negative-fill card in a surface with varying normal.
 float eclipse(float u,float v,V r,float caustic,float rough,float scatter)const{
  float a=(u-x+23*r.x+24*caustic+7*rough)/w;
  float b=(v-y+33*(r.y-.42f)+13*caustic+8*scatter)/h;
  float main=step(2.4f,.12f,a*a+sq(b+.34f*a))*weight;
  float lee=front*step(142,302,v+52*scatter)*step(276,507,u+39*r.x+36*caustic);
  float bounce=step(.23f,-.41f,r.y)*step(164,306,v);
  return clamp(.61f*main+.86f*lee+.42f*bounce);
 }
 V ground(float u,float v,float open,float angle,float scatter)const{
  float hot=step(206,305,v+32*scatter+17*angle);
  float deep=clamp(.29f+.36f*angle+.22f*scatter-.17f*open);
  V espresso=mix(V(3,3,4),V(31,13,6),deep);
  V sienna=mix(V(11,4,2),V(89,35,11),step(-.39f,.91f,scatter+.26f*angle));
  return mix(espresso,sienna,hot*.68f);
 }
 float brightness(float u,float v,V r,float flag,float curl)const{
  float side=step(360,65,u);
  float rear=step(226,95,v);
  // A broad diffusion sheet brightens the wake on the camera's left.
  float soft=side*(.026f+.022f*left+.011f*lift)+rear*(.034f-.038f*ceiling);
  float top=.047f*step(195,12,v)*step(.17f,-.62f,curl);
  float falloff=.14f*step(174,286,v);
  return soft+top-falloff-.39f*flag-.066f*current*side-.074f*lift-.023f*ceiling;
 }
};
} // wake
