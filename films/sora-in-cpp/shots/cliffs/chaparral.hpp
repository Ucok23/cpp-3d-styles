#pragma once
#include "geometry.hpp"
// A sparse crown rests on top of the low woody mat. Its contour is the
// union of several flattened lobes, a strong feature in the aerial view.
namespace Chaparral {
 constexpr float scale=2.13f;
 constexpr int W=1140,H=783;
 inline V chart(V p){return {(p.x+578)*scale,(p.y-226)*scale,230-p.z};}
 inline bool near(V p){
  return p.x<-67&&p.x>-553&&p.y>247&&p.y<571&&p.z<81&&p.z>24;
 }
 inline bool covered(u32 m){
  return m==FOREST||m==HILLS||m==SHRUB||m==COPSE||m==MOOR;
 }
 void project(const Scene &s,Buffer &map,bool foundation){
  for(auto tri:s.tris){
   const Vertex &a=s.verts[tri.a];
   if(!near(a.p)||!covered(a.mat))continue;
   if(foundation&&a.mat==MOOR)continue;
   map.raster<false>(chart(a.p),chart(s.verts[tri.b].p),chart(s.verts[tri.c].p));
  }
 }
 inline float height(const Buffer &map,V p){
  V q=chart(p);
  int x=int(q.x+.5f),y=int(q.y+.5f);
  if(x<0||y<0||x>=W||y>=H)return -100;
  return 230-map.depth[y*W+x];
 }
 void lobe(Scene &s,V p,V size,V base,float phase,Dice& g){
  constexpr int n=7;
  V crest=p+size*V(g.range(-.29f,.18f),g.range(-.23f,.25f),1);
  u32 tip=s.add(crest,base*g.range(1.01f,1.29f),COPSE);
  u32 root=s.add(p-size*V(.13f,.16f,.86f),base*.37f,COPSE);
  for(int i=0;i<n;++i){
   float theta=(i+g.range(-.16f,.16f))*TAU/n+phase;
   V q{cosf(theta),sinf(theta),0};
   V a=q*g.range(.52f,.93f)+up*g.range(.51f,.91f);
   V b=q*g.range(.87f,1.17f)+up*g.range(-.43f,.19f);
   s.add(p+a*size,base*g.range(.93f,1.21f),COPSE);
   s.add(p+b*size,base*g.range(.56f,.93f),COPSE);
  }
  for(int i=0;i<n;++i){
   int a=root+1+i*2,b=root+1+((i+1)%n)*2;
   s.tri(tip,a,b);
   s.quad(a,a+1,b+1,b);
   s.tri(root,b+1,a+1);
  }
 }
 void grove(Scene& s){
  Buffer map(W,H,false);
  project(s,map,true);
  Dice g{574873};
  size_t limit=s.verts.size()+128000;
  for(int i=0;i<3740&&s.verts.size()<limit;++i){
   V p{g.range(-387,-97),g.range(256,493),0};
   p.z=height(map,p);
   if(p.z<32||p.z>51)continue;
   if(spot(p,-159,294,9,8)>.17f)continue;
   float western=S(-242,-386,p.x);
   float cover=fb(V(p.x*.046f,p.y*.041f,p.z*.027f),4);
   float patch=fb(p*.081f,3);
   float exposure=.57f+.47f*cover+.29f*patch;
   if(g.pick()>exposure)continue;
   float width=g.range(2.39f,5.39f)*(.83f+.19f*western+.39f*exposure);
   float height=g.range(.43f,.67f)*width;
   float young=S(-.23f,.59f,.61f*cover+.71f*patch+.29f*g.pick());
   float rust=S(.29f,.79f,-patch+.31f*g.pick());
   V tone=mix(V(98,74,41),V(144,130,56),young);
   tone=mix(tone,V(128,70,37),.77f*rust);
   tone*=g.range(.76f,1.11f);
   int n=int(g.range(3.1f,7.9f));
   V root=p-up*(.37f*height);
   float turn=g.pick()*TAU;
   for(int j=0;j<n;j++){
    float theta=turn+j*TAU/n+g.range(-.46f,.46f);
    float branch=j==0?.0f:g.range(.41f,.91f);
    V q=root+V(width*cosf(theta),.83f*width*sinf(theta),-.39f*height)*branch;
    float reach=width*g.range(.39f,.81f);
    if(j==0)reach=.93f*width;
    V size=V(reach,reach*g.range(.62f,.91f),height*g.range(.53f,1.17f));
    lobe(s,q,size,tone*g.range(.73f,1.17f),theta,g);
   }
  }
 }
 // Horizon visibility from above each crown. Tangent-plane neighbours at
 // four radii catch the dark gaps on the side opposite the marine sky.
 inline float visible(const Buffer& b,V p,V n){
  V q=chart(p);
  int x=int(q.x+.5f),y=int(q.y+.5f);
  if(x<24||y<24||x>W-25||y>H-25)return 1;
  int k=y*W+x;
  float total=0;
  for(int lane=0;lane<8;++lane){
   float theta=TAU*lane*.125f;
   float a=cosf(theta),d=sinf(theta);
   float blocked=0;
   float facing=a*n.x+d*n.y;
   for(int r:{2,5,12,23}){
    int dx=int(a*r+.5f*(a>0?1:-1)),dy=int(d*r+.5f*(d>0?1:-1));
    float dz=q.z-b.depth[k+dx+dy*W]-.24f;
    float slope=dz*scale/r;
    float arc=S(-.31f,1.94f,slope);
    blocked=max(blocked,arc*(.93f-.013f*r));
   }
   total+=blocked*sat(.71f+.24f*facing+.18f*n.z);
  }
  return sat(1-.137f*total);
 }
 inline V shade(V p,V c){
  float fine=fb(V(p.x*1.11f,p.y*1.63f,p.z*1.73f),3);
  float growth=fb(p*.37f,4);
  float leaf=fb(V(p.x*2.77f,p.y*2.23f,p.z*2.31f),3);
  float tip=S(.36f,.93f,leaf+.43f*fine+.26f*growth);
  float groin=S(-.26f,-.77f,fine+.63f*growth+.23f*leaf);
  float light=sat(dot(c,V(.003f,.004f,.001f)));
  c*=1+.29f*fine+.33f*leaf+.19f*growth-.51f*groin;
  c+=V(47,42,18)*tip*light;
  c+=V(12,10,4)*S(.11f,.76f,growth+.27f*leaf)*light;
  return c;
 }
}
