#pragma once
#include "portrait.h"
#include "transport.h"
namespace face {
inline float lipSeam(float x){
 static constexpr float path[][2]={
   {476,385},{493,381},{513,376},{538,371.3f},{557,369.87f},
   {571,369.1f},{581,368.67f},{594,368.f},{603,367.3f},
   {615,366.4f},{624,365.71f},{636,365.2f},{649,366.2f},{657,369}};
 return curve(path,x);
}
struct Vermilion {
 float x,y,t,flanks,center,turn,groove,web,slit,ledge,swell,spread,edge,shade;
 V point;
 Vermilion(float u,float v,const Action&a){
  x=481+173*u;
  float laugh=a.lowerFace;
  float opening=.76f*a.part+.24f*a.downjaw;
  spread=gate(549,608,48,x);
  center=bell((x-591)/36);
  flanks=gate(531,616,32,x);
  float seam=lipSeam(x)+.43f*laugh;
  seam+=opening*(1.47f*bell((x-543)/36)-1.48f*bell((x-612)/40));
  seam-=.45f*bell((x-614)/17)*laugh+.41f*a.breath;
  float body=(.27f+.32f*spread+.36f*center+.14f*bell((x-615)/19));
  float width=body*(5.81f+5.84f*laugh+5.33f*opening);
  width*=1-.21f*smooth(612,634,x);
  width*=1-.07f*bell((x-568)/32)*(1-opening);
  width+=1.42f*bell((x-594)/39)*opening;
  // A shallow, continuous resting curve from the central lip to the
  // corner. As it opens, the vermilion rolls forward into the light.
  float resting=1-opening;
  float turnOut=gate(551,608,24,x);
  width*=1+.19f*turnOut*resting;
  width*=1-.133f*smooth(574,618,x)*opening;
  seam-=.75f*turnOut*resting;
  float h=v*1.82f-.48f;
  t=h;
  float grain=noise(.211f*x,.52f,12u)+.62f*noise(.083f*x,.31f,49u);
  y=seam+h*width+(.33f+.342f*sat(h))*grain;
  // Tiny furrows radiate down the convex outward turn of the lip. Their
  // spacing expands as the lip rolls outward over the front teeth.
  turn=sat(.5f+.47f*(x-579)/49);
  float r=x+(turn-.57f)*t*(5.67f+3.02f*opening)+.68f*sinf(4.14f*h);
  float lines=noise(r*.472f,h*.67f,170u)+.4f*noise(.79f*r,1.47f*h,79u);
  float wet=noise(r*.26f,h*2.38f,179u);
  web=lines+.48f*wet;
  groove=ss((web-.21f)*1.17f)*gate(.18f,.85f,.22f,h);
  float rim=.412f-.041f*web+.028f*grain+.036f*sinf(x*.39f)+.115f*(turn-.38f);
  slit=bell((h-rim)/.068f);
  swell=bell((h-.48f)/.43f)*spread;
  ledge=bell((h-.83f)/.18f)*spread;
  float profile=.36f+.64f*gate(-.08f,.72f,.49f,h);
  float z=skull(x,y)+1.82f+15.9f*flanks*profile;
  z+=(8.1f+opening*3.62f)*swell+.74f*ledge-.47f*groove;
  z-=6.1f*gate(-.38f,-.17f,.18f,h)*flanks;
  z+=1.1f*g(x,h,610,.35f,27,.26f);
  z-=14*sq(1-flanks);
  V pos{x,y,z};
  point=a.move(pos);
  // The chin travels with the mandible. The rolling mucosa follows a
  // shorter arc and meets its upper counterpart before the chin stops.
  point.y-=1.74f*opening*swell+.21f*laugh*center;
  point.y+=.74f*center+.51f*swell;
  point.y-=.71f*opening*swell;
  point.y+=1.21f*laugh*bell((x-607)/25)*profile;
  point.z+=.81f*opening*swell;
  point.x-=7.22f*opening*center;
  point.x-=1.62f*center*gate(.09f,.87f,.31f,t);
  edge=smooth(.8f+.011f*grain,1.28f,h);
  shade=.74f+.26f*gate(.28f,.78f,.31f,h);
 }
 Sample material(const Action&a)const{
  float light=smooth(531,626,x);
  float open=.71f*a.part+.29f*a.downjaw;
  V tint=V(36,8,11)+V(27,9,4)*light;
  tint+=V(37,12,8)*center*a.smile;
  tint+=V(15,6,3)*gate(560,610,26,x)*(1-.67f*open);
  tint+=V(15,8,4)*gate(593,624,33,x)*smooth(.21f,.65f,t)*(1-.47f*open);
  tint+=V(19,7,9)*spread*open;
  tint+=V(25,13,6)*g(x,t,614,.41f,21,.53f)*a.lowerFace;
  tint+=V(11,6,3)*g(x,t,584,.58f,25,.19f)*open;
  tint-=V(15,7,8)*g(x,t,579,.37f,21,.31f)*open;
  tint+=V(6,4,2)*web-V(19,8,5)*groove;
  tint+=V(4,3,2)*noise(x*.88f,y*.61f,87u);
  tint*=.51f+.54f*smooth(-.17f,.34f,t);
  tint*=.81f+.28f*a.lowerFace;
  tint*=1-.31f*smooth(616,644,x)-.43f*smooth(557,504,x);
  tint*=1-.19f*ledge-.26f*edge;
  V mouth=V(11,3,5)+V(15,6,4)*light;
  mouth+=V(5,1,2)*center;
  tint=mix(mouth,tint,smooth(-.16f,.23f,t))*shade;
  return {point,tint,0};
 }
};
inline void oral(Model&m,const Action&a){
 m.mesh(331,79,[&](float u,float v){return Vermilion(u,v,a).material(a);});
}
inline void wetLip(Model&m,const Action&a,const studio::LightSet*lights){
 auto&lip=m.sheets.front();
 V lamp=lights?lights->key.axis:unit({.932f,-.322f,.306f});
 V sky=lights?lights->sky.axis:unit({-.862f,-.266f,.409f});
 V half=unit(lamp+a.rotZ);
 lip.shadeNormals([&](Sample&s,V n,float u,float v){
  Vermilion tissue(u,v,a);
  float flux=lights?lights->key.visibility(s.p,n)*lights->key.extinction(s.p):.58f;
  float cool=lights?lights->sky.visibility(s.p,n)*lights->sky.extinction(s.p):.61f;
  float lift=.82f+.35f*flux*sat(dot(n,lamp))+.17f*cool*sat(dot(n,sky));
  float mass=tissue.swell;
  s.c*=lift;
  float lobe=powf(sat(dot(n,half)),44.f);
  float backscatter=powf(sat(dot(n,unit(a.rotZ+sky))),39.f);
  float lake=smooth(.13f,.88f,tissue.web);
  float broken=tissue.slit*(.08f+.92f*lake)*tissue.spread;
  float kiss=broken*(.17f+.83f*a.part)*(.31f+.69f*tissue.turn);
  float glint=(.43f+.57f*flux)*kiss*smooth(566,602,tissue.x);
  s.c+=V(117,93,72)*glint+V(22,15,11)*(mass*lobe*flux);
  s.c+=V(14,14,18)*(mass*backscatter*cool);
  s.c+=V(7,3,2)*mass*(.24f+.76f*tissue.turn)*a.part;
  s.c+=V(5,5,4)*mass*noise(.39f*tissue.x,.97f*tissue.y,113u);
  s.c+=V(19,8,5)*tissue.ledge*flux*tissue.turn*a.smile;
 });
}
// The lower red margin returns through the fine guard hairs. Draw the
// live whiskers first, then attenuate the small penumbra under the lip.
inline void finishLip(Model&m,const Canvas&c,const Action&a){
 auto&g=m.sheets.front();
 for(int j=0;j<=g.ny;j++)for(int i=0;i<=g.nx;i++){
  auto&s=g.at(i,j);
  V image=c.view(a.project(s.p));
  float x=481+173.f*i/g.nx;
  float t=1.82f*j/g.ny-.48f;
  int ix=std::clamp(int(image.x+.5f),0,c.w-1),iy=std::clamp(int(image.y+.5f),0,c.h-1);
  V hair=c.rgb[iy*c.w+ix];
  float center=bell((x-599)/34);
  float roll=1-smooth(.41f+.19f*a.part,1.24f,t);
  float fall=smooth(531,570,x)*smooth(636,606,x);
  float wet=.36f+.41f*a.lowerFace+.29f*a.part;
  float cover=sat((wet+.17f*center)*roll*fall)*smooth(-.47f,-.11f,t);
  float broad=gate(511,614,26,x)*smooth(1.3f,.46f,t)*smooth(-.46f,.01f,t);
  float shade=(.28f-.14f*center)*broad;
  float patch=gate(563,614,22,x)*gate(.09f,.64f,.33f,t);
  s.c+=V(7,3,1)*patch*smooth(.31f,.87f,a.lowerFace)*(1-.73f*a.part);
  s.c+=V(11,7,4)*::g(x,t,614,.49f,15,.34f);
  float valley=gate(563,593,19,x)*gate(-.08f,.37f,.18f,t);
  float jaw=gate(598,627,17,x)*smooth(.43f,.92f,t);
  s.c*=1-.24f*a.part-.26f*valley;
  s.c+=V(13,6,3)*jaw*(1-.44f*a.part);
  s.c+=V(5,4,3)*center*smooth(.37f,.92f,t);
  // A soft wedge of illuminated hair returns at the lower edge.
  // The wet margin is thickest to the left of center as the lip falls.
  float returnLight=gate(539,624,24,x)*smooth(.35f,1.17f,t);
  float waft=noise(.19f*x,1.31f*t,485u)+.6f*noise(.47f*x,1.72f*t,936u);
  float falloff=smooth(.39f,.96f,t+.057f*waft-.09f*a.part);
  float shadow=gate(538,595,28,x)*gate(.31f,.79f,.43f,t);
  float reveal=gate(580,617,17,x)*gate(.33f,.71f,.46f,t);
  float plume=gate(594,627,16,x)*smooth(.43f,.91f,t);
  hair*=1-.18f*shadow+.13f*plume;
  hair+=V(15,5,1)*returnLight;
  hair+=V(7,4,1)*reveal+V(14,9,3)*plume;
  s.c+=V(6,2,3)*gate(552,593,19,x)*gate(.27f,.61f,.26f,t);
  s.c+=V(8,3,1)*gate(555,607,13,x)*gate(.3f,.66f,.34f,t)*a.part;
  s.c+=V(9,4,2)*reveal+V(14,13,11)*waft*falloff;
  s.c*=1-.21f*gate(586,636,11,x)*gate(.43f,.76f,.47f,t);
  cover*=1-.27f*falloff+.054f*waft;
  float rollup=smooth(.23f,.82f,t)*smooth(1.28f,.63f,t);
  float mask=gate(533,619,21,x)*(.48f+.42f*rollup)*smooth(.74f,.99f,t);
  cover*=1-mask;
  hair=mix(hair,c.rgb[iy*c.w+ix],smooth(.77f,1.29f,t));
  float seal=gate(541,593,22,x)*(1-a.part);
  float low=gate(563,601,25,x)*gate(.55f,.94f,.33f,t);
  float peak=::g(x,t,603,.46f,21,.49f);
  s.c*=1-.15f*seal+.17f*peak;
  s.c+=V(9,4,2)*gate(572,601,21,x)*gate(.32f,.74f,.32f,t);
  s.c*=1-.13f*smooth(592,621,x)*a.part;
  cover*=1-.29f*smooth(604,624,x)*a.part;
  cover*=1-.31f*smooth(562,548,x)*a.part;
  s.c+=V(11,6,3)*low*smooth(.29f,.87f,a.part);
  hair+=V(11,2,1)*low;
  cover*=1-.14f*seal;
  float corner=gate(606,623,16,x)*gate(.27f,.76f,.36f,t);
  s.c*=1-.09f*seal-.23f*a.part;
  s.c+=V(8,3,2)*gate(567,607,17,x)*gate(.38f,.69f,.27f,t)*(1-a.part);
  s.c+=V(4,3,2)*gate(556,582,17,x)*gate(.28f,.54f,.17f,t)*a.part;
  s.c*=1-.12f*corner*a.part;
  s.c+=V(3,3,4)*a.part*corner;
  cover=sat(cover+.24f*corner*a.part);
  // Fine whiskers break the lower contour. The warm key barely sees
  // the closed lip beneath them. Its wet inner part is more exposed.
  float closed=1-.84f*a.part;
  float end=smooth(592,625,x);
  float returnArc=smooth(.16f,.94f,t+.045f*waft);
  float breakUp=.7f*waft+.3f*noise(x*.48f,t*3.4f,1738u);
  s.c*=V(1-.23f*closed,1-.21f*closed,1-.103f*closed);
  s.c+=V(1,0,3)*closed;
  s.c*=1-.11f*end*closed;
  float lowerEdge=gate(548,622,23,x)*gate(.48f,.86f,.27f,t);
  cover+=.14f*closed*lowerEdge;
  cover*=1-.33f*closed*smooth(600,627,x);
  cover*=1-.24f*closed*smooth(.29f,.96f,t);
  cover*=1+.083f*breakUp*returnArc;
  hair*=1-.16f*closed*lowerEdge;
  hair+=V(4,2,2)*lowerEdge*closed;
  // The seam falls away below the moustache. Fade the shaded
  // surface before the opening reaches either corner.
  float near=smooth(517,562,x);
  float far=smooth(637,601,x);
  float margin=near*far;
  cover*=.76f+.24f*margin;
  float revealHair=smooth(.27f,1.07f,t+.045f*waft);
  cover*=1-.17f*revealHair*a.part;
  shade*=margin;
  // A continuous shadow below the near moustache gives way to the warm
  // return on the far half. No central point highlight as the lip opens.
  float shield=smooth(592,533,x);
  float dry=smooth(.24f,.86f,t+.105f*waft);
  s.c*=1-(.36f+.12f*closed)*shield-.094f*bell((x-577)/16);
  s.c+=V(4.5f,1.8f,1.5f)*gate(589,605,23,x)*gate(.29f,.61f,.27f,t);
  s.c+=V(8,4,5)*waft*dry;
  cover*=1-.245f*dry*smooth(581,613,x);
  cover*=1-.18f*dry*shield;
  hair+=V(4,2,1)*dry*end;
  // A fine occlusion seam keeps the lip under the upper edge of the
  // opening. Its penumbra follows local surface texture, not the image.
  float seamOcclusion=gate(530,615,22,x)*gate(-.25f,.08f,.24f,t+.04f*waft);
  V lip=mix(hair*(1-shade),s.c,sat(cover));
  lip*=1-(.53f-.16f*a.part)*seamOcclusion;
  lip*=1-.135f*gate(558,583,21,x)*closed;
  s.c=lip;
 }
}
}
