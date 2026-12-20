#pragma once
#include "groom.hpp"
// Each orbit has a globe, separate lids and a refractive spherical surface.
// The iris is recessed in the aqueous chamber. Tracing the refracted ray
// gives the foreshortening of the pupil and its shift on a downward glance.
struct Orbit {
 static constexpr float R=46.f, eyeX=62.8f,eyeY=17.9f,eyeZ=137.5f,eyeDepth=28.7f;
 static constexpr V socket(float side){return {side*eyeX,eyeY,eyeZ};}
 static Axes lean(float side){return ry(side*15.3f);}
 static V globe(float side){return socket(side)-lean(side).z*eyeDepth;}
 const Pose& a;
 float side;
 bool near;
 V E;
 Axes outer;
 float centerX,width,middle,half,slit,turn,retreat,late,co=1,si=0;
 Orbit(const Pose& pose,float sign):a(pose),side(sign),near(side<0),E(a.skull*globe(side)),outer(a.skull.b*lean(side)){
  slit=sat(key(a.t+(near?-.29f:.32f),{{65,0},{67,.035f},{69,.295f},{71,.643f},{74,.887f},{77,1},{82,.968f},{88,.987f},{96,.978f},{98,.901f},{100,.528f},{102,.134f},{104,0}}));
  turn=s(145,183,a.t);
  retreat=s(14,25,a.t)*(1-s(36,59,a.t));
  late=s(209,226,a.t);
  float listen=s(101,114,a.t)*(1-s(133,148,a.t));
  float surprise=s(61,65,a.t)*(1-s(67,71,a.t));
  if(near){
   centerX=2.9f-1.f*retreat-2.1f*listen-3.4f*surprise;
   centerX+=1.7f*s(159,171,a.t)*(1-s(174,183,a.t))-1.93f*turn+1.86f*late;
   float upper=-38.1f+43.77f*slit+11.f*turn-3.5f*listen;
   upper+=s(180,198,a.t)*(1-s(214,224,a.t))*4.8f;
   float lower=30.9f-slit*2.41f-listen*3.f+turn*7.65f-late*4.13f-surprise*.87f;
   lower-=.77f*s(157,180,a.t)*(1-s(182,191,a.t));
   lower-=s(135,155,a.t)*(1-s(166,180,a.t))*5.f;
   middle=(upper+lower)*.5f+1.63f*slit;
   half=(lower-upper)*.5f;
   width=33.21f+slit*2.13f+1.7f*listen+1.2f*surprise;
   centerX-=1.25f*slit;
   centerX-=1.61f*s(179,191,a.t)*(1-s(212,225,a.t));
  }else{
   // Socket rotation and foreshortening are coupled. As the head comes
   // back up, the soft tissue above the far eye stays compressed for
   // several frames. The lid muscle relaxes later than the cheek.
   V centre=key(a.t,{{0,{-15,-3.6f,8}},{15,{-12,-4.1f,17}},
    {25,{-8.1f,-4.4f,25}},{40,{-9,-4,24}},{55,{-13,-4,15}},
    {66,{-13,-4.4f,16}},{85,{-14,-3.2f,13}},{111,{-12,-4.7f,13}},
    {133,{-12.1f,-4.3f,15}},{145,{-13.7f,0,11}},{155,{-13.1f,.8f,18}},
    {165,{-18.4f,1,13}},{170,{-19.5f,2.1f,8}},{175,{-19.2f,2.1f,10}},
    {180,{-20.2f,.6f,19}},{190,{-21.f,-.51f,20}},{203,{-21.f,-.77f,21}},
    {212,{-24,.69f,14}},{221,{-15.7f,-1.6f,32}},{236,{-16.8f,-3.5f,33}},
    {255,{-17.4f,-4.9f,32}}});
   V axes=key(a.t,{{0,{16.8f,31.3f,0}},{25,{19.6f,33.4f,0}},
    {55,{18.1f,31.7f,0}},{66,{18,31.5f,0}},{118,{18.8f,33.9f,0}},
    {133,{18.5f,34.4f,0}},{145,{18.1f,31.4f,0}},{155,{16.1f,27.6f,0}},
    {165,{14.8f,25.7f,0}},{175,{14.2f,21.8f,0}},{186,{12.5f,22.6f,0}},
    {201,{12.f,23.f,0}},{212,{11.f,22.f,0}},{221,{13.7f,25.1f,0}},
    {235,{12.7f,27.2f,0}},{255,{12.8f,27.4f,0}}});
   centre=mix(centre,V(-6.3f,16.72f,17.7f),slit);
   centre.x+=.77f*(1-turn)*(1-slit);
   centerX=centre.x;middle=centre.y;co=cosf(centre.z*deg);si=sinf(centre.z*deg);
   width=mix(axes.x+.83f*turn-1.17f*late+1.22f*(1-turn),22.16f,slit);
   half=mix(axes.y+.5f*turn,10.71f,slit);
   centerX+=1.82f*turn+1.3f*late;
   middle+=1.08f*turn+.4f*late;
   middle+=1.23f*s(151,163,a.t)*s(177,165,a.t);
  }
 }
 // Signed clearance from the moving eyelid. Aperture has a high arch and
 // a fuller lower lid which rises with the cheek when the paw glows.
 float clearance(float x,float y)const{
  float u=((abs(x)-eyeX)-centerX)/width;
  float Y=y-eyeY-middle;
  float u0=u;
  if(!near){
   float X=u*width;
   u=(X*co+Y*si)/width;
   Y=Y*co-X*si;
   Y+=slit*(.33f*u+2.18f*(1.f-abs(u)));
   u+=.14f*turn*sq(Y/half)*s(-.5f,.5f,u);
  }else{
   u+=.052f*Y/width+.129f*slit*s(.36f,.96f,u0);
   float curve=s(-.03f,.71f,Y/half);
   float lift=(4.57f+10.73f*turn-4.67f*late)*u0*curve;
   lift+=(1.26f+.99f*turn)*curve*(1-.76f*u*u)*(1-slit);
   lift-=1.47f*(1-turn)*curve*bell((u+.19f)/.41f);
   Y+=lift;
   float outer=s(.19f,.98f,u0),inner=s(-.32f,-.93f,u0);
   float upper=s(.32f,-.5f,Y/half);
   float lower=s(-.22f,.46f,Y/half);
   // The inner brow lifts first. The outside corner trails in a
   // shallow fold as the cheek bears into the lower lid.
   float effort=upper*(1.71f-.61f*u0+1.67f*inner-2.03f*outer);
   effort+=lower*(1.1f*bell((u0-.05f)/.58f)-2.17f*outer);
   effort+=2.52f*outer+2.12f*inner;
   effort+=upper*(4.16f*bell((u0+.64f)/.52f)-2.53f*bell((u0-.39f)/.43f));
   Y+=slit*effort;
  }
  float v=(Y-1.f*u-(near?-.33f:.5f)*u*u)/half;
  float exponent=mix(near?1.825f:1.93f,near?4.23f:2.19f,s(-.15f,.25f,v));
  exponent=mix(exponent,near?1.89f+.61f*s(.22f,.88f,u0):1.87f,slit);
  float l=powf(abs(v),exponent);
  float d=u*u+l-1;
  float derivative=rad(2*u/width,exponent*l/(half*max(.0001f,abs(v))));
  // Derivative correction keeps the thickness uniform across the eye.
  return d/max(.042f,derivative);
 }
 V gaze()const {
  float x=key(a.t,{{0,15},{13,13},{25,16},{40,17},{55,18},{66,18},{74,14},{87,11},{96,11},{104,15},{119,17},{135,18},{146,15},{155,16},{165,12},{171,5},{180,2},{190,-1},{202,-1},{212,-3},{221,5},{234,9},{255,10}});
  float y=key(a.t,{{0,24},{13,22},{39,22},{55,21},{66,20},{77,24},{91,22},{103,20},{119,17},{136,18},{145,15},{155,16},{165,23},{174,30},{185,29},{202,30},{212,29},{222,25},{238,24},{255,23}});
  if(!near){
   x=key(a.t,{{0,14},{25,16},{40,17},{55,15},{66,17},{83,14},{96,10},{107,16},{128,17},{148,16},{158,17},{165,12},{173,8},{182,5},{193,1},{201,1},{212,-2},{221,9},{236,10},{255,12}});
   y=key(a.t,{{0,18},{25,19},{45,16},{66,13},{75,19},{96,18},{105,13},{148,13},{155,14},{166,18},{181,17},{193,19},{212,21},{223,20},{255,18}});
  }
  // Small saccades lead the arm. The focus passes from the bright
  // gap between the fingers to the paw on the ground.
  V glance=key(a.t,{{0,{0,0,0}},{13,{.18f,-.6f,0}},{16,{.41f,.8f,0}},
   {28,{.13f,.21f,0}},{42,{.03f,.11f,0}},{55,{.35f,-.7f,0}},
   {62,{.34f,-.51f,0}},{68,{-.31f,.5f,0}},{73,{-1.13f,1.1f,0}},
   {91,{-.21f,.07f,0}},{99,{.82f,-.11f,0}},{104,{.06f,-.37f,0}},
   {122,{.71f,.01f,0}},{136,{.01f,.12f,0}},{141,{-.54f,-.39f,0}},
   {146,{.04f,-.71f,0}},{151,{.61f,.2f,0}},{155,{.14f,.47f,0}},
   {161,{-.55f,.79f,0}},{166,{-.61f,1.05f,0}},{173,{-.31f,1.92f,0}},
   {182,{-.13f,2.25f,0}},{193,{.22f,2.33f,0}},{205,{.42f,2.22f,0}},
   {211,{-.54f,2.12f,0}},{218,{.44f,1.71f,0}},{225,{.12f,1.32f,0}},
   {237,{-.21f,1.2f,0}},{245,{.41f,1.56f,0}},{255,{.31f,1.34f,0}}});
  if(!near)glance=glance*V(.4f,.63f,0)+V(-1.14f,.53f,0)*turn;
  if(!near)glance+=V(-1.23f,-1.52f,0)*late+V(-2.94f,-.28f,0)*slit;
  else glance+=V(.91f,-.03f,0)*turn+V(.53f,-.88f,0)*late;
  if(near){
   glance+=V(-1.04f,1.84f,0)*turn;
   glance+=V(5.31f,-2.64f,0)*slit;
   glance+=V(-1.27f,.89f,0)*(1-turn)*(1-slit);
  }else {
   glance+=V(2.76f,2.85f,0)*(1-turn)*(1-slit);
   glance+=V(-1.29f,3.77f,0)*turn*(1-late)+V(-.24f,1.06f,0)*late;
  }
  return V(x,y,0)+glance;
 }
 V sparkle()const{
  if(near)return key(a.t,{{0,{23,1,1}},{10,{23,2,.98f}},{12,{23,2,.78f}},
    {14,{23,2,.57f}},{16,{22,1,.17f}},{17,{22,1,0}},{32,{22,0,0}},{40,{23,1,.052f}},
    {44,{23,0,.19f}},{47,{24,0,.36f}},{52,{26,0,.93f}},{57,{27,1,1}},
    {66,{26,3.8f,1}},{70,{25,4.7f,1}},{71,{25,5,.92f}},{72,{25,5,.59f}},
    {74,{25,5,0}},{97,{24,5,0}},{98,{24,4,.32f}},{100,{24,3,.76f}},{103,{25,3,1}},
    {118,{26,2,1}},{133,{27,2,1}},{145,{24,-2.8f,1}},{152,{27,-4.1f,1}},
    {158,{26,-3.5f,.97f}},{165,{23,-2,.89f}},{170,{17,1.5f,.67f}},
    {173,{17,3,.44f}},{175,{18,4,.21f}},{177,{16,5,0}}});
  return key(a.t,{{0,{13,-1,1}},{13,{15,-4,1}},{24,{23,-10,1}},{40,{20,-8,1}},{55,{15,-1,1}},{66,{14,0,1}},{70,{14,2,.87f}},{72,{14,2,.39f}},{73,{14,2,0}},{97,{12,1,0}},{98,{12,0,.34f}},{100,{11,-1,.928f}},{103,{10,-2,1}},{118,{15,1,1}},{133,{16,0,1}},{145,{13,-3,1}},{155,{16,-5,.9f}},{161,{15,-6,.77f}},{165,{12,-7,.44f}},{169,{13,-7,0}}});
 }
 void draw(Plate& film)const{
  if(film.shadowOnly)return;
  V where=gaze(),glint=sparkle();
  const float chamber=near?32.8f:34.7f;
  auto enter=[](V n) {
   constexpr float eta=1.f/1.337f;
   float k=eta*n.z-sqrtf(1.f-eta*eta*(1.f-n.z*n.z));
   return n*k-Z*eta;
  };
  V foremost=where+Z*sqrtf(R*R-len2(where));
  V pointing=norm(foremost+enter(foremost/R)*(R-chamber));
  V h=norm(cross(Y,pointing)),v=cross(pointing,h);
  float upturn=near?.17f-.15f*turn:-.04f-.52f*turn;
  V along=norm(mix(h,v,-upturn)),across=cross(pointing,along);
  float dilation=(near?.68f:.669f)-turn*(near?.112f:.093f);
  float irisX=near?22.36f+turn*2.77f-1.08f*slit:17.68f-turn*.98f-1.28f*slit;
  float irisY=near?32.12f-turn*.86f:26.79f-turn*4.88f;
  float shadow=s(167,181,a.t);
  float hint=(near?1.f:.08f)*s(9,19,a.t)*(1-s(39,51,a.t))+s(144,164,a.t)*(1-s(174,188,a.t));
  int x0=max(0,int((E.x-R)*film.r)),x1=min(film.w-1,int((E.x+R)*film.r));
  int y0=max(0,int((E.y-R)*film.r)),y1=min(film.h-1,int((E.y+R)*film.r));
  for(int j=y0;j<=y1;++j)for(int i=x0;i<=x1;++i){
   auto& tap=film.film[j*film.w+i];
   V P=V((i+.5f)/film.r-E.x,(j+.5f)/film.r-E.y,0.f);
   float z2=R*R-len2(P);if(z2<=0)continue;
   P.z=sqrtf(z2);
   if(tap.z>E.z+P.z)continue;
   V normal=P/R;
   V local=outer.inv(P);
   float edge=clearance(side*eyeX+local.x,eyeY+local.y);
   if(edge>4||local.z<0)continue;
   float d=dot(normal,pointing);
   V T=enter(normal);
   float eta=max(.2f,-dot(pointing,T));
   V p=P+T*((R*d-chamber)/eta);
   float u=(dot(p,along)+(near?.45f:-2.6f)*turn)/irisX;
   float b=(dot(p,across)+.81f*(1-turn)+(near?.38f:2.63f)*turn)/irisY;
   float distance=d<.11f?3.f:rad(u,b);
   float x=normal.x,y=normal.y;
   float oblique=s(-.13f,.75f,x-1.05f*y);
   float brow=near?s(-.19f,-.84f,y-.34f*x):s(-.25f,-.9f,y-.17f*x);
   float occl=s(-13,1,edge);
   float rose=s(-9.f,1,edge)*(near?.89f:.53f)*s(.84f,-.43f,x);
   V scl=near?mix(V(131,151,171),V(253,238,215),oblique):V(311,306,286);
   if(near){
    float crescent=x-.396f*y+.102f*sq(y)+.025f*sq(x)+.06f*x*y;
    float cloud=noise(P*.071f)+.55f*noise(P*.16f);
    scl+=V(3.7f,3.9f,4.4f)*cloud;
    scl+=V(15,8,7)*s(.12f,-.23f,x)*s(-.17f,-.57f,y);
    scl=mix(scl, V(43,55,71),s(.668f,.757f,crescent)*s(.86f,-.06f,y)*.98f);
    scl+=V(13,12,9)*bell((crescent-.522f)/.12f);
    scl*=1-.29f*s(.16f,-.36f,y)*s(-8.1f,0.f,edge);
    scl*=1-.17f*s(.076f,-.29f,x)*s(-16.2f,-3.f,edge);
    scl+=V(26,14,8)*s(.19f,-.63f,x)*s(-11.f,-1.f,edge);
    scl*=1-.24f*occl*(.2f+brow);
    scl*=1-.14f*s(.3f,-.33f,x);
    scl=mix(scl,V(83,104,123)*(.76f+.36f*s(.36f,-.12f,y)),turn*.81f);
    scl*=1-.31f*turn*s(-8,-1,edge)*s(-.08f,-.57f,y);
    scl+=V(21,11,7)*turn*s(.07f,-.58f,x);
    scl+=V(102,93,88)*late*s(.47f,-.31f,x)*s(.41f,.07f,y);
    scl+=V(43,17,11)*s(.29f,.73f,y)*s(.21f,-.55f,x);
    scl+=V(122,107,99)*late*s(-.14f,-.45f,y)*s(.46f,-.2f,x);
   }else{
    scl*=1-.076f*occl;
    scl*=1-turn*(.57f-.57f*late);
    scl+=V(71,48,17)*turn*s(.08f,.56f,y);
    scl=mix(scl,V(49,17,12),.964f*slit);
    scl+=V(54,26,17)*(turn*(1-late));
   }
   scl=mix(scl,V(193,68,46),rose*.49f);
   V color=scl;
   if(distance<1.1f){
    float ang=atan2f(b,u);
    float striae=noise(V(u,b,0)*(45.f/max(.12f,distance)))+.53f*noise(V(u,b,0)*(97.f/max(.12f,distance)));
    float flutes=sinf(159*ang+distance*5.3f+1.51f*striae);
    float scatter=.192f*striae+.048f*flutes+.049f*sinf(113*ang+distance*8);
    float bright=near?s(-.5f,.64f,-u-.24f-.24f*b):s(.65f,-.73f,b*.86f-.83f*u+.11f);
    float ridge=bell((distance-.853f)/.127f);
    V iris=mix(V(24,13,20),V(118,34,28),bright);
    if(near){
      iris*=1-.47f*retreat;
      iris*=1-.56f*s(-.33f,-.9f,b);
      iris+=V(43,26,19)*turn*sat(b-u);
      iris*=1-.68f*turn;
      iris+=V(42,22,16)*(.32f+.68f*late)*s(.13f,.91f,-u-.23f*b);
      iris+=V(83,44,36)*turn*s(-.36f,.71f,b-u);
      iris+=V(71,31,24)*turn*s(.01f,.82f,u+b);
      iris+=V(12,22,23)*s(.13f,.83f,u);
      iris+=V(91,46,31)*late*s(.24f,-.68f,u)*s(-.62f,.23f,b);
      iris+=V(18,9,6)*s(-.15f,-.81f,u)*s(-.15f,.42f,b);
    }else{
      iris+=V(47,23,17)*s(-.23f,.66f,b);
      iris+=V(44,17,6)*s(.27f,.88f,u);
      iris+=V(63,26,14)*s(-.15f,.39f,b)*s(-.18f,.54f,u)*(1-turn);
      iris+=V(57,34,23)*s(.006f,.5f,b)*s(.51f,.84f,distance)*(1-turn);
      iris+=V(54,38,24)*s(.33f,.82f,b);
      iris*=1-.43f*turn;
    }
    iris*=1+scatter*(.69f+.64f*ridge);
    iris+=V(21,13,12)*ridge*s(.99f,.75f,distance)*bright;
    iris*=1-.48f*s(.952f,.997f,distance);
    iris*=.81f+.19f*s(dilation,dilation+.04f,distance);
    float constrict=turn*(near?.64f+.36f*late:.81f);
    float pupil=rad((u+constrict*.216f)*1.028f,b-.033f-constrict*.071f);
    V pupilColor=near?V(13,5,6):V(22,6,5);
    pupilColor+=V(9,3,2)*s(-.3f,.81f,-b-.3f*u);
    color=mix(mix(pupilColor,iris,s(dilation-.017f,dilation+.013f,pupil)),scl,s(.988f,1.014f,distance));
    color+=V(19,23,25)*bell((distance-1.015f)/.021f)*s(-.52f,.67f,-y);
    color*=1-.13f*occl;
    // The cornea reflects a pale ceiling with two dark beams, a smaller
    // adjacent window and the flame. The angular bands wrap around the
    // pupil as the gaze tilts toward the paw.
    V reflected=normal*(2*normal.z)-Z;
    float win=(near?.51f:.83f)+shadow*.27f;
    // The room reflection lies on the cornea. A long ceiling opening
    // separated by three rafters slides across the recessed iris as the
    // gaze rotates independently beneath it.
    float az=atan2f(reflected.x,reflected.z+.42f);
    float ht=reflected.y-.52f-.32f*reflected.x+.31f*sq(reflected.x);
    ht+=.13f*turn-.11f*late+.09f*a.roll/26.f;
    float ceiling=s(-.18f,-.16f,ht)*s(.014f,-.006f,ht)*s(.52f,.22f,abs(az-.06f));
    float beam=az+.31f*ht-.048f*turn;
    ceiling*=.96f-.88f*bell((beam-.12f)/.052f)-.61f*bell((beam+.24f)/.032f);
    float faint=bell((ht-.056f)/.037f)*s(.54f,.36f,abs(az-.16f));
    float rim=bell((ht+.181f)/.012f)*s(.48f,.28f,abs(az-.04f));
    float sweep=b+.137f-.11f*u-.26f*turn*u-.44f*u*u-.27f*b*u+.091f*sinf(u*2.55f-.05f);
    sweep+=turn*(.042f+.111f*u-.092f*sq(u));
    sweep+=.031f*noise(V(u,b,0)*6.2f);
    float rib=bell((sweep+.074f)/.026f)+.49f*bell((sweep+.15f)/.02f);
    float arch=s(-.29f,-.245f,sweep)*s(-.054f,-.11f,sweep);
    float frame=s(-.82f,-.71f,u)*s(.49f,.34f,u);
    float stripe=.92f+.11f*sinf(sweep*75+u*.7f)+.14f*sinf(sweep*130+sinf(u*4)*.89f);
    float room=(arch*.84f+rib*.38f)*frame*stripe;
    float sheen=(s(.1f,.57f,u)*s(.72f,.28f,u)*s(.75f,.31f,b));
    float curtain=s(.21f,.14f,abs(u-.59f+.14f*b+.3f*b*b))*s(.46f,-.34f,b)*turn;
    float pole=bell((u-.39f+.18f*b+.4f*b*b)/.038f);
    float trace=bell((sweep-.088f+.04f*u)/.027f)*s(.11f,-.29f,u);
    room+=.53f*trace+.41f*bell((sweep-.14f)/.084f)*s(-.72f,-.31f,u)*s(.35f,.22f,u);
    float fresnel=.85f+.94f*sq(1.f-normal.z);
    V reflectedLight=V(36,39,43)*(room*(1.f+hint*.87f));
    reflectedLight+=V(16,18,19)*(ceiling+.25f*faint+.47f*rim)*fresnel;
    reflectedLight+=V(36,37,40)*(sheen*.32f+curtain*.34f+pole*.39f*turn);
    reflectedLight+=V(27,18,13)*(bell((sweep+.27f)/.027f)*s(.64f,-.17f,u));
    reflectedLight+=V(43,37,33)*(bell((u-.53f+.47f*b+.24f*b*b)/.035f)*turn*s(.48f,-.31f,b));
    reflectedLight+=V(28,26,24)*bell((distance-.82f)/.089f)*s(.46f,.77f,u)*turn;
    float beam2=bell((u-.171f+.28f*b+.57f*b*b)/.052f);
    float blade=s(-.51f,-.37f,b)*s(.42f,.07f,b);
    reflectedLight+=V(34,36,42)*turn*beam2*blade;
    reflectedLight*=1-.81f*turn*blade*bell((u-.32f+.19f*b+.41f*b*b)/.069f);
    reflectedLight+=V(24,33,40)*s(.57f,.86f,-u-.2f*b)*s(1.f,.72f,distance)*.36f;
    float dark=turn*(1-late);
    color+=reflectedLight*win*(.86f+.12f*dark)*s(1.02f,.92f,distance);
    float glossy=turn*bell((sweep+.114f)/.036f)*s(-.87f,-.38f,u)*s(.5f,.13f,u);
    color+=V(19,28,26)*glossy;
    color+=V(16,19,25)*turn*room*frame;
    if(!near){
     float wet=bell((distance-.89f)/.053f)*s(.33f,.73f,b)*s(.82f,.48f,u+.36f);
     color+=V(248,214,172)*wet*late;
    }
   }
   if(near){
     float donor=s(-.04f,-.35f,x);
     float inward=s(.14f,.57f,x);
     color*=1-.21f*slit;
     color+=V(19,24,27)*slit*donor;
     float amber=bell((x-.104f)/.187f)*bell((y-.40f)/.14f);
     color+=V(37,24,17)*slit*amber;
     color+=V(32,27,23)*bell((u+.35f)/.16f)*bell((b+.22f+.48f*(u+.35f))/.047f)*slit;
     color+=V(17,15,12)*slit*bell((x-.123f)/.25f)*bell((y-.22f+.66f*x)/.056f);
     color*=1-.21f*slit*inward;
     color+=V(16,22,26)*slit*s(.26f,.53f,x)*s(.8f,.43f,y);
     color*=1-.25f*slit*donor*s(-.41f,-.77f,x);
   }else{
     color+=V(24,4,5)*slit*s(-.096f,.43f,x);
     color*=1-.34f*slit;
     color*=1-.42f*slit*bell((distance-.799f)/.271f);
   }
   color*=1-.4f*slit*s(-13,0,edge);
   if(!near){
    color+=V(45,44,37)*s(96,100,a.t)*s(105,102,a.t)*s(.16f,-.28f,y);
    color+=V(13,3,3)*(1.f-turn)*slit*s(-13.f,-2.f,edge);
   }
   if(!near)color+=V(26,5,3)*slit*s(.23f,.48f,x);
   if(!near)color+=V(137,88,53)*bell((distance-.783f)/.054f)*s(-.14f,.58f,b)*s(.88f,.63f,u)*(1-turn)*(1-slit);
   color*=1-.27f*s(-9.f,1.f,edge)*slit;
   color*=1-.16f*s(.06f,-.23f,y)*s(-16.f,.5f,edge);
   if(!near)color*=1-.14f*s(-6.f,.5f,edge);
   color*=1-.26f*s(-4.1f,.66f,edge);
   if(near){
    color*=1-.59f*s(-6.f,0.f,edge)*s(.27f,.71f,x);
    color*=1-.22f*s(-9.f,0.f,edge)*s(.48f,-.18f,y);
    color+=V(24,5,3)*s(-9.f,-2.f,edge)*s(.01f,-.48f,x);
   }
   color+=V(85,41,26)*bell((edge+.2f)/.59f)*s(.57f,-.56f,local.x*side/width)*(1-.6f*slit);
   // Occlusion travels across the reflected emitter as a sliver
   // before the whole catchlight disappears behind the upper lid.
   float dx=P.x-glint.x,dy=P.y-glint.y;
   float highlight=rad(dx*1.103f+.149f*dy,dy);
   float visible=sat(glint.z);
   float recovery=s(94,99,a.t)*(1-s(104,108,a.t));
   float diagonal=(near?1.f:-1.f)*dx+(.43f-1.19f*recovery)*dy;
   if(!near)diagonal=mix(diagonal,-dy-.27f*dx,recovery);
   float snip=mix(diagonal,-dy+.62f*dx,s(141,165,a.t));
   float stop=17.6f*visible-8.8f+1.49f*s(19,14,a.t);
   snip=mix(snip,-.72f*dx+.81f*dy,(near?1.f:0.f)*s(52,45,a.t));
   float oval=s(stop+1.28f,stop-1.04f,snip);
   float spotPower=oval*s(0,.14f,visible)*mix(1.f,s(.07f,.61f,visible),.6f*recovery);
   if(near)spotPower*=1-.33f*s(19,14,a.t);
   color=mix(color,V(287,274,244),spotPower*s(8.1f,5.4f,highlight));
   color+=V(47,23,7)*bell(highlight/10.2f)*spotPower;
   color+=V(34,17,4)*bell((highlight-6.83f)/.98f)*spotPower;
   if(near){
     float spark=sat(hint+s(141,154,a.t)*s(179,170,a.t));
     color+=V(222,161,74)*spot((dx+2.3f)/1.24f,(dy-9.12f)/.91f)*spark;
     color+=V(89,74,41)*spot((dx+2.7f)/.64f,(dy-10.1f)/.83f)*spark;
   }
   tap.c=power(color);tap.z=E.z+P.z;tap.tag=Globe;
  }
  meniscus(film);
 }
 // The tear meniscus has a soft, translucent, rolled lip and a smaller
 // glancing highlight. It is swept over the same animated chart as the lids.
 void meniscus(Plate& film)const{
  constexpr int steps=233;
  struct Lip {V p,toward,outward;float width;};
  std::array<Lip,steps+1> edge;
  for(int i=0;i<=steps;++i){
   float angle=tau*i/steps;
   float dx=cosf(angle)*width,dy=sinf(angle)*half;
   V centre(side*centerX,middle,0);
   V ray(side*(dx*co-dy*si),dx*si+dy*co,0);
   float lo=0,hi=1.7f;
   for(int j=0;j<13;++j){
    float t=(lo+hi)*.5f;
    V test=centre+ray*t;
    float gap=clearance(side*eyeX+test.x,eyeY+test.y);
    if(gap>-.63f)hi=t;else lo=t;
   }
   V p=centre+ray*((lo+hi)*.5f);
   p.z=sqrtf(max(.001f,R*R-len2(p)));
   V n=norm(p),across=norm(onPlane(ray,n));
   float low=s(-.28f,.63f,sinf(angle));
   edge[i]={E+outer*p,outer*n,outer*across,(near?.52f:.83f)+low*(near?.39f:.61f)};
  }
  if(!near){
   // The thick lower lid turns towards the viewer on the last glance.
   // Its exposed edge is paler. The crease underneath is in deep shadow.
   film.current=Skull;
   film.mesh(steps,22,[&](float u,float v){
    const auto& e=edge[int(u*steps+.5f)];
    float lower=s(-.32f,.6f,sinf(u*tau));
    float outer=s(-.53f,.67f,cosf(u*tau));
    float w=(.27f+1.09f*outer+.71f*lower+.31f*turn*lower)*s(1.23f,.69f,slit);
    float angle=v*tau;
    float rise=.8f+w*(.63f+1.46f*cosf(angle));
    return e.p+e.toward*rise+e.outward*(w*(1.09f+1.04f*sinf(angle)));
   },[&](V p,V n,float u,float v){
    float low=s(-.57f,.64f,sinf(u*tau));
    float out=s(-.41f,.73f,cosf(u*tau));
    float band=s(.65f,-.58f,sinf(tau*v));
    float bright=s(.11f,.99f,n.z);
    V c=mix(V(75,17,11),V(159,66,52),band);
    c+=V(84,60,43)*(low*.63f+.25f)*bright;
    c*=.69f+.31f*out;
    c*=1-.58f*slit;
    c*=1-.24f*turn;
    c+=V(61,39,31)*turn*low*band;
    return Coat{c};
   });
  }
  film.current=Globe;
  film.mesh(steps,12,[&](float u,float v){
   const auto& a=edge[int(u*steps+.5f)];
   float angle=v*tau;
   return a.p+a.toward*((.34f+.64f*cosf(angle))*a.width)+a.outward*(sinf(angle)*a.width);
  },[&](V p,V n,float u,float v){
   float low=s(-.31f,.78f,sinf(u*tau));
   float lateral=s(-.59f,.83f,cosf(u*tau));
   float glare=powf(sat(dot(n,norm(V(.44f,-.19f,.87f)))),18.f);
   V c=near?mix(V(51,24,26),V(194,87,65),lateral):mix(V(105,33,16),V(247,174,119),low);
   c*=.68f+.29f*sat(n.z);
   c+=V(131,89,52)*glare*(.18f+.67f*low);
   if(!near)c+=V(71,75,59)*turn*low*late;
   c*=1-.5f*slit;
   return Coat{c};
  },0,0,side<0);
 }
};
