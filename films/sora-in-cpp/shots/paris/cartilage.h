#pragma once
#include "portrait.h"
#include "skin_light.h"

namespace face {
// Each guide follows a fold of the auricle. The conchal bowl recedes into
// the head, while the tragus and the curved lower antihelix turn outward.
inline float pinnaLeft(float y){
 static constexpr float rim[][2]={{108,253},{126,236},{140,226},{160,216},{182,216},{204,220},{219,223},{235,229},{251,239},{265,248},{280,259},{290,270},{296,282}};
 return curve(rim,y);
}
inline float pinnaRight(float y){
 static constexpr float rim[][2]={{108,316},{130,318},{164,315},{187,314},{211,315},{235,315},{252,314},{266,311},{278,310},{289,300},{296,282}};
 return curve(rim,y);
}
struct Pinna{
 float x,y,z;
 V pigment;
 Pinna(float u,float v){
  y=108+188*v;
  float l=pinnaLeft(y),r=pinnaRight(y);
  x=mix(l,r,u);
  float grain=noise(.187f*x,.141f*y,613u)+.61f*noise(.313f*x,.217f*y,794u);
  float wav=noise(.091f*x,.057f*y,851u)+.25f*grain;
  float X=x+.74f*wav,Y=y+.64f*grain;
  static constexpr float outer[][2]={
   {122,248},{147,239},{166,233},{181,228},{201,227},{222,232},{235,238},{252,247},{268,260},{278,267}};
  static constexpr float shell[][2]={
   {157,268},{171,278},{187,275},{196,268},{204,262},{211,261},
   {220,267},{226,272},{237,274},{249,267},{263,263}};
  static constexpr float front[][2]={
   {169,289},{186,288},{198,284},{212,283},{222,286},{231,292},{239,292},{249,288},{263,285}};
  static constexpr float lip[][2]={
   {217,215},{225,218},{233,224},{242,228},{253,232},{265,232},{275,226},{284,219},{299,211}};
  static constexpr float roof[][2]={
   {219,200},{232,191},{249,186},{264,184},{276,177},{289,194}};
  float edge=X-l,base=r-X;
  float wall=curve(outer,Y)+.51f*gate(138,237,28,Y);
  float anti=curve(shell,Y)+.95f*gate(182,232,21,Y);
  float cartilage=curve(front,Y)+2.81f*gate(182,225,16,Y);
  float helix=bell((X-wall)/4.17f)*gate(138,227,28,Y);
  float ridge=bell((X-wall-.8f)/2.23f)*gate(144,216,27,Y);
  float rim=bell((edge-3.81f)/4.63f)*gate(129,208,39,Y);
  float scapha=bell((X-wall+7.31f)/4.16f)*gate(127,193,29,Y);
  float fossa=g(X,Y,249,158,15,24);
  float lower=curve(lip,X),upper=curve(roof,X);
  float depth=Y-lower+2.61f*bell((X-257)/19.7f);
  float opening=gate(179,221,22,Y);
  float caudal=gate(234,280,16,Y);
  float concha=smooth(wall+.61f,wall+9.7f,X)*smooth(anti+2,anti-12,X)
             *smooth(upper-4,upper+6,Y)*smooth(7,-3,depth);
  float valley=bell((depth+1.31f)/2.51f)*gate(241,264,11,X);
  float anthelix=bell((X-anti-1.6f)/(7.51f+3.1f*bell((Y-211)/13.7f)))*gate(197,223,15,Y);
  float fork=bell((X-anti+4+.44f*(Y-183))/5.5f)*gate(158,189,13,Y);
  float cartilageFront=gate(183,221,19,Y);
  float tragus=bell((X-cartilage)/4.82f)*cartilageFront;
  float tip=g(X,Y,288,232,7.16f,8.63f);
  float groove=bell((X-cartilage-8.96f)/4.7f)*gate(191,223,11,Y);
  float canal=g(X,Y,277,225,9.61f,12.41f);
  float notch=g(X,Y,289,244,9.73f,6.65f);
  float antitragus=g(X,Y,267,239,10.43f,12.71f);
  float cleft=bell((X-247-.26f*(Y-235))/4.22f)*bell((Y-234)/15);
  float unionLine=bell((base-4.11f)/4.96f)*gate(211,272,36,Y);
  float fold=bell((Y-264+.59f*(X-277)-.003f*sq(X-268))/5.33f)*bell((X-279)/23);
  float arc=g(X,Y,280,280,23,13);
  float lobe=g(X,Y,273,265,31,26);
  float jaw=g(X,Y,308,232,13,43);
  float plate=gate(251,266,8,X)*gate(234,256,14,Y);
  z=-245+.71f*(x-218)+5.41f*bell((y-198)/57)-4.2f*bell((y-286)/19);
  z+=7.1f*rim-4.2f*scapha-1.81f*fossa+10.8f*helix+.81f*ridge;
  z-=7.3f*concha+1.94f*valley;
  z+=9.61f*anthelix+4.91f*fork+10.45f*tragus-2.53f*groove;
  z+=7.61f*tip-8.92f*canal+7.16f*antitragus-3.83f*notch;
  z+=14.1f*lobe+5.76f*arc-4.32f*fold+3.88f*plate-2.67f*cleft;
  z+=6.24f*jaw-4.11f*unionLine;
  z-=20.4f*bell(edge/2.57f)+14.5f*bell(base/3.96f);
  z+=.123f*grain+.18f*wav;
  // A cool reflected window silhouettes the helix. The blood-rich
  // cartilage is translucent against this rim. The deep concha is
  // shielded by the tragus and antitragus, with a darker canal below.
  float blue=smooth(302,229,X);
  V skin=V(81,58,54)+V(21,35,46)*blue;
  skin+=V(12,12,14)*caudal;
  skin+=V(26,27,29)*rim;
  skin-=V(57,58,62)*scapha+V(23,26,31)*fossa;
  skin+=V(21,31,29)*helix+V(17,17,15)*ridge;
  skin-=V(19,22,28)*gate(123,167,17,Y)*gate(219,246,9,X);
  skin-=V(13,16,22)*gate(169,229,24,Y)*bell((edge-2.1f)/3.2f);
  V cup=V(57,21,25)+V(7,2,1)*wav;
  cup-=V(21,9,11)*g(X,Y,257,188,14,11);
  cup+=V(12,13,15)*g(X,Y,238,201,8,13);
  cup-=V(12,9,9)*g(X,Y,254,219,15,11);
  skin=mix(skin,cup,smooth(.007f,.56f,concha));
  skin-=V(9,11,11)*valley;
  skin+=V(27,29,33)*anthelix+V(16,21,26)*fork;
  skin+=V(26,23,17)*tragus+V(32,46,53)*tip;
  skin-=V(18,21,23)*groove+V(41,36,32)*canal;
  skin+=V(24,29,36)*antitragus-V(24,24,21)*notch;
  skin+=V(27,27,25)*plate;
  skin-=V(22,31,36)*cleft;
  skin-=V(12,24,26)*fold;
  skin-=V(33,29,27)*g(X,Y,270,254,8,12);
  skin+=V(14,21,25)*arc+V(15,12,12)*lobe;
  skin-=V(22,18,13)*unionLine;
  skin+=V(13,14,11)*jaw;
  skin-=V(49,39,37)*g(X,Y,260,257,2.71f,3.13f);
  skin+=V(11,7,4)*wav+V(4,5,5)*grain;
  skin+=V::all(skinTooth(x,y,.63f));
  skin*=.46f+.54f*smooth(111,154,Y);
  skin*=1-.25f*bell(edge/3.6f)-.29f*bell(base/5.81f);
  skin*=1-.21f*smooth(272,296,Y);
  skin*=1-.34f*smooth(284,296,Y);
  float inward=bell((Y-(232+.07f*(X-259)))/2.43f)*gate(246,259,9,X);
  float web=bell((X-266-.061f*(Y-238))/7.91f)*gate(239,251,7,Y);
  float trough=bell((Y-263+.49f*(X-270)-.0067f*sq(X-264))/6.14f)*gate(267,292,14,X);
  float low=g(X,Y,287,276,13,11);
  float hinge=g(X,Y,290,239,8,11);
  float cheek=g(X,Y,297,221,11,18);
  float antiTip=g(X,Y,269,211,8,10);
  float upperDip=g(X,Y,266,192,13,8);
  float shelf=g(X,Y,242,222,7,6);
  float blood=g(X,Y,242,206,17,16);
  z+=4.83f*web-3.61f*inward+3.12f*low;
  z-=2.9f*trough+1.41f*antiTip;
  skin+=V(9,19,19)*web-V(6,13,16)*trough;
  skin+=V(24,21,17)*low+V(11,17,23)*hinge;
  skin-=V(17,16,19)*inward;
  skin+=V(8,13,12)*cheek-V(5,13,14)*upperDip;
  skin+=V(17,13,19)*antiTip+V(7,6,6)*shelf;
  skin=mix(skin,V(53,21,25)+V(7,5,5)*grain,.61f*blood);
  skin+=V(7,5,5)*gate(258,280,8,X)*gate(204,236,11,Y);
  skin-=V(23,21,25)*gate(237,247,7,X)*gate(231,248,6,Y);
  skin-=V(21,12,13)*gate(272,299,9,X)*gate(246,261,14,Y);
  skin+=V(14,7,5)*gate(257,298,18,X)*gate(213,247,12,Y);
  skin-=V(13,5,5)*g(X,Y,265,244,8,16);
  skin+=V(8,6,4)*g(X,Y,260,252,6,13);
  skin+=V(31,34,40)*g(X,Y,298,255,9,17);
  skin+=V(11,15,15)*g(X,Y,293,233,11,19);
  skin-=V(12,9,13)*g(X,Y,272,230,7,6);
  skin+=V(6,9,8)*g(X,Y,276,277,14,11);
  skin-=V(10,8,5)*g(X,Y,293,276,10,6);
  skin+=V(21,17,26)*gate(219,306,13,X)*gate(197,287,28,Y);
  skin-=V(22,21,23)*gate(228,254,13,X)*gate(185,219,13,Y);
  skin+=V(14,15,12)*g(X,Y,257,201,7,13);
  skin+=V(22,19,17)*g(X,Y,266,212,6,9);
  skin-=V(21,14,12)*g(X,Y,276,222,7,10);
  skin-=V(26,13,11)*g(X,Y,244,222,8,7);
  skin+=V(14,21,18)*g(X,Y,257,238,8,11);
  skin-=V(18,27,31)*g(X,Y,280,245,7,16);
  skin+=V(18,21,21)*g(X,Y,296,242,8,11);
  skin-=V(23,24,21)*g(X,Y,281,264,15,5);
  skin+=V(15,15,16)*g(X,Y,289,272,12,8);
  skin-=V(24,28,24)*g(X,Y,292,284,9,9);
  z+=4.3f*g(X,Y,264,208,9,17)+4.2f*g(X,Y,288,246,12,13)+6.5f*lobe;
  // The radial cartilage joins the inner helix above a dark recess.
  float bead=bell((X-266+.47f*(Y-207))/5.9f)*gate(202,217,8,Y);
  float chord=bell((Y-216+.19f*(X-267))/6.4f)*gate(258,271,5.7f,X);
  float border=gate(233,290,16,Y)*bell((edge-1.54f)/6.31f);
  float terminal=bell((Y-290+.19f*(X-285)+.012f*sq(X-284))/4.47f)*gate(259,303,12,X);
  float inset=bell((Y-264+.57f*(X-273))/4.51f)*gate(262,291,11,X);
  float lowerShell=gate(240,291,24,Y)*gate(229,307,12,X);
  skin+=V(18,21,13)*bead+V(18,17,18)*chord;
  skin+=V(13,6,5)*g(X,Y,250,198,19,19);
  skin-=V(27,19,18)*g(X,Y,252,242,8,14);
  skin+=V(15,14,13)*g(X,Y,278,272,19,14);
  skin+=V(13,8,8)*inset-V(7,4,6)*lowerShell;
  skin+=V(15,9,9)*g(X,Y,269,256,17,24);
  skin-=V(11,9,10)*g(X,Y,259,249,13,13);
  skin+=V(17,17,19)*g(X,Y,287,239,9,6);
  skin-=V(18,19,23)*g(X,Y,280,224,6,11);
  skin*=1-.55f*sat(border+terminal);
  z+=2.7f*chord+2.2f*bead-1.2f*inset-5.8f*terminal;
  pigment=skin;
  // A small shear follows the earlobe and narrows its junction with the neck.
  float d=gate(171,218,43,y);
  x-=4.72f*d+1.97f*caudal;
  y+=4.21f*caudal-3.37f*d;
  x+=1.53f+1.12f*d+3.7f*caudal;
  y+=.54f*d+3.12f*caudal-1.07f*opening;
  y-=4.61f*smooth(184,137,y);
 }
};
inline Sample auricle(float u,float v){
 Pinna p(u,v);
 return {{p.x,p.y,p.z},p.pigment};
}
inline void ear(Model&m){
 auto&pin=m.mesh(174,318,auricle);
 tissue::shade(pin,[](Sample&s,const tissue::Surface&f){
  V n=unit(f.normal(3)*.42f+f.normal(11)*.58f);
  auto ao=f.visibility(n);
  float soft=sat(dot(n,unit({-.84f,-.55f,.41f})));
  float sky=sat(dot(n,unit({-.91f,-.23f,.1f})));
  float spec=sat(dot(n,unit({-.61f,-.54f,.8f})));
  s.c*=.81f+.15f*soft+.07f*sky;
  s.c*=V(.54f,.43f,.41f)+V(.46f,.57f,.59f)*ao;
  s.c+=V(9,11,14)*powf(spec,17)*ao;
 });
 for(int k=0;k<2;k++)m.mesh(26,271,[k](float u,float v){
  auto edge=auricle(k,v);
  V q=edge.p;
  q.z-=31*u;
  q.x+=(k?-3.f:2.f)*u;
  q.y-=7*u*smooth(214,294,q.y);
  return Sample{q,mix(edge.c,V(16,7,11),ss(u))};
 });
}
}
