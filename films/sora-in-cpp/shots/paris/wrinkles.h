#pragma once
#include "atelier.h"
namespace face {
inline float wrinkle(float d,float w,float lit=1){return lit*.5f*bell((d+w*.9f)/w)-bell(d/w);}
inline float forehead(float x,float y){
 if(y>172||x<383)return 0;
 float t=noise(.061f*x,.048f*y,819u)+.53f*noise(.18f*x,.153f*y,91u);
 float f=0;
 if(y<122){
  // The loose frontalis folds back over itself below the band of the
  // beret. Its deepest crease starts in the shadow and opens to the sky.
  float h=x-568;
  float ridge=54+.045f*h+4.87f*sinf(.0251f*h)-.00058f*h*h+
              1.71f*sinf(x*.048f)+.59f*t;
  float d=y-ridge;
  float lift=gate(493,629,64,x);
  float split=.68f+.34f*noise(x*.062f,y*.089f,148u);
  f-=lift*(15.4f*bell((d+8.64f)/8.71f)+3.1f*bell((d+16)/11));
  f-=lift*split*8.44f*bell((d+.88f)/1.52f);
  f+=lift*5.34f*bell((d-7.1f)/7.64f);
  float low=y-(74+.018f*h+2.46f*sinf(.033f*h)+1.44f*sinf(.063f*x)-.48f*t);
  f+=gate(487,566,72,x)*split*(13*wrinkle(low,1.36f,.51f)-7*bell((low+2.1f)/5.41f));
  f+=gate(492,556,53,x)*7*bell((low-6.7f)/7.71f);
  f+=8.7f*wrinkle(d-28-.033f*h+2.81f*sinf(.043f*h),1.72f,.81f)*bell((x-598)/58);
  f+=6.8f*wrinkle(d+21+.066f*h-1.84f*cosf(.061f*x),1.47f,.49f)*bell((x-633)/72);
  f+=5.6f*wrinkle(d-14+.082f*h,1.08f,.72f)*bell((x-654)/33);
 }
 if(x>546&&x<669){
  // Vertical glabellar pleat, deeper on the side closest to us.
  float d=x-(613.9f-.041f*(y-99)-.00277f*sq(y-99))+.43f*t;
  float length=bell((y-125)/31);
  f+=length*(23*wrinkle(d,3.57f,.91f)+11*wrinkle(d-.21f,1.56f,.62f)-13*bell((d-4.2f)/5.8f));
  f+=length*(16*bell((d+5.3f)/4.4f)+8*bell((d-12)/9.1f));
  f+=9*wrinkle(d+16+.084f*(y-109),1.7f)*bell((y-109)/21);
  f+=8*wrinkle(d-17-.47f*(y-117),2.f)*bell((y-106)/18);
  f+=11*wrinkle(d-7-.24f*(y-114),1.2f)*bell((y-98)/10);
 }
 return f;
}
inline float crows(float x,float y){
 float r=0;
 if(x>358&&x<535&&y>117&&y<266){
  // Forking lateral orbital folds. Their trajectories bend around the
  // cheekbone and fan out from a single canthus under the hinge.
  float d=456-x;
  float n=noise(.119f*x,.139f*y,223u)*.57f+noise(.061f*x,.056f*y,71u)*.96f;
  float grain=noise(.292f*x,.1f*y,911u)+.4f*noise(.39f*x,.25f*y,471u);
  // Uneven, overlapping folds. The little split underneath the arm of
  // the glasses turns sharply upward and the lower three diminish on
  // the pull toward the jaw. Each has its own arc, width and tension.
  static constexpr float folds[][8]={
   {166.8f,161,156,150,143,58,1.12f,10},
   {173.1f,170.4f,167.3f,161,155,71,1.55f,19},
   {175.4f,177.1f,175,170,166,46,1.41f,14},
   {176,181,180.3f,177,174,51,1.71f,22},
   {182.6f,187,188,191,191,41,1.34f,12},
   {188,193,201.4f,207.1f,215,65,1.39f,11},
   {192.3f,201.3f,207.8f,217.8f,233,64,1.76f,17},
   {203.3f,209,213,221,228,42,1.47f,10},
   {211,218.7f,225,235.4f,251.1f,72,1.62f,8}
   };
  int number=0;
  for(auto&k:folds){
   float f=d/k[5];
   if(f>1.19f||f<-.54f){++number;continue;}
   float guide[5]{k[0],k[1],k[2],k[3],k[4]};
   float row=spline(guide,f);
   float irregular=1.35f*noise(.047f*x,4.f+.383f*number,76u)+.51f*n+.43f*grain;
   float q=gate(.06f,.56f,.39f,f);
   float width=k[6]*(.95f+.21f*grain-.16f*smooth(.4f,1.f,f));
   float dy=y-row-irregular*(.21f+.81f*smooth(.1f,.68f,f));
   float fray=.86f+.43f*noise(.18f*x,.38f*number,132u);
   r+=k[7]*q*fray*(wrinkle(dy,width,.65f)+.35f*wrinkle(dy+.31f,2.65f*width,.57f));
   if(number%2==0){
    float fork=dy-4.1f*(f-.17f)-1.2f;
    r+=.49f*k[7]*q*wrinkle(fork,1.34f,.57f)*smooth(.03f,.45f,f);
   }
   ++number;
  }
  r-=21*g(x,y,451,174,23,5.7f);
  r+=12*g(x,y,432,171,19,4);
  r-=9*g(x,y,448,185,17,6);
  r+=7*g(x,y,428,195,27,8);
  for(int i=0;i<3;i++){
   float t=(x-493)/47;
   float row=189+10.2f*i-4*t-6*t*t+n*.89f+1.68f*sinf(.036f*x+1.48f*i);
   r+=(i==0?13:9)*wrinkle(y-row,1.32f)*g(x,y,479,192,42,34);
  }
 }
 if(x>615&&x<698&&y>153&&y<243){
  float n=noise(x*.136f,y*.18f,52u);
  for(int i=0;i<5;i++){
   float t=x-666;
   float row=181+7.2f*i-.015f*t*t+.21f*t+.6f*n;
   r+=(i%2?7:16)*wrinkle(y-row,1.65f)*g(x,y,659,189,25,21);
  }
 }
 if(y>252&&y<400&&x>404&&x<573){
  float n=noise(.124f*x,.128f*y,112u)+noise(.056f*x,.063f*y,44u);
  float d=y-292;
  float f=x-(517-1.10f*d+.0056f*d*d)+.75f*n;
  float p=x-(486-.68f*d+.004f*d*d)+n+1.9f*sinf(y*.063f);
  r+=8*wrinkle(f,2.6f)*bell((y-333)/39)+5*wrinkle(p,2.34f)*bell((y-329)/36);
  r+=6*wrinkle(p-7,1.56f)*bell((y-339)/31);
 }
 return r;
}
}
