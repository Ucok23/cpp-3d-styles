#pragma once
#include "geometry.hpp"
#include "fracture.hpp"
#include "strata.hpp"
// An eroded metamorphic bluff. The two polylines are the shore and the upper lip.
struct Rim{
 V bottom,top;
 Rim(float x,float y,float u,float v,float h):bottom(x,y,-3.5f),top(u,v,h){}
 Rim(V b,V t):bottom(b),top(t){}
 Rim operator+(Rim b)const{return {bottom+b.bottom,top+b.top};}
 Rim operator-(Rim b)const{return {bottom-b.bottom,top-b.top};}
 Rim operator*(float b)const{return {bottom*b,top*b};}
};
const vector<Rim> coast={
 {-151,316,-142,318,40},{-147,275,-135,283,40},{-133,251,-127,254,40},
 {-117,224,-116,247,40},{-106,222,-103,252,41},
 {-98,227,-93,257,41},{-92,215,-85,257,42},{-80,215,-74,257,41.8f},
 {-73,214,-66,264,40.5f},{-63,215,-60,270,40},{-53,217,-56,271,39.6f},
 {-47,228,-49,277,38.9f},{-39,226,-42,279,38.4f},{-31,224,-35,283,38.4f},
 {-23,224,-28,285,37.8f},{-11,217,-22,288,37.8f},
 {1,209,-15,289,38.6f},{12,214,-9,288,38.5f},{18,224,-4,290,37.7f},
 {25,241,-2,295,36.5f},{27,256,-3,300,35.8f},{23,272,-6,304,35.2f},
 {13,292,-7,309,34.2f},{17,301,-4,317,33.8f},
 {27,298,7,319,33.2f},{36,295,24,321,34.1f},{49,283,37,319,31},
 {55,289,45,312,27.7f},{54,330,41,340,23},{45,352,17,356,18},
 {9,367,-7,365,12},{-45,356,-55,356,16},{-77,353,-75,350,32},
 {-108,345,-105,346,37},{-133,345,-130,346,39}
};
Rim rim(const vector<Rim>& ps,float u){
 int n=ps.size();
 float s=u*n;int i=int(s);
 return spline(ps[(i+n-1)%n],ps[i%n],ps[(i+1)%n],ps[(i+2)%n],s-i);
}
// Two fracture sets crossing obliquely, plus the much larger bedding planes.
struct Fissure {float shift,occlusion;};
Fissure rockgrain(V q,float g,float w){
 // Tilted laminae break into individual blocks. The eastern nose alone exposes
 // conspicuous linear beds, the weathered western rock fractures irregularly.
 float p=fb(q*.142f,4),h=fb(q*.69f,3);
 float fault=fb(q*.074f+V(39),3);
 float s=fb(q*.092f-V(41),3);
 float st=q.x*.84f-.72f*q.z-.22f*q.y;
 float diag=q.x*.58f+.65f*q.z-.14f*q.y;
 float k=.82f-.68f*g;
 st+=p*(2.65f-1.57f*g)+h*k+2.57f*s;
 diag+=p*.81f-h*k+4.74f*fault;
 float plate=ridges(st*.129f+.026f*N(q*.77f));
 float layers=ridges(.358f*st+.315f*s);
 float secondary=ridges(.155f*diag+.025f*N(q*.45f));
 float split=ridges(.108f*q.y+.086f*q.z+.053f*q.x+.49f*p+.04f*h);
 float oc1=S(.41f,-.08f,p+.21f*N(q*.31f)),oc2=S(-.3f,.34f,s+.61f*p);
 float broken=(.36f+.56f*oc1+.2f*g)*bell(plate*10)+(.26f+.96f*oc2)*bell(secondary*14)
    +(.13f+.69f*oc2)*bell(layers*8.5f)*g+.67f*bell(split*11);
 float macro=fb(q*.087f,4,.42f)*1.42f+fb(q*.71f,3)*.27f;
 float facets=.9f*fabsf(s)+.52f*atan_step(21.f*fault)+.19f*fabsf(h);
 float shift=macro*mix(1.42f,.48f,g)+(.47f*g+.65f)*(.68f*(plate-.25f)-.76f*broken+.32f*(layers-.25f))+facets;
 float occlusion=1-(.54f+.17f*g)*sat(broken)+.18f*h-.15f*bell(ridges(diag*.74f)*7.4f)+.2f*powf(sat(1-plate*2),3);
 return {shift*w,occlusion};
}
V scrubColor(V p,float tone,float scale=1.f){
 float g=.73f*fb(p*(.072f*scale)+V(24),3)+.34f*fb(p*.5f,3);
 V a=mix(V(134,70,35),V(148,122,56),S(-.32f,.32f,g+tone));
 a=mix(a,V(122,131,37),S(.1f,.92f,g+tone));
 return a;
}
Vertex coastBack(float u,float v){
 const auto& ps=coast;
 Rim r=rim(ps,u),ra=rim(ps,u-.0002f),rb=rim(ps,u+.0002f);
 V base=r.bottom,top=r.top;
 float h=mix(base.z,top.z,v);
 float f=S(.11f,1.1f,v);
 float blend=.58f*v+.42f*f;
 float frontBench=gate(base.x,-119,-26,20)*S(261,234,base.y);
 float bench=.36f*v+.12f*S(0,.17f,v)+.23f*S(.34f,.58f,v)+.29f*S(.62f,.99f,v);
 blend=mix(blend,bench,frontBench);
 V q=mix(base,top,blend);
 q.z=h;
 V tangent=norm(xy(mix(rb.bottom-ra.bottom,rb.top-ra.top,blend)));
 V radial={tangent.y,-tangent.x,0};
 float toe=quartzZone(q);
 float wall=gate(q.x,-114,-30,14);
 float rough=fb(q*.095f,4),micro=fb(q*.59f,3);
 float w=(1-S(.83f,.988f,v));
 float n=fb(q*.057f,3);
 // Eroded side gullies expose high spurs between the hanging vegetation.
 float ridge= 10.4f*pulse(q.x,-98,16)+4.7f*pulse(q.x,-79,8)
            -2.41f*pulse(q.x,-65,10)+3.04f*pulse(q.x,-49,5)
            +6.55f*pulse(q.x,-34,13)+2.63f*pulse(q.x,-28,6);
 float crest=17.1f+ridge+4.17f*fb(xy(q)*.056f,4)+1.68f*micro;
 crest=mix(crest,18.6f+5.9f*pulse(q.x,2.8f,11)+1.77f*rough+1.4f*micro,toe);
 if(q.x>15)crest+=S(15,40,q.x)*8;
 float lip=S(254,277,q.y)*S(6,15,q.x)*S(298,278,q.y);
 crest+=lip*10;
 crest+=2.3f*wall*pulse(q.x,-90,31)*fb(V(q.x*.41f,q.y*.11f,q.z*.077f),3);
 crest+=1.12f*toe*fb(V(q.x*.37f,q.y*.08f,q.z*.17f),3);
 float central=gate(q.x,-53,-17,11)*S(290,255,q.y);
 float point=gate(q.x,-36,-29,6.8f);
 float cutEdge=gate(q.x,-52,-47,7);

 float notch=17.8f+5.63f*point+2.49f*cutEdge+.89f*rough+1.39f*micro;
 crest=mix(crest,notch+.57f*atan_step(17.5f*rough),central);
 crest-=2.17f*pulse(q.x,-63,15);
 crest+=5.7f*pulse(q.x,-92,10.1f)+2.42f*pulse(q.x,-59,4.1f);
 crest+=2.27f*pulse(q.x,-101,13.f)+2.46f*pulse(q.x,-42,7.3f);
 crest-=1.83f*pulse(q.x,-75,16);
 crest+=1.43f*pulse(q.x,-75,18)*S(-.21f,.31f,n);
 float plant=S(crest-.88f,crest+.78f,h);
 float bare=blueFace(q+V(.71f*micro,0,1.18f*rough));
 plant*=1-bare*S(39.3f,31.74f,h);
 plant*=1-.81f*(pulse(q.x,-96,12)*pulse(h,25,10)+pulse(q.x,-61,4)*pulse(h,23,4))*S(-.48f,.08f,micro+rough);
 Fissure stone=rockgrain(q,toe,w);
 float front=weatherFront(q);
 Strata fault{};
 if(front>0)fault=schist(q,toe);
 if((q.y<281&&q.x>-127&&q.x<30)||q.x>23){
  Joint slabs=layeredRock(q,toe);
  float amount=gate(q.x,-115,21,16)*S(280,262,q.y);
  if(q.x>23)amount+=S(23,31,q.x)*.65f;
  stone.shift=mix(stone.shift,(1.32f*slabs.displacement+.41f*rough)*w,amount);
  stone.occlusion=mix(stone.occlusion,slabs.seam+.16f*slabs.grain,amount);
 }
 float cut=front*S(.93f,.27f,plant);
 stone.shift=mix(stone.shift,(1.03f*fault.lift+.71f*rough)*w,.78f*cut);
 stone.occlusion=mix(stone.occlusion,1-.43f*fault.channel-.33f*fault.cut-.16f*fault.granule,.74f*cut);
 float bulge=.39f*rough+1.4f*n-1.3f*fb(xy(q)*.061f,4);
 float folds=1.4f*fb(q*.32f,4,.67f)+.3f*fb(q*1.7f,3);
 // Two dark slots at the foot of the sea cliffs.
 float hollow=cave(q);
 float delta=bulge*w+mix(stone.shift,folds*(1-.85f*S(.88f,1,v)),plant);
 delta+=wall*(pulse(h,10,19)*2.67f-pulse(h,26,14)*.78f);
 delta-=hollow*12.66f;
 delta-=frontBench*2.19f*pulse(h,4.7f,6.2f)*pulse(q.x,-49,13);
 delta+=wall*(1.81f*pulse(h,beddingHeight(q),5.6f)-.69f*pulse(h,10.71f,2.16f));
 delta+=wall*1.48f*fb(V(q.x*.245f,q.y*.071f,q.z*.077f),4)*w;
 delta+=wall*.71f*atan_step(17*fb(V(q.x*.189f,q.y*.069f,q.z*.1f),3))*w;
 delta+=1.73f*pulse(q.x,-74,19)*pulse(h,8,12)*rough;
 // A taller spur projects over the dark channel, supported by oblique
 // slivers of bedrock. The lip is deliberately lower above the eastern bay.
 delta+=wall*1.8f*pulse(h,8.07f,6);
 delta-=wall*1.5f*pulse(h,2.02f,4.1f);
 delta+=2.38f*pulse(q.x,-36,8)*pulse(h,16,12);
 delta+=1.22f*pulse(q.x,-24,11)*pulse(h,9,12);
 delta-=1.73f*pulse(q.x,-13,2.4f)*pulse(h,6,13);
 delta+=frontBench*(.58f+1.01f*n)*S(20,10,h);
 delta-=frontBench*.35f*pulse(h,4.1f+rough,1.6f);
 delta+=frontBench*(pulse(q.x,-80,8)*2.58f+pulse(q.x,-38,5)*1.91f)*S(23,11,h);
 delta+=toe*.53f*atan_step(10*(h-8-.61f*q.x))*S(27,16,h);
 delta+=toe*3.57f*pulse(h,14,14)*pulse(q.x,3.5f,13);
 delta-=toe*1.39f*pulse(h,4,8)*pulse(q.x,12.5f,4);
 delta+=toe*2.05f*pulse(h,20,7)*pulse(q.x,4,5);
 delta+=2.41f*toe*pulse(h,4,8)*pulse(q.x,8,10);
 delta-=1.38f*toe*pulse(h,7,12)*pulse(q.x,17,4);
 delta+=1.17f*toe*atan_step(11*fb(V(q.x*.13f,q.y*.04f,q.z*.096f),3))*S(26,12,h);
 delta+=toe*(1.4f+.65f*rough)*pulse(h,5,21);
 if(q.x>15)delta+=S(15,38,q.x)*(2.f*rough+1.67f*n)*w;
 if(q.x<-20&&q.y<277)delta+=(.45f*fabsf(rough)+.42f*atan_step(25*n)+.29f*micro)*S(20,8,h);
 delta+=wall*.63f*pulse(h,15.21f+.7f*rough,1.46f);
 delta+=(S(.6f,0.f,v)*1.32f-.71f*pulse(h,1,3));
 // Broad shelves on the sunward wall and the steeper crag in its shade.
 float ferric=beddingHeight(q)+.41f*rough+.21f*micro;
 delta+=frontBench*(.83f*atan_step(6.72f*(h-ferric))+.42f)*pulse(h,14,8);
 delta+=frontBench*(.76f*rough+.44f*micro+.59f*n)*S(11,1,h);
 delta-=frontBench*1.87f*pulse(q.x,-80,4)*pulse(h,4.3f,7.6f);
 delta+=frontBench*(1.4f*n+.91f*rough+1.28f*micro)*S(7,2,h);
 delta+=frontBench*(2.57f*pulse(q.x,-80,8.7f)+1.38f*pulse(q.x,-88,4.3f))*pulse(h,10.4f,9.2f);
 delta-=frontBench*1.24f*pulse(h,5.7f,4.6f);
 delta-=toe*3.21f*pulse(q.x,8.7f,19.4f)*pulse(h,6.7f,8.6f);
 delta+=toe*1.52f*pulse(h,18.8f,6.4f);
 delta+=bare*(.86f+1.57f*rough+.64f*micro)*w;
 delta+=front*1.41f*fb(V(q.x*.19f,q.y*.037f,q.z*.091f),3)*plant*w;
 delta-=front*3.38f*pulse(q.x,-70.6f,8.3f)*pulse(h,26.3f,14.1f)*plant;
 delta+=front*2.59f*pulse(q.x,-58.7f,8.4f)*pulse(h,27.1f,12.2f)*plant;
 V pos=q+radial*delta;
 pos+=tangent*((.14f*micro+.37f*n)*w);
 pos.z+=.30f*plant*fb(q*.8f,3)+.43f*rough+.28f*micro*w;
 float mottled=fb(q*.202f,4);
 V rock=mix(V(175,127,79),V(231,185,135),S(-.47f,.2f,mottled+.21f*fault.colour));
 float band=.89f*bell((q.z-(14.53f-.029f*(q.x+74)+.52f*rough))/1.54f);
 rock=mix(rock,V(230,152,66),band*wall);
 rock=mix(rock,V(131,135,136),toe*(.91f+.19f*n));
 rock*=stone.occlusion*(1+.17f*micro+.095f*rough+.09f*n);
 float wet=S(2.51f+n+.49f*micro,-.56f,q.z);
 rock=mix(rock,V(126,70,34)*(.85f+.54f*micro+.37f*rough),wet);
 rock*=1.f-.96f*sat(hollow*1.62f);
 rock*=1.f-.59f*bare;
 rock+=V(23,12,5)*cut*(fault.albedo-.42f);
 float green=1.36f*pulse(q.x,-24,38)*S(23,33,h)+1.64f*pulse(q.x,-61,15)*S(24,32,h);
 green+=.89f*pulse(q.x,-91,21)*S(28,39,h)-.38f*pulse(q.x,-43,15)*pulse(h,27,7);
 V brush=scrubColor(q,green-.21f);
 float crack=fb(V(q.x*.29f,q.y*.081f,q.z*.084f),4);
 brush*=.76f+.33f*micro+.31f*rough+.15f*n+.14f*fb(q*2.29f,2)+.48f*crack;
 brush*=1-.36f*S(-.3f,-.69f,crack);
 brush*=1-.44f*pulse(q.x,-73.5f,12)*pulse(h,25,14);
 if(q.x>-8&&q.y>304)brush=mix(brush,V(192,121,52)*(1+.22f*rough+.29f*micro),.76f);
 float crevice=gate(q.x,1,30,15)*gate(q.y,281,316,26);
 V c=mix(rock,brush,plant);
 c*=1-.53f*crevice;
 return {pos,c,(q.x>6&&q.y>285)?GRANITE:plant>.5f?SHRUB:CLIFF};
}
#include "walls.hpp"
#include "north.hpp"
// The lantern stands on a graded platform above the brush. Build the cut
// and the asphalt from one continuous elevation function.
namespace Terrace {
 inline float grade(float x,float y){
  return 38.38f+.96f*S(-47,-73,x)-.52f*S(-38,-12,x)+.004f*(y-283);
 }
 inline float edge(float x){
  return 280.69f-.91f*S(-53,-74,x)+8.93f*S(-43,-12,x);
 }
 inline float extent(float x){
  return 16.36f+3.69f*pulse(x,-42,16)-9.16f*S(-54,-84,x)-5.08f*S(-34,-12,x);
 }
 inline float corridor(V p){
  float y=edge(p.x);
  return gate(p.y,y,y+extent(p.x),3.61f)*gate(p.x,-82,-13,4);
 }
}
void terrain(Scene& s){
 const int N=2680,M=332;
 s.grid(N,M,[](float u,float v,int,int){return bluff(u,v);});
 // The lighthouse apron and plateau are continuous with the lip.
 s.grid(N,134,[](float u,float v,int,int){
  auto a=bluff(u,1.f);
  // Beyond the saddle the second peninsula turns back to the north.
  // Its upper contours retreat into a lower centre behind the shoulder.
  float inlet=gate(u*coast.size(),23.14f,29.41f,1.57f);
  float eastern=inlet*S(.97f,.47f,v);
  V core=mix(V(-55,312,37.1f),V(5,351,27.1f),eastern);
  V p=mix(a.p,core,v);
  float perturb=fb(p*.16f,4)+.35f*fb(p*.87f,3);
  float clearing=S(-57,-50,p.x)*S(-20,-30,p.x)*S(274,285,p.y)*S(312,304,p.y);
  p.z+=S(0,.47f,v)*(1.f-clearing)*perturb;
  p.z=mix(p.z,37.74f,clearing);
  p.z=mix(p.z,Terrace::grade(p.x,p.y)-.14f,Terrace::corridor(p));
  V c=scrubColor(p,-.07f)*(.79f+.31f*perturb+.17f*fb(p*1.52f,2));
  float scarp=S(14,23,p.x)*S(350,318,p.y)*inlet;
  V soil=V(197,127,51)*(.91f+.31f*perturb+.17f*fb(p*.54f,3));
  V material=mix(mix(a.col,c,S(0,.02f,v)),soil,scarp);
  return Vertex{p,material,scarp>.39f?SANDSTONE:HILLS};
 });
}
