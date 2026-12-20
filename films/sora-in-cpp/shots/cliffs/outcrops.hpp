#pragma once
#include "horizon.hpp"
// Angular chips and detached rock pillars. Their long axes follow the local
// dip of the bed, and separate faces preserve hard creases in grazing light.
void plate(Scene& s,V base,V A,V B,V axis,float cap,V tint,u32 mat,Dice& dice,int sides=6){
 struct Face{V lo,hi;};
 Face ring[9];
 float phase=dice.range(.0f,.83f);
 for(int i=0;i<sides;++i){
  float theta=TAU*(i+dice.range(-.15f,.15f))/sides+phase;
  V d=A*cosf(theta)+B*sinf(theta);
  ring[i]={base+d*dice.range(.74f,1.21f),base+d*(cap*dice.range(.67f,1.29f))+axis*dice.range(.81f,1.11f)};
 }
 V tip=base+axis*1.06f;
 for(int i=0;i<sides;++i){
  auto a=ring[i],b=ring[(i+1)%sides];
  V c=tint*dice.range(.82f,1.18f);
  s.plane(a.lo,b.lo,b.hi,a.hi,c,mat);
  u32 k=s.add(a.hi,c,mat);
  s.add(b.hi,c,mat);s.add(tip,c,mat);s.tri(k,k+1,k+2);
 }
}
void fracturedRock(Scene& s){
 Dice g{100271};
 spires(s);
 for(int i=0;i<12;i++){
  float x=g.range(102,165),y=g.range(758,779);
  float h=23.f+13.f*spot({x,y,0},123,774,39,27)-.31f*fabsf(x-127)-.48f*fabsf(y-764);
  float r=g.range(1.95f,6.7f);
  if(h<1)continue;
  V b{x,y,-4},W{.15f*h,.13f*h,h*.95f+2.f};
  V c=mix(V(130,83,39),V(233,170,87),S(2,18,h));
  plate(s,b,{r,0,0},{0,r,0},W,g.range(.43f,.89f),c,FARROCK,g,g.pick()<.46f?5:7);
 }
 // Irregular shelf on the cliff face, ending in a cave at the notch.
 for(int i=0;i<1410;i++){
  float u=g.range(.081f,.562f),v=g.range(.079f,.711f);
  V p=bluff(u,v).p;
  float h=p.z;
  if(h<.1f||p.x>17)continue;
  float seam=gate(p.x,-115,-21,13);
  float layer=gate(h,6,17,6);
  float notch=pulse(p.x,-50,7)+pulse(p.x,-102,7);
  if(notch>.31f&&h<10)continue;
  if(h>16.6f&&fb(p*.068f)>-.33f)continue;
  if(h>12.7f&&p.x>-77&&p.x<-40)continue;
  float q=S(-24,-6,p.x),b=g.pick();
  float r=g.range(.23f,1.07f)*(1+.49f*layer+.36f*seam);
  if(h<4)r*=.58f;
  float rise=r*g.range(1.1f,2.77f);
  float dip=r*(.39f+q*.93f+g.range(-.25f,.17f));
  float setback=.07f+q*.59f+b*.67f;
  V A={r*.87f,.12f*r,-.16f*r};
  V B={-.18f*r,r*.79f,.45f*r};
  V W{dip,rise*.61f,rise};
  V base=p+V(0,setback*r+.31f,-.69f*rise);
  V c=mix(V(129,75,32),V(224,182,119),S(.12f,7,h));
  c=mix(c,V(154,156,139),q*S(2,11,h));
  plate(s,base,A,B,W,g.range(.16f,.84f),c,CLIFF,g,g.pick()<.52f?6:7);
 }
 // Fractures within the shaded flank and the ochre terrace at the cape.
 for(int i=0;i<494;i++){
  float u=g.range(.596f,.815f),v=g.range(.13f,.93f);
  V p=bluff(u,v).p;
  if(p.x<14&&p.z<14)continue;
  if(p.x>15&&p.x<55&&p.y<335)continue;
  float r=g.range(.34f,2.05f);
  V W=V(-.45f*r,.31f*r,2.35f*r);
  V col=mix(V(83,74,63),V(206,143,70),S(17,47,p.x));
  plate(s,p+V(-.62f*r,.51f*r,-1.35f*r),{r,0,0},{0,r,0},W,g.range(.3f,.76f),col,GRANITE,g,g.pick()<.52f?5:7);
 }
 // Small detached chunks provide a broken wet silhouette at the base.
 for(const Stack& e:reefs){
  if(e.y>400||e.rx<2.2f||e.h<2.6f)continue;
  for(int i=0;i<12;i++){
   float a=g.range(0,TAU),r=g.range(.13f,.48f)*min(5.f,e.rx);
   V base={e.x+cosf(a)*e.rx*.85f,e.y+sinf(a)*e.ry*.75f,-1.7f};
   V W{-.23f*r,.41f*r,1.3f+g.range(.37f,1.24f)*r};
   V c=(e.mat==FOREWET||e.mat==FORESHOAL)?V(24,17,18):V(83,51,33);
   plate(s,base,{r,0,0},{0,r*.77f,0},W,g.range(.18f,.75f),c,e.mat,g,5);
  }
 }
 // Rubble sloping from the dark green ravine into the sand.
 for(int i=0;i<842;i++){
  float x=g.range(-164,-47),y=g.range(585,740);
  float h=-.079f*beachDistance(x,y),r=g.range(.14f,1.28f);
  float k=spot({x,y,0},-109,594,23,74)+spot({x,y,0},-98,718,81,32);
  if(h<.3f||k<.17f)continue;
  V base{x,y,h-1.6f};
  V W{.11f*r,-.34f*r,1.13f+r*(.43f+.76f*k)};
  plate(s,base,{r,0,0},{0,r,0},W,.51f,V(145,135,127),LANE,g,g.pick()<.5f?4:6);
 }
}
// Fault-bounded wedges sheared from the cliff. The broader wedges include
// an undercut shoulder on the central buttress and the low black brow of
// the west arch. Their long axes lie along the local bedding.
// A sheared resistant intrusion. A small number of planar joints flatten
// the elliptical section. Chips nibble away its exposed rim.
void wedge(Scene &s,V foot,V a,V b,V axis,float cap,V tint,Dice &g,int n){
 float turn=g.pick()*TAU;
 float tintBias=g.range(.83f,1.21f);
 float seed=g.range(-101,31);
 float L=len(axis);
 s.grid(n+3,n,[&](float u,float v,int,int){
  float phi=turn+u*TAU;
  float t=S(0,1,v);
  float rad=(.83f+.49f*sin(v*PI))*(1-.46f*v*(1-cap))*sat(v*9)*sat((1-v)*9);
  float x=cosf(phi),y=sinf(phi);
  auto bevel=[](float u){return std::copysign(powf(fabsf(u),.73f),u);};
  V direction=a*bevel(x)+b*bevel(y);
  V center=foot+axis*t;
  V p=center+direction*rad;
  float grain=fb(p*.84f+V(seed),3);
  float crack=fb(p*.29f,3);
  float q=quartzZone(p);
  float striation=p.x-.38f*p.z+.17f*p.y+.33f*grain+.51f*crack;
  float cut=bell(ridges(striation*.61f)*8.3f);
  float shake=1+.21f*crack+.143f*grain+.19f*atan_step(14*crack)-.139f*cut;
  p=center+direction*(rad*shake);
  p.z+=min(.39f,.05f*L)*(.71f*crack+.41f*grain);
  V color=tint*((.96f+.23f*grain+.09f*crack-.39f*cut)*tintBias);
  V wet=mix(V(67,41,18),V(164,98,39),sat(.5f+grain+.61f*crack));
  color=mix(color,wet,S(4.14f,2.19f,p.z+.53f*grain));
  return Vertex{p,color,BEDS};
 });
}
void dikes(Scene& s){
 Dice g{127701};
 struct Needle {
  V foot,peak;
  float rx,ry,cap;
  V col;
 };
 const Needle needles[]={
  {{-114,221,2},{-111,222,9.1},2.73,2.2,.56,{183,137,81}},
  {{-106,222,1},{-102,223,7.9},3.14,2.12,.41,{165,119,69}},
  {{-101,226,7},{-95,229,12.2},3.76,2.86,.51,{216,169,97}},
  {{-94,229,21},{-93,230,28.2},3.71,2.77,.79,{231,161,74}},
  {{-90,230,20},{-90,232,27.8},3.29,2.07,.36,{191,113,52}},
  {{-83.7,214.6,2},{-80.4,222,15.8},4.39,3.73,.31,{185,157,116}},
  {{-83.7,216.4,4},{-81.7,220,12.7},3.59,2.23,.41,{165,139,98}},
  {{-80,215.6,4},{-78.3,222.1,12.4},3.77,2.91,.57,{209,167,103}},
  {{-74,215.8,2},{-71.2,222.9,11.7},2.83,4.37,.41,{171,127,72}},
  {{-69.1,218.3,6},{-66.7,222,10.3},3.12,4.41,.86,{203,173,128}},
  {{-54.8,220.3,2},{-55.6,225.7,9.4},2.28,3.13,.69,{215,179,128}},
  {{-54.7,228,7},{-57.1,230,13.7},3.61,3.74,.57,{187,157,109}},
  {{-48,234,12.7},{-47.4,234.1,20.1},3.61,2.21,.41,{166,148,112}},
  {{-43.7,230,7},{-41.8,233,13.6},2.79,2.3,.6,{216,174,103}},
  {{-35.6,236.6,14.4},{-33.1,238,24.3},3.93,3.33,.71,{225,176,96}},
  {{-28.3,238.1,15},{-27.6,240.8,22.4},3.89,2.71,.69,{226,173,98}},
  {{-23.3,239,18.6},{-20.4,241.5,21.5},2.91,2.21,.68,{214,171,99}},
  {{-30.7,229.6,7.7},{-24,240,14.3},4.83,4.67,.64,{194,155,114}},
  {{-15.9,229,7.9},{-15,241,13.7},2.81,4.19,.71,{205,172,132}},
  {{-11.3,218.4,1.8},{-7,236.9,13},2.48,4.8,.51,{102,109,116}},
  {{-6.7,216.6,1},{-2.3,239,15.6},2.83,4.37,.37,{174,137,85}},
  {{-.3,216,2.4},{2.1,237.9,15.6},3.17,5.29,.62,{166,149,129}},
  {{6.9,217.8,2.9},{9.1,237.3,13.4},2.6,4.76,.52,{166,142,109}},
  {{10.7,219.6,1.9},{13.6,236.2,11.8},3.21,4.39,.72,{108,104,87}},
  {{16.9,226.7,3.1},{19.3,244.5,11.7},4.07,4.91,.68,{89,101,103}},
  {{19.2,234.8,1.3},{22.1,247.9,9.8},3.36,3.16,.58,{121,111,91}}
 };
 for(const Needle &w:needles){
  V axis=w.peak-w.foot;
  V along{w.rx,-.13f*w.rx,-.21f*w.rx},across{.13f*w.ry,w.ry,-.14f*w.ry};
  wedge(s,w.foot,along,across,axis,w.cap,w.col,g,23);
  for(int j=0;j<9;j++){
   V base=w.foot+along*g.range(-1.03f,1.03f)+across*g.range(-.91f,.49f);
   float size=g.range(.19f,.64f);
   V rise=axis*g.range(.29f,.91f)+along*g.range(-.43f,.51f);
   wedge(s,base,along*size,across*(size*.89f),rise,g.range(.23f,.74f),w.col*g.range(.72f,1.23f),g,9);
  }
 }
 // Narrow chips form a discontinuous fringe along the intertidal zone.
 for(int j=0;j<724;j++){
  float u=g.range(.083f,.562f);
  V p=bluff(u,g.range(.078f,.127f)).p;
  float notch=pulse(p.x,-48,6.93f)+pulse(p.x,-101,4.71f);
  if(p.y>247||notch>.3f)continue;
  float r=g.range(.12f,.94f);
  V base=p+V(g.range(-.4f,.2f),-.43f,-r*1.97f);
  V dx{r,0,-.16f*r},dy{.21f*r,r*1.19f,.14f*r};
  V axis=V(g.range(-.51f,.83f),g.range(.12f,1.28f),g.range(1.87f,4.11f))*r;
  V tint=mix(V(63,35,21),V(164,96,43),g.pick());
  plate(s,base,dx,dy,axis,g.range(.29f,.88f),tint,BEDS,g,6);
 }
}
