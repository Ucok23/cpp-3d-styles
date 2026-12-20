#pragma once
#include "waves.hpp"
#include "current.hpp"

namespace wake {
// The wake is integrated in the horizontal plane of the table. Coordinates
// in this file are physical X and Z, with no foreshortening by the lens.
struct SurfaceDrift {
 V nearFlow,leftFlow,rightFlow;
 explicit SurfaceDrift(float t) {
  Swash a(max(0.f,t-.03f)),b(max(.06f,t+.03f));
  float rate=1.f/(max(.06f,t+.03f)-max(0.f,t-.03f));
  auto velocity=[&](float x,float z){return V(x,0,z/se)*rate;};
  leftFlow=velocity(b.wx-a.wx,b.wz-a.wz);
  rightFlow=velocity(b.ex-a.ex,b.ez-a.ez);
  nearFlow=velocity(b.fx-a.fx,b.fz-a.fz);
 }
 V operator()(float x,float z)const{
  float aft=step(328,49,x+.071f*(z-357));
  float near=step(151,260,z*se+.089f*(x-281));
  return mix(mix(rightFlow,leftFlow,aft),nearFlow,near);
 }
};
struct Contact {
 float x,z,fw,fs,length,width;
 explicit Contact(const Pose& p):x(p.origin.x),z(p.origin.z),
  fw(cosf(p.heading)),fs(sinf(p.heading)),
  length((p.silver?78.f:103.f)*p.length*p.scale),
  width((p.silver?28.f:37.5f)*p.scale) {
   // Trim and heel move the center of the displaced cross section.
   float turn=p.silver?19.f:29.f;
   x-=p.Y.x*turn;z-=p.Y.z*turn;
 }
 V point(float a,float b)const{
  return {x+fw*(a*length)-fs*(b*width),0,z+fs*(a*length)+fw*(b*width)};
 }
 V normal(float a,float b)const{
  float u=a*width/length;
  return unit({fw*u-fs*b,0,fs*u+fw*b});
 }
 float body(float px,float pz)const{
  float a=((px-x)*fw+(pz-z)*fs)/length;
  float b=((pz-z)*fw-(px-x)*fs)/width;
  return step(1.36f,.48f,a*a+b*b*(1+.22f*a));
 }
 void expel(V& p,V& velocity)const{
  float dx=p.x-x,dz=p.z-z;
  if(fabs(dx)>length+17||fabs(dz)>length+17)return;
  float a=(dx*fw+dz*fs)/length,b=(dz*fw-dx*fs)/width;
  float r2=a*a+b*b*(1+.2f*a);
  if(r2>=1.75f)return;
  V n=normal(a,b);
  float depth=clamp((1.08f-r2)*.68f,0,.43f)*width;
  p+=n*(.37f*depth);
  float towards=dot(velocity,n);
  velocity+=n*(.091f*step(1.75f,.88f,r2)*(6-min(0.f,towards)));
 }
};
struct Aeration {
 V center,speed,initial;
 float radius,age,life,load;
 uint32_t id;
};
// A staggered grid solves the linear shallow-water equations with a
// time-varying displacement boundary under both keels. Fluxes are face
// centered. Surface height and the excluded volume are cell centered.
// Eight substeps per two film exposures permit an entirely deterministic
// warm start from any requested frame without a cache on disk.
class Basin {
 struct Cell {float h=0,u=0,w=0,displaced=0,damping=0;};
 static constexpr int cols=198,rows=312;
 static constexpr float pitch=3.5f,left=-68,back=-68,dt=1.f/120;
 int clock=-156;
 vector<Cell> cells;
 public:
 vector<Aeration> birth;
 Basin():cells(cols*rows){
  Contact a(Pose(false,0)),b(Pose(true,0));
  for(int j=0;j<rows;++j)for(int i=0;i<cols;++i){
   auto& c=cells[j*cols+i];
   float x=i*pitch+left,z=j*pitch+back;
   int distance=min(min(i,j),min(cols-1-i,rows-1-j));
   c.damping=1-.081f*step(24,1,float(distance));
   c.displaced=a.body(x,z)+b.body(x,z);
  }
  birth.reserve(2800);
 }
 template<class F>float sample(float x,float z,F f)const{
  float u=clamp((x-left)/pitch,0,cols-1.001f),v=clamp((z-back)/pitch,0,rows-1.001f);
  int i=int(u),j=int(v);
  auto p=cells.data()+j*cols+i;
  return mix(mix(f(p[0]),f(p[1]),u-i),mix(f(p[cols]),f(p[cols+1]),u-i),v-j);
 }
 float height(float x,float z)const{
  return sample(x,z,[](const Cell& c){return c.h;});
 }
 V drift(float x,float z)const{
  float u=sample(x,z,[](const Cell& c){return c.u;});
  float w=sample(x,z,[](const Cell& c){return c.w;});
  return {u,0,w};
 }
 void upTo(int frameTick){
  assert(clock<=frameTick);
  while(clock<frameTick){
   float t=(++clock)*dt;
   Pose a(false,max(0.f,t)),b(true,max(0.f,t));
   Contact fore(a),brig(b);
   const SurfaceDrift bulk(t);
   constexpr float speed=212.f*dt/pitch;
   for(int j=1;j<rows-1;++j){
    auto p=cells.data()+j*cols+1;
    for(int i=1;i<cols-1;++i,++p){
     // Momentum on horizontal edges, then on the vertical edges.
     p->u=(p->u*.986f-speed*(p[1].h-p->h))*p->damping;
     p->w=(p->w*.986f-speed*(p[cols].h-p->h))*p->damping;
    }
   }
   constexpr float volume=31.f*dt/pitch;
   for(int j=1;j<rows-1;++j){
    auto p=cells.data()+j*cols+1;
    float z=j*pitch+back;
    bool closeA=fabs(z-fore.z)<145,closeB=fabs(z-brig.z)<126;
    for(int i=1;i<cols-1;++i,++p){
     float flux=p->u+p->w-p[-1].u-p[-cols].w;
     float x=i*pitch+left;
     float solid=(closeA?fore.body(x,z):0)+(closeB?brig.body(x,z):0);
     float delta=solid-p->displaced;
     p->h=(.9961f*p->h+8.61f*delta-volume*flux)*p->damping;
     p->displaced=solid;
    }
   }
   // Bubble clusters are passive tracers on the surface. The wake
   // contributes velocity over and above the slower return current.
   size_t n=0;
   for(auto& e:birth){
    e.age+=dt;
    if(e.age>=e.life)continue;
    V& p=e.center;
    V target=bulk(p.x,p.z)*.82f+drift(p.x,p.z)*.94f;
    float swirl=waveNoise(p.x*.017f-.23f*t,.018f*p.z);
    float lift=waveNoise(.013f*p.x,.016f*p.z-.29f*t);
    target+=V(-lift*13,0,swirl*17);
    e.speed=mix(e.speed,target,.051f);
    p+=e.speed*dt;
    fore.expel(p,e.speed);brig.expel(p,e.speed);
    birth[n++]=e;
   }
   birth.resize(n);
   for(int i=0;i<5;++i){
    unsigned id=hash32((clock+377)*23507u+i*429649u);
    auto random=[&](int k){return uniform(id+32957u*k);};
    bool second=i>=3;
    const auto& boat=second?brig:fore;
    float angle=2*pi*random(1);
    float u=cosf(angle),v=sinf(angle);
    V normal=boat.normal(u,v);
    V p=boat.point(u,v);
    p+=normal*(1.8f+11*sq(random(2)));
    float pulse=.61f+.37f*noise(u*3.f+t*1.31f,v*3.1f+t);
    float volume=clamp(.72f+.41f*random(3)+.11f*random(4));
    float thrust=(8+27*random(5))*pulse;
    float spread=3.6f+13.7f*sq(random(6));
    float life=.81f+1.96f*random(7);
    V drift=bulk(p.x,p.z)*.39f+normal*thrust;
    birth.push_back({p,drift,normal,spread,0,life,volume*(.33f+.64f*pulse),id});
   }
  }
 }
};
// Splat expanded elliptical packets into a continuous field. The outer
// portion of a worn-out packet has less lift and darkens to transparent
// brown before the last few bubbles break.
class FoamCloud {
 static constexpr float cell=1.18f,margin=8.5f;
 static constexpr int w=490,h=842;
 struct Drop {float froth=0,lift=0;};
 vector<Drop> field;
 const Basin& basin;
 public:
 explicit FoamCloud(const Basin& basin,float time):field(w*h),basin(basin) {
  for(auto& e:basin.birth){
   float lifetime=e.age/e.life;
   float k=step(0,.11f,e.age)*step(1,.47f,lifetime);
   if(k<.003f)continue;
   float dt=time-roundf(time*30)/30.f;
   float a=(e.center.x+dt*e.speed.x+margin)/cell,b=(e.center.z+dt*e.speed.z+margin)/cell;
   float r=e.radius*(.83f+.79f*lifetime)/cell;
   float depth=k*e.load;
   V dir=unit(e.speed+e.initial*.23f);
   V tangent={-dir.z,0,dir.x};
   float stretch=1.f+.61f*step(2,47,mag(e.speed));
   float peak=depth*(.62f+.65f*(1-lifetime));
   int extent=int(ceilf(r*stretch));
   for(int j=max(0,int(b)-extent);j<=min(h-1,int(b)+extent);++j){
    float dz=(j-b)/r;
    for(int i=max(0,int(a)-extent);i<=min(w-1,int(a)+extent);++i){
     float dx=(i-a)/r;
     float q=sq((dx*dir.x+dz*dir.z)/stretch)+sq((dx*tangent.x+dz*tangent.z)*1.14f);
     if(q>1)continue;
     float kernel=sq(1-q);
     auto& d=field[j*w+i];
     d.froth+=depth*kernel;
     d.lift+=peak*kernel*(1-q);
    }
   }
  }
 }
 struct Mix {float rise,density,body;};
 Mix sample(float x,float z)const{
  float a=clamp((x+margin)/cell,0,w-1.001f),b=clamp((z+margin)/cell,0,h-1.001f);
  int i=int(a),j=int(b);
  auto p=field.data()+j*w+i;
  auto get=[&](float Drop::*val){
   return mix(mix(p[0].*val,p[1].*val,a-i),mix(p[w].*val,p[w+1].*val,a-i),b-j);
  };
  float d=get(&Drop::froth),core=get(&Drop::lift);
  return {basin.height(x,z),d/(.98f+d),core/(1.65f+core)};
 }
};
} // namespace wake
