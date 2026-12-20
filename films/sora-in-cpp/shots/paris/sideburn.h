#pragma once
#include "groom.h"
namespace groom {
// Short growing sideburns above a field of dense beard. The youngest
// silver fibres leave the skin almost horizontally. Their later arcs
// curl into the lower jaw and darken as the cheek turns away from sky.
inline void sideburn(Model&m){
 Rand rng(137172);
 for(int k=0;k<492;k++){
  float y=rng.range(216,415);
  float x0=face::nearEdge(y);
  float x=x0+rng.range(6,102);
  if(x>427&&y<319)continue;
  if(y<311&&x>368)continue;
  if(x<313)continue;
  float side=smooth(313,264,y);
  float up=bell((y-359)/46);
  V tangent=unit(V(-1.07f+.76f*side+.21f*rng.normal(),.57f+.61f*side+.21f*rng.normal(),0));
  V normal=unit(V(-tangent.y,tangent.x,.18f));
  float torque=rng.range(2.1f,7.3f);
  float wave=rng.range(0,tau);
  float bow=2.27f*rng.normal()+up*1.6f;
  float radius=rng.range(.89f,2.91f);
  float dist=rng.range(21,41);
  dist=min(dist,max(5.f,(x-x0+3)/(max(.55f,-tangent.x+.64f+tangent.y*.39f))));
  float near=rng.range(17,31);
  float scale=rng.range(.74f,1.31f);
  if(k%8==0)scale*=.31f;
  int count=(k%4==0)?3:1;
  for(int j=0;j<count;j++){
   float tint=scale*(1+.16f*rng.normal());
   float chord=dist*(1+.24f*rng.normal());
   float phi=wave+.71f*rng.normal();
   float roll=1.66f*rng.normal();
   float alpha=rng.range(.36f,.64f)*(j?.71f:1);
   float width=rng.range(.41f,.83f);
   constexpr int segments=19;
   V last;
   for(int i=0;i<=segments;i++){
    float t=float(i)/segments;
    float w=phi+torque*t;
    float s=radius*sinf(w)+.54f*cosf(w*1.79f)+bow*t*t+roll;
    V p=V(x,y,0)+tangent*(chord*t)+normal*s;
    p.z=chinZ(p.x,p.y)+near+radius*cosf(w);
    float spec=bell((sinf(w)+.42f)/.35f);
    float phase=.83f+.19f*cosf(w+.93f)+.27f*spec;
    float silver=tint*phase;
    V color=V(152,172,199)*silver;
    color=mix(color,V(121,147,165),.25f);
    float outside=p.x-face::nearEdge(p.y);
    float margin=smooth(-6,6,outside);
    float soft=gate(312,355,17,p.x)*gate(251,289,23,p.y);
    margin*=1-.37f*soft;
    float taper=smooth(.018f,.26f,t)*smooth(1.f,.7f,t);
    if(i)m.hair(last,p,color,width*(1-.48f*sq(t)),alpha*margin*taper,0,(i-1)/float(segments),t);
    last=p;
   }
  }
 }
}
}
