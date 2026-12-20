#pragma once
#include "groom.h"
namespace groom {
// Mixed wire and short wool around the upper lip. These are separate
// arches crossing the visible line where the lower lip meets the upper.
inline void lipEdge(Model&m){
 Rand r(156209);
 for(int i=0;i<71;i++){
  float root=r.range(483,653);
  if(i<17)root=r.range(590,633);
  float yStart=mix(moustacheRoot(root),moustacheTip(root),r.range(.21f,.61f));
  float yTip=face::lipSeam(root)+r.range(-8,4.2f);
  if(i%9==1)yTip+=5.7f;
  float bow=2.4f*r.normal();
  float wind=r.range(.31f,.57f)*smooth(524,615,root)-.49f*smooth(568,481,root);
  float kink=r.range(1.9f,4.83f);
  float phase=r.range(0,tau);
  float torsion=r.range(4.83f,10.71f);
  float sky=r.range(.69f,1.27f);
  float height=r.range(18.4f,39.7f);
  if(i%3==0)sky*=.18f;
  int n=1+int(r.u()*3.3f);
  for(int j=0;j<n;j++){
   float x0=root+r.normal()*1.71f;
   float end=yTip+r.normal()*2.17f;
   float turn=phase+.23f*r.normal();
   float alpha=r.range(.52f,.89f);
   float radius=r.range(.48f,1.17f)*(j?.79f:1.f);
   float length=end-yStart;
   V cold=V(153,173,205)*sky;
   V warm=V(204,152,96)*sky;
   V tint=mix(cold,warm,smooth(546,613,x0));
   V old;
   int k=22;
   for(int j=0;j<=k;j++){
    float t=j/float(k);
    float angle=turn+t*torsion+.61f*sinf(t*7.52f);
    float fall=.81f*t+.19f*sinf(t*1.65f);
    float x=x0+wind*t*length+bow*sinf(t*pi)+kink*(sinf(angle)-.33f*sinf(turn));
    float y=yStart+length*fall+.61f*kink*cosf(angle*1.17f);
    float z=moustacheZ(x,y)+height+kink*cosf(angle);
    V p{x,y,z};
    if(j){
     float fade=gate(.18f,.86f,.15f,t);
     float shine=.71f+.13f*sinf(angle-1.93f)+.12f*bell((t-.69f)/.16f);
     m.hair(old,p,tint*shine,radius*(1-.32f*sq(t)),alpha*fade,2,(j-1)/float(k),t);
    }
    old=p;
   }
  }
 }
}
// Fine forward growth occupies the shallow recess behind the longer
// grey locks. Carry the outer filaments past the near mouth corner.
inline void lipReturn(Model&m){
 Rand r(513894);
 for(int i=0;i<121;i++){
  float root=r.range(492,567);
  float x0=root+3.6f*r.normal(),dx=r.range(-16.1f,1.3f)*smooth(603,525,x0);
  float y0=r.range(333,352),end=face::lipSeam(x0+dx)+r.range(-3.4f,7.1f);
  if(i%7==1)end+=4;
  float phase=r.range(0,tau),arc=r.normal()*1.4f;
  float freq=r.range(4,8),w=r.range(.39f,.86f);
  float height=r.range(22,39);
  float alpha=r.range(.35f,.77f);
  V tone=mix(V(128,147,169),V(92,62,43),smooth(531,579,x0));
  tone*=r.range(.23f,.96f);
  V last;
  constexpr int n=15;
  for(int j=0;j<=n;j++){
   float t=j/float(n);
   float angle=phase+t*freq;
   float x=x0+dx*t+(arc+2.3f)*sinf(angle)*t;
   float y=mix(y0,end,t)+cosf(angle)*.59f;
   V p{x,y,moustacheZ(x,y)+height+2.1f*cosf(angle)};
   if(j){
    float taper=gate(.2f,.88f,.14f,t);
    float brightness=.72f+.19f*sinf(angle+1.03f)-.27f*t;
    m.hair(last,p,tone*brightness,w*(1-.41f*sq(t)),alpha*taper,2,(j-1)/float(n),t);
   }
   last=p;
  }
 }
}
// Looser light-colored curls emerge below the mouth and catch the
// low amber return. The asymmetric gap at the center follows the jaw.
inline void chinSpray(Model&m){
 Rand r(94123);
 for(int i=0;i<467;i++){
  float x=r.range(469,647),y=r.range(376,412);
  if(i<173){x=r.range(431,543);y=r.range(392,455);}
  if(x>553&&x<603&&y<389)y+=12;
  V tangent=lay(x,y);
  V side=unit({-tangent.y,tangent.x,.13f});
  float ang=r.range(0,tau);
  float radius=r.range(1.13f,3.77f),torsion=r.range(3.74f,8.11f);
  float length=r.range(27,58);
  float arc=r.normal()*4.1f;
  float z0=r.range(14,34);
  float opacity=r.range(.33f,.84f);
  float width=r.range(.51f,1.36f);
  V start{x,y,0};
  V color=mix(V(153,181,213),V(216,155,81),smooth(494,617,x));
  color*=r.range(.64f,1.21f);
  if(i%4==0)color*=.24f;
  V last;
  constexpr int k=20;
  for(int j=0;j<=k;j++){
   float t=float(j)/k;
   float twist=ang+t*torsion;
   V p=start+tangent*(length*t)+side*(radius*sinf(twist)+arc*t*t+.83f*sinf(twist*2));
   p.z=chinZ(p.x,p.y)+z0+radius*cosf(twist);
   if(j){
    float light=ss(t/.23f)*smooth(1.04f,.79f,t);
    float facing=.74f+.21f*sin(twist-.7f)+.13f*cosf(2*twist);
    float vis=smooth(0,11,p.x-face::nearEdge(p.y))*smooth(0,13,face::farEdge(p.y)-p.x);
    vis*=smooth(511,491,p.y);
    m.hair(last,p,color*facing,width*(1-.5f*sq(t)),opacity*light*vis,1,(j-1)/float(k),t);
   }
   last=p;
  }
 }
}
}
