#pragma once
#include "raster.hpp"

namespace wake {
inline Layer operator+(Layer a,Layer b){return {a.c+b.c,a.a+b.a};}
inline Layer operator-(Layer a,Layer b){return {a.c-b.c,a.a-b.a};}
inline Layer operator*(Layer a,float k){return {a.c*k,a.a*k};}

// Wide-open macro lens. Blur the opaque, continuous liquid under the
// vessels separately so background blur never contaminates sharp spars.
class Lens {
 struct Level {
  int w,h;
  vector<Layer> p;
  Layer sample(float x,float y)const{
   x=clamp(x,0,w-1.f);y=clamp(y,0,h-1.f);
   int i=int(x),j=int(y),r=min(i+1,w-1),b=min(j+1,h-1);
   return mix(mix(p[j*w+i],p[j*w+r],x-i),mix(p[b*w+i],p[b*w+r],x-i),y-j);
  }
 };
 vector<Level> book;
 public:
 void build(vector<Layer> p,int w,int h){
  book.clear();book.push_back({w,h,std::move(p)});
  for(int k=0;k<5;k++){
   auto& prev=book[k];
   int u=(w+1)/2,v=(h+1)/2;
   vector<Layer> strip(u*h),out(u*v);
   for(int y=0;y<h;++y){
    auto a=prev.p.data()+w*y;
    for(int x=0;x<u;++x){
     int i=x*2;
     strip[y*u+x]=((a[max(i-1,0)]+a[min(i+2,w-1)])+(a[i]+a[min(i+1,w-1)])*3)*.125f;
    }
   }
   for(int y=0;y<v;++y){
    auto a=strip.data()+u*max(y*2-1,0),b=strip.data()+u*2*y,
         c=strip.data()+u*min(2*y+1,h-1),d=strip.data()+u*min(2*y+2,h-1);
    for(int x=0;x<u;++x)out[y*u+x]=((a[x]+d[x])+(b[x]+c[x])*3)*.125f;
   }
   book.push_back({u,v,std::move(out)});
   w=u;h=v;
  }
 }
 Layer resolve(int x,int y,float r)const{
  // Seven pupil sectors of a wide six-blade iris. The footprint of
  // each sector chooses the prefiltered level. The aperture itself is
  // integrated in linear exposure, retaining the shape of moving glints.
  float base=1+r*1.39f;
  float m=clamp(log2f(base)-.134f,0,5.61f);
  float openness=step(.73f,1.88f,m);
  float level=clamp(m-.95f*openness,0,4.999f);
  int k=int(level);
  float size=1.f/(1<<k);
  float px=(x+.5f)*size,py=(y+.5f)*size;
  auto point=[&](float u,float v){
   auto a=book[k].sample(u-.5f,v-.5f);
   auto b=book[k+1].sample(u*.5f-.5f,v*.5f-.5f);
   return mix(a,b,level-k);
  };
  Layer central=point(px,py);
  if(openness<=.001f)return central;
  float radius=base*.83f*size*sqrt(openness);
  float nx=2*(x+.5f)/book[0].w-1,ny=2*(y+.5f)/book[0].h-1;
  auto chord=[&](float dx,float dy){
   // The lens barrel clips a little more of the pupil at the corners.
   float radial=.089f*(dx*nx+dy*ny);
   float u=(dx-nx*radial)*radius,v=(dy-ny*radial)*radius;
   return point(px+u,py+v)+point(px-u,py-v);
  };
  Layer arc=chord(.96592583f,.25881905f)+chord(.25881905f,.96592583f)+chord(-.70710678f,.70710678f);
  return central*.235f+arc*.1275f;
 }
};
// Approximate the response of a colour negative under a wide-open lens.
// A highlight contributes more exposure than a dark mark of equal area.
inline V expand(V c) {return c*(V(.45f)+c*(.55f/255.f));}
inline V compress(V c) {
 auto channel=[](float x){
  float a=(sqrt(max(0.f,.45f*.45f+4*(.55f/255.f)*x))-.45f)*(.5f*255/.55f);
  float hot=max(0.f,a-207);
  return a-hot*.91f*hot/(hot+69.f);
 };
 return {channel(c.x),channel(c.y),channel(c.z)};
}
inline void spread(Exposure& vessel,int w,int h,vector<Layer>& image) {
 // Extend the lens radius through empty samples at silhouette edges.
 auto& r=vessel.radius;
 float decay=.274f;
 for(int y=0;y<h;y++){
  float lo=0,hi=0;
  for(int x=0;x<w;x++){
   int a=y*w+x,b=y*w+w-x-1;
   lo=r[a]=max(0.f,max(lo-decay,r[a]));
   hi=r[b]=max(0.f,max(hi-decay,r[b]));
  }
 }
 for(int y=1;y<h;++y)for(int i=0;i<w;++i){
  int a=y*w+i,b=(h-1-y)*w+i;
  r[a]=max(r[a],r[a-w]-decay);
  r[b]=max(r[b],r[b+w]-decay);
 }
 for(auto& l:vessel.film)if(l.a>0)l.c=expand(l.c/l.a)*l.a;
 Lens plate;plate.build(std::move(vessel.film),w,h);
 for(int y=0;y<h;++y)for(int x=0;x<w;++x){
  int i=y*w+x;
  if(r[i]<=0)continue;
  Layer front=plate.resolve(x,y,r[i]);
  image[i].c=front.c+image[i].c*(1-front.a);
 }
}
void develop(const Stage& s,int w,int h,vector<Env>& water,Exposure& near,Exposure& far,vector<uint8_t>& dest,vector<V>* sensor=nullptr,float weight=1,bool readout=true){
 vector<Layer> image(w*h);
 {
  vector<Layer> bg(w*h);
  for(int i=0;i<w*h;i++)bg[i]={expand(water[i].c),1};
  Lens plate;plate.build(std::move(bg),w,h);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++) {
   int i=y*w+x;
   image[i]=plate.resolve(x,y,water[i].coc);
  }
 }
 spread(far,w,h,image);
 spread(near,w,h,image);
 for(int y=0;y<h;++y)for(int x=0;x<w;++x){
  int i=y*w+x;
  if(sensor){
   (*sensor)[i]+=image[i].c*weight;
   if(!readout)continue;
  }
  V c=compress(sensor?(*sensor)[i]:image[i].c);
  float vignette=1-.032f*(sq(2.f*x/w-1)+sq(2.f*y/h-1));
  float grain=1.73f*(uniform(i+int(30*s.t+.5f)*303743u)-.5f);
  c=capped(c*vignette+V(grain+.5f));
  dest[i*3]=c.x;dest[i*3+1]=c.y;dest[i*3+2]=c.z;
 }
}
} // wake
