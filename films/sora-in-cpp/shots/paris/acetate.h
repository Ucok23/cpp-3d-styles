#pragma once
#include "dioptric.h"
namespace spectacles {
inline V rim(bool far,float t){
 static const V primary[]={
 {464,175,0},{470,158,0},{483,144,0},{503,135,0},{528,132,0},{549,131,0},{573,135,0},{590,146,0},
 {597,160,0},{593,180,0},{585,197,0},{573,214,0},{552,229,0},{529,236.4f,0},{503,236.1f,0},{482,228,0},{471,215,0},{465,193,0}};
 static const V secondary[]={
 {642,178,0},{643,161,0},{651,148,0},{665,138,0},{683,131,0},{701,128.6f,0},{720,130,0},{735,138,0},
 {743,150,0},{740,171,0},{735.9f,188.5f,0},{727,204.5f,0},{714,218,0},{697,227,0},{678,229.2f,0},{660,226,0},{649,217,0},{644,198,0}};
 V p=far?spline(secondary,t,true):spline(primary,t,true);
 p.z=optics::Lens(far).surface(p).z;
 return p;
}
inline V glassPoint(const optics::Lens&lens,bool far,float t,float a){
 V p=mix(lens.centre,rim(far,t),a);
 p.z=lens.surface(p).z;
 return p;
}
inline V cellulose(V p){
 float x=p.x,y=p.y;
 float n=noise(x*.074f,y*.091f,7u)+.24f*noise(x*.18f,y*.15f,5u)+.16f*noise(x*.27f,y*.33f,91u);
 float amber=smooth(.185f,.73f,n)*(.58f+.42f*smooth(170,220,y));
 V c=mix(V(9,4,4),V(74,28,12),amber)+V(49,24,7)*smooth(.6f,.92f,n);
 c+=V(59,25,3)*g(x,y,466,181,5,6)+V(85,38,13)*g(x,y,469,206,7,8);
 c+=V(36,11,3)*g(x,y,487,144,8,4)+V(29,12,6)*g(x,y,605,155,6,7);
 c+=V(49,19,5)*g(x,y,639,171,8,5)+V(45,16,4)*g(x,y,642,193,7,4);
 c+=V(51,20,5)*g(x,y,737,173,8,12)+V(41,17,6)*g(x,y,723,207,6,6);
 return c;
}
inline V polished(V p,V n,bool far,const Action&a){
 float x=p.x,y=p.y;
 V c=cellulose(p);
 V viewed=a.rotate(n)/a.scale;
 float peak=bell((n.y+.453f)/.144f)*smooth(.36f,.86f,n.z);
 float sky=powf(sat(dot(viewed,unit({.48f,.22f,.9f}))),49);
 float cove=powf(sat(dot(viewed,unit({.07f,-.28f,.96f}))),91);
 float dr=17*a.yaw+21*a.roll;
 float key=gate(far?681.f+dr:534.f-dr,far?695.f+dr:553.f-dr,5,x);
 float returnLight=smooth(173,215,y);
 c*=.51f+.45f*sat(n.z);
 c+=V(11,5,2)*returnLight*(.7f+.5f*noise(.142f*x,.38f*y,435u));
 c+=V(237,192,128)*(peak*key*smooth(145,133,y));
 c+=V(191,177,154)*(sky*.25f*smooth(170,207,y));
 c+=V(50,39,31)*(cove*(.53f+.24f*key));
 c+=V(20,15,11)*smooth(.71f,1.f,n.z)*g(x,y,far?686:546,130,24,5);
 c+=V(117,61,16)*sq(sat(n.z))*(g(x,y,464,178,4.9f,5.1f)+.32f*g(x,y,468,204,4,4));
 c+=V(129,77,31)*sq(sat(n.z))*g(x,y,719,212,5,4);
 if(far)c+=V(193,143,78)*gate(180,199,7,y)*smooth(724,741,x)*bell((n.x-.81f)/.11f);
 // A second reflection in the rounded lower bevel.
 c+=V(59,48,36)*bell((n.y+.36f)/.21f)*smooth(189,221,y)*smooth(.4f,.95f,n.z);
 c+=V(109,93,68)*bell((n.y+.18f)/.29f)*g(x,y,505,235,24,8)*(1-.32f*a.focus);
 c+=V(98,91,76)*bell((n.y+.08f)/.15f)*g(x,y,553,225,19,11)*a.focus;
 c+=V(75,57,33)*g(x,y,467,175,1.64f,5);
 c+=V(64,37,14)*g(x,y,469,205,1.54f,5);
 c+=V(71,62,42)*bell((n.y+.23f)/.15f)*g(x,y,531,234,32,12)*(1-.56f*a.focus);
 c+=V(28,19,13)*g(x,y,470,216,5.4f,4.1f);
 if(far)c+=V(27,13,5)*gate(179,224,11,y)*smooth(692,741,x);
 return c;
}
inline void mount(Model&m,bool far,const Action&a){
 auto path=[=](float u){return rim(far,u);};
 tube(m,618,54,path,[&](float t,V p,V n){
  float w=2.21f+2.6f*smooth(187,136,p.y)+1.72f*bell((p.x-(far?641:466))/11);
  if(!far)w+=.12f*smooth(170,218,p.y)+.63f*g(p.x,p.y,474,223,9,13);
  if(!far)w-=.92f*g(p.x,p.y,584,183,17,35);
  if(far)w-=.62f*g(p.x,p.y,691,222,58,20);
  w*=1+.026f*noise(p.x*.31f,p.y*.38f,676u)+.061f*noise(p.x*.14f,p.y*.12f,517u);
  return std::make_pair(w,polished(p,n,far,a));
 });
 // Hinge and the upper sweep of the brow, bowed across the lens.
 V A=far?V(703,123,-80):V(518,126,3);
 V B=far?V(761,141,-108):V(431,147,23);
 V C=far?V(737,164,-96):V(465,182,25);
 m.mesh(108,77,[=](float u,float v){
  V p=mix(B,mix(A,C,v),u);
  p.x+=(far?12.f:-14.f)*sinf(v*pi)*u;
  p.y-=8.8f*sinf(v*pi)*u+(far?5.f:2.2f)*sinf(pi*u)*(1-v);
  p.y+=1.6f*bell((u-.54f)/.16f)*(1-v);
  p.z+=6-4*v+2.6f*u+(far?0:2.81f);
  if(!far){
   p.x-=3.5f*v*sinf(pi*u);
   p.y+=2.64f*sinf(pi*u)*sinf(pi*v);
  }
  float glass=optics::Lens(far).surface(p).z;
  p.z=mix(p.z,glass+2.7f,gate(.57f,.96f,.27f,u)*.6f);
  V c=cellulose(p)*.75f;
  c+=V(107,111,115)*bell((v-.058f)/.068f)*ss((.64f-u)*3);
  c+=V(56,48,35)*bell((v-.81f)/.033f)*bell((u-.15f)/.11f);
  return Sample{p,c};
 });
 // Rivets and a sliver of exposed brass in the pivot.
 tube(m,32,14,[=](float t){return far?V(751+t*6,143+.94f*t,-101):V(440+t*4,148+.8f*t,22);},
  [=](float t,V p,V n){return std::make_pair(1.13f,V(241,218,184)*((far?.24f:.08f)+(far?.76f:.27f)*sat(n.z)));});
}
inline void build(Model&m,const Action&a){
 mount(m,false,a);mount(m,true,a);
 auto bridge=[](float t){return V{592+53*t,154+1.5f*sinf(t*pi)+1.9f*t,-23.8f-37.2f*t+5.2f*sinf(pi*t)};};
 tube(m,121,35,bridge,[&](float t,V p,V n){
  V c=cellulose(p)*.74f;
  float spec=bell((n.y+.45f)/.188f)*gate(.4f,.64f,.07f,t+.14f*a.yaw);
  c+=V(271,247,197)*(spec*ss(n.z));
  c+=V(76,55,37)*bell((n.y+.73f)/.16f)*gate(.18f,.78f,.14f,t);
  return std::make_pair(4.01f+5.04f*powf(fabsf((t-.5f)*2),3),c);
 });
 for(bool far:{true,false}){
  // A solid inward roll extends from the bridge to the nose pad.
  V top=far?V(623,154,-44):V(602,152,-19);
  V end=far?V(638,189,-54):V(589,188,-16);
  V shoulder=far?V(665,137,-62):V(580,132,-19);
  m.mesh(54,54,[=](float u,float v){
   V p=mix(mix(top,shoulder,u),end,v);
   p.x+=(far?-1.f:1.f)*(5.4f*sinf(pi*v)*u+1.7f*sinf(pi*v)*(1-u));
   p.z+=4*u-2*v+2*sinf(pi*u);
   if(far){
    p.x-=3.7f*sinf(v*pi)*(.91f-.34f*u);
    p.z+=3.97f*sinf(pi*u)*sinf(pi*v)+2.6f*sinf(v*pi)*u;
   }
   V c=cellulose(p)*(.76f+.62f*smooth(0,.13f,u));
   c+=V(36,17,8)*bell((v-.38f)/.098f);
   c+=V(136,123,98)*g(u,v,.14f,.06f,.05f,.03f);
   return Sample{p,c};
  });
 }
 static constexpr V arm[]={{265,117,-195},{306,119,-144},{349,128,-105},{385,138,-65},{426,146,1},{458,154,20}};
 tube(m,211,33,[](float t){return spline(arm,t);},[&](float t,V p,V n){
  float stripe=gate(425.8f,427.45f,1,p.x);
  V c=mix(V(5,4,7),V(90,78,49),stripe);
  float sky=powf(sat(dot(n,unit({-.46f,-.61f,.73f}))),12.f);
  c+=V(242,259,273)*sky*(.54f+.66f*bell((p.x-398+11*a.yaw)/28));
  c+=V(181,183,199)*stripe*smooth(.6f,1,n.z);
  c+=V(78,81,75)*bell((p.x-425)/2.5f)*smooth(.37f,.88f,n.z);
  return std::make_pair(3.59f+2.32f*ss((p.x-385)/59),c);
 });
 static constexpr V other[]={{674,119,-213},{703,123,-173},{724,135,-144},{753,142,-116}};
 tube(m,70,16,[](float t){return spline(other,t);},[](float t,V p,V n){
  return std::make_pair(3.77f,V(16,6,5)+V(34,16,8)*sat(dot(n,V(0,-.78f,.53f))));
 });
}
}
