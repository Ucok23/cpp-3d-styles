#pragma once
#include "acetate.h"
#include "returns.h"
namespace spectacles {
inline V fetch(const Canvas&c,V p){
 int i=max(0,min(c.w-2,int(p.x))),j=max(0,min(c.h-2,int(p.y)));
 int id=j*c.w+i;float u=sat(p.x-i),v=sat(p.y-j);
 return mix(mix(c.rgb[id],c.rgb[id+1],u),mix(c.rgb[id+c.w],c.rgb[id+c.w+1],u),v);
}
inline float depth(const Canvas&c,V p){
 V q=c.view(p);
 int i=std::clamp(int(q.x),0,c.w-2),j=std::clamp(int(q.y),0,c.h-2);
 int id=j*c.w+i;float u=sat(q.x-i),v=sat(q.y-j);
 float hi=p.z,lo=hi-210;
 auto sample=[&](int k){return std::clamp(c.zz[id+k],lo,hi);};
 return mix(mix(sample(0),sample(1),u),mix(sample(c.w),sample(c.w+1),u),v);
}
struct Passage {
 V colour;
 float distance;
 V point;
};
inline Passage transmit(const Canvas&c,const Action&a,const optics::Lens::OpticalPath&r){
 // A short ray march against the foremost face surface. In this region the
 // corrected direction always remains close to the orthographic camera ray.
 // Weak secondary dispersion samples blue and red on opposite sides of green.
 V exit=a.project(r.exit),through=a.rotate(r.direction)/a.scale;
 V blue=a.rotate(r.flint)/a.scale;
 float maxDist=198.f;
 V p=exit;
 float d=0;
 for(int j=0;j<3;j++){
  float z=depth(c,p);
  float distance=std::clamp((exit.z-z)/max(.44f,-through.z),0.f,maxDist);
  d=j?mix(d,distance,.66f):distance;
  p=exit+through*d;
  p.z=exit.z;
 }
 V flint=blue-through;
 V offset=flint*d;
 V rgb=fetch(c,c.view(p));
 rgb.x=fetch(c,c.view(p-offset*.65f)).x;
 rgb.z=fetch(c,c.view(p+offset)).z;
 V hit=exit+through*d-a.offset;
 V rest=(a.rotX*hit.x+a.rotY*hit.y+a.rotZ*hit.z)/a.scale;
 V passage=r.front-r.exit;
 float length=sqrtf(dot(passage,passage));
 V absorption=V(expf(-.0109f*length),expf(-.0168f*length),expf(-.0261f*length))*sqrtf(r.transmission);
 return {rgb*absorption,d,rest};
}
inline V windowImage(V p,const Action&a,float r,const Passage&tr) {
 // Rays narrowly missing the far temple see black wood and the return
 // wall. The transition follows the refracted distance to the temple.
 float clear=smooth(117,177,tr.distance);
 float turn=smooth(.027f,.227f,a.yaw);
 float x=p.x,y=p.y-170;
 float slant=x-686+55*a.yaw+.34f*y;
 V recess=mix(V(14,10,10),V(8,17,21),smooth(-3,31,slant));
 recess+=V(7,3,1)*noise(.078f*x,.064f*y,849u);
 recess+=V(4,5,7)*noise(.21f*x,.16f*y,325u);
 float arm=bell((y-(.31f*slant-5.9f))/2.29f)*bell((slant+5)/11);
 recess=mix(recess,V(44,31,25)+V(32,24,11)*smooth(-8,4,slant),arm);
 // Light grazes the brow ridge and the cheekbone on either side of the
 // shadowed eye. The reflection is a separate pair of room rays.
 V hit=tr.point;
 float orbit=g(hit.x,hit.y,661,163+1.82f*a.blink,28,13);
 float arc=smooth(154,192,hit.y);
 float orbitalOcclusion=1-.18f*orbit-.14f*smooth(650,684,hit.x)*orbit;
 float temple=smooth(661,686,hit.x);
 V face=tr.colour*orbitalOcclusion;
 face*=1-.13f*turn*orbit;
 face+=V(21,13,6)*(arc*temple);
 face+=V(9,6,3)*gate(647,679,16,hit.x)*gate(182,208,13,hit.y);
 face*=1-.091f*gate(643,684,11,hit.x)*gate(181,219,16,hit.y);
 face+=V(16,6,1)*bell((hit.y-148)/11)*temple;
 face+=V(5,6,8)*smooth(641,693,x);
 return mix(face,recess,.991f*clear);
}
inline V readerImage(V p,const Action&a,float r,const Passage&tr){
 const V hit=tr.point;
 const float x=hit.x,y=hit.y;
 const float turn=smooth(.05f,.247f,a.yaw);
 // The brow occludes the available skylight over the upper lid. The
 // inner corner also falls under the overhanging bridge and the nose.
 float edge=1-smooth(.85f,1,r);
 float arch=154.7f+.00263f*sq(x-508)+a.browLift+1.8f*a.blink;
 float bony=gate(459,541,29,x)*smooth(arch+9,arch-18,y);
 float bridge=smooth(515,561,x)*gate(147,191,32,y);
 float pocket=g(x,y,531,167,17,21);
 float cheek=gate(475,519,27,x)*gate(172,219,21,y);
 float dark=1-.33f*bony-.42f*bridge-.18f*pocket;
 V col=tr.colour*dark;
 float corner=g(x,y,526,169,13,9)*(1-a.blink);
 col*=1-.35f*corner*(.37f+.63f*turn);
 // The shaded globe carries a much cooler floor bounce. Wet silver
 // highlights on the tear line retain their original brilliance.
 float socket=gate(469,543,18,x)*gate(153,174,9,y);
 float ocular=socket*(1-a.blink)*smooth(76,15,tr.colour.x);
 col*=V(1-.31f*ocular,1-.35f*ocular,1-.28f*ocular);
 col*=1-.093f*socket*(1-a.blink);
 col*=1-.14f*turn*cheek;
 col+=V(4,2,3)*edge;
 float fire=cheek*(.32f+.34f*turn+.19f*a.focus);
 col+=V(16,9,4)*fire;
 col+=V(10,6,2)*gate(488,527,31,x)*gate(186,207,24,y)*(.29f+.71f*turn);
 col-=V(11,11,11)*gate(477,568,29,x)*gate(203,226,16,y);
 col+=V(4,1,2)*gate(506,524,12,x)*gate(179,190,13,y);
 col+=V(9,12,17)*g(x,y,582,197,12,24);
 col*=1-.14f*gate(465,490,21,x)*gate(204,223,18,y);
 float moisture=gate(480,538,13,x)*gate(152,178,6,y)*smooth(98,177,tr.colour.x);
 col=mix(col,tr.colour,.71f*moisture);
 // Two short caustic streaks near the outer bevel. Their orientation
 // is fixed by the polished interior, their brightness by the lamp.
 float u=p.x-580+9*a.yaw,v=p.y-181+.54f*u+4*a.pitch;
 float scratch=(bell((v+3.4f)/.79f)+.86f*bell((v-2.2f)/.68f))*bell(u/2.37f);
 col+=V(125,157,177)*scratch;
 return col;
}
inline void refract(Canvas&c,const Action&a,bool far){
 const optics::Lens lens(far);
 const optics::Room room(a);
 Grid optic(591,189,[&](float u,float r){
  V p=glassPoint(lens,far,u,r),view=a.project(p);
  auto beam=lens.path(p,-a.rotZ);
  auto tr=transmit(c,a,beam);
  V col=far?windowImage(p,a,r,tr):readerImage(p,a,r,tr);
  V gleam=optics::returns(beam,a,far,room);
  // Angular smear at the bevel comes from a fine etch on the inside.
  float etch=noise(p.x*.43f,p.y*.66f,363u)*.064f+noise(p.x*.19f,p.y*.081f,98u)*.076f;
  col+=gleam*((far?.761f+.139f*smooth(.08f,.267f,a.yaw):.23f)*(1+etch));
  float x=p.x,y=p.y;
  // Several narrow optical returns occur just inside the polished mount.
  float arc=bell((r-(.951f-.041f*smooth(187,133,y)))/.011f);
  float secondary=bell((r-.914f)/.008f);
  float lower=smooth(145,211,y);
  float inner=smooth(538,575,x);
  if(!far){
   float outer=smooth(508,472,x);
   float angle=smooth(.04f,.27f,a.yaw);
   float strength=.82f*outer+.61f*inner+.16f;
   strength+=.17f*lower+.32f*bell((x-505)/22)*lower;
   strength*=.76f+.38f*noise(x*.17f,y*.39f,88u)+.28f*noise(x*.12f,y*.08f,134u);
   V window=mix(V(158,133,114),V(100,142,164),inner);
   strength*=1-.52f*lower*angle;
   col+=window*((arc+.21f*secondary)*strength*(.48f+.41f*lower+.14f*inner));
   col+=V(33,48,65)*bell((r-.943f)/.034f)*inner;
   col+=V(26,39,51)*bell((r-.968f)/.027f)*smooth(501,545,x)*lower;
   col+=V(29,26,22)*smooth(.94f,.98f,r)*lower;
   col+=V(32,27,18)*bell((r-.931f)/.014f)*lower*gate(471,552,21,x);
   col+=V(42,31,19)*bell((r-.927f)/.019f)*gate(462,495,17,x)*gate(145,159,14,y);
   col+=V(91,89,77)*gate(.926f,.95f,.017f,r)*bell((x-503)/13)*lower*(1-angle*.85f);
   col+=V(58,29,23)*g(x,y,490,145,11,8)*a.focus;
   col+=V(17,16,24)*g(x,y,551,222,25,11)*smooth(.75f,.98f,r);
   col+=V(58,32,11)*bell((x-468)/5)*bell((y-179)/6);
  }else{
   float outer=smooth(654,692,x);
   col+=V(116,114,104)*arc*(.12f+.31f*lower+.47f*outer);
   col+=V(27,25,21)*arc*outer;
   col+=V(23,18,13)*smooth(.951f,.991f,r)*lower;
   col+=V(37,21,9)*g(x,y,718,209,8,9)*smooth(.86f,.97f,r);
  }
  return Sample{view,col};
 });
 c.draw(optic,[](const Sample&s){return Pixel{s.p,s.c};});
}
// Cellular acetate is translucent at its narrow amber borders. Gather
// transmitted room light before drawing the shell so a sample on the
// reverse face never reads the sample beside it on the same tube.
inline void coating(Canvas&image,Model&mount,const Action&a){
 for(int layer=0;layer<int(mount.sheets.size());layer++){
  auto&obj=mount.sheets[layer];
  bool rim=layer==0||layer==3,far=layer==3;
  bool brass=layer==2||layer==5;
  bool bridge=layer==6||layer==7||layer==8;
  bool arm=layer>8;
  if(!arm)obj.shadeNormals([&](Sample&s,V n,float u,float v){
   V p=s.p;
   float x=p.x,y=p.y;
   V view=a.rotate(n)/a.scale;
   float incidence=sat(view.z);
   if(view.z<=.04f)return;
   float fres=optics::fresnel(incidence,1/1.478f);
   float nick=noise(.92f*x,.74f*y,18u);
   float glaze=.61f*noise(.43f*x,.63f*y,617u)+.36f*nick;
   V normal=unit(n+V(glaze,nick,0)*.018f);
   V bounced=optics::bounce(-a.rotZ,normal);
   optics::Ray ray(p,bounced,a);
   V q=ray.plane(.83f,2080,93);
   V h=ray.plane(2.01f,3610,152);
   V lamp;
   if(q.z>0){
    float panel=smooth(-24,-8,q.y)*smooth(10,1.4f,q.y);
    float jamb=gate(-1.15f,1.73f,.84f,q.x);
    lamp+=V(218,196,151)*jamb*panel;
    lamp+=V(158,149,129)*g(q.x,q.y,-8,-13,3.1f,4.2f);
    lamp+=V(138,113,88)*g(q.x,q.y,-4.2f,6.3f,2.8f,2.8f);
    float pane=gate(-2.1f,6.2f,1.74f,q.x)*gate(2.4f,11,1.37f,q.y);
    lamp+=V(68,91,121)*pane;
   }
   if(h.z>0){
    lamp+=V(127,164,192)*gate(-5.7f,-1.4f,1.23f,h.x)*gate(-2,9,2.37f,h.y);
    lamp+=V(228,185,119)*gate(2,4.9f,1.19f,h.x)*gate(-6,3.7f,2,h.y);
   }
   V luminous;
   if(rim||bridge){
    V t=optics::crossInterface(-a.rotZ,normal,1/1.478f);
    V refract=a.rotate(t)/a.scale;
    float lower=smooth(179,222,y);
    float narrow=1.21f+1.26f*incidence+2.36f*(1-lower);
    V behind=fetch(image,image.view(a.project(p)+refract*(narrow+1.4f)));
    float fault=noise(.192f*x,.148f*y,729u)+.37f*noise(.42f*x,.53f*y,234u);
    float tortoise=smooth(-.27f,.57f,fault+.48f*smooth(177,218,y));
    float density=.60f+.75f*(1-tortoise);
    float absorb=expf(-narrow*density);
    luminous+=behind*V(absorb*.68f,absorb*absorb*.49f,absorb*absorb*.27f);
    if(rim){
     float backscatter=smooth(.14f,.91f,incidence);
     luminous+=V(57,42,24)*backscatter*tortoise*absorb;
     luminous+=V(43,29,9)*g(x,y,469,203,3.64f,4.9f)*absorb;
     float amber=gate(731,742,7,x)*gate(180,207,11,y);
     if(far)luminous+=V(111,74,49)*amber*sat(incidence+.21f)*(.7f+glaze);
     float edge=gate(.52f,.92f,.27f,incidence)*lower;
     if(!far){
      luminous+=V(17,34,49)*edge*gate(538,569,21,x)*(.5f+.49f*tortoise);
      luminous+=V(16,13,8)*edge*gate(487,508,13,x)*(.21f+.79f*tortoise);
     }
    }
    if(bridge)luminous*=.61f;
   }
   float speck=1+.057f*nick+.094f*glaze;
   float energy=std::min(.98f,.51f*sqrtf(fres/.05f))*speck;
   float amount=(rim?.57f:brass?.87f:bridge?.39f:.45f);
   if(rim&&far){
    amount*=1.61f;
    luminous+=V(59,63,72)*smooth(675,715,x)*gate(208,226,9,y)*(.49f+.49f*glaze);
    luminous+=V(143,109,71)*g(x,y,714,215,4.3f,4.1f)*incidence;
   }
   if(rim&&!far){
    luminous+=V(32,46,61)*smooth(-.02f,-.4f,n.y)*gate(518,555,24,x)*gate(211,236,19,y);
    luminous+=V(61,52,42)*g(x,y,484,227,7,6)*smooth(.61f,.92f,incidence);
   }
   s.c=s.c*speck+luminous+lamp*(energy*amount);
   if(rim&&!far){
    float lower=smooth(187,224,y),profile=smooth(.05f,.259f,a.yaw);
    s.c*=1-.54f*lower*profile*smooth(544,495,x);
    s.c*=1-.18f*lower;
    s.c*=1-.14f*g(x,y,465,204,7,19);
    s.c+=V(94,49,18)*g(x,y,467,178,5.1f,4.7f)*incidence;
   }
  });
  image.draw(obj,[&](const Sample&s){return Pixel{a.project(s.p),a.sunlight(s.c,s.gain)};});
 }
}
inline void lenses(Canvas&c,const Action&a){refract(c,a,true);refract(c,a,false);}
}
