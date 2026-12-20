#pragma once
#include "alpine.h"

// Asymmetric support and damped impulse response of the shoulder girdle.
// Times are expressed in seconds from the end of the reach. Brisk weight
// transfer onto a planted pad is followed by a smaller chest rebound.
struct Support {
 float pressure=0,tilt=0,pulse=0,flutter=0,bank=0,advance=0,drag=0,exertion=0,breath=0;
 float leg[4]={0,0,0,0};
 float slap[4]={0,0,0,0};
 void strike(int j,float side,float f,float land,float lift,float mass=1){
   float dt=(f-land)/30.f;
   float release=(f-lift)/30.f;
   if(dt<-.81f||release>1.41f)return;
   float plant=step(-.123f,.26f,dt)*step(.353f,-.287f,release);
   float shift=step(-.364f,.119f,dt)*step(.29f,-.42f,release);
   float dip=step(-.14f,.113f,dt)*expf(-max(0.f,dt-.076f)*4.96f);
   float vibration=sinf(15.6f*dt)*expf(-5.22f*max(0.f,dt))*step(-.029f,.027f,dt);
   float swing=step(-.291f,.231f,release)*step(.874f,.217f,release);
   float rebound=sinf(10.46f*dt)*expf(-2.945f*max(0.f,dt))*step(-.16f,.072f,dt);
   float snap=sinf(22.54f*release)*expf(-4.17f*max(0.f,release))*step(.047f,.136f,release);
   pressure+=mass*dip;
   pulse+=mass*rebound;
   tilt+=mass*side*shift;
   flutter+=mass*(vibration+.47f*snap);
   bank+=side*mass*(.81f*dip+.29f*swing);
   advance+=mass*(.81f*swing-.46f*dip);
   drag+=side*mass*(.51f*dip-.74f*swing);
   exertion+=mass*gauss((release-.289f)/.66f);
   leg[j]+=plant;
   slap[j]+=.81f*vibration+.58f*snap;
 }
};
