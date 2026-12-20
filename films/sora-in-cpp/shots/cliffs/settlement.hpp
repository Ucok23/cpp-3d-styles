#pragma once
#include "backdrop.hpp"
void buildings(Scene& s){
 // Apron above the beach, its edge rails and the access road.
 s.grid(103,18,[](float u,float v,int,int){
  float x=-11.46f-71.7f*u;
  float y=Terrace::edge(x)+v*Terrace::extent(x);
  float verge=S(.075f,.0f,u)+S(.919f,1.f,u);
  float h=Terrace::grade(x,y)-.73f*verge;
  V p{x,y,h};
  V c=V(142,140,136)*(1+.038f*N(x*.79f,y*.84f));
  c*=.92f+.12f*sat(v*3.73f);
  return Vertex{p,c,APRON};
 });
 auto rail=[&](V a,V b,int n){
  for(int j=0;j<=n;j++){
   V p=mix(a,b,float(j)/n);
   s.cylinder(p,p+V(0,0,1.01f),.055f,.045f,5,{121,108,85},FENCE);
  }
  s.cylinder(a+up*.82f,b+up*.82f,.04f,.04f,5,{193,173,131},FENCE);
 };
 rail({-35,291,38.2f},{-20,296,38.2f},16);
 rail({-60,290,38.2f},{-50,290,38.2f},8);
 V tower{-38.78f,285.35f,38.83f};
 const V lime{244,231,214},red{214,105,43},metal{52,43,37};
 s.cylinder(tower-up*1.4f,tower+up*.33f,4.69f,4.49f,10,lime,LANTERN);
 s.cylinder(tower,tower+up*4.33f,4.31f,4.03f,10,lime,LANTERN);
 s.cylinder(tower+up*4.24f,tower+up*4.35f,4.43f,4.42f,10,{252,224,188},LIGHTWALL);
 s.cylinder(tower+up*4.33f,tower+up*6.53f,4.45f,1.28f,10,red,TILE);
 for(int j=0;j<10;j++){
  float a=(j+.5f)*TAU/10;
  V d{cosf(a),sinf(a),0},side=cross(up,d);
  V c=tower+d*4.01f+up*2.91f;
  s.box(c,d*.067f,side*.46f,up*.68f,{169,161,127},WINDOW);
  s.box(c+d*.08f,d*.048f,side*.041f,up*.69f,lime,LIGHTWALL);
  s.cylinder(tower+up*4.37f+d*4.38f,tower+up*6.58f+d*1.2f,.046f,.055f,4,{215,123,56},TILE);
 }
 V gallery=tower+up*6.51f;
 s.cylinder(gallery,gallery+up*.65f,1.31f,1.13f,12,metal,TILE);
 s.cylinder(gallery+up*.62f,gallery+up*3.08f,1.02f,1.02f,10,{241,216,172},EMISSIVE);
 s.cylinder(gallery+up*.70f,gallery+up*.85f,1.53f,1.53f,11,metal,TILE);
 s.cylinder(gallery+up*1.72f,gallery+up*1.79f,1.55f,1.55f,11,{211,181,136},RAILING);
 for(int i=0;i<10;i++){
  V d=V(cosf(TAU*i/10),sinf(TAU*i/10),0);
  s.cylinder(gallery+d*1.49f+up*.76f,gallery+d*1.49f+up*1.78f,.049f,.036f,5,metal,TILE);
 }

 for(int j=0;j<9;j++){
  V d{cosf(j*TAU/9),sinf(j*TAU/9),0};
  s.cylinder(gallery+up*.53f+d*1.05f,gallery+up*3.14f+d*1.05f,.078f,.089f,5,metal,TILE);
 }
 for(float z:{.73f,1.66f,2.95f})
  s.cylinder(gallery+up*z,gallery+up*(z+.17f),1.19f,1.19f,12,metal,TILE);
 s.cylinder(gallery+up*3.08f,gallery+up*3.97f,1.24f,.14f,12,metal,TILE);
 s.cylinder(gallery+up*3.97f,gallery+up*4.36f,.07f,.04f,6,lime,EMISSIVE);
 s.box(tower+V(3.2f,0,.31f),{3.54f,0,0},{0,2.29f,0},{0,0,.27f},{186,156,112},RAILING);
 s.box(tower+V(4.81f,-2.3f,.97f),{1.97f,0,0},{0,.086f,0},{0,0,.061f},{195,155,99},RAILING);
 s.box(tower+V(4.81f,-2.3f,.08f),{1.97f,0,0},{0,.1f,0},{0,0,.066f},lime,RAILING);
 for(int i=0;i<7;i++){
  float a=i*.12f-2.43f;
  V rad{cosf(a),sinf(a),0};
  s.cylinder(tower+rad*4.37f-up*.08f,tower+rad*4.37f+up*1.12f,.047f,.041f,4,lime,LIGHTWALL);
 }

 for(int j=0;j<4;++j){
  V pos=tower+V(3.6f+1.03f*j,-2.3f,1.23f);
  s.box(pos,{.051f,0,0},{0,.051f,0},{0,0,.57f},lime,RAILING);
 }
 s.box(tower+V(4.89f,-2.3f,1.8f),{1.97f,0,0},{0,.088f,0},{0,0,.09f},lime,RAILING);
 // Warm bounce off the short return of the east-facing deck.
 s.box(tower+V(6.86f,-.2f,.86f),{.092f,0,0},{0,2.19f,0},{0,0,.079f},lime,RAILING);
 s.box(tower+V(6.86f,-.2f,1.77f),{.092f,0,0},{0,2.19f,0},{0,0,.092f},lime,RAILING);
 for(int i=0;i<5;i++)
  s.box(tower+V(6.86f,-2.27f+i*1.03f,1.13f),{.068f,0,0},{0,.064f,0},{0,0,.67f},lime,RAILING);
 V cottage{-159.7f,293.8f,43.73f};
 s.box(cottage-up*1.61f,{2.56f,0,0},{0,1.68f,0},{0,0,1.21f},V(95,87,56),TILE);
 s.box(cottage,{2.79f,0,0},{0,1.97f,0},{0,0,1.35f},V(167,151,135),LIGHTWALL);
 s.box(cottage+up*1.36f,{3.04f,0,0},{0,2.1f,0},{0,0,.29f},{93,85,68},TILE);
 for(int i=-1;i<=1;i++)s.box(cottage+V(i*1.46f,-2.02f,.04f),{.48f,0,0},{0,.06f,0},{0,0,.7f},{49,60,66},LANE);
}
// A small party stays together on the apron as the trailing visitor
// takes a few steps and stops. The leading pair turn to look seaward.
void visitors(Buffer& frame,const Camera& camera,float time){
 Scene s(810,570);
 auto level=[](V p){p.z=Terrace::grade(p.x,p.y)+.04f;return p;};
 const V coats[]={{53,47,58},{183,156,144},{216,217,220},{77,65,65}};
 for(int j=0;j<4;j++){
  float walking=j==0?S(.07f,.77f,time)*S(3.51f,2.79f,time):0.f;
  float t=TAU*(.68f*time+.27f*j);
  float thought=S(1.9f+.51f*j,4.31f+.81f*j,time);
  float pivot=.73f*j-.39f+.61f*thought+.13f*sinf(t*.29f);
  V forward={cosf(pivot),sinf(pivot),0};
  V lateral=cross(up,forward);
  V origin=level(V(-64.1f+j*1.12f,288.3f+.86f*sinf(1.64f*j),0));
  if(j==0)origin=level(origin+V(1.43f,-.57f,0)*S(.1f,3.41f,time));
  float size=j==3?.83f:1.01f-.041f*j;
  V hip=origin+up*((.89f+.044f*walking*cosf(2*t))*size);
  V shoulder=hip+up*(.49f*size)+forward*(.033f+.047f*thought);
  V head=shoulder+up*(.19f*size);
  V cloth=coats[j];
  V trouser=j==1?V(113,81,79):V(44,36,51);
  for(int leg:{-1,1}){
   float swing=leg*sinf(t)*walking;
   float lift=max(0.f,leg*cosf(t))*walking;
   V toe=origin+lateral*(.14f*leg)+forward*(.26f*swing+.021f)+up*(.061f+.15f*lift);
   V knee=mix(toe,hip,.51f)+forward*(.09f+.061f*lift);
   V upper=shoulder+lateral*(.17f*leg);
   V hand=upper-up*(.53f*size)-forward*(.23f*swing-.084f*thought);
   s.cylinder(toe,knee,.061f,.079f,5,trouser,TILE);
   s.cylinder(knee,hip,.081f,.106f,5,trouser,TILE);
   s.cylinder(hand,upper,.058f,.091f,5,cloth*.83f,TILE);
  }
  s.cylinder(hip-up*.089f,shoulder,.157f,.203f,7,cloth,APRON);
  s.cylinder(shoulder,head+up*.071f,.11f,.121f,6,V(163,116,91),TILE);
  s.cylinder(head+up*.067f,head+up*.157f,.139f,.077f,6,V(55,43,39),TILE);
  V shadow=V(2.61f,1.39f,0)*size,edge=V(-.097f,.181f,0);
  s.plane(origin-edge,level(origin+shadow-edge),level(origin+shadow+edge),origin+edge,V(64,64,71),APRON);
 }
 frame.paint(s,camera);
}
// Wind-shaped coastal vegetation. Rounded clumps on the plateau, smaller coarse
// rosettes growing out of the cliff. Each crown has a distinct 3D silhouette.
void crown(Scene& s,V p,float a,float b,float height,V base,Dice& rng,int sides,u32 mat=SHRUB){
 u32 k=s.add(p+up*height,base*1.19f,mat);
 float phase=TAU*rng.pick();
 for(int i=0;i<sides;++i){
  float th=i*TAU/sides+phase;
  V d{cosf(th)*a,sinf(th)*b,0};
  s.add(p+d*rng.range(.35f,.88f)+up*height*rng.range(.51f,1.f),base*rng.range(.76f,1.25f),mat);
  s.add(p+d*rng.range(.8f,1.18f)-up*height*.21f,base*rng.range(.4f,.81f),mat);
 }
 for(int i=0;i<sides;++i){
  int n=(i+1)%sides;
  s.tri(k,k+1+i*2,k+1+n*2);
  s.quad(k+1+i*2,k+2+i*2,k+2+n*2,k+1+n*2);
 }
}
void foliage(Scene& s){
 Dice g{7919};
 for(int j=0;j<22500;j++){
  float u=g.range(.012f,.592f),v=g.range(.528f,1.f);
  auto a=bluff(u,v);
  if(a.mat!=SHRUB)continue;
  V p=a.p;
  if(Terrace::corridor(p)>.23f&&p.z>35)continue;
  float mass=.61f*fb(p*.122f)+.18f*fb(p*.34f);
  if(mass<g.pick()-.52f-.27f*S(28,35,p.z))continue;
  float r=g.range(.17f,.71f)*(.82f+.59f*S(-.27f,.39f,mass));
  p.z-=.3f*r;
  V shade=mix(a.col*1.71f,scrubColor(p,pulse(p.x,-24,29)-.13f),.5f);
  crown(s,p,r,r*.94f,r*g.range(.63f,1.28f),shade,g,5);
 }
 for(int j=0;j<14200;j++){
  float u=g.pick(),v=g.range(0,.59f);
  V a=rim(promontory,u).top;
  V p=mix(a,V(-236,448,0),v);
  if(p.y>497||p.x<-724||p.y<221||p.x>-83)continue;
  p.z=backgroundSlope(p.x,p.y)-.26f;
  float overhang=gate(p.x,-212,-115,22)*S(277,239,p.y);
  float w=g.range(2.63f,5.71f)*(1-.49f*overhang);
  p.z-=1.19f*overhang;
  V c=scrubColor(p,.31f+fb(p*.04f)*.39f)*g.range(.53f,1.06f);
  float height=w*g.range(.47f,.86f);
  if(overhang>.37f&&p.y<253){g.i+=36;continue;}
  crown(s,p,w,w*.81f,height,c*V(.89f,.94f,.96f),g,7,FOREST);
 }
 for(int j=0;j<1780;j++){
  float u=g.range(.01f,.32f),v=g.range(.02f,.31f);
  V a=rim(coast,u).top;
  V p=mix(a,V(-55,312,37.1f),v);
  p.z+=S(0,.47f,v)*fb(p*.16f);
  if(p.x>-70||Terrace::corridor(p)>.23f)continue;
  float w=g.range(.58f,2.3f);
  crown(s,p,w,w*.79f,w*g.range(.42f,.64f),scrubColor(p,-.1f)*g.range(.7f,1.11f),g,6,FOREST);
 }
 for(int j=0;j<24;j++){
  float u=g.range(.43f,.731f);
  V a=rim(golden,u).top;
  float height=g.range(8,17),x=a.x+g.range(-8,2),y=a.y+g.range(-3,18);
  V foot={x,y,a.z-8},tip=foot+V(g.range(-2,1),1,height);
  s.cylinder(foot,tip,1,.46f,5,V(110,77,40),TILE);
  for(int l=0;l<4;l++){
   V d{g.range(-.33f,.33f),g.range(-.35f,.35f),g.range(-.32f,.07f)};
   float w=g.range(.24f,.5f)*height;
   crown(s,tip+d*height,w,w*.87f,w*g.range(.74f,1.5f),V(67,63,34)*g.range(.72f,1.53f),g,6);
  }
 }
}
const V lane[]={
 {-910,468,41},{-724,474,44},{-558,494,46},{-480,511,47.5f},{-424,514,48},{-388,573,42.9f},
 {-345,549,39.2f},{-289,524,37.4f},{-236,512,36.4f},{-195,520,35.2f},{-176,535,35.9f},{-165,553,36.2f},
 {-166,574,35.8f},{-159,592,35.2f},{-141,607,35.1f},{-132,629,36.4f},{-146,689,47},{-207,723,69},{-262,776,91}
};
V coastRoad(float u){
 int n=sizeof(lane)/sizeof(V);
 float q=u*(n-1);int i=min(int(q),n-2);
 return spline(lane[max(i-1,0)],lane[i],lane[i+1],lane[min(n-1,i+2)],q-i);
}
float clearance(V p,float& level){
 float best=1.e12f;
 for(int i=0;i<int(sizeof(lane)/sizeof(V))-1;i++){
  auto d=lane[i+1]-lane[i];
  float u=sat(dot(xy(p-lane[i]),d)/len2(xy(d)));
  V q=lane[i]+d*u;
  float d2=len2(xy(p-q));
  if(d2<best)level=q.z,best=d2;
 }
 return sqrtf(best);
}
void mountainRoad(Scene& s){
 // Grade the hillside, including the verge and roadside growth. No strip
 // projects into space beyond the last turn. A bank closes its outer edge.
 for(auto &a:s.verts){
  V p=a.p;
  if(p.y>367&&p.y<526&&p.x<-155&&p.x>-337&&(a.mat==FOREST||a.mat==SHRUB||a.mat==HILLS)){
   float gap=gate(p.x,-254,-171,46)*S(367,469,p.y);
   a.p.z-=gap*3.2f;
   p.z=a.p.z;
  }
  if(p.y<415||p.y>648||p.x>-118)continue;
  if(a.mat!=HILLS&&a.mat!=FARHILLS&&a.mat!=CLIFF&&a.mat!=PASTURE&&a.mat!=SHRUB&&a.mat!=REDHILL&&a.mat!=GULLY&&a.mat!=FOREST)continue;
  float level=0,dist=clearance(p,level);
  float west=S(-113,-133,p.x);
  float cut=S(42,12,dist)*S(663,608,p.y)*west*S(16,32,p.z);
  float grade=S(87,23,dist)*S(552,511,p.y)*west;
  float verge=level+.67f+min(0.f,(dist-8)*.023f);
  float roadbed=(a.mat==SHRUB||a.mat==FOREST)?verge+min(.5f,dist*.067f)-1.07f:verge;
  float bank=level-.72f+max(0.f,dist-11)*.053f;
  a.p.z=mix(p.z,roadbed,cut);
  a.p.z=mix(a.p.z,min(a.p.z,bank),grade);
  if(dist<9)a.col*=.82f;
 }
 auto tar=[](float u,float v){
  u*=.823f;
  V p=coastRoad(u),d=norm(xy(coastRoad(min(1.f,u+.0002f))-coastRoad(max(0.f,u-.0002f))));
  V q=p+cross(up,d)*v;
  q.z+=1.14f-.093f*fabsf(v)/6.1f-6.07f*S(.803f,.957f,u/.823f)-5.09f*S(.941f,1.f,u/.823f);
  return q;
 };
 s.grid(539,12,[&](float u,float v,int,int){
  V q=tar(u,(v-.5f)*11.1f);
  V c=mix(V(178,181,188),V(197,161,115),S(.39f,.5f,fabsf(v-.5f)));
  c*=.88f+.33f*pulse(u,.437f,.123f);
  c+=V(29,13,4)*S(.73f,.45f,u);
  c+=V(43,27,17)*S(-388,-443,q.x);
  return Vertex{q,c*(1+.052f*fb(q*.28f)),LANE};
 });
 for(float side:{-1.f,1.f}){
  s.grid(539,7,[&](float u,float v,int,int){
   V p=tar(u,side*(5.51f+v*10.23f));
   p.z-=v*(11.28f+1.75f*N(p*.081f));
   V base=mix(V(101,64,38),V(71,64,34),S(.0f,.54f,v));
   base+=V(53,37,9)*S(-382,-448,p.x)*S(.73f,.0f,v);
   return Vertex{p,base*(1+.21f*fb(p*.27f)),p.x>-148?INLET:FARHILLS};
  },side<0);
 }
 // A shelf of eroded rock supports the road where it crosses the
 // seaward spur. Continue the shelf into the adjacent wooded bank.
 for(float side:{-1.f,1.f}){
  s.grid(193,29,[&](float u,float v,int,int){
   float along=.715f+u*.285f;
   V p=tar(along,side*(4.71f+21.4f*v));
   float weather=fb(p*.21f,3);
   float irregular=fb(p*.073f,4);
   float face=S(0,.59f,v);
   p.z-=.34f+35.31f*v+face*(2.78f*weather+3.17f*irregular);
   p+=V(2.71f*weather,1.83f*irregular,.43f*weather)*face;
   V c=mix(V(71,61,49),V(140,136,127),face)*(.86f+.31f*weather+.28f*irregular);
   return Vertex{p,c,INLET};
  },side<0);
 }
 s.grid(61,29,[&](float u,float v,int,int){
  V p=tar(1.f,(u-.5f)*(10.3f+34.f*v));
  p+=V(3.4f*v,18.7f*v,-.19f-35.3f*v);
  float g=fb(p*.18f,4);
  p.y+=g*v*3.73f;
  return Vertex{p,V(130,132,116)*(.89f+.47f*g),INLET};
 });
 for(int i=0;i<26;i++){
  V p=tar(.413f+i*.006f,-5.46f);
  s.cylinder(p-up*.28f,p+up*1.17f,.123f,.123f,4,V(200,192,166),LANE);
 }
 V plaster(245,204,133);
 for(int i=0;i<4;i++){
  V p=tar(.3421f+i*.0047f,6.47f);
  s.cylinder(p-up*.64f,p+up*3.41f,.38f,.33f,6,plaster,TRACK);
  s.box(p+up*3.28f,{.49f,0,0},{0,.39f,0},{0,0,.14f},V(251,234,189),LIGHTWALL);
 }
 for(int i=0;i<43;i++){
  V p=tar(.278f+i*.0051f,-5.64f);
  V q=tar(.278f+(i+1)*.0051f,-5.64f);
  s.cylinder(p-up*.56f,p+up*.82f,.081f,.091f,5,V(189,147,91),TRACK);
  s.cylinder(p+up*.71f,q+up*.71f,.116f,.108f,4,V(178,123,74),TRACK);
 }
 for(int j=0;j<6;j++){
  float u=.373f+j*.008f;
  V p=tar(u,j%2?-2.46f:2.36f)+up*.44f;
  V d=norm(xy(tar(u+.001f,0)-tar(u,0))),r=cross(up,d);
  V col=j==3?V(149,53,29):j%3?V(200,208,215):V(45,53,61);
  s.box(p,d*2.17f,r*.94f,up*.56f,col,LANE);
  s.box(p+up*.73f,d*1.47f,r*.88f,up*.31f,V(47,54,63),WINDOW);
  s.box(p+up*1.08f,d*1.35f,r*.86f,up*.08f,col,LANE);
 }
}
