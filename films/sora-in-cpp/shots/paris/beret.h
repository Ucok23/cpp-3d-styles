#pragma once
#include "portrait.h"
#include "skin_light.h"
namespace bonnet {
inline V hem(float u){
 static constexpr V a[]={
 {165,91,-314},{174,117,-302},{197,137,-248},{220,134,-209},{251,123,-155},
 {295,109,-99},{340,94,-58},{395,71,-21},{455,45,8},{499,27,24},
 {548,3,20},{605,-15,-7},{651,-27,-59},{691,-30,-93},{707,-39,-134},{712,-58,-165}};
 return spline(a,u);
}
inline V point(float u,float v){
 V p=hem(u);float t=powf(v,1.045f);
 float a=smooth(.68f,.08f,u),b=smooth(.63f,1,u);
 p.x+=a*(151*t+5*sqrtf(t)-17*sinf(pi*1.86f*t))-b*87*t;
 p.y-=t*256+7*bell((u-.47f)/.166f)*expf(-3.15f*v);
 p.y+=1.53f*noise(u*21,t*4,34u)-1.29f*bell((u-.16f)/.041f);
 p.z+=19*sinf(v*8)*expf(-v*4)-sq(t)*39+53*bell((u-.17f)/.146f);
 p.z+=68*smooth(.04f,.66f,v)*bell((u-.24f)/.26f);
 p.z+=27*bell((u-.23f)/.27f)*smooth(.08f,.52f,v);
 // The fabric is drawn together at the welt. Where the compression
 // releases, two deep folds branch into the soft volume above them.
 float x=p.x,y=p.y;
 float bend=noise(x*.031f,y*.021f,91u)*2.47f;
 float left=x-(181+.464f*(89-y)+2.7f*sinf(y*.074f)+bend);
 float inner=x-(226+.376f*(42-y)+2.41f*sinf(y*.058f)-bend);
 float middle=x-(277+.358f*(49-y)+4.87f*sinf(y*.054f)+bend);
 float core=x-(361+.48f*(27-y)+4.21f*sinf(y*.049f)+bend);
 float right=x-(537-.227f*(y+26)+9*sinf(y*.07f)+bend);
 float ridge=13*bell((left-6)/13)-12*bell((left+8)/7);
 ridge+=6*bell((inner+9)/22)-6*bell((inner-7)/11);
 ridge+=19*bell((middle-13)/22)-9*bell((middle+8)/11);
 ridge+=18*bell((core-16)/29)-14*bell((core+16)/14);
 ridge+=13*bell((right+12)/21)-13*bell((right-11)/19);
 ridge-=12*bell((middle-45)/8)*bell((y+23)/22);
 p.z+=ridge*smooth(.011f,.159f,v);
 p.z-=19*bell((u-.012f)/.051f)*smooth(.03f,.24f,v);
 p.z+=.88f*noise(x*.044f,y*.027f,3u)+.31f*noise(x*.11f,y*.081f,135u);
 p.x-=5*bell((u-.009f)/.03f)*bell((y-74)/27);
 p.z+=11.34f*bell((u-.021f)/.04f)*bell((y-67)/35);
 p.x+=13.11f*bell((u-.028f)/.05f)*bell((y-63)/34);
 p.y+=2.6f*bell((u-.09f)/.12f)*smooth(.24f,.11f,v);
 p.x+=4*bell((u-.96f)/.066f)*bell((v-.085f)/.061f);
 return p;
}
inline V felt(V p,float u,float v){
 float x=p.x,y=p.y;
 float wool=noise(x*.73f,y*.9f,3u)*12+noise(x*.36f,y*.45f,37u)*8;
 wool+=noise(x*.169f,y*.15f,81u)*5+noise(x*.036f,y*.049f,9u)*4.5f;
 V f=mix(V(48,34,30),V(22,14,15),smooth(182,422,x));
 f+=V(16,12,11)*smooth(364,643,x);
 f+=V(61,31,12)*smooth(574,731,x);
 f+=V(1,.94f,.92f)*wool*(.52f+.39f*smooth(5,66,f.x));
 f*=.62f+.38f*smooth(-.013f,.22f,v);
 return f;
}
inline void feltCap(Model&m){
 auto&cap=m.mesh(947,343,[](float u,float v){
  V p=point(u,v);
  return Sample{p,felt(p,u,v)};
 });
 tissue::shade(cap,[&](Sample&s,const tissue::Surface&patch){
  float u=patch.i/float(cap.nx),v=patch.j/float(cap.ny);
  V p=s.p;float x=p.x,y=p.y;
  auto outward=[&](int gap){
   return unit(cross(patch.get(0,gap)-patch.get(0,-gap),patch.get(gap,0)-patch.get(-gap,0)));
  };
  V n=unit(outward(4)+outward(9));
  V l=unit(V(-.69f,-.48f,-.36f));
  float visibility=patch.visibility(n,4);
  float key=sat(dot(n,l));
  float sky=sat(dot(n,unit({-.85f,-.36f,.39f})));
  float left=smooth(381,169,x+.33f*y);
  float top=smooth(.012f,.16f,v);
  float warmth=smooth(508,716,x);
  s.c*=visibility*(.74f+.29f*sky+.18f*left+.12f*warmth);
  s.c+=V(34,29,24)*(sq(key)*(.48f+.75f*left));
  s.c+=V(17,15,14)*(sky*top*visibility);
  s.c+=V(46,44,36)*bell((x+.45f*y-221)/7.6f)*smooth(.13f,.26f,v);
  s.c+=V(21,16,11)*bell((x+.38f*y-286)/13)*top;
  s.c+=V(14,11,9)*bell((x+.52f*y-362)/16)*top;
  s.c-=V(14,9,6)*bell((x+.5f*y-347)/13)*top;
  s.c+=V(143,132,106)*bell(u/.021f)*smooth(.01f,.25f,v);
  s.c+=V(73,72,66)*bell((u-.052f)/.019f)*bell((y-71)/25);
  s.c-=V(44,39,36)*bell((u-.077f)/.013f)*bell((y-62)/32);
  s.c+=V(21,15,6)*bell((x+.5f*y-204)/16)*smooth(.013f,.06f,v);
  float line=x+.46f*y-215-4.57f*sinf(.047f*y);
  s.c-=V(34,33,28)*bell((line+8)/5.4f)*smooth(.057f,.177f,v);
  s.c+=V(31,29,24)*bell((line-1)/4.7f)*smooth(.045f,.12f,v);
  s.c-=V(31,26,25)*bell((x+.31f*y-248)/15)*smooth(.14f,.41f,v);
  s.c+=V(15,9,7)*bell((x+.14f*y-246)/6.3f)*smooth(.15f,.22f,v);
  s.c-=V(21,17,14)*bell((x+.64f*y-328)/18)*smooth(.1f,.33f,v);
  s.c+=V(14,8,4)*bell((x+.54f*y-390)/22)*smooth(.21f,.39f,v);
  s.c*=1-.42f*bell((x+.44f*y-303)/42)*smooth(.11f,.39f,v);
  float wool=x+.39f*y+5.33f*sinf(y*.049f)+4.71f*noise(.024f*x,.028f*y,61u);
  s.c*=1-.36f*bell((wool-322)/86)*smooth(.042f,.29f,v);
  s.c+=V(15,9,8)*bell((wool-329)/12)*smooth(.18f,.35f,v);
  s.c-=V(21,14,11)*bell((wool-264)/14)*smooth(.16f,.34f,v);
  s.c+=V(21,19,13)*bell((wool-281)/9)*smooth(.17f,.41f,v);
  s.c+=V(13,10,9)*bell((wool-361)/31);
  s.c+=V(11,6,4)*bell((wool-437)/29)*top;
  s.c+=V(9,4,3)*bell((wool-513)/72)*top;
  s.c-=V(16,13,11)*smooth(.051f,.012f,v)*bell((u-.49f)/.26f);
  s.c+=V(44,19,3)*warmth*bell((u-.905f)/.038f);
 });
 m.mesh(525,23,[](float u,float v){
  V p=point(u,0);
  p.z-=2.1f+27*v;
  p.y+=4*sinf(v*pi)-2*v;
  p.x+=11*v*smooth(.4f,0,u);
  float lit=smooth(.31f,.04f,u)+.37f*smooth(.61f,.83f,u);
  V c=V(16,11,12)+V(27,18,11)*lit;
  c*=1-.45f*v;
  c+=V::all(4.3f*noise(p.x*.43f,p.z*.23f,113u));
  return Sample{p,c};
 });
 Rand r(594048);
 for(int i=0;i<15127;i++){
  float u=r.u(),v=r.u()*.64f;
  if(i%6==0)v=.011f*r.u();
  if(i%13==0)u=.014f*r.u();
  V p=point(u,v);p.z+=r.range(.77f,3.f);
  V q=p+V{r.range(-3.8f,2.8f),r.range(-2.9f,3.7f),1};
  V c=felt(p,u,v)+V::all(r.normal()*22+16);
  if(u<.026f)c+=V(93,83,57)*r.u();
  m.hair(p,q,c,r.range(.14f,.54f),r.range(.25f,.72f));
 }
}
inline void directional(Grid&g,const Action&a){
 g.shadeNormals([&](Sample&s,V n,float u,float v){
   V n0=a.rotate(n)/a.scale;
   if(n0.x>0&&s.p.x<265&&n.z<.17f)n0=-n0;
   float left=smooth(557,160,s.p.x+.24f*s.p.y);
   float edge=powf(1-sat(n0.z),2.15f);
   float spec=sat(dot(n0,unit({-.78f,-.49f,-.41f})));
   float b=smooth(.006f,.134f,v)*(.86f+.14f*noise(s.p.x*.36f,s.p.y*.42f,119u));
   s.c+=V(13,14,16)*(edge*(.45f+.55f*left)*b);
   s.c+=V(17,14,11)*(b*spec*left);
   s.c+=V(9,7,3)*bell((u-.009f)/.014f);
   float salt=noise(s.p.x*.26f,s.p.y*.36f,93u)+.4f*noise(s.p.x*.54f,s.p.y*.88f,95u);
   s.c*=V(.94f,.907f,.952f);
   s.c+=V(7,6,6)*salt;
   s.c-=V(3,3,3)*left;
   s.c+=V(9,8,8)*noise(s.p.x*.077f,s.p.y*.118f,17u)*left;
 });
}
}
