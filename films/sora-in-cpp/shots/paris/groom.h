#pragma once
#include "portrait.h"
#include "mouth.h"
namespace groom {
using face::skull;

inline float top(float x){
 static constexpr float path[][2]={{283,151},{310,134},{326,142},{338,168},{348,223},{359,246},{375,271},{395,292},{414,315},{429,326},{445,358},{477,379},{491,373},{513,374},{539,374},{558,374},{583,375},{599,374},{615,370},{630,363},{643,358},{657,355},{673,328}};
 return curve(path,x);
}
inline float coverage(float x,float y){
 float width=27-20*smooth(393,453,x)-4*smooth(518,560,x);
 float n=noise(x*.059f,y*.047f,57u)*4.4f+noise(.132f*x,.17f*y,75u)*1.7f;
 float start=top(x)+n*(1-.69f*gate(534,626,25,x));
 float exposed=smooth(start-width,start+width,y);
 float edge=smooth(face::nearEdge(y)-4,face::nearEdge(y)+2,x)*smooth(face::farEdge(y)+3,face::farEdge(y)-1,x);
 float cheek=g(x,y,382,288,76,92)+.39f*g(x,y,400,350,60,72);
 float density=1-.54f*cheek+.34f*bell((x-323)/19);
 return sat(exposed*edge*density);
}
inline V beardBase(float x,float y){
 // Broad cheek, shadow under the upper lip, silver jaw edge, darker soul
 // patch and pale copper tips where the key grazes the far side.
 V silver=V(80,85,92)+V(28,25,22)*g(x,y,336,247,55,122);
 silver+=V(19,17,15)*g(x,y,367,326,79,82);
 silver-=V(17,20,24)*g(x,y,415,354,46,58);
 silver-=V(19,22,24)*g(x,y,445,437,52,44);
 silver+=V(15,12,12)*g(x,y,402,433,34,22);
 silver+=V(21,29,32)*g(x,y,466,405,33,51);
 silver-=V(22,22,24)*g(x,y,472,434,31,19);
 V chin=V(54,49,51)+V(35,45,51)*g(x,y,466,472,74,43);
 chin+=V(15,19,26)*g(x,y,510,447,32,25);
 chin-=V(19,20,28)*g(x,y,503,410,46,30);
 chin+=V(50,38,29)*g(x,y,553,454,32,49);
 chin-=V(18,21,25)*g(x,y,581,470,31,45);
 chin+=V(15,6,1)*g(x,y,548,413,32,54);
 chin*=.68f+.32f*smooth(523,474,y);
 V c=mix(silver,chin,smooth(429,479,x-9*bell((y-408)/18)));
 V copper=V(91,46,27)+V(40,27,19)*g(x,y,611,459,68,50);
 copper+=V(72,80,60)*g(x,y,646,451,44,44);
 copper+=V(41,24,9)*g(x,y,610,397,39,29);
 copper+=V(39,23,11)*g(x,y,637,380,24,17);
 copper-=V(49,33,21)*g(x,y,650,381,13,16);
 copper-=V(21,20,18)*g(x,y,577,410,33,21);
 copper+=V(45,41,31)*g(x,y,662,411,26,37);
 copper-=V(21,14,10)*g(x,y,590,475,19,43);
 c=mix(c,copper,smooth(531,600,x+22*bell((y-398)/35)));
 c+=V(15,12,12)*g(x,y,556,418,14,35);
 float lowerShade=g(x,y,520,381,64,25);
 c*=1-.47f*lowerShade;
 c*=1-.37f*g(x,y,491,398,33,29);
 c+=V(17,9,6)*g(x,y,506,386,29,25);
 c+=V(22,10,8)*g(x,y,527,404,31,32);
 c+=V(13,7,5)*g(x,y,488,442,27,36);
 c+=V(13,11,8)*g(x,y,456,399,16,36);
 c+=V(23,14,4)*g(x,y,665,387,20,18);
 c+=V(15,7,3)*g(x,y,595,402,24,24);
 c-=V(25,17,8)*g(x,y,654,382,17,11);
 c+=V(32,29,24)*g(x,y,635,453,29,32);
 c+=V(16,14,8)*g(x,y,663,423,11,21);
 c-=V(19,11,7)*g(x,y,561,482,22,29);
 c+=V(26,15,10)*g(x,y,550,451,17,16);
 c+=V(23,12,7)*g(x,y,562,397,16,20);
 c+=V(29,14,11)*g(x,y,575,429,17,25);
 c-=V(24,16,11)*g(x,y,597,412,22,22);
 c+=V(21,13,10)*g(x,y,519,440,24,21);
 c-=V(15,19,26)*g(x,y,521,425,26,11);
 c-=V(18,14,9)*g(x,y,495,394,23,29);
 c+=V(28,14,3)*g(x,y,610,374,24,12);
 // The lower lip shuts light out of the long white curls. The lateral
 // side catches the moving amber reflection off the window frame.
 c+=V(10,16,18)*g(x,y,384,307,46,48);
 c+=V(7,10,12)*g(x,y,409,365,36,27);
 c-=V(20,19,22)*g(x,y,427,421,32,25);
 c+=V(6,17,23)*g(x,y,455,452,38,28);
 c-=V(32,25,20)*g(x,y,528,463,41,42);
 c-=V(26,29,29)*g(x,y,555,487,19,24);
 c-=V(11,7,8)*g(x,y,501,414,32,18);
 c+=V(12,6,3)*g(x,y,556,390,22,26);
 c+=V(32,37,26)*g(x,y,641,445,37,35);
 c+=V(21,15,8)*g(x,y,623,476,46,30);
 c+=V(47,29,16)*g(x,y,664,400,21,39);
 c+=V(16,12,12)*g(x,y,617,399,20,42);
 c-=V(13,14,10)*g(x,y,649,393,10,19);
 c+=V(10,8,5)*g(x,y,631,375,19,13);
 c+=V(41,9,-3)*g(x,y,567,406,59,47);
 c+=V(23,8,-4)*g(x,y,518,422,43,40);
 c+=V(19,11,5)*g(x,y,600,471,59,36);
 c-=V(26,16,7)*g(x,y,655,380,15,11);
 c-=V(32,23,18)*g(x,y,485,390,32,31);
 c-=V(18,18,17)*g(x,y,432,419,27,24);
 c-=V(16,14,13)*g(x,y,387,384,33,24);
 c+=V(2,4,12)*g(x,y,437,460,42,22);
 c-=V(18,15,9)*g(x,y,590,387,37,21);
 c-=V(19,13,11)*g(x,y,544,399,43,25);
 c+=V(31,23,15)*g(x,y,633,391,33,25);
 c*=1-.34f*g(x,y,577,390,43,17);
 c-=V(26,14,5)*g(x,y,552,403,56,31);
 c+=V(13,14,12)*g(x,y,611,417,36,23);
 c+=V(17,13,9)*g(x,y,611,385,25,35);
 c+=V(13,7,3)*g(x,y,567,382,39,23);
 c+=V(8,12,14)*g(x,y,505,414,25,49);
 c-=V(17,16,13)*g(x,y,619,467,38,31);
 return c;
}
inline float chinZ(float x,float y){
 return skull(x,y)+6+5.5f*g(x,y,583,393,56,14)+5.1f*noise(.062f*x,.047f*y,94u)+5*bell((x-327)/15)+7*g(x,y,553,455,76,51);
}
inline V lay(float x,float y){
 float fan=smooth(218,293,y)*smooth(502,423,x);
 float jaw=smooth(366,460,y);
 float neck=smooth(398,338,x)*smooth(341,396,y);
 float side=smooth(511,650,x);
 float u=-.42f-.84f*fan+.18f*jaw+.21f*neck+.61f*side;
 u+=.49f*g(x,y,561,429,25,66);
 u-=.64f*g(x,y,519,409,39,42);
 u-=.21f*g(x,y,496,454,47,41);
 u+=.29f*g(x,y,557,472,12,28);
 u+=.34f*g(x,y,607,417,24,28);
 u+=.51f*g(x,y,644,406,23,24);
 u-=.27f*g(x,y,415,379,51,29);
 u-=.31f*g(x,y,502,457,51,52);
 u+=.42f*g(x,y,322,216,41,68);
 float v=1-.34f*fan+.43f*jaw+.39f*g(x,y,421,387,42,72);
 float curl=.34f*noise(.041f*x,.039f*y,4u)+.33f*noise(.023f*x,.019f*y,70u);
 return unit({u+curl,v-.48f*curl,.06f});
}
// The guiding vector is twisted in the tangent plane. Neighbours on a wisp
// share the main wave and part only in the last third of their arc.
struct Wisp{
 V root,rootDir,side;
 float length,radius,omega,phase,bend,pitch,wind;
 V path(float t,float offset,float delay,float fan)const{
  float spin=omega*t+phase;
  float spiral=radius*(sinf(spin)-sinf(phase))*(.58f+.73f*ss(t));
  float stray=offset+delay*t*.45f+fan*sq(t)+.32f*sinf(spin*1.52f+delay);
  V p=root+rootDir*(length*t)+side*(spiral+stray+bend*t*t+wind*sinf(pi*t));
  p.z+=pitch*sinf(pi*.87f*t)+radius*(cosf(spin)-cosf(phase))+.81f*delay;
  return p;
 }
};
inline void beard(Model&m){
 // A continuous dark, uneven undercoat fills the spaces between the curls.
 m.mesh(491,505,[](float u,float v){
  float y=125+v*389,x=mix(max(296.f,face::nearEdge(y)+.4f),face::farEdge(y)-.45f,u);
  float q=coverage(x,y);
  float z=chinZ(x,y);
  float rough=.14f*noise(.197f*x,.123f*y,4u)+.17f*noise(.079f*x,.053f*y,33u);
  V c=beardBase(x,y)*(.94f+.72f*rough);
  c+=V(10,8,7)*g(x,y,489,450,49,29);
  c-=V(24,21,14)*g(x,y,595,389,39,18);
  c-=V(34,27,15)*g(x,y,645,369,25,8);
  c+=V::all(noise(.283f*x,.143f*y,15u)*10);
  z-=14*(1-smooth(.13f,.78f,q));
  if(q<.3f)z-=11;
  return Sample{{x,y,z},c};
 });
 Rand r(410821);
 for(int i=0;i<7433;i++){
  float x=r.range(304,673),y=r.range(174,504);
  float q=coverage(x,y);
  if(q<.033f||r.u()>sqrtf(q)*1.08f)continue;
  float central=gate(483,594,53,x)*gate(406,481,26,y);
  float tangle=smooth(334,419,y)*smooth(640,550,x);
  V dir=lay(x,y);
  dir.x+=.18f*r.normal();dir.y+=.13f*r.normal();dir=unit(dir);
  V normal=unit({dir.y,-dir.x,.11f});
  float l=r.range(18,36)+7*tangle-4*g(x,y,380,302,71,55)+7*bell((x-324)/21);
  float fringe=face::farEdge(y)-x;
  float endY=514-.00283f*sq(x-555)-5.3f*g(x,y,522,503,31,51);
  l=min(l,max(4.f,(endY-y+r.normal()*2.96f)/max(.1f,dir.y)));
  if(fringe<12&&dir.x>0)l=min(l,max(4.f,(fringe+3)/dir.x));
  float z=chinZ(x,y)-3.1f+4.5f*q+r.range(0.f,4.f);
  if(y<251)z+=2;
  float rate=r.range(3.13f,9.11f),phi=r.range(0,tau);
  float amp=r.range(1.67f,4.2f)*min(1.f,.88f*l/(rate*4));
  float bend=.32f*l*r.bipolar();
  float prominence=r.range(2.7f,6.4f);
  Wisp w{{x,y,z},dir,normal,l,amp,rate,phi,bend,prominence,r.range(-2.6f,2.7f)};
  float tuft=r.normal(),salt=r.u();
  int count=2+int(5*r.u());
  bool silver=salt>.73f-.14f*g(x,y,372,322,87,78)+.13f*g(x,y,503,400,76,38);
  bool dark=salt<.185f;
  float cast=1-.68f*g(x,y,510,389,58,36)-.31f*g(x,y,616,392,41,18);
  V terracotta=beardBase(x,y);
  V icy=mix(V(160,184,203),V(200,158,103),smooth(537,605,x));
  float tone=.82f+.16f*tuft;
  for(int j=0;j<count;j++){
   bool stray=r.u()<.082f;
   float spread=stray?3.12f:1.44f;
   float offset=r.normal()*spread,delay=r.normal()*1.5f,fan=r.normal()*spread;
   float length=min(1.19f,r.range(.73f,1.08f)+(stray?.11f:0));
   V c=terracotta*(tone+.18f*r.normal());
   if(silver)c=mix(c,icy,r.range(.28f,.85f)*cast);
   if(dark)c*=r.range(.44f,.73f)+.21f*smooth(452,366,x);
   if(stray&&r.u()<.36f)c=icy*(r.range(.62f,1.f)*cast);
   c+=V::all(.8f*r.normal());
   float width=r.range(.68f,1.47f)*(stray?.79f:1.f);
   float opacity=r.range(.48f,.84f)*(.41f+.59f*ss(q*1.77f));
   if(y<362)opacity*=.29f;
   if(y<392)opacity*=1-.54f*gate(552,638,26,x);
   if(x<458)opacity*=1-.31f*smooth(323,372,x)*smooth(441,402,y);
   opacity*=1-.33f*g(x,y,622,423,57,56);
   opacity*=1-.34f*g(x,y,491,433,81,52);
   opacity*=1-.31f*g(x,y,576,397,72,32);
   V old=w.path(0,offset,delay,fan);
   int nodes=11+int(l*.14f);
   for(int k=1;k<=nodes;k++){
    float t=k/float(nodes);
    V p=w.path(t*length,offset,delay,fan);
    float strand=.82f+.16f*sinf(t*pi)+.16f*sinf(phi+rate*t+delay*.75f);
    V col=c*(strand*.94f);
    if(central>.2f)col*=1-.28f*smooth(451,506,p.y);
    col*=1-.26f*g(p.x,p.y,541,475,33,41);
    col+=V(19,15,8)*g(p.x,p.y,645,431,26,27);
    float opacityAt=opacity*(1-.37f*sq(t))*(.42f+.58f*smooth(.0f,.25f,t));
    m.hair(old,p,col,width*(1-.67f*t*t*t),opacityAt,2,(k-1)/float(nodes),t);
    old=p;
   }
  }
 }
}
inline float moustacheRoot(float x){
 static constexpr float p[][2]={{449,419},{463,379},{478,351},{496,331},{513,315},{539,305},{557,304},{574,306},{592,308},{621,311},{647,308},{658,304},{667,311},{675,331}};
 return curve(p,x);
}
inline float moustacheTip(float x){
 static constexpr float p[][2]={{449,419},{463,405},{481,384},{504,374},{527,370},{547,366},{561,364.7f},{575,366.3f},{589,369.9f},{599,368.9f},{617,363.9f},{638,358.3f},{656,358.8f},{669,368},{675,360}};
 return curve(p,x);
}
inline V lipHair(float x,float y) {
 V c=V(48,33,35)+V(14,17,22)*g(x,y,517,343,39,20)+V(7,11,13)*g(x,y,546,330,34,21);
 c+=V(17,20,26)*g(x,y,478,365,22,26);
 c-=V(8,9,8)*g(x,y,530,361,26,11);
 V warm=V(106,59,30)+V(94,76,47)*g(x,y,656,325,29,26);
 warm+=V(31,25,15)*g(x,y,644,347,20,15);
 c=mix(c,warm,smooth(571,635,x));
 c*=.42f+.58f*smooth(moustacheRoot(x)-2,moustacheRoot(x)+16,y);
 c*=.51f+.49f*smooth(moustacheTip(x)+3,moustacheTip(x)-10,y);
 c-=V(8,7,6)*bell((x-597)/7);
 c+=V(12,6,3)*g(x,y,540,328,56,22);
 c+=V(39,37,23)*g(x,y,637,345,33,27);
 c-=V(12,11,13)*g(x,y,540,329,28,16);
 c*=1-.39f*g(x,y,540,311,28,15);
 c*=1-.31f*g(x,y,580,313,27,10);
 c*=1-.24f*g(x,y,610,344,15,32);
 c+=V(23,19,21)*g(x,y,488,348,22,23);
 c+=V(19,11,4)*g(x,y,600,344,18,26);
 c-=V(22,20,17)*g(x,y,622,345,16,22);
 c+=V(39,33,20)*g(x,y,652,317,26,11);
 c+=V(8,5,6)*g(x,y,567,310,23,11);
 c+=V(21,13,9)*g(x,y,599,321,17,27);
 c-=V(8,11,14)*g(x,y,540,342,41,19);
 c+=V(15,3,1)*g(x,y,602,346,46,22);
 c+=V(5,1,3)*g(x,y,555,341,56,22);
 c-=V(11,12,11)*g(x,y,511,343,42,27);
 c*=1-.27f*g(x,y,550,337,61,31);
 return c;
}
inline float moustacheZ(float x,float y){
 float back=skull(x,y);
 float z=11+15*g(x,y,564,342,75,35)+16*g(x,y,641,337,42,29);
 z-=8*gate(541,639,24,x)*gate(291,311,17,y);
 float t=sat((y-moustacheRoot(x))/max(4.f,moustacheTip(x)-moustacheRoot(x)));
 // Thickest at the windward wing, where the growth turns around the mouth.
 float roll=smooth(291,323,y)*smooth(398,352,y);
 z+=roll*(7*g(x,y,567,336,39,51)+39*g(x,y,646,334,46,48)+14*g(x,y,668,327,25,47));
 z+=2.2f*noise(.13f*x,.087f*y,9u)+4*sin(pi*t);
 z-=6*gate(485,537,21,x)*smooth(346,375,y);
 return back+z;
}
inline void moustache(Model&m){
 m.mesh(342,113,[](float u,float v){
  float x=454+213*u;
  float t=moustacheRoot(x)+5.4f+4.7f*noise(.085f*x,1.6f,351u);
  float d=moustacheTip(x)-11.4f+5.3f*noise(.14f*x,2.1f,352u);
  float y=mix(t,d,v);
  float z=moustacheZ(x,y)-5;
  z-=26*bell(v/.18f)+9*bell((1-v)/.15f);
  float grain=noise(x*.28f-y*.08f,y*.102f,52u)*9+noise(x*.108f,y*.069f,98u)*10;
  V c=lipHair(x,y)*.67f+V::all(grain);
  c*=1-.27f*bell((x-541)/34)*smooth(337,359,y);
  return Sample{{x,y,z},c};
 });
 Rand r(95216);
 for(int i=0;i<565;i++){
  float x=r.range(467,666);
  float t=r.u();
  float y=mix(moustacheRoot(x),moustacheTip(x)-5,t*.68f)+r.normal()*2.8f;
  float left=smooth(573,484,x);
  float right=smooth(577,666,x);
  float drift=-.17f-.49f*left+.42f*right+.11f*r.normal();
  float z=moustacheZ(x,y)+r.range(-4.f,5.f);
  V dir=unit({drift,1,0}),normal=unit({dir.y,-dir.x,.04f});
  float len=moustacheTip(x)-y+r.normal()*3.05f;
  len=min(max(6.f,len*(1+.51f*left)),r.range(26,51));
  float phi=r.range(0,tau);
  float rate=r.range(5.1f,11.8f),amp=r.range(1.61f,4.47f),camber=r.range(-4.7f,4.7f);
  Wisp w{{x,y,z},dir,normal,len,amp*min(1.f,len/(rate*2.67f)),rate,phi,camber,r.range(4,8),r.range(-3.3f,3.3f)};
  int n=2+int(r.u()*5);
  float shade=r.range(.34f,1.21f);
  float salt=r.u();
  bool silver=salt>.796f+.12f*bell((x-600)/31);
  bool black=salt<.30f;
  float split=1-.27f*bell((x-593)/10);
  for(int j=0;j<n;j++){
   float dx=r.normal()*1.7f,phase=r.normal()*1.4f,fan=r.normal()*1.9f;
   float width=r.range(.54f,1.21f);
   float alpha=r.range(.42f,.77f);
   float k=r.range(.64f,1.11f);
   float lum=r.range(.7f,1.12f);
   V pale=mix(V(141,162,189),V(181,131,72),smooth(556,633,x));
   float gray=(silver?r.range(.18f,.68f):0);
   if(r.u()<.097f)gray=r.range(.43f,.75f);
   V old=w.path(0,dx,phase,fan);
   for(int h=1;h<=17;h++){
    float u=h/17.f;
    V p=w.path(k*u,dx,phase,fan);
    float hilt=smooth(moustacheRoot(x)-1,moustacheRoot(x)+16,p.y);
    float shadow=.28f+.72f*hilt;
    shadow*=.62f+.38f*smooth(moustacheTip(x)+3,moustacheTip(x)-8,p.y);
    V c=lipHair(x,p.y)*shade;
    if(black)c*=.45f;
    c=mix(c,pale*shadow,gray);
    float shine=.91f+.19f*sinf(phi+rate*u+.49f*phase)+.11f*ss(u);
    c*=split*shine*lum;
    c*=1-.23f*g(p.x,p.y,552,341,51,24);
    c*=1-.21f*g(p.x,p.y,504,334,42,24);
    c*=1-.21f*g(p.x,p.y,542,342,38,29);
    c*=1-.51f*bell((p.y-moustacheTip(p.x))/6)*bell((p.x-552)/48);
    c+=V(23,17,9)*g(p.x,p.y,651,349,21,20);
    c+=V(22,19,15)*g(p.x,p.y,497,341,14,28);
    c+=V(33,14,7)*g(p.x,p.y,604,342,17,21);
    c-=V(17,17,14)*g(p.x,p.y,630,339,21,31);
    m.hair(old,p,c,width*(1-.5f*u*u),alpha*(1-.27f*u*u)*(.47f+.53f*smooth(0,.19f,u)),1.65f,(h-1)/17.f,u);
    old=p;
   }
  }
 }
}
inline void silver(Model&m){
 // Individually lit overhangs, generated sparsely above the dark swirls.
 Rand r(305724);
 for(int j=0;j<2761;j++){
  float x=r.range(310,667),y=r.range(209,503);
  float cover=coverage(x,y);
  if(r.u()>sqrtf(cover)||cover<.063f)continue;
  float z=chinZ(x,y)+6+r.range(0,4)-13*g(x,y,593,379,62,7);
  V dir=lay(x,y);dir.x+=.19f*r.normal();dir=unit(dir);
  V n={dir.y,-dir.x,.16f};
  float amp=r.range(1.19f,3.61f),phi=r.range(0,tau),speed=r.range(4.34f,8.7f);
  float endY=513-.00274f*sq(x-555);
  float l=min(r.range(17,41),max(4.f,(endY-y+r.normal()*3)/max(.36f,dir.y)));
  if(y<352)l*=.88f;
  if(x<456)l=min(l,max(6.f,(x-face::nearEdge(y)+1)/max(.3f,-dir.x+.48f*dir.y)));
  float bend=r.normal()*3.81f;
  V color=mix(V(156,182,209),V(199,148,88),smooth(541,621,x));
  color*=r.range(.69f,1.12f);
  color*=1-.47f*g(x,y,497,396,48,33)-.21f*g(x,y,446,426,37,33);
  color*=1-.27f*g(x,y,535,460,41,56);
  if(r.u()<.23f)color*=.30f;
  m.filament(15,color,r.range(.66f,1.34f),r.range(.47f,.82f)*(1-.85f*g(x,y,592,382,61,19))*(.4f+.6f*smooth(.37f,.95f,cover)),[&](float u){
   V p=V(x,y,z)+dir*(u*l)+n*(amp*(sinf(phi+u*speed)-sinf(phi))+bend*u*u);
   p.z+=4.3f*sinf(pi*u)+amp*cosf(speed*u+phi);
   return p;
  });
 }
}
inline void lipSilver(Model&m){
 Rand r(761103);
 for(int j=0;j<151;j++){
  float x=r.range(485,667);
  float y=mix(moustacheRoot(x)+3,moustacheTip(x)-11,r.u()*.82f);
  float z=moustacheZ(x,y)+11+r.range(0,5);
  float drift=-.16f-.51f*smooth(560,484,x)+.42f*smooth(580,653,x)+.22f*r.normal();
  float len=min(moustacheTip(x)-y+3*r.normal(),r.range(23,44));
  float amp=r.range(1.f,3.05f),phi=r.range(0,tau),speed=r.range(4.4f,9.5f);
  float curl=5.2f*r.normal();
  V color=mix(V(158,185,214),V(209,155,101),smooth(558,626,x))*r.range(.52f,1.f);
  color*=1-.38f*g(x,y,603,335,31,45);
  if(j%4==0)color*=.12f;
  float w=r.range(.72f,1.19f),alpha=r.range(.41f,.79f);
  m.filament(18,color,w,alpha,[&](float u){
   float wave=amp*min(1.f,len/(3.1f*speed))*(sinf(phi+u*speed)-sinf(phi))+curl*(u-u*u);
   return V{x+drift*len*u+wave,y+len*u,z+5*sinf(pi*u)+amp*cosf(phi+u*speed)};
  });
 }
}
// Long mixed strands curl from the left wing down into the beard. The tips
// of the centre tufts interrupt the line of contact above the vermilion.
inline void overhang(Model&m){
 Rand r(64128);
 for(int i=0;i<136;i++){
  float x=r.range(465,524),y=moustacheRoot(x)+r.range(-3,21);
  float z=moustacheZ(x,y)+r.range(4,13);
  float phi=r.u()*tau,rate=r.range(3.4f,8.4f);
  float l=r.range(25,47),arc=r.range(6,20);
  float a=r.range(-.96f,-.39f);
  V c=V(125,149,172)*r.range(.49f,1.18f);
  if(i%3==0)c*=.18f;
  m.filament(18,c,r.range(.59f,1.28f),r.range(.42f,.89f),[&](float t){
   float xx=x+l*t*a-arc*t*(1-t)+2.1f*sinf(t*rate+phi);
   float yy=y+l*t+1.5f*cosf(t*rate+phi);
   return V(xx,yy,z+.28f*l*t+3*sinf(t*pi));
  });
 }
 for(int i=0;i<165;i++){
  float root=r.range(505,643),phase=r.u()*tau;
  float y0=moustacheRoot(root)+r.range(4,16);
  float drift=-.18f-.41f*smooth(554,513,root)+.48f*smooth(577,645,root);
  float edge=moustacheTip(root)+r.normal()*3.89f;
  edge+=4.31f*bell((root-584)/63.6f);
  if(i%7==0)edge+=3.88f;
  float amp=r.range(1.35f,3.2f),speed=r.range(6.35f,10.2f),w=r.range(.71f,1.35f);
  float lift=r.range(11,22);
  V c=mix(V(142,165,195),V(205,155,92),smooth(557,628,root));
  c*=r.range(.36f,.94f)*(1-.31f*bell((root-585)/18));
  if(r.u()<.43f)c*=.13f;
  V old;
  for(int j=0;j<=17;j++){
   float t=j/17.f;
   float x=root+drift*(edge-y0)*t+amp*sinf(t*speed+phase);
   float y=mix(y0,edge,t)+.77f*cosf(phase+speed*t);
   V q{x,y,moustacheZ(x,y)+lift+2.9f*sinf(pi*t)};
   if(j)m.hair(old,q,c*(.66f+.35f*bell((t-.34f)/.31f)),w*(1-.42f*t*t),.79f,0,(j-1)/17.f,t);
   old=q;
  }
 }
}
}
