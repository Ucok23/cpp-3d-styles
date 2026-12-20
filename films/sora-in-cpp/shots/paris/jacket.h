#pragma once
#include "atelier.h"
namespace suit {
// Curves along the edge of the drooping shoulder and the stand collar.
inline float drape(float x){
 static constexpr float contour[][2]={{-230,618},{-70,485},{11,437},{57,407},{102,390},{128,381},{135,368},{157,346},{193,329},{244,298},{280,290},{460,309},{591,339},{649,378},{690,398},{744,418},{792,443},{815,450},{831,454},{852,470},{882,519},{910,578},{952,728}};
 return curve(contour,x);
}
inline float fold(float y){
 return 125+.181f*(y-432)+.00072f*sq(y-449)+1.53f*sinf(y*.053f);
}
inline float collar(float y){return 246+.33f*(y-332)+.00115f*sq(y-332);}
// An over-under weave, with each yarn slipping sideways by a slightly different
// amount in a coarse yarn cell. Coarse wale light is separate from yarn colour.
struct Weave {
 float relief,cream,variation,sheen;
 Weave(float x,float y){
  float u=x+.49f*y+.08f*noise(x*.42f,y*.48f,1u)+2.1f*noise(x*.079f,y*.047f,3u);
  float v=y-.54f*x+.13f*noise(x*.56f,y*.38f,20u)+2.7f*noise(x*.053f,y*.061f,5u);
  u*=.292f; v*=.303f;
  int i=int(floorf(u)),j=int(floorf(v));
  float a=fract(u),b=fract(v);
  float w=randCell(i,j,16),t=randCell(i,j,11);
  bool plain=((i+j+int(21+9*w))&1)!=0;
  float strand=(plain?a:b)-.5f+.22f*w;
  float across=(plain?b:a)-.5f;
  float cord=bell((strand+.15f*sinf(across*8+w*3))/.381f)*(.65f+.35f*bell(across/.44f));
  float shine=bell((strand+.2f+.13f*sinf(across*9+w*3))/.17f)*bell((across-.1f)/.42f);
  float nap=noise(x*.44f,y*.57f,8u);
  float rough=noise((x+y*.55f)*.18f,(y-x*.42f)*.29f,31u);
  float longYarn=noise(u*.54f,v*.86f,14u);
  float species=.47f*t+.36f*longYarn+.51f*nap+.34f*rough;
  cream=smooth(.047f,.64f,species)*(.63f+.56f*cord);
  variation=33*rough+31*nap+17*w+16*longYarn+12*noise(u*.15f,v*.21f,4u);
  sheen=19*shine+14*cord-8;
  relief=cord*.74f+nap*.34f+.15f*rough;
 }
};
inline float lapel(float x,float y){
 float seam=x-fold(y);
 return 26*bell((seam-20)/33)-13*bell((seam+8)/16)-10*bell((seam-58)/18)+14*bell((seam-96)/32);
}
inline float height(float x,float y,float edge){
 float d=x-250;
 float thickness=88*smooth(-6,88,edge)+13*bell((edge-8)/16);
 return -352+thickness+lapel(x,y)-.00059f*d*d-89*smooth(collar(y)-8,collar(y)+17,x)*smooth(649,581,x);
}
inline V tweed(float x,float y,float edge,const Weave&w){
 float seam=x-fold(y);
 float dist=collar(y)-x;
 float n=noise(.046f*x,.022f*y,162u);
 float sky=bell(edge/26);
 float broadHalo=bell((edge-6)/59);
 float groove=bell((seam+4)/9),lap=bell((seam-8)/14);
 float ridge=bell((seam-34)/28),shadow=bell((seam-55)/27);
 float glaze=bell((seam-96)/31);
 V base=V(35,25,26)+V(10,14,16)*smooth(261,70,x);
 base+=V(149,153,157)*w.cream;
 base+=V::all(.91f*w.variation+.86f*w.sheen);
 base+=V(29,12,5)*sat(n*1.23f)+V(17,11,4)*bell((seam-25)/16)*smooth(437,531,y);
 base*=.86f-.23f*shadow+.21f*glaze-.19f*ridge;
 base*=1-.30f*smooth(83,-12,dist);
 base*=1-.23f*smooth(380,543,y);
 base+=V(22,23,23)*broadHalo+V(20,20,17)*sky;
 base+=V(13,18,17)*smooth(-30,-92,seam);
 base+=V(24,24,22)*lap+V(1,4,8)*smooth(-40,-11,seam);
 base*=1-.72f*groove-.18f*bell((seam+16)/17);
 base*=1-.2f*bell((seam-58)/13);
 base*=1-.38f*bell((dist-1)/12);
 base+=V(5,7,10);
 base-=V(24,23,21)*g(seam,y,69,419,28,69);
 base+=V(12,10,7)*g(seam,y,26,451,14,65);
 base-=V(22,24,29)*g(x,y,212,370,31,44);
 base*=1-.16f*bell((seam-110)/68)*smooth(510,354,y);
 base+=V(10,9,10)*smooth(95,135,x);
 base*=1-.096f*bell((seam+68)/54);
 V daylight(98,51,26);
 V amber(1,.72f,.47f);
 float gather=14*noise(x*.041f,y*.05f,45u)+8*noise(.027f*x,.039f*y,9u);
 daylight+=V(6,13,22)*smooth(526,390,y)+V(20,24,33)*sky;
 daylight+=V(22,28,33)*bell((edge-3)/13)*smooth(617,679,x);
 daylight+=amber*(w.variation*.74f+w.sheen*.55f+gather+45*w.cream);
 daylight+=V(12,12,9)*g(x,y,677,448,54,72)+V(1,12,12)*bell((x-816)/58);
 daylight*=1-.65f*g(x,y,603,496,57,60)-.19f*g(x,y,718,462,37,26);
 daylight*=1-.19f*bell((x-640-.3f*(y-489))/10);
 return mix(base,daylight,smooth(475,609,x));
}
inline void surface(Model&m,bool left){
 auto&cloth=m.mesh(left?1270:627,left?746:337,[=](float u,float v){
  float x=left?mix(-202.f,423.f,u):mix(423.f,952.f,u);
  float y0=drape(x)+.68f*noise(x*.19f,127.3f,22u);
  float y=y0+(712-y0)*v,edge=y-y0;
  Weave w(x,y);
  float z=height(x,y,edge)+w.relief;
  return Sample{{x,y,z},tweed(x,y,edge,w)};
 });
 cloth.shadeNormals([&](Sample&s,V n,float u,float v){
  float a=sat(dot(n,V(-.79f,-.56f,.24f))),b=sat(dot(n,V(.75f,-.53f,.39f)));
  s.c*=.84f+.35f*(left?a:b);
  s.c+=V(5,7,8)*(a*a);
  if(!left)s.c*=.933f;
  if(left){
   float press=1-.21f*smooth(137,221,s.c.x);
   s.c*=press;
   s.c=mix(s.c,V(67,70,77),.061f);
  }
 });
}
// The soft blue shirt wraps round the throat. A strip of its warm-lit return
// is visible on the opposite side only as the chin comes up.
inline void shirt(Model&m){
 m.mesh(201,501,[](float u,float v){
  float y=mix(295.f,659.f,v);
  float width=15+.108f*(y-311)+.00058f*sq(y-311);
  float x=collar(y)+u*width+3.1f+1.77f*sinf(.039f*y)+3.2f*smooth(411,510,y);
  float z=-225+22*sinf(u*pi)-19*v-44*smooth(.19f,.01f,v);
  z+=1.9f*bell((u-.17f)/.071f)-3.1f*bell((u-.237f)/.093f);
  float weave=x*.8f+.78f*y;
  float rib=sinf((y+.54f*x)*.62f+noise(x*.065f,y*.038f,8u)*1.2f);
  V c=V(61,94,114)+V(7,12,11)*g(x,y,344,457,96,63);
  c+=V::all(noise(x*.086f,y*.094f,8u)*12+sin(weave*3)*4+noise(x*.63f,y*.71f,2u)*7);
  c+=V::all(16*noise(x*.11f,y*.086f,4u)+9*noise(x*.2f,y*.31f,51u)+rib*7);
  c+=V(9,12,15)*bell((u-.35f)/.27f);
  c*=.21f+.79f*smooth(.05f,.26f,u)*smooth(1.073f,.67f,u);
  c*=1-.34f*bell((u-.09f)/.04f);
  c+=V(86,50,25)*smooth(389,475,x)*smooth(463,536,y);
  c*=.91f+.052f*noise(.04f*x,.083f*y,95u);
  c+=V(-9,-4,2)*gate(328,440,51,y);
  c+=V(5,11,13)*gate(424,467,11,y)*bell((u-.41f)/.26f);
  c*=1-.13f*gate(353,441,27,y);
  return Sample{{x,y,z},c};
 });
 m.mesh(172,223,[](float u,float v){
  float y=409+202*v;
  float x=489-.11f*(y-476)+(.19f+.47f*u)*(184)+23*smooth(.04f,1,v)*u;
  float line=579+.54f*(y-502)-.0011f*sq(y-502);
  float d=x-line;
  float z=-230+19*bell((d+2)/28)-18*bell((d+29)/23);
  V c=V(16,9,5)+V(26,13,4)*bell((d+26)/12);
  float lit=smooth(-10,-3,d)*smooth(24,15,d);
  float stitch=8*noise(x*.26f,y*.29f,8u)+8*noise(.43f*x,.81f*y,15u);
  V rim=V(185,145,97)+V(18,27,31)*bell((d-6)/4)+V::all(14*sinf(.92f*x-.56f*y)+stitch);
  c=mix(c,rim,lit);
  c*=smooth(451,536,y);
  c*=1-.57f*g(x,y,581,455,82,48);
  return Sample{{x,y,z},c};
 });
}
// Sternocleidomastoid, pressure at the collar and shadow cast by the jaw.
inline void neck(Model&m){
 m.mesh(479,412,[](float u,float v){
  float y=mix(236.f,562.f,v);
  float low=y-295;
  float left=253+.129f*low+.00216f*low*low;
  float x=mix(left,586.f-54*(y-242)/317,u);
  float d=y-.67f*x-146.f+.0009f*sq(x-404);
  float z=-292+64*bell((x-452)/108)+25*bell((y-433)/92);
  z+=12*bell((d-7)/26)-4*bell((d+24)/7)-7*bell((d-29)/9);
  V c=V(47,31,27)+V(64,55,48)*g(x,y,313,379,66,89);
  c+=V(68,35,20)*g(x,y,486,540,42,26);
  c+=V(20,23,36)*g(x,y,370,419,38,57);
  c+=V(11,15,21)*g(x,y,320,366,31,63);
  c*=1-.77f*bell((x-left)/22)-.34f*bell((d+15)/17);
  c*=1-.51f*g(x,y,461,476,65,31);
  c-=V(12,13,17)*g(x,y,455,533,73,27);
  c+=V(7,9,12)*g(x,y,334,418,33,39);
  c*=1-.27f*gate(274,313,24,x)*gate(303,342,23,y);
  c-=V(17,9,8)*bell((x-301-.48f*(y-376))/11)*gate(337,449,26,y);
  c+=V(15,15,16)*bell((d-6)/11)*bell((x-367)/86);
  c+=V(6,5,6)*noise(.14f*x,.19f*y,33u)+V::all(noise(.45f*x,.51f*y,32u)*6);
  for(int i=0;i<4;i++){
   float l=d+.55f*noise(x*.05f,y*.08f,13u)-11*i+18;
   c+=V(4,6,7)*(bell((l+1.7f)/1.8f)-bell(l/1.4f))*g(x,y,365,395,55,58);
  }
  return Sample{{x,y,z},c};
 });
}
inline void build(Model&m){
 surface(m,true);surface(m,false);
 neck(m);shirt(m);
 Rand r(679315);
 for(int h=0;h<39254;h++){
  float x=r.range(-144,858);
  float y=drape(x)+r.range(1,h<4482?10:166);
  if(x>collar(y)&&x<618)continue;
  float z=height(x,y,y-drape(x))+r.range(.5f,2);
  V p(x,y,z),q(x+r.range(-4,4),y-r.range(1,5),z+1);
  V c=tweed(x,y,y-drape(x),Weave(x,y))+V::all(r.range(-23,29));
  m.hair(p,q,c,r.range(.18f,.76f),r.range(.2f,.67f));
 }
}
inline void paint(Canvas&c,const Model&m,const Action&a){
 V root=a.project({268,316,-263});
 float tilt=a.roll*.382f;
 float exhale=sin(a.f*.043f+.2f)+.25f*sinf(.085f*a.f);
 static constexpr float pull[][2]={{0,13},{50,13},{76,16},{110,11},{134,-3},{157,-3},{189,9},{214,-7},{246,-19},{267,-14},{300,-8},{345,-4},{380,1},{400,0},{459,-3},{507,0},{550,4},{599,8}};
 static constexpr float sway[][2]={{0,2},{76,13},{100,8},{150,-2},{189,3},{227,-8},{267,-10},{294,-5},{331,0},{402,-4},{453,1},{503,5},{557,8},{599,6}};
 float drapeShift=curve(pull,a.f),shirtShift=curve(sway,a.f);
 // The right shoulder retracts as he shifts his weight into the window.
 // The cloth follows the collar after a short delay, then settles again.
 static constexpr float shoulder[][2]={
  {0,34},{28,49},{54,61},{79,52},{111,28},{135,12},{157,15},
  {191,21},{225,24},{270,17},{325,12},{379,9},{404,7},{463,8},
  {528,14},{569,22},{599,18}};
 float retraction=curve(shoulder,a.f);
 float settle=curve(shoulder,a.f-3.6f)-retraction;
 auto pose=[&](V p){
  float x=p.x-268,y=p.y-316;
  float l=a.scale*.78f+.22f;
  float loosen=(7.4f+14.f*a.yaw)*smooth(422,549,p.y);
  float shift=mix(drapeShift,shirtShift+loosen,smooth(144,279,p.x))*smooth(614,401,p.x);
  float flexion=gate(175,237,53,a.f);
  shift+=flexion*gate(273,394,43,p.x)*gate(418,460,39,p.y)*8.1f;
  shift+=-5.5f*smooth(712,895,p.x);
  float farSleeve=smooth(594,861,p.x);
  float shoulderTop=smooth(547,786,p.x);
  float sink=shoulderTop*(.094f*retraction+.42f*settle+1.21f*exhale);
  float spring=(.15f+.49f*smooth(383,542,p.y))*(.39f+.61f*smooth(336,141,p.x));
  shift+=a.cuffLag.x*spring;
  sink+=a.cuffLag.y*spring;
  shift-=farSleeve*(.89f*retraction+.61f*settle+12.f*flexion*smooth(452,519,p.y));
  shift+=(3.6f*smooth(0,.24f,a.yaw)-.9f)*gate(235,365,51,p.x);
  shift+=smooth(147,35,p.x)*(2.7f+1.21f*exhale);
  shift-=1.9f*gate(247,322,31,p.x)*gate(347,378,35,p.y);
  shift-=3.3f*gate(299,413,22,p.x)*gate(474,510,37,p.y);
  return V{root.x+x*(l-.185f*a.yaw)-tilt*y+8-11*a.sun+shift,
           root.y+y*l+tilt*x+sink+6.7f*a.sun*sat(x/490)+exhale*(1.7f+.9f*sat(x/406))+2.3f*smooth(655,902,p.x),p.z};
 };
 for(auto&g:m.sheets)c.draw(g,[&](const Sample&s){return Pixel{pose(s.p),s.c};});
 for(auto&h:m.hairs)c.line(pose(h.a),pose(h.b),h.color,h.width,h.alpha);
}
}
