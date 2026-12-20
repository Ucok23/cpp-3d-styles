#pragma once
#include "alpine.h"

// Diffuse interreflection. Each receiver moves in a local lattice centred on
// its shoulder. The sources are the moving surfaces themselves, the snow
// underneath and the sky at infinity. Accumulate extinction and reflected
// light by surface area, sweep incoming radiance from 26 directions, then
// retain the lowest two angular orders at each cell. Units of energy are
// relative to a perfectly reflecting patch of sunlit snow.
struct DiffuseField {
 struct Source { V emit; float tau=0; };
 struct Flux {
   V mean,first;
   Flux operator+(Flux b)const{return {mean+b.mean,first+b.first};}
   Flux operator-(Flux b)const{return {mean-b.mean,first-b.first};}
   Flux operator*(float b)const{return {mean*b,first*b};}
   static Flux mix(Flux a,Flux b,float u){return a+(b-a)*u;}
   V incident(V n)const {
     float v=lum(mean);
     float scale=clip(1+dot(first,n)/(.007f+v),.16f,2.36f);
     return mean*scale;
   }
 };
 int w=0,h=0,d=0,layer=0;
 float pitch=0,volume=0;
 V origin;
 vector<Source> src;
 vector<Flux> light;
 float cloud=0;
 void reset(V shoulder,float size,int animal,float frame){
   pitch=(animal==0?.058f:animal==1?.079f:.107f)*size;
   w=int(4.75f*size/pitch)+2;
   h=int(5.19f*size/pitch)+2;
   d=int(9.62f*size/pitch)+2;
   layer=w*h;
   size_t count=layer*d;
   volume=1/(pitch*pitch);
   origin=V(shoulder.x-.483f*w*pitch,-.23f*size,shoulder.z-.523f*d*pitch);
   float bloom=step(0,190,frame);
   cloud=animal==0?.61f+.36f*bloom:animal==1?.29f+.51f*bloom:.47f-.29f*bloom;
   src.resize(count);
   light.resize(count);
 }
 bool active()const{return layer!=0;}
 inline int addr(int x,int y,int z)const{return x+w*y+layer*z;}
 inline V pt(int x,int y,int z)const{return origin+V(x,y,z)*pitch;}
 inline V coords(V point)const{return (point-origin)/pitch;}
 inline void add(V q,V c,float opacity){
    if(q.x<1||q.x>=w-2||q.y<1||q.y>=h-2||q.z<1||q.z>=d-2)return;
    int x=int(q.x),y=int(q.y),z=int(q.z);
    float ax=q.x-x,ay=q.y-y,az=q.z-z;
    auto *p=src.data()+addr(x,y,z);
    auto pair=[&](int index,float wt){
       float l=wt*(1-ax),r=wt*ax;
       p[index].tau+=l;p[index+1].tau+=r;
       p[index].emit+=c*l;p[index+1].emit+=c*r;
    };
    pair(0,opacity*(1-ay)*(1-az));
    pair(w,opacity*ay*(1-az));
    pair(layer,opacity*(1-ay)*az);
    pair(layer+w,opacity*ay*az);
 }
 inline void surface(V p,V base,float area,float sun,float occlusion){
    V rho=tone(base)/255.f;
    V diff=V(.062f,.071f,.084f)+V(.875f,.863f,.812f)*sun;
    V c=(rho*rho*diff+V(.012f,.013f,.016f))*occlusion;
    add(coords(p),c,4.29f*area*volume);
 }
 inline void fiber(V a,V b,float width,V dyed,float vis){
   V p=coords(a),q=coords(b),v=q-p;
   float len=norm(v);
   int count=1+int(len);
   V delta=v/float(count);
   float alpha=width*len/(pitch*count);
   V rho=tone(dyed)/255.f;
   V c=V(.011f,.012f,.013f)+rho*rho*(.131f+.581f*vis);
   p+=delta*.5f;
   for(int i=0;i<count;i++,p+=delta)add(p,c,alpha);
 }
 template<class Shadow>void snow(Shadow extinction){
   int y=int(.41f-origin.y/pitch);
   for(int z=1;z<d-1;z++)for(int x=1;x<w-1;x++){
     V p=pt(x,y,z);
     float lit=extinction(p);
     V ice=lerp(V(.135f,.198f,.287f),V(.962f,.978f,.989f),lit);
     src[addr(x,y,z)]={ice*7.5f,7.5f};
   }
 }
 V sky(V n)const {
    // The backlit avalanche fills more of the sky as it rises. A low
    // opposite bank returns light through the otherwise shaded wool.
    V far=lerp(V(.116f,.172f,.231f),V(.203f,.283f,.399f),sat(.54f+.46f*n.x));
    far+=V(.657f,.624f,.583f)*cloud*step(.07f,.86f,n.z);
    far=lerp(far,V(.082f,.193f,.376f),step(.154f,.997f,n.y));
    far=lerp(far,V(.843f,.873f,.909f),step(-.021f,-.511f,n.y));
    return far;
 }
 void integrate(){
    for(auto &cell:src){
      if(cell.tau<1.e-4f){cell.emit=V(0);cell.tau=1;continue;}
      float tau=cell.tau;
      float transmittance=expf(-tau*1.214f);
      cell.emit*=((1-transmittance)/tau);
      cell.tau=transmittance;
    }
    // Each sweep is a bundle of parallel rays. The one-cell border is
    // populated from the same distant illumination for an entire sweep.
    vector<V> transit(2*layer);
    for(int dz=-1;dz<=1;dz++)for(int dy=-1;dy<=1;dy++)for(int dx=-1;dx<=1;dx++){
      int n=dx*dx+dy*dy+dz*dz;
      if(n==0)continue;
      V dir=normalized(V(dx,dy,dz));
      V radiation=sky(dir);
      float wt=n==1?.04761905f:n==2?.03809524f:.03214286f;
      int neighbor=addr(dx,dy,0);
      int ix=dx>0?w-2:1,iy=dy>0?h-2:1,iz=dz>0?d-2:1;
      int sx=dx>0?-1:1,sy=dy>0?-1:1,sz=dz>0?-1:1;
      // A sweep only reads the previous slice. Reuse its storage
      // for the next slice as soon as all neighbors have been consumed.
      std::fill(transit.begin(),transit.end(),radiation);
      V *out=transit.data(),*in=out+(dz?layer:0);
      for(int z=iz;z>0&&z<d-1;z+=sz){
        for(int y=iy;y>0&&y<h-1;y+=sy){
          int k=addr(ix,y,0);
          for(int x=0;x<w-2;x++,k+=sx){
            int j=k+z*layer;
            const auto &s=src[j];
            V incoming=in[k+neighbor];
            Flux &m=light[j];
            m.mean+=incoming*wt;
            m.first+=dir*(1.86f*wt*lum(incoming));
            out[k]=incoming*s.tau+s.emit;
          }
        }
        if(dz)std::swap(in,out);
      }
    }
    vector<Source>().swap(src);
 }
 inline Flux at(V p)const{
   if(!active())return {V(.351f,.369f,.398f),V(0)};
   V q=coords(p);
   if(q.x<1||q.x>=w-2||q.y<1||q.y>=h-2||q.z<1||q.z>=d-2)
       return {V(.326f,.356f,.395f),V(.082f,-.103f,.09f)};
   int x=int(q.x),y=int(q.y),z=int(q.z);
   float ax=q.x-x,ay=q.y-y,az=q.z-z;
   auto *a=light.data()+addr(x,y,z);
   auto row=[&](int i){return Flux::mix(a[i],a[i+1],ax);};
   return Flux::mix(Flux::mix(row(0),row(w),ay),Flux::mix(row(layer),row(layer+w),ay),az);
 }
};
