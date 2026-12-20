#pragma once
#include "surface.hpp"
#include <limits>

namespace wake {
// The lens is long relative to the cup. Orthographic depth, not painter's
// sorting, decides which of the hundreds of ropes and seams actually show.
struct Camera {
 int w,h;
 float z;
 V shift;
 Camera(int width,int height):w(width),h(height),z(w/sw){}
 V operator()(V p) const {
  V v=view(p);
  return {v.x*z-.5f+shift.x,v.y*z-.5f+shift.y,v.z};
 }
};
template<class Emit>inline void raster(V a,V b,V c,int w,int h,Emit emit){
 float ax=b.x-a.x,ay=b.y-a.y,bx=c.x-a.x,by=c.y-a.y;
 float det=ax*by-ay*bx;
 if(fabs(det)<1e-7f)return;
 int l=max(0,int(ceilf(min(a.x,min(b.x,c.x))))),r=min(w-1,int(floorf(max(a.x,max(b.x,c.x)))));
 int t=max(0,int(ceilf(min(a.y,min(b.y,c.y))))),d=min(h-1,int(floorf(max(a.y,max(b.y,c.y)))));
 if(l>r||t>d)return;
 float ix=by/det,iy=-bx/det,jx=-ay/det,jy=ax/det;
 float dz1=b.z-a.z,dz2=c.z-a.z;
 if((r-l)*(d-t)>108 && (r-l)*(d-t)>3.6f*fabs(det)) {
  // Nearly edge-on canvas and the hundreds of taut stays project to long
  // narrow triangles. Intersect the three barycentric half-planes with
  // the scanline first. This reduces the rasterized area from a rectangle
  // the size of the ship to the actual width of the wire or spar.
  float kx=-ix-jx;
  auto reciprocal=[](float x){return fabs(x)<1e-13f?0.f:1.f/x;};
  float ri=reciprocal(ix),rj=reciprocal(jx),rk=reciprocal(kx);
  for(int y=t;y<=d;y++){
   float u0=(l-a.x)*ix+(y-a.y)*iy,v0=(l-a.x)*jx+(y-a.y)*jy;
   float left=0,right=r-l;
   auto clip=[&](float p,float inverse){
    float delta=-(p+.00008f)*inverse;
    if(inverse>0)left=max(left,delta);
    else if(inverse<0)right=min(right,delta);
   };
   clip(u0,ri);clip(v0,rj);clip(1-u0-v0,rk);
   if(left>right+1)continue;
   int lo=max(0,int(left)-1),hi=min(r-l,int(right)+1);
   for(int x=lo;x<=hi;++x){
    float du=u0+x*ix,dv=v0+x*jx;
    if(du>=-.00004f&&dv>=-.00004f&&du+dv<=1.00004f)
      emit(y*w+l+x,du,dv,a.z+du*dz1+dv*dz2);
   }
  }
  return;
 }
 for(int y=t;y<=d;y++){
  float du=(l-a.x)*ix+(y-a.y)*iy,dv=(l-a.x)*jx+(y-a.y)*jy;
  int offset=y*w+l;
  for(int x=l;x<=r;x++,du+=ix,dv+=jx,offset++)
   if(du>=-.00004f&&dv>=-.00004f&&du+dv<=1.00004f)
    emit(offset,du,dv,a.z+du*dz1+dv*dz2);
 }
}
#include "softbox.hpp"
#include "shimmer.hpp"
struct Env {V c;float z,coc;V n{};float foam=0;};
struct Hit {float z,l,m;uint32_t triangle;};
struct Layer {V c;float a;};
struct Exposure {
 vector<Layer> film;
 vector<float> radius;
 explicit Exposure(int count):film(count),radius(count){}
};
// Blurred reflections use a compact hull and rigging envelope. Intersect
// a reflected world-space ray with the local hull in its moving basis.
struct Glaze {
 const Pose& p;
 const Shadow& shadow;
 const MirrorHull& reflectedHull;
 V body,extent;
 float radius;
 Glaze(const Pose& boat,const Shadow& shadow,const MirrorHull& scene):p(boat),shadow(shadow),reflectedHull(scene){
  body=boat.silver?V(0,-9,0):V(-3,-22,0);
  extent=boat.silver?V(1.f/84,1.f/31,1.f/30):V(1.f/108,1.f/34,1.f/41);
  radius=boat.silver?176:209;
 }
 static float intercept(V d,V r){
  float t=-dot(d,r)/(dot(r,r)+1.e-9f);
  V offset=d+r*t;
  return step(1.33f,.70f,dot(offset,offset))*step(-2,11,t)*step(284,132,t);
 }
 float reflectedShape(V loc,V dir)const{
  float hull=intercept((loc-body)*extent,dir*extent);
  if(hull>.98f)return hull;
  V yard=p.silver?V(.024f,.011f,.027f):V(.023f,.011f,.027f);
  float fore=intercept((loc-V(24,82,0))*yard,dir*yard);
  float aft=intercept((loc-V(-39,79,0))*yard,dir*yard);
  return max(hull,max(fore,aft)*(p.silver?.51f:.81f));
 }
 void tint(V w,Env& sample)const{
  V d=w-p.origin;
  if(fabs(d.x)>radius||fabs(d.z)>250||fabs(d.y)>97)return;
  V loc=p.toLocal(w);
  float range=sq(loc.x/134)+sq(loc.z/77);
  if(range>6.7f)return;
  if(sample.foam>.023f){
   float vis=shadow.footprint(w,sample.n);
   float light=.81f+.19f*step(.25f,1.18f,range);
   sample.c*=mix(1.f,light*vis,clamp(sample.foam*.68f));
  }
  V ray=reflected(sample.n);
  if(ray.y<.035f||sample.foam>.98f)return;
  V dir={dot(ray,p.X)/p.length,dot(ray,p.Y)/p.tall,dot(ray,p.Z)};
  float strength=reflectedShape(loc,dir);
  float effective=step(3.73f,.37f,range)*(1-sample.foam);
  MirrorHull::Hit hit;
  if(effective>.038f)hit=reflectedHull.trace(w,ray);
  if(strength<.018f&&hit.id<0)return;
  float q=strength*(1-sample.foam)*step(.025f,.3f,ray.y);
  float glow=step(.36f,.95f,sample.n.y)*step(-.45f,-.87f,ray.x);
  V dark=V(10,7,6)+V(43,26,17)*glow+V(6,8,12)*ray.y;
  V dull=mix(sample.c,dark,q*.61f);
  if(hit.id>=0){
   V pigment=reflectedHull.pigment(hit,w,ray,p,shadow);
   float mirror=step(.015f,.22f,ray.y)*step(217,116,hit.t);
   V sharp=mix(dark,pigment,.48f+.28f*mirror);
   sample.c=mix(dull,sharp,(.69f+.31f*effective)*(1-sample.foam)*mirror);
  }else sample.c=dull;
 }
};
struct Raster {
 Camera lens;
 int ss,shutter=-1;
 vector<Hit> samples;
 vector<Env>& liquid;
 const Stage& stage;
 Raster(int width,int height,int aa,vector<Env>& water,const Stage& s):
  lens(width*aa,height*aa),ss(aa),liquid(water),stage(s){}
 // Macro focus follows the foremast and bowsprit initially. Focus shifts
 // through the brig as it comes about, leaving the black ship in haze.
 float focalBlur(const Pose& ship,V p) const{
  V delta=p-ship.origin;
  float depth=dot(delta,eye);
  float focus=ship.silver?
   track({{0,29},{3,34},{5,37},{7,34},{9,29},{12,37},{14,58},{15,62}},stage.t):
   track({{0,35},{2,41},{5,39},{6,43},{8,52},{10,59},{12.5f,45},{15,23}},stage.t);
  float aperture=ship.silver?.00337f:.00349f;
  float separation=aperture*(depth-focus);
  // A touch of tilt keeps the mast in focus along its length.
  separation-=.00084f*delta.y;
  float bloom=ship.silver?.746f:.558f;
  return stage.zoom*sqrt(sq(ship.blur*bloom)+sq(separation)+.0019f);
 }
 // A sharp hull disappears behind a defocused foreground lip. A fraction
 // of the entrance pupil still sees the hull for the last few pixels.
 // Integrate that fraction across both sides of a large depth discontinuity.
 float crestVisibility(int x,int y,int w,int h,float z,float direct)const{
  float scale=stage.zoom;
  float v=(y+.5f)/scale;
  if(v<108||v>307)return direct;
  float first=step(2.46f,3.f,stage.t)*step(5.93f,5.27f,stage.t);
  float second=step(6.93f,7.47f,stage.t)*step(10.7f,9.84f,stage.t);
  if(first+second<.01f)return direct;
  int span=int(ceilf(scale*(3.91f*second+2.87f*first+.38f)));
  if(x<span||x>=w-span||y<span||y>=h-span)return direct;
  int i=y*w+x;
  float near=liquid[i].z,far=near,r=liquid[i].coc;
  auto probe=[&](int index){
   const auto& e=liquid[index];
   near=max(near,e.z);far=min(far,e.z);r=max(r,e.coc);
  };
  probe(i+span);probe(i-span);probe(i+span*w);probe(i-span*w);
  if(near<z+16||far>z-.3f||near-far<33)return direct;
  float radius=min(float(span),1.39f*r+.41f*scale);
  if(radius<1.1f)return direct;
  // Stratified aperture samples. Sampling the actual liquid depths
  // preserves contact exactly at a slowly varying waterline.
  float xSum=0,weight=0;
  constexpr V disc[]={{1,0,0},{.92388f,.382683f,0},{.707107f,.707107f,0},{.382683f,.92388f,0},
                       {0,1,0},{-.382683f,.92388f,0},{-.707107f,.707107f,0},{-.92388f,.382683f,0}};
  for(int ring=0;ring<3;++ring){
   float rr=radius*(ring==0?.36f:ring==1?.661f:.937f);
   for(int j=0;j<8;++j){
    int offset=int(roundf(disc[j].x*rr))+int(roundf(disc[j].y*rr))*w;
    xSum+=(liquid[i+offset].z<z)+(liquid[i-offset].z<z);
    weight+=2;
   }
  }
  float strength=step(33,83,near-far)*clamp(first+second);
  return mix(direct,(xSum+direct)/(weight+1),strength);
 }
 void draw(const HullMesh& shape,const Pose& ship,Exposure& exposure){
  Shadow shadow(ship,shape,ss>1,shutter);
  MirrorHull mirror(shape);
  Glaze reflection(ship,shadow,mirror);
  int width=lens.w/ss,height=lens.h/ss;
  for(int y=max(0,int((ship.y-62)*stage.zoom));y<min(height,int((ship.y+158)*stage.zoom));y++){
   float v=(y+.5f)/stage.zoom;
   for(int x=max(0,int((ship.x-reflection.radius)*stage.zoom));x<min(width,int((ship.x+reflection.radius)*stage.zoom));x++){
    auto& e=liquid[x+y*width];
    if(e.n.y>0)reflection.tint(unview(V((x+.5f)/stage.zoom,v,e.z)),e);
   }
  }
  // Bounding in the finder is exact for these orthographically projected
  // triangles. Restrict the fine depth buffer to the portion of the frame
  // actually covered by this vessel, including its outstretched braces.
  float left=lens.w-1.f,top=lens.h-1.f,right=0,bottom=0;
  auto extent=[&](V world){
   auto q=lens(world);
   left=min(left,q.x);right=max(right,q.x);
   top=min(top,q.y);bottom=max(bottom,q.y);
  };
  for(const auto& vertex:shape.vertices)extent(vertex.p);
  int x0=max(0,int(left/ss)-1),x1=min(width,int(right/ss)+2);
  int y0=max(0,int(top/ss)-1),y1=min(height,int(bottom/ss)+2);
  if(x1<=x0||y1<=y0)return;
  int pitch=(x1-x0)*ss,lines=(y1-y0)*ss;
  V corner(float(x0*ss),float(y0*ss),0);
  samples.assign(size_t(pitch)*lines,Hit{-1e7f,0,0,0});
  // Resolve geometry first. Layered ratlines, bevels and hidden undersides
  // only pay for a light integral at visible sub-pixels.
  vector<V> projected(shape.vertices.size());
  for(size_t i=0;i<projected.size();i++)projected[i]=lens(shape.vertices[i].p)-corner;
  auto emit=[&](V A,V B,V C,uint32_t id){
   raster(A,B,C,pitch,lines,[&](int i,float l,float m,float z){
    auto& hit=samples[i];
    if(z>hit.z)hit={z,l,m,id};
   });
  };
  uint32_t id=0;
  for(auto& f:shape.panels){
   V A=projected[f.a],B=projected[f.b],C=projected[f.c],D=projected[f.d];
   emit(A,B,C,id++);emit(C,D,A,id++);
  }
  float weight=1.f/(ss*ss);
  for(int y=y0;y<y1;y++)for(int x=x0;x<x1;x++){
   int i=y*width+x;
   V color;float cover=0,radius=0;
   float wet=0,meniscus=0,pupil=-1,pupilZ=-1;
   bool cached=false,thin=false;
   Illumination illumination{};
   V center,orientation;
   for(int j=0;j<ss;++j){
    auto line=samples.data()+((y-y0)*ss+j)*pitch+(x-x0)*ss;
    for(int k=0;k<ss;++k){
     auto& h=line[k];
     if(h.z<-1e6f)continue;
     float depth=liquid[i].z-h.z;
     if(pupil<0||abs(pupilZ-h.z)>1.84f){
      pupil=crestVisibility(x,y,width,height,h.z,depth<0?1.f:0.f);
      pupilZ=h.z;
     }else if(abs(depth)<2.f)pupil=depth<0?1.f:0.f;
     if(pupil<.001f){
      // The thinning skin is partially transparent immediately above
      // the hull. Its refracted underside appears as a wet dark seam.
      if(depth<26&&liquid[i].n.y>0) {
       wet+=step(25.6f,.73f,depth);
       meniscus+=step(1.97f,.31f,depth);
      }
      continue;
     }
     const auto f=shape.face(h.triangle);
     auto &a=f.a,&b=f.b,&c=f.c;
     V n=unit(a.n+(b.n-a.n)*h.l+(c.n-a.n)*h.m);
     if(dot(n,eye)<0)n=-n;
     V p=a.p+(b.p-a.p)*h.l+(c.p-a.p)*h.m;
     float u=a.u+(b.u-a.u)*h.l+(c.u-a.u)*h.m;
     float v=a.v+(b.v-a.v)*h.l+(c.v-a.v)*h.m;
     bool cloth=f.mat.type>=pirate&&f.mat.type<=tarnished;
     // Smooth, continuously covered surfaces share their incident
     // irradiance over the sensor pixel. Texture, silhouette coverage,
     // reflected direction and focus are sampled separately at every hit.
     if(!cached||cloth!=thin||sq(h.z-center.z)>.14f||dot(n,orientation)<.996f){
      illumination=shadow.light(p,n,cloth);
      center.z=h.z;orientation=n;thin=cloth;cached=true;
     }
     const auto& light=illumination;
     V pigment=paint(n,u,v,f.mat,light.visibility,stage.t,ship.silver);
     V surface=lightReturn(pigment,n,p,ship.origin,f.mat,light,cloth);
     color+=surface*pupil;
     radius+=focalBlur(ship,p)*pupil;cover+=pupil;
    }
   }
   if(wet>0){
    auto& surface=liquid[i];
    float penetration=wet*weight*clamp(.25f+.76f*surface.foam);
    V absorb=V(.48f,.54f,.61f);
    surface.c*=V(1)-absorb*penetration;
    surface.c+=V(49,43,39)*(meniscus*weight*step(.31f,.87f,surface.n.x));
   }
   exposure.film[i]={color*weight,cover*weight};
   exposure.radius[i]=cover>0?radius/cover:0;
  }
 }
};
} // namespace wake
