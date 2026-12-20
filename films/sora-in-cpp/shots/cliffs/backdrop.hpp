#pragma once
#include "coast.hpp"
#include "west.hpp"
struct Stack{
 float x,y,rx,ry,h;
 float slant=0;
 u32 mat=DARKROCK;
 float a=0; // axis bearing
};
const Stack reefs[]={
 {83.4f,179.9f,6.17f,4.63f,2.21f,-.3f,FOREWET,-.3f},
 {80,181,4.7f,2.7f,1.66f,.33f,FORESHOAL}, {86,176,3.2f,2.5f,1.33f,0,FORESHOAL},
 {22,151.7f,3.8f,3.75f,1.48f,.9f,FOREWET,.65f},{26,148.7f,2.8f,2.37f,.81f,0,FORESHOAL},
 {17.4f,146,3.35f,2.91f,1.61f,0,FORESHOAL},{15,146,2.8f,2.2f,1.14f,1,FORESHOAL},
 {19.8f,157,1.45f,2.15f,1.12f,-.1f,FORESHOAL},
 {-9.7f,139.8f,3.47f,3.21f,2.11f,1.3f,FORESHOAL},{2,142.3f,1.28f,2.2f,1.13f,.2f,FORESHOAL},
 {5.5f,136.2f,2.5f,3.1f,1.1f,0,FORESHOAL},{9.9f,130.8f,3.55f,3.9f,1.99f,-2,FORESHOAL},
 {-10.8f,123.1f,5.1f,4.42f,1.74f,2,FORESHOAL},{-2,126.4f,3.17f,4.21f,1.76f,.3f,FORESHOAL},
 {4.7f,105.7f,11.4f,9.3f,4.12f,.52f,FORESHOAL,.41f},
 {14,111,16.8f,10.1f,5.63f,2.3f,FORESHOAL,.19f},
 {25,116,13.4f,9.9f,5.6f,-1.2f,FORESHOAL,.36f},
 {7.1f,112.4f,8.7f,6.1f,3.81f,1.76f,FORESHOAL},{20,116.3f,13.9f,7.1f,5.81f,-1,FORESHOAL},
 {13.9f,116.4f,9.7f,4.61f,4.83f,1.71f,FORESHOAL,.04f},
 {34.3f,123.1f,7.31f,4.91f,5.47f,.94f,FORESHOAL,.11f},
 {37.4f,154.3f,2.7f,3.18f,.8f,.32f,FOREWET,-.36f},
 {48.3f,185,2.31f,3.31f,1.10f,-.31f,FORESHOAL,.36f},
 {31.4f,193,2.21f,2.43f,1.87f,-.1f,FORESHOAL},
 {31.5f,126.8f,6.85f,6.28f,5.31f,.5f,FORESHOAL},{37,131,4.85f,3.2f,2.35f,0,FORESHOAL},
 {44,122,3.6f,6.2f,2.4f,.1f,FORESHOAL},{-35,114,4,5,1.03f,0,FORESHOAL},
 {-91,201.7f,4.3f,3,2.25f,1,DARKROCK},{-119,216,3,2,1.42f,1,DARKROCK},{-130,232,4.5f,4.6f,2.4f,0,DARKROCK},
 {-68,202.5f,3,3.4f,1.24f,0,DARKROCK},{-74,205.5f,2.7f,3.6f,1.43f,0,DARKROCK},
 {2.8f,213,5.5f,5.4f,1.33f,0,DARKROCK},{11,205.7f,2.65f,2.2f,1.4f,0,DARKROCK},
 {28,224.5f,5.7f,4.2f,3.45f,.44f,DARKROCK},{33,226,3,2,1.9f,.44f,DARKROCK},
 {27.6f,197.1f,2.45f,1.7f,.95f,0,SLATE},{37.1f,204,3.1f,1.6f,1.14f,0,SLATE},
 {62.1f,258.5f,3.7f,3.9f,2.36f,-.3f,DARKROCK},{60.6f,263.8f,5.4f,5.4f,2.6f,-2,DARKROCK},
 {54.2f,290.7f,6.2f,7.7f,4.49f,-1.7f,DARKROCK},
 {46.7f,282.1f,5.51f,7.6f,4.3f,0,DARKROCK},
 {99,278.7f,3,4,1.4f,1,SLATE},{92,267.3f,2,3.5f,1.25f,0,SLATE},
 {3.1f,149.4f,3.1f,3.66f,2.08f,.21f,FOREWET,-.27f},
 {-.7f,140.6f,3.13f,2.81f,1.78f,-.3f,FORESHOAL,.3f},
 {83,263,3.4f,2.4f,1.93f,0,DARKROCK},{72,257,3,2.5f,1.5f,0,DARKROCK},
 {95,262,3,1.8f,1.5f,0,SLATE},{87,313,4.1f,4.2f,2.15f,0,SLATE},{82,331,3.1f,4.2f,2.3f,0,SLATE},
 {118,369,7.1f,6,4.81f,-1,DARKROCK},{105,361,3.45f,3.f,1.12f,0,SLATE},
 {132,607,10.9f,9.5f,7.45f,-1,FARROCK},{98,709,12,15,8.4f,2,FARROCK},

 {109,752,14,18,7,4,FARROCK},{135,738,11,21,7,-3,FARROCK},{177,774,27,13,5,0,DARKROCK},
 {11,721,16,12,9,-8,FARROCK},{-81,685,16.3,17.1,11.8,3,FARROCK},
 {218,842,7.3f,7.7f,6.91f,2.7f,FARROCK},
 {263,845,11.1f,12.9f,8.11f,2.7f,FARROCK},{260,1170,4,3,.9f,0,FARROCK},
 {317,853,4,5,1.17f,1,FARROCK},{292,834,2.91f,5,1.07f,1,FARROCK},{266,915,3,5,1.35f,1,FARROCK},
 {290,956,3.31f,4,1.17f,1,FARROCK},{308,1049,7.3f,8,2.61f,1,FARROCK},
 {355,1158,8.1f,7.7f,3.34f,1,FARROCK},{421,1387,3,4,1.7f,1,FARROCK},{476,1595,2,3,.7f,1,FARROCK}
};
void rocks(Scene& s){
 for(auto a:reefs){
  float radius=max(a.rx,a.ry);
  int uSeg=int(min(248.f,max(31.f,TAU*radius/(a.y>500?.64f:.26f))));
  int vSeg=int(min(150.f,max(12.f,(a.h+radius)/(a.y>500?.59f:.215f))));
  if(a.y<114){uSeg=min(uSeg,123);vSeg=min(vSeg,68);}
  float sx=cosf(a.a),sy=sinf(a.a);
  float band=(a.mat==BRIGHTROCK||a.mat==FARROCK)?1.f:0.f;
  s.grid(uSeg,vSeg,[&](float u,float v,int,int){
   float angle=TAU*u,c=cosf(angle),d=sinf(angle);
   float phi=PI*.5f*mix(-.32f,1.f,v);
   float z=sinf(phi);
   float weathered=S(450,284,a.y);
   float r=max(0.f,cosf(phi))*(1-.62f*band*z*weathered-.14f*band*z);
   r*=1+.064f*sinf(4*angle+1.69f*phi)+.083f*sinf(7*angle-.86f*phi);
   if(a.y>560)r=max(0.f,cosf(phi*.91f))*(1-.33f*z)*(1+.055f*sinf(5*angle))*S(1.f,.93f,v);
   if(a.mat==BRIGHTROCK){
    z=mix(-.18f,1.f,v);
    r=powf(max(.0f,1-z),.79f)*(1+.087f*sinf(angle*6+.85f*z)+.067f*sinf(angle*13-1.7f*z));
    r+=.065f*atan_step(22*sinf(5*angle+3.42f*z))*bell((z-.43f)/.54f);
   }
   float hscale=a.y<200?.79f:a.y<279?.81f:1.f;
   if(a.mat==FORESHOAL&&a.y<127.f){
    z=mix(z,1.f-sq(1-z),.67f);
    r*=1-.12f*z;
   }
   V surface={a.rx*c*r,a.ry*d*r,(a.h*hscale+.4f)*z-.4f};
   V p={a.x+surface.x*sx-surface.y*sy+a.slant*z,a.y+surface.x*sy+surface.y*sx,surface.z};
   float n=fb(p*(2.6f/radius),3,.50f);
   p.z+=.056f*radius*N(p*.57f);
   if(a.y<515)p.z+=radius*.083f*N(c*2+.3f*z,d*2.3f+z*.92f)*r;
   p+=V(c*r,d*r,z*.44f)*(mix(.18f,.148f,band)*radius*n);
   Fissure g=rockgrain(p,.04f,min(radius*.107f,1.f));
   p+=V(c*r,d*r,max(0.f,z))*(g.shift*.51f);
   if(a.y>570&&a.mat==FARROCK){
    auto stone=Bedding::measure(p,0);
    float w=S(1,.71f,v);
    p+=V(c,d,.31f)*(w*stone.relief*min(1.f,.14f*radius));
    p.z+=w*(.31f*atan_step(8.61f*n)+.37f*stone.relief);
    p.z+=.023f*surface.x-.071f*surface.y;
    g.occlusion*=1-.39f*stone.shade;
   }
   if(a.mat==BRIGHTROCK){
    auto j=layeredRock(p,.3f);
    p+=V(c*.66f,d*.74f,.1f)*j.displacement*S(.99f,.79f,z);
    p.z+=.67f*atan_step(28*sinf(angle*5+z*1.09f))*r;
    g.occlusion*=j.seam;
   }
   float m=fb(p*.75f,3);
   V tint=V(102,70,46);
   switch(a.mat){
    case FOREWET:tint=V(60,40,31);break;
    case FORESHOAL:tint=V(22,17,18);break;
    case SLATE:tint=V(51,47,46);break;
    case BRIGHTROCK:tint=mix(V(112,63,38),V(232,173,102),S(1,9,p.z+3*n));break;
    case FARROCK:tint=mix(V(156,106,65),V(246,193,111),S(0,8,p.z+4*n));break;
   }
   tint*=g.occlusion*(.97f+.33f*m+.23f*n);
   return Vertex{p,tint,a.mat};
  });
 }
}
// Two coves separated by the lighthouse headland.
inline float beachDistance(float x,float y){return x+84.f-.375f*(y-565.f)+.00083f*sq(y-620.f);}
float backgroundSlope(float x,float y){
 return 37.1f+4.07f*spot({x,y,0},-174,243,96,91)+.008f*(y-320.f)+3.f*fb(x*.024f,y*.024f,4)+.91f*fb(x*.093f,y*.093f,3)
 +7.f*spot({x,y,0},-640,504,274,114);
}
const vector<Rim> promontory={
 {-353,236,-348,244,40},{-287,220,-264,239,39},{-205,224,-201,229,39},
 {-182,237,-182,230,40},{-164,252,-163,248,40},{-145,260,-144,243,40},
 {-125,240,-124,242,39},{-118,314,-111,305,39},{-102,327,-107,325,38},
 {-83,360,-101,347,37},{-91,391,-109,382,39},{-100,434,-115,420,38},
 {-119,470,-132,465,38},{-117,505,-143,495,38},{-127,514,-145,530,39},
 {-121,575,-137,580,37},{-151,621,-169,640,34},{-260,695,-248,673,39},
 {-473,699,-454,684,43},{-759,657,-723,636,52},{-758,354,-716,388,44},
 {-600,264,-572,308,43},{-473,235,-447,261,41}
};
void oceanBluffs(Scene& s){
 auto coastTop=[](float u){
  V p=rim(promontory,u).top;
  p.z=backgroundSlope(p.x,p.y);
  return p;
 };
 s.grid(1540,132,[&](float u,float v,int,int){
  Rim r=rim(promontory,u);
  float k=promontory.size()*u;
  float blend=gate(k,1.91f,6.37f,.53f);
  if(blend>=.999f)return West::surface(k,v,r.bottom,coastTop(u));
  V p=mix(r.bottom,coastTop(u),v);
  V dir=norm(xy(p-V(-252,425,0)));
  float g=fb(p*.066f,4),m=fb(p*.282f,4);
  Fissure eroded=rockgrain(p,.61f,S(.95f,.82f,v));
  float ledge=S(289,230,p.y)*S(-224,-201,p.x);
  float fluting=fb(V(p.x*.38f,p.y*.27f,p.z*.043f),4);
  float hollow=pulse(p.x,-172,19)*pulse(p.z,16,22);
  float buttress=pulse(p.x,-188,8)+pulse(p.x,-157,8);
  Joint j=layeredRock(p,.15f);
  float wedge=fb(V(p.x*.44f,p.y*.061f,p.z*.071f),4);
  float folds=ledge*(3.86f*fluting-6.7f*hollow+2.29f*buttress+2.24f*j.displacement+1.76f*wedge);
  folds-=S(-226,-179,p.x)*S(-134,-151,p.x)*S(19,6,p.z)*3.41f;
  p+=dir*(4.1f*g+1.14f*m+eroded.shift+folds)*S(1,.91f,v);
  p.z+=m*1.25f*S(1,.97f,v);
  V c=mix(V(145,118,96),V(240,195,133),S(-.1f,.56f,g+.38f*m));
  c=mix(c,V(94,63,39),S(.38f,.68f,v)*S(.21f,-.26f,g));
  c*=eroded.occlusion*(1.f+.29f*m);
  if(p.y>370)c*=.56f;
  c*=1+.26f*fluting-.42f*hollow;
  if(blend>.001f){
   Vertex cur=West::surface(k,v,r.bottom,coastTop(u));
   p=mix(p,cur.p,blend);c=mix(c,cur.col,blend);
  }
  return Vertex{p,c,p.y>407?INLET:p.y>365?CLIFF:blend>.5f?WEST:PASTURE};
 });
 s.grid(1580,163,[&](float u,float v,int,int){
  V a=coastTop(u);
  V p=mix(a,V(-236,448,0),v);
  p.z=backgroundSlope(p.x,p.y);
  float m=fb(p*.175f,3),g=fb(p*.032f,4);
  V c=scrubColor(p,-.01f)*(.81f+.27f*m+.30f*g);
  if(p.x<-430)c=mix(c,V(160,124,62)*(1+.25f*g),S(-390,-620,p.x));
  return Vertex{p,c,HILLS};
 });
 // Low slopes and dry sand in the first cove.
 s.grid(188,92,[](float u,float v,int,int){
  V p={-273+u*151,149+v*196,.0f};
  float beach=West::strand(p.x);
  float off=p.y-beach;
  p.z=off*.127f+max(0.f,off)*.019f*fb(p*.11f,3)+.089f*fb(p*.071f,3);
  p.z+=1.13f*spot(p,-145,261,27,12);
  V c=mix(V(81,74,72),V(192,124,84),S(.31f,3.11f,p.z));
  c+=V(47,35,17)*spot(p,-154,255,23,7);
  c*=1-.39f*spot(p,-173,251,14,16);
  return Vertex{p,c*(1+.083f*fb(p*.15f)),SAND};
 });
 // Low rock shelf fading into sand.
 s.grid(180,125,[](float u,float v,int,int){
  V p={-214+u*266,365+v*465,.0f};
  float d=beachDistance(p.x,p.y)+3*fb(p*.096f,3);
  p.z=-.078f*d+max(0.f,-.018f*d)*fb(p*.077f,4);
  p.z+=8.6f*spot(p,-103,726,76,61);
  p.z+=5.6f*spot(p,-125,633,46,81);
  V c=mix(V(164,123,101),V(204,186,165),S(-2,7,p.z));
  c*=.96f+.18f*fb(p*.15f);
  return Vertex{p,c,SAND};
 });
}
const vector<Rim> golden={
 {-191,707,-181,788,57},{-142,712,-137,790,60},{-115,714,-124,786,61},
 {-99,719,-109,793,68},{-80,719,-88,807,79},{-56,722,-59,823,81},
 {-46,719,-34,826,80},{-22,724,-16,823,79},{6,733,-8,827,78},
 {17,742,-5,839,77},{37,732,4,838,67},{52,727,5,846,58},
 {61,724,10,857,61},{66,735,16,863,62},{60,813,30,890,65},
 {32,896,44,944,66},{56,966,58,997,62},{89,1038,80,1049,58},
 {116,1057,103,1070,56},{119,1086,106,1103,53},
 {109,1111,127,1126,55},{158,1148,146,1188,57},
 {191,1146,175,1208,54},{210,1208,187,1267,52},{189,1282,184,1317,49},
 {224,1340,205,1353,47},{247,1371,227,1395,40},
 {245,1421,225,1441,38},{260,1480,234,1487,32},
 {71,1570,63,1457,58},{-162,1277,-138,1261,72},{-278,905,-231,892,65}
};
float hillsFar(float x,float y){
 float coarse=fb(x*.0092f,y*.0092f,5);
 V p{x,y,0};
 float east=.046f*(y-544.f)+37*S(687,869,y)+16*coarse*S(527,682,y);
 // A windward ridge with a shallow northwest shoulder and a sharp
 // eastern drop-off. Its northern slope falls into the adjoining saddle.
 float ridgeRise=S(-373,-275,x)*S(-162,-212,x);
 float spine=563+.12f*(x+244)+4.1f*fb(x*.041f,33.f);
 float crown=S(511,spine,y)*S(649,spine+8,y);
 float spur=(24.6f*ridgeRise+6.3f*spot(p,-298,571,71,78))*crown;
 float brow=spot(p,-265,555,112,72);
 spur+=brow*(4.1f*fb(p*.061f)+2.61f*fb(p*.132f));
 spur-=4.7f*spot(p,-276,545,18,42);
 float west=28*spot(p,-724,696,218,170)+20*spot(p,-673,707,123,118);
 float saddle=27*spot(p,-215,813,153,181);
 return 35+east+spur+west-saddle+4.9f*fb(x*.021f,y*.021f);
}
float farSlope(V p){
 return hillsFar(p.x,p.y)+2.63f*fb(p*.087f)+1.51f*fb(p*.194f);
}
inline float laneY(float x){
 return 773.f-.26f*(x+170)+5.7f*sinf(.056f*x);
}
inline V gradedRange(V p){
 float weight=S(-151,-197,p.x);
 weight=max(weight,S(770,937,p.y)*S(-86,-132,p.x));
 float z=mix(-13.f,farSlope(p),weight);
 float u=p.x,v=p.y-laneY(u);
 float shoulder=gate(u,-199,-138,37)*gate(v,-13,27,67);
 float road=74.5f-.285f*(u+171)-.47f*max(.0f,fabsf(v)-10);
 road+=S(8,34,fabsf(v))*(6.31f*fb(p*.068f,4)+2.79f*fb(p*.17f,3));
 p.z=mix(z,road,shoulder);
 p.z-=8.31f*spot(p,-174,695,62,67);
 p.z+=4.87f*spot(p,-115,749,24,63);
 return p;
}
void remoteCoast(Scene& s){
 s.grid(825,269,[](float u,float v,int,int){
  V p=gradedRange(V(-1680+u*1695,475+v*715,0));
  float m=fb(p*.083f,4),a=fb(p*.018f,4);
  V c=mix(V(17,25,18),V(97,103,57),S(-.34f,.31f,a+.53f*m));
  c=mix(c,V(134,72,38),spot(p,-254,584,104,66)*.95f);
  c*=1+.24f*m;
  c=mix(c,V(158,129,57)*(1+.22f*a+.24f*m),spot(p,-561,636,247,168));
  c*=1-.5f*spot(p,-218,713,220,190);
  float rock=S(.12f,.37f,spot(p,-250,587,111,85));
  return Vertex{p,c,rock>.1f?REDHILL:FARHILLS};
 });
 s.grid(1290,141,[](float u,float v,int,int){
  Rim r=rim(golden,u);
  // Hard shale at the foot pinches into an eroded cap of dry grass. The
  // shadow side at the next inlet is a second feature behind this spur.
  float bend=.51f*v+.36f*S(-.07f,1.1f,v)+.13f*S(.06f,.57f,v);
  V p=mix(r.bottom,r.top,bend),dir=norm(xy(p-V(-34,931,0)));
  float m=fb(p*.158f,3),a=fb(p*.041f,4);
  float slip=fb(V(p.x*.138f,p.y*.072f,p.z*.048f),4);
  float fault=p.x+.79f*p.z-17.64f+1.31f*m+2.42f*a;
  float cleft=bell(fault/5.12f)*S(868,773,p.y);
  Joint strata=layeredRock(p,.28f,1.43f);
  float rock=S(56,12,p.z)*S(-91,-27,p.x);
  float shift=3.19f*a+1.37f*m+(2.8f+rock*4.82f)*slip+2.81f*strata.displacement*rock;
  float crag=bell((p.x+.28f*p.z+15+3.22f*a)/22);
  shift+=rock*(5.34f*crag+3.47f*atan_step(19.7f*slip));
  shift-=4.51f*bell((p.x+.15f*p.z-12+2.3f*a)/4.21f)*S(868,782,p.y);
  shift-=12.7f*cleft;
  float west=S(-54,-107,p.x);
  float shelf=gate(p.x,-117,-17,21)*S(825,765,p.y);
  float sheer=S(-80,-54,p.x)*S(767,801,p.y)*S(35,67,p.z);
  float tucked=S(-91,-38,p.x)*S(47,21,p.z);
  float vertical=fb(V(p.x*.26f,p.y*.091f,p.z*.042f),4);
  float steep=1.59f*slip+1.27f*vertical+.91f*strata.displacement;
  float buttress=bell((p.x+.61f*p.z+28+3.1f*a)/22);
  shift+=shelf*(1.94f*steep-3.41f*west*atan_step(12*vertical)+6.71f*buttress);
  shift+=sheer*(8.9f*atan_step(8*vertical)+3.1f*steep);
  shift+=tucked*4.57f*atan_step(21*vertical);
  shift-=5.7f*bell((p.x+68.f+.14f*p.z+1.78f*a)/9.33f);
  shift+=1.47f*rock*atan_step(16*fb(V(p.x*.31f,p.y*.24f,p.z*.062f),3));
  float remote=S(847,946,p.y);
  if(remote>0){
   float rib=p.x+.43f*p.y+.19f*p.z+3.21f*a+1.26f*m;
   auto cut=Bedding::find(rib,10.47f,12837u,.93f);
   float gap=bell(cut.d/1.63f);
   float crest=bell((cut.t*cut.width-2.13f)/2.3f);
   float shoulder=gate(p.x,83,166,44)*gate(p.z,3,37,8);
   shift+=remote*(2.47f*crest-3.81f*gap+1.9f*atan_step(17*vertical));
   shift+=shoulder*remote*(8.31f+7.3f*atan_step(14*slip)+3.1f*strata.displacement);
   shift-=remote*gate(p.x,109,154,24)*gate(p.z,41,53,8)*13.37f;
   float end=S(1,.69f,v);
   p.z+=remote*end*(2.43f*a+1.61f*m+1.37f*vertical);
   p.z-=remote*end*gate(p.x,126,181,34)*S(21,53,p.z)*4.31f;
  }
  p+=dir*shift*S(1,.92f,v);
  p+=dir*(5.49f*spot(p,-19,785,36,77)*pulse(p.z,33,29));
  p.z+=(1.3f*a+.85f*m+1.15f*slip)*S(1,.83f,v);
  p.z+=S(740,703,p.y)*S(53,-17,p.x)*4.6f;
  p.z+=.81f*rock*strata.displacement;
  float lower=S(793,748,p.y)*S(17,6,p.z);
  p.z+=lower*(3.4f+1.73f*fb(p*.074f,3));
  V c=mix(V(169,98,38),V(226,175,101),S(-.23f,.41f,m*.5f+a));
  c*=1+.12f*m+.14f*a+.17f*slip-.37f*cleft;
  return Vertex{p,c,p.y<848?PACIFIC:DRYGRASS};
 });
 s.grid(494,30,[](float u,float v,int,int){
  V p=mix(rim(golden,u).top,V(-22,913,81),v);
  p.z+=1.5f*fb(p*.1f,3)*S(0,.26f,v);
  return Vertex{p,V(123,97,31)*(1+.48f*fb(p*.072f,4)),FARHILLS};
 });
}
