#pragma once
#include "geometry.hpp"
#include "coastLight.hpp"
// Mineral veins and chips live in object space. A weathered cap and an iron
// band cross the older laminae. The exposed eastern cleavage set is steeper.
inline V weatherStone(V p,V c,float pixel,float t,u32 mat){
 float x=p.x,y=p.y,z=p.z;
 float k=fb(p*.171f,4),a=fb(p*.72f,3),b=fb(p*1.86f,3);
 float detail=S(.69f,.08f,pixel);
 float quartz=quartzZone(p);
 float surface=dot(c,V(.26f,.64f,.10f));
 float block=fb(p*.093f+V(8),3);
 float angle=x*.82f-z*.57f-y*.14f+.91f*k+1.66f*block+.16f*a;
 float joint=x*.57f+z*.71f-.12f*y+.71f*k+2.8f*block+.15f*a;
 float inset=.3f*floorf(joint*.316f);
 float l1=ridges(angle*.51f+.28f*block+inset);
 float l2=ridges(.179f*joint+.12f*a+floorf(angle*.114f)*.21f);
 float fracture=(.18f+.79f*S(-.49f,.31f,k+.39f*a))*bell(l1*13.f)
                +(.15f+.61f*S(.26f,-.18f,block))*bell(l2*20.f);
 float trace=bell(ridges(angle*.463f+.44f*b+.33f*a)*10.f);
 float specks=bell(ridges(.28f*x-.17f*y+.31f*z+.29f*k+.18f*a)*15);
 float fleck=1+.23f*a+.17f*b-.26f*trace-.19f*specks;
 if(mat==CLIFF||mat==GRANITE||mat==PASTURE){
  // Bright quartz and ochre ledges are partially shaded by the scrub fringe.
  float body=S(10,67,c.x)*S(2.06f,6.6f,z);
  float west=gate(x,-124,-14,9)*S(278,251,y);
  float bedline=beddingHeight(p)+.41f*block+.37f*a+.17f*b;
  float exposed=west*body*(.20f+.17f*S(-.31f,.51f,block));
  c=mix(c,V(224,182,124)*(.93f+.14f*a+.13f*k),exposed*(1-.74f*quartz));
  float plateau=gate(x,-77,-21,15)*west*gate(z,4.4f,12.2f,5.f);
  c=mix(c,V(218,174,123)*(.97f+.11f*k+.15f*a+.061f*b),.34f*plateau);
  float rain=fb(V(x*.46f,.079f*y,.127f*z),3);
  float seamBed=bell((z-bedline-.46f*rain)/(1.83f+.37f*a));
  c=mix(c,V(242,165,63)*(1+.129f*k+.11f*a+.17f*b+.17f*rain),west*seamBed*.85f);
  c*=1-sat(bell((z-bedline-1.2f)/.47f)*west*.25f);
  c+=V(21,12,-2)*west*body;
  Joint detailJoint=layeredRock(p,quartz);
  float strip=x-.71f*z+7.86f+1.32f*block+.83f*k;
  float seam=S(-13,-2,strip)*S(10,1,strip);
  float light=sat(.17f+.7f*seam+.27f*detailJoint.flank);
  c+=V(63,43,24)*(quartz*light*S(1,10,z));
  float below=quartz*gate(z,1.3f,12.5f,3.1f);
  float westLight=1-S(4.1f,13.9f,x-.56f*z+.41f*k);
  c+=V(49,27,7)*(below*westLight*sat(.69f+.21f*k+.51f*detailJoint.flank));
  c+=V(21,14,3)*(quartz*seam*(.61f+.39f*a));
  c*=1-.027f*west;
  c+=V(25,23,21)*(detailJoint.grain*sat(.36f+quartz));
  c+=V(57,35,11)*(quartz*detailJoint.grain*light);
  float regional=weatherFront(p);
  if(regional>.001f){
   Strata s=schist(p,quartz);
   float broken=sat(.63f+s.colour*.31f+.41f*k+.49f*b);
   float bold=sat(.51f+.36f*quartz+.33f*broken);
   float sharp=bell(ridges((x+.123f*y-.81f*z+.62f*k+.34f*a)*.429f)*12.3f);
   float splinter=bell(ridges((x-.19f*y+.48f*z+.53f*rain+.38f*k)*.516f)*13.41f);
   float blockout=sat(.36f+.71f*s.colour+.43f*a);
   float cut=sat(.97f*s.channel+.99f*s.cut+.81f*s.granule+.32f*sharp*blockout+.42f*splinter*(1-blockout))*bold;
   float silicate=S(3,14,z+.79f*a)*quartz;
   float iron=sat(.42f+1.33f*rain-.16f*k);
   float highlight=light*silicate*s.vein;
   float plane=sat(.39f+.36f*light+.33f*s.albedo);
   float dry=west*gate(z,3.1f,25.1f,4.6f);
   V mineral=mix(V(141,140,132),V(215,168,102),s.albedo);
   c=mix(c,mineral*(.87f+.24f*a+.17f*k),.17f*dry);
   c+=V(37,27,11)*s.colour*dry;
   c+=V(33,24,11)*iron*seamBed*west;
   c+=V(58,37,26)*silicate*plane;
   c+=V(11,13,14)*dry*sat(1.37f*s.colour);
   c+=V(29,24,19)*s.vein*dry;
   c+=V(14,5,-7)*below;
   c+=V(97,67,31)*highlight;
   c*=1-.88f*cut*regional;
   c*=1+.17f*sat(regional)*atan_step(12.37f*rain);
   c+=V(18,9,3)*dry*S(.23f,.46f,rain);
   float open=gate(z,7,19,4)*S(4.8f,13.f,x+.2f*z+.97f*rain)*quartz;
   c=mix(c,V(52,68,75)*(.72f+.39f*a+.26f*k+.21f*block-.51f*cut),open*.71f);
   c*=1-.18f*regional*sat(detailJoint.cut);
   c*=1+.19f*(s.colour-.52f)*regional+.13f*b;
   // Dark iron and pale cap alternate along the tilted face of the schist.
   float basalt=S(11.5f,2.14f,z+1.19f*rain+1.46f*k)*quartz;
   V dark=mix(V(42,51,43),V(137,90,41),sat(.41f+.49f*rain-.043f*(x-7)));
   c=mix(c,dark*(.76f+.31f*a+.24f*k+.47f*s.colour-.68f*cut),basalt*.77f);
   float flank=blueFace(p);
   V concealed=V(64,76,86)*(.84f+.36f*block+.27f*k+.21f*b-.51f*cut+.24f*s.colour);
   c=mix(c,concealed,flank*.88f);
   float bright=quartz*pulse(z,22,9)*S(4.5f,.67f,x-.21f*k);
   c+=V(63,46,28)*bright*(1-.87f*cut);
   float gold=west*S(20,31,z)*gate(x,-111,-83,11);
   c+=V(68,23,3)*gold*(.74f+.46f*s.albedo+.16f*b);
   c+=V(54,16,-8)*west*pulse(z,21,11)*pulse(x,-36,11)*sat(.93f+.21f*k+.41f*b-.39f*cut);
   float recess=bell((x+14.2f-.19f*(z-12)+.57f*a+1.11f*block)/2.32f)*pulse(z,11,18);
   c*=1-.53f*recess;
  }
  c+=V(27,16,3)*below*westLight*S(-.21f,.5f,k);
  float stain=S(4.42f,1.77f,z+.36f*a+.49f*block);
  c+=V(21,9,2)*stain*quartz;
  c*=1-.37f*bell((z-2.4f+.27f*a+.31f*block)/.66f)*S(263,224,y);
  c*=1-.51f*bell((x+51.22f-.17f*z+.31f*k)/4.41f)*S(8,.9f,z)*west;
  c*=1-(.23f+.19f*quartz)*sat(fracture);
  c*=1-.57f*bell((x+13.1f+.086f*(z-11)+.72f*k)/.86f)*S(270,252,y)*pulse(z,8,18);
  c*=mix(1.f,fleck,.49f*detail);
  // Warm bounce and shadow at the back of the cleft.
  if(mat==GRANITE){
   float sun=S(24,43,x)*S(4,20,z+.19f*(y-305)+5*k);
   c=mix(c,V(246,180,103)*(1+.2f*a+.12f*block),.49f*sun);
   c+=V(99,49,8)*pulse(z,29,13)*S(48,29,x)*S(5,24,x)*(.91f+.21f*a);
   c+=V(37,21,3)*sun*sat(.79f+a+.7f*k);
   float groove=x+.61f*z-45.5f+.089f*(y-305)+1.49f*k+.58f*a;
   float recess=bell(groove/4.13f)*pulse(z,22,13);
   c*=1-.66f*recess;
   c+=V(73,34,6)*gate(x,21,38,14)*pulse(z,28,8)*sat(.51f+.49f*k+.31f*a);
   float dark=gate(x,12,38,12)*S(14,2,z);
   c*=1-.54f*dark;
   float slope=gate(x,32,52,12)*gate(z,4,17,8);
   float schism=x-.63f*z+.24f*y+.83f*k+.21f*a;
   schism+=.67f*atan_step(11*sinf(.89f*(z-.52f*x+.71f*block)))+.89f*block;
   float joint=bell(ridges(schism*.238f)*11.3f);
   float strata=bell(ridges((x+.97f*z+.39f*y+.91f*block+.39f*k)*.183f)*12.41f);
   joint=joint*sat(.48f+.64f*block+.53f*k+.41f*a)+strata*sat(.26f-.41f*block-.61f*k);
   c*=1+.26f*k+.26f*a+.21f*b;
   c+=V(18,8,3)*sat(light+.44f*k);
   c*=1-.69f*joint*slope;
   c+=V(20,12,6)*slope*sat(.52f+block+.27f*k);
   c*=1-.33f*S(8.1f,2,z);
  }
  float dark=S(4.7f,1.32f,z+1.08f*block+.31f*a);
  float ochre=S(3.41f,2.41f,z+.38f*a+.31f*b)*S(.54f,1.62f,z);
  c=mix(c,V(158,92,37)*(1+.29f*k+.28f*b),ochre*.58f*S(22,144,surface));
  c*=1-.17f*dark;
  c+=V(32,13,4)*dark*S(0,1,z)*S(-.39f,.21f,a+block);
  float interior=cave(p);
  if(mat==CLIFF){
   c*=1-.98f*sat(interior*1.73f);
   float iron=gate(x,-110,-31,9)*S(259,238,y);
   float shelf=bell((z-bedline-.22f*rain)/1.17f);
   c=mix(c,V(239,156,53)*(1+.17f*rain+.13f*a+.16f*block+.11f*b),shelf*iron*.61f);
   float cap=gate(x,-54,-25,11)*pulse(z,21,11)*S(3,22,z);
   c+=V(13,7,-4)*cap;
   float top=gate(x,-100,-19,18)*S(22,16,z)*S(7,14,z);
   c*=1-.36f*top*bell(ridges((x+.16f*y+.12f*z+.64f*k+.16f*a)*.26f)*12.f);
   float toes=gate(x,-118,-23,16)*S(260,236,y);
   float tidemark=S(5.31f,1.82f,z+1.15f*rain+.39f*a);
   c*=1-.39f*tidemark*toes;
   c+=V(29,13,3)*toes*bell((z-3.27f+.92f*rain)/.67f);
   c*=1-.39f*bell((x+.39f*z+80.3f+.82f*k+.29f*a)/2.61f)*pulse(z,9,9)*toes;
  }
  if(mat==PASTURE){
   float glade=pulse(x,-155,17)*S(7,24,z)+pulse(x,-192,16)*S(3,22,z);
   float vertical=fb(V(x*.41f,y*.38f,z*.1f),4);
   float shadow=pulse(x,-172,20)*S(32,13,z);
   float grain=fb(V(x*.46f,y*.09f,z*.053f),4);
   c+=V(197,117,17)*glade*sat(.66f+.47f*block+.34f*k+.59f*vertical+.57f*grain);
   c+=V(24,32,43)*pulse(x,-190,16)*pulse(z,9,14);
   c*=1-.77f*shadow;
   c*=1-.42f*bell(ridges((x+.12f*z+1.21f*grain)*.21f)*12);
   c*=1+.42f*vertical+.37f*detailJoint.flank;
   c*=1-.67f*pulse(x,-172,17)*pulse(z,14,25);
  }
 }else if(mat==FARROCK||mat==DRYGRASS){
  float weather=fb(V(x*.089f,y*.133f,z*.069f),4);
  if(mat==FARROCK){
   c*=1-.23f*fracture+.11f*a+.06f*b;
   c+=V(17,14,11)*block;
   c*=1-.56f*S(5.3f,.51f,z+1.02f*k);
   if(x>0){
    float lit=S(1.1f,5.7f,z+.93f*k+.76f*weather);
    V lichen=mix(V(134,71,31),V(242,177,78),lit);
    lichen*=.91f+.24f*weather+.24f*k+.11f*a-.28f*fracture;
    c=mix(c,lichen,.61f);
    float shadow=S(4.31f,1.1f,z+.63f*k);
    c*=1-.37f*shadow;
    c+=V(23,13,4)*S(2,5,z)*S(14,104,c.x);
   }
   if(x<0){
    float warm=S(-89,-114,x);
    V pale=mix(V(176,161,143),V(241,202,155),warm);
    c=mix(c,pale*(.99f+.21f*k+.17f*b+.13f*weather),.89f);
   }
  }else{
   float shade=sat(surface/212.f);
   float detail=.81f+.26f*shade+.074f*k+.046f*a+.083f*weather;
   float fault=x+.87f*z-17.64f+1.07f*k+1.86f*weather;
   float cleft=bell(fault/5.84f)*S(868,772,y)*S(13,41,z);
   float cliff=S(-72,-33,x-.76f*z+11*weather);
   float rim=S(47,26,z+.14f*x+8.2f*weather);
   float scarp=S(-128,-110,x+2.54f*k)*S(22,18,z+weather*4);
   V green=mix(V(151,86,29),V(219,145,51),S(-.51f,.34f,weather+.17f*k));
   green+=V(-13,6,0)*S(-64,-119,x);
   float solar=max(S(62,78,z),S(15,33,z)*S(62,35,z)*cliff);
   float crown=S(-61,-28,x+.32f*z+3.1f*weather)*S(41,64,z);
   V mineral=mix(V(201,133,56),V(252,198,111),sat(.61f+.48f*solar+.27f*weather));
   V stone=mix(green,mineral,sat(.50f*cliff+.43f*rim*cliff+scarp+.38f*crown));
   stone*=detail;
   stone*=1-.64f*cleft*(.81f+.28f*weather);
   float west=S(-21,-69,x)*S(816,746,y);
   float cap=S(48,69,z)*S(-38,-14,x);
   stone+=V(29,16,7)*cap;
   stone=mix(stone,V(184,116,36)*(1+.19f*weather+.11f*block),.37f*west);
   stone+=V(23,24,16)*sat(.51f+weather)*S(-45,11,x);
   float toeHue=spot(p,-26,749,42,47)*pulse(z,22,20);
   stone+=V(55,45,23)*toeHue*(.76f+.41f*k);
   stone+=V(17,11,6)*S(-.17f,.41f,weather)*pulse(z,25,28);
   stone*=1-.58f*S(14,1,z+2.5f*weather)*S(-17,33,x);
   stone*=1-.37f*pulse(x,14,12)*S(12,6,z);
   stone*=1-.27f*bell((x+.68f*z-31+3.25f*k)/2.49f)*S(868,805,y);
   stone*=1-.43f*bell((x+67.3f+.14f*z+3.1f*weather+1.1f*k)/9.41f)*S(56,20,z);
   stone*=1-.21f*fracture;
   float seaSide=S(815,874,y);
   if(seaSide>0){
    float west=S(-.39f,.68f,weather+.31f*block+.24f*k);
    float wave=cosf(.061f*x+.017f*y-.053f*z+1.02f*block);
    V earth=mix(V(64,51,38),V(134,114,87),S(.23f,.86f,west));
    V chalk=mix(V(136,126,113),V(216,171,99),S(.1f,.86f,west));
    V range=mix(earth,chalk,S(.29f,1.16f,wave+.39f*weather));
    range*=1+.09f*a+.14f*k;
    range+=V(87,54,11)*spot(p,168,1136,98,119);
    range=mix(range,V(207,152,88),.38f*S(156,272,x));
    float edge=fb(V(x*.19f,y*.077f,z*.053f),4);
    float bed=fb(V(x*.087f,y*.036f,z*.031f),4);
    float copper=S(89,118,x+7.31f*weather+3.71f*k)*S(43,28,z+5.81f*weather);
    float grass=gate(x,69,166,27)*S(23,45,z+1.91f*k+4.31f*edge);
    float seam=x+.43f*y+.19f*z+4.71f*weather+2.11f*k;
    auto plane=Bedding::find(seam,10.47f,12837u,.93f);
    float dark=bell(plane.d/1.37f);
    V amber=V(232,165,81)*(.93f+.17f*edge+.14f*k+.11f*weather+.17f*bed);
    V pale=V(235,199,142)*(.89f+.17f*edge+.11f*k+.11f*weather);
    V turf=mix(V(68,57,27),V(148,119,57),sat(.53f+.41f*edge+.64f*bed));
    V yellow=mix(amber,pale,S(.23f,.76f,bed+.44f*k+.41f*edge));
    range=mix(range,yellow,.91f*copper);
    range=mix(range,turf,.76f*grass);
    range*=1-.31f*dark*sat(.11f+.81f*copper+.66f*bed+.33f*edge);
    range+=V(24,13,4)*copper;
    float chalkVein=gate(x,22,84,32)*gate(z,17,45,14)*S(.21f,.71f,weather+.27f*k+.13f*edge);
    range+=V(31,39,43)*chalkVein;
    stone=mix(stone,range,seaSide);
   }
   if(x>80&&y<825){
    float split=bell((x-134+.42f*(z-20)+1.12f*weather+.58f*k)/1.93f);
    float second=bell((x-151-.29f*z+.72f*k)/1.19f);
    V red=mix(V(69,38,15),V(255,197,102),S(1.29f,10.74f,z+weather*4));
    red*=1-.39f*split-.46f*second-.18f*fracture+.098f*k+.065f*a+.082f*weather;
    stone=red;
   }
   stone*=1-.47f*S(6.7f,0,z+.82f*k);
   c=mix(stone,c,.18f);
  }
 }else{
  float speckle=powf(sat(.59f+b+.33f*a),6.f);
  c*=mix(1.f,fleck,.85f*detail);
  c*=1-.42f*fracture;
  if(mat==SLATE)c+=V(26,26,28)*S(1,7,z+1.49f*k)*(.84f+.48f*a);
  if(mat==DARKROCK)c+=V(46,31,14)*S(.1f,3,z+1.44f*k)*(.79f+.45f*a+.23f*b);
  if(mat==BRIGHTROCK){
   c+=V(19,3,-5)*S(3,14,z+3*k);
   c*=1-.41f*bell(ridges((x+.51f*z+.16f*y+.91f*k+.27f*a)*.229f)*13.8f);
   c+=V(17,11,3)*S(.7f,3,z);
  }
  if(mat==FOREWET||mat==FORESHOAL)c+=V(6,8,12)*speckle*S(.1f,2,z);
  if(mat==FOREWET)c+=V(72,38,14)*S(.66f,1.71f,z+.42f*a)*S(.34f,1.f,sat(.67f+b))*(1-.86f*S(2,6,t)*S(50,38,x));
 }
 if(z<3.5f){
  float wet=S(2.1f+.72f*sinf(t*1.54f+x*.29f-y*.17f),-.06f,z+.35f*a);
  V shine=V(17,30,39)*sat(.43f+.91f*b+.21f*k);
  c=mix(c,c*.55f+shine,wet*.64f);
 }
 return c;
}
inline V groundCover(V p,V c,u32 mat,float pixel){
 float hi=S(.86f,.20f,pixel);
 float canopy=fb(p*.073f,4),m=fb(p*.27f,4);
 float leaf=fb(p*1.54f,3),groove=N(p*2.4f);
 if(mat==SAND){
  V beach=mix(V(98,77,57),V(188,178,166),S(300,571,p.y));
  c=mix(c,beach,.48f);
  c*=1+.039f*m+.055f*canopy+.062f*leaf;
  c*=1-.52f*S(.55f,.8f,leaf+.21f*m);
 }else if(mat==REDHILL){
  float scree=spot(p,-238,561,52,53);
  float mixup=fb(V(p.x*.094f,p.y*.021f,p.z*.13f),4);
  float soil=S(.061f,.31f,scree+mixup*.25f+canopy*.27f);
  V hill=mix(V(87,58,36),V(165,79,34),soil);
  hill=mix(hill,V(142,85,33),.59f*S(.35f,.70f,canopy));
  float west=S(-193,-246,p.x+4.6f*mixup);
  c=mix(c,hill*(.84f+.39f*mixup+.37f*canopy+.27f*m+.23f*leaf),.78f);
  c*=.49f+.33f*west;
  float light=S(-204,-238,p.x+1.41f*m)*S(31,42,p.z);
  c+=V(27,11,5)*light*(.71f+.31f*leaf+.41f*canopy);
  c*=1-.41f*S(-227,-199,p.x+4.7f*canopy);
  c+=V(13,16,11)*S(-.14f,.39f,m+.19f*leaf)*S(41,61,p.z);
 }else if(mat==FOREST){
  c*=.96f+.21f*canopy+.27f*m+.22f*leaf;
  c+=V(28,17,4)*spot(p,-242,564,127,72)*(.84f+.33f*m+.39f*leaf);
  c+=V(21,14,7)*spot(p,-157,678,85,66)*(.71f+.51f*leaf);
  c+=V(17,16,8)*S(-.2f,.52f,leaf+.31f*canopy)*S(370,204,p.y);
  c+=V(34,22,12)*S(.31f,.72f,leaf+.37f*m);
  float apron=gate(p.y,256,479,41)*S(-99,-174,p.x);
  float canopyDetail=fb(V(p.x*.61f,p.y*.69f,p.z*.21f),3);
  c+=V(19,22,9)*apron*sat(.43f+.68f*canopyDetail+.37f*m);
  c*=1+apron*(.23f*canopyDetail+.17f*leaf+.13f*canopy);
  c+=V(17,8,2)*spot(p,-259,552,53,37)*S(17,66,c.x);
  c*=1-.47f*S(-491,-623,p.x)*S(671,728,p.y);
 }else if(mat==GULLY){
  float mound=spot(p,-157,684,69,92);
  float bare=spot(p,-105,736,27,72);
  V cool=mix(V(33,25,21),V(42,51,26),S(.12f,.67f,mound+canopy*.49f));
  V sage=mix(V(140,103,40),V(204,148,61),S(-.51f,.27f,canopy));
  V grass=mix(cool,sage,S(.32f,.86f,bare+.24f*canopy));
  V boulders=V(145,121,101)*(.82f+.27f*m+.29f*canopy);
  V face=mix(grass,boulders,S(22,8,p.z+3.41f*canopy)*.63f);
  face+=V(9,27,2)*spot(p,-164,694,48,68)*S(40,53,p.z);
  if(p.x<-385)face=mix(V(80,41,29),V(138,99,39),S(-.31f,.37f,canopy+.39f*m));
  if(p.y>718)face=mix(face,sage,S(723,781,p.y+4.8f*canopy)*S(-237,-171,p.x));
  float ridge=spot(p,-151,678,42,94);
  float growth=S(26,52,p.z+7*canopy+1.27f*m);
  face=mix(face,V(42,48,29)*(1+.41f*leaf+.34f*canopy),ridge*growth);
  face+=V(13,22,3)*spot(p,-157,692,22,51)*growth;
  face*=1-.51f*S(695,601,p.y)*S(39,19,p.z);
  face+=V(39,24,9)*spot(p,-112,718,23,41)*S(21,39,p.z);
  face*=1+.14f*fb(V(p.x*.179f,p.y*.091f,p.z*.089f),4);
  c=mix(c,face*(1+.24f*canopy+.19f*m+.14f*leaf),.78f);
 }else if(mat==FARHILLS){
  float sun=spot(p,-181,678,111,94);
  float west=spot(p,-652,658,244,144);
  c*=.62f+.38f*S(.25f,.82f,west+sun);
  c+=V(28,41,11)*(sun*S(21,41,p.z));
  c=mix(c,V(164,121,47)*(1+.081f*m),S(.11f,.63f,west)*.79f);
  c*=1+.17f*canopy+.23f*m+.12f*leaf;
  c*=1-.38f*S(578,709,p.y)*S(-492,-311,p.x);
  float verge=gate(p.x,-676,-583,67)*gate(p.y,601,711,56);
  c+=V(13,-4,-2)*verge;
  c=mix(c,V(108,54,32)*(.97f+.26f*canopy+.23f*m+.13f*leaf),.76f*spot(p,-633,680,91,62));
  float shadowBank=S(-657,-591,p.x+.61f*(p.y-734)+7.43f*canopy)*gate(p.y,698,811,39);
  c=mix(c,V(34,32,24)*(.79f+.51f*m+.24f*leaf+.37f*canopy),.89f*shadowBank);
  float pasture=gate(p.x,-194,-110,62)*gate(p.y,702,801,67);
  float slope=S(-181,-120,p.x+7*canopy);
  float light=S(16,51,p.z+9.8f*canopy);
  V cool=V(45,53,30)+V(13,24,3)*canopy;
  V tint=mix(V(98,67,28),V(203,151,51),S(.08f,.91f,slope+.17f*canopy+.43f*light));
  V hill=mix(cool,tint,sat(S(44,67,p.z+9*canopy)+.21f*slope));
  hill*=1+.21f*canopy+.18f*m+.11f*leaf;
  c=mix(c,hill,pasture);
  float shadow=spot(p,-171,695,87,94);
  c+=V(14,19,2)*shadow*(.74f+.45f*leaf+.21f*canopy);
  float ravine=gate(p.x,-126,-73,22)*gate(p.y,706,786,29);
  V spill=mix(V(144,93,32),V(195,151,57),S(-.37f,.42f,canopy+.57f*m));
  c=mix(c,spill*(1+.17f*leaf+.24f*m+.28f*canopy),ravine*.89f);
  float ridge=spot(p,-131,735,52,67);
  c=mix(c,V(103,99,33)*(1+.26f*m+.17f*leaf+.24f*canopy),ridge*.41f);
 }else{
  float far=S(317,404,p.y);
  float shore=S(283,245,p.y)*S(-130,-107,p.x);
  // Patchy mats of low sage collect in hollows. The exposed edge turns
  // rust-coloured below the growth on the sunlit crown.
  float sun=S(12,35,p.z)*S(315,265,p.y)*S(-145,-113,p.x);
  float newGrowth=spot(p,-25,270,34,32)+1.39f*spot(p,-59,261,17,23);
  float green=S(-.17f,.43f,canopy+.48f*m+1.51f*newGrowth);
  float gold=spot(p,-99,245,28,25)+spot(p,-53,240,17,22);
  float spray=fb(V(p.x*.31f,p.y*.085f,p.z*.11f),3);
  V vegetation=mix(V(119,65,36),V(111,114,28),green);
  vegetation=mix(vegetation,V(151,91,31),sat(gold));
  float leafLight=sat(.46f+.61f*leaf+.61f*m+.18f*canopy+.34f*spray);
  c=mix(c,vegetation*(.16f+1.11f*leafLight),.24f+.21f*shore);
  c=mix(c,c*V(1.14f,1.02f,.91f),sun*.92f);
  c+=V(23,9,3)*gold;
  c*=1+.36f*leaf*hi+.174f*groove*hi+.09f*m+.059f*canopy+.13f*spray;
  c*=1-.53f*S(-.16f,-.65f,spray)*shore;
  c*=1-.26f*sun*S(.07f,-.56f,spray);
  float dry=spot(p,-49,246,49,26);
  c+=V(39,19,7)*dry*sat(.74f+.43f*m);
  c+=V(31,18,8)*spot(p,-90,249,51,36)*(.87f+.31f*leaf+.34f*canopy);
  c+=V(9,6,3)*sun;
  c*=1+.12f*leaf*sun;
  float border=S(250,288,p.y)*S(424,325,p.y)*S(-196,-137,p.x);
  c=mix(c,c*V(.81f,.94f,.93f),border);
  c*=1-.057f*sun;
  float channel=fb(V(p.x*.39f,p.y*.097f,p.z*.147f),4);
  float leafBed=fb(V(p.x*1.61f,p.y*1.76f,p.z*.87f),4);
  float front=weatherFront(p)*S(13,23,p.z);
  c*=1+front*(.30f*channel+.27f*leafBed);
  float autumn=gate(p.x,-120,-28,16)*gate(p.z,21,34,7);
  c+=V(29,8,6)*front*autumn*(.78f+.32f*leafBed+.31f*m);
  c+=V(23,7,4)*front*gate(p.x,-113,-94,17)*S(30,38,p.z);
  float dead=gate(p.x,-41,-8,6)*S(30,25,p.z+.79f*leafBed);
  c=mix(c,V(102,48,21)*(.89f+.69f*m+.31f*leafBed+.29f*channel),.72f*front*dead);
  c+=V(27,5,1)*front*S(24,18,p.z);
  float sage=spot(p,-59,261,15.8f,21.1f);
  c+=V(23,41,4)*sage*(.81f+.39f*leafBed);
  c+=V(31,17,3)*spot(p,-11,268,13,13)*(.74f+.41f*m+.31f*leafBed);
  c*=1-.44f*front*S(-.26f,-.59f,channel+.19f*leafBed);
  c+=V(14,7,2)*front*S(.17f,.87f,m+leafBed);
  c+=V(11,7,3)*S(.26f,.74f,canopy-.13f*m);
  c+=V(39,37,9)*S(.63f,.97f,leaf+.37f*groove+.26f*m)*hi;
  c*=1-.47f*far*S(-99,-310,p.x)*S(.48f,-.39f,m);
  c+=V(11,12,1)*far;
  float plateau=gate(p.y,277,492,56)*S(-89,-143,p.x);
  if(plateau>0){
   float shade=fb(V(.19f*p.x,.19f*p.y,.09f*p.z),4);
   float scrub=fb(V(.43f*p.x,.47f*p.y,.39f*p.z),3);
   float lobe=sat(.71f+.41f*shade+.41f*scrub+.29f*canopy);
   float value=dot(c,V(.21f,.71f,.08f));
   V sage=mix(V(66,47,25),V(152,138,64),lobe);
   c=mix(c,sage*(.31f+.86f*S(3,101,value)),.37f*plateau);
   c*=1+plateau*(.14f*leaf+.17f*scrub+.091f*canopy-.27f*S(.06f,-.43f,shade+.51f*scrub));
  }
 }
 return c;
}
inline V weatherNorth(V p,V c,u32 mat){
 float x=p.x,y=p.y,z=p.z;
 float broad=fb(p*.103f,3),m=fb(p*.37f,4),fine=fb(p*1.33f,3),s=fb(p*2.89f,2);
 float rain=fb(V(.46f*x,.28f*y,.11f*z),3);
 float bright=gate(x,31,57,8)*S(8,16,z+.49f*m);
 float joint=x-.63f*z+.107f*y+.91f*broad+.54f*m+.19f*fine;
 float crossing=x+.79f*z+.081f*y+.66f*rain+.33f*m+.17f*fine;
 auto cut=strike(joint,4.17f,37786,.63f);
 auto transverse=strike(crossing,5.61f,631,.79f);
 auto notch=strike(joint+.57f*atan_step(16*transverse.distance),1.53f,1483+u32(37*transverse.tag),.79f);
 float fibrous=bell(notch.distance/(.136f*notch.breadth));
 float gorge=bell(cut.distance/(.27f*cut.breadth));
 float down=bell(transverse.distance/(.23f*transverse.breadth));
 float active=sat(.49f+.51f*m+.67f*broad+.28f*fine);
 float crazing=(.54f*gorge+.36f*fibrous)*(.31f+.69f*active)+.36f*down*(1-.37f*active);
 c*=1+.086f*broad+.081f*rain+.13f*m+.11f*fine+.056f*s;
 if(mat==SANDSTONE){
  float crest=gate(x,40,52,7)*pulse(z,20,9);
  float face=gate(x,33,55,6)*gate(z,11,23,5);
  float ocean=S(35,19,x+.13f*(z-21)+.37f*rain);
  float opening=pulse(x-.13f*(z-18),45,13)*S(6,17,z);
  c=mix(c,V(235,188,120)*(.93f+.059f*m+.104f*rain+.11f*fine),sat(.41f*face+.27f*crest+.21f*opening));
  float cap=S(24,33,z+1.43f*rain+.37f*fine)*S(12,29,x);
  c=mix(c,V(184,107,46)*(.89f+.11f*m+.12f*broad+.19f*rain+.11f*fine),.56f*cap);
  float seam=bell((x+.5f*z-58+.47f*rain+.31f*m)/1.37f);
  float pin=bell((x-.49f*z-30.51f+1.76f*rain+.61f*m+.38f*fine)/.41f);
  float eye=pulse(x,29.4f,4.06f)*pulse(z,13.3f,6.63f);
  float hollow=pulse(x-1.12f*z,4.43f,4.11f)*pulse(z,22,5.87f);
  c*=1-.41f*pin*bright-.57f*eye-.47f*hollow-.39f*seam*crest;
  float blue=gate(x,26,42,11)*S(10,4,z+.37f*m);
  c=mix(c,V(59,68,75)*(.81f+.27f*m+.36f*broad+.13f*rain),.48f*blue);
  c*=1-.37f*ocean*S(28,12,z);
  float wall=gate(x,18,34,9)*gate(z,13,33,4);
  float shadow=bell((x-.31f*z-23.4f+1.31f*rain+.36f*fine)/2.51f)*pulse(z,20,10);
  c+=V(71,41,17)*wall*sat(.74f+.31f*rain+.33f*m+.11f*fine)*S(4,46,c.x);
  c*=1-.59f*shadow*wall;
  c+=V(25,15,4)*opening*sat(.72f+.49f*m+.26f*rain);
  float edge=S(15,4,z+.14f*(x-37));
  c*=1-(.19f+.21f*edge)*crazing;
  c+=V(19,14,3)*S(.17f,.47f,rain+.33f*m)*opening;
  auto joint=Bedding::measure(p,1);
  float lower=gate(z,1,9,7);
  c*=1-.47f*joint.shade*lower;
  c+=V(29,19,7)*joint.rim*lower;
  c+=V(14,13,9)*opening*lower;
  c-=V(6,15,15)*sat(dot(c,V(.002f,.003f,.001f)));
  float capShadow=S(39,23,x-.12f*(z-19)+1.3f*rain)*gate(z,10,32,4);
  c*=1-.41f*capShadow*sat(.94f+.29f*broad-.42f*rain);
  float plate=gate(x,37,56,7)*S(18,11,z+1.53f*rain);
  auto bearing=Bedding::find(x-.72f*z-.076f*y+.51f*m+.13f*s,2.84f,11551u,.61f);
  float cleavage=bell(bearing.d/.27f);
  float rim=bell((bearing.d-.33f)/.34f);
  c*=1-.83f*plate*cleavage;
  c+=V(29,22,13)*rim*plate;
  float burn=gate(x,21,51,14)*S(20,30,z+.81f*rain);
  c=mix(c,V(183,106,45)*(.91f+.24f*rain+.17f*fine+.13f*broad),.44f*burn);
  c*=1-.51f*eye;
  c+=V(16,13,7)*gate(x,25,46,8)*gate(z,10,26,6)*S(36,147,c.x);
 }else if(mat==PINNACLE){
  float front=gate(x,56,83,9)*S(291,276,y);
  float north=pulse(x,62,5)*S(4,12,z);
  float notch=bell((x+.47f*z-79+.37f*m+.31f*fine)/1.71f)*S(8,4,z);
  float warm=S(2,12,z+1.21f*broad+.39f*rain);
  V copper=mix(V(99,55,23),V(236,172,78),warm);
  c=mix(c,copper*(.94f+.16f*rain+.19f*m+.11f*fine),.27f*(1-north));
  c+=V(29,20,11)*warm;
  c*=1-.42f*crazing-.63f*notch;
  c*=1-.17f*front*S(6,2,z+.49f*rain);
  c*=1+.17f*rain+.13f*fine;
  c+=V(19,16,7)*S(.39f,.87f,broad+.37f*s);
  auto joint=Bedding::measure(p,0);
  float scar=S(1,6,z+.37f*m);
  c*=1-.58f*joint.shade*(.71f+.29f*scar);
  c+=V(29,21,12)*joint.rim*scar;
  c+=V(14,11,8)*gate(z,4,10,4)*S(12,82,c.x);
  float hook=bell((x-73.3f+.61f*z+1.77f*broad+.31f*fine)/2.13f)*S(9,4,z+.73f*rain);
  c*=1-.73f*hook;
  c+=V(13,14,15)*S(4,9,z+1.72f*rain)*S(219,129,c.y);
  c+=V(24,13,6)*S(17,92,c.x)*S(237,129,c.x);
  c-=V(26,23,18)*S(179,251,c.y);
 }else{
  c*=1-.76f*crazing+.21f*rain+.16f*fine;
 }
 c*=1-.38f*S(2.51f,.36f,z+.21f*m+.13f*fine);
 return c;
}
inline V weatherBeds(V p,V c){
 float x=p.x,y=p.y,z=p.z;
 float q=quartzZone(p);
 float a=fb(p*.31f,3),b=fb(p*1.15f,3),g=fb(p*3.32f,3);
 float ph=fb(V(.11f*x,.061f*y,.077f*z),3);
 float s=x+.39f*z+.23f*y+1.74f*ph+.48f*a+.18f*b;
 float qt=x-.51f*z-.09f*y+.37f*ph+.24f*a+.091f*b;
 float chi=q>.5f?qt:s;
 float cross=q>.5f?x+1.26f*z+.11f*y+.41f*a+.26f*ph:x-.83f*z+.18f*y+1.31f*ph+.61f*a;
 auto line=strike(chi,2.13f,68156,.79f);
 auto part=strike(cross,4.1f,131991,.81f);
 auto chip=strike(chi+.29f*atan_step(17*part.distance),.91f,6198+u32(61*part.tag),.83f);
 float gap=bell(line.distance/(.13f*line.breadth));
 float fissure=bell(part.distance/(.191f*part.breadth));
 float vein=bell((line.distance-.13f)/.15f);
 float crack=bell(chip.distance/(.087f*chip.breadth));
 float layer=sat(.53f+.67f*ph+.28f*b+.37f*a);
 float damage=(.39f*gap+.43f*fissure+.29f*crack)*layer;
 float dust=fb(V(.61f*x,.31f*y,.142f*z),3);
 c*=1.f+.11f*ph+.103f*b+.079f*g+.057f*a+.148f*dust;
 c*=1.f-(.81f+.39f*q)*sat(damage);
 c*=1.f+(.19f+.21f*q)*vein*layer;
 float shift=fb(V(.27f*x,.113f*y,.21f*z),3);
 float lean=fb(V(.14f*x,.068f*y,.067f*z),3);
 float fluted=fb(V(.73f*x,.11f*y,.12f*z),3);
 float etch=gate(x,-119,-14,14)*gate(z,4,20,4);
 float lineA=x+.29f*z+.093f*y+2.3f*lean+1.34f*shift+.43f*fluted;
 float lineB=x-.51f*z+.176f*y+.63f*a+.31f*b+1.61f*lean;
 float tooth=bell(ridges(lineA*.217f)*17.61f);
 float crossCut=bell(ridges(lineB*.29f)*18.31f);
 float ribs=.57f*tooth*sat(.43f+.49f*g+.38f*a)+.36f*crossCut*sat(.67f+.67f*fluted);
 c*=1.03f-.91f*ribs*etch;
 c*=1.f+.16f*g+.087f*fluted+.11f*b;
 float damp=gate(x,-112,-26,8)*S(11,5,z);
 c*=1-.23f*damp*sat(.43f+.71f*shift+.46f*lean+.29f*fluted);
 float shade=S(2.9f,8.8f,x+.4f*(z-24)+.39f*a)*S(15,25,z);
 c*=1-.39f*shade;
 if(x>-20){
  float tilt=gate(x,-13,23,5)*S(31,20,z);
  float frost=x-.29f*z-.013f*y+.49f*lean+.32f*shift+.057f*b;
  float secondary=y-.83f*x+.29f*z+.31f*shift+.46f*lean+.08f*g;
  auto split=strike(secondary,6.31f,127,.79f);
  auto major=strike(frost+.31f*atan_step(13*split.distance),3.89f,3168,.85f);
  auto thin=strike(frost+.23f*atan_step(17*major.distance)+.28f*atan_step(11*split.distance),1.62f,855+u32(17*split.tag),.86f);
  float d=major.distance/major.breadth;
  float hole=bell(d/.31f);
  float bevel=bell((d-.37f)/.49f)*.61f;
  float vein=bell(thin.distance/(.146f*thin.breadth));
  float boundary=bell(split.distance/(.41f*split.breadth));
  float breaks=hole*sat(.73f+.46f*a+.33f*lean)+vein*sat(.41f+.29f*g+.39f*shift)+boundary*sat(.43f+.73f*shift+.19f*g);
  float deep=bell((x+.34f*z+.16f*y-49.1f+.34f*g)/.51f);
  float stria=bell((x-.39f*z+.051f*y-4.8f+.51f*b)/.61f);
  float matrix=sat(breaks+.44f*deep+.61f*stria);
  c+=V(43,29,18)*bevel*tilt;
  c*=1-.88f*matrix*tilt;
  float blue=S(4.1f,18,x)*S(14,4,z);
  c=mix(c,c*V(.53f,.69f,.89f),blue);
 }
 float quartzSun=pulse(x-.26f*z,-2.63f,9.33f)*S(6,18,z);
 c+=V(21,11,2)*quartzSun*sat(dot(c,V(.002f)));
 c+=V(33,25,14)*sat(g+.71f*b+.21f*a)*sat(dot(c,V(.002f)));
 float mantle=gate(x,-95,-51,14)*gate(z,4,14,6);
 c*=1-.141f*mantle;
 float dark=gate(x,-99,-35,21)*S(7,2.3f,z);
 c*=1-.12f*dark;
 float shoulder=S(-.2f,.28f,ph+.27f*b);
 float corner=gate(x,-9,11,8)*S(13,4,z);
 c=mix(c,c*V(.82f,.71f,.58f),.79f*corner);
 c*=1-.13f*corner*S(.26f,.79f,dust+.21f*ph);
 float iron=gate(x,-100,-43,21);
 float band=15.41f-.067f*(x+76.f)+.54f*ph+.23f*dust;
 float orange=bell((z-band)/1.33f)*iron;
 c=mix(c,V(230,154,56)*(.94f+.16f*dust+.17f*b-.41f*damage),.61f*orange);
 c*=1-.091f*gate(x,-112,-17,11)*S(15,23,z);
 c=Bedding::shade(p,c,q);
 // A layer of calcite runs diagonal and is visible through the iron coat.
 float calcite=gate(x,-111,-23,9)*gate(z,6.3f,16.1f,4.9f);
 c+=V(21,17,7)*calcite*S(39,113,c.x);
 float footing=gate(x,-114,-29,14)*gate(z,5,21,4);
 float life=sat(dot(c,V(.0061f,.0023f,.001f)));
 V chalk=V(206,166,101)*(.98f+.126f*g+.091f*dust+.11f*shift);
 c=mix(c,chalk,.11f*footing*life);
 c+=V(8,2,-9)*footing*life;
 float oxide=gate(x,-104,-24,7)*bell((z-15.37f+.073f*(x+76)+.63f*lean+.19f*fluted)/1.49f);
 c=mix(c,V(239,168,61)*(.91f+.14f*dust+.13f*g+.14f*a-.37f*damage),.68f*oxide*life);
 float west=gate(x,-121,-46,14)*gate(z,4,17,4);
 float slit=gate(x,-109,-91,6)*bell((z-8.7f+.31f*(x+99)+.43f*ph+.18f*a)/1.19f);
 c*=1-.57f*slit-.038f*west-.079f*west*S(-.12f,-.59f,b+.39f*ph);
 c+=V(13,8,-3)*q*S(3,8,z)*S(14,9,z);
 c-=V(18,21,19)*q*S(183,261,c.y);
 c+=V(27,21,9)*q*gate(x,-9,5,5)*S(9,15,z)*S(255,236,y);
 c+=V(21,17,11)*gate(x,-41,-21,6)*gate(y,215,238,11)*gate(z,11,18,5)*life;
 c+=V(13,12,1)*gate(x,-105,-25,13)*gate(z,15,22,5)*S(44,119,c.x);
 c+=V(22,11,-7)*gate(x,14,27,7)*gate(y,219,234,13)*S(8,4,z);
 float turn=S(238,260,y)*S(3,13,x)*S(10,19,z);
 float leeward=S(244,272,y)*S(13,25,z);
 V shadeBlue=V(55,65,77)*(.89f+.23f*ph+.24f*dust+.39f*fluted+.17f*g);
 shadeBlue*=1-.51f*fissure-.21f*gap-.23f*ribs;
 c=mix(c,shadeBlue,sat(.39f*turn+.39f*leeward));
 c*=1-.46f*leeward*S(5,11,x+1.74f*ph);
 return c;
}
inline V weatherWest(V p,V c){
 float x=p.x,y=p.y,h=p.z;
 float broad=fb(p*.139f,3),sand=fb(p*.78f,4),fine=fb(p*1.94f,3);
 float drip=fb(V(.61f*x,.18f*y,.13f*h),4);
 float column=fb(V(x*.29f,y*.091f,h*.064f),4);
 float shear=x+.081f*h+.291f*y+.71f*column+.33f*sand+.12f*fine;
 float oblique=x-.66f*h+.17f*y+1.37f*broad+.38f*drip;
 auto a=strike(shear,3.27f,21415,.93f),b=strike(oblique,5.71f,7316,.89f);
 float fall=bell(a.distance/(.31f*a.breadth));
 float notch=bell(b.distance/(.24f*b.breadth));
 float flash=bell((a.distance-.44f*a.breadth)/.43f);
 float light=West::amber(p);
 float fringe=West::grove(p);
 c*=1+.17f*drip+.13f*column+.17f*sand+.091f*fine;
 c*=1-.44f*fall-.31f*notch;
 c+=V(28,22,13)*flash*light;
 auto cut=Bedding::find(x+.33f*(y-232)+.041f*h+.61f*column+.23f*sand+.17f*fine,1.89f,7431u,.91f);
 float seam=bell(cut.d/.24f);
 float vein=bell((cut.t*cut.width-.26f)/.23f);
 float open=gate(h,11,36,4);
 c+=V(19,14,9)*vein*light*open;
 c*=1-.59f*seam*open*sat(.71f+.81f*column+.46f*drip);
 c+=V(18,16,22)*S(.07f,.78f,sand+.67f*column)*S(-177,-188,x)*S(24,13,h);
 c*=1-.34f*S(18,5,h)*West::split(p);
 c+=V(21,29,3)*fringe*sat(.46f+.71f*fine+.53f*drip);
 c*=1+.31f*fringe*fine;
 c+=V(19,7,1)*light*S(24,38,h+3.14f*drip);
 c*=1-.17f*light*S(17,35,h+.76f*sand);
 return c;
}
// The broken splinters have flatter, younger surfaces than the support
// rock. Subordinate cracks stop abruptly at the edge of a displaced piece.
inline V mineralFace(V p,V c){
 float x=p.x,y=p.y,z=p.z;
 float vein=fb(V(.22f*x,.17f*y,.24f*z),3);
 float speck=fb(p*1.31f,4),dust=fb(p*3.29f,3);
 float weather=fb(V(.76f*x,.19f*y,.137f*z),3);
 float q=S(-24,-13,x);
 float tilt=mix(.27f,-.57f,q);
 float along=x+tilt*z+.034f*(y-226)+.31f*vein+.103f*speck;
 float cross=x-(.81f-1.94f*q)*z+.24f*(y-220)+.39f*vein+.13f*weather+.047f*speck;
 auto s=Bedding::find(along,2.73f,27981u,.93f);
 auto f=Bedding::find(cross,4.17f,61037u,.79f);
 auto r=Bedding::find(along+.137f*cross+.37f*weather,.89f,91728u,.73f);
 float exposed=sat(.53f+.67f*weather+.37f*vein+.26f*speck);
 float gash=bell(s.d/(.121f+.077f*q))*(.76f+.24f*exposed);
 float joint=bell(f.d/(.149f+.083f*q))*sat(.81f-.61f*weather+.31f*speck);
 float split=bell(r.d/.086f)*exposed;
 float edge=bell((s.d-.14f)/.147f)+.71f*bell((f.d-.176f)/.18f);
 float hole=sat(.63f*gash+.54f*joint+.43f*split);
 float angle=fb(V(x*.33f,y*.27f,.61f*z),3);
 V parent=weatherBeds(p,c);
 c*=1.f+.24f*vein+.18f*speck+.24f*dust+.121f*angle+.16f*weather;
 c*=1-.81f*hole;
 float light=S(9,103,c.x);
 c+=V(29,22,13)*edge*exposed*light;
 float rust=gate(x,-113,-26,9)*bell((z-15.16f+.063f*(x+76)+.43f*vein+.31f*speck)/1.45f);
 c=mix(c,V(224,154,63)*(.97f+.19f*speck+.17f*dust+.13f*angle-.54f*hole),.59f*rust*light);
 c+=V(19,9,-6)*q*pulse(x,1.41f,14)*S(6,16,z);
 c*=1-.21f*S(6.67f,3.04f,z+.61f*weather);
 float stain=S(5.17f,2.61f,z+.73f*weather);
 c=mix(c,c*V(.71f,.46f,.29f),stain);
 float gorge=S(5,14,x)*S(21,10,z);
 c=mix(c,c*V(.61f,.74f,.86f),.86f*gorge);
 c+=V(21,14,4)*gate(x,-107,-28,9)*S(41,154,c.x);
 c=mix(c,parent,.41f+.17f*q);
 return c;
}
inline V weatherCanopy(V p,V c){
 float a=fb(p*.32f,3),b=fb(p*1.33f,4),g=fb(p*3.27f,3),s=N(p*5.17f);
 float deep=fb(V(.39f*p.x,.16f*p.y,.17f*p.z),4);
 float light=sat(.53f+.37f*a+.67f*b+.73f*g+.48f*s);
 float glints=S(.59f,.95f,.53f*b+.72f*g+.28f*s+.30f*deep);
 c*=.82f+.63f*light+.24f*deep+.26f*g-.33f*S(-.29f,-.51f,b+.4f*a);
 c+=V(31,26,11)*glints*(1.23f+.4f*deep);
 c+=V(12,9,4)*S(13,33,p.z)*(.43f+.57f*light);
 float west=gate(p.x,-115,-63,21)*S(35,22,p.z);
 c+=V(34,17,11)*west*sat(.71f+.39f*a+.46f*deep);
 float bright=spot(p,-60,251,17,20)*S(27,34,p.z);
 c+=V(11,19,-2)*bright*(.74f+.21f*b);
 float bronze=gate(p.x,-122,-42,11)*S(35,20,p.z+.47f*deep);
 c+=V(19,11,5)*bronze*sat(.41f+.61f*b+.73f*a+.47f*deep);
 float lime=spot(p,-26,259,39,47);
 c+=V(7,9,8)*lime*sat(.69f+.61f*deep+.73f*g);
 c*=1-.29f*S(-.21f,-.65f,a+.27f*g+.17f*b);
 c*=1-.13f*S(39,96,c.y)*S(-48,-15,p.x);
 c*=1+.21f*s-.19f*S(.31f,.74f,g+b)*S(76,138,c.y);
 float umber=gate(p.x,-117,-54,14)*gate(p.z,18,34,8);
 c+=V(29,16,7)*umber*sat(.71f+.49f*deep+.43f*b+.21f*s);
 c+=V(8,6,3)*lime*S(.11f,.54f,deep+.51f*b);
 c*=1-.19f*lime*S(-.24f,-.73f,g+.39f*s+.37f*deep);
 c*=1-.17f*S(-.14f,-.48f,deep+.28f*a)-.11f*S(86,138,c.x);
 float foliage=spot(p,-28,251,32,43)*S(23,31,p.z)+spot(p,-61,246,17,32)*S(19,26,p.z);
 c+=V(13,22,2)*foliage*sat(.6f+.7f*a+.39f*deep);
 c+=V(14,8,2)*bronze*S(4,59,c.x);
 return c;
}
void weather(Buffer& dst,const Camera& cam,float t){
 for(int y=0;y<dst.h;++y)for(int x=0;x<dst.w;++x){
  int k=y*dst.w+x;
  if(dst.depth[k]>3200)continue;
  u32 m=dst.material[k];V &c=dst.color[k];
  float pixel=dst.depth[k]/cam.f;
  V p=cam.o+cam.ray(x,y)*dst.depth[k];
  switch(m){
   case MOOR:case TALUS:case CAPE:case PACIFIC:case INLET:c=distantRock(p,c,m,pixel);break;
   case SANDSTONE:case PINNACLE:case LEE:c=weatherNorth(p,c,m);break;
   case WEST:c=weatherWest(p,c);break;
   case BEDS:c=weatherBeds(p,c);break;
   case SPALL:c=mineralFace(p,c);break;
   case CANOPY:c=weatherCanopy(p,c);break;
   case COPSE:c=Chaparral::shade(p,c);break;
   case SHRUB:case HILLS:case SAND:case FARHILLS:case GULLY:case FOREST:case REDHILL:
    c=groundCover(p,c,m,pixel);break;
   case CLIFF:case GRANITE:case PASTURE:case DARKROCK:case SLATE:case FOREWET:
   case FORESHOAL:case BRIGHTROCK:case FARROCK:case DRYGRASS:
    c=weatherStone(p,c,pixel,t,m);break;
   default:break;
  }
  if(p.y>553&&p.x>0){
   // Atmospheric path length is evaluated after mineral colour and moss.
   // The low marine layer is much thicker over the offshore skerries.
   float shallow=S(41,6,p.z)*S(105,279,p.x);
   float mist=.057f*S(711,1174,p.y)+.21f*S(1047,1651,p.y);
   if(m==FARROCK||m==TALUS||m==DARKROCK)
    mist+=shallow*(.29f*S(744,1034,p.y)+.34f*S(949,1576,p.y));
   float warmth=S(214,73,p.x);
   V horizon=mix(V(239,233,226),V(233,221,201),warmth);
   c=mix(c,horizon,sat(mist));
  }
 }
}
