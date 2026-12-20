#pragma once
#include "portrait.h"
#include "skin_light.h"
#include "brows.h"
#include "returns.h"
namespace face {
// A separate globe, corneal cap and iris plane for each eye. The globe turns
// under the lid. The visible iris is refracted through the moving wet cap.
struct Eye {
 bool far;
 const Action&a;
 float x0,x1,span,rad,cornealRad,irisRad,irisPlane;
 float opening,blink,lookX,lookY,xmid,ymid;
 V center,axis,corneaCenter,east,north;
 Eye(bool second,const Action&pose):far(second),a(pose){
  x0=far?640.f:470.2f;x1=far?684.2f:546.6f;span=x1-x0;
  xmid=far?660.8f:505.35f;ymid=far?160.7f:165;
  rad=far?36:42;irisRad=far?14.46f:16.15f;cornealRad=far?22:26.4f;
  center={xmid,ymid,(far?-124.f:-29.f)-rad};
  blink=sat(a.blink+(far?-.18f:0.f)*a.blink*(1-a.blink));
  opening=a.lift*(far?.7f:1);
  lookX=(far?657.7f:507.77f)+a.eyeX*(far?.76f:.95f)-a.yaw*(far?3:1.85f);
  if(!far)lookX+=1.84f-1.62f*smooth(.047f,.183f,a.yaw);
  lookY=(far?158.8f:160.87f)+a.eyeY+.74f*smooth(.07f,.28f,a.yaw)+blink*1.47f;
  // Look up through the lens. Follow only part of the rotation with
  // the lid, allowing a trace of the lower sclera into the light.
  opening+=far?.41f:.37f;
  opening+=(far?.72f:1.28f)*bell((a.f-390)/12.3f);
  opening+=(far?.42f:.79f)*bell((a.f-306)/8.13f);
  float dx=lookX-xmid,dy=lookY-ymid;
  axis=unit({dx,dy,sqrtf(rad*rad-dx*dx-dy*dy)});
  irisPlane=sqrtf(rad*rad-sq(irisRad));
  corneaCenter=center+axis*(irisPlane-sqrtf(sq(cornealRad)-sq(irisRad)));
  east=unit(cross(V(0,1,0),axis));north=unit(cross(axis,east));
 }
 float arch(float u)const{return smooth(0,.30f,u)*smooth(1,.67f,u);}
 float edge(float u,bool above)const{
  static constexpr float nearU[][2]={{0,169.4f},{.16f,165.4f},{.32f,161.4f},{.48f,158.2f},{.594f,157.2f},{.68f,157.5f},{.774f,158.94f},{.846f,162.2f},{.936f,169.1f},{1,172.6f}};
  static constexpr float nearL[][2]={{0,169.4f},{.17f,175.5f},{.37f,178.5f},{.516f,179.7f},{.603f,179.3f},{.697f,177.8f},{.751f,175.1f},{.85f,172.6f},{.927f,173.1f},{1,172.6f}};
  static constexpr float farU[][2]={{0,162.2f},{.16f,158},{.33f,154.9f},{.52f,154.4f},{.69f,155.1f},{.84f,158.6f},{1,165}};
  static constexpr float farL[][2]={{0,162.2f},{.175f,171.6f},{.341f,173.6f},{.482f,172.2f},{.644f,169.8f},{.87f,166.5f},{1,165}};
  u=sat(u);
  float upper=far?curve(farU,u):curve(nearU,u)-1.07f*arch(u);
  float lower=far?curve(farL,u):curve(nearL,u)+.49f*arch(u);
  float q=arch(u);
  upper-=q*(opening-1.55f*a.focus);
  if(far)upper+=.54f*q;
  else upper-=.86f*bell((u-.59f)/.23f)+1.28f*a.focus*q;
  if(!far)lower+=.07f*q+.58f*a.focus*q;
  if(far)lower+=.66f*q;
  if(!far)upper-=.27f+.23f*bell((u-.56f)/.18f)*a.focus;
  lower+=q*(a.lower-.23f*a.focus)*(far?.77f:1);
  if(!far)lower-=.71f*bell((u-.44f)/.2f)*a.focus;
  // Close on a slightly oblique seam. The lower lid carries a small
  // fraction of the excursion. The margin itself remains rounded.
  float seal=far?166.1f-1.84f*u:175.4f-6.54f*u+.68f*sinf(3.68f*u);
  float compression=a.orbital*bell((u-.23f)/.16f)*(far?.41f:1.26f);
  float marginRipple=.36f*sinf(u*14.3f-1.6f)*bell((u-.65f)/.36f);
  upper+=marginRipple+.16f*compression-.49f*a.focus*gate(.38f,.62f,.22f,u);
  lower+=.5f*marginRipple-.43f*compression;
  if(!far){
   lower+=.54f*gate(.42f,.61f,.21f,u)-.21f*blink;
   upper+=1.11f*q-.39f*a.focus*gate(.23f,.56f,.16f,u);
   upper+=.37f*smooth(.62f,.79f,u);
   seal+=1.79f*q+.81f*bell((u-.23f)/.31f)+1.04f*a.downjaw;
  }
  seal=mix(.52f*lower+.48f*upper,seal,smooth(0,.18f,u)*smooth(1,.81f,u));
  float line=above?min(upper,lower):lower;
  return mix(line,seal,blink);
 }
 static float sphere(float x,float y,V c,float radius){
  return c.z+sqrtf(max(.01f,sq(radius)-sq(x-c.x)-sq(y-c.y)));
 }
 float eyeZ(float x,float y)const {
  float q=sphere(x,y,center,rad),w=sphere(x,y,corneaCenter,cornealRad);
  return max(q,w);
 }
 float front(float x,float y)const{
  float u=(x-x0)/span,z=skull(x,y);
  return mix(z+1.5f,max(z+2.f,eyeZ(x,y)),smooth(-.05f,.235f,u)*smooth(1.01f,.76f,u));
 }
 Sample globe(float u,float v)const{
  float x=x0+span*u;
  float hi=edge(u,true),lo=edge(u,false);
  float y=mix(hi-.22f,lo+.22f,v);
  V p{x,y,eyeZ(x,y)};
  bool cap=p.z>sphere(x,y,center,rad)+.01f;
  V n=unit(p-(cap?corneaCenter:center));
  V incident=-a.rotZ;
  float eta=1/1.376f,c1=-dot(n,incident);
  V refracted=incident*eta+n*(eta*c1-sqrtf(max(0.f,1-sq(eta)*(1-c1*c1))));
  float depth=(irisPlane-dot(p-center,axis))/min(-.01f,dot(refracted,axis));
  V spot=p+refracted*max(0.f,depth)-center;
  float dx=dot(spot,east)/irisRad,dy=dot(spot,north)/irisRad;
  float r=sqrtf(dx*dx+dy*dy),theta=atan2f(dy,dx);
  // Radial muscle, limbal ring and an amber crypt pattern in the iris.
  float phase=theta*31+1.5f*sinf(6*theta)-1.7f*r+noise(dx*11,dy*11,47u);
  float fibrous=sinf(phase)+.73f*sinf(2.6f*phase+.4f*noise(19*dx,21*dy,81u));
  float crypt=noise(dx*14,dy*14,32u);
  float pupil=(far?.421f:.471f)-.042f*a.sun+.013f*noise(a.f*.061f,22,51u);
  V iris=V(29,23,14)+V(4,3,2)*fibrous+V(5,4,4)*crypt;
  iris+=V(11,5,2)*bell((r-.61f)/.11f);
  iris+=V(3,3,3)*bell((r-.78f)/.1f);
  float turn=smooth(.068f,.252f,a.yaw);
  iris*=.177f+.58f*smooth(-.46f,.74f,dy)+.197f*a.sun;
  iris+=V(5,3,1)*smooth(.19f,.78f,r)*smooth(.49f,-.33f,dx)*smooth(-.4f,.36f,dy);
  iris+=V(4,6,5)*bell((dx+.36f)/.48f)*bell((dy-.56f)/.3f)*(1-turn);
  iris+=V(6,4,1)*bell((r-.51f)/.26f)*smooth(.21f,.83f,dy);
  iris*=1-.46f*bell((dx-.14f)/.38f)*bell((dy+.2f)/.6f);
  iris=mix(iris,V(7,6,5),smooth(.81f,.994f,r));
  iris=mix(V(3,3,2),iris,smooth(pupil-.04f,pupil+.058f,r));
  V tissue=far?V(148,101,72):V(27,16,16);
  if(far){
   tissue+=V(29,19,14)*bell((u-.67f)/.17f);
   tissue+=V(26,16,12)*bell((u-.63f)/.17f)*gate(.06f,.68f,.26f,v);
   tissue*=1-.38f*smooth(.67f,.89f,u);
   iris+=V(8,7,0)*smooth(.45f,.78f,r);
  }else{
   tissue+=V(57,46,38)*bell((u-.724f)/.059f)*(1-.41f*a.focus);
   tissue+=V(17,13,9)*bell((u-.285f)/.11f)*smooth(.46f,.83f,v);
   tissue+=V(46,25,17)*turn*gate(.371f,.621f,.171f,u);
   tissue+=V(40,38,37)*bell((u-.635f)/.072f)*gate(.48f,.82f,.14f,v);
   tissue+=V(22,19,17)*g(u,v,.668f,.79f,.055f,.22f);
   tissue+=V(16,17,15)*g(u,v,.674f,.43f,.072f,.34f);
   tissue+=V(14,11,9)*g(u,v,.622f,.88f,.062f,.17f);
   tissue-=V(21,10,6)*g(u,v,.693f,.41f,.016f,.27f)*a.focus;
   tissue+=V(3,3,2)*g(u,v,.72f,.68f,.067f,.26f);
   tissue+=V(5,5,9)*smooth(.48f,.16f,u);
   tissue+=V(14,6,3)*bell((u-.791f)/.092f);
   tissue+=V(23,13,7)*bell((u-.451f)/.087f)*a.sun;
  }
  // Fine capillary paths branch toward the limbus. Their phase is
  // tied to the moving globe, including while the eye is covered.
  float red=0;
  for(int k=0;k<3;k++){
   float branch=dy+.27f*k-.41f*dx+.19f*sinf(4.7f*dx+2.11f*k)+.037f*noise(31*dx,15*dy,k*7u);
   red+=bell((branch-.017f*k)/.046f)*smooth(.87f,1.42f,r);
  }
  tissue+=V(8,-6,-8)*red;
  tissue*=.34f+.66f*smooth(.043f,.26f,u)*smooth(.986f,.812f,u);
  if(!far)tissue+=V(9,6,5)*gate(.624f,.72f,.11f,u)*smooth(155,173,y);
  V c=mix(iris,tissue,smooth(.88f,1.112f,r));
  if(!far){
   c*=1-.61f*smooth(.74f,.87f,u);
   c*=1-.84f*smooth(.7f,.87f,u)*a.focus;
   c*=1-.59f*gate(.64f,.75f,.11f,u)*turn;
   c*=1-.34f*gate(.19f,.31f,.09f,u)*(1-a.focus);
   c+=V(4,4,7)*bell((u-.39f)/.16f);
   c+=V(10,7,3)*g(u,v,.462f,.62f,.162f,.34f)*a.focus;
   c+=V(4,4,5)*g(u,v,.48f,.21f,.28f,.16f);
  }
  if(!far)c=mix(c,V(55,29,25),.72f*smooth(.26f,.02f,u));
  float shadow=.26f+.78f*smooth(.12f,8.11f,y-hi);
  c*=shadow*(1-.28f*bell((lo-y)/1.68f));
  // The narrow image of a room lamp sweeps over the cornea. A dark
  // mullion divides the return. The diffuse iris lies behind the tear film.
  V direction=optics::bounce(-a.rotZ,n);
  optics::Ray reflected(p,direction,a);
  V window=reflected.plane(.59f,2040,92.f);
  V room=reflected.plane(.056f,1700,102.f);
  V lamp;
  float wet=optics::fresnel(max(0.f,c1),1/1.337f);
  if(window.z>0){
   float width=1.23f+.11f*a.sun;
   float pane=bell((window.x+.18f)/width)*bell((window.y+5.31f)/1.74f);
   float doublet=.61f*bell((window.x-1.35f)/.38f)*bell((window.y+5.86f)/1.64f);
   float slit=gate(-1.27f,1.1f,.42f,window.x)*bell((window.y+1.73f)/1.45f);
   float divide=smooth(.07f,.43f,fabsf(window.x-.43f));
   lamp+=V(211,184,161)*((pane+.31f*doublet)*divide+.42f*slit);
   lamp+=V(134,127,118)*g(window.x,window.y,.64f,-2.47f,.71f,1.51f);
   lamp+=V(143,126,98)*g(window.x,window.y,-2.71f,-3.65f,.81f,1.27f);
  }
  if(room.z>0){
   float panel=g(room.x,room.y,-.73f,-.56f,.61f,.91f);
   lamp+=V(137,145,149)*panel;
   lamp+=V(8,10,13)*g(room.x,room.y,-5.74f,-4.15f,6.81f,4.21f);
   lamp+=V(7,5,4)*g(room.x,room.y,-.16f,-2.f,4.3f,2.1f);
  }
  c+=lamp*std::clamp(sqrtf(wet/.025f),.74f,1.1f)*(.21f+.71f*shadow);
  if(!far){
   c+=V(13,8,4)*bell((u-.65f)/.078f)*bell((v-.76f)/.22f)*smooth(.91f,1.12f,r);
   c+=V(8,4,2)*smooth(.81f,.96f,r)*bell((v-.89f)/.12f);
   c+=V(13,7,3)*smooth(.65f,.91f,r)*bell((u-.48f)/.12f)*a.focus;
   c*=1-.36f*g(u,v,.46f,.6f,.169f,.4f)*smooth(.85f,.37f,r);
   c*=1-.32f*g(u,v,.33f,.62f,.166f,.33f);
   c+=V(12,9,6)*g(u,v,.53f,.19f,.03f,.061f);
   c+=V(22,19,13)*g(u,v,.593f,.193f,.012f,.043f);
   c+=V(31,26,22)*g(u,v,.577f,.261f,.014f,.061f);
  }else{
   c+=V(33,21,10)*bell((y-168)/5)*gate(650,674,6,x);
   c+=V(17,11,9)*smooth(.7f,1.3f,r);
   c+=V(15,13,8)*bell((r-.67f)/.16f)*smooth(.42f,.87f,v);
   c+=V(11,6,4)*bell((r-.51f)/.18f);
   c*=1-.57f*turn;
   c+=V(61,53,35)*g(u,v,.47f,.22f,.044f,.097f)*(1-turn);
  }
  if(!far){
   float bite=gate(.497f,.667f,.096f,u)*gate(.51f,.91f,.24f,v);
   c+=V(13,9,8)*bite*smooth(.81f,1.02f,r);
  }
  p.z=front(x,y);
  return {p,c,0};
 }
 Sample lid(float w,float v,bool above)const{
  float margin=far?6.f:24.f;
  float x=x0-margin+(span+margin*2)*w;
  float u=(x-x0)/span,rim=edge(u,above);
  float end=above?(far?128:122):(far?211:225);
  float y=mix(rim,end,v),t=fabsf(y-rim);
  if(far)x=min(x,farEdge(y)-.9f);
  float q=arch(u),overlap=gate(.13f,.82f,.22f,u);
  float seed=noise(.072f*x,.13f*y,141u)+.55f*noise(.186f*x,.196f*y,513u);
  float micro=skinTooth(x,y,.87f);
  float rimSpec=bell((t-1.61f)/1.5f);
  float lens=bell((u-(far?.54f:.674f))/.137f);
  float base=skull(x,y);
  float thickness=front(x,y)-base+1.43f;
  float z=base+.17f+(thickness+1.1f*rimSpec)*smooth(above?30.f:28.f,.3f,t)*overlap;
  V skin=pigment(x,y),flesh;
  float lit=far?.41f:smooth(-.07f,.29f,a.yaw);
  float gain=keyGain(x,y);
  if(above){
   float inner=smooth(.48f,.8f,u);
   float hood=gate(.24f,.72f,.19f,u);
   float marginT=10.8f+12.7f*blink+2.8f*(u-.66f)+1.03f*seed;
   marginT+=2.4f*inner+1.42f*a.browLift-1.32f*a.cheek+.49f*sinf(14*u);
   float fold=bell((t-marginT)/2.9f),strip=bell((t-6.5f-.19f*blink*t)/5.7f);
   float fall=smooth(0,.26f,u)*smooth(1,.79f,u);
   float pinch=bell((t-marginT-5.3f)/5.7f);
   float indent=bell((t-marginT+.77f)/1.56f);
   float tarsus=bell((u-.56f)/.19f)*bell((t-7.6f)/4.9f);
   z+=q*(1.31f*strip-1.84f*fold+1.21f*blink*strip);
   z+=hood*(1.21f*tarsus+1.91f*pinch-.97f*indent);
   z+=.31f*strip*seed-.11f*indent*micro;
   V tint=far?V(121,65,43):V(43,23,18);
   V slit=far?V(71,53,37):V(82,51,34);
   float track=far?bell((u-.43f)/.26f):bell((u-.628f-.024f*lit)/.152f);
   flesh=tint*(.64f+.34f*strip+.26f*blink);
   flesh+=slit*(track*(.31f+.74f*strip+.30f*blink));
   flesh+=V(25,20,11)*(lit*strip+blink*.35f)*track;
   flesh+=V(12,8,6)*blink*bell((u-.49f)/.37f);
   flesh*=1-.45f*fold;
   flesh+=V(11,8,5)*pinch*hood;
   flesh-=V(8,4,3)*indent*hood;
   flesh+=V(18,14,9)*tarsus*blink;
   flesh+=V(24,17,11)*tarsus*a.cheek*strip;
   if(!far)flesh-=V(12,7,6)*strip*inner*(1-blink);
   flesh*=1-.27f*blink+.15f*track*blink;
   flesh*=1-.25f*a.focus*(1-track)-.19f*a.focus*track;
   flesh+=V(11,7,4)*track;
   flesh+=V(14,13,13)*bell((u-.31f)/.16f)*bell((t-5)/6);
   flesh*=1-.44f*gate(-1,2.5f,2.3f,t)*bell((u-.78f)/.16f);
   flesh+=V(17,8,6)*bell((u-.619f)/.20f)*a.cheek*strip;
   flesh+=V(8,6,7)*noise(.32f*x,.55f*y,114u)*strip;
   if(!far)flesh*=1-(.12f+.38f*smooth(1.f,4.2f,opening))*(1-blink);
   if(!far)flesh+=V(23,17,15)*strip*blink*track;
   if(!far){
    flesh*=1-.22f*blink*strip*track;
    flesh+=V(12,9,7)*blink*gate(.41f,.52f,.19f,u)*bell((t-8)/8);
   }
   if(far){
    flesh*=1-.31f*blink;
    flesh+=V(39,29,21)*gate(.28f,.69f,.16f,u)*bell((t-8.3f)/4.31f);
    flesh+=V(24,14,9)*g(u,t,.61f,7.1f,.21f,5.41f);
   }
   flesh*=1-.59f*smooth(.731f,.92f,u)*(far?.3f:1);
   float line=bell((t-1.13f)/(2.37f+2.87f*blink));
   if(!far){
    float flicker=smooth(.28f,.51f,u)*smooth(.74f,.63f,u);
    flesh+=V(6,3,1)*strip*flicker*blink;
    flesh+=V(16,9,6)*blink*g(u,t,.642f,9.2f,.04f,2.76f);
    flesh+=V(16,10,7)*blink*g(u,t,.615f,13.2f,.112f,8.7f);
    flesh+=V(28,17,10)*gate(.43f,.639f,.134f,u)*bell((t-7.6f)/4.3f)*(1-.67f*blink);
    flesh+=V(15,13,12)*g(u,t,.524f,9,.091f,4);
    flesh-=V(12,7,5)*g(u,t,.557f,3.1f,.126f,2.61f)*blink;
    flesh-=V(11,6,4)*blink*g(u,t,.455f,5,.177f,4.3f);
   }
   if(!far){
    float spread=bell((u-.646f)/.156f)*bell((t-13.6f)/8.4f);
    float pin=bell((u-.576f)/.197f)*bell((t-8.5f)/4.3f);
    flesh*=1-.25f*pin*blink;
    flesh+=V(21,19,14)*spread*blink;
    flesh+=V(-4,1,3)*blink;
   }
   flesh=mix(flesh,V(11,4,4),line*(.89f+.11f*fall));
   flesh+=V::all(micro+4*seed)*(1-.54f*line);
   gain=1.1f+lit*15.8f*track;
  }else{
   // Two loose crescents of lower lid, broken by fine radial striations.
   float xi=(x-(far?655:503))/(far?36:53);
   float medial=smooth(.27f,.62f,u);
   float pad=gate(.24f,.64f,.26f,u);
   float weight=.27f+.86f*a.orbital+.23f*a.malar;
   float foldA=(far?179.1f:187.7f)+a.lower*.91f-.4f*xi-9.3f*xi*xi+1.19f*seed-1.07f*blink;
   foldA+=.59f*weight*medial-1.86f*weight*(1-medial)+1.11f*pad;
   float foldB=(far?187.4f:199.3f)+a.lower-5.1f*xi-15.3f*xi*xi+2.2f*sinf(3.9f*xi)+1.5f*seed-2.6f*a.cheek;
   foldB+=1.24f*medial-3.67f*weight*(1-medial);
   float drain=bell((y-foldB+.77f*xi+3.91f)/6.22f)*bell((u-.81f)/.19f);
   float bag=bell((y-foldB+3.6f)/8.7f);
   float trough=bell((y-foldB)/1.88f);
   float lip=bell((t-3)/2.65f);
   float crease=bell((y-foldA)/2.21f);
   float stria=noise(x*.59f+.162f*y,y*.065f,77u)+.52f*noise(.84f*x-.1f*y,.12f*y,33u);
   z+=q*(1.64f*lip-1.33f*crease+4.2f*bag-1.53f*trough-.36f*stria*lip);
   z+=pad*(.77f+1.28f*weight)*bag-1.4f*drain;
   // Rounded lateral pouch, narrowing along the inner tear trough.
   float innerFold=bell((t+2.7f*xi-10.3f+.36f*seed)/1.51f)*bell((u-.637f)/.181f);
   float ridgeLine=bell((t+2.7f*xi-8.32f+.26f*seed)/2.2f)*bell((u-.637f)/.206f);
   z+=.49f*ridgeLine-.46f*innerFold;
   z+=.79f*stria*gate(12,26,6,t)*gate(.28f,.66f,.26f,u)*weight;
   float blend=gate(.02f,.86f,.31f,u);
   float nn=smooth(.13f,.71f,u);
   flesh=far?V(141,86,51):mix(V(51,31,31),V(102,52,37),nn);
   flesh+=V(17,17,14)*(lip+.27f*bag);
   flesh-=V(13,10,8)*crease+V(14,9,6)*trough;
   flesh+=V(13,10,8)*ridgeLine-V(15,10,7)*innerFold;
   float gravity=smooth(.11f,.62f,u)*smooth(.92f,.64f,u);
   float bags=gate(4,22,7,t)*gravity;
   float pores=roughness(x+34,y-14);
   flesh+=V(16,13,11)*pores*bags;
   flesh+=V(23,13,8)*g(u,t,.62f,13.3f,.16f,9.6f)*a.malar;
   flesh-=V(11,8,6)*g(u,t,.33f,13.3f,.23f,9.6f);
   flesh+=V(7,6,4)*stria*bags;
   z+=.16f*pores*bags;
   flesh+=V(12,7,4)*drain+V(9,4,2)*bag*medial;
   flesh+=V(8,2,0)*sinf(t*.32f)*stria*weight;
   flesh+=V(14,10,8)*bell((y-foldA+2.3f)/2.7f);
   flesh+=V(11,8,7)*bell((y-foldB+2.8f)/2.5f);
   flesh+=V(16,12,8)*bell((y-foldB-4.7f)/3.1f)*a.cheek;
   float ridge=sin((y-1.8f*seed-foldA)*1.37f);
   flesh+=V(5,5,6)*ridge*gate(2,24,5,t);
   flesh+=V(9,7,7)*noise(x*.247f,y*.37f,52u)*bag;
   flesh+=V(6,5,4)*roughness(x,y);
   flesh-=V(8,7,6)*bell((t-23+9*xi*xi)/2.2f);
   flesh+=V(14,7,4)*(rimSpec*blend);
   flesh+=V(9,11,13)*bell((u-.13f)/.18f);
   flesh*=1-(far?.07f:.55f)*smooth(.71f,1.03f,u);
   flesh-=V(16,11,8)*stria*gate(3.3f,9.7f,3.3f,t);
   flesh+=V(6,4,2)*bag*noise((x-2*y)*.16f,y*.32f,214u);
   flesh+=V::all(micro+5.1f*seed-4*smooth(.32f,.76f,stria));
   flesh+=V(12,6,3)*bell((u-.66f)/.15f)*bell((t-13)/12);
   flesh-=V(18,11,8)*bell((u-.25f)/.12f)*bell((t-14.f)/11);
   flesh-=V(22,17,14)*bell((u-.43f)/.34f)*bell(t/1.17f);
   flesh+=V(14,14,10)*bell((u-.25f)/.21f)*bell((t-4)/3.8f);
   if(far){
    flesh+=V(51,40,31)*g(x,y,672,183,14,27)-V(17,12,9)*trough;
    flesh-=V(38,26,19)*bell((t-6+3*xi)/1.74f);
    flesh+=V(31,19,11)*bell((t-10+3*xi)/2.82f);
   }
   float tear=bell((t-1.22f-.11f*seed)/.56f);
   float broken=smooth(-.3f,.87f,noise(x*.75f,y*.47f,91u)+.68f*noise(x*.128f,y*.82f,71u));
   float glint=g(u,t,.663f,.89f,.051f,1.2f)+.57f*g(u,t,.60f,1.15f,.034f,.86f);
   flesh+=V(104,93,76)*(tear*(.13f*broken+glint)*(1-blink));
   flesh+=V(69,48,33)*bell((t-2.2f)/1.7f)*bell((u-.683f)/.09f)*smooth(.65f,.91f,broken);
   flesh+=V(13,8,2)*bell((t-1.1f)/1.2f)*lit;
   flesh+=V(14,9,7)*bell((t-3.3f)/1.31f)*bell((u-.4f)/.32f);
   flesh+=V(9,8,6)*bell((t-5.6f+.13f*seed)/1.39f)*bell((u-.2f)/.27f);
   flesh-=V(13,9,7)*bell((t-12+.31f*seed)/1.49f)*bell((u-.19f)/.28f);
   flesh+=V(9,7,5)*stria*bag;
   flesh+=V(22,14,9)*g(u,t,.572f,9,.125f,5.3f)*stria;
   flesh+=V(17,12,11)*g(u,t,.587f,12,.146f,8.1f)*roughness(x-4,y+8);
   flesh+=V(12,9,6)*g(u,t,.61f,24,.11f,7)*seed;
   flesh-=V(14,9,7)*gate(.05f,.77f,.13f,u)*bell((t-4.4f)/2.f)*smooth(.03f,.34f,stria);
   flesh+=V(8,5,3)*bag*(.12f+.88f*a.focus);
   flesh+=V(8,6,3)*g(u,t,.21f,14,.16f,8);
   flesh-=V(8,6,5)*smooth(196,212,y);
   if(!far){
    flesh+=V(24,13,7)*bell((u-.72f)/.104f)*bell((t-3)/3.66f)*a.focus;
    flesh+=V(31,21,14)*gate(.32f,.67f,.19f,u)*gate(6,23,7,t)*a.focus;
    flesh+=V(6,4,2)*g(x,y,505,182,23,11)*a.focus;
    flesh-=V(8,5,4)*g(x,y,488,179,13,7)*(1-a.focus);
    flesh+=V(17,10,8)*bell((u-.72f)/.155f)*bell((t-15)/9)*a.cheek;
    flesh-=V(7,6,6)*bell((u-.35f)/.31f)*bell((t-5.6f)/2.11f);
    flesh*=1-.37f*bell(t/1.72f)*smooth(0,.28f,u)*smooth(.81f,.61f,u);
    flesh+=V(112,93,77)*g(u,t,.664f,1.98f,.017f,.87f)*(1-blink);
    flesh+=V(89,78,61)*g(u,t,.627f,3.18f,.014f,1.06f)*(1-blink);
    flesh+=V(138,119,106)*g(u,t,.246f,1.62f,.014f,.78f)*(1-blink);
    flesh+=V(48,41,27)*g(u,t,.657f,3.38f,.023f,.97f)*(1-blink);
   }else{
    flesh+=V(22,26,22)*smooth(181,202,y);
    flesh*=1-.17f*bell((t-3.3f)/2.46f);
   }
   if(!far){
    flesh*=.966f;
    flesh-=V(11,8,5)*gate(.33f,.71f,.18f,u)*gate(6,23,6,t);
    flesh+=V(8,6,6)*bell((y-foldA+2.1f)/1.05f);
    flesh-=V(11,9,5)*bell((y-foldB+.4f)/1.6f)*gate(.06f,.76f,.19f,u);
    flesh+=V(12,8,4)*bell((y-foldB-2.71f)/2.1f)*gate(.22f,.62f,.19f,u);
   }
   if(!far){
    float under=gate(.17f,.69f,.21f,u)*gate(1,15,5,t);
    float vein=noise(x*.491f,t*.662f,857u)+.7f*noise(x*.21f,t*.411f,682u);
    float crease=bell((t-5.12f+.4f*seed+.51f*vein)/1.26f)*bell((u-.5f)/.19f);
    float returnLight=gate(.37f,.726f,.17f,u)*gate(1.5f,11,5,t);
    flesh+=V(12,11,7)*vein*under;
    flesh+=V(11,7,4)*returnLight;
    flesh-=V(12,7,7)*crease;
    flesh-=V(6,5,5)*gate(.35f,.61f,.16f,u)*gate(15,24,5,t);
    flesh+=V(13,9,7)*g(u,t,.32f,7.9f,.13f,11);
    flesh-=V(8,6,2)*g(u,t,.62f,13.7f,.14f,8);
    z+=.21f*vein*under-.59f*crease;
   }else{
    float creased=bell((t-11.1f+4.3f*xi-.47f*seed)/1.17f);
    float droop=gate(644,677,12,x)*bell((y-187)/21);
    flesh+=V(26,20,14)*droop-V(41,32,24)*creased;
    z-=1.2f*creased;
   }
   flesh*=1-.58f*bell(t/2.71f)*blink;
   gain=(far?1:15)+(far?2:4)*nn+7*bag;
  }
  float fade=gate(.23f,.77f,.32f,u)*smooth(.87f,above?.27f:.37f,v);
  V c=mix(skin,flesh,fade);
  if(far)c*=1-.23f*smooth(678,695,x)*gate(137,180,14,y);
  float envelope=smooth(0,.15f,w)*smooth(1,.89f,w)*smooth(1,.8f,v);
  z+=micro*.013f*fade;
  z=mix(base+.13f,z,envelope);
  return {{x,y,z},c,mix(keyGain(x,y),gain,fade)};
 }
 Sample meniscus(float u,float v)const{
  float f=.126f+.733f*u;
  float x=x0+span*f;
  float low=edge(f,false),high=edge(f,true);
  float tip=bell((f-.718f)/.096f);
  float central=gate(.28f,.67f,.15f,f);
  float ridge=noise(x*.32f,55,65u)+.47f*noise(x*.81f,91,22u);
  float width=.71f+.34f*tip+.31f*a.tear+.12f*ridge;
  float open=smooth(.27f,4.f,low-high);
  width*=open*central;
  float y=low+width*(2.14f*v-.49f+.093f*ridge);
  float t=fabsf(y-low);
  float base=skull(x,y);
  float z=base+.17f+(front(x,y)-base+1.43f+1.1f*bell((t-1.61f)/1.5f))*gate(.13f,.82f,.22f,f);
  float roll=sinf(pi*v);
  z+=width*(.18f+roll*.66f+.12f*ridge*roll);
  V point{x,y,z};
  float slope=.89f*(v-.4f)+.08f*ridge;
  float yaw=.15f+.44f*(f-.47f)+.07f*noise(1.41f*x,55,74u);
  V normal=unit({yaw,slope,1});
  optics::Ray reflection(point,optics::bounce(-a.rotZ,normal),a);
  V sash=reflection.plane(.58f,1990,91);
  V sky=reflection.plane(-.79f,2700,260);
  V color=mix(V(27,12,11),V(82,41,26),smooth(.21f,.86f,v));
  color*=far?1.54f:.81f;
  color+=V(12,9,7)*ridge;
  if(sash.z>0){
   float strip=g(sash.x,sash.y,-2.71f,-3.86f,2.18f,2.88f)+.5f*g(sash.x,sash.y,1,-3,2,5);
   color+=V(131,116,98)*strip*gate(.49f,.724f,.16f,f);
   color+=V(49,36,25)*g(sash.x,sash.y,.074f,1.6f,8,3);
  }
  if(sky.z>0)color+=V(123,137,156)*g(sky.x,sky.y,4,-1,2,3);
  color+=V(83,71,56)*tip*bell((v-.46f)/.16f)*smooth(.07f,.46f,ridge);
  float crown=bell((f-.654f+.21f*(v-.68f)*.08f)/.033f)*bell((v-.65f)/.35f);
  color+=V(84,77,66)*crown;
  color+=V(180,155,123)*g(f,v,.627f,.72f,.01f,.21f);
  color+=V(145,116,88)*g(f,v,.252f,.5f,.016f,.21f);
  color+=V(179,146,127)*g(f,v,.668f,.625f,.011f,.261f);
  color+=V(58,46,33)*bell((f-.62f)/.018f)*bell((v-.72f)/.24f);
  color+=V(81,72,61)*bell((f-.34f)/.013f)*bell((v-.46f)/.22f);
  return {point,color,0};
 }
 void build(Model&m)const{
  if(blink<.998f)m.mesh(186,54,[&](float u,float v){return globe(u,v);});
  for(bool above:{true,false}){
   auto&sheet=m.mesh(far?139:209,above?67:78,[&](float u,float v){return lid(u,v,above);});
   tissue::shade(sheet,[&](Sample&s,const tissue::Surface&f){
    V n=unit(f.normal(2)*.38f+f.normal(6)*.62f);
    float view=sat(dot(n,unit({.47f,-.38f,.84f})));
    float mixIn=gate(x0+10,x1-14,16,s.p.x)*gate(143,199,14,s.p.y);
    float h=sat(dot(n,unit({.4f,-.23f,1})));
    float reflection=powf(h,36)*mixIn;
    s.c*=1+mixIn*(.13f*view-.092f);
    s.c+=V(9,7,6)*reflection;
   });
  }
  if(blink<.966f)m.mesh(189,11,[&](float u,float v){return meniscus(u,v);});
  Rand rnd(far?14054:843);
  for(int j=0;j<(far?128:193);j++){
   float u=.052f+.839f*rnd.u();bool up=j%3;
   float x=x0+span*u,y=edge(u,up),z=front(x,y)+(up?1.64f:4.5f);
   float l=rnd.range(2.8f,9.1f)*(up?1:.7f);
   float sign=far?.74f:-.79f;
   float wind=rnd.normal()*.2f;
   V lash=up?V(11,5,6):V(41,20,13);
   m.filament(4,lash,up?.54f:.37f,up?.76f:.34f,[&](float v){
    return V{x+l*v*(sign+.59f*(u-.44f)+wind),y+l*v*(up?(blink*.74f-.06f):1.21f)-(up?1.78f:-.2f)*v*v,z+v*l};
   });
  }
  if(far){
   // A few wiry grey lashes bend away from the lateral canthus. Their
   // tips remain visible against the dark reflection in the second lens.
   for(int j=0;j<19;j++){
    float f=.51f+.32f*rnd.u(),x=x0+span*f,y=edge(f,true);
    float z=front(x,y)+3.61f;
    float length=rnd.range(15,26),bend=rnd.normal()*1.54f;
    float fan=rnd.range(.11f,.36f)+.19f*blink;
    V root=mix(V(36,15,11),V(146,92,48),rnd.u());
    V color=root*(.86f+.29f*rnd.u());
    m.filament(11,color,rnd.range(.49f,1.13f),rnd.range(.47f,.83f),[&](float t){
     return V(x+t*length,y+fan*t*length+bend*sinf(pi*t),z+t*length*.61f);
    });
   }
  }
 }
};
}
