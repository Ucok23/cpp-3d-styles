#pragma once
#include "fur.hpp"
#include "iris.hpp"
#include "horns.hpp"
#include "muzzle.hpp"
struct Face : Snout {
 Orbit nearEye,farEye;
 explicit Face(Plate& e):Snout(e),nearEye(a,-1),farEye(a,1){}
 static constexpr float ballR=Orbit::R,eyeX=Orbit::eyeX,eyeY=Orbit::eyeY,eyeZ=Orbit::eyeZ,eyeDepth=Orbit::eyeDepth;
 static constexpr V socket(float side){return Orbit::socket(side);}
 static Axes lean(float side){return Orbit::lean(side);}
 static V globe(float side){return Orbit::globe(side);}
 float aperture(float x,float y)const{return (x>0?farEye:nearEye).clearance(x,y);}
 V innerSkin(float x,float y)const{
  float w=158.f*(1.f+.073f*bell((y-51)/39.f)+.153f*bell((y-110)/27.f)-.011f*bell((y-4)/32.f));
  float z=156.f*hemi(x/w,y/148.5f);
  return r*skin({x,y,z});
 }
 V frontPoint(float u,float v)const{
  float az=(u-.5f)*tau,el=(v-.5f)*(pi-.0003f);
  float Y=148.5f*sinf(el),w=cosf(el);
  float X=158.f*sinf(az)*w*(1.f+.073f*bell((Y-51)/39.f)+.153f*bell((Y-110)/27.f)-.011f*bell((Y-4)/32.f));
  X+=8.6f*s(96.f,146.f,-X)-3.3f*s(109,148,X);
  float Z=156.f*cosf(az)*w;
  Z+=5.f*s(29.f,-52.f,Z);
  return {X,Y,Z};
 }
 V skin(V p)const{
  float x=p.x,y=p.y,z=p.z,ax=abs(x),side=copysignf(1.f,x);
  float front=s(0,61,z);
  float mantle=s(94,27,z)*s(44,127,ax);
  float loft=s(-25.f,-146.f,y);
  V height(0,-(3.74f+4.16f*tuck())*loft,0);
  height.y-=mantle*(1.89f+2.72f*tuck())*s(-126,-41,y)*s(141,85,y);
  height.y+=14.1f*s(44,112,y)*s(-43,-109,x)*s(-45,31,z)*tuck();
  height.x+=side*loft*3.58f;
  if(front<=0)return p+height;
  float cheek=spot((ax-76)/62.f,(y-60)/35.f);
  float bridge=spot(x/30.f,(y-22)/48.f);
  float brow=spot((ax-69)/57.f,(y+32)/30.f);
  float fluff=spot((ax-34)/61.f,(y-65)/32.f);
  float jaw=s(74,129,y)*s(94,10,ax);
  float muzzle=bell(x/90.f)*s(29,64,y)*s(155,106,y);
  float zz=z+cheek*16+bridge*6.8f+brow*10+fluff*10+muzzle*21+jaw*5;
  float chin=s(60.f,87.f,y)*bell(x/84.f)*s(149,126,y);
  float ridge=lipDepth(x,y);
  zz=mix(zz,ridge,chin);
  zz+=6.f*s(47.f,64.f,y)*s(94.f,68.f,y)*s(123.f,43.f,ax);
  zz+=s(0,28,y)*s(61,39,y)*s(135,85,ax)*4.4f;
  zz+=4.f*s(53,21,abs(y-63))*s(60,82,ax)*s(139,114,ax);
  V q={x,y,zz};
  if(ax<123&&y>-56&&y<92){
   float u=ax-eyeX,v=y-eyeY,d=rad(u,v);
   float clear=aperture(x,y);
   float h=sqrtf(max(0.f,ballR*ballR-d*d))-eyeDepth;
   // Continue the skin tangent smoothly past the orbital equator. A
   // bare square-root profile would leave a groove around the eyelid.
   if(d>36.7f) {
    float reach=27.735f-6.41f*(1.f-expf((36.7f-d)/4.84f));
    h=mix(h,reach-eyeDepth,s(.4f,5.2f,clear));
   }
   float upper=s(17,-17,v);
   float lidRoll=mix(-4.f,1.7f,s(-1.3f,.5f,clear))+(2.4f+upper*1.3f)*bell((clear-6.3f)/5.f);
   lidRoll+=1.65f*bell((clear-1.7f)/1.45f);
   lidRoll+=upper*a.blink*1.5f*s(.3f,7.f,clear);
   V A=socket(side)+lean(side)*V(u*side,v,h+lidRoll);
   float lip=max(s(62.f,26.7f,d),s(9.f,1.3f,clear));
   float mound=s(27.f,50.f,y)*s(84.f,59.f,y)*s(134.f,72.f,ax);
   float curve=mound*s(.5f,9.f,clear);
   const Orbit& orbit=side<0?nearEye:farEye;
   float lower=s(-.26f,.76f,(v-orbit.middle)/orbit.half);
   float roll=lower*bell((clear-5.46f)/6.34f)*s(-.35f,4.12f,clear);
   float cheekRaise=2.49f*a.blink+1.84f*tuck();
   V out=lean(side)*norm(V(u*side,v,h+eyeDepth));
   A.z+=(7.67f+.56f*cheekRaise)*curve;
   A+=out*(roll*(2.18f+.48f*cheekRaise));
   A.y-=1.17f*curve+(.93f+cheekRaise)*roll;
   q=mix(q,A,lip);
  }
  V stitched=q;
  auto lip=lips(x,y);
  float open=s(2.5f,-1.14f,lip.distance)*s(.04f,1.24f,lip.gap);
  q.z-=open*mix(13.f,25.f,s(.11f,.61f,a.jaw));
  q.z+=3.f*bell((lip.distance-1.f)/3.f)*s(55,35,ax);
  q.y+=lipHeight(x,y)-y;
  q.z+=s(89,114,y)*s(145,123,y)*bell(x/54.f)*3.8f;
  q.z+=s(77,49,y)*s(44,66,y)*bell(x/45.f)*4.2f;
  q.y-=2.71f*a.blink*spot((ax-54)/37,(y-64)/21);
  q.z-=s(71,119,y)*s(127,76,ax)*(8.9f*a.bow);
  float farCheek=spot((x-72)/39,(y-59)/17)*s(34,83,z);
  q+=V(11.42f,-1.84f,17.1f)*farCheek;
  q+=V(1.91f,-5.41f,-2.71f)*farCheek*tuck();
  float farJaw=s(41,91,x)*s(-19,53,y)*s(148,99,y);
  q+=V(-4.5f,-23.6f,-13.3f)*farJaw*a.bow;
  float raisedBrow=spot((x-89)/38,(y+21)/34);
  // The far temple sweeps into a cushion of fur above the cheek.
  float sidewall=s(71,114,x)*s(-123,-41,y)*s(108,31,y)*s(24,61,z);
  q+=V(9.17f,-.64f,7.64f)*sidewall*(1-.74f*a.bow);
  q+=V(4.01f,2.21f,1.93f)*farCheek*squeeze();
  q+=V(8.56f,-3.69f,4.47f)*raisedBrow*(1-.7f*a.bow);
  q+=V(13.8f,-5.6f,12.3f)*raisedBrow*a.bow;
  q.z+=5.78f*s(-2,-53,x)*s(61,92,y)*s(141,119,y)*tuck();
  q.z+=6.8f*spot((x+43)/49,(y-61)/19)*s(44,97,z);
  q.y-=4.14f*spot((x+69)/49,(y-68)/24)*tuck();
  q.x+=6.69f*s(70,118,x)*s(122,48,y)*s(-32,16,y);
  q.z-=s(52,36,y)*s(24.f,5,ax)*3.2f;
  float worry=squeeze()*spot((ax-42.f)/37.f,(y+1.7f)/20.f);
  q+=V(side*.96f,-3.09f,4.08f)*worry;
  float furrow=squeeze()*spot((x+96)/38.f,(y-21.f)/13.f);
  q+=V(-1.74f,-.83f,1.41f)*furrow;
  q.z-=5.7f*squeeze()*s(86,124,y)*s(75,22,ax);
  // The malar fat pad moves against the lower lid as the cheek presses
  // into the shoulder. Limit the fold here so the skin remains tangent
  // when the camera looks down into the crease.
  if(x<0&&y>31&&y<89){
   float fold=s(-.3f,5.1f,aperture(x,y))*s(35,54,y)*s(87,72,y);
   float muscle=spot((x+46)/37.f,(y-61)/16.f)*tuck();
   float front=166.41f-.00313f*sq(x+7.f)-.018f*sq(y-61);
   float lift=max(0.f,front-q.z)*fold*muscle;
   q+=V(-.51f,-.34f,.92f)*lift;
  }

  // The eyelid margin stays welded to the eye socket, even while the
  // corresponding cheek lifts and turns into the line of sight.
  if(x>0 && ax<123 && y>-56 && y<92){
   float rim=s(16.41f,2.91f,aperture(x,y));
   q=mix(q,stitched,rim*(.76f+.24f*max(a.bow,squeeze())));
  }
  float rosette=spot((x+112)/22.f,(y+68)/37.f)*s(15,62,z);
  q+=V(-3.6f,1.1f,5.92f)*rosette;
  q+=V(-3.2f,9.36f,4.5f)*spot((x+61)/52.f,(y-84)/22.f)*tuck();
  q.y+=4.7f*spot((x-9)/43.f,(y-104)/26.f)*tuck();
  return mix(p,q,front)+height;
 }
 // The parting runs from the bridge into the crown. Each direction is in
 // rest space. The orbital muscles change the comb as the lid closes.
 V comb(V rest,float clear)const{
  float x=rest.x,y=rest.y,z=rest.z,ax=abs(x),side=copysignf(1.f,x);
  float skin=s(35.f,116.f,z);
  float outward=s(15,119,ax);
  float brow=s(-76,-17,y)*s(36,-14,y);
  float away=s(-89,-29,y)*s(72,31,y);
  float crown=s(-77,-134,y);
  float near=s(-42,-101,x);
  float sweep=s(-60,37,y);
  V crownFlow=norm(V(-1.f,-.15f+.49f*s(67,17,z),-.91f));
  V crest=norm(V(x*.015f-.37f,-1.17f,-1.11f));
  V browFlow=norm(V(1.41f*side*outward-.21f,-1.52f+.89f*outward,-.65f));
  V temple=norm(V(side,-.19f+.16f*s(-35,23,y),-.94f));
  V d=mix(crest,browFlow,away);
  d=mix(d,temple,s(65,132,ax));
  d=mix(d,crownFlow,crown);
  float wave=noise(rest*.035f);
  float back=near*s(108,9,z);
  V nap=norm(V(-.51f,.62f+.16f*wave,-.97f));
  d=mix(d,nap,back*(.68f+.25f*sweep));
  d=mix(d,temple,s(-119,-58,y)*s(-51,-122,x)*s(4,75,z)*.89f);
  d=mix(d,crownFlow,crown*s(74,31,z)*.73f);
  float lower=s(27.f,59.f,y);
  float lip=spot(x/54.f,(y-65)/23.f)*skin;
  V cheek=norm(V(side,.96f+.007f*(y-63),-.61f));
  V jaw=norm(V(.009f*x,1,-.33f));
  V moustache=norm(V(x*.013f,1.f,-.05f));
  V flow=mix(cheek,jaw,s(74,16,ax));
  flow=mix(flow,jaw,s(83,134,y));
  d=mix(d,flow,lower*(.36f+.64f*s(-6,82,z)));
  float sideburn=s(41,94,-x)*s(14,66,y)*s(136,94,y);
  d=mix(d,norm(V(-1,.953f,-.48f)),sideburn*s(-2,76,z)*.67f);
  if(clear<48.f){
   float part=s(23,101,ax);
   float perimeter=s(48,9,clear);
   float low=s(22,46,y);
   V radial=norm(V(.015f*(ax-16)*side-.12f,-1.24f+.9f*part,-.49f));
   V squint=norm(V((.51f+.83f*part)*side,-.32f,-.43f));
   radial=mix(radial,squint,a.blink*part*.85f);
   V malar=norm(V(side*(.5f+.72f*part),.096f+.029f*(y-46),-.35f));
   d=mix(d,mix(radial,malar,low),.79f*perimeter);
  }
  float templeLock=spot((x+104)/37.f,(y+18)/47.f)*s(28,98,z);
  d=mix(d,norm(V(-1,.209f-.11f*brow,-.84f)),templeLock*.89f);
  float ridge=skin*spot((x+53)/42.f,(y-49)/9.f);
  d=mix(d,norm(V(-.94f,.31f-.21f*tuck(),-.27f)),ridge*.61f);
  d=mix(d,moustache,lip*.96f);
  float pad=skin*spot((x+29)/29.f,(y-68)/17.f);
  d=mix(d,norm(V(-.37f,.98f,-.26f)),pad*.96f);
  float cushion=skin*spot((x-38.f)/54.f,(y-69.f)/26.f);
  d=mix(d,norm(V(.68f,.94f-.81f*tuck(),-.27f)),cushion*.74f);
  float vertical=skin*spot((x+8)/24.f,(y-34.f)/17.f);
  d=mix(d,norm(V(-.23f,-1.f,-.26f)),vertical*.81f);
  float saddle=spot((x+123)/37.f,(y+38)/32.f)*s(15,65,z);
  d=mix(d,norm(V(-1,.47f,-.31f)),saddle*.58f);
  float rosette=spot((x+111)/22.f,(y+71)/34.f)*s(15,71,z);
  d=mix(d,norm(V(-1,.25f+.016f*(y+61),-.36f)),rosette*.81f);
  float pillow=spot((x+48)/34.f,(y-58)/19.f)*skin;
  d=mix(d,norm(V(-.56f,.83f,-.38f)),pillow*.81f);
  float radial=spot((x-47)/54.f,(y+34)/57.f)*skin;
  d=mix(d,norm(V(.81f,-1.f,-.54f)),radial*.713f);
  float part=spot((x+12)/31.f,(y+6)/47.f)*skin;
  d=mix(d,norm(V(-.24f,-1.f,-.13f)),part*.87f);
  float tuckMouth=spot((x+42)/39.f,(y-66)/16.f)*skin;
  d=mix(d,norm(V(-.22f,1.f,-.34f)),tuckMouth*.59f);
  d=mix(d,norm(V(-.31f,1.f,-.31f)),.61f*spot((x+31)/32.f,(y-84)/21.f)*skin);
  float curl=spot((x+44)/31.f,(y-60)/16.f)*skin*tuck();
  d=mix(d,norm(V(-1.f,.48f,.43f)),curl*.93f);
  d=norm(d+tousle(rest)*.038f);
  return r.b*d;
 }
 Coat coat(V p,V n,float u,float v)const{
  V rest=frontPoint(u,v);
  float x=rest.x,y=rest.y,z=rest.z,ax=abs(x);
  float face=s(61,118,z);
  float clear=face>.1f?aperture(x,y):60.f;
  float side=s(-41,-119,x);
  float rear=s(-62,-129,x)*s(76,-4,z);
  float bridge=face*spot(x/41,(y-1)/54);
  float cheek=spot((ax-62)/77,(y-63)/29)*s(53,107,z);
  float chin=spot(x/64,(y-115)/32)*s(25,88,z);
  float muzzle=face*s(22.f,66.f,y)*s(131,86,y)*s(103,41,ax);
  float nose=face*spot((x+3)/24.f,(y-44)/15.f);
  float jaw=s(62,124,y)*s(124,36,ax)*s(22,76,z);
  auto oral=lips(x,y);
  V d=comb(rest,clear);
  V streak=rest-r.b.inv(d)*(.091f*dot(d,r.b*rest));
  float locks=noise(streak*.159f)+.46f*noise(streak*.43f);
  float length=25.61f+2.31f*noise(rest*.077f)+2.39f*noise(rest*.031f);
  float socket=s(41.f,5.f,clear);
  length*=1.f-.14f*bridge+.102f*locks;
  length*=1.f-.26f*socket;
  length*=1.f-.45f*spot((x+33.f)/46.f,(y-40.f)/22.f)*face;
  length*=1.f-.68f*nose;
  length*=1.f-.081f*side-.09f*rear;
  length*=1.f-.13f*s(-109,-145,y);
  length*=1.f-.22f*s(94,134,y);
  length*=1.f-.27f*s(11,53,x)*face;
  length*=1.f-.19f*jaw;
  length*=1.f-.169f*spot((x+13)/93.f,(y-5)/62.f)*face;
  length*=1.f-.1f*s(31,16,oral.distance)*face;
  length*=1.f+.27f*spot((x+33)/44.f,(y-58)/24.f)*face;
  length*=1.f+.22f*spot((x-78)/24.f,(y-16)/27.f)*face;
  length*=1.f-.33f*s(67,121,y)*tuck();
  length*=1.f+.065f*cheek;
  length*=s(-.61f,x>0?6.61f:3.11f,clear);
  length*=1.f-.219f*s(14.f,1.f,clear);
  length*=1+.56f*spot((x+44)/32.f,(y-59)/13.f)*face*tuck();
  float guard=s(7,16,oral.distance)*2.11f;
  float cut=max(0.f,oral.distance-.83f)*.93f+guard;
  length=mix(length,min(length,cut),face);
  float crest=s(-98,-139,y);
  float flyaway=crest*(.157f+.089f*noise(rest*.059f));
  float lift=.161f+.064f*cheek+.152f*rear+flyaway;
  length*=1+.19f*crest+.22f*rear;
  float rootSwirl=spot((x+109)/28.f,(y+68)/41.f)*s(17,71,z);
  length*=1+.32f*rootSwirl;
  lift+=.23f*rootSwirl;
  lift+=.56f*spot((x+45)/26.f,(y-62)/13.f)*tuck()*face;
  float radius=.338f-.044f*face+.039f*rear+.024f*side;
  Coat fur{{},d,length,.069f,radius,lift,.13f};
  if(eye.shadowOnly)return fur;

  // Slate undercoat on the cheek, copper guard hairs over the brow, and
  // a soft cream patch reaching the far lip all respond to both lights.
  float blue=s(-27,-113,x)*s(-129,-67,y)*s(131,73,y);
  float ginger=s(-86,5,x)*s(43,114,z);
  float cream=s(-51,34,x)*s(34,70,y)*s(124,94,y)*face;
  float bib=s(-56,-7,x)*s(39,83,y)*s(132,105,y)*s(24,88,z);
  float sky=s(-82,-139,y);
  float apricot=s(-29,64,x)*face;
  V pigment=mix(V(132,77,59),V(66,58,64),blue);
  pigment=mix(pigment,V(171,82,61),ginger);
  pigment=mix(pigment,V(251,189,123),cream);
  pigment=mix(pigment,V(179,104,76),chin*.73f);
  pigment=mix(pigment,V(133,78,64),sky);
  V incident=light.evaluate(p,n,d,rest,.52f,.12f*cheek,.36f+.36f*ginger,1.f);
  V c=.54f*incident+.49f*pigment;
  float cave=spot((x+103)/48,(y+62)/46)*s(26,79,z);
  c=mix(c,c*V(.51f,.61f,.73f)+V(0,2,4),cave);
  c+=V(6,9,12)*blue*s(-13,27,y);
  c*=1-.18f*s(-46,-99,x)*s(3,48,z)*s(20,75,y);
  float lower=spot((x+63)/41,(y-55)/23)*face;
  c*=1-.39f*lower;
  c*=1-.22f*spot((x+48)/62,(y-105)/28)*s(33,86,z);
  c+=V(23,9,4)*spot((x+55)/53,(y-99)/31)*s(39,89,z);
  c+=V(32,14,8)*spot((x+51)/56,(y+83)/51)*s(16,76,z);
  c+=V(24,29,23)*apricot;
  c+=V(26,14,8)*chin;
  c+=V(39,29,25)*muzzle;
  c+=V(25,39,26)*bib;
  c*=1-.168f*spot((x+16)/47,(y-68)/14)*face;
  c*=1-.15f*spot((x+4)/46.f,(y-19)/39)*face;
  c*=1-.22f*nose;
  c*=1-.31f*jaw*tuck();
  float chinShade=s(82,132,y)*s(48,-53,x);
  c*=1-.58f*chinShade;
  c*=1-.31f*s(123,144,y);
  c*=1-.31f*s(76,117,y)*s(76,119,-x);
  c+=V(21,9,6)*s(136,145,y);
  float browTint=s(53,124,z)*s(69,11,x)*s(-28,-78,y);
  c=mix(c,c*V(.59f,.66f,.78f)+V(2,5,5),browTint*.95f);
  float tuftShadow=spot((x+121)/29.f,(y-42)/42.f)*s(47,92,z);
  c=mix(c,c*V(.72f,.81f,.97f),tuftShadow);
  float cheekFold=spot((x+81)/35.f,(y-65)/26.f)*s(28,92,z);
  c=mix(c,c*V(.61f,.78f,.88f)+V(0,3,8),cheekFold);
  c+=V(47,22,13)*spot((x+8)/33.f,(y-2)/48.f)*face;
  c+=V(37,23,13)*spot((x+61)/41.f,(y+25)/27.f)*face;
  c+=V(58,36,17)*spot((x+21)/24.f,(y-58)/17.f)*face;
  c+=V(26,17,16)*spot((x-41)/52.f,(y-64)/22.f)*face;
  c*=1-.31f*spot((x-46)/40.f,(y-94)/26.f)*face;
  c=mix(c,c*V(.89f,.79f,.83f),spot((x+19)/23.f,(y-9)/46.f)*face);
  c=mix(c,c*V(.94f,.89f,.91f),spot((x-4)/28.f,(y-82)/19.f)*face);
  c=mix(c,c*V(.83f,.73f,.83f),spot((x-42)/48.f,(y-87)/29.f)*face);
  c+=V(29,19,17)*spot((x+21)/33.f,(y-91)/16.f)*face;
  c+=V(27,13,8)*spot((x+23)/34.f,(y-75)/23.f)*face;
  c+=V(28,21,13)*spot((x-43)/43.f,(y-101)/21.f)*face;
  float wincing=squeeze();
  c+=V(47,14,9)*wincing*spot((x+92)/31.f,(y-17)/14.f)*face;
  c*=1-.28f*wincing*spot((x+34)/31.f,(y-26)/15.f)*face;
  c+=V(55,53,45)*spot((x-59)/42.f,(y+9)/32.f)*face;
  c+=V(76,47,24)*wincing*spot((x-78)/45.f,(y-39)/23.f)*face;
  c+=V(42,34,29)*wincing*spot((x-34)/46.f,(y+21)/24.f)*face;
  float window=(1-.8f*a.bow)*(.736f-.019f*wincing);
  c+=V(81,66,29)*window*spot((x-85)/49.f,(y+21)/64.f)*s(32,112,z);
  c+=V(57,69,36)*window*spot((x-39)/33.f,(y+11)/53.f)*face;
  c+=V(63,39,23)*window*spot((x-76)/46.f,(y-37)/32.f)*face;
  c+=V(39,31,24)*window*spot((x-2)/15.f,(y-118)/32.f)*s(22,86,z);
  c+=V(43,31,36)*window*spot((x-69)/53.f,(y-97)/41.f)*s(22,84,z);
  c+=V(25,11,7)*spot((x+42)/54.f,(y-91)/21.f)*s(45,89,z);
  c*=1-.14f*spot((x-6)/37.f,(y-32)/23.f)*face;
  c=mix(c,c*V(.91f,.79f,.81f),spot((x+16)/36.f,(y-14)/68.f)*face);
  c+=V(16,19,14)*spot((x-10)/24.f,(y-16)/58.f)*face;
  c+=V(7,14,9)*spot((x+29)/44.f,(y-2)/37.f)*face;
  c+=V(13,28,15)*spot((x-7)/39.f,(y-63)/19.f)*face;
  c*=1-.26f*spot((x-72)/32.f,(y-91)/16.f)*face;

  // Tangential transmission separates the back hairs from the wall.
  // A second opening in the window lights the underside of the mane.
  float rim=s(.14f,.89f,-n.x)*s(.92f,.49f,n.z)*s(-35,-85,x);
  float collar=s(68,105,y)*s(144,118,y)*s(46,116,-x);
  float rimLight=eye.lights.key.light(p+n*6.1f+d*4.2f,8.f,.061f,4.1f);
  float glow=(rim*.86f+.13f*collar)*(.75f+.25f*rimLight);
  float rimBreak=.21f*noise(rest*.043f)+.16f*noise(rest*.102f);
  glow*=.83f+.31f*s(14,-25,y)-.39f*s(61,99,y)+rimBreak;
  glow*=1+.33f*noise(rest*.108f)+.162f*locks;
  c+=V(163,99,61)*glow;
  c+=V(35,18,14)*rear*s(-.19f,-.92f,n.x);
  c*=1-.17f*rim*s(31,103,y);
  c+=V(61,37,22)*rear*bell((y-1)/16.f);
  c+=V(94,52,26)*s(-112,-137,x)*s(98,27,z)*bell((y+13)/17.f);
  c+=V(48,28,17)*side*tuck()*s(24,-42,z)*s(6,81,y);
  c+=V(24,12,9)*rear*bell((y-32)/14.f);
  c*=1-.17f*rear*bell((y-18)/8.f);
  c+=V(23,14,11)*s(-112,-143,y)*s(4,-73,x);
  c+=V(94,89,77)*s(-114,-148,y)*s(-8,-75,x);
  c*=1-.21f*s(-98,-140,y)*s(1,31,z)*s(71,29,x);
  float ledge=s(133,76,y)*s(14,48,y)*s(75,14,z)*s(84,129,-x);
  c+=V(68,41,26)*ledge;
  c+=V(46,38,31)*ledge*noise(rest*.113f);
  c*=1-.32f*s(39,-17,x)*s(-99,-134,y)*s(26,73,z);
  c*=1-.28f*spot((x+31)/51,(y+106)/44)*s(49,98,z);

  // The warm forehead catches more key light during the bow. The soft
  // crease below the brow shields the eye and its surrounding skin.
  float fold=spot((x+35)/36,(y-22)/41)*face;
  float tuckLight=spot((x-15)/67,(y+38)/43)*face;
  float late=s(213,228,a.t);
  c+=V(88,77,32)*(a.bow+.11f*tuck()-.62f*late)*tuckLight;
  c+=V(46,21,14)*late*spot((x-43)/43,(y+22)/28)*face;
  c*=1-.32f*late*spot((x+9)/75,(y+84)/42)*s(35,93,z);
  c+=V(32,17,7)*spot((x+1)/36,(y-17)/37)*face;
  c+=V(41,26,13)*spot((x+32)/48,(y-76)/22)*face;
  c+=V(79,52,27)*tuck()*spot((x+27)/33,(y-54)/17)*face;
  float mane=spot((x+119)/41,(y+21)/42)*s(13,66,z);
  c=mix(c,c*V(.58f,.74f,.85f)+V(2,7,8),.84f*mane);
  c+=V(26,21,16)*crest*s(-.31f,.81f,dot(n,light.sun));
  c*=1-.21f*tuck()*fold;
  c*=1-.23f*a.bow*spot((x-58)/46,(y-22)/36)*face;
  c+=V(42,23,17)*s(-35,-97,x)*s(-95,-49,y)*s(21,-17,y)*s(57,124,z);
  c*=1-.18f*spot((x+121)/23.f,(y+34)/29.f)*s(13,68,z);
  c+=V(26,12,12)*a.bow*spot((x+61)/47,(y+92)/49);
  c+=V(14,19,23)*s(-73,-129,x)*s(87,3,y)*s(59,122,z);
  c=mix(c,c*V(.74f,.82f,.89f),.96f*spot((x-52)/45.f,(y+14)/48.f)*face);
  c+=V(31,29,18)*spot((x-52)/42.f,(y-60)/18.f)*face;
  c=mix(c,c*V(1.06f,.96f,.95f),.9f*a.bow*face);
  float saddle=spot((x+139)/19.f,(y+19)/16.f)*s(6,49,z)*s(102,69,z);
  c+=V(119,73,45)*saddle;
  c+=V(19,8,3)*rootSwirl;
  c*=1-.24f*spot((x+132)/14.f,(y+37)/13.f)*s(3,46,z);
  c*=1-.18f*spot((x+145)/12.f,(y-4)/15.f)*s(57,18,z);
  c+=V(27,14,10)*a.bow*rootSwirl;
  float crownBand=spot((x+46)/41.f,(y+136)/22.f)*s(-2,28,z);
  c+=V(64,59,51)*crownBand;
  c*=1-.19f*s(13,45,y)*s(26,-17,z)*s(-82,-127,x);
  c*=1-.28f*spot((x+126.f)/23.f,(y-79)/21.f)*s(76,17,z);
  c=mix(c,c*V(.76f,.82f,.85f)+V(1,5,6),s(0,58,z)*spot((x+106.f)/28.f,(y+52.f)/28.f));
  c*=1-.21f*spot((x+119)/21.f,(y+44)/26.f)*s(29,70,z);
  c*=1+.096f*locks+.071f*noise(rest*.13f);
  if(clear<32){
   float fold=s(26,2,clear);
   float top=s(32,-2,y);
   float tear=bell((clear-2.7f)/2.33f);
   if(x<0){
    float inner=s(58,22,ax);
    float outer=s(59,101,ax);
    c*=1-.31f*fold*(.59f*top+.74f*inner);
    c*=1-.21f*s(20.f,5.f,clear)*(1-.47f*outer);
    c+=V(25,5,4)*outer*fold;
    c+=V(22,8,5)*tear*outer;
    V edge=mix(V(66,29,23),V(177,79,45),outer);
    c=mix(c,edge,s(3.11f,-.34f,clear));
    c*=1-.26f*wincing*fold*s(96.f,57.f,ax);
    c+=V(34,18,14)*wincing*spot((x+86)/33.f,(y-21)/11.f);
   }else{
    float border=s(50,89,ax);
    float corner=s(5.5f,-.3f,clear);
    c+=V(59,25,16)*top*fold;
    c*=1-.46f*bell((clear-5.1f)/4.13f)*border;
    c*=1-.16f*fold;
    c+=V(57,33,17)*tear*border;
    V edge=mix(V(169,66,38),V(123,39,24),border);
    c=mix(c,edge,corner);
    c=mix(c,V(113,38,23),wincing*corner*.79f);
    c*=1-.16f*fold;
   }
  }
  if(oral.distance<21&&face>.2f){
   c*=1-.49f*s(12,1,oral.distance)*(1-.55f*s(.15f,.61f,a.jaw));
   c*=1-.69f*tuck()*s(17,2,oral.distance);
   c*=1-.63f*tuck()*s(8,-19,x)*bell((y-81)/8.8f);
   c=mix(c,V(32,2,4),s(2.43f,.14f,oral.distance));
  }
  c+=V(48,17,18)*wincing*spot((x-43)/37.f,(y-20)/19.f)*face;
  c+=V(23,19,14)*wincing*spot((x-64)/54.f,(y-51)/27.f)*face;
  c+=V(33,21,18)*wincing*spot((x+61)/56.f,(y-86)/27.f)*face;
  c+=V(32,26,18)*spot((x-49)/24.f,(y-56)/21.f)*face;
  c+=V(18,16,14)*spot((x-7)/28.f,(y-104)/34.f)*s(22,91,z);
  c*=1-.21f*spot((x-53)/41.f,(y-95)/23.f)*face;
  c+=V(9,12,21)*spot((x+44)/35.f,(y-61)/17.f)*tuck()*face;
  c+=V(17,22,27)*spot((x+88)/46.f,(y-59)/27.f)*tuck()*s(58,105,z);
  c*=1-.32f*spot((x-23)/39.f,(y-69)/18.f)*tuck()*face;
  c*=1-.39f*spot((x-6)/44.f,(y-84)/17.f)*late*face;
  // The broad muzzle is pale inside the lit cheek, with the finest
  // short down close to the nostril. Its root remains in soft shadow.
  c+=V(32,18,14)*spot((x+17)/39.f,(y-75)/24.f)*face*(1-.43f*wincing);
  c+=V(47,39,35)*spot((x-51)/55.f,(y-83)/38.f)*face*(1-.64f*a.bow);
  c+=V(17,6,11)*spot((x+31)/49.f,(y-93)/24.f)*face;
  c*=1-.16f*spot((x+47)/41.f,(y-83)/13.f)*face;
  fur.c=c;
  return fur;
 }
 void skull(){
  eye.mesh(761,443,[&](float u,float v){return r*skin(frontPoint(u,v));},
   [&](V p,V n,float u,float v){return coat(p,n,u,v);},4,582643u);
 }
 void orbs(){nearEye.draw(eye);farEye.draw(eye);}
 // Sweep a row of tiny guards from the cheek onto the lower eyelid.
 // The whole row follows the active aperture, with continuously varied
 // roots on the malar ridge. Only the occasional tip crosses the cornea.
 void cilia(){
  if(eye.shadowOnly)return;
  eye.current=Skull;
  for(int side:{-1,1}){
   bool near=side<0;
   const Orbit& orbit=near?nearEye:farEye;
   int groups=near?41:28;
   for(int j=0;j<groups;++j){
    uint32_t tuft=hashU(1631287u*j+731421u*(side+2));
    float arg=(j+.5f+.37f*rnd(tuft))/groups;
    float angle=mix(.97f,2.074f,arg);
    float dx=cosf(angle)*orbit.width,dy=sinf(angle)*orbit.half;
    V center(side*orbit.centerX,orbit.middle,0);
    V ray(side*(dx*orbit.co-dy*orbit.si),dx*orbit.si+dy*orbit.co,0);
    float lo=0.f,hi=1.9f;
    V origin(side*eyeX,eyeY,0);
    for(int i=0;i<12;++i){
     V test=origin+center+ray*((lo+hi)*.5f);
     if(orbit.clearance(test.x,test.y)>1.61f)hi=(lo+hi)*.5f;
     else lo=(lo+hi)*.5f;
    }
    V base=origin+center+ray*((lo+hi)*.5f);
    V crest=innerSkin(base.x,base.y);
    V normal=norm(crest-orbit.E);
    V outward=norm(ray);
    V tangent{-outward.y,outward.x,0};
    float length=near?5.13f:2.07f;
    float drift=near?-.81f:.29f;
    V fan=norm(r.b*V(side,-.27f+drift*.11f,.31f));
    V target=crest+fan*(length*(1+.3f*rnd(tuft+3)))+normal*(1.04f+.81f*rnd(tuft+19));
    V direction=norm(target-crest);
    float outer=s(-.22f,.81f,cosf(angle));
    V c=near?mix(V(74,39,33),V(115,61,44),outer):mix(V(165,91,66),V(114,41,27),outer);
    c*=1-.22f*orbit.slit;
    c*=1-.35f*tuck()*s(.5f,-.5f,cosf(angle));
    Knot guide{};guide.p=crest;guide.d=direction;guide.n=normal;
    for(int i=0;i<(near?23:13);++i){
     uint32_t id=hashU(tuft+832719u*i);
     V rest=base+outward*(1.3f+3.47f*uni(id+3))+tangent*(1.18f*rnd(id+13));
     V root=innerSkin(rest.x,rest.y)+normal*(.38f+.28f*rnd(id+7));
     V travel=target-root;
     float guard=s(.71f,.99f,uni(id+1));
     V d=norm(travel+normal*(.79f*rnd(id+23))+r.b*Y*(.51f*rnd(id+4)));
     float l=len(travel)*(.84f+.36f*guard);
     V pigment=c+V(79,61,49)*(guard*s(.31f,.86f,sinf(angle)));
     eye.fibre(root,normal,d,normal*.054f,pigment,V(.04f,.12f,.13f),guide,tuft,l,.11f,.213f,.071f,id);
    }
   }
  }
 }
 // The fine, pale hairs at the nose split around the two pads and cross
 // the lower lids. Their roots and their distal targets are anchored in
 // different parts of the face as the cheeks deform.
 void whiskers(){
  if(eye.shadowOnly)return;
  eye.current=Skull;
  for(int side:{-1,1}){
   int groups=side<0?151:78;
   for(int j=0;j<groups;++j){
    uint32_t tuft=hashU(17317u*j+(side+5)*371023u);
    float u=uni(tuft),v=uni(tuft+7);
    float x=side*(13.f+30.15f*u);
    float y=46.4f+v*22.93f+u*2.18f;
    float length=7.3f+9.1f*uni(tuft+51);
    float rise=-1.51f+15.31f*v-2.87f*tuck()+3.74f*rnd(tuft+9);
    V root=innerSkin(x,y);
    V dx=innerSkin(x+.47f,y)-root,dy=innerSkin(x,y+.47f)-root;
    V n=norm(cross(dx,dy));
    V aim=innerSkin(x+side*length,y+rise);
    V path=aim-root;
    V guide=norm(path+r.b*V(0,0,2.1f));
    V pigment=side<0?mix(V(128,75,56),V(90,62,48),u):mix(V(236,172,94),V(268,193,114),u);
    pigment+=V(16,12,7)*(1-u)*bell((v-.17f)/.19f);
    pigment*=1+.14f*rnd(tuft+12);
    Knot lock{};lock.p=root;lock.n=n;lock.d=guide;
    for(int k=0;k<17;++k){
     uint32_t id=hashU(k*46163u+tuft);
     V p=innerSkin(x+1.69f*rnd(id+11),y+1.47f*rnd(id+17));
     float tuftLift=1.51f*tuck()*s(-8,-27,x);
     p+=r.b*Z*(.63f+.68f*rnd(id+33)+tuftLift);
     V d=norm(guide+r.b*V(0,.05f*rnd(id+721),.054f*rnd(id+19)));
     eye.fibre(p,n,d,r.b*Y*(.084f+.08f*v),pigment,V(.083f,.134f,.21f),lock,tuft,
               min(14.f,max(5.f,len(path)*.82f)),.119f,.186f,.123f,id);
    }
   }
  }
 }
 // The upper lid carries a fan of fine short hairs that veil its
 // silhouette. These roots follow the orbicularis muscle through the
 // prolonged asymmetric squint, with a separate lateral brow motion.
 void eyebrow(){
  if(eye.shadowOnly)return;
  for(int side:{-1,1}){
   const Orbit& orbit=side<0?nearEye:farEye;
   float engage=s(.096f,.87f,orbit.slit);
   if(engage<.01f)continue;
   bool near=side<0;
   int groups=near?137:89;
   for(int j=0;j<groups;++j){
    uint32_t tuft=hashU(37197u*j+64159u*(side+2));
    float t=(j+.5f+.36f*rnd(tuft))/groups;
    float angle=mix(3.27f,6.18f,t);
    float dx=cosf(angle)*orbit.width,dy=sinf(angle)*orbit.half;
    V center(side*(eyeX+orbit.centerX),eyeY+orbit.middle,0);
    V ray(side*(dx*orbit.co-dy*orbit.si),dx*orbit.si+dy*orbit.co,0);
    float low=0,high=1.88f;
    for(int k=0;k<13;++k){
     V at=center+ray*((low+high)*.5f);
     if(orbit.clearance(at.x,at.y)>1.24f)high=(low+high)*.5f;
     else low=(low+high)*.5f;
    }
    V edge=center+ray*((low+high)*.5f);
    V pos=innerSkin(edge.x,edge.y);
    V n=norm(pos-orbit.E);
    V tangent=norm(V(side*(.78f+.97f*t),-.55f+.84f*t,.57f));
    V cross=norm(V(-tangent.y,tangent.x,0));
    float lift=near?1.13f:1.02f;
    float reach=(near?15.8f:6.94f)*(1.f+.56f*rnd(tuft+71));
    V q=edge+V(side*(near?6.7f:4.81f),.61f+1.09f*rnd(tuft+13),0);
    V root=edge+V(-side*(6.15f+4.47f*rnd(tuft+3)),-reach,0);
    V p0=innerSkin(root.x,root.y);
    V aim=pos+orbit.outer*V(q.x-edge.x,q.y-edge.y,0)+n*lift;
    Knot guide{};guide.p=p0;guide.n=n;guide.d=norm(aim-p0);
    V pigment=near?mix(V(41,17,16),V(138,69,57),s(.29f,.91f,t)):mix(V(122,49,35),V(149,58,38),t);
    pigment*=1.f+.14f*rnd(tuft+35);
    for(int k=0;k<(near?18:14);++k){
     uint32_t id=hashU(tuft+41327u*k);
     V base=root+cross*(2.31f*rnd(id+27))+tangent*(1.31f*rnd(id+8));
     V start=innerSkin(base.x,base.y)+n*(.87f+.53f*rnd(id+151));
     V d=aim-start+r.b*V(.68f*rnd(id+59),.41f*rnd(id+621),.49f*rnd(id+112));
     float length=(.79f+.26f*rnd(id+17))*len(d)*engage;
     eye.fibre(start,n,norm(d),n*.132f,pigment,V(.038f,.064f,.25f),guide,tuft,length,.17f,.203f,.201f,id);
    }
   }
  }
 }
 // The two rows come together when the orbital muscles press. The
 // guards lie almost horizontally across the crease of the outer lid.
 void fold(){
  const Orbit& o=nearEye;
  float press=s(.71f,.932f,o.slit);
  if(eye.shadowOnly||press<.001f)return;
  float x=-eyeX-o.centerX,y=eyeY+o.middle;
  for(int j=0;j<111;++j){
   uint32_t tuft=hashU(j*148213u+4181u);
   float t=(j+.5f+.38f*rnd(tuft))/111.f;
   float angle=mix(-1.04f,.97f,t);
   V ray(-o.width*cosf(angle),o.half*sinf(angle),0);
   float lo=0,hi=1.63f;
   for(int k=0;k<12;++k){
    float slide=(lo+hi)*.5f;
    if(o.clearance(x+slide*ray.x,y+slide*ray.y)>.32f)hi=slide;
    else lo=slide;
   }
   V edge=V(x,y,0)+ray*((lo+hi)*.5f);
   V loc=innerSkin(edge.x,edge.y);
   V n=norm(loc-o.E);
   float lower=s(.41f,.61f,t);
   float crest=t>.5f?1.f:-1.f;
   V root=edge+V(3.18f+2.46f*rnd(tuft+39),crest*(8.17f+4.87f*uni(tuft+37)),0);
   V pivot=innerSkin(root.x,root.y);
   V target=loc+n*(1.13f+.87f*uni(tuft+91))+o.outer*V(-8.43f+2.22f*rnd(tuft+41),1.32f*rnd(tuft+71),0);
   Knot guide{};guide.p=pivot;guide.n=n;guide.d=norm(target-pivot);
   V color=mix(V(142,73,54),V(99,51,46),lower);
   color*=1.f+.18f*rnd(tuft+29);
   for(int i=0;i<19;++i){
    uint32_t id=hashU(tuft+10389u*i);
    V p=innerSkin(root.x+3.35f*rnd(id+39),root.y+2.76f*rnd(id+47));
    p+=n*(.81f+.7f*rnd(id+21));
    V path=target-p+o.outer*V(.92f*rnd(id+9),.68f*rnd(id+81),.42f*rnd(id+71));
    float length=press*(.89f+.14f*rnd(id+28))*len(path);
    eye.fibre(p,n,norm(path),n*.113f,color,V(.092f,.031f,.139f),guide,tuft,length,.121f,.169f,.11f,id);
   }
  }
 }
 // Guard hairs cross the inner edge of the malar pad in a low fan.
 // Their roots remain in the muzzle while the tips brush the lid.
 void malar(){
  float t=tuck();
  if(eye.shadowOnly||t<.001f)return;
  for(int j=0;j<251;++j){
   uint32_t tuft=hashU(j*831757u+625211u);
   float u=uni(tuft+47),v=uni(tuft+51);
   float x=-10.71f-37.83f*u,y=51.03f+v*22.37f+.16f*(x+31);
   float z=173.21f-.0026f*sq(x+3)-.013f*sq(y-63);
   V loc=innerSkin(x,y);
   V root=mix(loc,r*V(x,y,z),.81f*t);
   V n=norm(r.b*V(-.24f,-.19f,.94f));
   V aim=r*V(x-29.41f+1.17f*rnd(tuft+83),y+12.06f+2.11f*rnd(tuft+91),z-1.17f+2.51f*rnd(tuft+8));
   V dir=norm(aim-root);
   Knot guide{};guide.p=root;guide.n=n;guide.d=dir;
   V coat=mix(V(161,86,59),V(157,91,76),s(.07f,.96f,v));
   coat=mix(coat,V(95,74,77),s(.31f,.98f,u)*.79f);
   coat*=1.04f+.23f*rnd(tuft+41);
   for(int i=0;i<31;++i){
    uint32_t id=hashU(tuft+83935u*i);
    V base=root+r.b*V(2.17f*rnd(id+1),1.51f*rnd(id+779),.94f*rnd(id+57));
    V path=aim-base+r.b*V(.67f*rnd(id+11),.81f*rnd(id+13),1.07f*rnd(id+229));
    float length=t*len(path)*(.91f+.22f*rnd(id+199));
    eye.fibre(base,n,norm(path),n*.113f,coat,V(.038f,.093f,.161f),guide,tuft,length,.071f,.236f,.117f,id);
   }
  }
 }
 void ivory(){
  eye.sweep([&](float u){return r*V(-1.5f+u*1.6f,-138.f-64.8f*u,3.7f-u*12);},r.b.x,
   [&](float angle,float u){return V(21.6f*powf(1.0001f-u,.84f)*(1+.021f*sinf(37*u-2*angle)));},
   [&](V p,V n,float u,float v){
    float edge=s(-.51f,.84f,dot(n,light.sun));
    V c=mix(V(120,112,121),V(327,317,298),edge)+V(76,56,34)*s(.02f,.92f,n.x);
    c*=.89f+.14f*v+.034f*sinf(39*v-12.56f*u)+.036f*noise(r.local(p)*.56f);
    return Coat{c};
   },58,76);
 }
 void draw(){
  eye.current=Skull;skull();
  orbs();cilia();eyebrow();fold();whiskers();malar();eye.current=Muzzle;nose();mouth();
  fringe([&](float x,float y){return innerSkin(x,y);});
  eye.current=Crown;ivory();eye.current=Horn;Ears(eye).draw();
 }
};
