#pragma once
#include "groom.hpp"
// A warm window behind the left shoulder separates the long guard hairs.
// The orange wall and the close flame fill opposite sides of the muzzle.
struct FurLight {
 const Pose& a;
 const Lights& lights;
 V sun=lights.sun, bounce=lights.window;
 V evaluate(V p,V n,V axis,V object,float through,float pale,float amber,float occlusion,
            float direct=1,float colour=1,float side=1)const{
  float nSun=dot(n,sun), nWall=dot(n,bounce);
  V lobe=p+n*3.1f+axis*2.3f;
  float castSun=lights.key.light(lobe,6.6f,.095f,3.1f);
  float castWindow=lights.fill.light(lobe,5.3f,.086f,3.1f);
  float castSky=lights.sky.light(lobe,8.f,.07f,3.6f);
  float castFire=lights.fire.light(lobe,6.f,.092f,2.2f);
  direct*=.07f+.93f*castSun;
  occlusion*=.86f+.14f*castSky;
  V toFlame=a.emission(-.05f)-p;
  float d2=len2(toFlame),nFlame=dot(n,norm(toFlame));
  float candle=sat(19000.f/(d2+8000))*a.intensity;
  float diffuse=s(-.42f,.95f,nWall)*(.18f+.82f*castWindow);
  float scatter=(.42f+.58f*s(-.84f,.65f,nFlame))*candle*(.17f+.83f*castFire);
  float awn=s(-.2f,.36f,-n.z);
  float window=(s(.03f,.91f,nSun)*.84f+awn*.23f*s(.1f,.87f,nSun))*direct;
  float rim=powf(sat((.39f-n.z)*2.4f),.84f)*s(-.1f,.78f,nSun);
  V blue=V(58,65,73)*(.9f+.14f*sat(-n.y));
  V ochre=V(78,41,29)*(.48f+.62f*sat(-n.y));
  V c=mix(blue,ochre,amber);
  c+=V(96,55,32)*(diffuse*side);
  c+=V(94,42,17)*(scatter*side);
  c+=V(1,.71f,.33f)*(14.f*sat(-n.y+.04f));
  float fibers=1+.85f*sat(through)*(.5f+.5f*sq(dot(axis,sun)));
  c+=V(12,5,0)*(through*diffuse);
  c+=V(144,103,66)*(window*fibers);
  c+=V(96,84,69)*(rim*direct*fibers);
  c=mix(c,c*V(1.16f,1.3f,1.28f)+V(5,2,0),pale);
  c*=occlusion;
  V cell=object*V(.163f,.145f,.166f);
  float grain=noise(cell)+.42f*noise(cell*2.25f);
  float patch=fbm(object*.037f);
  return c*max(.47f,colour+.061f*grain+.079f*patch);
 }
};
inline V tousle(V p,float micro=1){
 V u=p*V(.145f,.124f,.144f);
 return V(noise(u),noise(u+Y*8),noise(u+Z*9))*micro+V(noise(u*.33f),noise(u*.32f-X*4),noise(u*.34f+Z));
}
