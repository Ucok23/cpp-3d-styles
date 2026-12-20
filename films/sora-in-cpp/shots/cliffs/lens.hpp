#pragma once
#include "freeSurface.hpp"
// Camera exposure. Samples are taken across the footprint of one sensel
// and across a 144-degree shutter. A world trajectory determines the latter,
// including the extra velocity of the front moving toward the rocks.
struct Print{
 int w,h;
 vector<uint8_t> bytes;
 int bw,bh;
 vector<V> glow,work;
 Print(int W,int H):w(W),h(H),bytes(w*h*3),bw((w+5)/6),bh((h+5)/6),glow(bw*bh),work(bw*bh){}
 static inline V read(const Buffer &b,float x,float y){
  x=max(0.f,min(x,b.w-1.001f));
  y=max(0.f,min(y,b.h-1.001f));
  int i=int(x),j=int(y),k=i+j*b.w;
  return mix(mix(b.color[k],b.color[k+1],x-i),mix(b.color[k+b.w],b.color[k+b.w+1],x-i),y-j);
 }
 void diffuse(const Buffer &b){
  float r=b.w/float(w);
  for(int y=0;y<bh;y++)for(int x=0;x<bw;x++){
   V c(0.f);
   for(int j=0;j<4;++j)for(int i=0;i<4;++i){
    V v=clamped(read(b,(x*6+.75f+i*1.5f)*r,(y*6+.75f+j*1.5f)*r));
    float lum=.28f*v.x+.62f*v.y+.10f*v.z;
    c+=v*(S(170,246,lum)+.17f*S(152,241,v.x));
   }
   glow[x+y*bw]=c/16.f;
  }
  for(int pass=0;pass<2;pass++){
   for(int y=0;y<bh;y++)for(int x=0;x<bw;x++){
    V sum(0);
    for(int i=-3;i<=3;i++){
     int xx=pass?x:max(0,min(bw-1,x+i)),yy=pass?max(0,min(bh-1,y+i)):y;
     float weight[]={.3125f,.234375f,.09375f,.015625f};
     sum+=glow[yy*bw+xx]*weight[abs(i)];
    }
    work[y*bw+x]=sum;
   }
   std::swap(glow,work);
  }
 }
 V softness(int x,int y)const{
  float u=max(0.f,min(bw-1.001f,x/6.f-.5f));
  float v=max(0.f,min(bh-1.001f,y/6.f-.5f));
  int a=int(u),b=int(v),i=b*bw+a;
  return mix(mix(glow[i],glow[i+1],u-a),mix(glow[i+bw],glow[i+bw+1],u-a),v-b);
 }
 static float shoulder(float v){
  if(v<=222.f)return max(0.f,v);
  float q=v-222;
  return 222.f+33.f*q/sqrtf(33.f*33.f+q*q);
 }
 void write(const Buffer& b,const Camera& cam,int n,bool fast=false,const FreeSurface* fluid=nullptr){
  float ratio=float(b.w)/w;
  if(!fast)diffuse(b);
  const Camera shutter((n+.40f)/255,b.w,b.h);
  float t=n/30.f;
  for(int y=0;y<h;++y)for(int x=0;x<w;++x){
   int i=y*w+x;
   float u=(x+.5f)*ratio-.5f,v=(y+.5f)*ratio-.5f;
   int k=int(v+.5f)*b.w+int(u+.5f);
   V c=b.color[k];
   if(!fast){
    float z=min(4800.f,b.depth[k]);
    V p=cam.o+cam.ray(u,v)*z;
    if(fluid&&b.material[k]==FreeSurface::material){
     // The material velocity differs from the speed of the pattern.
     // An overturning lip can even travel back against it.
     V coordinate=fluid->box.grid(Roller::local(p));
     V v=Roller::world(fluid->sample(coordinate).flow);
     p+=v*(.40f/30.f);
    }else if(b.material[k]==255&&p.y<380){
     float along=dot(p,spanWave),d=dot(p,normalWave)-phaseAt(along,t);
     float speed=1.27f+(9.91f-.56f*t)*pulse(d,0,14);
     p+=normalWave*(speed*.40f/30.f);
    }
    V q=shutter.project(p);
    float dx=q.x-u,dy=q.y-v;
    float guard=min(1.f,4.79f*ratio/sqrtf(dx*dx+dy*dy+.00001f));
    dx*=guard;dy*=guard;
    // The sensor area is covered by four quadrants and a doubly weighted
    // centre. Blend the exposure in approximate linear light.
    constexpr float taps[][3]={
     {-.34f,-.22f,-.469f},{.27f,.32f,-.344f},{-.25f,.37f,-.219f},{.38f,-.24f,-.094f},
     {-.36f,.21f,.094f},{.21f,-.38f,.219f},{-.29f,-.32f,.344f},{.35f,.18f,.469f}
    };
    V center=read(b,u,v);
    V energy=center*center*2;
    for(auto tap:taps){
     V light=read(b,u+ratio*tap[0]+dx*tap[2],v+ratio*tap[1]+dy*tap[2]);
     energy+=light*light;
    }
    c=V(sqrtf(.1f*energy.x),sqrtf(.1f*energy.y),sqrtf(.1f*energy.z));
    V illumination=softness(x,y);
    c=mix(c,illumination,.020f);
    float vignette=sq((x-.5f*w)/w)+sq((y-.5f*h)/w);
    c*=1.023f-.117f*vignette;
    float l=dot(c,V(.24f,.67f,.09f));
    c-=V(5.4f,5.7f,5.1f)*S(2,22,l)*S(109,42,l);
    c=V(shoulder(c.x),shoulder(c.y),shoulder(c.z));
   }
   c=clamped(c+V(randf(i+n*1702583)));
   bytes[3*i]=c.x;bytes[3*i+1]=c.y;bytes[3*i+2]=c.z;
  }
  if(fwrite(bytes.data(),1,bytes.size(),stdout)!=bytes.size())exit(2);
 }
};
