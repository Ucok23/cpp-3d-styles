#pragma once
#include "groom.h"
namespace groom {
// A barber's comb sets long locks, separate from the short beard underlayer.
// Each guide is a curved bundle which forks near the tips. The silver face of
// a fibre flares when its tangent turns away from the directional window.
template<int N>void comb(Model&m,Rand&r,const V(&path)[N],int number,V tone,float spread,float reach,float length,float twist,float alpha,bool upper=false){
 for(int i=0;i<number;i++){
  float layer=r.range(.64f,1.22f),begin=r.range(-.055f,.29f),end=r.range(.68f,1.09f);
  float dist=r.normal()*spread,crest=r.normal()*2.02f;
  float phi=r.range(0,tau),speed=r.range(3.77f,11.4f),bend=r.normal()*.67f;
  float wave=r.range(.61f,1.31f)*twist;
  V color=tone*layer;
  if(i%4==0)color*=.52f;
  if(upper)color*=V(.88f,.84f,.85f);
  if(!upper)color*=V(.88f,.85f,.84f);
  if(path[0].x>594)color*=1.12f;
  float rad=r.range(.75f,1.48f);
  int count=2+int(r.u()*4);
  for(int h=0;h<count;h++){
   float w=rad*r.range(.78f,1.15f),delta=dist+r.normal()*1.06f;
   float skew=r.normal(),diverge=r.normal()*1.64f,step=phi+r.normal()*.37f;
   float lift=crest+r.normal()*1.1f;
   float kink=wave*r.range(.74f,1.24f);
   float strand=r.range(.68f,1.1f);
   V old;
   for(int j=0;j<=21;j++){
    float t=j/21.f;
    float u=begin+(end-begin)*t*length;
    float a=sat(u),spin=step+u*speed;
    V p=spline(path,a),tangent=unit(spline(path,min(1.f,a+.04f))-spline(path,max(0.f,a-.04f)));
    V side{tangent.y,-tangent.x,0};
    p+=tangent*(48*(u-a));
    float arc=delta+skew*u+diverge*u*u+1.2f*bend*sinf(u*6+phi)+kink*sinf(spin);
    p+=side*arc;
    V q=p;
    float z=upper?moustacheZ(p.x,p.y):chinZ(p.x,p.y);
    q.z=z+reach+lift+2.31f*sinf(pi*t)+kink*cosf(spin);
    if(j){
     V d=unit(q-old);
     float reflection=1-sq(dot(d,V(-.77f,-.55f,.32f)));
     float shine=.71f+.38f*reflection+.13f*cosf(step+t*4.3f);
     float taper=smooth(0,.27f,t)*smooth(1,.65f,t);
     float guard=1;
     if(!upper){
      guard=smooth(0,13,q.y-top(q.x));
      guard*=smooth(0,9,q.x-face::nearEdge(q.y))*smooth(0,6,face::farEdge(q.y)-q.x);
      guard*=smooth(369,393,q.y)+smooth(533,431,q.x);
      guard=sat(guard);
     }else guard=smooth(-3,17,q.y-moustacheRoot(q.x));
     V c=color*(strand*shine*(.76f+.24f*taper));
     m.hair(old,q,c,w*(1-.59f*t*t),alpha*taper*guard*(upper?.57f:.43f),1.3f,(j-1)/21.f,t);
    }
    old=q;
   }
  }
 }
}
inline void chinLocks(Model&m){
 Rand r(917283);
 V warm{176,127,78},blond{204,169,117},silver{159,186,205},silver2{117,138,163};
 comb(m,r,{{395,309,0},{384,335,0},{364,349,0},{343,353,0}},31,silver2,8,13,.93f,2.5f,.51f);
 comb(m,r,{{445,347,0},{425,377,0},{398,388,0},{382,399,0}},23,silver2,6,12,.89f,2.3f,.58f);
 comb(m,r,{{397,352,0},{376,367,0},{367,380,0},{365,388,0}},19,silver,7,11,.93f,2.3f,.36f);
 comb(m,r,{{449,384,0},{440,412,0},{423,427,0},{400,424,0}},21,silver2,6,14,.92f,2.08f,.76f);
 comb(m,r,{{463,398,0},{459,423,0},{443,440,0},{423,444,0}},27,silver2,8,16,.83f,3.17f,.7f);
 comb(m,r,{{501,406,0},{479,421,0},{470,443,0},{447,456,0}},36,silver2,9,17,1.f,2.84f,.68f);
 comb(m,r,{{511,421,0},{496,436,0},{474,458,0},{453,463,0}},25,silver,6,18,1.f,2.41f,.54f);
 comb(m,r,{{510,436,0},{488,450,0},{471,474,0},{468,485,0}},33,silver2,8,16,.93f,3.65f,.64f);
 comb(m,r,{{519,442,0},{512,459,0},{500,476,0},{480,491,0}},22,silver,7,17,.87f,2.31f,.57f);
 comb(m,r,{{534,444,0},{519,468,0},{506,486,0},{495,501,0}},29,V(109,123,137),7,16,.92f,2.09f,.64f);
 comb(m,r,{{547,394,0},{538,419,0},{535,446,0},{526,458,0}},12,V(133,137,142),8,14,.93f,2.66f,.62f);
 comb(m,r,{{550,384,0},{543,405,0},{530,425,0},{513,435,0}},24,V(112,107,105),6,18,.96f,2.96f,.69f);
 comb(m,r,{{540,384,0},{529,404,0},{516,418,0},{502,426,0}},13,V(99,99,103),6,15,.83f,2.35f,.48f);
 comb(m,r,{{548,424,0},{549,450,0},{558,467,0},{553,484,0}},38,V(118,104,94),9,18,.96f,3.37f,.66f);
 comb(m,r,{{552,437,0},{559,457,0},{567,479,0},{561,495,0}},17,V(59,46,42),7,19,.96f,3.62f,.75f);
 comb(m,r,{{567,381,0},{576,403,0},{580,420,0},{577,430,0}},28,V(106,68,50),6,17,.96f,3.37f,.65f);
 comb(m,r,{{588,382,0},{606,400,0},{611,415,0},{617,430,0}},27,warm,7,16,.85f,3.73f,.54f);
 comb(m,r,{{612,380,0},{620,395,0},{632,416,0},{638,429,0}},34,warm,6,15,.91f,2.77f,.63f);
 comb(m,r,{{605,421,0},{612,443,0},{622,464,0},{618,483,0}},42,blond,11,15,.84f,3.62f,.53f);
 comb(m,r,{{631,398,0},{639,421,0},{644,438,0},{641,455,0}},38,blond,9,17,.94f,3.67f,.62f);
 comb(m,r,{{648,396,0},{657,412,0},{660,428,0},{650,444,0}},22,blond,6,16,.90f,2.86f,.54f);
}
inline void lipLocks(Model&m){
 Rand r(91523);
 V silver{155,177,191},grey{106,119,131},light{170,128,78};
 comb(m,r,{{526,321,0},{500,336,0},{483,362,0},{470,382,0}},17,silver,6,17,.99f,2.96f,.76f,true);
 comb(m,r,{{511,331,0},{493,356,0},{485,375,0},{458,397,0}},22,grey,5,17,1.f,2.53f,.72f,true);
 comb(m,r,{{500,353,0},{476,376,0},{467,404,0},{450,419,0}},14,silver,5,17,1.f,2.06f,.48f,true);
 comb(m,r,{{533,318,0},{521,335,0},{507,352,0},{496,370,0}},19,grey,6.7f,17,.94f,2.78f,.65f,true);
 comb(m,r,{{548,309,0},{545,330,0},{531,351,0},{524,366,0}},22,grey,6,17,.97f,3.86f,.55f,true);
 comb(m,r,{{554,313,0},{557,331,0},{546,347,0},{542,364,0}},14,silver,6,18,.96f,3.1f,.52f,true);
 comb(m,r,{{565,313,0},{574,332,0},{575,346,0},{568,363,0}},15,grey,5,17,.93f,3.33f,.61f,true);
 comb(m,r,{{590,311,0},{600,324,0},{599,347,0},{602,366,0}},18,V(128,91,68),6,17,.94f,3.4f,.52f,true);
 comb(m,r,{{621,314,0},{630,327,0},{632,347,0},{628,358,0}},19,light,6,18,.93f,2.92f,.54f,true);
 comb(m,r,{{641,311,0},{650,325,0},{657,345,0},{658,359,0}},23,V(212,167,104),6,19,.93f,2.55f,.65f,true);
 comb(m,r,{{658,311,0},{665,327,0},{671,341,0},{668,353,0}},14,V(210,165,105),4,17,.88f,2.31f,.64f,true);
}
}
