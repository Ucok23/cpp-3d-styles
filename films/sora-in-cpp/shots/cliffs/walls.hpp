#pragma once
#include "fault.hpp"
// The headland exposes a near-vertical sandstone cut at the west end, a
// detached bench in the middle and tilted pale quartz beds at the east end.
// The crest, bench and wave-cut platform do not have concentric contours.
// Control elevations are in metres, ordered around the headland.
namespace Headland {
 struct Section {V tide,bench,edge;};
 constexpr int start=2;
 constexpr Section shape[]={
  {{-133,251,4},{-129,253,14},{-128,253,25}},
  {{-118,222,5.1},{-118,225,15},{-119,232,25}},
  {{-108,219,6.8},{-108,224,16},{-109,231,26}},
  {{-98,219,6.3},{-99,226,17.8},{-99,232,28.6}},
  {{-92,218,5.7},{-92,224,18.6},{-91,230,33.5}},
  {{-81,215,7.9},{-81,221.8,16},{-83,230,24}},
  {{-74,215,5.3},{-74,225,14.9},{-74,232,18}},
  {{-64,216,6.1},{-65,228,13.4},{-64,232,16.5}},
  {{-54,218,7.7},{-55,230,14.4},{-55,234,17.1}},
  {{-48,223,6.2},{-48,232,14},{-47,235,20}},
  {{-40,224,6.5},{-40,234,14.9},{-40,237,18.7}},
  {{-32,224,5.3},{-32,236,16.7},{-32,239,25}},
  {{-23,224,6.3},{-23,240,15.1},{-23,242,23.1}},
  {{-12,222,5.1},{-13,245,13.6},{-12,249,16.9}},
  {{.6,217,6.7},{-3,240,14.8},{1,258,24.3}},
  {{11,216,6.5},{8,242,14.8},{10,255,20.6}},
  {{17,228,6.5},{16,248,14.4},{15,258,17.9}},
  {{24,241,5.2},{21,258,11.8},{19,262,16.2}},
  {{27,257,5.4},{22,267,10.6},{17,276,15.8}},
  {{23,272,5},{16,285,12},{11,291,19}},
  {{13,292,5},{7,299,13},{2,303,20}},
  {{17,301,6},{10,308,15},{7,311,21}}
 };
 inline Section section(float d){
  constexpr int n=sizeof(shape)/sizeof(Section);
  int i=int(d);
  const auto &a=shape[std::max(0,i-1)],&b=shape[i],&c=shape[std::min(n-1,i+1)],&e=shape[std::min(n-1,i+2)];
  return {spline(a.tide,b.tide,c.tide,e.tide,d-i),spline(a.bench,b.bench,c.bench,e.bench,d-i),spline(a.edge,b.edge,c.edge,e.edge,d-i)};
 }
 inline V ramp(V a,V b,float z,float ease=.14f){
  float u=sat((z-a.z)/(b.z-a.z));
  V q=mix(a,b,mix(u,cubic(u),ease));q.z=z;return q;
 }
 inline float angular(float x,float length){
  return (1.f-sat(fabsf(x)/length))*atan_step(x*15.8f);
 }
 struct Cleavage {
  float relief,split,side,tint,gouge,step;
 };
 struct Chunk {float lift,chasm,rim,color,balance;};
 // Weathered joints in the west face separate irregular blocks. Each
 // block has independent tilt, oxidisation and resistance to spalling.
 inline Chunk blocks(float u,float v,float size,u32 seed){
  u/=size;v/=size;
  int iu=int(floorf(u)),iv=int(floorf(v));
  float d0=100,d1=100,dx=0,dy=0;
  u32 which=0;
  for(int i=iu-1;i<=iu+1;i++)for(int j=iv-1;j<=iv+1;j++){
   u32 k=(u32(i)*67343u+u32(j)*3761u)^seed;
   float x=i+.08f+.84f*randf(k)-u,y=j+.08f+.84f*randf(k+151)-v;
   float d=x*x+y*y;
   if(d<d0){d1=d0;d0=d;which=k;dx=x;dy=y;}else if(d<d1)d1=d;
  }
  float slope=(randf(which+432)-.5f)*dx+(randf(which+8431)-.5f)*dy;
  float balance=randf(which+261);
  float gap=(sqrtf(d1)-sqrtf(d0))*size;
  float sharp=1-sat(gap/.47f);
  float bevel=1-sat(gap/(.39f+.74f*balance));
  float fc=randf(which+78);
  return {(.87f*fc+.78f*slope-.43f)*size*.17f-.41f*bevel,sharp,bevel-sharp,randf(which+819),balance};
 }
 inline Cleavage stone(V p,float quartz,float warmth){
  float x=p.x,y=p.y,z=p.z;
  float turn=fb(V(x*.092f,.031f*y,z*.048f),3);
  float grain=fb(p*.42f,3),rough=fb(p*.13f,3);
  float cobble=fb(p*1.22f,3);
  float slip=.31f*grain+.052f*cobble;
  float vertical=fb(V(x*.071f,.034f*y,z*.018f),3);
  float w=1-quartz;
  float xwest=x+.12f*z+.04f*y+3.49f*vertical+1.96f*rough+slip;
  float westPart=x-1.14f*z+.027f*y+3.4f*turn+2.31f*rough+slip;
  float xeast=x-.21f*z+.061f*y+.76f*vertical+.38f*turn+.24f*grain+.049f*cobble;
  float eastPart=x+1.21f*z+.26f*y+.37f*turn+.13f*grain+.076f*cobble;
  // The coordinates are interpolated only within the older eroded fault.
  // Joint networks on opposite sides are independently formed.
  float a=quartz>.5f?xeast:xwest;
  float b=quartz>.5f?eastPart:westPart;
  JointLine oblique=strike(b,7.81f,675,.91f);
  JointLine bed=strike(z+.128f*x-.036f*y+.61f*turn+.17f*grain,5.3f,1793,.73f);
  float shear=.38f*angular(oblique.distance,5.1f)+.24f*angular(bed.distance,3.1f);
  float cutAxis=a+shear;
  JointLine large=strike(cutAxis,4.69f,31731,.86f);
  JointLine medium=strike(cutAxis+.17f*angular(large.distance,3.31f)+.12f*cobble,1.64f,427+u32(28*oblique.tag),.91f);
  JointLine detail=strike(b+.19f*angular(large.distance,3.31f),1.93f,6318+u32(18*large.tag),.71f);
  float A=large.distance/large.breadth,B=oblique.distance/oblique.breadth;
  float C=bed.distance/bed.breadth,D=medium.distance/medium.breadth,E=detail.distance/detail.breadth;
  float ext=S(-.36f,.49f,turn+.71f*rough+.33f*grain);
  float old=S(-.71f,.24f,vertical+.39f*rough);
  float bold=(.38f+.47f*old+.22f*quartz);
  float small=(.33f+.68f*ext+.21f*quartz);
  float slit=bell(A/(.38f+.22f*quartz))*bold;
  float cross=bell(B/(.27f+.23f*quartz))*(1-.59f*old);
  float ledge=bell(C/.31f)*(.57f+.21f*old)*(1-.71f*quartz);
  float subsidiary=bell(D/.19f)*small;
  float chip=bell(E/.22f)*(.89f-.73f*ext);
  float aligned=.63f*angular(A,3.9f)*bold-.37f*angular(B,5.1f)+.38f*angular(C,3.11f)*w;
  float role=aligned+.21f*angular(D,1.3f)*small;
  float damage=slit+.84f*cross+.46f*ledge+.38f*subsidiary+.37f*chip;
  float relief=1.15f*role-.98f*damage+.23f*turn+.19f*rough+.093f*grain+.036f*cobble;
  float accent=bell((A-.44f)/.51f)*bold+bell((B+.29f)/.41f)*(1-.7f*old)+.37f*bell((D-.24f)/.21f);
  float tint=.51f*large.tag+.39f*medium.tag+.18f*oblique.tag+.24f*turn+.077f*rough;
  float angle=.38f*z+.074f*y;
  float band=fb(V(.064f*x,.026f*y,.077f*z),4);
  float xx=x+.35f*z+.69f*rough+1.12f*vertical+.092f*grain;
  float zz=z-.17f*x+.071f*y+.71f*turn+.47f*rough+.12f*grain;
  Chunk broken=blocks(xx,zz,5.53f,62189u);
  Chunk fragment=blocks(xx-.21f*z+1.91f*band,zz+.94f*band,2.61f,85947u);
  float intense=S(-.37f,.64f,band+.63f*turn+.41f*grain);
  float angularity=.39f+.47f*intense+.17f*fragment.balance;
  float ragged=broken.lift*angularity+.41f*fragment.lift+.37f*rough+.24f*fabsf(grain)
              +.19f*grain+.13f*cobble+.43f*atan_step(13*turn)+.34f*atan_step(21*rough);
  float local=sat(.23f+.21f*turn+.31f*band+.23f*grain);
  float torn=sat(.72f*broken.chasm*angularity+.49f*fragment.chasm*intense+.43f*damage*local);
  float ex=sat(.34f*broken.rim+.61f*fragment.rim+.37f*accent);
  float localHue=.38f*broken.color+.41f*fragment.color+.21f*tint;
  float cliffs=mix(ragged,relief,.093f+.31f*local);
  float quartzFace=.67f*relief+.49f*ragged+.086f*cobble;
  return {mix(cliffs,quartzFace,quartz),mix(torn,sat(.78f*damage+.36f*torn),quartz),mix(ex,accent,quartz),mix(localHue,tint,quartz),sat(slit+cross),role};
 }
 inline float aperture(float x,float z,float center,float span,float ceiling,float grade,float rough){
  float gap=(x-center)+grade*z+.76f*rough+.63f*atan_step(7.2f*rough);
  float top=ceiling-ceiling*.74f*std::abs(gap)/span+1.01f*rough;
  float edge=(span-.23f*z)-fabsf(gap);
  return S(-1.91f,1.94f,std::min(edge,top-z));
 }
 inline Vertex wall(float u,float v){
  float plane=u*coast.size();
  if(plane<start||plane>23)return coastBack(u,v);
  float strength=S(2,3.38f,plane)*S(23,20.9f,plane);
  Section k=section(plane-start);
  Rim r=rim(coast,u);
  float z=mix(r.bottom.z,r.top.z,v);
  float cap=S(.89f,1.f,v);
  float toe=quartzZone(k.edge);
  V mid=mix(k.edge,r.top,.47f);
  mid.y-=13.3f*gate(k.edge.x,-110,-14,22)*S(-89,-68,k.edge.x);
  mid.y=max(k.edge.y+2.86f,mid.y);
  mid.x-=.56f;
  V q;
  if(z<k.tide.z)q=ramp(r.bottom,k.tide,z,.48f);
  else if(z<k.bench.z)q=ramp(k.tide,k.bench,z,.083f);
  else if(z<k.edge.z)q=ramp(k.bench,k.edge,z,.16f);
  else if(z<mid.z)q=ramp(k.edge,mid,z,.16f);
  else q=ramp(mid,r.top,z,.09f);
  float east=S(16,20.7f,plane);
  V radial=norm(V(east,-1.f+east*.94f,0));
  V tangent={-radial.y,radial.x,0};
  float quartz=quartzZone(q);
  float west=gate(q.x,-118,-23,13);
  float h=q.z,x=q.x;
  float micro=fb(q*.83f,3),small=fb(q*.34f,3);
  float rough=fb(q*.111f,4),broad=fb(q*.062f,3);
  float rain=fb(V(.29f*x,.062f*q.y,.096f*h),3);
  float crest=k.edge.z+.83f*small+1.47f*rough+.53f*micro+.91f*rain;
  crest+=2.62f*pulse(x,-96,7)*rain;
  crest-=1.12f*pulse(x,-67,8)+1.66f*pulse(x,-13,7);
  crest+=2.61f*pulse(x,-59,3.37f)+2.76f*pulse(x,-36,5.1f);
  float bare=blueFace(q+V(.71f*micro,0,1.18f*rough));
  bare=max(bare,S(2.f,7.8f,x+.27f*(h-23)+.47f*small)*S(293,262,q.y)*S(8,13,h));
  bare=max(bare,S(12,16,x)*S(12,14,h));
  float apron=S(242,263,q.y)*S(23.3f,27.6f,h+2.11f*rain+1.31f*small)*S(-5,5,x);
  bare*=1-.93f*apron;
  float leaf=S(crest-.41f,crest+.46f,h)*(1-bare*S(39.2f,34.8f,h));
  float crown=pulse(x+.18f*h,-89.3f,9.3f)*S(17,25,h)+pulse(x,-84,12)*S(19,24,h);
  leaf*=1-.37f*sat(crown)*S(35,30,h);
  float brown=gate(x,-114,-103,7)*S(20,25.4f,h+2.87f*rain+1.67f*small);
  leaf=max(leaf,brown);
  float iron=k.bench.z+.61f*rough+.29f*rain+.21f*micro;
  float bright=gate(x,-109,-18,9);
  float tide=2.64f+.33f*rain+.37f*small;
  float wet=S(tide+1.33f,tide-.71f,h);
  Cleavage block=stone(q,quartz,west);
  float gapA=aperture(x,h,-48.21f,6.67f,9.29f,-.15f,rough+.46f*small);
  float gapB=aperture(x,h,-99.71f,6.02f,7.43f,.56f,rough+.43f*rain);
  float cave=max(gapA,gapB);
  float lift=block.relief*(1.34f+.21f*quartz);
  auto joint=Bedding::measure(q,quartz);
  float fractured=gate(x,-111,9,11)*gate(h,3,24,8);
  lift=mix(lift,1.17f*joint.relief+.31f*block.relief,(.44f+.31f*quartz)*fractured);
  // A diagonal break in the west wall drops towards the smaller opening.
  // The slab above this break is pale stone with an unlit underside.
  float breakLine=h+.49f*(x+104.f)-9.13f+.49f*rain+.29f*small;
  float lip=gate(x,-113,-97,4.1f)*gate(h,4,17,2.7f);
  float chip=atan_step(breakLine*6.1f)*pulse(breakLine,0,6.7f);
  lift+=lip*(1.81f*chip-1.97f*pulse(breakLine,-.44f,1.03f));
  lift+=1.63f*pulse(x-.16f*h,-108.f,7.2f)*pulse(h,12,8.7f);
  lift-=1.71f*pulse(x+.41f*h,-94.f,1.91f)*pulse(h,14,10);
  lift-=2.91f*gate(x,-103,-94,7)*pulse(h+1.17f*small,23.7f,2.41f);
  // A slipped wedge sits proud of the bedding immediately west of the arch.
  float ridge=pulse(h,10,12)*pulse(x-.31f*h,-85.6f,7.2f);
  float edge=x-.35f*h+85.7f+.49f*rough;
  float planeCut=angular(edge,7.49f)*pulse(h,9,10);
  lift+=2.57f*ridge+1.29f*planeCut;
  lift-=1.27f*pulse(x+.71f*h,-87.7f,1.26f)*pulse(h,11,8);
  lift+=1.41f*pulse(h,9.3f,11)*pulse(x,-61,9.81f);
  lift-=1.29f*pulse(x-.71f*h,-67.1f,1.61f)*pulse(h,11,6);
  float capBand=bell((h-iron)/1.42f);
  float shelf=atan_step((h-iron)*8)*pulse(h,iron,3.31f);
  lift+=bright*(.28f*shelf+.079f*capBand);
  lift+=1.39f*pulse(x,-92,11)*pulse(h,26,8)+1.53f*pulse(x,-48,5)*pulse(h,18,5);
  lift-=1.69f*pulse(x,-90,8)*pulse(h,22,1.91f);
  lift+=.94f*pulse(h,21,6)*pulse(x,-34,7.3f);
  float blockTip=x-.17f*h+36+.43f*small;
  lift+=1.53f*angular(blockTip,3.23f)*pulse(h,21,6);
  lift-=1.71f*pulse(blockTip,2.79f,1.16f)*pulse(h,22,5);
  lift+=.67f*angular(x-.71f*h+37,7.9f)*pulse(h,12,8);
  lift+=1.39f*pulse(x,-25,11)*pulse(h,9,6);
  lift-=1.45f*pulse(x-1.87f*h,-54.7f,3.39f)*pulse(h,14.8f,4.71f);
  lift-=1.08f*pulse(x+1.34f*h,-31.2f,2.03f)*pulse(h,13.1f,5.7f);
  lift+=1.91f*pulse(x,-45,3.97f)*pulse(h,15.5f,3.1f);
  lift-=1.37f*pulse(x-1.83f*h,-116.2f,2.77f)*pulse(h,11.31f,7.23f);
  lift-=1.02f*pulse(x-.19f*h,-16,1.77f)*pulse(h,9,11);
  // A pale vein climbs obliquely over the nose. The jointed eastern slabs
  // step seaward and the weathered surface above retreats under the brush.
  float fault=x-.36f*h+.07f*(q.y-236)+.36f*rough+.14f*small;
  float stepped=pulse(h,14,19)*quartz;
  lift+=stepped*(1.08f*angular(fault+5,7.33f)+1.39f*angular(fault-6,10.21f)
                -.77f*angular(x+1.07f*h-22.83f,8.49f)+.61f*angular(fault+10,3.39f));
  lift+=1.15f*quartz*pulse(h,18,7)+1.44f*pulse(x,3,7)*pulse(h,20,6);
  lift-=1.57f*quartz*pulse(h,5.9f,5.1f);
  lift+=1.61f*bare*(.37f+.61f*rough+.27f*small);
  // The lower splash zone is undercut between tooth-like wet ribs.
  lift+=S(7.61f,1.1f,h)*(.74f*small+1.32f*rough+1.26f*rain+1.41f*broad+.53f*micro);
  lift-=.83f*west*pulse(h,tide,1.6f);
  lift+=(.89f*broad+.61f*rough+.47f*rain)*(.73f+.19f*west);
  lift-=cave*10.3f;
  float lobe=fb(V(.31f*x,.091f*q.y,.15f*h),4);
  float leafStep=fb(V(.143f*x,.071f*q.y,.057f*h),3);
  float greenery=.78f*lobe+.71f*rough+.37f*small+.29f*micro+.71f*leafStep;
  greenery+=.51f*angular(leafStep,1.12f)+.21f*angular(lobe,.83f);
  greenery-=3.81f*pulse(x,-72,9)*pulse(h,26,12)+2.23f*pulse(x,-47,5)*pulse(h,26,10);
  greenery+=2.43f*pulse(x,-58,14)*pulse(h,29,9);
  float delta=mix(lift,greenery,leaf)*(1-cap);
  V pos=q+radial*delta+tangent*((.17f*small+.19f*rain+.31f*leaf*lobe)*(1-cap));
  pos.z+=.23f*rough+.12f*micro+.21f*leaf*small;
  V dry=mix(V(195,145,84),V(234,195,142),sat(.17f+.91f*block.tint+.31f*rough));
  dry+=V(9,6,0)*block.side;
  dry+=V(7,14,11)*west;
  float amber=pulse(h,21,12)*pulse(x,-93,18)+pulse(h,19,9)*pulse(x,-31,21);
  dry+=V(21,-1,-19)*sat(amber);
  float oxides=sat(.89f*capBand+.28f*pulse(h,iron,3.61f))*bright;
  dry=mix(dry,V(243,164,49)*(.97f+.13f*small+.11f*rough),oxides);
  float neutral=sat(.51f+.21f*rough+.61f*rain+.27f*block.tint);
  V warm=mix(V(150,145,136),V(229,206,175),neutral);
  float blue=S(8.5f,15.9f,x)*S(18,6,h)+.98f*bare;
  V schist=mix(warm,V(81,94,104),sat(blue));
  schist+=V(28,14,3)*block.side;
  V stone=mix(dry,schist,sat(max(quartz,blue)));
  stone=mix(stone,V(81,93,103)*(.81f+.29f*small+.43f*rough),sat(bare*.93f));
  float ghost=pulse(x-.38f*h,-15.13f,5.37f)*pulse(h,12,11);
  stone=mix(stone,V(98,112,121),ghost*.96f);
  stone*=1.f-(.47f+.16f*quartz)*block.split;
  stone*=1.f-.71f*lip*pulse(breakLine,-.66f,1.03f);
  stone+=V(14,17,24)*lip*S(-.11f,1.43f,breakLine);
  float orange=pulse(x,-34,9)*pulse(h,20,6)+pulse(x,-93,8)*pulse(h,28,6);
  stone+=V(17,4,-31)*orange;
  float recess=pulse(x-.33f*h,-83.4f,2.73f)*pulse(h,10,7.28f);
  stone*=1-.53f*recess-.42f*pulse(h,21.3f,2.31f)*pulse(x,-90,6.88f);
  stone*=1-.37f*pulse(x-1.87f*h,-54.7f,3.39f)*pulse(h,14.8f,4.71f);
  float front=pulse(x,-3.4f,13)*quartz*S(10,3,h);
  stone=mix(stone,V(154,102,51)*(.98f+.34f*rough+.41f*small-.79f*block.split),front*.86f);
  stone*=1+.087f*micro+.041f*small+.076f*rain;
  V ironstone=mix(V(68,42,19),V(175,91,33),sat(.39f+.73f*rough+.61f*rain+.43f*small));
  ironstone*=1+.27f*micro+.19f*rough-.74f*block.split;
  stone=mix(stone,ironstone,wet);
  stone*=1.f-.98f*S(.17f,.69f,cave);
  stone*=1-.61f*pulse(x+.19f*h,-108.4f,1.79f)*pulse(h,8,2.69f);
  stone*=1.f-.34f*bell((h-2.13f+.37f*small)/.64f);
  float fresh=spot(q,-27,269,34,37)+1.48f*spot(q,-59,245,13,18)+.82f*spot(q,-88,257,22,21);
  float live=S(22,35,h+.87f*rough+4.27f*leafStep);
  float green=S(.43f,.97f,fresh+.31f*live+.38f*lobe+.18f*small);
  V brush=mix(V(96,50,31),V(142,109,51),live);
  brush=mix(brush,V(115,137,28),green);
  brush=mix(brush,V(175,91,31),sat(.76f*pulse(x,-103,19)+.81f*pulse(x,-8,7)*pulse(h,25,9)));
  brush*=.76f+.26f*lobe+.24f*rain+.17f*rough+.31f*micro+.16f*small;
  brush+=V(25,13,4)*S(-81,-104,x)*S(31,21,h);
  brush*=1-.42f*pulse(x,-73,10)*pulse(h,26,11);
  brush*=1-.35f*S(-.23f,-.61f,leafStep);
  Vertex result{pos,mix(stone,brush,leaf),leaf>.44f?CANOPY:BEDS};
  if(strength<1||cap>0){
   Vertex back=coastBack(u,v);
   float t=1-strength*(1-cap);
   result.p=mix(pos,back.p,t);result.col=mix(result.col,back.col,t);
   if(t>.5f)result.mat=back.mat;
  }
  return result;
 }
}
