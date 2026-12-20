#pragma once
#include "medium.hpp"
// The light frusta cover the tabletop and whole actor. Opaque geometry
// and the lower, denser part of the coat have separate depth surfaces.
// The latter attenuates light over a distance through the fibre bundles.
struct Projector {
 V origin,axis,right,up;
 float magnification;
 bool point;
 int n=0;
 vector<float> opaque,pelt;
 void configure(V from,V direction,int resolution,float extent,bool local=false){
  origin=from;axis=norm(direction);
  right=norm(cross(abs(axis.y)>.99f?Z:Y,axis));up=cross(axis,right);
  n=resolution;
  point=local;
  magnification=resolution/extent;
  opaque.assign(size_t(n)*n,-1.e5f);

 }
 V project(V p)const{
  V d=p-origin;
  float z=dot(d,axis);
  float m=point?magnification/max(3.f,-z):magnification;
  return {n*.5f+m*dot(d,right), n*.5f+m*dot(d,up),z};
 }
 void triangle(vector<float>& map,V p,V a,V b){
  if(point&&max({p.z,a.z,b.z})>-3.f)return;
  float x0=min({p.x,a.x,b.x}),x1=max({p.x,a.x,b.x});
  float y0=min({p.y,a.y,b.y}),y1=max({p.y,a.y,b.y});
  int i0=max(0,int(ceilf(x0))),i1=min(n-1,int(floorf(x1)));
  int j0=max(0,int(ceilf(y0))),j1=min(n-1,int(floorf(y1)));
  if(i0>i1||j0>j1)return;
  V u=a-p,v=b-p;
  float det=u.x*v.y-u.y*v.x;
  if(abs(det)<1.e-6f)return;
  float m=v.y/det,o=-u.y/det,c=-v.x/det,k=u.x/det;
  for(int j=j0;j<=j1;++j){
   float l=(i0-p.x)*m+(j-p.y)*c,t=(i0-p.x)*o+(j-p.y)*k;
   float* pixel=map.data()+j*n+i0;
   for(int i=i0;i<=i1;++i,l+=m,t+=o,++pixel){
    if(l>=-.0001f&&t>=-.0001f&&l+t<1.0001f)
     *pixel=max(*pixel,p.z+u.z*l+v.z*t);
   }
  }
 }
 template<class T> void cast(const vector<T>& grid,int pitch,int rows,bool hairy){
  if(n<=0||(point&&hairy))return;
  if(hairy&&pelt.empty())pelt.assign(size_t(n)*n,-1.e5f);
  vector<float>& map=hairy?pelt:opaque;
  vector<V> a(pitch),b(pitch);
  for(int j=0;j<=rows;++j){
   const T* row=grid.data()+j*pitch;
   for(int i=0;i<pitch;++i)
    b[i]=project(row[i].p+(hairy?row[i].d*(row[i].length*.66f):V()));
   if(j>0){
    for(int i=0;i<pitch-1;++i){
     triangle(map,a[i],a[i+1],b[i]);
     triangle(map,b[i],a[i+1],b[i+1]);
    }
   }
   a.swap(b);
  }
 }
 float filter(V q,const vector<float>& map,float bias,float falloff,float spread)const{
  const int i=int(q.x),j=int(q.y);
  if(i<1||j<1||i>=n-2||j>=n-2)return 1;
  const float* a=map.data()+j*n+i;
  float u=q.x-i,v=q.y-j;
  float threshold=q.z+bias;
  auto visible=[&](float z){return smooth(.5f+(threshold-z)*falloff);};
  float center=mix(mix(visible(a[0]),visible(a[1]),u),mix(visible(a[n]),visible(a[n+1]),u),v);
  if(spread==0)return center;
  int st=min({i,j,n-2-i,n-2-j,max(1,int(spread))});
  float surround=(visible(a[-st])+visible(a[st+1])+visible(a[-n*st])+visible(a[n*(st+1)]))*.25f;
  return mix(center,surround,.68f);
 }
 float light(V p,float bias=4.8f,float falloff=.105f,float spread=2.f)const{
  if(!n)return 1;
  V q=project(p);
  return filter(q,opaque,bias,falloff,spread);
 }
 // Ambient contact on the rough receiver. Integrate an expanding
 // footprint with distance from the soles, instead of a fixed drop shadow.
 float feet(V p)const{
  V q=project(p);
  int x=int(q.x),y=int(q.y);
  if(x<25||x>=n-26||y<25||y>=n-26)return 0;
  const float* a=opaque.data()+x+y*n;
  auto lit=[&](int i,int j,float weight){
   float h=max(0.f,q.z-a[i+j*n]);
   if(h>119)return 0.f;
   float k=h*weight;
   return 1.f/(1.f+k+.54f*k*k);
  };
  float u=q.x-x,v=q.y-y;
  float center=mix(mix(lit(0,0,.23f),lit(1,0,.23f),u),mix(lit(0,1,.23f),lit(1,1,.23f),u),v);
  float near=0,far=0;
  for(int i=0;i<8;++i){
   float t=tau*(i+.14f)/8;
   int dx=int(roundf(7.f*cosf(t))),dy=int(roundf(7.f*sinf(t)));
   near+=lit(dx,dy,.144f);
   far+=lit(3*dx,3*dy,.081f);
  }
  return center*.32f+near*.053f+far*.032f;
 }
 float canopy(V p)const{
  if(!n||point||pelt.empty())return 1;
  return filter(project(p),pelt,2.1f,.075f,0);
 }
};
struct Lights {
 Projector key,fill,fire,sky,shaft,sole;
 FurVolume wool;
 V sun=norm(V(-.92f,-.61f,-.392f));
 V window=norm(V(.78f,-.48f,.38f));
 void prepare(const Pose& pose,int quality){
  if(quality>=2)wool.prepare();
  V focus{330,215,37};
  int n=quality>=2?1152:768;
  key.configure(focus,sun,n,812);
  fill.configure(focus,window,n,811);
  fire.configure(pose.emission(),X,768,4.38f,true);
  sky.configure(focus,V(-.1f,-.94f,.56f),768,862);
  sole.configure(V(348,469,17),Y,quality>=2?968:624,809);
  V source=::key(pose.t,{{0,{-533,-236,-89}},{29,{-463,-239,-312}},{69,{-455,-255,-298}},
   {130,{-507,-264,-174}},{190,{-651,-431,37}},{213,{-652,-425,29}},
   {232,{-583,-308,-96}},{255,{-526,-286,-138}}});
  shaft.configure(source,-X,quality>=2?1536:1024,4.16f,true);
 }
 template<class T> void cast(const vector<T>& grid,int pitch,int rows,bool hairy=false){
  key.cast(grid,pitch,rows,hairy);fill.cast(grid,pitch,rows,hairy);
  if(!hairy){sole.cast(grid,pitch,rows,false);shaft.cast(grid,pitch,rows,false);fire.cast(grid,pitch,rows,false);sky.cast(grid,pitch,rows,false);}
 }
};
