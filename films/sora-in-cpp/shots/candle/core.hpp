// Candle study. World units project to two pixels at delivery resolution.
// Screen right is +x, down +y, toward the lens +z. A long lens keeps
// perspective very shallow. The set is pitched slightly away from the camera.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <chrono>
#include <string>
#include <functional>
using std::vector;
using std::min;
using std::max;
using std::abs;
constexpr float pi=3.14159265358979323846f, tau=2*pi, deg=pi/180;
inline float sq(float a) {return a*a;}
inline float sat(float a){return min(1.f,max(0.f,a));}
inline float smooth(float t){t=sat(t);return t*t*(3-2*t);}
inline float s(float a, float b, float x){return smooth((x-a)/(b-a));}
inline float bell(float x){return expf(-x*x);}
inline float spot(float x,float y){return expf(-x*x-y*y);}
inline float spow(float x,float p){return copysignf(powf(abs(x),p),x);}
inline float rad(float x,float y){return sqrtf(x*x+y*y);}
inline float cap(float x){return sqrtf(sat(1-x*x));}
inline float hemi(float x,float y){return sqrtf(sat(1-x*x-y*y));}
inline float wrap(float a){return a-tau*floorf(a/tau+.5f);}
template<class T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
template<class T> inline T curve(T a,T b,T c,T d,float t) {
 return mix(mix(mix(a,b,t),mix(b,c,t),t),mix(mix(b,c,t),mix(c,d,t),t),t);
}
template<class T> inline T spline(T a,T b,T c,T d,float t) {
 return b+((c-a)+((a*2.f-b*5.f+c*4.f-d)+(b*3.f-a-c*3.f+d)*t)*t)*(.5f*t);
}
struct V{
 float x=0,y=0,z=0;
 constexpr V()=default;
 constexpr V(float a,float b,float c):x(a),y(b),z(c){}
 constexpr explicit V(float a):x(a),y(a),z(a){}
 V operator-()const{return {-x,-y,-z};}
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator*(float b)const{return {x*b,y*b,z*b};}
 V operator/(float b)const{return *this*(1.f/b);}
 V& operator+=(V b){return *this=*this+b;}
 V& operator-=(V b){return *this=*this-b;}
 V& operator*=(float b){return *this=*this*b;}
};
inline V operator*(float a, V b){return b*a;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float len2(V a){return dot(a,a);}
inline float len(V a){return sqrtf(len2(a));}
inline V norm(V a){return a*(1.f/sqrtf(1.e-16f+len2(a)));}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline V onPlane(V a,V n){return a-n*dot(a,n);}
inline V perpendicular(V n) {return norm(cross(abs(n.y)<.8f?V(0,1,0):V(0,0,1),n));}
inline float max3(V a){return max(a.x,max(a.y,a.z));}
inline V clamp0(V a){return {max(0.f,a.x),max(0.f,a.y),max(0.f,a.z)};}
inline V sqrtv(V a){return {sqrtf(a.x),sqrtf(a.y),sqrtf(a.z)};}
inline V power(V c){c=clamp0(c);return c*c*(1.f/255.f);}
inline V display(V c){return sqrtv(clamp0(c)*255.f);}
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
struct Axes {
 V x=X,y=Y,z=Z;
 V operator*(V a)const{return x*a.x+y*a.y+z*a.z;}
 V inv(V a)const{return {dot(x,a),dot(y,a),dot(z,a)};}
 Axes operator*(Axes b)const{return {*this*b.x,*this*b.y,*this*b.z};}
};
inline Axes rx(float a){a*=deg;return {X,{0,cosf(a),sinf(a)},{0,-sinf(a),cosf(a)}};}
inline Axes ry(float a){a*=deg;return {{cosf(a),0,-sinf(a)},Y,{sinf(a),0,cosf(a)}};}
inline Axes rz(float a){a*=deg;return {{cosf(a),sinf(a),0},{-sinf(a),cosf(a),0},Z};}
struct Rig {
 V o;Axes b;
 V operator*(V v)const{return o+b*v;}
 V local(V p)const{return b.inv(p-o);}
};
inline uint32_t hashU(uint32_t a){
 a^=a>>16;a*=0x7feb352d;a^=a>>15;a*=0x846ca68b;a^=a>>16;return a;
}
inline float uni(uint32_t a){return float(hashU(a)>>8)*0x1p-24f;}
inline float rnd(uint32_t a){return uni(a)*2-1;}
inline float noise(V x){
 int i=int(floorf(x.x)),j=int(floorf(x.y)),k=int(floorf(x.z));
 float u=smooth(x.x-i),v=smooth(x.y-j),w=smooth(x.z-k);
 constexpr uint32_t A=2584753,B=2376491,C=9174133;
 uint32_t q=i*A+j*B+k*C;
 auto row=[&](uint32_t d){return mix(rnd(d),rnd(d+A),u);};
 return mix(mix(row(q),row(q+B),v),mix(row(q+C),row(q+C+B),v),w);
}
inline float fbm(V p){
 return noise(p)+.49f*noise(p*2.03f+V(1.7f))+.25f*noise(p*4.1f-X*2)+.125f*noise(p*8.2f);
}
struct Key{float f;V value;};
inline V key(float f,std::initializer_list<Key> keys){
 const Key*start=keys.begin(),*last=keys.end()-1;
 if(f<=start->f)return start->value;
 if(f>=last->f)return last->value;
 auto b=start;
 while(b+1<last&&f>(b+1)->f)++b;
 auto c=b+1,a=b==start?b:b-1,d=c==last?c:c+1;
 float k=c->f-b->f,u=(f-b->f)/k;
 V t0=(c->value-a->value)*(k/(c->f-a->f));
 V t1=(d->value-b->value)*(k/(d->f-b->f));
 return mix(b->value,c->value,smooth(u))+(t0*(1-u)-t1*u)*(u*(1-u));
}
struct Scalar{float f,v;};
inline float key(float f,std::initializer_list<Scalar> keys){
 auto start=keys.begin(),last=keys.end()-1;
 if(f<=start->f)return start->v;
 if(f>=last->f)return last->v;
 auto b=start;
 while(b+1<last&&f>(b+1)->f)++b;
 auto c=b+1,a=b==start?b:b-1,d=c==last?c:c+1;
 float k=c->f-b->f,u=(f-b->f)/k;
 float t0=(c->v-a->v)*(k/(c->f-a->f)),t1=(d->v-b->v)*(k/(d->f-b->f));
 if((b->v-a->v)*(c->v-b->v)<=0)t0=0;
 if((c->v-b->v)*(d->v-c->v)<=0)t1=0;
 return mix(b->v,c->v,smooth(u))+(t0*(1-u)-t1*u)*(u*(1-u));
}
struct Pose {
 float t;
 Rig skull;
 float yaw,pitch,roll,blink,jaw,bow,smile,slide,curl;
 V flame,hand,fore,seat,tail,shoulder;
 float palm,plant,light,breath,intensity,lean,flameHeight;
 V emission(float h=0.f)const{
  return flame+V(lean*sq(.23f+.48f*h),-16.f-31.f*h,0);
 }
 Pose(float f):t(f){
  // One rigid head throughout the shot. Off-axis glances and skin deformation
  // ride on top of this solve, which uses the nose, horn and socket positions.
  V h=key(t,{
   {0,{288,178,13}},{7,{283,176,13}},{13,{277,173,13}},{25,{266,179,18}},
   {40,{279,180,16.3f}},{55,{299,174,12.4f}},{62,{307,172,8.2f}},
   {66,{312,175,7.6f}},{74,{325,180,7}},{84,{328,170,4.9f}},
   {91,{331,172,5.5f}},{96,{331,171,5.7f}},{104,{327,171,8.4f}},
   {118,{325,168,9.1f}},{133,{327,168,9.2f}},{145,{333,175,10.8f}},
   {155,{334,178,11.8f}},{165,{358,181,12.4f}},{170,{378,186,13}},
   {175,{394,200,13.3f}},{180,{410,217,15}},{190,{414,233,17.6f}},
   {201,{411,230,17.7f}},{212,{401,232,20.4f}},{216,{386,220,22}},
   {221,{348,190,24.1f}},{228,{338,182,24.6f}},{236,{341,186,24.5f}},
   {248,{357,191,25}},{255,{360,191,25.2f}}});
  V a=key(t,{
   {0,{32.4f,-.2f,0}},{13,{29.3f,-3.8f,0}},{25,{27.8f,-10.4f,0}},
   {40,{29.5f,-9.8f,0}},{55,{30.5f,-7,0}},{66,{31,-3,0}},
   {74,{31.4f,-1.5f,0}},{85,{31.5f,.9f,0}},{96,{31.7f,0,0}},
   {104,{32.3f,-1.8f,0}},{118,{32.9f,-4.4f,0}},{133,{32.5f,-4.7f,0}},
   {145,{32.7f,-4,0}},{155,{32,-1.2f,0}},{165,{32,5.4f,0}},
   {170,{32.9f,11,0}},{175,{33.2f,16.2f,0}},{180,{32.4f,22,0}},
   {190,{30.5f,25.8f,0}},{201,{30.6f,25.3f,0}},{212,{32.3f,22.9f,0}},
   {216,{32.7f,18.5f,0}},{221,{33.1f,7.9f,0}},{230,{32,2.6f,0}},
   {236,{31.8f,2.7f,0}},{255,{33.3f,2.7f,0}}});
  // The muzzle leads by a small amount when gravity pulls the head down.
  h.x+=2.46f*s(174,188,t)-2.71f*s(209,219,t)+1.91f*s(222,235,t);
  h.y+=1.61f*s(166,182,t)+.65f*s(187,204,t)-1.67f*s(215,224,t)+1.26f*s(224,236,t);
  // The nose hesitates before the first look up, lifts once under the
  // nearly closed lids, and leads the wrist through the recoil.
  V effort=key(t,{
    {0,{0,0,0}},{12,{.26f,.47f,.09f}},{17,{-.84f,-.63f,-.21f}},
    {25,{.3f,-.43f,0}},{30,{-1.3f,-.25f,-.13f}},{34,{-4.75f,.13f,-.33f}},
    {37,{-3.41f,.84f,-.18f}},{40,{-.34f,.18f,.03f}},
    {43,{2.2f,-1.24f,.23f}},{47,{4.69f,-2.25f,.28f}},{50,{3.8f,-1.82f,.1f}},
    {55,{.04f,.3f,.09f}},{59,{-1.3f,1.24f,-.12f}},{65,{.3f,-.66f,-.03f}},
    {70,{1.3f,.75f,.29f}},{75,{-1.95f,.69f,.13f}},{80,{-1.26f,.36f,.06f}},
    {85,{0,0,0}},{90,{-1.16f,-3.76f,-.68f}},{93,{-1.23f,-3.26f,-.41f}},
    {96,{-.52f,-.31f,-.17f}},{99,{.09f,1.24f,.28f}},{104,{.24f,-.04f,.16f}},
    {112,{.06f,-.45f,-.11f}},{119,{.17f,.19f,0}},{125,{.55f,.1f,.04f}},
    {132,{.15f,-.31f,.08f}},{139,{-.31f,-.51f,.15f}},{145,{-.19f,-.36f,.41f}},
    {150,{.84f,-.33f,.31f}},{153,{.33f,-.17f,.21f}},{159,{-2.49f,-.47f,-.23f}},
    {162,{-2.76f,-.61f,-.41f}},{167,{-1.71f,-.44f,-.16f}},{172,{-.3f,-.32f,-.11f}},
    {176,{.22f,-.1f,.06f}},{180,{.14f,.26f,.03f}},{185,{-.36f,.67f,.07f}},
    {191,{-.08f,.31f,.08f}},{198,{.24f,-.3f,-.13f}},{204,{.22f,-.62f,-.2f}},
    {208,{.4f,-1.31f,-.49f}},{213,{.3f,-.15f,-.17f}},{217,{-.16f,.84f,.11f}},
    {220,{-.39f,.16f,.03f}},{226,{-.66f,.93f,.16f}},{232,{-.44f,.16f,.29f}},
    {239,{.25f,-.41f,-.04f}},{245,{-.36f,-1.2f,-.17f}},{251,{.81f,.39f,.18f}},
    {255,{.02f,.06f,.03f}}});
  h+=effort;
  h.y-=.71f+2.74f*s(166,187,t)*s(224,214,t);
  yaw=a.x;pitch=h.z;roll=a.y;
  skull={{h.x,h.y,78},rz(roll)*ry(yaw)*rx(-pitch)};
  blink=key(t,{{0,0},{66,0},{69,.23f},{72,.59f},{75,.72f},{85,.74f},{96,.73f},{98,.64f},{101,.22f},{104,0},{140,0},{155,.08f},{175,.105f},{190,.06f},{214,.16f},{225,.08f},{255,.06f}});
  jaw=key(t,{{0,1},{6,.961f},{13,.855f},{20,.69f},{25,.654f},{35,.64f},{45,.608f},{54,.621f},{65,.729f},{71,.77f},{80,.884f},{87,.912f},{94,.905f},{99,.794f},{104,.687f},{109,.642f},{118,.599f},{128,.608f},{139,.614f},{146,.599f},{155,.534f},{164,.498f},{169,.376f},{175,.212f},{181,.054f},{194,.022f},{210,.032f},{218,.069f},{225,.115f},{237,.124f},{255,.141f}});
  // Draw at one lip corner, then a small independent tongue recoil. The
  // lower jaw releases gradually as the second hand comes off the flame.
  smile=key(t,{{0,1},{13,.77f},{25,.49f},{48,.58f},{57,.72f},{66,.52f},{77,.82f},{85,1},{97,.96f},{105,.58f},{130,.48f},{144,.5f},{159,.4f},{174,.23f},{181,.05f},{221,0},{255,.16f}});
  slide=key(t,{{0,-6},{9,-3},{26,2},{42,3},{59,3},{68,4},{78,-1},{91,-2},{102,3},{133,2},{150,2.5f},{163,1},{174,-2},{183,-6},{208,-6.5f},{221,-10},{255,-9}});
  curl=key(t,{{0,.91f},{8,.79f},{16,.43f},{25,.32f},{45,.41f},{57,.43f},{68,.51f},{81,.17f},{90,.03f},{103,.29f},{112,.54f},{130,.53f},{146,.69f},{156,.41f},{164,.23f},{170,0}});
  bow=s(157,182,t);
  V cam=key(t,{{0,{605,342,0}},{42,{606,343,0}},{82,{609,345,0}},{126,{611,347,0}},{166,{612,348,0}},{195,{614,350,0}},{255,{616,352,0}}});
  flame={cam.x,cam.y-24,93};
  hand=key(t,{
   {0,{449,377,-37}},{4,{412,394,-55}},{8,{398,406,-72}},{13,{394,415,-82}},
   {16,{397,410,-79}},{20,{411,401,-62}},{24,{425,395,-52}},{28,{439,388,-43}},
   {32,{453,377,-30}},{36,{466,362,-20}},{40,{475,351,-12}},{44,{480,347,0}},
   {48,{489,344,5}},{52,{497,337,15}},{56,{505,317,26}},{60,{513,299,38}},
   {64,{524,294,44}},{68,{533,309,49}},{72,{540,328,52}},{76,{544,329,54}},
   {83,{552,316,58}},{90,{556,308,61}},{96,{556,311,62}},{105,{553,318,62}},
   {116,{553,319,61}},{130,{550,322,56}},{137,{540,330,44}},{144,{525,351,23}},
   {148,{512,368,7}},{152,{488,390,-18}},{156,{463,404,-41}},{159,{463,403,-52}},
   {163,{475,391,-43}},{166,{495,373,-37}},{169,{512,369,-32}},{175,{534,388,-21}},
   {180,{541,404,-20}},{186,{534,415,-22}},{191,{520,427,-23}},{195,{498,438,-24}},
   {199,{483,448,-26}},{212,{488,448,-31}},{228,{489,448,-35}},{255,{488,448,-36}}});
  hand+=key(t,{{0,{.5f,0,0}},{6,{-1,2,0}},{10,{0,3.5f,0}},{16,{0,2,0}},{25,{.5f,-1,0}},
   {36,{0,-1,0}},{43,{3,1,0}},{50,{3,3,0}},{56,{2,1,0}},{60,{3.4f,-3,0}},
   {65,{1,1,0}},{71,{0,1,0}},{78,{0,-1,0}},{92,{-.6f,-4,0}},
   {110,{0,-7,0}},{132,{1,-7,0}},{143,{1,-3,0}},{151,{-2,4,0}},
   {155,{1,0,0}},{161,{.5f,-3,0}},{164,{2,0,0}},{168,{0,1,0}},{174,{0,0,0}},
   {181,{1,3,0}},{190,{1,3,0}},{199,{0,0,0}}});
  // Fine wrist translation under the flexion of the palm.
  hand+=key(t,{{0,{0,1.6f,0}},{8,{1.4f,.2f,0}},{18,{2.4f,0,0}},{30,{1,0,0}},
   {34,{-1,1.41f,0}},{40,{-.8f,.63f,0}},{44,{.42f,.18f,0}},{50,{-.6f,.2f,0}},
   {53,{-1.41f,.07f,0}},{58,{-1.93f,-.93f,0}},{65,{-1.13f,.96f,0}},
   {71,{-1.14f,0,0}},{79,{-.56f,2.83f,0}},{92,{-.65f,-1.81f,0}},
   {107,{-1.13f,1.1f,0}},{132,{-2.18f,.82f,0}},{143,{-.51f,.35f,0}},
   {151,{0,0,0}},{157,{.61f,-.78f,0}},{164,{0,0,0}},{168,{0,1.4f,0}},
   {176,{.99f,-.72f,0}},{181,{-.35f,-.34f,0}},{187,{0,0,0}}});
  // The rolled wrist now sits a little nearer the flame in depth.
  // As it passes the flame the nearer finger occludes the mantle.
  hand+=V(2.48f,.28f,0)*s(25,35,t)*s(54,46,t);
  hand+=V(.8f,-.47f,0)*s(50,64,t)*s(145,132,t);
  hand+=V(2.17f,-1.39f,0)*s(165,174,t)*s(191,181,t);
  hand.z+=30.8f*s(49,82,t)*s(149,136,t);
  palm=key(t,{{0,.73f},{4,.42f},{8,.05f},{15,.005f},{25,.18f},{32,.38f},{39,.61f},{50,.72f},{57,.97f},{63,1},{75,.99f},{90,1},{129,1},{145,.9f},{151,.56f},{156,.01f},{160,.11f},{165,.6f},{170,.82f},{182,.73f},{190,.56f},{194,.1f},{198,0}});
  plant=s(190,199,t);
  fore=key(t,{
    {0,{347,397,135}},{6,{345,407,145}},{10,{347,426,151}},{16,{345,459,162}},
    {24,{357,460,160}},{40,{369,459,154}},{57,{382,459,148}},{83,{391,458,143}},
    {122,{395,458,142}},{159,{400,458,138}},{181,{403,458,139}},{193,{403,458,142}},
    {197,{396,457,144}},{201,{360,457,146}},{206,{331,459,147}},{215,{329,460,147}},
    {229,{330,460,148}},{255,{335,461,150}}});
  seat={201+.20f*t,413,1};
  tail=key(t,{{0,{55,388,-44}},{15,{52,399,-54}},{32,{56,400,-60}},{61,{64,408,-63}},{82,{74,405,-64}},{120,{83,404,-58}},{146,{86,404,-63}},{172,{93,396,-57}},{185,{95,401,-49}},{200,{101,404,-47}},{215,{108,401,-46}},{225,{113,394,-40}},{241,{121,398,-37}},{255,{124,401,-39}}});
  shoulder={mix(seat.x,h.x,.67f),mix(331.f,353.f,s(165,185,t))-s(215,228,t)*27,29};
  light=s(0,68,t)-s(124,213,t);
  breath=sinf(t*.114f);
  // The moving paw perturbs the flame slightly on approach and again as
  // it withdraws. All sources of transmitted and reflected candlelight
  // use the same power, axis and oscillating hot spot.
  float gust=s(134,52,len(hand-flame))*palm;
  float draft=key(t,{{0,0},{43,.02f},{57,.42f},{63,.82f},{69,-.26f},{76,.13f},
   {91,.25f},{106,-.24f},{124,.05f},{136,-.09f},{146,-.59f},{154,.21f},
   {163,0},{173,.27f},{187,-.12f},{202,0}});
  float hiss=.47f*sinf(.49f*t+.41f)+.3f*sinf(.27f*t-1.25f)+.14f*sinf(.79f*t+.3f);
  lean=.61f*sinf(t*.083f)+1.24f*draft+.39f*hiss*(1+gust);
  flameHeight=157.75f+.89f*sinf(.142f*t)+.62f*hiss-1.9f*gust*draft;
  intensity=1.f+.016f*hiss+.008f*sinf(.093f*t)-.019f*gust*draft;

 }
};
