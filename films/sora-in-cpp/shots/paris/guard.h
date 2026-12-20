#pragma once
#include "groom.h"
namespace groom {
// The darkest undercoat is short. Separate groups of longer guard hairs
// cross it obliquely. Their shape reflects the plane that they emerge from,
// then gravity and the curling of the fibre as the free end turns outward.
struct Lock{
 V root,aim,side;
 float length,twist,radius,pitch,sideways,elevation,phase,curl;
 bool upper;
 Lock(Rand&r,float x,float y,V direction,float l,float kink,bool lip):
 root{x,y,0},aim(unit(direction)),length(l),upper(lip){
  side=unit(V(aim.y,-aim.x,.04f));
  twist=r.range(3.3f,9.4f);
  radius=r.range(.91f,2.99f)*kink;
  pitch=r.range(4.6f,10.7f);
  sideways=r.normal()*.19f*l;
  elevation=r.range(6.4f,15.4f);
  phase=r.range(0,tau);
  curl=1.1f*r.normal();
 }
 void emit(Model&m,Rand&r,V color,float alpha,int count,float diameter=1.f){
  for(int j=0;j<count;j++){
   float d0=j?r.normal()*1.28f:0;
   float spread=j?r.normal()*.94f:0;
   float hi=r.range(.78f,1.2f);
   float delta=j?.39f*r.normal():0;
   float phase0=phase+delta;
   float t0=.16f*phase;
   float lean=r.range(-1.4f,1.4f);
   float seed=r.range(.67f,1.21f);
   float width=diameter*r.range(.98f,1.66f)*(j?.75f:1);
   V old;
   int nodes=16+int(.13f*length);
   for(int i=0;i<=nodes;i++){
    float s=i/float(nodes),t=s*hi;
    float angle=phase0+twist*t+curl*t*t*.64f;
    float sinT=sinf(angle),cosT=cosf(angle);
    float wave=radius*(sinT-sinf(phase0))*(.53f+.53f*ss(t));
    float flare=.62f*radius*sinf(t0+12.53f*t)*sq(t);
    float offset=d0+spread*t+sideways*t*t+wave+flare;
    V p=root+aim*(length*t)+side*offset;
    p.y+=1.83f*t*t+cosT*radius*.43f;
    float base=upper?moustacheZ(p.x,p.y):chinZ(p.x,p.y);
    float flight=pitch*sinf(2.42f*t)+.63f*radius*cosT;
    p.z=base+elevation*smooth(-.06f,.46f,s)+flight+lean;
    if(i){
     float bias=.29f+.71f*smooth(-.12f,.42f,s);
     float broad=.83f+.106f*sinT+.219f*bell((cosT-.12f)/.57f);
     float strength=seed*bias*broad;
     float vis=smooth(-.011f,.16f,s)*smooth(1.02f,.68f,s);
     if(!upper){
      vis*=smooth(-3,5,p.x-face::nearEdge(p.y));
      vis*=smooth(515,499,p.y);
      vis*=smooth(0,11,face::farEdge(p.y)-p.x);
      vis*=1-.91f*g(p.x,p.y,591,380,76,19);
     }
     else vis*=smooth(-5,11,p.y-moustacheRoot(p.x))*smooth(moustacheTip(p.x)+7,moustacheTip(p.x)-3,p.y);
     float w=width*(.81f+.29f*sinf(s*pi)-.47f*sq(s));
     m.hair(old,p,color*strength,w,alpha*vis,1.51f,(i-1)/float(nodes),s);
    }
    old=p;
   }
  }
 }
};
inline void jawWires(Model&m){
 Rand r(8130021);
 // The sparse salt-and-pepper hairs alongside the cheek carry gaps
 // through which one can still see the warm skin.
 for(int i=0;i<872;i++){
  float x=r.range(315,473),y=r.range(232,397);
  float border=face::nearEdge(y);
  if(x<border+1||y<top(x)-26-8*r.normal())continue;
  float surface=gate(332,431,39,x)*gate(246,361,32,y);
  float length=r.range(17.7f,34.2f)+4.61f*surface;
  float dx=-.25f-.46f*smooth(238,306,y)+.24f*r.normal();
  float dy=.81f+.17f*r.normal();
  if(i%5==0)dx+=.52f;
  if(i%11==0)dy-=.36f;
  V aim=unit({dx,dy,0});
  float left=(x-border+4.2f)/max(.16f,-aim.x+aim.y*.58f);
  length=min(length,left);
  if(length<7.1f)continue;
  Lock bunch(r,x,y,aim,length,.82f,false);
  V c=V(146,157,176)*r.range(.63f,1.08f);
  if(r.u()<.26f)c*=.37f;
  float density=.29f+.16f*smooth(324,394,x);
  float visibility=smooth(-29,12,y-top(x));
  density*=.63f+.37f*visibility;
  bunch.emit(m,r,c,density,i%3==0?2:1,.89f);
 }
 // Wavier groups follow the plane of the jaw toward the shaded cleft.
 for(int i=0;i<728;i++){
  float x=r.range(402,632),y=r.range(373,492);
  if(x<face::nearEdge(y)+9||y<top(x)-2)continue;
  float u=smooth(510,565,x);
  V aim=lay(x,y);
  aim.x-=.25f*g(x,y,478,426,51,52);
  aim.y-=.25f*g(x,y,434,401,44,53);
  aim.x+=.21f*r.normal();aim.y+=.13f*r.normal();
  float upper=smooth(392,414,y);
  float l=r.range(20,42);
  Lock bunch(r,x,y,aim,l,1.38f,false);
  V c=mix(V(124,134,148),V(177,124,99),u);
  c=mix(c,V(213,174,102),smooth(571,623,x));
  c*=r.range(.63f,1.16f);
  if(i%4==0)c*=.32f;
  c*=1-.39f*g(x,y,506,391,43,28)-.37f*g(x,y,571,450,14,39);
  bunch.emit(m,r,c,.62f*(.54f+.39f*upper),i%4==0?3:2,.96f);
 }
 // A darker thin growth connects the last whiskers with the deep crease.
 for(int i=0;i<871;i++){
  float x=r.range(366,499),y=r.range(245,366);
  float h=top(x)-y;
  if(h<9||h>66)continue;
  float len=r.range(1.6f,8.f),dx=r.range(-.88f,.28f),dy=r.range(.52f,.93f);
  float z=skull(x,y)+.96f;
  V color=r.u()>.78f?V(158,167,181):V(46,37,36);
  m.filament(3,color,r.range(.38f,.76f),r.range(.19f,.46f),[&](float t){
   return V{x+t*len*dx,y+t*len*dy,z+3.61f*t};
  });
 }
}
inline void lipWires(Model&m){
 Rand r(6911031);
 for(int i=0;i<359;i++){
  float x=r.range(477,663);
  float y=moustacheRoot(x)+r.range(1.2f,18.1f);
  float margin=moustacheTip(x)-y+3.62f*r.normal();
  float drift=-.15f-.58f*smooth(571,501,x)+.52f*smooth(580,660,x);
  drift+=.16f*r.normal();
  float length=std::clamp(margin,r.range(11,17),r.range(33,54));
  V aim{drift,1,0};
  Lock bunch(r,x,y,aim,length,1.12f,true);
  bunch.elevation+=4.2f;
  V c=mix(V(136,143,159),V(216,151,89),smooth(563,632,x));
  c*=r.range(.62f,1.13f);
  if(i%4==0||r.u()<.28f)c*=.14f;
  c*=1-.31f*g(x,y,593,338,26,32);
  c*=1-.16f*g(x,y,636,351,22,27);
  bunch.emit(m,r,c,r.range(.46f,.77f),i%3==1?3:2,1.06f);
 }
 for(int i=0;i<103;i++){
  float x=r.range(481,524);
  float y=moustacheRoot(x)+r.range(-3,11);
  Lock bunch(r,x,y,{-.63f+.22f*r.normal(),1,0},r.range(26,52),1.16f,true);
  bunch.elevation+=6;
  V tone=i%3==0?V(22,20,21):V(135,158,183)*r.range(.72f,1.15f);
  bunch.emit(m,r,tone,.61f,2,1.11f);
 }
 // Grey guard hairs interrupt the compact undercoat. The resolvable
 // outer hairs spring from a single curl but open out at its extremity.
 static constexpr float root[]={
    488,492,503,512,519,522,529,534,538,542,549,554,557,561,565,
    568,574,579,584,589,597,603,612,617,624,633,641,650,656};
 for(float x:root){
  float wing=smooth(567,490,x),amber=smooth(570,647,x);
  float y=moustacheRoot(x)+r.range(-2,9);
  float pitch=r.range(7.9f,12.5f);
  float spin=r.range(0,tau);
  float radius=r.range(2.62f,4.93f);
  float lean=-.19f-.39f*wing+.45f*amber+r.normal()*.16f;
  float end=moustacheTip(x)+r.normal()*3.22f;
  float roll=r.range(-3.7f,3.7f);
  float depth=r.range(23.8f,27.9f);
  float shift=r.range(-.52f,.52f);
  int count=2+int(3.14f*r.u());
  V highlight=mix(V(171,191,225),V(233,173,103),smooth(558,642,x));
  float light=r.range(.86f,1.16f);
  for(int j=0;j<count;j++){
   float d=j?r.normal()*1.86f:0;
   float w=j?r.range(.63f,1.23f):r.range(1.09f,1.54f);
   float opacity=j?r.range(.36f,.72f):r.range(.72f,.96f);
   float bend=r.normal()*(j?3.71f:1.11f);
   float del=r.normal()*.46f;
   float extent=(end-y)*r.range(.73f,1.13f);
   V color=highlight*(light*r.range(.83f,1.f));
   if(j&&r.u()<.52f)color*=.24f;
   V old;
   for(int k=0;k<=25;k++){
    float s=k/25.f;
    float phase=spin+del+pitch*s+.61f*sin(3.91f*s+shift);
    float wobble=radius*(sinf(phase)-sinf(spin))*(.53f+.68f*s);
    float yy=y+s*extent+1.23f*cosf(phase)+1.63f*sinf(pi*s);
    float xx=x+d+lean*s*extent+wobble+roll*s*s+bend*s;
    float z=moustacheZ(xx,yy)+(depth+radius*cosf(phase))*smooth(-.03f,.14f,s);
    V p{xx,yy,z};
    if(k){
     float glint=.74f+.21f*cosf(phase)+.14f*bell((s-.33f)/.21f);
     float vis=smooth(.0f,.14f,s)*smooth(1.03f,.83f,s);
     float shade=1-.41f*bell((yy-moustacheTip(xx))/6);
     m.hair(old,p,color*(glint*shade),w*(1-.56f*sq(s)),opacity*vis,1.11f,(k-1)/25.f,s);
    }
    old=p;
   }
  }
 }
 // Isolated old wires criss-cross the compact grey and run down beyond
 // the line of contact in the same side light as the curled bank.
 static constexpr V apex[]={
   {493,338,372},{499,329,379},{505,324,378},{514,322,363},
   {520,319,369},{525,311,374},{530,315,369},{535,313,373},
   {541,309,362},{545,311,364},{548,313,371},{552,311,366},
   {558,308,363},{561,311,366},{564,312,369},{571,309,365},
   {576,316,367},{579,312,366},{582,317,367},{584,313,368},
   {588,306,369},{591,313,371},{595,313,367},{598,311,371},
   {602,316,368},{604,311,362},{611,314,367},{614,318,366},
   {619,316,362},{624,315,359},{628,311,365},{634,314,361}};
 int index=0;
 for(auto tip:apex){
  int n=index++;
  float omega=r.range(5.83f,10.37f),phase=r.range(0,tau);
  float radius=r.range(2.96f,4.66f),spin=r.range(.31f,.94f);
  float lean=r.range(-.17f,.27f)-.55f*smooth(579,508,tip.x);
  float lift=r.range(29.4f,37.f);
  float span=tip.z-tip.y+8.2f+3.66f*r.normal(),delta=r.normal()*4.91f;
  if(n%5==1)span+=4.6f;
  float thickness=(n%4==1?1.11f:.84f)*r.range(.75f,1.14f);
  V grey=mix(V(171,191,223),V(217,164,96),smooth(563,623,tip.x));
  grey*=r.range(.79f,1.13f);
  if(n%7==1)grey*=.21f;
  V old;
  for(int i=0;i<=29;i++){
   float t=i/29.f;
   float arc=omega*t+phase+spin*sinf(t*8.6f);
   float wire=radius*(sinf(arc)+.32f*cosf(2.11f*arc));
   float x=tip.x+span*t*lean+wire+delta*sinf(t*pi);
   float y=tip.y+span*t+1.33f*cosf(arc);
   float z=moustacheZ(x,y)+lift+3.1f*cosf(arc)+1.71f*sinf(t*pi);
   V p{x,y,z};
   if(i){
    float cover=smooth(0,.12f,t)*smooth(1.01f,.935f,t);
    float shine=.61f+.33f*sinf(.88f*pi*t)+.16f*cosf(arc);
    m.hair(old,p,grey*shine,thickness*(1-.45f*sq(t)),cover*.84f,.91f,(i-1)/29.f,t);
   }
   old=p;
  }
 }
}
}
