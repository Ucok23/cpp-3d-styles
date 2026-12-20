#pragma once
#include "groom.hpp"
// Melted red wax. The bowl, rim, running lobes and basal meniscus share
// continuous stations around the candle. The right wall melts first.
struct Stage {
 Plate& eye;
 const Pose& a;
 float cx,tip,level,lobe,crest;
 Stage(Plate& e):eye(e),a(eye.pose){
  cx=a.flame.x-6.37f;
  tip=a.flame.y+24;
  level=key(a.t,{{0,365.2f},{64,367.7f},{150,369},{190,370.1f},{255,371.7f}});
  lobe=key(a.t,{{0,34},{64,27.8f},{130,22.4f},{180,16.5f},{214,11.4f},{255,6.2f}});
  crest=key(a.t,{{0,47.4f},{13,46.5f},{35,41.8f},{66,38.1f},{92,34.4f},{130,28.6f},
    {155,21.4f},{177,15.3f},{191,9.4f},{211,1.8f},{233,-7.9f},{255,-15.7f}});
 }
 float rim(float theta)const{
  float x=sinf(theta);
  float rise=lobe*s(.571f,.85f,x)+(crest-lobe)*s(.773f,.97f,x);
  rise-=5.2f*s(.964f,1.f,x);
  rise+=2.3f*s(.53f,.73f,x)*s(.98f,.89f,x);
  float knob=6.8f*bell((x-.51f)/.087f);
  float round=18.8f*powf(sat((-x-.54f)/.46f),3.86f);
  float ridge=.7f*sinf(theta*11.2f+.77f)+.44f*cosf(theta*25.1f)-.8f*sinf(theta*5);
  ridge+=(.46f*sinf(theta*47)+.19f*cosf(theta*89))*s(.65f,.95f,x);
  return level-rise-knob+round+ridge;
 }
 float channels(float theta,float h)const{
  // Different lengths and viscosities give each runoff its own height,
  // lateral meander and cross-section. Slow lobes merge near the foot.
  int centre=int(floorf(theta*36.f/tau+.5f));
  float mound=0;
  for(int i=centre-2;i<=centre+2;++i){
    int index=(i+36)%36;
    uint32_t seed=903+index*617u;
    float top=i*(tau/36.f)+rnd(seed)*.041f;
    float bend=.022f*rnd(seed+3)*sinf(h*6.f+.41f*i)
             +.064f*rnd(seed+4)*h*h+.0057f*rnd(seed+84)*sinf(h*17.f+index)
             +.004f*sinf(h*7.1f+index*3.7f+a.t*.0103f);
    if(i==1)bend+=.15f*h*h;
    if(i==-2)bend+=.031f*sinf(3.1f*h-.37f);
    float breadth=.079f+.019f*rnd(seed+13)+.013f*h;
    float end=.32f+.75f*uni(seed+8);
    float extent=index%6!=1?.96f+.04f*s(.13f,.9f,h):s(end+.11f,end-.045f,h);
    float depth=3.44f+1.51f*rnd(seed+21)+2.08f*h;
    float swell=bell((h-.81f-.1f*rnd(seed+132))/.118f);
    depth+=.74f*swell;
    breadth+=.007f*swell+.029f*s(.86f,1.f,h);
    float f=(theta-top-bend)/breadth;
    float side=bell(f);
    float profile=.68f*side+.32f*bell(f*f);
    profile+=.029f*bell((abs(f)-1.23f)/.24f);
    mound+=profile*extension(extent)*depth;
  }
  return mound;
 }
 static float extension(float t){return .22f+.78f*t;}
 Coat wax(V p,V n,float u,float v)const{
  float theta=(u-.5f)*tau;
  float start=rim(theta);
  float h=sat((p.y-start)/(469.f+.095f*p.z-start));
  float xp=p.x-cx;
  float warm=s(141,23,len(p-a.emission()));
  float hot=s(.7f,.07f,h);
  float left=s(41,-45,xp);
  float nearTop=s(38,1,p.y-start);
  // Short wavelengths are absorbed first when the red wax grows
  // thicker. Light scatters below the lip and deep in the runoff.
  V lightDirection=norm(a.emission()-p);
  float sideLight=s(-.72f,.66f,dot(n,lightDirection));
  float ray=1.f/max(.2f,.33f+sat(n.z));
  float thickness=(.82f+1.38f*h+.27f*noise(V(theta*7,h*3,.11f)))*ray;
  float cherry=expf(-.21f*thickness);
  float blue=expf(-.86f*thickness);
  V c=mix(V(153,9,19),V(48,4,14),s(.24f,.91f,h));
  c+=V(17,5,9)*cherry;
  c+=V(43,23,19)*warm*(blue+.24f*sideLight)*a.intensity;
  c*=.83f+.17f*s(-.09f,.87f,n.z);
  c+=V(22,7,4)*hot*warm;
  c+=V(16,7,5)*s(.1f,.92f,n.x)*warm;
  c+=V(27,24,19)*nearTop;
  c+=V(37,21,14)*s(.51f,.98f,xp/54.f)*s(.69f,.07f,h);
  c+=V(28,14,8)*bell((p.y-start)/4.f);
  c*=.87f+.12f*sat(n.z)+.065f*s(.24f,.94f,n.x);
  // The reflected window has a cold vertical strip and a warm crossbar.
  // The latter is visible only in the curved base of the molten flutes.
  float turn=atan2f(n.x,n.z);
  float tint=s(.91f,.04f,xp/60.f)*s(.063f,.91f,n.z);
  float stripe=bell((turn+.455f)/.136f);
  float soft=bell((turn+.44f)/.319f);
  float height=s(.1f,.8f,1.f-abs(n.y));
  float strength=.28f+.89f*left;
  c+=V(43,74,93)*(stripe+.41f*soft)*height*tint*strength;
  c+=V(2,21,31)*soft*height*tint;
  c*=1-.091f*soft*height*tint;
  float foot=s(.46f,.96f,h);
  float warmEdge=s(.49f,.99f,xp/57.f);
  float rim=bell((turn-.46f)/.098f);
  c+=V(167,119,82)*warmEdge*rim*(.27f+.77f*foot);
  float taper=s(.18f,.63f,h)*s(.998f,.78f,h);
  float splash=s(.702f,.939f,xp/56.f);
  float glare=bell((turn-.88f)/.163f)+.74f*bell((turn-1.13f)/.124f);
  c+=V(183,141,101)*(glare*splash*taper);
  float channel=bell((turn+.44f)/.19f)+.52f*bell((turn+.12f)/.101f);
  c+=V(13,56,73)*(channel*height*s(.54f,-.23f,theta)*s(.87f,.49f,xp/55.f));
  c+=V(29,16,17)*bell((turn-.037f)/.23f)*height;
  c+=V(31,15,13)*bell((turn+.33f)/.13f)*s(0,51,xp);
  c+=V(27,91,107)*bell((turn+.749f)/.105f)*height*tint*.47f;
  c+=V(77,27,15)*foot*warmEdge*s(.05f,.49f,-n.y);
  c+=V(177,141,118)*foot*warmEdge*bell((n.y+.4f)/.09f)*s(.27f,.63f,n.z);
  c+=V(65,43,19)*bell((turn-.64f)/.34f)*s(.87f,1.f,h)*s(.37f,.95f,n.z);
  c+=V(127,107,76)*shell(p,n,h);
  c+=V(59,36,19)*s(.84f,.98f,abs(xp)/54.f)*s(.67f,0,h)*warm;
  c+=V(42,54,32)*s(.72f,.96f,xp/57.f)*s(13,1,p.y-start);
  c*=.984f+.037f*noise(V(theta*43,h*11,1.31f))+.011f*noise(p*.41f);
  c+=V(134,124,101)*s(2.5f,.05f,p.y-start)*s(.45f,.2f,h);
  return Coat{c};
 }
 float shell(V p,V n,float h)const{
  V halfway=norm(norm(a.flame-p)+Z);
  return powf(sat(dot(n,halfway)),59.f)*.63f+s(.04f,.85f,-n.y)*s(.45f,.05f,h);
 }
 void foot(float x,float z,float rx,float rz,float height,float k){
   eye.mesh(176,47,[&](float u,float v){
    float ang=(u-.5f)*tau;
    float f=sinf(.001f+1.66f*v);
    float r=(1+.093f*sinf(3*ang+k)+.052f*sinf(8*ang-k)+.015f*sinf(13*ang+2.6f*k))*f;
    float depth=z+rz*r*cosf(ang);
    float roll=cosf(v*1.66f)*(1+.26f*bell((v-.76f)/.12f)+.073f*sinf(6*ang+k));
    float y=469+.095f*depth-height*roll;
    return V{x+rx*r*sinf(ang),y,depth};
   },[&](V p,V n,float u,float v){
    float edge=powf(sat(n.z),.38f);
    float right=s(2,58,p.x-cx);
    V c=V(54,6,13)+V(46,17,18)*edge;
    c+=V(36,17,9)*s(.11f,.78f,-n.y);
    float cool=powf(sat(dot(n,norm(V(-.08f,-.56f,.84f)))),24.f);
    c+=V(23,56,94)*cool*(1-.88f*right);
    c+=V(164,103,89)*powf(sat(dot(n,norm(V(.19f,-.73f,.71f)))),64.f);
    c+=V(125,77,44)*powf(sat(dot(n,norm(V(.12f,-.51f,.85f)))),27.f)*right;
    c+=V(121,81,61)*powf(sat(dot(n,norm(V(.48f,-.66f,.61f)))),21.f)*right;
    c*=1-.63f*s(.91f,1.f,v);
    return Coat{c};
   });
 }
 void candle(){
  foot(cx-2,39,94,79,7,1.31f);
  foot(cx+54,101,36,21,9.1f,3.81f);
  foot(cx+38,132,21,9,8.3f,1.36f);
  foot(cx-56,101,23,17,9.1f,4.11f);
  foot(cx-22,113,19,12,5.2f,3.61f);
  foot(cx-78,56,35,16,6.8f,1.14f);
  foot(cx-42,101,31,23,7.5f,2.0f);
  foot(cx+36,117,37,30,8.4f,2.86f);
  foot(cx+96,34,10,13,7.7f,4.1f);
  eye.mesh(743,157,[&](float u,float v){
    float theta=(u-.5f)*tau,x=sinf(theta);
    float h=sat((v-.127f)/.873f);
    float start=rim(theta);
    float round=sinf(.5f*pi*sat(v/.146f));
    float fillet=powf(h,6.9f)*(3.37f+11.2f*x*x)+7.f*powf(h,21.f);
    float base=52.1f+1.31f*sinf(theta*4.f+.22f)+.41f*cosf(theta*7);
    float top=2.16f*bell((h-.12f)/.18f);
    float melt=channels(theta,h)*(.54f+.51f*s(0,.33f,h));
    melt*=1-.49f*s(.79f,.97f,abs(x));
    float r=base+top+melt+fillet;
    r+=1.1f*s(.68f,.94f,abs(x))*bell((h-.29f)/.32f);
    r*=round;
    float y=mix(level+9.f,start,powf(round,3.4f));
    float depth=57+r*cosf(theta);
    y=mix(y,469+.095f*depth,h);
    return V(cx+r*x,y,depth);
  },[&](V p,V n,float u,float v){return wax(p,n,u,v);});
  for(float side:{-1.f,1.f}){
   float theta=side*1.435f;
   float start=rim(theta)+.57f;
   float end=side<0?405.f:404.2f+.076f*a.t;
   eye.sweep([&](float v){
    float x=52.2f+4.77f*s(0,.41f,v)-.68f*sq(s(.78f,1.f,v));
    return V(cx+x*side,mix(start+1.4f,end,v),63+1.7f*sinf(v*2));
   },X,[&](float angle,float v){
    float radius=(2.8f+1.68f*bell((v-.83f)/.116f))*cap(s(.82f,1.f,v))*s(0,.24f,v);
    return V(radius);
   },[&](V p,V n,float u,float v){return wax(p,n,theta/tau+.5f,v);},65,30);
  }
  eye.sweep([&](float v){
    return V(a.flame.x+.34f*sinf(v*3.5f),mix(tip-23.2f,level+9,v),91.7f);
   },X,[](float,float v){return V(1.24f+.31f*bell(v/.12f));},
   [&](V p,V n,float u,float v){
    V c=V(42,9,10)+V(41,28,21)*s(-.26f,.24f,n.x);
    c+=V(167,121,99)*powf(abs(n.x),1.81f);
    c+=V(128,103,88)*bell((n.x+.24f)/.21f);
    c+=V(52,39,31)*(1-v);
    return Coat{c};
   },56,32);
 }
 void fire(){
  // Integrate through the emitting mantle, the fuel-rich hollow around
  // the wick and the cooler transparent tip. The wick truncates the
  // integral. A nearby finger can therefore shade and be silhouetted
  // against the flame even during a fraction of an exposure.
  float r=eye.r;
  float reach=s(146,47,len(a.hand-a.flame))*a.palm;
  float length=a.flameHeight;
  for(int j=max(0,int((tip-length-1)*r));j<=int(tip*r+2);++j){
   float alt=tip-(j+.5f)/r,h=sat(alt/length);
   float width=15.91f*min(cap(max(0.f,(23.7f-alt)/23.7f)),powf(sat((length-alt)/(length-24.f)),.944f));
   width*=1.f+.0048f*sinf(a.t*.15f+h*5.1f);
   if(width<.013f)continue;
   float wave=.48f*sinf(h*9+a.t*.14f)+.31f*reach*cosf(h*7.14f-a.t*.11f);
   float center=a.flame.x+a.lean*h*h+wave*h;
   float tipOpacity=s(156,69,alt);
   float low=s(25.2f,18.9f,alt);
   V mantle=mix(V(225,184,111),V(256,258,259),s(9,22,alt));
   mantle=mix(mantle,V(253,257,175),s(22,58,alt));
   mantle=mix(mantle,V(201,95,84),s(53,103,alt));
   mantle=mix(mantle,V(198,113,98),s(103,153,alt));
   mantle*=sqrtf(a.intensity);
   for(int i=int((center-width-.42f)*r);i<=int((center+width+.42f)*r);++i){
    float x=(i+.5f)/r-center;
    Sample& b=eye.film[j*eye.w+i];
    float u=x/width;
    float front=a.flame.z+width*cap(u);
    if(b.z>=front||abs(u)>=1)continue;
    float back=max(b.z,a.flame.z-width*cap(u));
    constexpr int n=15;
    float step=(front-back)/n;
    float trans=1.f;
    V scattered;
    for(int k=0;k<n;++k){
     float z=front-(k+.5f)*step;
     float v=(z-a.flame.z)/width;
     float radial=rad(u,v);
     float boundary=s(.33f,.81f,radial);
     float hollow=low*s(.66f,.25f,radial);
     float fuel=s(.47f,.08f,radial)*s(24.f,16.f,alt);
     float shell=bell((radial-.75f)/.29f);
     float density=(.28f+.36f*shell-.19f*hollow)*powf(1.f-h,1.14f)*tipOpacity;
     density*=1.f-.83f*low*s(.61f,.04f,abs(u));
     if(b.z>77&&b.z<99)density*=1-.82f*low;
     V colour=mantle;
     V inner=mix(V(224,176,119),V(250,242,218),s(.42f,.83f,abs(u))+.11f*boundary);
     inner=mix(inner,V(154,57,43),.22f*fuel+.42f*bell(u/.26f));
     colour=mix(colour,inner,low);
     colour+=V(14,8,6)*shell*bell((alt-18.f)/12.f);
     float absorb=1-expf(-density*step);
     scattered+=power(colour)*(trans*absorb);
     trans*=1.f-absorb;
    }
    float aa=s(width+.16f,width-.16f,abs(x));
    b.c=mix(b.c,b.c*trans+scattered,aa);
    if((1.f-trans)*aa>.51f)b.tag=Wax;
   }
  }
 }
};
