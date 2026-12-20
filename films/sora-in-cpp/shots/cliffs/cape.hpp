#pragma once
#include "outcrops.hpp"
// The highway doubles back around the left shoulder of the distant ridge.
// A cut in the red clay is graded out from a single curve. All rails and
// fillets meet the same pavement. West of the curve it becomes pasture.
namespace Highway {
 inline V curve(float u){
  float bend=S(.83f,1.f,u);
  float x=-687.f+349.f*u-17.7f*bend;
  float y=573.f+9.1f*sinf(4.23f*u)-41.f*u+13.6f*bend;
  float z=71.17f-.033f*(x+641)-7.9f*bend+5.17f*S(-459,-537,x);
  return {x,y,z};
 }
 inline V shoulder(float u,float v){
  V p=curve(u)+V(0,v,0);
  float west=S(-417,-577,p.x);
  float hill=S(-536,-648,p.x);
  float cut=gate(p.x,-556,-391,43);
  float face=S(-3.9f,-16.8f,v);
  float brush=fb(p*.07f,4);
  float crest=spot(p,-556,587,111,87);
  float grade=(.72f+.36f*cut-.24f*west)*min(.0f,v+3.91f);
  float rise=max(0.f,v-5.1f)*(.24f+.39f*crest+.31f*hill);
  float summit=22.f*spot(p,-521,609,139,63);
  float swale=8.f*spot(p,-414,585,83,64);
  float wall=face*cut;
  p.z+=grade+rise+S(4.7f,37,v)*(summit-swale);
  p.z+=S(5.71f,16.3f,fabsf(v))*(2.43f*brush+1.63f*fb(p*.13f,3)+1.61f*wall*atan_step(12*brush));
  p.z-=51*(1-S(.096f,.41f,u)*S(1,.963f,u));
  p.z-=31*S(.63f,.992f,u)*S(2,27,v);
  p.z-=66*S(-522,-419,p.x)*S(548,598,p.y);
  p.z-=19.3f*S(-567,-481,p.x)*S(541,579,p.y);
  p.z-=17.7f*gate(p.x,-489,-382,51)*S(550,593,p.y);
  p.z-=8.1f*spot(p,-437,581,79,48);
  p.z-=21.6f*gate(p.x,-538,-489,63)*S(556,592,p.y);
  p.z-=11.3f*spot(p,-506,575,83,42)*S(7.7f,27.f,v);
  float bed=wall*S(0,.93f,cut)*S(-5,-19,v);
  float rain=fb(V(p.x*.21f,p.y*.14f,p.z*.081f),4);
  float fault=p.x+.67f*(p.z-60)+1.1f*rain;
  p.y+=bed*(3.91f*rain+2.54f*atan_step(11*rain)+1.71f*fb(p*.32f,3));
  p.z+=bed*(2.21f*rain+3.27f*atan_step(14*fb(p*.11f)));
  p.z-=7.16f*bed*bell((fault+468)/4.19f);
  p.z+=9*spot(p,-536,572,96,64)*S(7.1f,23,v);
  p.z-=9.7f*spot(p,-494,548,49,36)*S(-6.2f,-23,v);
  p.z-=81*S(84,114,v);
  if(p.x<-372&&v<-5.4f){
   float level,dist=clearance(p,level);
   float shoulder=S(37,11.6f,dist)*S(-5.4f,-11.7f,v);
   p.z=mix(p.z,min(p.z,level-.53f+max(.0f,dist-7.4f)*.21f),shoulder);
  }
  return p;
 }
 void landscape(Scene &s){
  s.grid(341,94,[](float u,float v,int,int){
   float d=mix(-51.f,118.f,v);
   V p=shoulder(u,d);
   float wash=fb(p*.084f,4),large=fb(p*.029f,4);
   float wall=gate(p.x,-556,-391,43)*S(-3.9f,-17,v*169-51);
   float clay=gate(p.x,-561,-486,67)*S(49,76,p.z)*S(573,521,p.y);
   float shadow=S(-621,-681,p.x)+S(-418,-369,p.x);
   V c=mix(V(130,97,47),V(181,140,55),S(-.35f,.36f,large+.31f*wash));
   c=mix(c,V(146,75,38)*(1+.19f*large+.23f*wash),.71f*clay);
   c=mix(c,V(121,68,41)*(1+.24f*large+.16f*wash),.89f*wall);
   c*=1+.14f*wash+.12f*large-.27f*sat(shadow);
   return Vertex{p,c,MOOR};
  });
  s.grid(191,7,[](float u,float v,int,int){
   float k=mix(.14f,.968f,u);
   float width=(v-.5f)*8.46f;
   V p=shoulder(k,width);
   p.z+=.54f-.11f*fabsf(width)/3.7f-2.41f*S(.936f,1,u);
   V c=mix(V(187,163,131),V(225,160,88),S(.32f,.49f,fabsf(v-.5f)));
   return Vertex{p,c,LANE};
  });
  V c{213,196,164};
  for(int i=0;i<68;i++){
   float a=.54f+i*.0058f;
   V p=shoulder(a,-3.94f),b=shoulder(a+.0058f,-3.94f);
   s.cylinder(p-up*.67f,p+up*1.21f,.113f,.131f,4,c,TRACK);
   s.cylinder(p+up*1.05f,b+up*1.05f,.14f,.112f,4,c,TRACK);
  }
  Dice g{77234};
  for(int i=0;i<548;i++){
   float u=g.range(.39f,.946f),v=g.range(5.6f,13.2f);
   V p=shoulder(u,v);
   float density=S(.41f,.09f,fb(p*.071f,3))*.68f+.23f;
   if(g.pick()>density)continue;
   float rad=g.range(.41f,1.36f);
   V color=mix(V(79,65,37),V(169,115,54),g.pick());
   crown(s,p-up*(rad*.44f),rad,rad*.91f,rad*.97f,color,g,5,FOREST);
  }
  // Low evergreen growth along the high shoulder. Larger crowns break up
  // the skyline behind the turn, with isolated tufts below the dry bank.
  for(int i=0;i<2130;++i){
   float u=g.range(.49f,.953f),v=g.range(-36,65);
   if(fabsf(v)<6.41f)continue;
   V p=shoulder(u,v);
   if(p.z<29)continue;
   float bare=spot(p,-491,530,28,37)+spot(p,-410,517,33,18);
   float lush=gate(p.x,-477,-381,44)*S(533,577,p.y);
   float mass=fb(p*.056f,4);
   float amount=.39f+.43f*lush+.62f*mass-.51f*bare;
   if(g.pick()>amount||u<.57f&&v>33)continue;
   float radius=g.range(1.39f,4.91f)*(.74f+.36f*lush);
   float height=radius*g.range(.67f,1.29f);
   V olive=mix(V(62,47,37),V(142,138,78),sat(.49f+.73f*mass+.23f*g.pick()));
   V tone=mix(olive,V(81,72,42),.31f*lush);
   if(g.pick()<.14f)tone=mix(tone,V(154,75,32),.63f);
   crown(s,p-up*(.46f*height),radius,radius*.84f,height,tone,g,6,FOREST);
  }
  for(int i=0;i<121;i++){
   float u=g.range(.611f,.94f),v=g.range(-21,-6);
   V p=shoulder(u,v);
   float r=g.range(.31f,1.3f);
   if(p.z<29)continue;
   V tone=mix(V(86,53,37),V(232,174,102),g.pick());
   crown(s,p-up*.43f,r,.83f*r,1.23f*r,tone,g,6,MOOR);
  }
  for(int i=0;i<6;i++){
   V p=shoulder(.793f+i*.0161f,-1.53f)+up*.63f;
   V tint=i%3?V(184,197,202):V(99,55,33);
   s.box(p,{2.1f,0,0},{0,.91f,0},{0,0,.53f},tint,TRACK);
   s.box(p+up*.61f,{1.46f,0,0},{0,.83f,0},{0,0,.31f},V(92,89,81),LANE);
   s.box(p+up*.97f,{1.33f,0,0},{0,.81f,0},{0,0,.067f},tint,TRACK);
  }
  // The distant fold above the turn has groves on the lee slopes and a
  // clearing on its low side. Crown groups expose a dark base between them.
  for(int j=0;j<1970;j++){
   V p{g.range(-667,-352),g.range(666,873),0};
   float edge=p.x+.73f*(p.y-739)+12.1f*fb(p*.036f,4);
   float line=S(-651,-587,edge);
   float depth=S(689,754,p.y);
   if(g.pick()>line*depth*(.87f+.43f*fb(p*.051f,3)))continue;
   p=gradedRange(p);
   float h=g.range(1.47f,5.74f);
   float r=g.range(.84f,2.04f)*h;
   V c=mix(V(44,36,29),V(79,73,54),g.pick());
   c*=g.range(.59f,.97f);
   crown(s,p-up*(h*.31f),r,r*.84f,h,c,g,7,FOREST);
  }
 }
}
namespace Bay {
 // The beach ends at a grey outcrop and a fan of pale rubble from higher
 // on the cliff. The rocks are tied to the sand contour beneath them.
 float beachLevel(V p){
  float d=beachDistance(p.x,p.y)+3*fb(xy(p)*.096f,3);
  float z=-.078f*d+max(0.f,-.018f*d)*fb(xy(p)*.077f,4);
  z+=8.6f*spot(p,-103,726,76,61)+5.6f*spot(p,-125,633,46,81);
  return z;
 }
 void debris(Scene& s){
  Dice g{647461};
  for(int j=0;j<891;j++){
   float x=g.range(-136,19),y=g.range(660,752);
   V p{x,y,.0f};
   if(x<-123||y<682)continue;
   float fan=gate(x,-114,-48,19)*gate(y,689,724,28);
   float pale=gate(x,-113,-62,21)*S(691,718,y);
   float fleck=S(-.21f,.46f,fb(x*.087f,y*.079f,3));
   if(g.pick()>.13f+.56f*fan+.38f*pale+.29f*fleck)continue;
   float r=g.range(.41f,2.21f)*(.71f+.76f*pale);
   p.z=beachLevel(p)-.48f*r;
   if(p.z<.63f)continue;
   float h=r*g.range(.71f,1.64f)*(1+.61f*spot(p,-70,711,31,18));
   V c=mix(V(158,134,111),V(241,211,171),sat(pale+.27f*fleck+.21f));
   c*=g.range(.79f,1.21f);
   V a{r,0,-.24f*r},b{0,r*.8f,.14f*r};
   plate(s,p,a,b,V(g.range(-.38f,.56f)*r,.17f*r,h),g.range(.48f,.94f),c,TALUS,g,5);
  }
  for(int j=0;j<79;j++){
   float x=g.range(-93,-55),y=g.range(659,696);
   float weight=spot({x,y,0},-75,676,21,26);
   float h=g.range(2.6f,7.1f)*(.36f+.91f*weight);
   float r=g.range(1.11f,3.71f);
   V toe{x,y,beachLevel({x,y,0})-2.16f};
   V rise{1.23f+.31f*h,-.31f*r,h};
   V tint=mix(V(149,146,136),V(213,193,166),g.pick());
   plate(s,toe,{r,0,0},{0,1.26f*r,0},rise,.49f,tint,TALUS,g,6);
  }
  for(int j=0;j<284;j++){
   V p{g.range(-126,-67),g.range(479,642),0};
   p.z=beachLevel(p);
   if(p.z<1.41f)continue;
   float r=g.range(.11f,.84f);
   crown(s,p-up*(r*.33f),r,r*.84f,r*.86f,V(98,89,81)*g.range(.31f,1.23f),g,5,TALUS);
  }
  // Sloping seam of harder rock exposed immediately below the road.
  for(int i=0;i<161;i++){
   float u=g.range(.45f,.646f);
   Rim r=rim(promontory,u);
   V p=mix(r.bottom,r.top,g.range(.22f,.64f));
   float radius=g.range(.83f,3.69f);
   V lift{-radius*1.84f,radius*.71f,radius*2.81f};
   V c=mix(V(62,65,61),V(129,125,111),g.pick());
   plate(s,p,{radius,0,0},{0,radius,0},lift,.43f,c,TALUS,g,5);
  }
 }
 void island(Scene& s){
  Dice g{748407};
  // A pair of partly joined pinnacles, smaller crags and drill-like
  // low reefs under the northern bluffs.
  for(int i=0;i<171;i++){
   float x=g.range(111,172),y=g.range(741,787);
   float gain=spot({x,y,0},135,769,32,41);
   float a=g.range(1.31f,4.89f);
   float h=7+24*gain+g.range(-4,9);
   V toe{x,y,-2.36f};
   V lift{-.23f*h,4.67f,h};
   V c=mix(V(156,113,72),V(245,188,99),S(5,19,h));
   if(gain<.043f)continue;
   plate(s,toe,{a,0,0},{0,a,0},lift,g.range(.34f,.97f),c,CAPE,g,6);
  }
  for(int j=0;j<59;j++){
   float v=g.pick();
   V p{119+39*v+g.range(-31,17),861+147*v+g.range(-43,51),-3.7f};
   float r=g.range(2.1f,11.1f);
   V c=mix(V(115,88,57),V(227,172,93),g.pick());
   plate(s,p,{r,0,-.17f*r},{0,r*.84f,.17f*r},V(-.43f*r,.12f*r,g.range(.71f,2.27f)*r),.33f,c,TALUS,g,6);
  }
 }
}
// A rounded spur between the road and the beach. Below its turf the grey
// shale breaks irregularly into the pile of fragments on the sand.
void exposedSpur(Scene &s){
 Dice g{473969};
 auto rock=[](float u,float v){
  float x=-157+51.5f*u;
  float y=589+154*v;
  V p{x,y,0};
  float cover=spot(p,-127,631,42,74);
  float head=spot(p,-127,684,32,71);
  float hill=spot(p,-139,710,46,79);
  float floor=Bay::beachLevel(p)-3.21f;
  float summit=29.2f+11.7f*head+4.91f*hill;
  float shoulder=gate(y,632,723,38)*S(-106,-124,x);
  float noise=fb(p*.097f,4);
  float ledge=x+.02f*(y-641)+2.1f*noise;
  float wave=gate(y,616,713,22)*gate(x,-164,-118,12);
  float height=max(floor,shoulder*summit-2.4f+1.3f*noise);
  float extent=gate(y,611,728,18)*gate(x,-147,-108,9);
  p.z=mix(floor,height,extent)+extent*(1.61f*fb(p*.167f,3)+1.53f*atan_step(19*noise));
  p.z-=9.8f*spot(p,-144,615,31,27);
  return p;
 };
 s.grid(138,216,[&](float u,float v,int,int){
  V p=rock(u,v);
  float dark=S(12,26,p.z);
  V c=mix(V(143,124,108),V(73,71,33),dark);
  c*=1+.27f*fb(p*.093f,4)+.19f*fb(p*.24f,3);
  return Vertex{p,c,p.z>23?FOREST:INLET};
 });
 for(int i=0;i<516;i++){
  V p=rock(g.pick(),g.pick());
  if(p.z<19||p.z>47)continue;
  float r=g.range(.48f,3.31f);
  crown(s,p-up*.39f,r,r*.83f,r*.69f,V(87,79,37)*g.range(.57f,1.16f),g,6,FOREST);
 }
 // Crown of pale stone below the pasture on the far side.
 for(int j=0;j<126;j++){
  V p{g.range(-123,-91),g.range(689,750),0};
  float slope=spot(p,-116,713,26.7f,41);
  p.z=9+4.71f*slope+fb(p*.116f,3)*4;
  float r=g.range(1.26f,3.1f);
  crown(s,p,r,r*.71f,r*.61f,V(221,180,134)*g.range(.74f,1.19f),g,6,TALUS);
 }
}
