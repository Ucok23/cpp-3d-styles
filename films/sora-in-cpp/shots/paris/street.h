#pragma once
#include "atelier.h"
namespace cafe {
// Window tracks use left sill height, gold jamb and the crosspiece in the far pane.
struct Frame{
 float f,right,sill,crosspiece,base,drift,tilt,red,theta,pole,balcony;
 float jitter=0,slope=.141f;
 explicit Frame(Action a):f(a.f){
  static constexpr float edge[][2]={{0,1007},{10,984},{20,945},{30,906},{40,873},{50,840},{60,819},{70,804},{80,801},{90,828},{100,855},{110,879},{120,900},{130,918},{140,912},{150,912},{160,894},{170,873},{180,861},{190,867},{200,885},{210,921},{220,936},{240,927},{250,921},{270,924},{290,942},{300,966},{316,1002},{335,1005},{350,976},{370,936},{380,921},{390,939},{402,967},{423,995},{437,980},{450,951},{460,927},{470,915},{500,924},{520,897},{530,879},{540,855},{560,837},{570,861},{580,885},{599,893}};
  static constexpr float baseLine[][2]={{0,423},{10,393},{20,387},{30,402},{40,402},{60,390},{70,396},{80,378},{90,375},{100,375},{110,396},{120,402},{140,423},{150,414},{170,396},{180,393},{190,381},{200,387},{220,402},{240,393},{260,390},{280,399},{290,402},{300,414},{320,432},{345,408},{360,399},{380,378},{390,375},{400,384},{420,405},{430,411},{450,393},{460,390},{470,396},{490,402},{510,408},{520,411},{540,396},{560,387},{570,378},{590,381},{599,387}};
  static constexpr float crossLine[][2]={{0,350},{20,327},{40,345},{60,348},{70,354},{90,312},{110,342},{130,354},{140,363},{160,354},{190,327},{220,333},{240,330},{270,339},{290,327},{320,350},{360,327},{380,309},{390,300},{440,314},{460,300},{500,330},{520,342},{540,336},{570,315},{599,312}};
  right=curve(edge,f);sill=curve(baseLine,f);crosspiece=curve(crossLine,f);
  base=sill-388;
  // Establish separate parallax for the window, the awning and the street corner.
  static constexpr float awning[][2]={{0,134},{10,105},{20,105},{30,122},{40,124},{50,121},{60,123},{70,133},{80,121},{90,121},{100,118},{110,131},{120,128},{130,135},{140,140},{150,132},{160,134},{180,131},{190,120},{210,119},{220,131},{240,121},{250,119},{270,126},{286,137},{300,147},{320,161},{350,142},{380,136},{390,135},{400,141},{430,154},{450,144},{470,141},{500,135},{520,141},{540,136},{550,141},{570,122},{580,130},{599,132}};
  static constexpr float iron[][2]={{0,290},{15,207},{30,147},{50,91},{68,75},{80,79},{100,124},{130,164},{140,160},{150,164},{170,151},{181,164},{195,201},{222,310},{245,356},{266,341},{300,398},{320,455},{380,376},{410,460},{444,398},{518,341},{560,254},{599,291}};
  static constexpr float window[][2]={{0,55},{19,-24},{50,-119},{73,-132},{92,-112},{122,-62},{145,-60},{181,-65},{211,-13},{233,-2},{255,-12},{272,3},{290,40},{308,111},{321,128},{340,114},{360,86},{380,61},{390,77},{400,108},{420,151},{430,145},{450,73},{470,24},{495,10},{517,-11},{535,-42},{560,-96},{583,-49},{599,-33}};
  static constexpr float lineSlope[][2]={{0,.075f},{20,.096f},{40,.15f},{61,.217f},{70,.19f},{90,.13f},{118,.104f},{168,.11f},{220,.065f},{270,.066f},{320,.029f},{461,.032f},{520,.061f},{570,.044f},{599,.034f}};
  red=curve(awning,f);
  pole=curve(iron,f);drift=curve(window,f);theta=curve(lineSlope,f);
  tilt=.047f+.021f*smooth(940,804,right);
  balcony=1+.13f*smooth(200,300,f);
  const Carriage&c=a.carriage;
  float t=c.weight;
  if(t<=0)return;
  // Slow parallax of the far front compared to the nearer horizontal
  // woodwork. The awning shifts through more of the turn than the sill.
  static constexpr float awningOffset[][2]={
   {170,-259},{183,-259},{198,-261},{220,-273},{245,-272},{252,-273},
   {263,-268},{278,-268},{293,-263},{322,-273},{348,-267},{365,-247},
   {380,-242},{401,-244},{420,-262},{454,-249},{466,-257},{479,-263}};
  static constexpr float railOffset[][2]={
   {170,-49},{189,-47},{222,-62},{238,-56},{264,-49},{278,-61},
   {289,-65},{373,-62},{390,-69},{465,-84},{479,-78}};
  static constexpr float upright[][2]={
   {170,.022f},{190,.028f},{221,.052f},{269,.052f},{315,.042f},
   {368,.044f},{381,.038f},{414,.043f},{446,.039f},{479,.042f}};
  jitter=t*c.shake;
  float axis=385+c.rise;
  sill=mix(sill,axis+.54f,t);
  base=sill-388;
  crosspiece=mix(crosspiece,axis+curve(railOffset,f)+c.roll*603,t);
  red=mix(red,axis+curve(awningOffset,f),t);
  right=mix(right,939.9f+c.pan+c.shake,t);
  tilt=mix(tilt,curve(upright,f),t);
  slope=mix(.141f+.042f*smooth(907,809,right),.139f-c.roll,t);
  pole+=jitter;drift+=jitter;
  theta+=t*c.roll;
  drift+=t*.51f*c.swing*(drift-108);
 }
};
// Stone bays, iron balcony, cafe and street share the measured camera pan.
// At this distance an analytic intersection is sufficient for the flat facade.
inline V facade(float x,float y,const Frame& c){
 float dx=x-c.drift, Y=y-c.red-c.theta*x;
 float slope=c.theta*.54f+.062f;
 float X=dx*(1+.0018f*dx*smooth(236,56,c.pole))-.022f*Y;
 float bay=(X+73)/143;
 int lot=int(floorf(bay));
 float n=randCell(31,lot),u=fract(bay)*143;
 float sideX=x-c.pole-.034f*(y-33);
 if(Y< -14.f){
  float h=Y+103-(slope-.014f)*x;
  float arch=Y+76-.05f*x;
  V stone=V(164,159,135)+V(10,9,7)*n+V::all(noise(X*.027f,y*.037f,9u)*9);
  V wall=stone;
  if(arch<7){
   V sky=V(179,201,200)+V(12,16,19)*noise(X*.014f,y*.021f,37u);
   wall=mix(stone,sky,.68f);
   if(u<3||u>109)wall=V(143,168,176)+V::all(29*noise(X*.029f,y*.013f,23u));
   if(u>7&&u<101&&fmodf(u-7,43)<4)wall*=.71f;
   if(u<6||fabsf(u-92)<4)wall*=.70f;
   if(h>11)wall=mix(wall,V(123,122,108),.65f);
   if(h>15&&h<20)wall=V(107,98,80);
   if(h>24)wall*=.84f;
   if(h>30)wall*=.97f+.29f*noise(X*.034f,.016f*y,20u);
  }else{
   float surround=arch-8+5*sq((u-71)*.014f);
   if(surround<3)wall=V(79,71,60);
   else if(surround<9)wall=V(132,119,101);
   else{
    bool opening=u>19&&u<123;
    wall=opening?V(165,186,185):V(120,108,86);
    if(u<11||u>136)wall*=.6f;
    if(u>51&&u<95)wall=V(164,139,113)+V(21,23,21)*bell((arch-38)/14);
    if(u>48&&u<55)wall=V(105,84,69);
    if(u>97&&u<112&&arch>25)wall=V(67,91,103);
    if(fmodf(u,43)<3)wall*=.67f;
    wall+=V::all(22*noise(X*.033f,.019f*y,29u));
   }
  }
  if(h>-22&&h<17){
   float period=fract((X+28)/48.f);
   bool pole=period<.106f||fabsf(fmodf(u+86,137)-32)<5;
   bool bright=period>.21f&&period<.58f;
   if(pole||(h< -13&&h> -18)||(h>-4&&h<3)||h>9)wall=V(61,85,98)+V::all(26*noise(.026f*X,.06f*y,9u));
   if(h>6&&h<11)wall=V(112,127,133);
   if(h>-13&&h<0&&!bright)wall*=.78f;
  }
  if(sideX> -25&&sideX<33){
   if(Y<-41&&Y> -150&&fabsf(sideX)<18)wall=V(108,124,122);
   if(Y> -125&&Y< -37&&fabsf(sideX+1)<7)wall=V(7,18,31);
   if(Y> -66&&Y< -13)wall=V(29,48,56)*(.76f+.42f*noise(sideX*.04f,Y*.04f,3u));
   if(Y> -37&&Y< -34)wall=V(86,89,74);
  }
  if(sideX>33){
   wall=mix(wall,V(153,174,171),.33f);
   if(Y> -54)wall=V(108,130,139)+V::all(37*n);
  }
  float block=noise(.039f*X,.047f*Y,9u);
  float cut=fract(.056f*X+.008f*Y+block*.021f);
  float aged=gate(-81,-27,21,Y);
  wall+=V(35,31,27)*block*aged;
  wall+=V(26,29,31)*noise(X*.129f,Y*.084f,72u);
  wall-=V(47,41,33)*gate(.06f,.31f,.021f,cut)*aged;
  wall=mix(wall,V(133,152,157)+V(28,30,31)*block,.27f*gate(-97,-27,36,Y));
  if(arch>4&&arch<63){
   wall-=V(41,33,24)*bell((u-83+.08f*Y)/7)*bell((arch-29)/19);
   wall+=V(46,32,18)*bell((u-72+.11f*Y)/17)*bell((arch-23)/11);
   wall+=V(18,22,25)*bell((arch-38)/5);
  }
  return wall;
 }
 // The striped valance wraps around the corner and casts a blue-grey shadow.
 if(Y<56&&sideX<38){
  float k=noise(X*.022f,Y*.144f,15u);
  V red=V(145,102,112)+V(17,22,20)*k;
  red+=V(11,19,24)*smooth(16,-6,Y)-V(39,27,17)*smooth(4,16,Y);
  if(Y< -9&&fmodf(fabsf(X),41)<29)red*=.95f;
  V blue=V(54,78,90)+V(29,31,35)*noise(X*.019f,Y*.041f,18u);
  if(Y>14&&Y<24)blue=V(50,61,74);
  if(Y>29&&Y<43)blue+=V(49,57,57)*sat(noise(X*.109f,Y*.088f,1u)+.48f);
  if(Y>48)blue*=.65f+.31f*noise(X*.1f,Y*.07f,3u);
  V canvas=mix(red,blue,smooth(10,17,Y));
  float catchX=x-c.pole+69-.71f*Y;
  canvas+=V(35,47,48)*bell(catchX/16)*gate(-11,11,23,Y);
  canvas+=V(16,14,13)*noise(X*.066f,Y*.041f,118u);
  canvas+=V(23,17,13)*bell((Y+8)/3.11f);
  canvas-=V(20,19,17)*bell((Y-14)/2.37f);
  canvas+=V(37,33,31)*gate(27,42,3,Y)*gate(.1f,.42f,.082f,fract(X*.087f+.13f*Y));
  return canvas;
 }
 float level=y-(c.red+129)+x*.028f;
 V alley=V(12,13,16)+V(14,12,9)*noise(X*.047f,Y*.04f,29u);
 if(sideX<40){
  if(u>134||u<15)alley=V(35,40,39)+V::all(29*noise(X*.073f,Y*.044f,9u));
  if(u>55&&u<69)alley+=V(33,22,14)*noise(.22f*X,Y*.031f,0u);
  alley+=V(124,59,9)*(g(u,Y,102,83,8,9)+.66f*g(u,Y,121,93,7,7));
  alley+=V(55,74,88)*sat(.41f+noise(X*.021f,Y*.017f,1u))*smooth(53,100,u);
  if(level> -9)alley=V(100,90,77)+V(36,35,27)*noise(.039f*X,.037f*Y,1u);
  if(level>5)alley=V(40,57,68)+V(25,34,39)*noise(X*.081f,Y*.05f,28u);
  if(level>58)alley=V(110,144,158)+V(21,23,25)*noise(.031f*X,.06f*Y,29u);
  if(level>93)alley+=V::all(25*noise(.027f*X,.03f*Y,4u));
  // Cool door jamb and a second deep reveal at the edge of the terrace.
  float post=dx+24-.124f*(Y-118);
  if(fabsf(post)<16&&level<2)alley=V(123,153,166)+V::all(24*noise(.03f*post,.034f*Y,12u));
  if(fabsf(post+20)<7&&level<1)alley=V(66,76,72);
  if(fabsf(post-23)<9&&level<1)alley=V(3,8,10);
 }else{
  alley=V(112,140,150)+V(33,36,36)*noise(X*.03f,Y*.02f,13u);
  if(Y<42)alley=V(97,115,131);
  if(Y<54&&Y>22)alley=V(67,42,47);
 }
 return alley;
}
// Lit solids for the cafe terrace and passing crowds. Superellipses let a
// rigid object have broad planar surfaces while keeping a round shoulder.
struct StreetScene{
 Canvas& c;
 Frame v;
 StreetScene(Canvas& c,Frame frame):c(c),v(frame){}
 void solid(V p,V r,V pigment,float lean=0,float skew=0,float square=0,float luster=0){
  float w=r.x+fabsf(lean)+1,h=r.y+fabsf(skew)+1;
  if(p.x+w<0||p.x-w>=c.w||p.y+h<0||p.y-h>=c.h)return;
  int left=max(0,int(p.x-w)),right=min(c.w-1,int(p.x+w)),top=max(0,int(p.y-h)),bottom=min(c.h-1,int(p.y+h));
  for(int y=top;y<=bottom;y++)for(int x=left;x<=right;x++){
   float b=(y-p.y)/r.y,a=(x-p.x-b*lean)/r.x;
   b-=skew*a/r.y;
   float a2=a*a,b2=b*b;
   float d=1-a2-b2+square*a2*b2;
   if(d<=0||a2>=1||b2>=1)continue;
   int i=y*c.w+x;
   float q=sqrtf(d),z=p.z+q*r.z;
   if(z<c.zz[i])continue;
   c.zz[i]=z;
   V n=unit({a*(1-square*b2),b*(1-square*a2),q});
   float light=sat(dot(n,V(-.55f,-.79f,.24f)));
   float gleam=sat(dot(n,V(-.14f,-.83f,.53f)));
   c.rgb[i]=pigment*(.59f+.63f*light)+V(14,30,43)*(light*light)+V(153,204,244)*(luster*sq(sq(sq(gleam))));
  }
 }
 void limb(V a,V b,float ra,float rb,V base){
  float d=sqrtf(sq(a.x-b.x)+sq(a.y-b.y));
  int steps=max(2,int(d/(.31f*(ra+rb))));
  for(int i=0;i<=steps;i++){
   float t=float(i)/steps,w=mix(ra,rb,t);
   solid(mix(a,b,t),{w,w,w},base*(.9f+.1f*cosf(t*tau)));
  }
 }
 void terrace(){
  for(int i=-7;i<=12;i++){
   float j=randCell(31,i,1),k=randCell(52,i,11);
   float x=v.drift*1.025f+i*45.f+j*7;
   if(x>v.pole+31||x< -70)continue;
   V p(x,v.red+163+k*12-.015f*x,44+k*12);
   V bronze=V(32,50,58)+V::all(7*j);
   for(float d:{-1.f,1.f}){
    solid(p+V(12*d,16,-5),{2.2f,44,3},bronze,d*.86f);
    solid(p+V(13*d,39,4),{2.7f,27,4},V(44,61,70),2*d);
   }
   solid(p+V(0,-17,-1),{18,14,6},bronze,3,-2*k,.85f);
   solid(p+V(0,-24,4),{14,3,5},V(81,91,88),0,k*3,.8f);
   solid(p+V(0,12,0),{19,9,9},V(47,61,68),0,1,.78f);
   if(i%2==0){
    solid(p+V(25,-13,-18),{32,4,4},V(145,123,104),0,3,.66f);
    solid(p+V(25,23,-18),{6,35,2},V(22,32,40),2);
    solid(p+V(17,-24,-21),{4,9,3},V(179,188,190),.2f);
   }
  }
 }
};

// Rear of the silver hatchback. Body and greenhouse are lofted separately.
// The window receives streaks of the opposite frontage and the sky through
// the windscreen. The upright tail lamps and plate sit proud of the metal.
inline void motor(StreetScene& s){
 float f=s.v.f;
 if(f>290)return;
 static constexpr float trajectory[][2]={{0,421},{15,317},{30,224},{45,154},{55,118},{66,91},{76,80},{84,78},{92,88},{100,96},{110,110},{120,123},{130,130},{143,123},{152,118},{160,113},{170,103},{180,106},{190,125},{200,152},{210,198},{220,239},{241,273},{260,294},{280,402},{290,532}};
 static constexpr float roofline[][2]={{0,238},{16,202},{30,214},{45,213},{61,219},{78,212},{94,216},{110,234},{129,243},{150,234},{164,231},{180,229},{190,225},{210,224},{230,239},{250,229},{285,239}};
 float x=curve(trajectory,f),y=curve(roofline,f)+1;
 float d=smooth(87,155,f),k=1+.10f*d+.04f*smooth(156,210,f);
 float pitch=.018f+.055f*smooth(150,45,f);
 V p(x,y,270);
 auto part=[&](V q,V r,V paint,float lean=0,float skew=0,float square=.7f,float shine=.35f){
  q.y-=q.x*pitch;
  s.solid(p+q*k,r*k,paint,lean*k,skew*k,square,shine);
 };
 V dark(10,19,24);
 part({14,120,-8},{99,9,2},V(22,38,45),0,0,.35f,.02f);
 for(float side:{-1.f,1.f}){
  part({60*side,106,12},{12,22,18},dark);
  part({67*side,33,14},{9,7,7},V(136,159,163));
 }
 part({20,64,16},{86,59,21},V(148,171,173),-4,-1,.87f);
 part({31,22,14},{72,24,19},V(175,198,196),-4,-4,.57f,.22f);
 part({31,25,32},{75,36,12},V(176,198,198),-3,-7,.56f,.42f);
 auto&c=s.c;
 for(int j=max(0,int(y-9));j<min(c.h,int(y+137*k));j++)for(int i=max(0,int(x-83*k));i<min(c.w,int(x+85*k));i++){
  int ii=j*c.w+i;
  float X=(i-x)/k,H=(j-y)/k+X*pitch;
  float z=336+12*bell((H-68)/63)-.0021f*X*X;
  if(c.zz[ii]>z||H< -3||H>123)continue;
  float radius=50+22*smooth(-5,43,H)-9*smooth(97,122,H);
  float U=X-.096f*(51-H),E=fabsf(U)/radius;
  float h=H-2.4f*sq(E);
  if(E>=1||h<0||h>120)continue;
  V side(119,144,144),metal(150,173,173);
  V paint=mix(metal,side,smooth(.74f,1,E));
  paint+=V(39,42,39)*(bell((h-55)/8)+.5f*bell((h-13)/6));
  paint+=V(22,20,19)*smooth(19,59,U);
  paint-=V(63,62,57)*smooth(91,119,h);
  paint+=V(35,48,56)*(bell((E-.84f)/.062f)+.47f*bell((h-108)/5));
  paint+=V::all(4*noise(X*.14f,H*.09f,11u));
  float w=41+15*smooth(12,41,h),left=U+7;
  float v=(h-32)/19,u=left/w,u2=u*u,v2=v*v;
  if(u2+v2-.87f*u2*v2<=1&&u2<=1&&v2<=1){
   float sky=g(U,h,10,31,29,27);
   paint=V(18,51,61)+V(47,81,76)*sky;
   paint+=V(25,53,59)*g(U,h,21,29,6,25);
   paint-=V(29,55,47)*(g(U,h,-21,35,11,14)+g(U,h,34,35,9,21));
   paint+=V(43,68,77)*gate(-31,-21,10,U+.42f*h-4*f/30)*sky;
   paint+=V(28,37,42)*bell((h-15+.04f*U)/3);
   if(h>43+U*.04f&&h<47+U*.04f)paint*=.65f;
  }
  if(h>51&&fabsf(U+5)<51&&h<115){
   float j=U+.08f*h+7;
   paint+=V(19,19,18)*bell((h-69)/5);
   if(fabsf(j)<30&&h>74&&h<91){
    paint=V(137,154,148);
    if(h>76&&h<88){
     paint=V(172,184,179);
     if(fract((j+4)*.18f)<.45f)paint*=.62f;
     if(j< -24)paint=V(81,119,137);
    }
   }
   if(h>102&&h<105&&fabsf(j)<43)paint*=.71f;
  }
  c.rgb[ii]=paint;c.zz[ii]=z;
 }
 part({2,11,78},{15,3,4},V(211,76,50),0,0,.92f,.16f);
 part({-5,62,85},{7,6,3},V(109,132,135),0,0,.2f,.64f);
 part({-6,62,88},{3,4,2},V(185,206,204));
 part({61,86,85},{14,17,5},V(124,129,114),2,0,.88f,.15f);
 part({62,85,92},{10,11,7},V(210,51,33),-1,0,.27f,.03f);
 part({64,84,100},{6,4,2},V(242,62,27),0,0,.3f);
 part({-61,76,86},{5,16,6},V(158,93,86),-1,0,.31f,.1f);
 part({-61,72,95},{4,6,3},V(192,135,128));
}
// The pedestrians have different heights, gait, clothing, poses and props.
enum class Coat{overcoat,pack,sports,leather,scarf,hood,bike,vanish};
inline void patron(StreetScene& s,V where,float k,Coat cut,float phase,int direction,V base,bool back=false){
 if(where.x+110*k<0||where.x-110*k>391)return;
 const float f=s.v.f;
 float angle=f*.182f+phase;
 float sway=k*1.85f*sinf(angle)*direction;
 float stride=sinf(angle),bounce=1.76f*cosf(2*angle);
 where+=V(sway+s.v.jitter,k*bounce,0);
 auto part=[&](V p,V radius,V pigment,float lean=0,float skew=0,float square=0,float gloss=0){
  p.x*=direction;
  s.solid(where+p*k,radius*k,pigment,lean*direction*k,skew*direction*k,square,gloss);
 };
 auto limb=[&](V a,V b,float r,float w,V color){
  a.x*=direction;b.x*=direction;
  s.limb(where+a*k,where+b*k,r*k,w*k,color);
 };
 V navy(16,25,33),skin(169,123,105),slacks(31,47,58);
 bool yellow=cut==Coat::sports;
 bool gloves=cut==Coat::bike,leather=cut==Coat::leather,pack=cut==Coat::pack;
 bool blonde=cut==Coat::hood||cut==Coat::scarf;
 float lean=yellow?3:gloves?18:8;
 for(float d:{-1.f,1.f}){
  float w=.5f+.5f*d*stride;
  V hip{-lean+8*d,111,2+d*7},knee{-lean+14*d+16*stride*d,162+7*w,d*8},foot{-lean+11*d+37*d*stride,213-15*sq(w),9*d};
  limb(hip,knee,11,10,slacks);limb(knee,foot,10,8,slacks*.85f);
  part(foot+V(6,2,d*2),{13,6,7},navy);
 }
 part({-lean,101,6},{31,33,21},leather?navy:base*.8f,1,0,.58f);
 part({-lean*.67f,69,12},{31,54,26},base,-lean*.55f,0,.69f,leather?.25f:.04f);
 part({-lean*.3f,39,13},{33,20,25},base,-3,1,.42f,leather?.25f:0);
 part({-lean*.25f,21,16},{14,16,15},blonde?base:navy);
 for(float d:{-1.f,1.f}){
  V shoulder{d*13-4,39,d*12+12},elbow{13*d-9-stride*13,74+d*2,d*19+9},hand{12*d+12-stride*25,92+21*stride,d*23+13};
  if(gloves){elbow={d*14-21,67,d*28+15};hand={d*19+26,91+5*d,d*27+29};}
  if(yellow){elbow.y+=3;hand={d*23+14,96-9*stride,d*14+16};}
  if(leather){elbow.x+=6;hand.x+=3;hand.y+=18;}
  limb(shoulder,elbow,13,11,base*.91f);
  limb(elbow,hand,10,7,base*.77f);
  part(shoulder,{12,11,12},base,0,0,.25f,leather?.28f:gloves?.18f:0);
  part(hand,{8,10,8},gloves?V(72,92,93):yellow?V(22,42,47):navy,2);
  if(gloves)limb(elbow+V(3,-4,8),hand+V(0,0,5),4,3,V(99,145,162));
 }
 part({1,1,17},{15,20,15},back?V(63,47,37):skin,1);
 if(!back){
  part({4,6,24},{13,19,11},V(197,156,146),-5);
  part({15,6,28},{5,4,6},V(167,130,122));
  part({-15,4,32},{4,7,5},V(167,126,112));
  part({6,-3,27},{9,3,2},navy,.4f);
 }
 V hair=blonde?V(172,153,124):yellow?V(107,90,91):gloves?V(102,107,110):V(19,19,23);
 if(leather)hair=V(4,5,9);
 part({-3,-9,back?26.f:13.f},{17,leather?18.f:14.f,20},hair,1,1,.27f);
 if(back)part({-1,3,24},{18,16,24},hair);
 if(cut==Coat::overcoat){
  part({2,-16,31},{21,6,14},V(33,40,43),0,-4);
  part({19,119,16},{15,19,11},V(141,155,154),1,2,.84f);
 }
 if(blonde){
  part({-7,-12,37},{18,10,11},V(220,213,188),2,-5,.63f);
  part({-12,14,31},{11,32,10},V(105,87,58),-4,0,.63f);
  part({-27,31,33},{10,26,10},V(122,100,71),-11,0,.56f);
  if(cut==Coat::scarf)part({2,48,36},{13,30,7},V(164,160,149),-4,0,.7f);
 }
 if(pack||leather){
  if(pack){
   part({-1,-11,47},{22,6,14},V(94,101,110),0,-2);
   part({-2,23,42},{31,7,9},V(88,95,94),3,-2);
   part({8,59,46},{22,29,12},V(62,83,97),-1,-6,.77f,.2f);
   part({12,73,57},{15,9,9},V(51,75,86),1,0,.78f);
  }
  if(leather){
   // Straps cross the wrinkled back of the leather coat. Sleeve panels
   // move with the elbows and turn from blue sky light to black creases.
   part({4,-4,39},{17,17,9},V(4,6,8),3,1,.53f);
   part({1,-22,31},{13,8,8},V(11,14,22),2,-3,.58f);
   part({-2,21,41},{17,8,3},V(37,38,37),4,1,.5f);
   part({17,39,38},{15,11,7},V(39,57,65),5,9,.78f,.23f);
   limb({23,45,47},{22-stride*12,79,42},12,10,V(10,18,24));
   limb({22-stride*12,79,42},{37-stride*23,112,45},11,7,V(17,22,31));
   for(int i=0;i<6;i++){
    float elbow=22-stride*(7+i*2);
    part({elbow,52+8.f*i,58},{11,3.5f,5},V(21,35,44),1,-4,.72f,.1f);
   }
   part({23,48,56},{3,16,5},V(51,65,72),-3,0,.4f,.1f);
   part({-18,82,43},{28,21,9},V(31,57,72),-6,-2,.67f,.31f);
   limb({-21,96,73},{17,25,57},4,3,V(48,78,93));
   limb({-5,83,62},{-31,64,53},3,2,V(68,92,114));
   limb({-27,83,52},{-18,104,48},4,4,V(72,99,107));
   part({20,7,33},{3.5f,4,5},V(161,107,45));
  }else limb({-12,86,61},{16,38,58},5,5,V(31,41,44));
 }
}

inline void passing(StreetScene& s){
 Frame v=s.v;
 float f=v.f;
 if(f<100){
  static constexpr float first[][2]={{0,133},{8,83},{16,27},{28,-52},{40,-117},{65,-280}};
  static constexpr float second[][2]={{0,264},{16,190},{30,117},{45,45},{60,-4},{78,-53},{100,-216}};
  patron(s,{curve(first,f),193+v.base,386},1.11f,Coat::overcoat,.7f,-1,V(11,16,22));
  patron(s,{curve(second,f),200+.79f*v.base,468},1.56f,Coat::pack,1.3f,-1,V(46,55,63),true);
 }
 static constexpr float lamp[][2]={{0,445},{60,226},{95,168},{110,141},{120,133},{132,130},{140,102},{150,84},{160,65},{170,43},{180,17},{190,8},{200,12},{211,16},{220,8},{230,-7},{240,-35},{258,-97},{280,-63},{300,-22},{310,-14},{322,-24},{346,-77},{376,-88},{406,-22},{422,-32},{459,-136}};
 static constexpr float far[][2]={{0,410},{50,237},{80,178},{115,87},{130,29},{145,16},{166,-15},{180,-48},{222,-121}};
 static constexpr float walker[][2]={{0,-277},{120,-157},{156,-93},{181,20},{199,77},{220,139},{235,179},{260,187},{287,245},{320,389}};
 if(f<441){
  float x=curve(lamp,f);
  float y=201+.62f*v.base+6*sinf(f*.036f+.7f);
  float near=smooth(157,187,f)*smooth(248,218,f);
  float scale=.89f-.17f*near;
  float z=129+76*near;
  patron(s,{x,y+7*near,z},scale,Coat::sports,.12f,-1,V(188,234,31));
 }
 if(f<218)patron(s,{curve(far,f),186+.67f*v.base,142},.94f,Coat::vanish,.37f,-1,V(11,29,42),true);
 if(f>124&&f<319)patron(s,{curve(walker,f),183+.84f*v.base,182},.96f,Coat::vanish,3.22f,1,V(17,33,46),true);
 motor(s);
 if(f>224&&f<358){
  static constexpr float path[][2]={{224,-279},{241,-155},{255,-46},{266,23},{280,102},{293,195},{307,280},{342,535}};
  static constexpr float blonde[][2]={{225,-205},{250,-131},{264,-51},{279,14},{291,83},{303,222},{317,338},{333,389},{358,520}};
  patron(s,{curve(blonde,f),204+.75f*v.base,392},1.06f,Coat::scarf,.02f,1,V(76,92,99));
  patron(s,{curve(path,f)+4,124+.82f*v.base,467},1.93f,Coat::leather,1.51f,1,V(18,33,48),true);
 }
 if(f>=348&&f<432){
  // The pale head and dark shoulders cross the left pane as the man
  // looks down. The rear window of the passing car obscures the legs.
  static constexpr float passing[][2]={{348,-236},{370,-64},{378,-11},{385,32},{391,84},{399,154},{412,258},{432,423}};
  float x=curve(passing,f);
  float y=224.f+.59f*v.base+2.3f*sinf(.17f*f);
  patron(s,{x,y,218},1.18f,Coat::hood,.79f,1,V(47,65,74),true);
 }
 if(f>398){
  static constexpr float bike[][2]={{398,668},{445,337},{468,208},{486,82},{501,26},{515,-22},{540,-138},{580,-320}};
  static constexpr float blonde[][2]={{398,-450},{502,-151},{517,-73},{537,12},{553,66},{565,111},{580,189},{599,340}};
  static constexpr float man[][2]={{398,780},{515,388},{540,232},{555,189},{570,123},{580,59},{586,5},{599,-136}};
  patron(s,{curve(bike,f),179+v.base*.7f,354},1.25f,Coat::bike,2.6f,-1,V(17,30,41));
  patron(s,{curve(man,f),139+.67f*v.base,372},1.57f,Coat::overcoat,4.2f,-1,V(19,34,47));
  patron(s,{curve(blonde,f),175+.84f*v.base,451},1.49f,Coat::hood,4.86f,1,V(48,43,43),true);
 }
}
inline void parasol(StreetScene& s){
 float f=s.v.f;
 if(f<395)return;
 static constexpr float path[][2]={{395,529},{425,369},{440,256},{460,124},{481,42},{500,8},{518,-14},{540,-45},{555,-89},{566,-110},{582,-73},{599,-42}};
 float x=curve(path,f)-14+s.v.jitter,y=s.v.red-54;
 auto&c=s.c;
 for(int j=0;j<168;j++)for(int i=max(0,int(x));i<c.w;i++){
  float X=i-x;
  float u=sat(X/324);
  float top=y-32-.155f*X+17*bell(X/26);
  float bottom=y+33+18*sinf(u*2.16f)-21*bell(X/45);
  float t=(j-top)/(bottom-top);
  if(t<0||t>1)continue;
  float radial=fract(3.7f*u-.15f*t);
  V canvas=V(196,227,232)+V::all(17*noise(.017f*X,.03f*j,3u));
  canvas+=V(19,18,10)*(1-t)-V(11,9,7)*bell((radial-.24f)/.08f);
  canvas-=V(106,88,74)*g(X,j,129,y-2,9,7);
  canvas-=V(64,53,44)*g(X,j,44,y-9,17,8);
  float trim=.79f-.12f*bell((X-57)/38);
  if(t>trim)canvas=t<trim+.06f?V(65,46,48):V(43,14,25)+V(19,12,13)*noise(X*.028f,j*.034f,3u);
  if(X<22)canvas=mix(canvas,V(150,166,173),.58f);
  c.rgb[j*c.w+i]=canvas;
 }
}
// The near jamb has three separate beads, a weathered bronze insert,
// black-blue recessed paint, clear sky in the upper pane and a lower return.
inline V trim(float x,float y,const Frame& v,V under){
 float X=x-v.right+v.tilt*(y-165);
 float Y=y-v.crosspiece-.128f*(x-944);
 float grain=noise(X*.066f,(y-v.base)*.057f,318u)+.43f*noise(X*.27f,(y-v.base)*.139f,79u);
 float sill=y-v.sill+v.slope*x;
 V c=under;
 if(sill>-19){
  float n=noise((x-v.right)*.023f,sill*.093f,3u);
  c=V(13,10,9)+V(10,9,8)*n;
  if(sill<0)c=V(167,190,192)+V::all(11*n);
  if(sill>-9&&sill<0)c=V(205,223,222);
  if(sill>2&&sill<11)c=V(13,9,7);
  if(sill>12&&sill<19)c=V(31,36,41)+V::all(8*n);
  if(sill>27&&sill<37)c=V(128,82,57)+V(31,24,18)*n;
  if(sill>34&&sill<42)c*=.56f;
  if(sill>64&&sill<74)c=V(29,17,12);
  if(sill>81&&sill<84)c=V(37,26,21);
  c*=1-.63f*smooth(279,710,x);
 }
 if(X> -255){
  float a=smooth(-261,-215,X);
  V wood=V(6,9,11)+V(8,13,17)*(.51f+.48f*noise(X*.086f,y*.006f,4u));
  wood+=V(5,11,18)*(bell((X+46)/9)+bell((X+77)/16));
  wood+=V(9,9,8)*(bell((X+13)/2)+bell((X+42)/4));
  wood*=1-.54f*bell((X+22)/3)-.46f*bell((X+101)/14);
  wood-=V(4,8,9)*g(X,y,-53,39,7,11);
  if(X< -113)wood=V(10,8,7)+V(8,7,6)*noise(X*.061f,y*.011f,3u)+V(13,6,2)*bell((X+149)/5);
  if(X< -162){
   wood=V(11,10,9)+V(8,11,12)*noise(X*.034f,y*.007f,31u);
   if(sill< -8)wood+=V(4,13,25)*(bell((X+176)/10)+bell((X+227)/12));else wood*=.79f;
   if(sill> -10&&sill<6)wood+=V(42,36,34);
  }
  // In the left reveal the wall gives way to another pane. Oblique rays
  // see the lit terrace and faint reflections of the blue inner frame.
  float opening=smooth(-126,-163,X);
  float pane=smooth(246,294,v.pole)*smooth(112,188,y)*smooth(20,-32,sill);
  float reflectedX=X-21-.073f*y;
  float reflectedY=y-v.base+.167f*x;
  float brass=gate(-166,-155,6,X);
  if(X< -118){
   V gloom=V(16,20,25)+V(11,16,22)*grain;
   gloom+=V(73,87,106)*g(reflectedX,reflectedY,-281,379,64,51);
   gloom+=V(14,19,25)*bell((reflectedY-377-.17f*reflectedX)/12);
   gloom+=V(16,26,38)*bell((reflectedX+217)/8);
   gloom-=V(21,17,14)*bell((reflectedX+247-.14f*(reflectedY-370))/5);
   gloom+=V(42,46,48)*g(reflectedX,reflectedY,-247,393,16,7);
   wood=mix(wood,gloom,sat(opening*pane));
   if(sill>-9){
    float ridge=gate(17,19,3,sill)+.7f*bell((sill-29)/3.7f);
    V timber=V(17,10,8)+V(4,1,1)*grain;
    timber+=V(11,7,6)*sat(ridge)+V(9,7,3)*bell((sill-57)/17);
    timber+=V(21,10,3)*bell((sill-49)/6)*gate(-294,-161,29,X);
    wood=mix(wood,timber,smooth(-8,13,sill)*opening);
   }
  }
  wood+=V(16,9,6)*brass;
  wood+=V(9,17,27)*bell((X+56)/3.3f);
  wood-=V(5,8,12)*g(X,y-v.base,-57,57,7,6);
  wood+=V(5,8,11)*noise(X*.19f,y*.016f,848u);
  c=mix(c,wood,a);
 }
 if(X>0){
  float u=X/(1+.11f*smooth(391,583,v.f));
  c=V(145,111,61)+V(38,30,28)*noise(u*.079f,y*.014f,1u);
  c+=V(56,52,45)*bell((u-5)/7)-V(59,56,47)*bell((u-16)/4);
  c+=V(44,48,41)*bell((u-31)/8)+V(49,52,67)*smooth(226,15,y);
  c-=V(123,101,52)*bell((u-43)/4);
  c+=V(27,23,18)*grain;
  c+=V(56,46,38)*g(u,y,31,v.base+21,11,9);
  c-=V(23,21,19)*gate(0,32,9,u)*gate(46,113,24,y);
  c+=V(29,26,23)*bell((u-7-.041f*(y-58))/4.5f);
  c-=V(47,41,37)*bell((u-27+.047f*(y-121))/2.8f)*gate(0,193,31,y);
  c+=V(17,19,22)*smooth(268,318,y);
  if(u>46){
   float A=u+.13f*v.drift;
   c=V(183,203,197)+V(24,26,26)*noise(.047f*A,.036f*y,3u);
   c+=V(17,13,12)*sinf(.05f*y+.015f*A);
   c-=V(59,44,27)*bell((fract(A/53)-.7f)/.09f)*smooth(238,151,y);
   c-=V(55,39,25)*bell((y-89+.1f*A)/18);
   c+=V(23,32,36)*g(u,y,88,217,51,22);
   c-=V(43,24,14)*g(u,y,86,260,44,26);
   c+=V(11,21,22)*g(u,y,85,274,54,16);
   float line=(y-219+.21f*(u-46))-(v.red-130);
   c+=V(11,19,22)*bell((line-7)/6);
   c-=V(41,35,31)*bell(line/4.1f);
   c-=V(74,55,42)*bell((A-88+.23f*y)/8)*gate(127,198,48,y);
   c+=V(21,21,13)*bell((y-152+.11f*A)/11);
   c+=V(7,13,16)*noise(A*.084f,y*.13f,95u);
   c-=V(87,82,74)*g(u,y,123,311,22,26);
   if(Y>91)c=V(119,161,182)+V(41,37,31)*noise(.026f*u,.02f*y,1u);
   if(Y>75){
    c*=1-.71f*bell((Y-96)/15);
    c*=1-.48f*bell((u-54-(Y-94)*1.03f)/8)*smooth(149,122,Y);
    c+=V(74,48,14)*g(u,Y,113,111,19,12);
    c+=V(33,32,20)*bell((Y-171-.14f*(u-49))/6);
   }
  }
  if(Y>36&&u<47)c*=.72f;
 }
 if(X> -52&&Y> -19&&Y<84){
  if(Y< -5&&X>0)c=V(190,174,137)+V(10,23,32)*smooth(8,29,X);
  if(Y>= -5&&X>-13)c=V(28,30,34)+V(39,47,54)*bell((Y-3)/5)-V(15,15,16)*bell((Y-13)/4);
  if(Y>=22&&X>-45)c=V(14,19,25)+V(18,27,35)*bell((Y-30)/7)+V(4,6,11)*bell((Y-49)/8);
  if(Y>=60&&X>-31)c=V(9,14,19)+V(21,30,39)*bell((Y-67)/7);
  if(X< -22)c*=.84f;
 }
 return c;
}
inline void blur(vector<V>&pix,int W,int H,int n){
 vector<V> b(W*H);
 for(int k=0;k<3;k++){
  for(int y=0;y<H;y++){
   V total;
   for(int x=-n;x<=n;x++)total+=pix[y*W+max(x,0)];
   for(int x=0;x<W;x++){
    b[y*W+x]=total/(2*n+1);
    total+=pix[y*W+min(W-1,x+n+1)]-pix[y*W+max(0,x-n)];
   }
  }
  for(int x=0;x<W;x++){
   V total;
   for(int y=-n;y<=n;y++)total+=b[max(y,0)*W+x];
   for(int y=0;y<H;y++){
    pix[y*W+x]=total/(2*n+1);
    total+=b[min(H-1,y+n+1)*W+x]-b[max(0,y-n)*W+x];
   }
  }
 }
}
inline void paint(Canvas&full,const Action& a){
 Frame v(a);
 Canvas c(960);c.reset();
 for(int y=0;y<c.h;y++)for(int x=0;x<c.w;x++)c.rgb[y*c.w+x]=facade(x,y,v);
 StreetScene s(c,v);
 parasol(s);s.terrace();passing(s);
 blur(c.rgb,c.w,c.h,4);
 for(int y=0;y<c.h;y++)for(int x=0;x<c.w;x++){
  int i=y*c.w+x;c.rgb[i]=trim(x,y,v,c.rgb[i]);
 }
 blur(c.rgb,c.w,c.h,2);
 for(int y=0;y<full.h;y++)for(int x=0;x<full.w;x++){
  float X=x/full.mag,Y=y/full.mag;
  int i=min(c.w-2,int(X)),j=min(c.h-2,int(Y)),idx=j*c.w+i;
  full.rgb[y*full.w+x]=mix(mix(c.rgb[idx],c.rgb[idx+1],sat(X-i)),mix(c.rgb[idx+c.w],c.rgb[idx+c.w+1],sat(X-i)),sat(Y-j));
 }
}
}
