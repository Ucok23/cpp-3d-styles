#pragma once
#include "alpine.h"

// Deep opacity map for the wool and individual guard hairs. Rasterise the
// swept area of every shaft into cells transverse to the sun. Integrating
// back towards the skin gives optical depth at all knots, including those
// between the surface and the outer tips. All projections are into a frame
// that follows the shoulder.
struct FiberShadow {
 V origin, X,Y,Z;
 int w,h,d;
 float ds,dz;
 vector<uint16_t> bins;
 FiberShadow(V O,V L,V U,V axis,int animal):
   origin(O),X(L),Y(U),Z(axis),
   w(!animal?396:208),h(!animal?338:176),d(!animal?108:64),
   ds(w/7.1f),dz(d/6.4f),bins(w*h*d) {}
 V project(V q)const{
   q-=origin;
   return {ds*dot(q,X)+w*.411f,ds*dot(q,Y)+h*.511f,dz*dot(q,Z)+d*.5f};
 }
 uint16_t *at(int i,int j,int k){return bins.data()+d*(i+j*w)+k;}
 void add(V a,V b,float width){
   V v=b-a;
   float range=max(abs(v.x),abs(v.y)),area=width*ds*safeSqrt(sq(v.x)+sq(v.y)+.027f*sq(v.z));
   int n=1+int(max(range,abs(v.z)*.56f));
   v=v/(float)n;
   V c=a+v*.5f;
   area*=2048.f/n;
   auto incr=[](uint16_t &r,float f){r=(uint16_t)min(65535,r+(int)(f+.5f));};
   for(int i=0;i<n;i++,c+=v){
     if(c.x<0||c.y<0||c.z<0||c.x>=w-1||c.y>=h-1||c.z>=d-1)continue;
     int x=(int)c.x,y=(int)c.y,z=(int)c.z;
     float tx=c.x-x,ty=c.y-y;
     uint16_t *p=at(x,y,z);
     incr(p[0],area*(1-tx)*(1-ty));incr(p[d],area*tx*(1-ty));
     incr(p[d*w],area*(1-tx)*ty);incr(p[d*w+d],area*tx*ty);
   }
 }
 void integrate(){
   for(int cell=0;cell<w*h;cell++){
     uint16_t *p=bins.data()+cell*d;
     int sum=0;
     for(int k=d-1;k>=0;k--){
       unsigned int v=p[k];
       p[k]=(uint16_t)min(65535,sum+int(v>>1));
       sum=min(65535,sum+int(v));
     }
   }
 }
 float sample(V c)const{
   if(c.x<0||c.y<0||c.z<.5f||c.x>=w-1||c.y>=h-1||c.z>=d-1)return 0;
   c.z-=.5f;
   int i=(int)c.x,j=(int)c.y,k=(int)c.z;
   float x=c.x-i,y=c.y-j,z=c.z-k;
   const uint16_t* p=bins.data()+d*(i+j*w)+k;
   auto along=[&](int off){return lerp(float(p[off]),float(p[off+1]),z);};
   return lerp(lerp(along(0),along(d),x),lerp(along(w*d),along(w*d+d),x),y)/2048.f;
 }
 float depth(V pt)const{return sample(project(pt));}
};
