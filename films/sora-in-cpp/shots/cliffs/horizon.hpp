#pragma once
#include "settlement.hpp"
// The inland gully, second headland and lighthouse access roads.
const vector<Rim> gorge={
 {-153,485,-170,492,31},{-119,534,-166,558,34},{-106,567,-139,595,35},
 {-124,611,-151,647,37},{-129,645,-142,667,46},{-121,677,-141,692,55},
 {-119,696,-137,708,61},{-117,718,-130,738,58},{-119,724,-127,755,57},
 {-122,741,-127,764,54},{-121,757,-126,778,56},{-116,763,-129,786,57},
 {-158,884,-124,844,78},{-226,836,-222,848,86},{-250,714,-219,701,55},
 {-210,615,-192,623,42},{-219,501,-198,507,36}
};
inline V ravine(float u,float v){
 Rim r=rim(gorge,u);
 V p=mix(r.bottom,r.top,v);
 float f=fb(p*.072f,4),g=fb(p*.24f,4);
 float factor=1-S(.85f,1,v);
 p+=norm(xy(p-V(-170,663,0)))*((4.07f*f+1.61f*g)*factor);
 p.z+=(2.41f*f+.67f*g)*factor;
 float hill=spot(p,-133,684,42,71);
 p.z+=hill*(4.36f+3.91f*fb(p*.042f,4));
 p.x+=gate(p.z,16,48,11)*hill*(5.93f+4.21f*fb(V(p.x*.11f,p.y*.109f,p.z*.076f),3));
 p.x+=6.1f*spot(p,-130,705,18,37)*S(12,8,p.z);
 p.z-=7.1f*spot(p,-132,692,17,34)*S(37,12,p.z);
 p.z-=12.2f*spot(p,-156,646,41,34);
 return p;
}
inline V hillside(float u,float v){
 V p=mix(rim(gorge,u).top,V(-172,710,54),v);
 p.z+=S(0,.18f,v)*(4.38f*fb(p*.024f,4)+1.91f*fb(p*.079f,3));
 p.z+=spot(p,-133,684,42,71)*(4.36f+3.91f*fb(p*.042f,4));
 p.z-=12.2f*spot(p,-156,646,41,34);
 return p;
}
const vector<Rim> islands={
 {88,789,117,790,26},{93,764,116,779,28},{120,757,127,776,35},
 {138,741,134,777,36.3f},{161,751,154,781,34.3f},{170,766,163,792,28},
 {173,784,162,803,29},{149,808,143,809,29},{119,816,117,792,24}
};
void backRanges(Scene& s){
 s.grid(545,95,[](float u,float v,int,int){
  V p=ravine(u,v);
  float f=fb(p*.075f,3),g=fb(p*.23f,3);
  float green=spot(p,-145,661,93,149);
  V c=mix(V(105,70,55),V(71,89,43),.19f+.38f*green);
  c*=1+.43f*f+.4f*g;
  c=mix(c,V(179,152,116)*(1+.35f*g),S(29,8,p.z)*.92f);
  return Vertex{p,c,GULLY};
 });
 s.grid(422,56,[](float u,float v,int,int){
  V p=hillside(u,v);
  V c=mix(V(65,72,34),V(125,162,63),spot(p,-155,697,51,91));
  c*=1+.41f*fb(p*.25f);
  return Vertex{p,c,GULLY};
 });
 s.grid(335,81,[](float u,float v,int,int){
  Rim r=rim(islands,u);
  V p=mix(r.bottom,r.top,v);
  float f=fb(p*.108f,4),g=fb(p*.207f,3);
  float fault=bell((p.x-134+.44f*(p.z-20)+1.1f*g)/3.71f);
  p+=norm(xy(p-V(131,781,0)))*(3.9f*f+1.31f*g-3.86f*fault);
  p.z+=2.6f*f+.92f*g;
  auto rugged=layeredRock(p,.47f,1.36f);
  float cut=bell((p.x+.33f*p.z-151.66f+1.49f*f)/3.72f);
  p.z+=S(1,.88f,v)*(1.74f*rugged.displacement+2.1f*atan_step(14*g));
  p+=norm(xy(p-V(132,781,0)))*(1.74f*rugged.displacement+2.71f*f-3.91f*cut)*S(1,.83f,v);
  V c=mix(V(110,59,31),V(235,177,94),S(-1.5f,9.f,p.z+5*f));
  c*=1+.14f*f+.23f*g-.23f*fault;
  return Vertex{p,c,CAPE};
 });
 s.grid(166,14,[](float u,float v,int,int){
  V p=mix(rim(islands,u).top,V(132,785,38),v);
  p.z+=4*fb(p*.17f);
  return Vertex{p,V(206,163,75),CAPE};
 });
 s.grid(247,8,[](float u,float v,int,int){
  float x=-216.f+79.f*u;
  float y=laneY(x)+(v-.5f)*16.4f*S(1,.946f,u);
  V p=gradedRange(V(x,y,0));p.z+=.71f-2.67f*S(.935f,1,u);
  return Vertex{p,V(212,193,169),TRACK};
 });
 Dice g{38666};
 for(int j=0;j<5800;j++){
  V p{g.range(-487,-168),g.range(533,761),0};
  p=gradedRange(p);p.z-=2.43f;
  if(p.x>-228&&p.y>714)continue;
  float level=0.f;
  if(clearance(p,level)<19||p.z>96)continue;
  float bare=spot(p,-240,555,43,23);
  float bare2=spot(p,-293,557,19,28);
  if(bare+.41f*bare2>.076f)continue;
  bool brush=spot(p,-253,579,111,74)>.13f;
  float h=g.range(2.5f,brush?5.36f:8.4f),r=g.range(.47f,1.08f)*h;
  V c=brush?V(103,79,48):V(54,49,44);
  if(brush){r*=1.33f;h*=.71f;}
  crown(s,p,r,.92f*r,h,c*g.range(.39f,1.34f),g,7,FOREST);
 }
 for(int j=0;j<730;j++){
  V p{g.range(-389,-174),g.range(488,608),0};
  p.z=backgroundSlope(p.x,p.y);
  float level=0.f;
  if(clearance(p,level)<11||hillsFar(p.x,p.y)>p.z+3)continue;
  float r=g.range(1.8f,4.3f);
  crown(s,p,r,.71f*r,.33f*r,V(91,93,62)*g.range(.57f,1.21f),g,6);
 }
 // Windswept crowns break the edge above the sand. Each cluster is
 // rooted on the same surface that casts the shadow beneath it.
 for(int j=0;j<3840;j++){
  float u=g.range(.091f,.747f);
  float v=g.pick();
  V p=g.pick()<.73f?hillside(u,v*.94f):ravine(u,.36f+.64f*v);
  float density=spot(p,-142,655,77,92)+.49f*spot(p,-189,720,117,85);
  if(g.pick()>.25f+.73f*density+.44f*fb(p*.061f)||p.x>-131&&p.y>685)continue;
  float level=0;
  if(clearance(p,level)<7.8f||p.z<21.f)continue;
  float h=g.range(.71f,2.26f);
  float freq=fb(p*.042f,3);
  V c=mix(V(75,61,34),V(98,123,53),S(-.26f,.37f,freq));
  crown(s,p-up*(.26f*h),h*1.31f,h*1.12f,h,c*g.range(.41f,1.41f),g,6,FOREST);
 }
 for(int j=0;j<3250;j++){
  V p{g.range(-350,-176),g.range(536,611),0};
  float level=0;
  if(clearance(p,level)<22)continue;
  float f=fb(p*.089f,4);
  float bare=spot(p,-241,553,31,29);
  if(g.pick()>.71f+.73f*f-.81f*bare)continue;
  p.z=farSlope(p);
  float h=g.range(.93f,3.36f)*(1-.64f*bare),r=h*g.range(.76f,1.93f);
  V c=mix(V(147,76,36),V(115,105,51),sat(.49f+.96f*f));
  if(p.x>-214)c*=.53f;
  crown(s,p-up*.46f,r*1.37f,r*.98f,h*.66f,c*g.range(.47f,1.02f),g,7,FOREST);
 }
 // Low brush and the ochre foot trail cut into the red headland.
 for(int j=0;j<2380;j++){
  V p{g.range(-325,-196),g.range(539,582),0};
  float level=0;
  if(clearance(p,level)<32)continue;
  float f=fb(p*.114f,4);
  float bare=spot(p,-239,551,38,37);
  if(g.pick()>.57f+.51f*f-.52f*bare)continue;
  p.z=farSlope(p);
  float h=g.range(.61f,2.19f),r=h*g.range(.68f,1.49f);
  V c=mix(V(146,67,29),V(121,112,61),sat(.53f+.78f*f));
  crown(s,p-up*.23f,r*1.34f,r*.98f,h*.68f,c*g.range(.53f,1.04f),g,6,FOREST);
 }
 auto trail=[](float u,float v){
  float turn=bell((u-.61f)/.67f);
  V p{-265+16.4f*turn+7.7f*u,539-12.3f*u+2.9f*sinf(3.37f*u),0};
  p+=V(.81f,1.63f,0)*(v-.5f);
  p.z=54.37f-11.41f*u-.97f*u*u+.71f*turn+.21f*fb(8*u,5.f,3);
  return p;
 };
 s.grid(77,6,[&](float u,float v,int,int){
  V a=trail(u,v);
  return Vertex{a,V(181,84,41)*(.89f+.17f*fb(a*.73f)),TRACK};
 });
 for(int j=0;j<24;j++){
  V a=trail(j/24.f,0),b=trail((j+1)/24.f,0);
  float wear=1-.71f*S(.34f,.83f,j/24.f);
  s.cylinder(a+up*.73f,b+up*.73f,.169f,.144f,5,V(222,123,67)*wear,TRACK);
  if(j%3==0)s.cylinder(a-up*1.6f,a+up*.86f,.13f,.12f,5,V(127,63,31),TILE);
 }
 s.grid(72,6,[&](float u,float v,int,int){
  V p=trail(u,0);p+=V(1.43f*v,12.4f*v,-.13f-7.31f*v);
  float scar=fb(p*.43f,3);
  p.z+=v*(1.39f*scar+.47f*fb(p*.91f,3));
  return Vertex{p,V(131,72,32)*(.73f+.31f*scar-.47f*S(.29f,.93f,u)),REDHILL};
 });
 // Keeper's shed on the far farm road and its low pale fence.
 V hut(-151.3f,771.2f,63.7f);
 s.box(hut-up*1.7f,{6.1f,0,0},{0,3.7f,0},{0,0,2.91f},V(230,195,147),TRACK);
 s.box(hut+up*1.27f,{6.4f,0,0},{0,4.1f,0},{0,0,.29f},V(105,91,73),TRACK);
 for(int j=0;j<7;++j){
  V m=hut+V(2.14f*j-7.11f,-4.47f,0);
  s.cylinder(m-up*7.1f,m+up*.93f,.14f,.14f,4,V(248,231,185),TRACK);
  s.cylinder(m+up*.84f,m+V(2.17f,0,.84f),.14f,.14f,4,V(248,231,185),TRACK);
 }
 // Cypress crowns are split by the wind. Slanting trunks branch before
 // the flat top, allowing small splashes of sunlight between the limbs.
 for(int j=0;j<76;j++){
  float u=g.range(.419f,.813f);
  V p=rim(golden,u).top;p+=V(g.range(-2,4),g.range(-4,8),-3.7f);
  float h=g.range(7,18);
  V arm=p+V(g.range(-4,4),g.range(-4,5),h*.66f);
  V bark{119,82,49};
  s.cylinder(p,arm,.51f,.29f,5,bark,TILE);
  for(int b=0;b<4;b++){
   V bud=arm+V(g.range(-7,5),g.range(-5,5),h*g.range(.11f,.45f));
   s.cylinder(mix(p,arm,g.range(.57f,.99f)),bud,.24f,.115f,5,bark,TILE);
   float r=g.range(2.31f,5.32f);
   V c=mix(V(61,49,27),V(128,103,53),g.pick());
   crown(s,bud,r,r*.85f,r*.49f,c,g,8,FOREST);
   crown(s,bud+V(g.range(-2,2),g.range(-2,2),r*.26f),r*.76f,r*.68f,r*.44f,c*1.22f,g,7,FOREST);
  }
 }
 // A light retaining wall is just visible on the far skyline.
 for(int j=0;j<17;j++){
  float u=.188f+j*.0055f;
  V p=rim(golden,u).top;
  s.box(p+up*.54f,{2.11f,0,0},{0,1.24f,0},{0,0,1.69f},V(246,207,152),TRACK);
 }
 // Clumps of brush and weathered talus at the base of the golden wall.
 for(int i=0;i<1210;i++){
  float x=g.range(-146,-61),y=g.range(665,741);
  V p{x,y,0};
  float b=beachDistance(x,y);
  p.z=-.078f*b+8.6f*spot(p,-103,726,76,61)+5.6f*spot(p,-125,633,46,81);
  if(p.z<7||(p.x> -78&&p.y<716)||p.y<699)continue;
  float r=g.range(.37f,2.47f);
  p.z-=.39f*r;
  crown(s,p,r,r*.81f,r*g.range(.84f,1.64f),V(176,146,111)*g.range(.86f,1.21f),g,6,FARROCK);
 }
}
