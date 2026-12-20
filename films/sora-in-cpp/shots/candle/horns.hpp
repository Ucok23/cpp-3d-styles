#pragma once
#include "fur.hpp"
// A pair of fur-covered cartilage curls. Independent root flex and bend
// at the thinner end let the tips catch up after the head nods.
struct Ears {
 Plate& eye;
 const Pose &a;
 Rig r;
 FurLight light;
 Ears(Plate& plate):eye(plate),a(plate.pose),r(a.skull),light{a,plate.lights}{}
 static V anchor(int side,int i){
  static const V left[]={
   {-57,-54,19},{-126,-76,32},{-181,-103,27},{-198,-156,17},
   {-186,-222,11},{-126,-276,-26},{-75,-306,-53}};
  static const V right[]={
   {104,-71,8},{177,-90,3},{211,-120,6},{225,-167,-5},
   {220,-227,4},{201,-278,-25},{163,-309,-60}};
  return (side<0?left:right)[std::clamp(i,0,6)];
 }
 template<class F> static auto profile(float u,F value){
  u=sat(u)*6.f;
  int n=min(5,int(u));
  return spline(value(n-1),value(n),value(n+1),value(n+2),u-n);
 }
 template<class F> void bend(int side,F draw){
  const bool near=side<0;
  V mount=near?
   key(a.t,{{0,{4,0,2}},{9,{-1,0,3}},{19,{-9,5,3}},{26,{-13,9,4}},{39,{-9,7,2}},
    {52,{1,3,1}},{67,{1,0,0}},{74,{-1,2,0}},{86,{-3,1,1}},{119,{-1,2,1}},
    {145,{-5,1,3}},{156,{-11,3,2}},{169,{3,-3,1}},{180,{1,-4,0}},
    {188,{7,8,2}},{199,{9,10,2}},{211,{10,7,1}},{219,{5,-3,0}},{225,{0,-8,-2}},{238,{-1,-6,1}},{255,{1,-4,0}}}):
   key(a.t,{{0,{-3,5,2}},{12,{-2,4,1}},{25,{3,9,1}},{47,{-2,3,2}},{65,{-3,4,1}},
    {74,{-2,8,3}},{86,{-2,12,4}},{100,{-3,8,3}},{122,{-1,4,2}},{152,{3,6,0}},
    {167,{4,0,0}},{179,{9,-6,2}},{190,{7,-7,2}},{200,{6,-9,2}},
    {210,{10,-18,2}},{215,{5,-13,2}},{224,{-6,1,1}},{237,{-5,1,0}},{255,{-2,5,2}}});
  float tuck=s(165,183,a.t)*(1-s(212,224,a.t));
  float flick=key(a.t,{{0,0},{11,-4},{20,-2},{26,2},{52,0},{69,-2},{79,4},{92,0},{110,-1},{139,0},{158,2},{171,-3},{179,-8},{186,3},{193,1},{208,0},{219,7},{225,-4},{235,0},{255,-1}});
  auto path=[&](float u){
    V local=profile(u,[side](int i){return anchor(side,i);});
    V p=r*local;
    float modify=s(0,.26f,u);
    p+=mount*modify*mix(1.f,near?.41f:.13f,s(.54f,1.f,u));
    if(!near){
      p+=V(6.f,-3.1f,0)*tuck*bell((u-.46f)/.157f);
      p+=V(-6,1.7f,3)*s(.11f,.43f,u)*(1-tuck);
      p+=V(-3,2,0)*s(.61f,.93f,u);
    }else{
      p+=V(2,-2,4)*tuck*bell((u-.34f)/.22f);
      p+=r.b*V(-2.8f,4.91f-.97f*tuck,1.91f)*bell((u-.245f)/.076f);
      p+=r.b*V(2.4f,6.36f-4.84f*tuck,2.77f)*bell((u-.145f)/.119f);
    }
    V before=eye.before.skull*local;
    p+=(before-p)*(.087f*s(.09f,.75f,u));
    p+=V(side*.83f,1,0)*(flick*s(.15f,.78f,u));
    return p;
  };
  draw(path,tuck);
 }
 struct Ring {
  V center,axis,left,face;
  float t,width,depth,flute,angle;
  // A rolled outside edge with a shallow trough and a smaller inner
  // wall. The free edge loses its serrations towards the tip.
  V surface(float u)const{
   float theta=-tau*(u-.5f);
   float x=cosf(theta),z=sinf(theta);
   float relief=s(-.13f,.47f,z)*flute;
   float helix=bell((x-.51f)/.228f);
   float hollow=bell((x+.07f)/.462f);
   float rim=bell((x+.84f)/.233f);
   float r=.017f*sinf(3*theta+1.6f*t)+.012f*cosf(6*theta-.89f*t);
   float s=x*(1.f+r)+relief*(.061f*helix-.076f*hollow);
   float b=z*(1.f+r)+relief*(.174f*helix-.49f*hollow+.14f*rim);
   return center+left*(width*s)+face*(depth*b);
  }
 };
 template<class F> Ring cartilage(const F& path,float t)const{
  V center=path(t);
  V axis=norm(path(min(1.f,t+.0047f))-path(max(0.f,t-.0047f)));
  V orth=norm(cross(axis,r.b.z)),front=norm(cross(orth,axis));
  float roll=.113f+.172f*bell((t-.317f)/.172f)-.139f*s(.39f,.86f,t);
  V left=orth*cosf(roll)+front*sinf(roll);
  V face=front*cosf(roll)-orth*sinf(roll);
  static constexpr float width[]={43.f,46.8f,39.91f,31.55f,23.1f,10.6f,.077f};
  static constexpr float depth[]={41.f,44.1f,35.3f,27.81f,18.1f,9.81f,.06f};
  float w=profile(t,[](int i){return width[std::clamp(i,0,6)];});
  float h=profile(t,[](int i){return depth[std::clamp(i,0,6)];});
  w*=1.f-.093f*bell((t-.26f)/.102f)+.057f*bell((t-.4f)/.1f);
  float hollow=s(.123f,.295f,t)*s(.86f,.52f,t);
  return {center,axis,left,face,t,w,h,hollow,roll};
 }
 template<class F> void auricle(const F& path,float tuck){
  eye.current=Auricle;
  constexpr int rows=214,cols=156;
  std::array<Ring,rows+1> section;
  for(int i=0;i<=rows;++i)section[i]=cartilage(path,i/float(rows));
  eye.mesh(cols,rows,[&](float u,float v){
    return section[int(v*rows+.5f)].surface(u);
   },[&](V p,V n,float u,float v){
    int j=int(v*rows+.5f);
    const Ring& ring=section[j];
    float theta=-tau*(u-.5f),x=cosf(theta),z=sinf(theta);
    V tissue{v*287.f,cosf(theta)*34.f,sinf(theta)*34.f};
    float tilt=sin(2.7f*v+theta*.37f);
    V tangent=norm(section[min(j+1,rows)].surface(u)-section[max(0,j-1)].surface(u));
    V radial=norm(onPlane(ring.left,n));
    float base=s(.34f,.13f,v),outer=s(.31f,.84f,x);
    // The small locks reverse along the rim, exposing a dark band of
    // underfur. Fine guards break free of the outer rim towards the tip.
    V comb=tangent+radial*(.17f*tilt-.18f*outer);
    V crossing=norm(r.b*V(-1,.049f,-.14f)+radial*(.16f+.11f*tilt));
    comb=norm(mix(comb,crossing,base*.92f));
    comb=norm(comb+r.b*tousle(tissue)*.081f);
    float grain=noise(tissue*V(.102f,.24f,.27f))+.67f*noise(tissue*.45f);
    comb=norm(comb+radial*(.069f*grain*base));
    float tip=s(.52f,.97f,v);
    float length=(17.21f+.16f*outer+.64f*base)*s(1.008f,.689f,v)*(1+.13f*grain);
    float radius=.312f-.037f*tip-.036f*base;
    float lift=.178f-.072f*base+.075f*outer;
    Coat g{{},comb,length,.093f,radius,lift,.129f};
    if(eye.shadowOnly)return g;
    V lit=light.evaluate(p,n,comb,tissue,.71f,.03f,.83f,.83f,.87f,.94f,.69f);
    float trough=ring.flute*bell((x+.073f)/.52f)*s(-.1f,.3f,z);
    float ventral=s(.11f,.31f,v)*s(.87f,.51f,v);
    float copper=s(.41f,-.19f,x)*s(.19f,.33f,v);
    float mouth=bell((x+.73f)/.34f)*s(.188f,.35f,v);
    float attachment=bell((v-.215f)/.102f);
    float tucked=s(.43f,.93f,x)*s(.33f,.192f,v);
    V warm=mix(V(91,43,36),V(164,79,61),copper);
    V c=.30f*lit+.69f*warm;
    c+=V(59,35,24)*mouth;
    c+=V(19,9,12)*s(.49f,.95f,v);
    c*=1-.27f*trough;
    c+=V(23,6,9)*attachment*bell((x+.27f)/.36f);
    // The folded edge shields the underneath. The narrow transparent
    // helix just beyond it lights up in the rear window.
    float navy=s(.397f,.77f,x)*ventral;
    V dark=V(49,38,47)+V(13,5,4)*s(.32f,.26f,v)+V(11,3,2)*s(.43f,.34f,v);
    c=mix(c,dark,navy*.87f);
    c+=V(19,13,19)*s(.29f,-.04f,z)*s(.46f,.77f,x);
    c*=1-.53f*tucked;
    c+=V(7,11,14)*navy;
    c+=V(57,33,24)*attachment*(.73f*a.bow+.19f*tuck);
    c+=V(28,12,8)*tuck*s(.711f,.24f,v)*s(.65f,.23f,x);
    float sun=s(-.49f,.69f,dot(n,light.sun));
    float rim=s(.921f,.16f,n.z)*s(.06f,-.67f,n.x);
    float transmission=(.51f+.49f*sun)*rim;
    c+=V(291,231,167)*transmission;
    c+=V(65,36,19)*rim*s(.47f,.18f,v);
    c*=1-.27f*s(.188f,.118f,v);
    float russet=s(.22f,.08f,v)*s(.32f,.71f,z);
    c=mix(c,V(71,42,39)+V(5,4,8)*tuck,russet*.61f);
    c+=V(11,4,2)*s(.39f,.2f,v);
    c*=1-.16f*s(.286f,.18f,v);
    c*=1-.11f*mouth;
    c+=V(16,11,9)*mouth;
    c=mix(c,c*V(.89f,.93f,.98f),s(.96f,.26f,x));
    float rootGlow=s(.39f,.24f,v)*s(.148f,.22f,v);
    c+=V(62,53,44)*rootGlow*bell((x-.096f)/.52f)*(.16f+.7f*noise(tissue*.27f));
    g.c=c*(.998f+.148f*grain+.096f*noise(tissue*.491f));
    return g;
   },7,3347u);
 }
 template<class F> void distant(const F& path,float tuck){
  eye.current=Horn;
  constexpr int side=1;
  auto radius=[&](float angle,float u){
    static const float R[]={48,42,35,27,17,8,.07f};
    float rad=profile(u,[&](int i){return R[std::clamp(i,0,6)];});
    float rib=.035f*sinf(3*angle+1.6f*u)+.021f*cosf(6*angle-.89f*u);
    return V(rad*(.93f+rib),0,rad*(1.f+rib));
  };
  eye.sweep(path,r.b.z,radius,[&](V p,V n,float u,float v){
    float angle=(u-.5f)*tau;
    V tissue{v*285.f,cosf(angle)*33.f,sinf(angle)*33.f};
    V tangent=norm(path(v+.008f)-path(v-.008f));
    V outer=norm(cross(r.b.z,tangent))*float(side);
    float exterior=dot(n,outer);
    float middle=s(.061f,.219f,v)*s(.61f,.36f,v);
    V d=norm(tangent+r.b*tousle(tissue,.84f)*.098f);
    d=norm(d+r.b*V(side*.51f,.073f,-.16f)*middle);
    float root=s(.217f,.083f,v);
    V twist=norm(cross(tangent,n));
    d=norm(d+twist*.32f*root);
    float mottling=fbm(tissue*V(.082f,.23f,.16f));
    float trim=s(.21f,.59f,v);
    V c=light.evaluate(p,n,d,tissue,.89f,.04f,1.f,.93f,.84f,.92f,.61f);
     c=c*V(.84f,.88f,.96f)+V(61,25,23);
     c+=V(46,16,18)*s(.02f,.59f,exterior);
     c+=V(63,41,30)*trim;
     float band=bell((exterior+.264f)/.32f)*s(.17f,.52f,v);
     c=mix(c,V(56,31,44)+V(41,24,29)*trim,.84f*band);
     c+=V(154,137,94)*s(-.53f,-.78f,exterior)*(.43f+.57f*trim);
     c+=V(36,17,15)*tuck;
     c=c*V(.96f,.92f,.98f);
     c+=V(59,47,27)*s(.08f,.79f,-n.y)*s(.15f,.42f,v);
     c*=1-.37f*tuck*s(.62f,.93f,v);
     c*=1-.25f*tuck*bell((v-.39f)/.24f);
     c=mix(c,V(74,36,46)*(.8f+.4f*mottling),.83f*tuck*s(.4f,.62f,v)*bell((exterior+.07f)/.34f));
     c+=V(36,16,12)*s(.46f,.15f,v);
     c*=.87f+.13f*s(.17f,.43f,v);
    c*=.978f+.34f*mottling+.074f*noise(tissue*.38f);
    float length=16.1f*s(1.01f,.67f,v)*(.94f+.137f*mottling);
    return Coat{c,d,length,.093f,.391f,.201f,.177f};
  },178,121,6,6482u);
 }
 void draw(){
  bend(-1,[&](const auto& path,float tuck){auricle(path,tuck);});
  bend(1,[&](const auto& path,float tuck){distant(path,tuck);});
 }
};
