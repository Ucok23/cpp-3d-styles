#pragma once
// The sheltered inlet turns back towards a paler eastern headland. Its foot
// is folded into the flooded gully while a sunlit rib faces the open sea.
namespace Inlet {
 constexpr V shelf[]={
  {9,299,15},{17,306,9},{23,306,13},{30,309,12.3},
  {38,302,13.9},{55,289,10.6},{50,320,12},{34,354,11}
 };
 constexpr V shoulder[]={
  {3,304,23.9},{10,309,21},{19,315,23},{30,314,24.2},
  {38,311,22.3},{49,308,22.6},{46,332,19},{26,355,15}
 };
 inline V control(const V *chain,float d){
  int i=int(d);
  return spline(chain[max(0,i-1)],chain[i],chain[min(7,i+1)],chain[min(7,i+2)],d-i);
 }
 inline Vertex surface(float u,float v){
  float k=coast.size()*u;
  if(k<22||k>=29)return Headland::wall(u,v);
  float blend=gate(k,23.11f,27.91f,.93f);
  if(blend<.001f)return coastBack(u,v);
  auto r=rim(coast,u);
  V a=control(shelf,k-22),b=control(shoulder,k-22);
  float z=mix(r.bottom.z,r.top.z,v);
  V p=z<a.z?Headland::ramp(r.bottom,a,z,.18f):
      z<b.z?Headland::ramp(a,b,z,.16f):Headland::ramp(b,r.top,z,.11f);
  V dir=norm(mix(V(-.61f,-1,0),V(1,.07f,0),S(23.4f,28.6f,k)));
  float x=p.x,y=p.y,h=p.z;
  float large=fb(p*.072f,4);
  float m=fb(p*.25f,4),f=fb(p*1.01f,3);
  float rain=fb(V(x*.46f,y*.12f,h*.103f),3);
  auto joint=Headland::stone(p,1,0);
  auto weather=Headland::blocks(x+.46f*z+.61f*m,y+.73f*z+.31f*m,5.41f,1963);
  float shade=pulse(x-.47f*h,19.23f,3.7f)*pulse(h,21.7f,9);
  float saddle=pulse(x+.21f*h,32.83f,3.71f)*pulse(h,20.1f,7.31f);
  float eye=pulse(x,29.4f,4.07f)*pulse(h,13.9f,6.31f);
  float ripple=pulse(x-.43f*h,32.f,1.28f)*pulse(h,14.3f,6.3f);
  float upland=gate(h,9,23,6);
  float shift=.93f*large+.21f*m+.17f*f+1.34f*weather.lift+.73f*joint.relief+.47f*rain;
  shift-=3.21f*shade+2.71f*eye+1.33f*ripple+2.31f*saddle;
  shift+=2.37f*pulse(x-.37f*h,35.7f,6.91f)*pulse(h,15.3f,11.1f);
  shift+=.73f*atan_step(19*rain)+.68f*atan_step(12*m);
  shift-=3.11f*pulse(x+.34f*h,40.6f,3.1f)*pulse(h,20,8.7f);
  shift+=1.83f*pulse(x,47.7f,7.93f)*pulse(h,15.1f,7.3f);
  shift-=1.41f*pulse(x-.71f*h,28.71f,2.17f)*pulse(h,21.3f,11.1f);
  shift+=1.17f*Headland::angular(x-.31f*h-32.6f+.76f*rain+.43f*m,7.4f)*upland;
  shift+=1.83f*Headland::angular(x+.53f*h-47.5f,12.f)*upland;
  shift+=1.17f*Headland::angular(x-.47f*h-42.1f,5)*pulse(h,10,12);
  shift+=2.61f*pulse(h,5.43f,6.81f)*pulse(x,36,9);
  shift+=1.61f*m*S(7,1,h);
  auto bedding=Bedding::measure(p,1);
  shift+=.76f*bedding.relief*gate(x,25,56,7)*gate(h,3,24,6);
  shift+=1.14f*pulse(x+.87f*h,48.f,2.31f)*pulse(h,11,7.61f);
  shift-=1.61f*pulse(x-.43f*h,26.07f,1.31f)*pulse(h,18.7f,7.31f);
  shift*=1-S(.83f,1,v);
  p+=dir*shift;p.z+=.41f*large+.26f*f;
  float ochre=S(19.7f,28.4f,h+3.71f*large+1.36f*rain-1.7f*S(32,41,x));
  float dark=S(14,4,h+.28f*(x-29)+.37f*f+1.19f*m);
  float rear=S(35.f,26.f,x-.17f*(h-16)+.57f*rain);
  float cove=1-S(17,29,x+.13f*(h-15)+1.73f*large+.71f*m);
  V pale=V(219,183,135)*(1+.084f*large+.093f*f);
  V rust=V(196,115,51)*(1+.19f*rain+.16f*m);
  V old=mix(V(121,115,107),V(74,77,74),S(-.16f,.37f,large));
  V c=mix(pale,rust,sat(ochre+.47f*rear));
  c=mix(c,old,sat(dark+.34f*eye));
  c=mix(c,V(72,58,46)*(.82f+.37f*m+.31f*large),cove*S(35,27,h));
  c*=1-.47f*shade-.53f*eye-.66f*ripple-.41f*saddle;
  c*=1-.47f*joint.split-.29f*weather.chasm;
  c+=V(21,17,14)*joint.side*(.37f+.63f*upland);
  c*=1+.17f*m+.11f*rain+.14f*f;
  if(blend<1.f){
   Vertex q=coastBack(u,v);
   return {mix(q.p,p,blend),mix(q.col,c,blend),blend<.5f?q.mat:SANDSTONE};
  }
  return {p,c,SANDSTONE};
 }
}
struct Pinnacle {
 V toe,peak;
 float breadth,depth,angle;
 V c;
 float bevel;
};
inline void pinnacle(Scene &s,Pinnacle shape,int segments,int rings,u32 mat){
 float ca=cosf(shape.angle),sa=sinf(shape.angle);
 s.grid(segments,rings,[&](float u,float v,int,int){
  float t=sat(v*1.059f-.059f);
  float k=TAU*u;
  float x=cosf(k),y=sinf(k);
  float z=mix(-2.1f,shape.peak.z,v);
  float span=powf(1.f-v,shape.bevel*(mat==LEE?1.f:.73f));
  float tilt=.113f*sinf(k*3+v*2.77f)+.092f*cosf(k*5-v*1.03f)+.049f*sinf(k*11+v*.93f);
  auto tapered=[](float q){return std::copysign(powf(fabsf(q),.81f),q);};
  V shore{tapered(x)*shape.breadth,tapered(y)*shape.depth,0};
  V side{shore.x*ca-shore.y*sa,shore.x*sa+shore.y*ca,0};
  V p=mix(shape.toe,shape.peak,v)+side*(span*(1+tilt));
  p.z=z;
  float medium=fb(p*.31f,4);
  float broad=fb(p*.139f,4),fine=fb(p*1.37f,3),grain=fb(p*.73f,3);
  float slip=fb(V(p.x*.12f,p.y*.098f,p.z*.061f),3);
  float cut=p.x+.91f*p.z-.071f*p.y+.81f*broad+.47f*medium+.17f*grain;
  auto a=strike(cut,3.31f,6429,.83f);
  auto b=strike(p.x-.76f*p.z+.18f*p.y+1.31f*slip+.43f*medium,5.36f,216,.84f);
  float crack=bell(a.distance/(a.breadth*.28f));
  float fissure=bell(b.distance/(.31f*b.breadth));
  float fault=.43f*Headland::angular(a.distance,2.3f)-.37f*Headland::angular(b.distance,3.1f);
  float sliver=1.41f*broad+.89f*medium+.31f*grain+.16f*fine;
  float edge=S(1,.81f,v);
  V d=norm(side+up*(2.1f+.18f*shape.peak.z));
  float recess=bell((p.x+.56f*p.z-80.1f+.31f*medium)/1.21f)*pulse(p.z,4.51f,5.3f);
  auto joint=Bedding::measure(p,0);
  float cutOut=.62f*joint.relief;
  float hollow=pulse(p.x+.61f*p.z,71.86f,2.3f)*pulse(p.z,2.91f,4.37f);
  p+=d*((1.17f*sliver+.76f*fault+cutOut-.37f*crack-.26f*fissure-1.57f*recess-2.27f*hollow)*edge);
  p.z+=.63f*atan_step(12*medium)*edge+.17f*fine*edge;
  float h=sat((p.z-.71f)/8.73f+.17f*broad+.23f*medium);
  float rust=sat(.48f+.61f*slip+.28f*medium);
  V brown=mix(V(89,39,16),V(174,98,41),rust);
  V ochre=shape.c*(.93f+.21f*slip+.19f*medium+.11f*fine);
  V c=mix(brown,ochre,h);
  if(mat==LEE)c=mix(V(36,38,42),V(73,71,63),S(2,10,p.z))*(.89f+.37f*broad+.24f*grain);
  c*=sat(1-.39f*crack-.30f*fissure-.61f*recess-.79f*hollow);
  c*=1-.58f*pulse(p.x-.37f*p.z,75.9f,2.1f)*S(9,3,p.z);
  c+=V(13,9,3)*S(5,11,p.z);
  return Vertex{p,c,mat};
 });
}
void spires(Scene &s){
 const V honey(217,162,94),pale(231,182,109),basalt(125,79,44);
 Pinnacle horns[]={
  {{72,285,0},{71.93f,285.07f,16.67f},11.7f,10.6f,-.29f,pale,.81f},
  {{82,284,0},{79.21f,281.31f,11.16f},10.2f,8.31f,-.37f,honey,.81f},
  {{68,291,0},{64.12f,290.87f,14.28f},8.34f,6.7f,.21f,pale,.81f},
  {{63,294,0},{61.37f,297.86f,10.91f},6.57f,7.13f,.13f,honey,.86f},
  {{63,281,0},{61.07f,287.71f,7.1f},7.3f,6.14f,.18f,basalt,.74f},
  {{71,280,0},{69.1f,282.1f,8.91f},8.62f,5.07f,.41f,honey,.62f},
  {{86,286,0},{82.7f,284.31f,7.89f},6.5f,7.21f,-.57f,honey,.72f},
  {{55,284,0},{51.31f,277.55f,3.12f},7.11f,5.17f,.61f,basalt,.71f},
  {{60,273,0},{58.17f,276.71f,2.26f},4.1f,4.71f,.29f,basalt,.76f}
 };
 for(auto &v:horns)pinnacle(s,v,92,55,PINNACLE);
 Pinnacle rear[]={
  {{59,334,0},{60.31f,335.13f,11.39f},9.61f,6.79f,-.21f,basalt,.76f},
  {{52,324,0},{52.81f,325.62f,10.21f},13.3f,9.34f,-.36f,basalt,.65f},
  {{66,333,0},{63.91f,332.16f,6.77f},7.31f,6.94f,.24f,basalt,.71f},
  {{69,336,0},{68.73f,337.28f,4.22f},6.63f,7.35f,-.19f,basalt,.73f}
 };
 for(auto &v:rear)pinnacle(s,v,77,41,LEE);
}
inline Vertex bluff(float u,float v){return Inlet::surface(u,v);}
