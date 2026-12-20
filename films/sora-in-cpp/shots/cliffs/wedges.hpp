#pragma once
#include "geometry.hpp"
// Detached layers of the wave-cut platform. The supporting wall is sampled
// in a vertical section of the generated terrain. Its colour and slope seed
// newly exposed mineral faces, with a chamfer and a root buried in the wall.
namespace Wedges {
 struct Front {
  static constexpr int W=1092,H=280;
  Buffer cliff{W,H};
  static V project(V p){return {(p.x+125)*7,p.z*7,p.y};}
  Front(const Scene& s){
   for(auto t:s.tris){
    const auto& a=s.verts[t.a];
    if(a.mat!=BEDS&&a.mat!=CANOPY)continue;
    if(a.p.y<190||a.p.y>289)continue;
    const auto& b=s.verts[t.b];const auto& c=s.verts[t.c];
    cliff.raster<true>(project(a.p),project(b.p),project(c.p),a.col,b.col,c.col,a.mat);
   }
  }
  int index(float x,float z)const{
   int i=int((x+125)*7+.5f),j=int(z*7+.5f);
   if(i<0||i>=W||j<0||j>=H)return -1;
   return i+j*W;
  }
  float depth(float x,float z,float fallback)const{
   int k=index(x,z);
   if(k<0||cliff.depth[k]>295)return fallback;
   return cliff.depth[k];
  }
  static float slope(float a,float b,float c,float step){
   float d=(c-a)/step;
   float error=fabsf(a-2*b+c);
   d*=1-.64f*S(.39f,3.79f,error);
   return min(.94f,max(-.79f,d));
  }
 };
 struct Section {float x,z,rx,rz,shear,dip,amount;};
 inline void facet(Scene &s,const Front& surface,Dice& g,Section plate){
  auto [x,z,rx,rz,shear,dip,amount]=plate;
  int k=surface.index(x,z);
  if(k<0||surface.cliff.material[k]!=BEDS)return;
  float y=surface.cliff.depth[k];
  if(y>264||y<198)return;
  float dx=1.41f+.29f*rx,dz=1.03f+.29f*rz;
  float ux=surface.depth(x+dx,z,y),lx=surface.depth(x-dx,z,y);
  float uz=surface.depth(x,z+dz,y),lz=surface.depth(x,z-dz,y);
  if(fabsf(ux-lx)>8||fabsf(uz-lz)>9)return;
  float skew=surface.slope(lx,y,ux,2*dx)+g.range(-.27f,.24f);
  float rise=surface.slope(lz,y,uz,2*dz)+g.range(-.17f,.24f);
  float east=S(-24,-6,x),exposed=S(2.31f,6.1f,z);
  float salt=sat(.51f+.46f*fb(V(x,y,z)*.083f,3)+g.range(-.27f,.27f));
  V sediment=mix(V(197,154,96),V(244,212,158),salt);
  V quartz=mix(V(165,152,138),V(242,220,176),salt);
  V mineral=mix(sediment,quartz,east);
  float dark=S(9,17,x)*S(17,9,z);
  mineral=mix(mineral,V(75,83,86),dark);
  V rock=mix(surface.cliff.color[k],mineral,.56f+.37f*exposed);
  rock*=g.range(.89f,1.11f);
  float young=g.pick(),radius=min(rx,rz);
  float height=amount*(.31f+.39f*young);
  float edge=min(.21f*radius,.43f*(.43f+.73f*amount));
  float offset=g.range(-.64f,.43f);
  auto transform=[&](float a,float b){
   float u=a*rx+shear*b*rz,v=b*rz+dip*a*rx;
   return V(x+u,y-height+skew*u+rise*v,z+v);
  };
  // Irregular scar corners. Some opposing faces retain their parent plane,
  // others have been broken a second time along shorter joints.
  int sections=max(rx,rz)<1.26f?3:5;
  int count=4*sections;
  V outline[20],skirt[20],mid[20];
  V center=transform(g.range(-.28f,.25f),g.range(-.31f,.27f));
  center.y-=g.range(.03f,.23f);
  V corners[4];
  for(int i=0;i<4;i++){
   float u=i==0||i==3?-1.f:1.f;
   float v=i<2?-1.f:1.f;
   float damaged=g.pick();
   float wear=damaged<.51f?g.range(.43f,.76f):g.range(.79f,1.03f);
   corners[i]=transform(u*wear,v*g.range(.61f,1.04f)+offset*u*.31f);
  }
  auto erosion=[&](V p){
   float broad=fb(V(.46f*p.x,.061f*y,.31f*p.z),3);
   float grain=fb(p*1.06f,3);
   float flute=fb(V(p.x*.79f,p.y*.13f,p.z*.19f),3);
   float kink=fb(V(.56f*p.x,.19f*p.y,.67f*p.z),3);
   auto part=Bedding::measure(p,east);
   float rough=.21f*part.relief+.34f*broad+.31f*grain+.29f*flute;
   float push=.21f*atan_step(8.31f*kink);
   V offset{.26f*flute+.16f*broad,rough+push,.26f*kink-.17f*grain};
   return p+offset*(.57f+.43f*S(.33f,2.34f,radius));
  };
  for(int j=0;j<count;j++){
   int i=j/sections;
   float f=(j%sections)/float(sections);
   if(f>0)f+=g.range(-.11f,.14f);
   V p=mix(corners[i],corners[(i+1)%4],f);
   V dir=p-center;
   float rough=.12f*fb(p*1.26f,3);
   p+=dir*g.range(-.13f,.17f);
   p.y+=rough+.13f*g.range(-1,1);
   float bevel=edge*g.range(.43f,1.86f);
   V r=p+V(dir.x,0,dir.z)*(bevel/(len(dir)+.03f));
   r.y+=bevel*g.range(.39f,1.21f);
   V q=r+dir*g.range(-.06f,.09f);
   float back=surface.depth(q.x,q.z,y+1.7f);
   q.y=max(r.y+.71f,min(back+.81f,y+5.47f));
   outline[j]=p;mid[j]=r;skirt[j]=q;
  }
  int rings=max(rx,rz)>2.67f?8:4;
  u32 anchor=s.add(erosion(center),rock,SPALL);
  for(int r=0;r<rings;r++){
   for(int i=0;i<count;i++){
    float dust=g.range(.83f,1.12f);
    V p=mix(center,outline[i],(r+1.f)/rings);
    V q=erosion(p);
    if(r==rings-1)outline[i]=q;
    s.add(q,rock*dust,SPALL);
   }
   for(int i=0;i<count;i++){
    int j=(i+1)%count;
    u32 a=anchor+1+r*count;
    if(!r)s.tri(anchor,a+i,a+j);
    else s.quad(a-count+i,a+i,a+j,a-count+j);
   }
  }
  for(int i=0;i<count;i++){
   mid[i]=erosion(mid[i]);
   skirt[i]=erosion(skirt[i]);
  }
  for(int i=0;i<count;i++){
   int j=(i+1)%count;
   V lip=rock*g.range(.87f,1.09f);
   V core=rock*V(.74f,.71f,.69f)*g.range(.77f,1.09f);
   s.plane(outline[i],mid[i],mid[j],outline[j],lip,SPALL);
   s.plane(mid[i],skirt[i],skirt[j],mid[j],core,SPALL);
  }
 }
 inline void build(Scene& s){
  Front surface(s);
  Dice g{199337};
  // Large displaced wedges of the western talus are split by a pair of
  // oblique breaks. Smaller fragments accumulate around their feet.
  constexpr Section slipped[]={
   {-107,13.4f,4.8f,3.1f,-.19f,-.37f,1.21f},
   {-101,12.7f,4.1f,3.4f,-.16f,-.31f,1.13f},
   {-91.1f,13.9f,3.37f,4.7f,-.33f,.23f,.93f},
   {-84.1f,9.1f,2.79f,5.47f,-.27f,.17f,1.16f},
   {-81.7f,6.3f,2.74f,3.73f,.11f,-.31f,.97f},
   {-75.2f,8.17f,3.91f,4.39f,.31f,-.39f,.93f},
   {-69.1f,9.27f,3.97f,3.79f,.47f,-.27f,1.17f},
   {-60.3f,9.41f,3.76f,3.49f,.27f,-.31f,.74f},
   {-37.1f,10.47f,3.7f,4.37f,-.19f,.38f,.97f},
   {-32.7f,11.43f,4.13f,4.43f,.14f,.47f,.71f},
   {-27.1f,10.14f,4.69f,4.47f,.11f,.61f,1.41f},
   {-21.4f,8.67f,3.46f,4.19f,.27f,.57f,1.07f},
   {-31.7f,20.27f,2.93f,2.67f,-.24f,.23f,.94f}
  };
  for(auto plate:slipped)facet(s,surface,g,plate);
  for(int j=0;j<238;j++){
   float x=g.range(-113,-15),z=g.range(3.41f,23.7f);
   if(z<10&&(fabsf(x+47.7f)<6.39f||fabsf(x+99.6f)<6.23f))continue;
   float broken=pulse(x,-85,34)+pulse(x,-42,33);
   if(g.pick()>.37f+.51f*broken)continue;
   float width=g.range(.43f,1.69f);
   float length=width*g.range(.61f,1.93f);
   float skew=g.range(-.44f,.36f);
   float dip=g.range(-.54f,.41f);
   facet(s,surface,g,{x,z,width,length,skew,dip,g.range(.19f,.69f)});
  }
  // The eastern spire has a different dip. Crystals fan out at the base.
  for(float axis=-14.7f;axis<17.f;){
   float width=g.range(.69f,1.41f);
   float skew=g.range(.39f,.64f);
   float shear=g.range(-.89f,-.39f);
   for(float z=g.range(4.31f,7.1f);z<24;){
    float length=g.range(1.31f,3.9f);
    float x=axis+(z-13)*skew;
    if(x<16&&g.pick()<.81f){
     facet(s,surface,g,{x,z,width,length,skew,shear,g.range(.38f,1.16f)});
    }
    z+=length*1.91f;
   }
   axis+=width*1.94f;
  }
 }
}
