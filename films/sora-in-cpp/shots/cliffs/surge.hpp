#pragma once
// Secondary shallow-water field. The deep-water swell is imposed by the
// parametric mesh. This grid solves for the height and flux perturbations
// caused by water running into the actual three-dimensional reef. Positive
// Z is up. The pressure gradient is centred at each cell face.
struct Impact{
 V origin,velocity;
 float when,intensity;
 u32 seed;
};
struct Backwash{float rise,foam,x,y,soak;};
#include "transport.hpp"
#include "bubbleRaft.hpp"
struct Surge{
 Transport drift;
 Raft raft;
 const CoastDistance& coast;
 static constexpr int x0=165,y0=28,w=778,h=739,num=w*h;
 static constexpr float size=1/CoastDistance::scale,dt=1/60.f;
 static constexpr float stride=dt/size;
 static constexpr float accel=9.81f*stride;
 struct Cell{
  float bed,along,cross,incident,rise,east,north;
  float vx,vy,soak;
 };
 vector<Cell> cells;
 vector<float> suds,next;
 vector<int> fluid;
 vector<Impact> sprays;
 int step=-100;
 Surge(const CoastDistance& c):drift(c),coast(c),cells(num),suds(num),next(num){
  fluid.reserve(num);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int k=y*w+x,id=(y+y0)*coast.w+x+x0;
   auto& cell=cells[k];
   V p=world(x,y);
   float r=coast.all[id];
   float depth=min(6.2f,.36f+.37f*r);
   cell.bed=max(-depth,coast.bed[id]);
   cell.along=dot(p,spanWave);
   cell.cross=dot(p,normalWave);
   if(x>1&&x<w-2&&y>1&&y<h-2&&r<33.f&&cell.bed<6.2f)
    fluid.push_back(k);
  }
 }
 static V world(int x,int y){return {(x+x0)*size-212,(y+y0)*size+84,0};}
 static V grid(float x,float y){V g=CoastDistance::proj({x,y,0});return {g.x-x0,g.y-y0,0};}
 Backwash get(float x,float y)const{
  V q=grid(x,y);
  int u=int(q.x),v=int(q.y);
  if(u<0||u+1>=w||v<0||v+1>=h)return {};
  int k=v*w+u;
  float a=q.x-u,b=q.y-v;
  auto sample=[&](float Cell::* field){
   return mix(mix(cells[k].*field,cells[k+1].*field,a),
    mix(cells[k+w].*field,cells[k+w+1].*field,a),b);
  };
  float f=mix(mix(suds[k],suds[k+1],a),mix(suds[k+w],suds[k+w+1],a),b);
  return {sample(&Cell::rise),f,sample(&Cell::vx),sample(&Cell::vy),sample(&Cell::soak)};
 }
 float height(float x,float y)const{
  V q=grid(x,y);
  int u=int(q.x),v=int(q.y);
  if(u<0||u+1>=w||v<0||v+1>=h)return 0.f;
  int k=v*w+u;
  float a=q.x-u;
  return mix(mix(cells[k].rise,cells[k+1].rise,a),mix(cells[k+w].rise,cells[k+w+1].rise,a),q.y-v);
 }
 void tick(){
  float t=step*dt;
  // The incident wave is a travelling pressure pulse. The unoccluded part
  // is already in the free-surface mesh and is subtracted below.
  float crest[1100],shelf[1100],shoreX[w],shoreY[h];
  for(int i=0;i<1100;i++){
   crest[i]=phaseAt(i*.5f-48,t);
   shelf[i]=shelfPhase(i*.5f-48,t);
  }
  for(int i=0;i<w;i++){
   float x=world(i,0).x;
   shoreX[i]=sinf(x*.29f+t*1.54f);
  }
  for(int j=0;j<h;j++)shoreY[j]=cosf(world(0,j).y*.17f-t*.94f);
  for(int k:fluid){
   auto &c=cells[k];
   int y=k/w,x=k-y*w;
   float a=(c.along+48)*2;int i=int(a);
   float d=c.cross-mix(crest[i],crest[i+1],a-i);
   float z=2.88f*bell(d/7.3f)-.42f*bell((d-9)/6.1f)-.47f*bell((d+14)/11.5f);
   V p=world(x,y);
   z*=S(380,296,p.y);
   float cross=c.cross-mix(shelf[i],shelf[i+1],a-i);
   z+=1.89f*shelfChurn(c.along,t)*bell(cross/5.46f);
   z+=.37f*shoreX[x]*shoreY[y]+.19f*shoreY[y];
   c.incident=z;
  }
  // A face opens only when the swell clears the taller side. The blocked
  // travelling flux produces a reflected wave front and a return current.
  auto flux=[](const Cell& a,const Cell& b,float old,float direction){
   float aa=a.incident+a.rise,bb=b.incident+b.rise;
   float sill=max(a.bed,b.bed);
   float h=sat((max(aa,bb)-sill)*1.8f);
   float depth=max(.0f,min(5.4f,.5f*(aa+bb)-sill));
   float q=.986f*old+accel*depth*(a.rise-b.rise+.065f*(a.incident-b.incident));
   float bound=1.12f+4.4f*depth;
   float hit=.5f*(a.incident+b.incident)*direction;
   return h*max(-bound,min(q,bound))-(1-h)*hit;
  };
  for(int k:fluid){
   auto& c=cells[k];
   c.east=flux(c,cells[k+1],c.east,normalWave.x*4.72f);
   c.north=flux(c,cells[k+w],c.north,normalWave.y*4.72f);
  }
  for(int k:fluid){
   auto &c=cells[k];auto &west=cells[k-1],&south=cells[k-w];
   float gain=stride*(west.east+south.north-c.east-c.north);
   float depth=c.rise+c.incident-c.bed;
   float wet=S(-.53f,.27f,depth);
   float displacement=max(-1.24f,min(2.86f,.982f*c.rise+gain*wet));
   int y=k/w,x=k-y*w;
   int id=(y+y0)*coast.w+x+x0;
   float r=coast.all[id],taper=S(32,23,r);
   c.rise=displacement*taper;
   float meanDepth=max(.38f,depth);
   float arrival=1.67f*sat((c.incident+.14f)*.39f);
   float vx=(c.east+west.east)*.5f/meanDepth+arrival*normalWave.x;
   float vy=(c.north+south.north)*.5f/meanDepth+arrival*normalWave.y;
   float scale=wet*(1.f/sqrtf(1+(vx*vx+vy*vy)*.026f));
   c.vx=mix(c.vx,vx*scale,.21f);
   c.vy=mix(c.vy,vy*scale,.21f);
   float whiten=sat(6.4f*fabsf(gain)+.068f*(sq(c.vx)+sq(c.vy))+.49f*arrival);
   float agitation=whiten*(.31f+.69f*S(6,.08f,r))*wet;
   if(c.bed>-.98f)c.soak=max(.99912f*c.soak,wet);
   // Semi-Lagrangian advection of the air entrained at an impact.
   float du=-c.vx*stride,dv=-c.vy*stride;
   int j=k;
   if(du<0)--j,du+=1;
   if(dv<0)j-=w,dv+=1;
   float f=mix(mix(suds[j],suds[j+1],du),mix(suds[j+w],suds[j+w+1],du),dv);
   next[k]=mix(f*.992f,.99f,agitation*.084f);
   float energy=sat(max(gain*4.73f,c.rise*.4f)+arrival*.32f-.17f);
   if(energy>.1f&&r<2.15f&&depth>-.21f){
    u32 seed=k*65871u+u32(step)*318917u;
    if(randf(seed)<.034f*sq(energy)){
     Dice rng{seed+12};
     V p=world(x,y);
     p.z=max(.02f,c.incident+c.rise-.21f);
     V speed={c.vx*.71f+rng.range(-1.4f,1.4f),c.vy*.71f+rng.range(-1.4f,1.4f),rng.range(2.3f,5.5f)*energy+1.52f};
     sprays.push_back({p,speed,t,energy,seed});
    }
   }
  }
  std::swap(suds,next);
  ++step;
 }
 void advance(int frame){
  while(step<2*frame){
   tick();
   if((step&1)==0){
    drift.advance(step*dt,*this);
    raft.advance(drift);
   }
   if((step&15)==0){
    auto end=std::remove_if(sprays.begin(),sprays.end(),[&](Impact i){return i.when<step*dt-1.98f;});
    sprays.erase(end,sprays.end());
   }
  }
 }
};
