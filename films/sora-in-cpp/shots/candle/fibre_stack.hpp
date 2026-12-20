#pragma once
#include "core.hpp"
#include <memory>
// Per-sample depth-sorted transparency for tapered cuticles. The film has
// a separate solid hit, so cheek hairs can cross the cornea or the lips
// without losing the light behind the semi-transparent leading edges.
struct FibreLayer {
 float z=-1.e5f;
#if defined(__FLT16_MAX__)
 using Channel=_Float16;
#else
 using Channel=float;
#endif
 Channel r=0,g=0,b=0;
 uint16_t flags=0;
 V rgb()const{return {float(r),float(g),float(b)};}
 int tag()const{return int(flags>>12);}
 float alpha()const{return (flags&4095)*(1.f/4095);}
 void write(float depth,float coverage,V colour,int id){
  z=depth;r=Channel(colour.x);g=Channel(colour.y);b=Channel(colour.z);
  flags=uint16_t((id<<12)|int(coverage*4095.f+.5f));
 }
};
struct FibreStack {
 FibreLayer a,b,c;
 void insert(float z,float coverage,V v,int id){
  if(z<c.z||coverage<.002f)return;
  if(z<a.z&&(a.flags&4095)==4095)return;
  if(z>=a.z){
   if(coverage<.99989f){c=b;b=a;}
   a.write(z,coverage,v,id);
  }else if(z>=b.z){
   if(a.alpha()>.9975f)return;
   c=b;b.write(z,coverage,v,id);
  }else if(b.alpha()<.9975f)c.write(z,coverage,v,id);
 }
};

// Empty regions of the plate need just a null pointer. In the occupied
// tiles, all supersamples retain their own depth-sorted transparency.
struct FibreTiles {
 static constexpr int S=32;
 using Buffer=std::unique_ptr<FibreStack[]>;
 vector<Buffer> tiles;
 int pitch=0,rows=0;
 void allocate(int w,int h){
  pitch=(w+S-1)/S;rows=(h+S-1)/S;
  tiles.resize(pitch*rows);
 }
 FibreStack& operator()(int x,int y){
  Buffer& tile=tiles[(y/S)*pitch+x/S];
  if(!tile)tile=std::make_unique<FibreStack[]>(S*S);
  return tile[(y%S)*S+x%S];
 }
 template<class F> void resolve(int width,int height,F f){
  for(int j=0;j<rows;++j)for(int i=0;i<pitch;++i){
   Buffer& tile=tiles[j*pitch+i];if(!tile)continue;
   int h=min(S,height-j*S),w=min(S,width-i*S);
   for(int y=0;y<h;++y){
    int row=(y+j*S)*width+i*S;
    for(int x=0;x<w;++x)f(tile[y*S+x],row+x);
   }
   tile.reset();
  }
  tiles.clear();
 }
};
