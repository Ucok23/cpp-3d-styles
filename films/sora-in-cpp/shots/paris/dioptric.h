#pragma once
#include "atelier.h"
namespace optics {
// Interfaces use the eye-facing point of the lens as their origin. The
// horizontal power comes from a circular section. Its axis is canted
// relative to the weaker vertical cylinder in the frame.
inline V bounce(V direction,V normal){
 return direction-normal*(2*dot(direction,normal));
}
inline V crossInterface(V incidence,V normal,float ratio){
 float c=-dot(normal,incidence);
 float t=1-ratio*ratio*(1-c*c);
 if(t<=0)return bounce(incidence,normal);
 return incidence*ratio+normal*(ratio*c-sqrtf(t));
}
inline float fresnel(float cosine,float ratio){
 float r=(1-ratio)/(1+ratio);
 float k=sat(1-cosine);
 return sq(r)+(1-sq(r))*sq(sq(k))*k;
}
struct Lens{
 V centre;
 float radius,offset,base,tilt,powerY,bank,index,thickness;
 float prescriptionX,prescriptionY,prism;
 explicit Lens(bool second){
  centre=second?V(686,177,-68.4f):V(526,182,4.39f);
  radius=second?161.f:368.f;
  offset=radius*(second?.346f:.266f);
  base=sqrtf(radius*radius-offset*offset);
  bank=second?.336f:.094f;
  tilt=.09f+bank*offset/base;
  powerY=second?.00388f:.00236f;
  index=1.595f;
  thickness=second?4.06f:3.81f;
  prescriptionX=second?.00147f:.00158f;
  prescriptionY=second?.00123f:.00156f;
  prism=second?.051f:-.0045f;
 }
 struct Surface{
  float z,dx,dy;
  V normal() const{return unit(V(-dx,-dy,1));}
 };
 Surface surface(V point,bool back=false)const{
  V p=point-centre;
  float x=p.x+offset+bank*p.y;
  float a=sqrtf(max(1.f,radius*radius-x*x));
  float k=x/a;
  float sag=centre.z+a-base+tilt*p.y-.5f*powerY*p.y*p.y;
  float dx=-k,dy=tilt-bank*k-powerY*p.y;
  if(back){
   sag-=thickness+.5f*(prescriptionX*sq(p.x)+prescriptionY*sq(p.y))+prism*p.x;
   dx-=prescriptionX*p.x+prism;
   dy-=prescriptionY*p.y;
  }
  return {sag,dx,dy};
 }
 V reach(V start,V d,bool back)const{
  float s=thickness;
  for(int j=0;j<3;j++){
   V p=start+d*s;
   auto q=surface(p,back);
   float residual=q.z-p.z;
   float rate=d.z-q.dx*d.x-q.dy*d.y;
   s+=fabsf(rate)>.0001f?residual/rate:0.f;
   s=std::clamp(s,0.f,21.f);
  }
  return start+d*s;
 }
 struct OpticalPath{
  V exit,direction,flint;
  V front,reflection,second,ghost;
  float transmission,coating,veil;
 };
 OpticalPath path(V p,V incident)const{
  OpticalPath ray;
  auto outer=surface(p);
  p.z=outer.z;
  V facing=outer.normal();
  V glass=crossInterface(incident,facing,1/index);
  ray.front=p;
  ray.reflection=bounce(incident,facing);
  ray.coating=fresnel(-dot(incident,facing),1/index);
  ray.exit=reach(p,glass,true);
  V inside=surface(ray.exit,true).normal();
  ray.direction=crossInterface(glass,inside,index);
  ray.veil=fresnel(-dot(glass,inside),index);
  float span=sqrtf(dot(p-ray.exit,p-ray.exit));
  ray.transmission=(1-ray.coating)*(1-ray.veil)*expf(-.0048f*span);
  // A second wavelength for the weak dispersive rim of the glass.
  V cool=crossInterface(incident,facing,1/(index+.012f));
  ray.flint=crossInterface(cool,inside,index+.012f);
  // The weaker image, reflected at the inner face, travels back
  // through the outer interface before reaching the room light.
  V inward=bounce(glass,inside);
  ray.second=reach(ray.exit,inward,false);
  auto leave=surface(ray.second);
  ray.ghost=crossInterface(inward,-leave.normal(),index);
  return ray;
 }
};
}
