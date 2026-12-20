#pragma once
// A little CPU portrait renderer. All distances are in half-HD portrait units.
// Positive z points toward the lens. The camera is weak perspective at portrait distance.
#include <array>
#include <algorithm>
#include <vector>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <chrono>
#include <cassert>
#include "performance.h"
using std::array;
using std::vector;
using std::min;
using std::max;
constexpr float pi=3.14159265359f,tau=2*pi,d2r=pi/180;
inline float sat(float a){return std::max(0.f,std::min(1.f,a));}
inline float sat8(float a){return std::max(0.f,std::min(255.f,a));}
inline float sq(float a){return a*a;}
inline float ss(float a){a=sat(a);return a*a*(3-2*a);}
inline float smooth(float a,float b,float x){return ss((x-a)/(b-a));}
inline float gate(float a,float b,float edge,float x){return smooth(a-edge,a,x)*smooth(b+edge,b,x);}
inline float bell(float a){return expf(-a*a);}
inline float g(float x,float y,float cx,float cy,float rx,float ry){
 return expf(-sq((x-cx)/rx)-sq((y-cy)/ry));
}
inline float fract(float a){return a-floorf(a);}
template<typename A> inline A mix(A a,A b,float k){return a+(b-a)*k;}
template<typename T> inline T cub(T a,T b,T c,T d,float u){
 return b+((c-a)+((a*2.f-b*5.f+c*4.f-d)+((b-c)*3.f+d-a)*u)*u)*(.5f*u);
}
template<typename T,int N> inline T spline(const T (&a)[N],float u,bool loop=false){
 u=loop?(u-floorf(u))*N:sat(u)*(N-1);
 int i=int(u);
 auto k=[&](int j){return loop?a[(j+N)%N]:a[max(0,min(N-1,j))];};
 return cub(k(i-1),k(i),k(i+1),k(i+2),u-i);
}
template<size_t N> inline float curve(const float (&a)[N][2],float x){
 if(x<=a[0][0])return a[0][1]; if(x>=a[N-1][0])return a[N-1][1];
 size_t i=1;while(i<N-1&&x>a[i][0])++i;
 const float*t=a[i-1],*v=a[i],*l=a[i>1?i-2:0],*r=a[i<N-1?i+1:N-1];
 float d=v[0]-t[0],u=(x-t[0])/d;
 return mix(t[1],v[1],ss(u))+d*u*(1-u)*((1-u)*(v[1]-l[1])/(v[0]-l[0])-u*(r[1]-t[1])/(r[0]-t[0]));
}
struct V {
 float x=0,y=0,z=0;
 constexpr V()=default;
 constexpr V(float x,float y,float z):x(x),y(y),z(z){}
 static constexpr V all(float t){return V(t,t,t);}
 constexpr V operator+(V a)const{return {x+a.x,y+a.y,z+a.z};}
 constexpr V operator-(V a)const{return {x-a.x,y-a.y,z-a.z};}
 constexpr V operator-()const{return {-x,-y,-z};}
 constexpr V operator*(float k)const{return {x*k,y*k,z*k};}
 constexpr V operator*(V a)const{return {x*a.x,y*a.y,z*a.z};}
 constexpr V operator/(float k)const{return *this*(1/k);}
 V&operator+=(V a){return *this=*this+a;}
 V&operator-=(V a){return *this=*this-a;}
 V&operator*=(float k){return *this=*this*k;}
 V&operator*=(V a){return *this=*this*a;}
};
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V unit(V a){return a/sqrtf(1e-16f+dot(a,a));}
inline V limit(V c){return {sat8(c.x),sat8(c.y),sat8(c.z)};}
inline uint32_t scramble(uint32_t k){k^=k>>16;k*=0x7feb352d;k^=k>>15;k*=0x846ca68b;k^=k>>16;return k;}
inline float randCell(int i,int j,int k=0){return (scramble(i*3572329u+j*128401817u+k*2176838333u)>>8)*(1.f/8388608.f)-1.f;}
inline float noise(float x,float y,unsigned seed=0){
 int i=int(floorf(x)),j=int(floorf(y));float a=ss(x-i),b=ss(y-j);
 return mix(mix(randCell(i,j,seed),randCell(i+1,j,seed),a),mix(randCell(i,j+1,seed),randCell(i+1,j+1,seed),a),b);
}
inline float noise(float x,float y,float r,unsigned seed){return noise(x/r,y/r,seed);}
struct Rand {
 uint32_t state;
 Rand(uint32_t s):state(s){}
 inline float u(){state^=state<<13;state^=state>>17;state^=state<<5;return (state>>8)*(1.f/16777216.f);}
 inline float bipolar(){return 2*u()-1;}
 inline float normal(){return (u()+u()+u()+u()-2)*1.73f;}
 inline float range(float a,float b){return mix(a,b,u());}
};
// Meshed surface sample. gain measures added warm light as the head turns into it.
struct Sample{ V p,c;float gain=0;};
struct Pixel {V p,c;};
struct Grid{
 int nx=0,ny=0;
 vector<Sample> samples;
 Grid()=default;
 template<class F>Grid(int a,int b,const F&fn):nx(a),ny(b),samples((a+1)*(b+1)){
  for(int y=0;y<=b;y++)for(int x=0;x<=a;x++)at(x,y)=fn(x/float(a),y/float(b));
 }
 Sample&at(int x,int y){return samples[y*(nx+1)+x];}
 template<class F>void shadeNormals(const F&fn){
  for(int y=0;y<=ny;y++)for(int x=0;x<=nx;x++){
   V u=at(min(nx,x+1),y).p-at(max(0,x-1),y).p,v=at(x,min(ny,y+1)).p-at(x,max(0,y-1)).p;
   V n=unit(cross(u,v));if(n.z<0)n=-n;
   fn(at(x,y),n,x/float(nx),y/float(ny));
  }
 }
};
struct Fiber{
 V a,b,color;
 float width,alpha,gain;
 // Each endpoint carries its arclength fraction. Adjacent segments use
 // the same value at their joint even when the root lags behind the tip.
 float root,tip;
};
struct Model{
 vector<Grid> sheets;
 vector<Fiber> hairs;
 template<class F>Grid&mesh(int a,int b,const F&f){sheets.emplace_back(a,b,f);return sheets.back();}
 void hair(V a,V b,V color,float width,float alpha=1,float gain=0,float root=0,float tip=0){
  hairs.push_back({a,b,color,width,alpha,gain,root,tip});
 }
 template<class F>void filament(int n,V c,float w,float alpha,const F&path,float gain=0){
  V p=path(0.f);for(int i=1;i<=n;i++){float t=i/float(n);V q=path(t);
   hair(p,q,c,w*(1-.58f*t*t),alpha*(1-.42f*t*t),gain,(i-1)/float(n),t);p=q;
  }
 }
};
#include "actor.h"
#include "carriage.h"
struct Action : Acting {
 Carriage carriage;
 float f,x,y,yaw,pitch,roll,scale,sun;
 V rotX,rotY,rotZ,offset;
 // Delayed secondary response of soft tissue and unconstrained hair.
 float malar=0,orbital=0,lowerFace=0,downjaw=0,browLift=0;
 float whiskerLag=0,partLag=0;
 V napeLag,templeLag,beardLag,flyLag,cuffLag;
 static Cue evaluate(float f){
  f=std::clamp(f,0.f,599.f);
  int i=1,N=std::size(blocking);while(i<N-1&&f>blocking[i].f)i++;
  const Cue a=blocking[max(0,i-2)],b=blocking[i-1],c=blocking[i],d=blocking[min(i+1,N-1)];
  const float l=c.f-b.f,u=sat((f-b.f)/l);
  auto value=[&](float Cue::*v){
   return mix(b.*v,c.*v,ss(u))+l*u*(1-u)*((1-u)*(c.*v-a.*v)/(c.f-a.f)-u*(d.*v-b.*v)/(d.f-b.f));
  };
  return {f,value(&Cue::x),value(&Cue::y),value(&Cue::turn),value(&Cue::tilt),value(&Cue::roll),value(&Cue::scale)};
 }
 void relax(){
  Acting previous(std::max(0.f,f-1.35f)),older(std::max(0.f,f-3.54f));
  float catchup=.18f*blink+.41f*previous.blink+.19f*older.blink;
  orbital=catchup+.67f*focus+.31f*smile;
  malar=.51f*cheek+.35f*previous.cheek+.14f*older.cheek;
  lowerFace=.44f*smile+.4f*previous.smile+.16f*older.smile;
  downjaw=.69f*part+.24f*previous.part+.07f*older.part;
  browLift=.69f*brow+.29f*previous.brow+.02f*older.brow;
  whiskerLag=previous.lipLift-lipLift;
  partLag=previous.part-part;
  Cue current=evaluate(f),near=evaluate(f-1.7f),far=evaluate(f-4.6f);
  carriage.local(current);Carriage(f-1.7f).local(near);Carriage(f-4.6f).local(far);
  auto speed=[&](float Cue::*v){
   return .79f*(current.*v-near.*v)/1.7f+.21f*(near.*v-far.*v)/2.9f;
  };
  auto acceleration=[&](float Cue::*v){
   return ((current.*v-near.*v)/1.7f-(near.*v-far.*v)/2.9f)*.5f;
  };
  float turn=speed(&Cue::turn)*d2r,forward=speed(&Cue::tilt)*d2r,rollSpeed=speed(&Cue::roll)*d2r;
  float twist=acceleration(&Cue::turn)*d2r,tip=acceleration(&Cue::tilt)*d2r,bend=acceleration(&Cue::roll)*d2r;
  auto drag=[&](V r,float response){
   V rate{turn*r.z-rollSpeed*r.y,r.z*forward+rollSpeed*r.x,-turn*r.x-forward*r.y};
   V accel{twist*r.z-bend*r.y,r.z*tip+bend*r.x,-twist*r.x-tip*r.y};
   V tension=rate*(-response*.72f)+accel*(-response*response*1.43f);
   tension.x-=response*.17f*acceleration(&Cue::x);
   tension.y-=response*.26f*acceleration(&Cue::y);
   return tension;
  };
  napeLag=drag({-264,85,-238},1.24f);
  templeLag=drag({-174,14,-118},.57f);
  beardLag=drag({28,235,-51},.92f);
  // Integrate the driven first bending mode over the previous half
  // second. Relative acceleration sets the inertial load. Drag is from
  // the velocity in room coordinates, independent of camera sway. No
  // history buffer is needed, including at arbitrary frame boundaries.
  struct Oscillator {
   V at;
   float frequency,damping,drag;
   V p{},v{};
   V position(const Cue&c)const{
    float w=c.turn*d2r,t=c.tilt*d2r,r=c.roll*d2r;
    float x=at.x*cosf(w)+at.z*sinf(w);
    float z=at.z*cosf(w)-at.x*sinf(w);
    float y=at.y*cosf(t)+z*sinf(t);
    return V{x*cosf(r)-y*sinf(r)+.52f*c.x,y*cosf(r)+x*sinf(r)+.68f*c.y,
             z*cosf(t)-at.y*sinf(t)+74.f*(c.scale-1)};
   }
   void advance(const Cue&lo,const Cue&now,const Cue&hi){
    V a=position(lo),b=position(now),c=position(hi);
    V velocity=c-a,accel=(c+a-b*2)*4;
    float w=frequency*tau/30.f;
    V load=accel*(-.73f)-velocity*drag;
    v+=(load-p*(w*w)-v*(2*damping*w))*.5f;
    p+=v*.5f;
   }
   V displacement(float bound)const{
    return p/sqrtf(1+dot(p,p)/(bound*bound));
   }
  };
  Oscillator hair{{-278,69,-238},2.81f,.68f,.18f};
  Oscillator ends{{-339,54,-251},2.13f,.61f,.17f};
  Oscillator temple{{-195,-45,-126},4.56f,.71f,.14f};
  Oscillator beard{{11,272,-53},3.91f,.73f,.16f};
  Oscillator lapel{{-309,231,-256},2.17f,.76f,.07f};
  auto cue=[](float time){
   Cue c=evaluate(time);
   Carriage(time).local(c);
   return c;
  };
  Cue lo=cue(f-20.5f),now=cue(f-20.f);
  for(int k=1;k<=40;k++){
   Cue hi=cue(f-20.f+k*.5f);
   hair.advance(lo,now,hi);ends.advance(lo,now,hi);
   temple.advance(lo,now,hi);beard.advance(lo,now,hi);lapel.advance(lo,now,hi);
   lo=now;now=hi;
  }
  napeLag=mix(napeLag,hair.displacement(6.3f),.74f);
  templeLag=mix(templeLag,temple.displacement(2.4f),.71f);
  beardLag=mix(beardLag,beard.displacement(3.1f),.72f);
  flyLag=ends.displacement(8.8f)-napeLag;
  cuffLag=lapel.displacement(6.1f);
  eyeX+=.10f*(eyeX-previous.eyeX);
  eyeY+=.14f*(eyeY-previous.eyeY);
 }
 explicit Action(float f,float staging=0):Acting(f),carriage(f),f(f){
  Cue position=evaluate(f);carriage.view(position);
  x=position.x;y=position.y;yaw=(position.turn+staging)*d2r;
  pitch=position.tilt*d2r;roll=position.roll*d2r;scale=position.scale;
  relax();
  float cw=cosf(yaw),sw=sinf(yaw),ct=cosf(pitch),st=sinf(pitch),cr=cosf(roll),sr=sinf(roll);
  rotX={cw*cr+sw*st*sr,-ct*sr,sw*cr-cw*st*sr};
  rotY={cw*sr-sw*st*cr,ct*cr,sw*sr+cw*st*cr};
  rotZ={-sw*ct,-st,cw*ct};
  offset=V(530+x,180+y,0)-rotate({530,180,0});
  sun=smooth(-.1f,.31f,yaw)*.94f-.12f;
 }
 V rotate(V p)const{return V(dot(rotX,p),dot(rotY,p),dot(rotZ,p))*scale;}
 V project(V p)const{return rotate(p)+offset;}
 // Muscle recruitment is local to the face. Regions let the lip and
 // beard fibres follow the mandible while the moustache stays on the maxilla.
 V move(V p,int region=0)const{
  if(p.x<292||p.x>713||p.y<20||p.z< -220)return p;
  float x=p.x,y=p.y;
  if(y<182){
   float browArea=gate(485,694,39,x)*gate(103,132,24,y);
   float pinch=smooth(510,588,x)*smooth(695,637,x);
   p.x+=browArea*pinch*browPinch*(x<611?1.9f:-1.3f);
   p.y-=browLift*browArea;
   float frontalis=gate(463,643,55,x)*gate(49,93,31,y);
   p.y-=frontalis*(.49f*browLift+.72f*lift-.61f*browPinch);
   p.x-=frontalis*.75f*browPinch;
   float band=gate(491,642,55,x)*gate(43,75,32,y);
   float pinchBrow=gate(556,598,36,x)*gate(85,119,19,y);
   float contract=.27f*lift+.81f*browLift-.68f*browPinch;
   p.y+=band*(.83f*contract)*smooth(128,43,y);
   p.z+=band*(.72f*browPinch+.39f*browLift);
   p.z+=pinchBrow*(.51f*lift+.88f*browPinch);
   p.x-=pinchBrow*.82f*contract;
   p.z+=browArea*browPinch*(1+2*pinch);
  }
  if(y>142&&y<338){
   float cheekZone=gate(391,502,50,x)*gate(215,259,54,y);
   float rounded=gate(458,486,48,x)*gate(225,254,37,y);
   float squint=orbital*gate(413,472,37,x)*gate(185,211,29,y);
   float carry=.62f*malar+.34f*focus+.41f*blink;
   p.x-=carry*rounded*1.57f+1.97f*squint;
   p.y-=carry*rounded*3.56f+2.49f*squint;
   p.z+=carry*rounded*6.13f+2.71f*squint;
   float loose=gate(417,456,49,x)*gate(254,292,47,y);
   p.x+=1.82f*loose*carry;
   p.z+=3.23f*loose*carry;
   float temple=gate(410,447,44,x)*gate(167,197,23,y);
   float farMalar=gate(655,688,19,x)*gate(194,245,39,y);
   p.y-=malar*(6.38f*cheekZone+2.72f*farMalar)+2.9f*orbital*temple;
   p.x-=malar*(3.58f*cheekZone+.65f*temple);
   p.z+=malar*(6.77f*cheekZone+2.45f*farMalar)+2.3f*orbital*temple;
   float orbit=gate(454,519,39,x)*gate(168,194,19,y);
   p.y-=orbit*(.67f*orbital+.81f*malar);
   p.z+=orbit*(1.3f*orbital+.51f*blink);
   float fold=x+1.04f*(y-294)-519-.0034f*sq(y-299);
   float ridge=gate(-21,2,16,fold)*gate(264,316,21,y);
   p.x-=2.2f*malar*ridge;
   p.y-=2.7f*malar*ridge;
   p.z+=6.4f*malar*ridge;
   if(y>246){
    float alar=gate(556,611,21,x)*gate(272,295,23,y);
    p.x-=alar*(1.33f*smile+.66f*breath);
    p.y-=alar*(1.56f*smile+.25f*breath);
    p.z+=alar*(.6f*breath+.51f*smile);
   }
  }
  if(y>264&&x>391){
   float oral=gate(492,647,85,x)*smooth(269,354,y);
   float leftCorner=smooth(550,488,x),rightCorner=smooth(598,640,x);
   float corners=leftCorner+.80f*rightCorner;
   float lowerJaw=region==1?0.f:(region==2?1.f:smooth(364,378,y));
   float muscular=oral*smooth(466,384,y);
   float protrude=gate(545,617,42,x)*oral;
   if(region==1){
    float taper=smooth(614,669,x)*smooth(294,321,y);
    p.x-=taper*(8.4f+4.2f*focus);
    p.y+=1.3f*gate(485,573,42,x)*gate(299,316,26,y);
    p.y+=.31f*gate(527,604,41,x)*smooth(331,366,y);
    p.y-=1.74f*part*gate(571,641,26,x)*gate(352,362,22,y);
    p.y-=1.64f*gate(579,624,17,x)*smooth(330,364,y);
    p.y+=gate(534,608,28,x)*smooth(333,366,y)*(1.46f-.94f*part);
    p.x-=2.1f*gate(513,622,42,x)*smooth(297,347,y);
    p.x-=1.04f*gate(487,622,41,x)*gate(323,362,18,y);
    // Keep the hanging whiskers in contact with the near cheek when the
    // mandible drops. Only the roots immediately over the seam follow it.
    p.y+=gate(491,554,32,x)*smooth(313,372,y)*(2.25f+3.52f*part);
    p.z-=2.23f*taper;
   }
   float lift=lipLift*2.52f+smile*corners*6.71f;
   // A resting downward pull at both corners of the mouth. The far
   // corner is foreshortened and needs a stronger turn. Lip, cheek and
   // the attached moustache follow the same local muscle contraction.
   float mouthBand=gate(357,389,38,y);
   float nearPull=smooth(584,525,x)*smooth(479,521,x);
   float farPull=smooth(569,641,x)*smooth(691,646,x);
   lift-=mouthBand*(6.9f*nearPull+12.1f*farPull)*(.81f+.19f*lowerFace);
   // The centre of the mouth sits higher inside the muzzle on the
   // foreshortened side. Continue downwards into both cheek folds.
   float inset=gate(554,613,40,x)*gate(353,390,38,y);
   lift+=inset*(3.35f+4.6f*smooth(552,608,x))*(1-.34f*part);
   if(region==1){
    p.y-=gate(548,619,36,x)*smooth(330,364,y)*(2.01f+.93f*part);
    p.y+=smooth(611,646,x)*smooth(332,359,y)*smooth(686,659,x)*6.18f;
   }
   float jawShift=downjaw*(5.15f+.48f*protrude)+1.54f*lowerFace;
   p.x+=muscular*(smile*(3.12f*rightCorner-5.4f*leftCorner)+.83f*lipPush);
   p.y-=muscular*lift;
   p.y+=lowerJaw*(jawShift*oral+muscular*protrude*(3.41f*smile+3.57f*part));
   p.z+=muscular*(lipPush*4.72f+1.36f*smile);
   p.x+=lowerJaw*oral*(1.26f*downjaw-.54f*lowerFace);
   p.z-=lowerJaw*oral*smooth(411,502,y)*(2.87f*downjaw);
   // Mandible rotates about the joint beneath the ear. This carries the
   // chin rearward and down, compressing the near side under the cheek.
   if(lowerJaw>0){
    float flex=smooth(352,461,y);
    float angle=lowerJaw*downjaw*.021f;
    float lever=smooth(302,482,x);
    p.x-=(y-226)*angle*flex*lever;
    p.y+=(x-346)*angle*flex*lever*.81f;
    p.z-=(y-296)*angle*flex*lever*.59f;
    float dent=gate(493,607,41,x)*gate(379,400,26,y);
    p.z-=2.37f*dent*lowerFace;
    p.y+=1.62f*dent*part;
   }
   float v=gate(432,501,32,x)*gate(304,372,32,y);
   p.y-=v*(4.2f*lowerFace+2.47f*focus);
   p.x-=v*(3.41f*lowerFace+1.74f*focus);
  }
  if(region==0&&x<455&&y>279){
   float under=gate(324,373,32,x)*gate(324,414,39,y);
   float throat=gate(342,420,27,x)*gate(367,409,47,y);
   p.x+=6.9f*under+3.2f*throat;
   p.y-=4.4f*under+1.53f*throat;
  }
  return p;
 }
 V comb(V rest,int region=0,float arc=0)const{
  V p=move(rest,region);
  // A first bending mode with zero slope at the follicle. Sufficiently
  // short strands barely move even with a rapid turn of the head.
  float freeTip=arc*arc*(1.55f-.55f*arc);
  if(rest.x<381&&rest.y<347){
   float flutter=smooth(227,149,rest.x)*smooth(143,205,rest.y);
   flutter+=.61f*gate(182,232,26,rest.x)*smooth(223,325,rest.y);
   flutter*=.18f+1.31f*freeTip;
   p+=napeLag*flutter;
   float free=smooth(219,153,rest.x)*gate(153,267,63,rest.y);
   p+=flyLag*(freeTip*free);
   p+=templeLag*(gate(254,343,32,rest.x)*gate(113,242,53,rest.y))*(.1f+1.26f*freeTip);
   if(flutter>.01f){
    float fletch=.53f+.47f*sinf(.042f*rest.y+.031f*rest.x+.034f*f);
    p.y+=flutter*.68f*fletch;
    p.z-=flutter*1.23f*fletch;
   }
  }
  if(rest.x>390&&rest.y>287){
   if(region==1){
    float w=smooth(307,365,rest.y)*gate(474,648,35,rest.x)*(.08f+1.17f*freeTip);
    p.y-=1.12f*w*whiskerLag;
    p.y-=w*(1.38f*part+.67f*downjaw)*gate(536,588,29,rest.x);
    p.x-=w*(1.08f*part+.71f*partLag)*gate(551,617,25,rest.x);
    p.z+=.63f*w*partLag;
    p+=beardLag*(.44f*w);
   }else{
    float w=smooth(344,485,rest.y)*gate(431,653,45,rest.x)*(.14f+1.28f*freeTip);
    p+=beardLag*w;
    p.y+=w*(2.11f*partLag-.91f*whiskerLag);
    p.x-=w*(1.29f*downjaw+.89f*partLag);
   }
  }
  return p;
 }
 V sunlight(V c,float gain)const{return c+V(1,.61f,.26f)*(sun*gain);}
};
struct Canvas{
 int w,h;float mag;
 vector<V> rgb;
 vector<float> zz;
 Canvas(int width):w(width),h(width*9/16),mag(width/960.f),rgb(w*h),zz(w*h){}
 void reset(){std::fill(zz.begin(),zz.end(),-1e6f);}
 V view(V p)const{return {p.x*mag-.5f,p.y*mag-.5f,p.z};}
 inline void triangle(const Pixel&A,const Pixel&B,const Pixel&C){
  V a=A.p,b=B.p,c=C.p;
  int l=max(0,int(ceilf(min(a.x,min(b.x,c.x))))),r=min(w-1,int(floorf(max(a.x,max(b.x,c.x)))));
  if(l>r)return;
  int t=max(0,int(ceilf(min(a.y,min(b.y,c.y))))),e=min(h-1,int(floorf(max(a.y,max(b.y,c.y)))));
  if(t>e)return;
  V u=b-a,v=c-a;float area=u.x*v.y-u.y*v.x;if(fabsf(area)<1e-7f)return;
  float inv=1/area,du=v.y*inv,dv=-u.y*inv,da=-v.x*inv,db=u.x*inv;
  for(int y=t;y<=e;y++){
   float i=(l-a.x)*du+(y-a.y)*da,j=(l-a.x)*dv+(y-a.y)*db;
   for(int x=l;x<=r;x++,i+=du,j+=dv)if(i>=-1e-4f&&j>=-1e-4f&&i+j<=1.0001f){
     float z=a.z+u.z*i+v.z*j;int n=y*w+x;if(z<zz[n])continue;
     zz[n]=z;rgb[n]=A.c*(1-i-j)+B.c*i+C.c*j;
   }
  }
 }
 template<class F>void draw(const Grid&g,const F&project){
  vector<Pixel> a(g.nx+1),b(g.nx+1);
  for(int j=0;j<=g.ny;j++){
   for(int i=0;i<=g.nx;i++){
    Pixel q=project(g.samples[j*(g.nx+1)+i]);q.p=view(q.p);b[i]=q;
    if(i>0&&j>0){triangle(a[i-1],a[i],b[i]);triangle(a[i-1],b[i],b[i-1]);}
   }
   a.swap(b);
  }
 }
 // Analytic coverage for very thin hairs, with per-fragment depth.
 void line(V a,V b,V col,float thick,float alpha){
  a=view(a);b=view(b);float dia=thick*mag;
  bool vertical=fabsf(a.y-b.y)>fabsf(a.x-b.x);
  if(vertical){std::swap(a.x,a.y);std::swap(b.x,b.y);}
  if(a.x>b.x)std::swap(a,b);
  int start=max(0,int(floorf(a.x+.5f))),end=min((vertical?h:w)-1,int(floorf(b.x+.5f)));
  float dx=b.x-a.x,slope=(b.y-a.y)/max(.01f,dx),r=.5f*dia*sqrtf(1+slope*slope);
  for(int i=start;i<=end;i++){
   float f=sat((i-a.x)/max(.01f,dx));float y=mix(a.y,b.y,f),z=mix(a.z,b.z,f);
   float vis=alpha*max(0.f,min(i+.5f,b.x)-max(i-.5f,a.x));
   int y0=max(0,int(ceilf(y-r-.5f))),y1=min((vertical?w:h)-1,int(floorf(y+r+.5f)));
   for(int j=y0;j<=y1;j++){
    const float k=vis*max(0.f,min(j+.5f,y+r)-max(j-.5f,y-r));int n=vertical?i*w+j:j*w+i;
    if(z<zz[n]-.75f||k<=0)continue;
    rgb[n]=mix(rgb[n],col,sat(k));if(k>.32f)zz[n]=max(zz[n],z);
   }
  }
 }
 // Sort camera-space fibre segments backwards in depth. A coverage
 // sample is a partial occultation. Even thin hairs can darken a bright
 // mass behind them. Add their light before the camera tone response.
 void combed(const Model&m,const Action&a){
  if(m.hairs.empty())return;
  const int N=int(m.hairs.size());
  constexpr int bins=4096;
  int ends[bins]{};
  vector<uint16_t> depths(N);
  int lowX=w,highX=-1,lowY=h,highY=-1;
  for(int i=0;i<N;i++){
   const Fiber&f=m.hairs[i];
   V mid=(f.a+f.b)*.5f;
   V q=view(a.project(mid));
   float span=(fabsf(f.a.x-f.b.x)+fabsf(f.a.y-f.b.y)+fabsf(f.a.z-f.b.z))*.61f+f.width+1.5f;
   int r=int(mag*span)+3;
   lowX=min(lowX,int(q.x)-r);highX=max(highX,int(q.x)+r);
   lowY=min(lowY,int(q.y)-r);highY=max(highY,int(q.y)+r);
   int bucket=std::clamp(int(3072.f+q.z*4.f),0,bins-1);
   depths[i]=bucket;
   ++ends[bucket];
  }
  for(int k=1;k<bins;k++)ends[k]+=ends[k-1];
  vector<int>order(N);
  for(int i=N-1;i>=0;i--)order[--ends[depths[i]]]=i;
  lowX=max(0,lowX);lowY=max(0,lowY);
  highX=min(w-1,highX);highY=min(h-1,highY);
  if(lowX>highX||lowY>highY)return;
  auto lift=[](V x){return x*(V::all(1.f)+x*.0053f);};
  auto toe=[](float x){return (sqrtf(max(.01f,1+.0212f*x))-1)/.0106f;};
  for(int y=lowY;y<=highY;y++)for(int x=lowX;x<=highX;x++)rgb[y*w+x]=lift(rgb[y*w+x]);
  for(int i:order){
   const auto&f=m.hairs[i];
   V c=lift(a.sunlight(f.color,f.gain));
   line(a.project(f.a),a.project(f.b),c,f.width,f.alpha);
  }
  for(int y=lowY;y<=highY;y++)for(int x=lowX;x<=highX;x++){
   V&c=rgb[y*w+x];
   c={toe(c.x),toe(c.y),toe(c.z)};
  }
 }
 void paint(const Model&m,const Action&a,bool rigid=false,int region=0){
  for(auto&g:m.sheets){
   draw(g,[&](const Sample&s){return Pixel{a.project(rigid?s.p:a.move(s.p,region)),a.sunlight(s.c,s.gain)};});
  }
  if(rigid && m.hairs.size()>3000){combed(m,a);return;}
  for(auto&h:m.hairs)line(a.project(rigid?h.a:a.comb(h.a,region,h.root)),a.project(rigid?h.b:a.comb(h.b,region,h.tip)),a.sunlight(h.color,h.gain),h.width,h.alpha);
 }
};
// Physical tube with a rounded cross section. Paths and profiles live in 3D.
template<class Path,class Material>Grid&tube(Model&m,int n,int rings,const Path&path,const Material&mat){
 return m.mesh(n,rings,[&](float t,float v){
  V center=path(t),tangent=unit(path(min(1.f,t+.002f))-path(max(0.f,t-.002f)));
  V perp=unit(cross(V(0,0,1),tangent)),up=unit(cross(tangent,perp));
  V normal=perp*cosf(tau*v)+up*sinf(tau*v);
  auto [r,color]=mat(t,center,normal);
  return Sample{center+normal*r,color};
 });
}
