#pragma once
#include "dioptric.h"
#include "street.h"
// Rays from the subject travel toward the lens along +Z in camera space.
// The objects below form the café return, just outside the camera frustum.
// Spatial coordinates on the return wall are in units of one mullion width.
namespace optics {
struct Ray{
 V p,d;
 Ray(V point,V outgoing,const Action&a){
  d=a.rotate(outgoing)/a.scale;
  p=a.project(point)-V(530,180,0);
 }
 V plane(float psi,float dist,float wool)const{
  V normal{sinf(psi),0,cosf(psi)};
  V right{normal.z,0,-normal.x};
  float den=dot(d,normal);
  if(den<.16f)return {-1.e4f,-1.e4f,-1};
  V hit=p+d*((dist-dot(p,normal))/den);
  return {dot(hit,right)/wool,hit.y/wool,den};
 }
};
inline V wall(V q,const Action&a,float back){
 if(q.z<=0)return {};
 float u=q.x,v=q.y;
 // Dented polished brass at the return jamb. The dark side housing
 // turns into a second, smaller sash and openings to the sky.
 float d=u+.21f*v+.0137f*v*v;
 float window=smooth(.045f,.259f,a.yaw);
 d+=.23f*window-.074f;
 float tooth=noise(.81f*u,.16f*v,879u)+.74f*noise(1.8f*u,.52f*v,84u);
 d+=.12f*tooth;
 // Dirt and wear on the brass break the narrow, very bright return.
 float chip=.13f*noise(u*2.7f,v*.92f,673u)+.07f*noise(u*7.4f,v*2.3f,533u);
 float hi=bell((d+.07f+chip*1.11f)/(.451f+chip*.57f+.17f*window));
 float lip=gate(-1.03f,-.23f,.26f,d);
 float light=1.07f+.25f*smooth(6,-9,v)+.18f*noise(d*.77f,v*.15f,81u)+chip;
 light*=1-.28f*gate(-2.54f,-2.38f,.18f,v)*smooth(.6f,-.7f,d);
 V c=V(247,206,143)*(hi*light);
 c+=V(111,79,56)*lip;
 c+=V(161,145,113)*bell((d+1.29f)/.18f)*gate(-10,-.16f,2.7f,v);
 c+=V(48,49,32)*bell((d+1.33f)/.36f)*gate(-4,4,2,v);
 c+=V(24,18,12)*bell((d+.27f)/1.63f);
 c+=V(122,72,31)*g(d,v,-.43f,2.7f,.71f,.61f);
 // The lit edge of the jamb is framed by an old fanlight. The
 // glass carries a dim mirror of its brass muntins in the overhang.
 if(d<-.14f){
  float archX=d+.22f*v+4.7f,archY=v+5.5f;
  float fan=atan2f(archX,archY);
  float length=sqrtf(archX*archX+archY*archY);
  float ray=bell((sin(fan*6.9f)+.27f*tooth)/.47f);
  float cut=gate(.47f,4.9f,.51f,length)*gate(-6.1f,-.91f,1.2f,d)*gate(-7,-3,1.11f,v);
  c+=V(121,94,68)*ray*cut*(.76f+.38f*tooth);
  c+=V(37,30,24)*bell((length-4.6f)/.29f)*cut;
  float divider=bell((d+4.9f+.18f*v)/.51f)*gate(-5,-.6f,2.3f,v);
  c+=V(37,23,17)*divider+V(8,7,11)*gate(-4,-2,1.5f,d);
  c+=V(22,18,17)*bell((d+3.42f+.17f*v)/.34f);
  c+=V(34,19,14)*gate(-5.8f,-2.37f,1.47f,d)*gate(-7,-4.61f,1.57f,v);
  c+=V(38,29,11)*g(d,v,-1.9f,-2.4f,1.1f,2.f);
  c+=V(83,68,34)*g(d,v,-3.4f,-5.5f,.28f,1.7f);
  c+=V(18,27,29)*g(u,v,-.6f,3.7f,3.1f,2.8f);
  c+=V(7,13,18)*bell((d+4.71f)/2.4f)*gate(-2.8f,3.7f,2.63f,v);
  c-=V(12,9,5)*g(u,v,-4.6f,.85f,2.6f,3.f);
  float night=gate(-4.4f,-1.23f,.57f,d)*gate(-1.1f,4.5f,2,v);
  c*=1-.47f*night;
  return c;
 }
 float x=d-.54f,y=v-.27f*d;
 float mull=.62f*bell((x-.77f)/.23f)+bell((x-2.78f)/.089f)+.62f*bell((x-3.28f)/.23f);
 float rail=gate(.98f,1.35f,.16f,y)+gate(-2.5f,-2.21f,.09f,y);
 float opening=smooth(-.17f,.61f,x);
 V sky=mix(V(52,67,81),V(151,146,131),smooth(1.5f,-2.9f,y));
 sky+=V(47,52,61)*noise(.54f*x,.84f*y,155u);
 sky+=V(23,14,10)*noise(1.72f*x,.48f*y,88u);
 sky*=1-.69f*sat(mull+rail);
 float slit=d+.67f*v+.18f*noise(1.2f*x,.35f*y,155u);
 for(int i=0;i<6;i++){
  float center=.22f+.61f*i+(.13f*i)*(.31f+.11f*v);
  float spec=bell((slit-center)/(.095f+.02f*i));
  float fade=gate(-6+i*.6f,2.1f+.18f*i,.55f,v);
  sky+=V(81,69,53)*spec*fade;
  sky-=V(28,22,24)*bell((slit-center+.21f)/.21f)*fade;
 }
 // A passerby and the rim of a small lamp cross the reflected pane.
 float walk=19.17f-.114f*a.f;
 if(a.f>290)walk=(a.f-410)*.076f-.06f;
 float wobble=.093f*sinf(.41f*a.f);
 float person=g(x,y,walk,.84f+wobble,.396f,.465f);
 person=max(person,g(x,y,walk+.13f,2.71f+wobble,.76f,1.77f));
 sky*=1-.68f*smooth(.22f,.55f,person);
 sky+=V(168,144,78)*g(x,y,2.6f,-1.4f,.18f,.25f);
 sky+=V(151,190,204)*g(x,y,1.45f,-.52f,.24f,.49f);
 float lamps=gate(-.27f,.27f,.09f,x-1.17f)*gate(-3.41f,-2.94f,.11f,y);
 sky+=V(76,63,31)*lamps;
 float figure=g(x,y,-.14f,3.34f,.64f,.79f);
 sky*=1-.81f*figure;
 float repeat=.43f*noise(1.84f*x,1.09f*y,815u)+.24f*noise(2.91f*x,3.34f*y,163u);
 c+=sky*opening*(1+repeat)*(back?.85f:1);
 return c;
}
struct Room {
 float pane;
 Room(const Action&a){
  // The tracking camera arcs toward the corner. Distant street and
  // close jamb move by different amounts. Resolve that camera movement
  // in addition to the change in reflection due to the head turn.
  cafe::Frame view(a);
  float pan=atan2f(108-view.drift,1350);
  pane=1.526f+pan*.42f+.175f*a.yaw;
 }
};
inline V returns(const Lens::OpticalPath&rx,const Action&a,bool far,const Room&room){
 Ray view(rx.front,rx.reflection,a),ghost(rx.second,rx.ghost,a);
 const float skin=rx.coating;
 const float rear=rx.veil*rx.transmission;
 if(far){
  // Reflections leave the glass at two distinct points with different
  // directions. The off-camera brass window and its sill stay in the room.
  V q=view.plane(room.pane,3690,11.3f);
  V r=ghost.plane(room.pane,3690,11.3f);
  V stretch{.0344f,.05f,1};
  V front=wall(q*stretch,a,0);
  V back=wall(r*stretch,a,1);
  return front*std::clamp(.82f*sqrtf(skin/.11f),.57f,1.13f)
      +back*std::clamp(.23f*sqrtf(rear/.048f),.16f,.28f);
 }
 // A dark table, a less luminous sash, and the shorter pair of
 // horizontal seams visible through the front glass.
 V p=view.plane(.885f,2260,71);
 V c;
 if(p.z>0){
  float u=p.x,v=p.y;
  c+=V(12,6,4)*g(u,v,-7,-6,4,7);
  c+=V(6,8,9)*g(u,v,-12,-4,4,6);
  c+=V(26,24,22)*g(u,v,-1,-8,1.1f,3);
  c+=V(8,16,21)*g(u,v,3.7f,1.3f,2,5);
  c+=V(14,8,5)*g(u,v,6,-2,2,8);
  c+=V(6,4,7)*noise(.33f*u,.127f*v,741u)*gate(-5,4,3,v);
 }
 V q=ghost.plane(.885f,2260,71);
 if(q.z>0){
  c+=V(26,21,18)*g(q.x,q.y,-1,-8,1.61f,3);
  c+=V(8,13,14)*g(q.x,q.y,3.7f,1.3f,2.11f,4);
 }
 return c*sqrtf(skin/.055f);
}
}
