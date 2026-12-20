#pragma once
#include "core.hpp"
struct Tri{u32 a,b,c;};
struct Vertex{V p,col;u32 mat;};
enum Material:u32{ CLIFF=0,GRANITE,HILLS,SHRUB,LIGHTWALL,TILE,LANE,SAND,DARKROCK,BRIGHTROCK,FARROCK,FARHILLS,EMISSIVE,WINDOW,SLATE,DRYGRASS,FENCE,FORESHOAL,FOREWET,PASTURE,GULLY,FOREST,REDHILL,TRACK,APRON,LANTERN,RAILING,BEDS,CANOPY,MOOR,TALUS,CAPE,PACIFIC,INLET,SANDSTONE,PINNACLE,LEE,WEST,COPSE,SPALL };
struct Scene{
 vector<Vertex> verts;
 vector<Tri> tris;
 Scene(size_t points=3960000,size_t faces=7500000){verts.reserve(points);tris.reserve(faces);}
 u32 add(V p,V col,u32 mat){
  verts.push_back({p,col,mat});return verts.size()-1;
 }
 void tri(u32 a,u32 b,u32 c){tris.push_back({a,b,c});}
 void quad(u32 a,u32 b,u32 c,u32 d){tri(a,b,c);tri(a,c,d);}
 template<class Func>
 void grid(int nx,int ny,Func fn,bool reverse=false){
  for(int j=0;j<=ny;++j)for(int i=0;i<=nx;++i){
   Vertex p=fn(float(i)/nx,float(j)/ny,i,j);
   u32 k=add(p.p,p.col,p.mat);
   if(i&&j){
    u32 a=k-nx-2,b=k-nx-1,c=k,d=k-1;
    if(reverse)std::swap(b,d);
    if(hash32(k)&1)quad(a,b,c,d);else quad(b,c,d,a);
   }
  }
 }
 void plane(V a,V b,V c,V d,V base,u32 mat){
  u32 i=add(a,base,mat);add(b,base,mat);add(c,base,mat);add(d,base,mat);quad(i,i+1,i+2,i+3);
 }
 void box(V c,V u,V v,V w,V col,u32 mat){
  auto side=[&](V a,V b,V d){plane(c+d-a-b,c+d+a-b,c+d+a+b,c+d-a+b,col,mat);};
  side(u,v,w);side(v,u,-w);side(v,w,u);side(w,v,-u);side(w,u,v);side(u,w,-v);
 }
 void cylinder(V c,V tip,float br,float tr,int parts,V col,u32 mat,float phase=0,bool smooth=false){
  V ax=norm(tip-c),u=norm(cross(ax,fabsf(ax.z)>.9f?V{0,-1,0}:up)),v=cross(ax,u);
  auto dir=[&](int i){float phi=TAU*i/parts+phase;return u*cosf(phi)+v*sinf(phi);};
  if(smooth)grid(parts,1,[&](float,float h,int i,int){return Vertex{mix(c,tip,h)+dir(i)*mix(br,tr,h),col,mat};});
  for(int i=0;i<parts;i++){
   V a=dir(i),b=dir(i+1);
   if(!smooth)plane(c+a*br,c+b*br,tip+b*tr,tip+a*tr,col,mat);
   if(tr>.001f){u32 k=add(tip,col,mat);add(tip+a*tr,col,mat);add(tip+b*tr,col,mat);tri(k,k+1,k+2);}
  }
 }
};
struct Buffer {
 int w,h;
 vector<float> depth;
 vector<V> color;
 vector<uint8_t> material;
 Buffer(int W,int H,bool rgb=true):w(W),h(H),depth(w*h,1.e8f),color(rgb?w*h:0),material(rgb?w*h:0){}
 void reset(){
  std::fill(depth.begin(),depth.end(),1.e8f);
  std::fill(material.begin(),material.end(),255);
 }
 // Linear interpolants. All silhouette edges share identical endpoints.
 template<bool rgb> inline void raster(V a,V b,V c,V ca=V(0),V cb=V(0),V cc=V(0),u32 mat=255){
  if(a.z<=0||b.z<=0||c.z<=0)return;
  int x0=max(0,(int)ceilf(min(a.x,min(b.x,c.x))));
  int x1=min(w-1,(int)floorf(max(a.x,max(b.x,c.x))));
  if(x0>x1)return;
  int y0=max(0,(int)ceilf(min(a.y,min(b.y,c.y))));
  int y1=min(h-1,(int)floorf(max(a.y,max(b.y,c.y))));
  if(y0>y1)return;
  float bx=b.x-a.x,by=b.y-a.y,cx=c.x-a.x,cy=c.y-a.y;
  float det=bx*cy-by*cx;
  if(fabsf(det)<1.e-8f)return;
  float inv=1.f/det;
  float du=cy*inv,dv=-by*inv,dx=float(x0)-a.x;
  float dz1=b.z-a.z,dz2=c.z-a.z;
  for(int y=y0;y<=y1;++y){
   float dy=float(y)-a.y;
   float u=(dx*cy-dy*cx)*inv,v=(dy*bx-dx*by)*inv;
   int n=y*w+x0;
   for(int x=x0;x<=x1;++x,++n,u+=du,v+=dv){
    if(!(u>=-.00004f&&v>=-.00004f&&u+v<=1.00004f))continue;
    float z=a.z+u*dz1+v*dz2;
    if(depth[n]<=z)continue;
    depth[n]=z;
    if constexpr(rgb){color[n]=ca+(cb-ca)*u+(cc-ca)*v;material[n]=mat;}
   }
  }
 }
 inline void splat(float x,float y,float z,float r,V col,float weight){
  int x0=max(0,(int)ceilf(x-r)),x1=min(w-1,(int)floorf(x+r));
  int y0=max(0,(int)ceilf(y-r)),y1=min(h-1,(int)floorf(y+r));
  float ri=1.f/(r*r);
  for(int j=y0;j<=y1;++j)for(int i=x0;i<=x1;++i){
   int n=j*w+i;
   if(depth[n]>=z-.05f){
    float a=1.f-(sq(i-x)+sq(j-y))*ri;
    if(a>0)color[n]=mix(color[n],col,a*weight);
   }
  }
 }
 void paint(const Scene& s,const Camera& cam){
  vector<V> pos(s.verts.size());
  for(size_t j=0;j<s.verts.size();++j)pos[j]=cam.project(s.verts[j].p);
  for(Tri t:s.tris){
   auto a=pos[t.a],b=pos[t.b],c=pos[t.c];
   raster<true>(a,b,c,s.verts[t.a].col,s.verts[t.b].col,s.verts[t.c].col,s.verts[t.a].mat);
  }
 }
};
