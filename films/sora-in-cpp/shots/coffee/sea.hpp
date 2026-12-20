#pragma once
#include "waves.hpp"
#include "spray.hpp"
#include "circulation.hpp"
#include "skylight.hpp"

namespace wake {
struct Surf {
 VesselWash a,b;
 Porcelain cup;
 Convection water;
 FoamCloud cloud;
 Skylight box;
 float t,phase,focus,pressure,late,turn,opening,fizz,lip,shadow,clearance,farDepth,mirror,second,shoulder,shaft;
 float rolling,flowEdge;
 float heap,ledge,heapSize,bridgeBow,stern,sternV;
 vector<Waves> waves;
 Surf(const Stage& s,int width,const Basin& basin):a(s.A),b(s.B),cup(s.t),water(s.t),cloud(basin,s.t),box(s.t),t(s.t),phase(t*31),
  focus(track({{0,149},{1.4f,188},{3.7f,192},{5,210},{6.5f,203},{8.5f,168},{11,185},{13,215},{15,218}},t)),
  pressure(step(1.35f,2.73f,t)*step(5.2f,4.45f,t)),late(step(8.65f,10.54f,t)),
  turn(step(5.2f,7,t)*step(10.25f,8.62f,t)),opening(step(1.6f,0,t)),
  fizz(step(4.19f,2.14f,t)+.32f*step(6.7f,8.56f,t)),
  lip(step(3.45f,5.3f,t)),shadow(step(6.54f,8.19f,t)),clearance(step(4,6,t)*step(7.75f,6.7f,t)){
  shoulder=track({{0,22},{.7f,29},{1.6f,42},{2.24f,47},{2.7f,42},{3.2f,39},{3.7f,26},{4.5f,19},{5.6f,11},{6.36f,10},{7.46f,6},{8.3f,0},{15,0}},t);
  shaft=track({{0,-.41f},{1.53f,-.29f},{2.31f,-.44f},{3.66f,-.52f},{4.9f,-.51f},{7.28f,-.18f},{15,.1f}},t);
  // Depth of the far-side meniscus in shade, measured at the center of the cup.
  farDepth=track({{0,25},{1.4f,27},{2.7f,21},{4,23},{5.3f,24},{6.6f,27},{7.4f,24},
                  {8.4f,21},{9.2f,17},{9.8f,10},{10.4f,8},{11.3f,13},{12.5f,10},
                  {13.5f,15},{14.01f,17},{14.51f,35},{15,66}},t);
  mirror=step(.75f,1.8f,t)*step(5.15f,3.5f,t);
  second=step(7.26f,8.35f,t)*step(10.9f,9.56f,t);
  rolling=step(3.47f,4.81f,t)*step(7.49f,6.01f,t);
  flowEdge=track({{0,321},{4.25f,392},{4.99f,416},{5.43f,431},{5.92f,451},{6.38f,471},{7.22f,509},{8,544}},t);
  // Crema piles against the stem, then slides aft down the low side
  // of the hull. The clumps travel more slowly than the underlying water.
  heap=step(4.46f,5.57f,t)*step(8.21f,7.63f,t);
  ledge=track({{4.45f,69},{4.95f,53},{5.57f,51},{6.12f,41},{6.51f,31},
       {6.88f,16},{7.34f,7},{7.91f,-4}},t);
  heapSize=track({{4.5f,18},{5.1f,19},{5.7f,23},{6.25f,23},{6.81f,25},
       {7.36f,24},{7.82f,27},{8.31f,18}},t);
  bridgeBow=step(3.62f,4.97f,t)*step(8.41f,7.43f,t);
  stern=b.x-.91f*b.fx*b.l-5.3f;
  sternV=(b.z-1.44f*b.fz*b.l)*se;
  waves.reserve(width+2);
  for(int i=-1;i<=width;i++)waves.emplace_back((i+.5f)/s.zoom,t,cup,a,b);
 }
 WaterLine eval(float x,float v,const Waves& w) const {
  float passing=step(4.87f,6.75f,t)*step(9.39f,8.67f,t);
  float sweep=step(461,294,x)*step(220,134,v);
  float cross=(t-7.58f)*passing*sweep;
  float xn=x+phase*.56f+16.9f*cross,yn=v-t*3.88f+4.4f*cross;
  // Large ripples move outward in the travelling current. Short secondary
  // ridges cross one another and catch sharp reflections near breaking tips.
  float wx=x-275,wy=(v-175)*1.9f;
  float wx1=wx*.0131f+wy*.012f+t*.96f,wy1=wy*.027f-wx*.0066f-t*1.1f;
  float swirl=sinf(.015f*x-.037f*v+t*1.26f);
  xn+=9*sinf(wy1*.61f)+6*swirl+23*turn;
  yn+=7*sinf(wx1*.73f)+2.6f*swirl;
  float n1=waveNoise(.0051f*xn+.0037f*v,.0105f*yn+.0012f*x);
  float n2=waveNoise(.0109f*xn-.0046f*v,.021f*yn+.0061f*x);
  auto waves=water.flow(x,v,t);
  float a1=waves.longLift*.785f,a2=waves.capillary,a3=waves.crimp,a4=waves.salt;
  float da=a.dist(x,v/se),db=b.dist(x,v/se);
  float d=min(da,db);
  float ribbon=3.61f*a1+2.2f*n2+1.13f*a2+.57f*a3;
  float age=w.trace.edge(v,ribbon);
  float tide=w.tide.edge(v,2.1f*ribbon);
  float eddy=10*n1+8*n2+5*a2+2*a3;
  // Cream expelled at the hull leaves a moving cusp and a slacker wake
  // downstream. Its drift remains independent of the local wave phase.
  auto milk=cloud.sample(x,v/se);
  float renewal=step(.11f,.61f,milk.density+.041f*a3+.052f*a2);
  float streak=2.28f*a1+1.87f*n2+.96f*a2+.37f*a3;
  float ageBrush=step(1,.47f,abs(v-w.trace.y+streak)/(w.trace.width+1.1f));
  float strand=step(.16f,.83f,age)*w.trace.weight;
  float tideBrush=step(.05f,.69f,tide);
  float channel=step(.1f,.81f,-.35f*n1+.54f*n2+.31f*a2+.19f*a3);
  float held=step(8,-8,d+eddy*.49f);
  float trail=max(renewal,held*.79f);
  float early=step(1.89f,.64f,t);
  float drift=step(10.03f,11.31f,t);
  float bridge=mix(.96f,.72f,drift)+.11f*early;
  float veil=bridge*(.83f+.17f*ageBrush)*strand*(1-.43f*channel);
  float broken=tideBrush*(1-.41f*channel)*(.79f+.31f*a1);
  trail=max(trail,max(veil,broken));
  float old=step(.32f,.88f,a1*.77f+n2*.55f+.21f*a3);
  float rip=step(.21f,.69f,a2*.51f+n2*.57f+.42f*a3);
  trail=clamp(trail*(1-(.17f+.41f*fizz)*old*step(14,52,d)));
  float west=step(81,0,x)*step(11.25f,12.13f,t)*step(14.8f,13.6f,t);
  trail=max(trail,west*step(51,30,fabs(v-217+10*n2)));
  float after=step(12,13.7f,t);
  if(after>.001f){
   float center=mix(214.f,155.f,step(13.1f,14.9f,t));
   float back=step(47,17,fabs(v-center-23*sinf(x*.017f+t*1.13f)+4*n2))*step(a.x+58,a.x-19,x);
   trail=max(trail,after*back);
   float split=step(1.4f,.88f,sq((x-a.x+42)/47)+sq((v-center-7*n2)/23));
   trail*=1-after*split*step(11,56,d);
  }
  float wash=0;
  float front=0,astern=0,eyelet=0;
  if(t>2.35f&&t<9.75f){
   float q=step(2.35f,3.49f,t)*step(9.75f,8.46f,t);
   float f=clamp((v-b.z*se)/(a.z*se-b.z*se+31));
   float start=b.x+19*turn;
   float end=a.x+77;
   float center=mix(start,end,f*f*(2-f))-.19f*(v-b.z*se);
   float k=(x-center+12*n2+7*n1+7*a2)/(51+20*clearance);
   float base=step(b.z*se-25,b.z*se+15,v)*step(a.z*se+76,a.z*se+21,v);
   wash=step(1.13f,.80f,abs(k))*base*q;
   trail=max(trail,wash*clamp(.79f-.37f*rip-.21f*old+.23f*n1));
   float rx=(x-a.x-ledge+2.37f*n1+1.61f*a2)/(43+14*turn);
   float rz=(v-a.z*se-37+.14f*(x-a.x-ledge)+1.34f*n2)/24;
   front=heap*bell(rx)*bell(rz)*(1+.087f*n2+.051f*a1+.078f*a2);
   front+=heap*.43f*bell(rx+.71f)*bell(rz-.31f);
   trail=max(trail,step(.016f,.37f,front));
   // The smaller vessel cuts downward through its cushion of aerated
   // milk. A breaking, angled front is carried along by its stern.
   float bx=x-stern+3.61f*n2;
   float bv=v-sternV+.25f*bx+2.17f*n1;
   float boil=.54f*a2+.31f*n2+.27f*a3+.21f*n1;
   float wedge=bell((bx-8.6f)/41)*bell((bv+3.9f)/22);
   float finger=bell((bx-34.9f+.71f*bv)/14)*bell((bv+22.1f)/47);
   float chain=bell((bx+26.91f-.23f*bv)/34)*bell((bv-17.8f)/25);
   // A sliding cap sweeps from the port side towards the rudder
   // while the far hull rotates upwards into the key.
   float follow=step(5.94f,6.94f,t)*step(8.66f,7.83f,t);
   float swept=step(6.03f,7.91f,t);
   float chaseX=b.x-27+15.f*swept;
   float chaseV=b.z*se+44-16*swept;
   float crossX=x-chaseX+2.77f*n2+1.89f*a2;
   float crossV=v-chaseV+.47f*crossX+3.6f*n1;
   float pillow=follow*bell(crossX/71)*bell((crossV-3.1f)/26);
   astern=bridgeBow*(.81f*wedge+.39f*finger+.37f*chain)*(1+.16f*boil);
   astern=max(astern,pillow*(.86f+.09f*boil+.073f*a2));
   eyelet=bridgeBow*bell((bx-1.1f)/11)*bell((bv+3)/9);
   trail=max(trail,step(.061f,.37f,astern+.043f*boil*wedge));
   trail*=1-.26f*eyelet;
   float puddle=step(5.76f,6.26f,t)*step(8.31f,7.42f,t);
   float lip=step(4.19f,4.88f,t)*step(8.71f,7.84f,t);
   float lee=step(-2,-13,db)*step(2,14,b.z*se+44-v);
   float shine=step(.11f,.69f,n1+.31f*a1-.33f*a2);
   trail=max(trail,lee*lip*(.74f+.21f*shine));
   float nozzle=bell((x-a.x-96-4.1f*n1)/46)*bell((v-a.z*se-1.13f*a1)/27);
   trail*=1-puddle*nozzle*step(6,36,d)*(.91f+.07f*a2);
   float cork=step(7.17f,7.78f,t)*step(9.36f,8.76f,t);
   float cushion=bell((x-b.x+43.f+4.1f*a1)/93.f)*bell((v-b.z*se-18.f+2.6f*n2)/34.f);
   trail=max(trail,cork*step(.17f,.53f,cushion)*clamp(.89f+.13f*boil));
  }
  float collar=0;
  if(shoulder>.01f && da<72){
   float u=((x-a.x)*a.fx+(v/se-a.z)*a.fz)/a.l;
   float side=(-(x-a.x)*a.fz+(v/se-a.z)*a.fx)/a.w;
   float tail=step(-1.11f,-.7f,u)*step(.89f,.4f,u);
   float ridge=bell((side-1.32f+eddy*.006f)/.73f);
   float knot=bell((u-shaft+.059f*a2+.042f*n1)/.52f);
   collar=step(.06f,.63f,side)*tail*ridge*(.32f+.74f*knot);
   collar*=1+.094f*n2+.083f*n1+.062f*a2;
   trail=max(trail,step(.077f,.45f,collar));
  }
  // Dynamics and foam coverage are independent. The liquid height comes
  // from the swell, wall displacement and breaking crests, so a hole in
  // a layer of foam never leaves an extruded wall on the next scanline.
  float c1=sin(.58f*wx1+.31f*wy1+.7f*n1+.31f*a1);
  float c2=cos(1.05f*wy1+.36f*wx1+1.29f*swirl+.54f*a1);
  float c3=sin(2.01f*wx1+.82f*wy1+.57f*a1);
  float q1=waves.drag;
  float longWave=2.39f*c1+1.43f*c2+.54f*c3+2.38f*n1+3.32f*a1+1.09f*a2+.97f*q1;
  float cresting=step(.22f,.76f,a1*.33f+n2*.43f+a2*.37f+q1*.23f);
  float sharpness=.59f+.96f*cresting+.23f*opening;
  float cap=(.48f*a3+.153f*a4)*sharpness;
  float height=longWave+cap;
  // Near the cross-current, a long low ridge catches the window first.
  // A steeper wave travels out of its arc up the starboard side.
  float pocket=sin(.084f*yn+.021f*xn+1.78f*t+1.31f*n1);
  float rush=sin(.147f*yn-.031f*xn-1.37f*t+.89f*a1);
  float slope=step(4,87,d)*step(262,167,v);
  float waterline=step(256,402,x);
  float shear=(.43f+.54f*slope+.54f*waterline);
  height+=shear*(1.72f*pocket+.71f*rush+.53f*a2);
  height+=.81f*step(.08f,.74f,n1+.38f*a2)*rush;
  float slosh=step(-9,19,d)*step(107,12,d)*sin(d*.14f-2.92f*t+.59f*n1);
  float launch=1.05f*sin(da*.056f-2.91f*t+n2)+1.11f*sin(db*.068f-3.61f*t+.41f*n1);
  height+=launch+.91f*slosh;
  float lift=milk.rise/sqrt(1.f+.009f*sq(milk.rise));
  float blanket=1.62f*(.63f*ageBrush*w.trace.weight+.37f*tideBrush);
  float cusp=bell((d-6)/11)*clamp(2.4f+2.2f*n2+1.1f*a2,.1f,5.1f);
  height+=shoulder*collar+lift*1.21f+milk.body*3.56f+blanket+cusp;
  float wedge=clamp(.73f*front+1.28f*astern);
  height=mix(height,height*.42f+2.1f,wedge);
  height+=front*heapSize+astern*(24.9f+2.14f*n2+1.68f*a2)-eyelet*1.16f;
  // Deflected wave on the lee of the silver ship. The outer foot moves
  // down-current first. The inner curl folds back on itself before thinning.
  if(rolling>.001f){
   float reach=step(64,137,v)*step(287,236,v);
   float r=(v-172)*.013f;
   float center=flowEdge-32*sq(r-.19f)+9*n1+3.2f*a2;
   float across=x-center;
   float wake=bell(across/29)*reach*rolling;
   float tooth=waveNoise(.075f*(x-22*t)+.083f*v,.11f*v-.035f*x+.36f*t);
   float shear=waveNoise(.028f*(x-28*t)-.032f*v,.084f*v+.041f*x-.71f*t);
   height+=wake*(21.4f+6.6f*n1+5.1f*a2+3.44f*shear+.91f*tooth);
   height-=reach*rolling*9.4f*bell((across-33)/25);
   trail=max(trail,wake*step(.05f,.85f,.31f*shear+.16f*a3+.41f*tooth+.3f*n1)*.63f);
  }
  float undercut=0,suspended=0;
  w.suspension.submerge(v,d,n1,n2,a1,a2,a3,height,trail,undercut,suspended);
  if(t>8.37f){
   float head=step(8.37f,9.47f,t)*step(13.3f,12.4f,t);
   float bowX=a.x+99.f*a.fx;
   float bowV=(a.z+115.f*a.fz)*se;
   float along=x-bowX+1.13f*a1+1.42f*n2;
   float foamRun=v-bowV+2.5f*a2+.37f*a1+.89f*along*a.fx;
   float scoop=bell(along/21.f)*bell(foamRun/15.f)*head;
   float skirt=bell((along-26.f*a.fx)/49.f)*bell((foamRun+11.1f)/27.f)*head;
   float patch=scoop*.57f+skirt*.74f;
   trail=max(trail,step(.067f,.47f,patch)*clamp(.86f+.19f*a2+.15f*a3));
   height+=scoop*8.71f+skirt*(3.3f+1.17f*a2);
  }
  if(t>8.7f&&t<12.6f){
   float trough=step(8.7f,10.18f,t)*step(12.6f,11.2f,t);
   height-=8*trough*bell((x-a.x-22)/25)*bell((v-a.z*se-42)/27);
  }
  float lightBias=.097f*n1+.051f*a1+.058f*n2+.11f*sinf(wy1*.91f+1.4f*n2);
  WaterLine e{height,trail,step(-5,28,d),lightBias,0,0,0,0,0,undercut,suspended};
  w.splash.raise(x,v,n1,n2,e);w.wave.raise(x,v,n1,n2,e);
  w.bank.raise(x,v,n1,n2,e);w.surge.raise(x,v,n1,n2,e);
  w.counter.raise(x,v,n1,n2,e);
  float swell=step(4,38,e.swell);
  e.contact=mix(e.contact,1.f,swell);
  e.h=e.swell+height*(1-swell*(.43f+.33f*e.breaker))+.62f*a4*swell;
  if(w.wave.turbulent<1)e.h=mix(e.h,e.swell,(1-w.wave.turbulent)*swell);
  e.foam*=1-swell*e.breaker;
  e.contact*=1-.61f*eyelet;
  return e;
 }
 static V bubble(V c,float u,float v,float amount){
  int a=int(floorf(u)),b=int(floorf(v));
  uint32_t seed=hash32(89747u*uint32_t(a)+436087u*uint32_t(b));
  float r=.036f+.387f*fourth((seed&255)/255.f);
  float x=(u-a-.5f)-((seed>>8&255)/255.f-.5f)*(.79f-1.5f*r);
  float y=(v-b-.49f)-((seed>>16&255)/255.f-.5f)*(.78f-1.5f*r);
  y*=1.03f;
  x-=.12f*y;
  float q=(x*x+y*y)/(r*r);
  if(q>1.28f)return c;
  float bsize=clamp(7*(r-.11f))*(.5f+.5f*(seed>>24)/255.f);
  float deep=(1-step(.33f,.85f,q))*bsize*clamp(.92f+.61f*y/r);
  float glaze=peak((q-.91f)*3.6f);
  float glint=bell((x/r+.27f)*5)*bell((y/r+.45f)*5);
  c*=V(1)-V(.77f,.87f,.99f)*(deep*amount);
  c+=V(63,61,57)*((.74f-.63f*y/r)*glaze+glint*3.41f)*amount;
  return c;
 }
 V crema(float x,float v,WaterLine e,V n,float tangle,float glare,float steep,float ripple)const{
  float drag=step(236,369,x)*step(4.37f,5.47f,t)*step(8.83f,8.16f,t);
  float surface=x+phase*.63f-(t-6.49f)*37.81f*drag;
  float depth=v*1.73f-t*8.3f-.94f*e.h-(t-6.49f)*18.7f*drag;
  float broad=noise(.032f*surface+.02f*depth,.053f*depth);
  float u=surface+6.2f*broad+4.2f*noise(surface*.049f,depth*.12f);
  float w=depth+3.3f*noise(surface*.04f,depth*.055f);
  float grit=noise(x*1.18f+w*.21f+phase,w*1.13f);
  float flecks=noise(u*.53f,w*.31f)+.55f*noise(u*1.15f,w*1.11f);
  float aerated=noise(u*.093f,w*.063f);
  float cast=step(-.74f,.92f,dot(n,key));
  float k=clamp(n.y*.339f+cast*.507f+.041f*grit+.041f*flecks+
     .073f*aerated+.079f*broad+.061f*e.bias-.092f);
  // An old film has drained between the many pinhead bubbles. The
  // diffuse face of the floating crest is smooth in the grazing light.
  float froth=clamp(.81f+.13f*broad+.061f*aerated+.054f*grit+.059f*flecks
                    -.44f*(1-clamp(n.y))-.17f*(1-e.contact));
  k=mix(k,froth,e.suspended*.87f);
  float wave=step(13,71,e.swell);
  float head=step(.06f,.82f,e.lip);
  k=mix(k,clamp(.65f+.19f*broad+.1f*aerated+.093f*ripple+.054f*tangle-.17f*steep+.38f*head),wave*.75f);
  float age=clamp(fizz*.65f+wave*.77f+step(255,316,v)*.28f);
  float wet=step(.58f,.17f,e.foam);
  V caramel=mix(V(80,43,15),V(205,157,82),step(.13f,.58f,k));
  V c=mix(caramel,V(248,239,208),step(.50f,.9f,k));
  c=mix(c,V(232,224,204),(.47f-.39f*age)*step(.15f,.76f,k));
  c*=1+.034f*grit+.052f*flecks-.18f*wet;
  c+=V(22,23,28)*(.52f*step(.42f,.84f,k)+.41f*glare);
  V gold=mix(V(107,44,10),V(248,205,133),step(.18f,.78f,k+.19f*broad));
  gold+=V(54,52,41)*head;
  c=mix(c,gold,clamp(e.gold*wave));
  c=mix(c,V(245,238,214),clamp(wave*step(.46f,.11f,e.gold)*.59f));
  float pores=clamp(.67f+age*.33f);
  float clump=step(.84f,.17f,.47f+broad*.41f+.2f*flecks);
  c=bubble(c,u*.064f,w*.064f,pores*.94f*clump);
  c=bubble(c,u*.11f,w*.11f,pores*.95f);
  c=bubble(c,(u+1.5f*aerated)*.20f,(w-.86f*flecks)*.21f,pores*.68f);
  c=bubble(c,u*.46f,w*.46f,pores*.52f);
  c=bubble(c,u*1.15f,w*1.15f,pores*.17f);
  c*=.65f+.35f*e.contact;
  return capped(c);
 }
 #include "returning.hpp"
 #include "breaker.hpp"
 #include "window.hpp"
 V light(float x,float v,WaterLine e,float sx,float sz,float far,const Waves& profile,V& normal)const{
  float y=v-ce*e.h;
  float drift=step(5.09f,6.68f,t)*step(9.33f,8.55f,t);
  float u=x+(.58f+.51f*step(288,42,x))*phase;
  u+=(12.f-19.3f*step(333,473,x))*(t-7.67f)*drift;
  float hair=waveNoise(.031f*u+.032f*y,.063f*y-.011f*x+.21f*t);
  float rough=waveNoise(.061f*u+.049f*y+.27f*hair,.12f*y-.017f*x-.15f*t);
  float small=waveNoise(.125f*u-.21f*y+.22f*hair,.263f*y+.03f*x+.21f*t);

  float strength=step(.4f,2.7f,-sz)*step(12,42,e.swell);
  float ripple=sinf(.031f*x+.19f*y+2.27f*t+1.56f*rough);
  float fire=noise(.019f*x+.017f*y+t*.56f,.041f*y-.007f*x);
  float caustic=noise(.0094f*(x+phase),.019f*y-.005f*x+t*.22f);
  float ridge=.14f*ripple+.35f*rough+.46f*fire+.14f*small+.17f*caustic;
  float capillary=.049f+.078f*step(42,201,v)+.026f*step(4.56f,5.74f,t)*step(8,6.8f,t);
  sx+=capillary*(.63f*rough+.42f*small+.69f*hair);
  sz+=capillary*(.71f*ripple+.64f*small+.77f*hair);
  V n=unit({-sx,1,-sz*se});
  V ray=reflected(n);
  normal=n;
  auto window=mirrorView(x,v,e,n,ray,rough,small,fire,caustic,far,profile);
  float glare=window.exposure;
  V c=window.color;
  // Crema in the wake is a porous layer with a moving contact edge.
  // Its thickness falls off as the liquid rolls into a vertical sheet.
  float edgeNoise=.21f*rough+.15f*small+.17f*caustic;
  float film=t>6.55f&&t<12.41f?step(4,21,e.swell):step(8,35,e.swell);
  float layer=step(.21f,.73f,e.foam+(1.1f-.87f*e.suspended)*edgeNoise)*step(0,.19f,e.foam);
  V dry;
  if(film>0||layer>0)dry=crema(x,v,e,n,rough,glare,strength,ripple);
  c=mix(c,dry,layer*(1-film));
  if(e.undercut>0){
   V caramel=mix(V(11,4,2),V(87,30,9),clamp(.48f+.39f*fire+.36f*caustic+.31f*ridge));
   c=mix(c,caramel,e.undercut*.94f);
  }
  if(film>.0001f){
   V head=(t>6.55f&&t<12.41f)
    ? returningCrest(x,v,e,n,ray,dry,rough,small,fire,caustic,ripple,glare,ridge)
    : roller(x,v,e,n,ray,dry,rough,small,fire,caustic,ripple,glare,ridge);
   c=mix(c,head,film);
  }
  float rim=8*step(60,355,x)*step(8,9.2f,t)*step(13.11f,11.8f,t);
  float line=step(8+9*late,41+9*late,v-far-farDepth-rim+15*caustic+7*rough+7*ripple);
  c=mix(V(10,9,10)+V(9,6,5)*step(36,535,x),c,line);
  return capped(c,298);
 }
 float trackBand(float x,float v,float far,const Waves& p,float grain,float swell)const{
  float d=x-p.shadowX;
  float width=83+7*swell+7*late-16*step(10.26f,11.4f,t)*step(12.23f,11.81f,t);
  float opening=step(10.65f,11.45f,t)*step(12.02f,11.61f,t);
  float drift=step(12.7f,13.64f,t);
  float taper=step(1.16f,.6f,fabs(d)/width);
  float height=12+3*grain+3*swell+3.66f*late+7.9f*turn-4.9f*opening+2.2f*drift;
  float curve=(.085f-.18f*turn)*d+.00123f*d*d;
  float elevation=v-p.shadowY+grain*3.1f+swell*3.21f+curve;
  float band=step(height+3,height*.42f,fabs(elevation));
  return 1-.98f*shadow*taper*band;
 }
};
inline void sea(const Stage& stage,int w,int h,vector<Env>& out,const Basin& basin){
 Surf surf(stage,w,basin);
 float zoom=stage.zoom;
 float frame=stage.t*30;
 float hidden=step(61,96,frame)*step(193,182,frame);
 float bridge=step(133,169,frame)*step(194,187,frame);
 float finished=step(157,181,frame);
 vector<float> near(w),far(w),rim(w,1e5f);
 for(int x=0;x<w;x++){
  float u=(x+.5f)/zoom;
  near[x]=mix(surf.cup.front(u),423.f,hidden);far[x]=surf.cup.back(u);
 }
 for(int i=0;i<w*h;i++){
  int x=i%w,y=i/w;
  float u=(x+.5f)/zoom,v=(y+.5f)/zoom;
  out[i]=surf.cup.outside(u,v,near[x],far[x],zoom);
 }
 // Walk each column of the orthographic sightlines near to far. Every
 // projected segment connects to the previous one, so once the surface
 // has crossed a pixel it cannot be exposed again behind a nearer fold.
 // Avoid evaluating expensive optics and foam on those occluded faces.
 float dy=1.f/min(2.25f,zoom);
 int n=w+2;
 vector<WaterLine> back(n),row(n),next(n),ahead(n);
 auto fill=[&](vector<WaterLine>& p,float v){
  for(int x=-1;x<=w;++x)p[x+1]=surf.eval((x+.5f)/zoom,v,surf.waves[x+1]);
 };
 vector<int> top(w);
 for(int x=0;x<w;++x)top[x]=min(h-1,int(near[x]*zoom-.5f));
 vector<float> bands;
 bands.reserve(928);
 for(float v=-15;v<387;v+=dy)bands.push_back(v);
 float last=bands.back();
 fill(ahead,last+2*dy);fill(next,last+dy);fill(row,last);
 for(int band=int(bands.size())-1;band>=0;--band){
  float v=bands[band];
  fill(back,band>0?bands[band-1]:v-dy);
  for(int x=0;x<w;++x){
   if(v<far[x])continue;
   auto a=row[x+1],b=next[x+1];
   float start=(v-ce*a.h)*zoom-.5f, stop=(v+dy-ce*b.h)*zoom-.5f;
   int y0=max(0,int(ceilf(start))),y1=min(top[x],int(ceilf(stop))-1);
   if(bridge>0&&v>=surf.waves[x+1].wave.v-13&&v<=surf.waves[x+1].wave.v+1)
    rim[x]=min(rim[x],v-ce*a.h);
   if(y0>y1)continue;
   top[x]=y0-1;
   float left=(row[x+2].h-row[x].h)*zoom*.5f;
   float right=(next[x+2].h-next[x].h)*zoom*.5f;
   float startSlope=(b.h-back[x+1].h)*(.5f/dy);
   float endSlope=(ahead[x+1].h-a.h)*(.5f/dy);
   float u=(x+.5f)/zoom;
   // Solve for the exact point along a projected segment at each sensor
   // sample. Tall rollers can fill many pixels between two mesh rings.
   for(int y=y0;y<=y1;y++){
    float f=clamp((y-start)/(stop-start));
    float sx=mix(left,right,f),sz=mix(startSlope,endSlope,f);
    float d=v+f*dy;
    WaterLine q{
     mix(a.h,b.h,f),mix(a.foam,b.foam,f),mix(a.contact,b.contact,f),mix(a.bias,b.bias,f),
     mix(a.swell,b.swell,f),mix(a.lip,b.lip,f),mix(a.gold,b.gold,f),
     mix(a.breaker,b.breaker,f),mix(a.run,b.run,f),mix(a.undercut,b.undercut,f),mix(a.suspended,b.suspended,f),
     mix(a.breakDepth,b.breakDepth,f),mix(a.breakHeight,b.breakHeight,f)
    };
    V n;
    auto color=surf.light(u,d,q,sx,sz,far[x],surf.waves[x+1],n);
    float z=d*ce/se+se*q.h;
    float dist=fabs(d-surf.focus);
    float aperture=clamp(.59f+.47f*sq(dist*.0091f)+.0088f*dist,.37f,4.31f);
    aperture*=1-.31f*step(12,77,q.swell)*step(238,300,d);
    aperture*=.97f-.081f*step(110,12,d)-.048f*step(191,86,u)*step(29,113,d);
    aperture*=1.f-.47f*q.foam*step(138.f,223.f,d)*step(320,261,d);
    aperture*=1+q.foam*step(3.68f,1.98f,surf.t)*.72f;
    aperture*=1-q.suspended*.29f;
    aperture*=1+.21f*step(17,56,q.breakHeight)*step(6.9f,7.61f,surf.t)*step(10.68f,9.52f,surf.t);
    float coc=zoom*aperture;
    out[y*w+x]={color,z,coc,n,q.foam};
   }
  }
  ahead.swap(next);next.swap(row);row.swap(back);
 }
 // As the surge reaches the lip, use a single moving silhouette for both
 // materials. The earlier overlap of two independent near surfaces would
 // briefly expose a second rim while the stem was still hidden.
 if(bridge>0){
  for(int x=0;x<w;x++){
   float u=(x+.5f)/zoom;
   float edge=mix(rim[x],surf.cup.front(u),finished);
   for(int y=max(0,int(edge*zoom-.5f));y<h;y++){
    float v=(y+.5f)/zoom;
    if(v<=edge)continue;
    Env a=surf.cup.outside(u,v,edge,far[x],zoom);
    Env& b=out[y*w+x];
    b.c=mix(b.c,a.c,bridge);
    b.coc=mix(b.coc,a.coc,bridge);
    if(bridge>.55f)b.z=a.z;
   }
  }
 }
 Pearls foam(stage,w,h,out);
 foam.advected(surf,basin);
 foam.draw(surf,24.7f,783);
 foam.draw(surf,12.5f,311);
 foam.draw(surf,6.2f,19);
 foam.draw(surf,2.9f,509);
 foam.breaking(surf);
}
} // wake
