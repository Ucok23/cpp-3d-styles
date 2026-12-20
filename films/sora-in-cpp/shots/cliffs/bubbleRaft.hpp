#pragma once
// Persistent air coverage in the pocket behind the breaker. Material
// displacement alone cannot represent the stretched and torn boundaries of
// a patch of foam. This finer grid carries the bubble mass separately.
struct Raft {
 static constexpr float x0=-142.f,y0=126.f;
 static constexpr float resolution=3.f,dt=1.f/30;
 static constexpr int W=846,H=612;
 vector<float> mass,next;
 Raft():mass(W*H),next(W*H){
  // The previous wave has broken against the western wall. The opening
  // state consists of overlapping sheets and air left in their margins.
  // These are stirred for 50 steps before the first exposure.
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   float x=x0+i/resolution,y=y0+j/resolution;
   float whirl=fb(.084f*x-.042f*y,.16f*y,4);
   float cross=fb(.169f*y+.038f*x,.117f*x,4);
   float u=.89f*x+.43f*y+1.87f*whirl;
   float v=-.43f*x+.89f*y+1.76f*cross;
   float swell=fb(.16f*u,.34f*v,4);
   float crease=fb(.36f*u+.37f*cross,.54f*v+.47f*swell,4);
   float rip=fb(.63f*u+.31f*swell,1.09f*v+.31f*whirl,3);
   float fold=fb(.171f*v+.24f*crease,.22f*u+.57f*cross,4);
   float canopy=bell((swell+.33f*crease+.13f*rip)/.25f);
   float braid=bell((fold-.31f*crease+.23f*rip)/.18f);
   float lamina=.26f+.31f*canopy+.26f*braid+.27f*whirl+.31f*crease+.24f*rip;
   lamina+=.09f*gate(x,-126,22,23)*gate(y,165,231,13);
   mass[j*W+i]=sat(lamina);
  }
  next=mass;
 }
 static float cubic4(const float* a,float t){
  return spline(a[-1],a[0],a[1],a[2],t);
 }
 // A limited cubic backtrace retains narrow streaks. Restrict each
 // intermediate overshoot to the old mass range in its surrounding cell.
 float interpolate(const float* a,float x,float y)const{
  float lo=min(min(a[0],a[W]),min(a[1],a[1+W]));
  float hi=max(max(a[0],a[W]),max(a[1],a[1+W]));
  float f=spline(cubic4(a-W,x),cubic4(a,x),cubic4(a+W,x),cubic4(a+2*W,x),y);
  return min(hi,max(lo,f));
 }
 void advance(const Transport& flow){
  constexpr int offsetX=int((x0-Transport::x0)*Transport::inv);
  // y0 lies half a coarse grid cell above row 64.
  constexpr int offsetY=int((y0-Transport::y0)*Transport::inv);
  constexpr int stride=Transport::w;
  static_assert(Transport::inv*2==resolution);
  for(int j=3;j<H-3;j++)for(int i=3;i<W-3;i++){
   int k=i+j*W;
   int n=(i>>1)+offsetX+((j+1)/2+offsetY)*stride;
   const V* v=flow.current.data()+n;
   float fx=(i&1)*.5f,fy=((j+1)&1)*.5f;
   V velocity=mix(mix(v[0],v[1],fx),mix(v[stride],v[stride+1],fx),fy);
   V gx=mix(v[1]-v[0],v[stride+1]-v[stride],fy);
   V gy=mix(v[stride]-v[0],v[stride+1]-v[1],fx);
   float dive=(gx.x+gy.y)*Transport::inv;
   float tension=(fabsf(gx.x-gy.y)+fabsf(gx.y+gy.x))*Transport::inv;
   float dx=max(-1.57f,min(1.57f,-velocity.x*resolution*dt));
   float dy=max(-1.57f,min(1.57f,-velocity.y*resolution*dt));
   int a=int(floorf(dx)),b=int(floorf(dy));
   float old=interpolate(mass.data()+k+a+b*W,dx-a,dy-b);
   float shrink=1.f-.38f*dt*min(2.94f,max(-2.94f,dive));
   float drain=.9988f-.0021f*sat(tension*.43f);
   float concentration=old*mix(1.f,shrink,1-.49f*old)*drain;
   float born=.052f*velocity.z*sat(.47f+.61f*tension);
   born+=.021f*sat(-dive-.91f)*sat(tension*.71f);
   next[k]=sat(concentration+born*(1-concentration));
  }
  std::swap(mass,next);
 }
 float sample(float x,float y)const{
  float u=(x-x0)*resolution,v=(y-y0)*resolution;
  if(u<4||v<4||u>=W-5||v>=H-5)return .35f;
  int i=int(u),j=int(v);
  const float* a=mass.data()+i+j*W;
  return mix(mix(a[0],a[1],u-i),mix(a[W],a[W+1],u-i),v-j);
 }
};
