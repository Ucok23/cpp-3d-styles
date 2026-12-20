#pragma once
#include "atelier.h"
// An orthographic light camera plus a deep transmittance buffer for fibres.
// Opaque depth and fibre optical density are rebuilt with the live deformed
// actor for each exposure. Positive depth is toward the source.
namespace studio {
struct Lamp {
 static constexpr int w=704,h=704,slices=48;
 static constexpr float cells=.87f;
 struct Deep { uint16_t opacity[slices]; };
 V axis,side,down;
 float size;
 vector<float> surface;
 vector<Deep> volume;
 Lamp(bool hair):surface(w*h),volume(hair?w*h:0){}
 void set(V towards,const Action& a,float radius){
  V d=unit(towards);
  axis=a.rotX*d.x+a.rotY*d.y+a.rotZ*d.z;
  side=unit(cross(V(0,1,0),axis));down=unit(cross(axis,side));
  size=radius;
  std::fill(surface.begin(),surface.end(),-2048.f);
  if(!volume.empty())std::memset(volume.data(),0,volume.size()*sizeof(Deep));
 }
 inline V projection(V p)const{
  p-=V(452,151,-150);
  return {w*.5f+cells*dot(side,p),h*.5f+cells*dot(down,p),dot(axis,p)};
 }
 void triangle(V a,V b,V c){
  int x0=max(0,int(ceilf(min(a.x,min(b.x,c.x))))),x1=min(w-1,int(floorf(max(a.x,max(b.x,c.x)))));
  if(x0>x1)return;
  int y0=max(0,int(ceilf(min(a.y,min(b.y,c.y))))),y1=min(h-1,int(floorf(max(a.y,max(b.y,c.y)))));
  if(y0>y1)return;
  V u=b-a,v=c-a;
  float d=u.x*v.y-u.y*v.x;if(fabsf(d)<1e-7f)return;
  float r=1/d,dx=v.y*r,dy=-u.y*r,ex=-v.x*r,ey=u.x*r;
  for(int y=y0;y<=y1;y++){
   float i=(x0-a.x)*dx+(y-a.y)*ex,j=(x0-a.x)*dy+(y-a.y)*ey;
   for(int x=x0;x<=x1;x++,i+=dx,j+=dy)if(i>=-.0005f&&j>=-.0005f&&i+j<=1.0005f){
    float z=a.z+i*u.z+j*v.z;
    surface[y*w+x]=max(surface[y*w+x],z);
   }
  }
 }
 void block(const Grid& g,int stride=2){
  int nx=(g.nx+stride-1)/stride,ny=(g.ny+stride-1)/stride;
  vector<V> u(nx+1),v(nx+1);
  for(int y=0;y<=ny;y++){
   int yy=min(y*stride,g.ny);
   for(int x=0;x<=nx;x++){
    int xx=min(x*stride,g.nx);
    v[x]=projection(g.samples[yy*(g.nx+1)+xx].p);
    if(y&&x){
     triangle(u[x-1],u[x],v[x]);triangle(u[x-1],v[x],v[x-1]);
    }
   }
   u.swap(v);
  }
 }
 inline void hit(int x,int y,int z,float density){
  auto& e=volume[y*w+x].opacity[z];
  e=uint16_t(min(65000,int(e)+int(density+.5f)));
 }
 void scatter(const Fiber& f){
  V a=projection(f.a),b=projection(f.b),span=b-a;
  float l=sqrtf(span.x*span.x+span.y*span.y);
  int count=1+int(l);
  float magnitude=(.12f+l)*f.width*cells*512*f.alpha/count;
  for(int i=0;i<count;i++){
   V p=a+span*((i+.5f)/count);
   if(p.x<1||p.x>=w-2||p.y<1||p.y>=h-2)continue;
   int x=int(p.x),y=int(p.y),z=std::clamp(int(24+p.z*.0625f),0,slices-1);
   float u=p.x-x,v=p.y-y;
   hit(x,y,z,(1-u)*(1-v)*magnitude);
   hit(x+1,y,z,u*(1-v)*magnitude);
   hit(x,y+1,z,v*(1-u)*magnitude);
   hit(x+1,y+1,z,u*v*magnitude);
  }
 }
 void integrate(){
  for(auto& d:volume){
   int tau=0;
   for(int z=slices-1;z>=0;--z){
    tau=min(32000,tau+int(d.opacity[z]));
    d.opacity[z]=uint16_t(tau);
   }
  }
 }
 inline float density(int i,float z)const{
  float t=std::clamp(24.f+z*.0625f,0.f,float(slices-1)-.001f);
  int k=int(t);
  return mix(float(volume[i].opacity[k]),float(volume[i].opacity[k+1]),t-k)/512.f;
 }
 float extinction(V position,float offset=0)const{
  if(volume.empty())return 1;
  V q=projection(position);
  int x=int(q.x),y=int(q.y);
  if(x<1||x>=w-2||y<1||y>=h-2)return 1;
  float u=q.x-x,v=q.y-y,z=q.z+offset;
  int i=y*w+x;
  float tau=mix(mix(density(i,z),density(i+1,z),u),mix(density(i+w,z),density(i+w+1,z),u),v);
  return expf(-.41f*tau);
 }
 inline float comparison(int ix,int iy,float z,float r)const{
  float d=surface[iy*w+ix]-z;
  return smooth(1.04f+r,2.84f+1.54f*r,d);
 }
 inline float sample(float x,float y,float z,float r)const{
  int ix=int(x),iy=int(y);
  float u=x-ix,v=y-iy;
  return mix(mix(comparison(ix,iy,z,r),comparison(ix+1,iy,z,r),u),
        mix(comparison(ix,iy+1,z,r),comparison(ix+1,iy+1,z,r),u),v);
 }
 float visibility(V p,V normal)const{
  V q=projection(p+normal*.71f);
  if(q.x<36||q.x>=w-38||q.y<36||q.y>=h-38)return 1;
  float slope=.44f+1.46f*(1-sat(dot(normal,axis)));
  // A small conical bundle. Distant blockers soften over a wider angle,
  // contact darkening remains nearly sharp. The samples move with the light.
  static constexpr V taps[]={
    {.36f,.12f,1.34f},{-.18f,.41f,1.42f},{-.4f,-.17f,1.38f},{.18f,-.41f,1.45f},
    {.66f,.36f,1.92f},{-.42f,.61f,1.84f},{-.61f,-.46f,1.98f},{.45f,-.67f,1.95f},
    {.93f,.15f,2.95f},{.71f,.75f,3.06f},{-.06f,.99f,3.2f},{-.91f,.47f,3.23f},
    {-.99f,-.18f,3.23f},{-.51f,-.86f,3.f},{.11f,-1.f,3.15f},{.83f,-.55f,3.04f}};
  float close=sample(q.x,q.y,q.z,.1f);
  float weight=2.4f,total=2.4f*close;
  for(auto t:taps){
   float r=t.z*size;
   float threshold=(t.z-1)*size*.96f*slope;
   float k=1.48f-.248f*t.z;
   total+=k*sample(q.x+t.x*r,q.y+t.y*r,q.z,threshold);
   weight+=k;
  }
  return 1-total/weight;
 }
 float fiberVisibility(V p)const{
  V q=projection(p);
  if(q.x<4||q.x>w-5||q.y<4||q.y>h-5)return 1;
  float primary=sample(q.x,q.y,q.z,.8f);
  float others=sample(q.x-1.81f,q.y+.9f,q.z,2.2f)+sample(q.x+1.59f,q.y-.76f,q.z,2.2f);
  return (1-.55f*primary-.225f*others)*extinction(p,3.31f);
 }
};
struct LightSet {
 Lamp key{true},sky{true},roof{false};
 void illuminate(const Action&a,const Model&head,const Model&frames,const Model&upper,const Model&eyes,const Model&lip){
  // A warm interior light, the cool open window and the high bounce
  // from the opposite ceiling. Physical directions stay fixed in the room.
  key.set({.932f,-.322f,.306f},a,3.15f);
  sky.set({-.862f,-.266f,.409f},a,5.51f);
  roof.set({-.19f,-.82f,.48f},a,6.36f);
  for(auto lamp:{&key,&sky,&roof}){
   for(auto&g:head.sheets)lamp->block(g,g.nx>=466?4:2);
   for(auto&g:frames.sheets)lamp->block(g,3);
   for(auto&g:upper.sheets)lamp->block(g,2);
   for(auto&g:eyes.sheets)lamp->block(g,3);
   for(auto&g:lip.sheets)lamp->block(g,2);
   if(!lamp->volume.empty()){
    for(auto&h:head.hairs)lamp->scatter(h);
    for(auto&h:upper.hairs)lamp->scatter(h);
    for(auto&h:eyes.hairs)lamp->scatter(h);
    lamp->integrate();
   }
  }
 }
};
}
