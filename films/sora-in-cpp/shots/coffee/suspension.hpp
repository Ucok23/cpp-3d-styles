#pragma once
// Included after VesselWash in waves.hpp. The strip of crema caught
// between the two hulls is stretched thin over an advancing crest.
// Its lee edge lifts out of the liquid before the film falls back.
// At the second turn a patch of dark fluid emerges behind the stern.
struct Suspension {
 float x=0,weight=0,slack=0,rise=0,front=0,span=0;
 float detached=0,closing=0,curl=0,tidal=0;
 float poolX=0,poolZ=0,poolWidth=1,poolDepth=1,poolAmount=0;
 float arcX=0,arcZ=0,arcWidth=1,arcDepth=1,peel=0;
 float eyeX=0,eyeZ=0,eyeWidth=1,eyeDepth=1,drain=0;
 float active=0,lee=0,bend=0,run=0,advect=0,veil=0;
 Suspension(float u,float t,const VesselWash& a,const VesselWash& b):x(u){
  active=step(8.21f,9.57f,t);
  if(active<=0)return;
  float cross=step(8.88f,10.16f,t);
  float cast=step(9.48f,10.57f,t)*step(11.63f,10.72f,t);
  detached=step(10.75f,12.23f,t);
  closing=step(11.75f,13.38f,t);
  curl=step(13.21f,14.77f,t);
  float delay=step(10.63f,11.68f,t);
  // Release lags behind the black vessel as she yaws away. The silver
  // brig still carries her side of the film along the turn of the bilge.
  float west=mix(a.x+21.f,89.f+41.f*curl,detached);
  float east=b.x-29.f;
  float depth=mix(a.z*se+5.f+11*delay,249.f-14.f*curl,detached);
  float tip=b.z*se+mix(17.f,11.f,detached)-13.f*curl;
  float s=clamp((x-west)/max(107.f,east-west));
  float arc=4*s*(1-s);
  float gust=noise(x*.018f+t*.67f,.63f*t);
  float lateral=x+t*21;
  float crease=waveNoise(.012f*lateral,-.17f*t);
  float capillary=waveNoise(.042f*lateral,.29f*t);
  float flow=waveNoise(.007f*lateral,.1f*t);
  float shadow=.73f*gust+.21f*crease+.16f*capillary;
  float hoop=step(8.92f,9.95f,t)*step(11.26f,10.6f,t);
  float core=bell((x-297-14*cast+8*gust)/(63+13*cross));
  float wide=step(13.15f,14.41f,t);
  float thin=bell((t-11.58f)/.61f);
  float broad=clamp((1-arc)*.93f+.31f*step(319,109,x));
  float narrowing=step(231,292,x)*step(347,317,x);
  span=24.7f+4.7f*shadow+3.1f*flow+15.1f*broad+13.7f*closing;
  span*=(1-.57f*thin*narrowing);
  span+=14.f*step(248.f,109.f,x)*detached;
  span=max(5.1f,span);
  float stripe=step(8.9f,9.75f,t)*step(10.5f,10.11f,t);
  float lift=core*(.58f+.49f*arc);
  float crest=step(8.46f,9.44f,t)*step(11.82f,11.18f,t);
  rise=lift*(10.6f*crest+9.7f*hoop+7.2f*cast);
  float rightReturn=step(b.x-14,b.x+98,x);
  float drag=mix(0.f,12.3f,closing);
  float billow=arc*(4.6f*flow+4.31f*crease+4.6f*gust);
  float center=mix(depth,tip,s)+6.3f*step(355,182,x)+8.f*step(318,425,x);
  center+=billow*(.53f+.39f*detached)+1.73f*shadow;
  center-=7*step(11.1f,12.67f,t)*step(277,135,x);
  center+=4.9f*arc*cast+4.6f*cast*core;
  center-=6.8f*thin*arc;
  center-=4.7f*cast*core;
  center-=drag*rightReturn;
  center-=23.f*wide*step(b.x+148,b.x-74,x)*step(131,256,x);
  // The crest carries a narrow pale surface on top and a hard
  // amber edge where the film separates from the returning liquid.
  front=center+span*(.41f-.18f*cast)+3.2f*stripe;
  weight=step(west-74,west+18,x)*step(east+153,east+47,x);
  weight=mix(weight,step(-54,10,x)*step(609,517,x),detached);
  weight=mix(weight,1.f,wide);
  slack=step(86,166,x)*step(east+6,east-31,x);
  bend=arc;
  run=step(147,203,x)*step(east+59,east-85,x);
  veil=(.74f+.23f*arc)*crest;
  lee=step(b.x-77,b.x+12,x)*step(b.x+131,b.x+48,x);
  advect=33*t;
  // A tongue drawn out behind the black stern is picked up by the
  // turning flow. It thins first on the outside of the bend.
  poolAmount=step(8.25f,9.42f,t)*step(13.21f,11.54f,t);
  poolX=a.x+92.f-39.f*step(9.44f,11.17f,t);
  poolZ=mix(a.z*se-55,189.f,delay);
  poolWidth=67.f-24.f*detached;
  poolDepth=43.f+5.7f*detached;
  peel=step(11.27f,12.95f,t);
  arcX=a.x+35.3f+28.3f*closing;
  arcZ=a.z*se+17+31.f*curl;
  arcWidth=48.f-16.1f*curl;
  arcDepth=41.f-10.4f*curl;
  drain=step(12.36f,13.29f,t);
  eyeX=a.x-20.f-8.f*curl;
  eyeZ=a.z*se+47+24*curl;
  eyeWidth=36.f+28.f*step(12.51f,13.72f,t)-29.f*step(14.16f,14.89f,t);
  eyeDepth=13.2f+7.4f*step(12.57f,13.76f,t)-3.3f*curl;
 }
 void submerge(float z,float d,float n1,float n2,float longWave,float cap,float salt,
                float& h,float& foam,float& cavity,float& smoothness)const{
  if(active<=0||z<73||z>324)return;
  float gust=waveNoise(.016f*(x+advect)-.009f*z,.026f*z-.0018f*x+.0024f*advect);
  float ruffle=1.51f*longWave+.97f*n1+1.41f*n2+1.21f*cap+.61f*salt+1.26f*gust;
  float shift=ruffle*(.29f+.57f*closing+.37f*(1-slack));
  float dz=z-front+shift;
  float rim=step(-span-2,-span+2.3f,dz)*step(2.7f,-.49f,dz);
  float slackWater=step(1,20,d);
  float hole=0;
  float trail=0;
  if(poolAmount>0){
   float aft=(z-poolZ+3.6f*ruffle)/poolDepth;
   float port=(x-poolX+14.3f*aft+5.1f*ruffle+5.2f*n1)/poolWidth;
   float scallop=.27f*cap+.23f*gust+.39f*n1+.08f*salt;
   float ribbon=step(1.39f,.73f,port*port+aft*aft+scallop);
   float lead=step(-.19f,.81f,aft)*step(1.58f,.96f,aft)*step(.84f,.46f,fabs(port+.43f*aft+.12f*scallop));
   trail=max(ribbon,lead)*poolAmount;
  }
  if(peel>0){
   float west=(z-arcZ+1.54f*ruffle)/arcDepth;
   float hook=(x-arcX+4*ruffle-29*west)/arcWidth;
   float gate=step(1.39f,.61f,fabs(hook))*step(-1.3f,-.46f,west)*step(2.51f,1.81f,west);
   trail=max(trail,peel*gate);
  }
  float bunch=0;
  if(drain>0){
   float q=(x-eyeX+1.7f*ruffle)/eyeWidth;
   float k=(z-eyeZ-3.07f*n1+.91f*ruffle+2.74f*q*q)/eyeDepth;
   float r=q*q+k*k;
   hole=drain*step(1.24f,.78f,r);
   bunch=drain*step(.72f,1.21f,r)*step(1.96f,1.26f,r);
   trail=max(trail,bunch*step(.53f,.08f,-k));
  }
  // The film is stretched over a low saddle. Its edge has very low
  // wave action compared with the liquid visible just underneath it.
  float surface=max(rim*weight,trail);
  float fold=bell((dz+.89f)/16.1f)*rise;
  float thick=step(-span-11,-span+4,dz)*step(10,-.3f,dz);
  float dress=clamp(.39f+.47f*slackWater+.17f*bend);
  float bath=clamp(max(thick*weight,trail)*dress);
  float drift=3.93f+.67f*n1+.41f*cap+.42f*gust;
  float pillow=lee*4.9f*bell((dz+4.6f)/22)*(.93f+.12f*gust);
  float viscosity=clamp(.27f+.63f*run+.19f*slack);
  float tide=mix(h,drift,bath*viscosity);
  tide+=fold*(.93f+.063f*n1)+3.86f*bunch-5.61f*hole+pillow;
  float steep=step(.03f,.54f,weight)*step(2.f,13.f,rise);
  float below=step(-.31f,2.76f,dz)*step(6.91f,4.3f,dz+1.19f*gust+1.3f*longWave)*steep;
  float stains=step(.43f,.89f,.51f*gust+.31f*n1+.21f*salt+.16f*cap);
  float glaze=surface*(.94f-.27f*stains-.09f*n2-.12f*cap);
  float wash=max(foam*(1-.84f*slackWater),glaze)*(1-hole)*(1-below);
  h=mix(h,tide,active);
  foam=mix(foam,wash,active);
  smoothness=active*bath*viscosity;
  cavity=active*clamp(.97f*below+.63f*hole);
 }
};
