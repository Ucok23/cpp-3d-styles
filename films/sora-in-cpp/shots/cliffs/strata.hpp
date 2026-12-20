#pragma once
#include "core.hpp"

// A set of irregularly spaced joints cuts through neighbouring beds. The
// individual segments end against a larger fault, slip past one another,
// and expose either a fresh pale face or an older oxidised one.
struct JointLine {
 float distance,tag,breadth;
};
inline JointLine strike(float at,float spacing,u32 salt,float skew){
 int k=int(floorf(at/spacing+.5f));
 float d=1e4f;
 u32 id=0;
 for(int i=k-1;i<=k+1;i++){
  u32 seed=u32(i)*47317u+salt;
  float center=spacing*(i+skew*(randf(seed)-.5f));
  if(fabsf(at-center)<fabsf(d))d=at-center,id=seed;
 }
 return {d,randf(id+1887),.57f+.81f*randf(id+171)};
}
struct Strata {
 float lift,channel,cut,vein,granule,colour,albedo;
};
inline Strata schist(V p,float q){
 float x=p.x,y=p.y,z=p.z;
 float tilt=fb(V(.073f*x,.031f*y,.061f*z),4);
 float peel=fb(V(.34f*x,.27f*y,.31f*z),3);
 float chip=fb(p*1.14f,3);
 float offset=.23f*peel+.114f*chip;
 float strikeA=mix(.34f,-.58f,q),strikeB=mix(-.77f,.31f,q);
 float fracture=x+z*strikeA+(.061f-.171f*q)*y;
 float cross=x+z*strikeB+(.021f+.062f*q)*y;
 fracture+=(2.71f-1.43f*q)*tilt+.63f*peel+.091f*chip;
 cross+=1.91f*tilt+.31f*peel+.16f*chip;
 float surface=z+.12f*x-.04f*y+.78f*tilt+.48f*peel;
 JointLine low=strike(surface,4.31f,161,.74f);
 JointLine transverse=strike(cross,6.47f,73285,.81f);
 float displaced=fracture+.39f*atan_step(16*transverse.distance)+.33f*atan_step(11*low.distance);
 JointLine major=strike(displaced,4.52f,7048,.87f);
 // Offsetting the narrower cracks at a cross joint gives wedge-shaped
 // fragments along its edge instead of a second continuous parallel grid.
 float fineAxis=displaced+.38f*atan_step(13*major.distance)+.19f*peel;
 JointLine minor=strike(fineAxis,1.27f,2127u+u32(47*transverse.tag),.81f);
 JointLine small=strike(cross+.21f*atan_step(11*major.distance)+.071f*chip,1.91f,817u+u32(94*major.tag),.76f);
 float offsetMain=major.distance/major.breadth;
 float offsetCross=transverse.distance/transverse.breadth;
 float offsetLow=low.distance/low.breadth;
 float fractureWidth=mix(.32f,.54f,q);
 float line=bell(offsetMain/fractureWidth);
 float edge=bell((offsetMain-.41f)/.36f);
 float crossCut=bell(offsetCross/(.35f+.17f*q));
 float interlayer=bell(offsetLow/.21f);
 float secondary=bell(minor.distance/(.177f*minor.breadth));
 float trace=bell(small.distance/(.142f*small.breadth));
 float prominence=sat(.51f+1.31f*tilt+.71f*peel+.48f*chip);
 float extinction=sat(.51f-.74f*tilt+.73f*peel+.21f*chip);
 float mainCut=line*(.54f+.46f*extinction);
 float less=crossCut*(.41f+.59f*prominence);
 float granular=sat(.79f*secondary*prominence+.67f*trace*extinction+.51f*interlayer);
 float stepA=.63f*atan_step(14*offsetMain)-.28f*offsetMain;
 float stepB=.47f*atan_step(11*offsetCross)-.14f*offsetCross;
 float stepC=.43f*atan_step(16*offsetLow)-.18f*offsetLow;
 float relief=.77f*stepA+.58f*stepB+.55f*stepC+.33f*tilt+.24f*peel;
 relief-=.86f*mainCut+.64f*less+.27f*granular;
 relief+=.17f*offset;
 float warmth=sat(.5f+.71f*(major.tag-.5f)+.59f*(transverse.tag-.5f)+.57f*tilt);
 float colour=.47f+1.06f*(minor.tag-.5f)+.51f*(small.tag-.5f)+.24f*peel;
 return {relief,mainCut,less,edge*(.38f+.51f*prominence),granular,colour,warmth};
}
inline float weatherFront(V p){return gate(p.x,-125.f,24.f,12.f)*S(293,265,p.y);}
inline float beddingHeight(V p){
 return 16.63f-.017f*(p.x+62)+.021f*(p.y-237)+.47f*sinf(.138f*p.x)+.33f*sinf(.37f*p.x+1.16f);
}
inline float cave(V p){
 float x=p.x,z=p.z;
 float notchA=pulse(x,-48.64f+.19f*z,max(.1f,10.97f-.66f*z))*S(11.4f,5.93f,z);
 float notchB=pulse(x,-101.64f+.13f*z,max(.1f,8.99f-.49f*z))*S(11.36f,4.9f,z);
 return sat(notchA+notchB)*S(281,244,p.y);
}
inline float blueFace(V p){
 float edge=p.x+.36f*(p.z-24.f)+.136f*(p.y-257.f);
 return S(2.6f,7.3f,edge)*S(300,273,p.y)*S(12.1f,24.6f,p.z);
}
