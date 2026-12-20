#pragma once
#include "raster.hpp"
namespace wake {
// Surface coordinates. v is the projection of the still liquid plane.
struct WaterLine{
 float h,foam,contact,bias;
 float swell,lip,gold,breaker,run,undercut,suspended;
  float breakDepth=0,breakHeight=0;
};
struct Porcelain{
 float y0,yn,yF,center,t;
 Porcelain(float time):t(time){
  yn=track({{0,296},{.6f,299},{1.3f,309},{2,316},{3,341},{4,347},
            {4.5f,320},{4.9f,271},{5.18f,249},{5.5f,254},{5.68f,257},{6,265},{6.6f,282},
            {7.3f,287},{8,298},{8.5f,307},{9.35f,331},{10,348},{10.75f,342},
            {11.6f,328},{12.8f,318},{13.7f,325},{14.6f,337},{15,348}},t);
  yF=track({{0,-26},{1,-24},{3,-25},{4,-37},{5,-46},{6,-41},{7,-25},{8,-16},{9,-5},{10,-6},
            {11,-10},{12,-13},{13,-20},{14,-13},{15,-5}},t);
  center=228+12*sinf(t*1.2f);
  float drift=step(8.87f,9.91f,t)*step(13.41f,12.38f,t);
  yn-=drift*16.1f;
  y0=step(4.52f,5.34f,t)*step(7.21f,5.73f,t);
 }
 float back(float x) const{return yF+sq(x-center)*.000681f+.00000000054f*fourth(x-center)+11.5f*step(281,494,x)*step(2.51f,3.64f,t)*step(7.81f,5.19f,t);}
 float front(float x) const{
  float k=x-mix(245.f,193.f,y0);
  float crest=(25.f+6.7f*noise(x*.017f,t))*bell((x-431-(t-5.52f)*71)/48)*y0;
  float turn=step(8.7f,9.41f,t)*step(13.82f,12.59f,t);
   float run=step(10.4f,11.19f,t)*step(13.43f,12.11f,t);
   float curl=step(8.67f,9.81f,t)*step(10.54f,9.98f,t);
   return yn-k*k*(.000302f+.00019f*turn+.00017f*run+.000104f*step(6.71f,7.89f,t)*step(9.54f,8.57f,t))-.00000000047f*fourth(k)-crest
               -6.1f*curl-4.2f*run
              +y0*(1.4f*noise(x*.048f,t)+8*noise(x*.009f,t*.53f));
 }
 Env outside(float x,float y,float near,float far,float zoom) const{
  if(y>near){
   float d=y-near;
   float a=step(11.3f,5.1f,d);
   a*=1-step(3.1f,3.7f,t)*step(5.04f,4.63f,t);
   V brown=mix(V(184,130,93),V(74,34,13),step(5,36,d));
   brown=mix(brown,V(53,23,9),step(3.52f,4.4f,t)*step(5.68f,5.4f,t));
   V c=mix(brown,V(251,250,247),a);
   if(y0>0){
    // At the focal pull the breaking wave reads as the lip of the mug.
    float u=x-t*33;
    float d1=noise(u*.019f,d*.047f+t)+.46f*noise(u*.035f,d*.101f);
    float soapy=step(.71f,.93f,d1)*step(8,23,d);
    float shine=step(.59f,.83f,d1-.23f*noise(u*.056f,d*.15f))*step(7,18,d);
    float fade=step(3,24,d+11*d1);
    V film=mix(V(18,4,1),V(83,32,11),step(-.54f,.86f,d1));
    c=mix(c,film,fade*y0*(.77f+.23f*step(146,357,x)));
    float fold=waveNoise(.027f*u+.023f*d,.093f*d+.044f*x-.86f*t);
    float lip=step(.14f,.62f,.46f*fold+.61f*d1+.41f*noise(.019f*x,.083f*(y-18*t)))*step(9,27,d);
    float shoulder=clamp(step(198,54,x)+step(338,464,x)+.27f*step(26,68,d));
    c=mix(c,V(238,235,225),y0*max(.47f*max(soapy,shine),lip*shoulder*.84f));
   }
   c*=1-.04f*step(0,1,x/sw)-.06f*step(22,0,d)*y0;
   c+=V(11,15,22)*a;
   c+=V(68,29,10)*step(32,81,d);
   c+=V(59,55,41)*step(3.6f,7.2f,d)*step(16,7,d)*y0;
   c=mix(c,V(245,245,240),a*.77f);
   return {c,100000.f,zoom*(1.07f+.029f*d)};
  }
  float d=far-y;
  V wall=mix(V(65,14,4),V(145,86,26),step(0,9,d));
  wall=mix(wall,V(179,172,149),step(10,23,d));
  wall*=.65f+.38f*step(150,560,x);
  return {wall,-1000,zoom*2.76f};
 }
};

// Elliptical wake footprint in the ship's rotating frame. The local long
// direction determines how the expelled foam curls off each side.
struct VesselWash {
 float x,z,fx,fz,l,w;
 bool brig;
 VesselWash(const Pose& p):
   x(p.origin.x),z(p.origin.z),fx(cosf(p.heading)),fz(sinf(p.heading)),
   l(p.length*p.scale*(p.silver?83.f:104.f)),w(p.scale*(p.silver?28.f:38.f)),brig(p.silver){}
 float dist(float px,float pz)const{
  float a=((px-x)*fx+(pz-z)*fz)/l,b=((pz-z)*fx-(px-x)*fz)/w;
  float flare=max(a,0.f);
  float d=sqrt(a*a+b*b*(1+(brig?.4f:.26f)*flare));
  return (d-1)*(w+17.f)-4*clamp(-a);
 }
};
// Each pressure crest has a moving center, buoyant head and short leeward
// face. The face folds at the viewing angle and occludes the wake behind it.
struct Ridge {
 float v=0,h=0,span=1,froth=0,warm=0,wet=0;
 float turbulent=1;
 void raise(float x,float z,float a,float b,WaterLine& out)const{
  if(h<.01f)return;
  float k=(z-v+2.36f*b*turbulent)/span;
  if(k>3.1f||k< -2.8f)return;
  float amp=h*(1+(.018f*a+.012f*b)*turbulent);
  float height=amp*bell(k)*step(2.72f,2.01f,fabs(k));
  float strength=step(.76f,1.12f,(height+1.3f)/(2+out.swell));
  out.swell=mix(out.swell,max(height,out.swell),strength);
  float rim=step(-.59f,-.26f,k)*step(.235f,-.12f,k);
  rim=max(rim,step(-.9f,-.5f,k)*step(-.11f,.26f,-k)*.29f);
  out.lip=mix(out.lip,rim*step(11,43,amp),strength);
  // Arc depth on the forward face. At a shallow viewing angle the
  // visible white tip is much thinner than the physical wave height.
  float leeward=(k*span+ce*(amp-height))/(ce*amp+2);
  out.run=mix(out.run,step(.71f,.048f,leeward),strength);
   out.breakDepth=mix(out.breakDepth,k*span+ce*(amp-height),strength);
   out.breakHeight=mix(out.breakHeight,amp,strength);
  float foam=froth*step(11,32,height)*step(.99f,.11f,k-.18f*a-.16f*b);
  out.foam=mix(out.foam,max(out.foam,foam),strength);
  out.gold=mix(out.gold,warm,step(6,32,height)*strength);
  out.breaker=mix(out.breaker,wet,step(2,17,height)*strength);
 }
};
struct Runnel {
 float y,width,weight;
 float edge(float z,float perturb)const{
  return weight*step(width+4,width-2,fabs(z-y+perturb));
 }
};
#include "suspension.hpp"
struct Waves {
 Ridge splash,wave,bank,surge,counter;
 Suspension suspension;
 static auto tipAt(float f){
   constexpr float wake[][6]={
    {10,681,298,287,280,126},{22,586,290,259,280,168},
    {34,518,274,231,282,212},{50,446,239,211,283,276},
    {65,417,226,194,285,331},{78,344,211,178,285,369},
    {92,312,187,164,288,422},{106,351,182,155,289,468},
    {118,373,197,155,288,510},{127,382,205,163,291,540},
    {136,385,211,167,293,575},{145,381,226,178,297,632},
    {154,394,246,192,301,640},{165,408,257,211,308,670},
    {181,440,290,247,313,690}
   };
   return interpolate(wake,f);
 }
 Runnel trace,tide;
 float shadowX,shadowY;
 Waves(float x,float t,const Porcelain& cup,const VesselWash& a,const VesselWash& b):suspension(x,t,a,b){
  float f=t*30;
  float n=noise(.025f*x+t*1.67f,t*.9f);
  float m=noise(.011f*x+t*1.17f,t*.61f);
  float curl=.52f*noise(.053f*x+t*2.1f,t*.49f)+.28f*noise(.134f*x+t*4.11f,t);
  if(t<2.1f){
   float ridge=track({{0,282},{.5f,252},{.88f,260},{1.21f,241},{1.74f,126},{2.1f,90}},t);
   float ampl=track({{0,67},{.54f,88},{1.07f,58},{1.45f,22},{1.89f,0},{2.1f,0}},t);
   float k=x-ridge+4*m;
   float hill=.81f*bell(k/52)+.25f*bell(k/14)+.48f*bell((k-66)/32);
   splash={281+3.5f*n,ampl*hill,24.f,1,1,0};
  }
  if(f>10&&f<198){
   // A long roller starts in the right-hand wake. The lee side goes
   // clear as it curls, and its left shoulder thins into a porcelain lip.
   auto c=tipAt(f);
   float xTip=c[0],front=c[3];
   float delta=x-xTip+5*n+3.4f*curl;
   float q=step(106,159,f),r=step(63,94,f);
   float distance=delta/(33+18*q+4*n);
   float overtone=.75f*n+.85f*m+.51f*curl;
   float head=c[1]+(c[2]-c[1])*(.69f*bell(distance)+.31f*bell(distance*3.21f));
   head+=38*step(169,18,x)*step(46,88,f)*step(144,116,f);
   head-=.00026f*sq(x-200)*q*step(329,168,x);
   head+=2.76f*step(86,134,f)*step(165,146,f);
   head-=6.61f*step(79,96,f)*step(123,108,f)*step(167,331,x);
   // The starboard shoulder hangs over the separated dark face for
   // a beat, then rolls down as the following white ridge appears.
   float recede=step(94,130,f);
   float shelf=step(69,93,f)*step(132,104,f);
   float fringe=step(12,47,delta)*step(119,42,delta);
   head+=fringe*shelf*(2.37f+7.31f*n+3.61f*curl);
   head+=overtone*(7.4f-5.3f*q)+.031f*delta*(1-r);
   head+=7.4f*step(0,98,delta)*step(67,114,f)*step(143,121,f);
   float edge=step(c[4],c[4]*.41f,-delta);
   float spill=step(137-58*recede,81-58*recede,delta+23.7f*n+12*m+13*curl);
   float envelope=mix(1.f,spill,r*step(170,146,f));
   float merge=step(141,173,f);
   float elevation=clamp((front-head-1.18f)/ce,0,176)*edge*envelope;
   front=mix(front,330.f,merge);
   float ceramic=max(0.f,(front-cup.front(x)-1.56f)/ce);
   float magnitude=mix(elevation,ceramic,merge);
   float white=1-step(86,134,f);
   // As the sheet clears, a highly reflective cap remains to port. The
   // dark, steep face spreads out from the forward end of the breaker.
   float reach=track({{0,-156},{72,-51},{81,-23},{92,33},{104,68},{111,114},{121,193},
                      {136,268},{146,348},{162,520},{190,607}},f);
   float breaking=step(72,92,f)*step(-83,38,delta+reach+39*m+24*n+13*curl);
   wave={front+(1.6f*n+curl)*(1-merge),magnitude*step(10,28,f)*step(198,190,f),25+4*n,white*(1-.95f*breaking),.49f*white,mix(breaking,1.f,merge),1-merge};
   // A second cap races up the starboard side, separated from the
   // dissolving main ridge by a narrow channel of glossy coffee.
   float xL=track({{0,630},{2.1f,473},{3.2f,493},{3.95f,558},{5,651},{6,674}},t);
   float puff=step(.4f,1.8f,t)*step(5.62f,4.25f,t);
   float peak=track({{0,285},{1.1f,247},{2,213},{2.9f,169},{3.55f,170},{4.4f,210},{5.8f,252}},t);
   float toe=bell((x-xL+13*m)/(155-26*step(2.35f,3.12f,t)));
   bank={305+4*n,(306-peak)*toe*puff*1.16f,38,1,.13f,0};
   // A returning ridge runs toward the left wall, out of phase with
   // the principal sheet. It noses through the crema behind the gun.
   float active=step(61,84,f)*step(132,111,f);
   float at=track({{54,156},{73,127},{85,105},{97,73},{110,37},{123,-5},{139,-55}},f);
   float point=track({{60,205},{76,183},{89,169},{108,161},{125,175}},f);
   float counterDist=(x-at+6.8f*n+4.7f*curl)/39;
   float bump=.83f*bell(counterDist)+.13f*bell(2.6f*counterDist)+.19f*bell((counterDist-.79f)*1.7f);
   counter={251+3.1f*n,active*(250-point+8*m)*bump/ce,21,.69f,0,.77f};
   float after=step(60,111,f)*step(158,133,f);
   float post=bell((x-457-1.89f*(f-117)+11*n)/173);
   surge={351+6*n,117*post*after,21,1,.27f,.0f};
  }
  if(f>194&&f<359){
   Crest form(x,t);
   bank={form.z,form.amplitude,form.span,1.f,1.f,.71f};
   surge={339.f+1.8f*n,form.satellite,21.f,1.f,1.f,.43f};
  }
  if(f>387){
   // A broad sheet strikes the low side of the brig only after the
   // smaller curl between the wakes has started to collapse.
   float rise=track({{387,0},{397,11},{406,18},{414,26},{420,39},
                     {424,61},{430,92},{437,102},{443,97},{449,88}},f);
   float hit=track({{387,197},{404,214},{414,241},{423,260},
                    {429,255},{435,237},{442,217},{449,190}},f);
   float xo=x-hit+3.3f*m+2.3f*curl;
   float ll=.43f*bell(xo/91)+.49f*bell(xo/35)+.31f*bell((xo-76)/72);
   float small=1+.046f*n+.074f*curl+.031f*m;
   surge={308+3.6f*n,(rise*ll)*small,31,.97f,.28f,.13f};
   float wash=step(385,409,f)*step(443,420,f);
   wave={321+9*n,wash*43*bell((x-160-2.4f*(f-400))/144),28,.8f,.43f,.18f};
  }
  // Two cross-currents stretch aerated cream into strands between ships.
  float u=clamp((x-a.x)/max(79.f,b.x-a.x));
  float zz=mix(a.z*se,b.z*se,u);
  float bend=4*u*(1-u);
  float slack=track({{0,224},{1,243},{2.5f,217},{4,220},{5.5f,211},{6.4f,222},
      {7.2f,214},{8.5f,181},{9.55f,220},{10,226},{10.75f,228},{11.5f,237},
      {12.5f,235},{13.7f,233},{14.4f,230},{15,226}},t);
  float filament=step(4.85f,6.26f,t)*step(9.64f,8.58f,t);
  float cross=mix(zz,slack,clamp(1.46f*bend));
  cross+=14*sinf(u*6.85f+t*1.08f)+6*m;
  float width=15+5*m+3*n+2*curl-9*filament;
  float weight=step(a.x-103,a.x-27,x)*step(b.x+99,b.x+30,x);
  weight*=1-.96f*filament*step(.3f,1,bend);
  weight*=1-step(1.14f,1.95f,t)*step(5.41f,4.73f,t)*step(-.15f,.27f,u);
  float returnCurrent=step(10.6f,12.34f,t);
  cross=mix(cross,237.f+6.7f*m+7.4f*sinf(.027f*x+t*1.81f),returnCurrent);
  width+=returnCurrent*(5+2*m);
  weight=mix(weight,step(-100,0,x)*step(624,496,x),returnCurrent);
  trace={cross,width,weight*(1-suspension.active)};
  float wb=step(6.5f,8.21f,t)*step(12.9f,10.6f,t);
  float tideX=mix(302.f,147.f,step(8.3f,11.7f,t));
  float flowBack=step(8.36f,9.94f,t);
  float strip=step(1.14f,.82f,fabs(x-tideX)/(105+16*m-43*flowBack));
  float y=184+12*sinf(t*1.23f+(x-.32f*t)*.031f)+7*m;
  tide={y,32+5*n+2*m,wb*strip*(1-suspension.active)};
  shadowX=track({{0,378},{6,423},{7.6f,349},{8.2f,324},{8.8f,300},{9.4f,269},{9.8f,312},
                 {10.2f,304},{10.72f,337},{11.2f,287},{11.8f,184},{12.35f,186},
                 {12.85f,224},{13.4f,297},{14.44f,428},{15,513}},t);
  shadowY=track({{0,121},{7.6f,88},{8.4f,70},{9.4f,69},{9.92f,79},
                 {10.5f,103},{11.2f,120},{11.9f,107},{12.4f,112},
                 {12.9f,126},{13.7f,126},{14.32f,107},{15,75}},t);
 }
};
} // namespace wake
