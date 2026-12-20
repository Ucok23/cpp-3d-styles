#pragma once
#include "fur.hpp"

// Jaw compression, dental arcade and the pads supporting the whiskers all
// share these two margins. The tongue and gum stay tucked behind the lips.
struct Snout {
 Plate &eye;
 const Pose &a;
 Rig r;
 FurLight light;
 explicit Snout(Plate& e):eye(e),a(e.pose),r(a.skull),light{a,eye.lights}{}

 struct Lp{float upper,lower,gap,distance;};
 float tuck()const{return s(156,185,a.t)*s(227,212,a.t);}
 float squeeze()const{return s(63,77,a.t)*s(107,98,a.t);}
 float observe()const{return s(60,46,a.t)+s(108,119,a.t)*s(172,163,a.t);}
 float width()const{return 23.6f+23.9f*s(.028f,.52f,a.jaw)+4.4f*a.smile+14.7f*tuck()-2.24f*squeeze()-1.63f*observe();}
 float center()const{return 2.3f+a.slide-1.1f*tuck()-1.93f*squeeze();}
 Lp lips(float x,float y)const{
  float u=(x-center())/width();
  float open=s(.081f,.68f,a.jaw);
  float relief=bell((x+22.4f)/13.6f);
  float cleft=bell((x-2.7f)/7.1f);
  float arch=cap(u);
  float top=76.9f+.81f*arch+1.66f*cleft-.037f*x;
  top+=s(.57f,.15f,a.jaw)*(5.21f-1.71f*arch);
  top+=.82f*relief-.93f*bell((x-25.6f)/13.f);
  top+=-.014f*x*open-.49f*a.curl+1.32f*bell((x+36.f)/14)*a.smile;
  float strain=s(.32f,.69f,a.jaw);
  float corner=s(.36f,1.07f,abs(u));
  top+=strain*(.57f+corner*(4.11f+.48f*squeeze()+.64f*s(.2f,-.42f,u)));
  top+=strain*5.21f*s(.24f,.92f,u);
  // At the first touch the centre of the lip recoils under the nose.
  // Its two corners pull back in depth, but drop relative to the teeth.
  top+=strain*(5.36f*s(-.36f,-.99f,u)-3.47f*bell((u+.02f)/.57f));
  top+=strain*(2.61f-1.56f*squeeze())*corner;
  // As the animal leans in to listen, the near corner gives a little
  // while the far corner lifts. The teeth stay tucked behind the upper lip.
  float breath=observe()*(1-.71f*s(110,119,a.t));
  float lift=breath*(.97f-2.84f*s(.16f,.84f,u)-1.67f*bell((u+.14f)/.39f));
  top+=lift+4.01f*s(211,228,a.t);
  float gap=(3.f+a.jaw*31.24f+6.87f*s(211,230,a.t))*powf(sat(1.f-u*u),1.09f);
  gap*=1.f+.01f*u-.091f*bell((u+.69f)/.26f);
  gap+=8.43f*tuck()*arch*relief;
  gap+=breath*(2.91f*bell((u+.13f)/.48f)+2.31f*s(.59f,-.38f,u))*arch;
  gap*=1.f-.023f*corner*strain;
  gap*=1.f+.013f*squeeze()*arch;
  gap+=strain*2.46f*bell(u/.41f)*arch;
  gap+=strain*3.81f*bell((u-.24f)/.32f)*arch;
  gap+=strain*1.91f*bell((u+.61f)/.21f)*arch;
  gap*=1.f-.043f*strain*s(.18f,.91f,abs(u));
  float mid=top+.5f*gap;
  float d=max((abs(u)-1.f)*width(),abs(y-mid)-.5f*gap);
  return {top,top+gap,gap,d};
 }
 float lipHeight(float x,float y)const{
  // The jaw compresses into the chest during the long nod. A compliant
  // hinge avoids the fold that a displacement of the entire chin causes.
  float rise=s(86,149,y)*(a.jaw*7.f-9.6f-6.9f*squeeze());
  rise-=s(58,107,y)*3.95f*a.bow;
  float d=y-56.f;
  float hinge=.5f*(d+sqrtf(d*d+29.f));
  float flex=.371f+.067f*bell((x+2.f)/74.f);
  rise-=hinge*flex*tuck();
  // The near cheek stays against the shoulder. Its soft underside drops
  // below the nose while the opposite cheek rides up with the lid.
  rise+=19.1f*s(45,91,y)*s(4,-59,x)*tuck();
  rise-=4.19f*a.bow*s(41,78,y)*s(-7,54,x);
  float muscle=s(68,119,y)*(1.1f+2.3f*bell(x/34.f))*s(151,122,y);
  rise+=observe()*s(55,98,y)*(3.32f+1.23f*s(24,14,a.t)-2.57f*s(106,121,a.t));
  return y+rise+muscle;
 }
 float lipDepth(float x,float y)const{
  return 165.6f-.27f*(y-74.f)-.00232f*x*x+5.4f*tuck()*bell((x+21.f)/22.f)-2.31f*squeeze()*s(84,107,y);
 }

 // Rounded polygonal islands on the nasal planum. The shallow grooves in
 // between catch little direct light. The pattern moves with the tissue.
 static float stipple(float x,float y){
  float u=x*1.2f,v=y*1.11f;
  int ix=int(floorf(u)),iy=int(floorf(v));
  float d1=9,d2=9;
  for(int j=-1;j<=1;++j)for(int i=-1;i<=1;++i){
   uint32_t seed=uint32_t(ix+i)*726131u+uint32_t(iy+j)*12851u;
   float d=sq(u-(ix+i+.5f+.41f*rnd(seed)))+sq(v-(iy+j+.5f+.44f*rnd(seed+431)));
   d2=min(d2,max(d1,d));d1=min(d1,d);
  }
  return s(.031f,.32f,sqrtf(d2)-sqrtf(d1))-.39f;
 }
 void nose(){
  float nod=tuck(),late=s(217,230,a.t);
  float lift=1.07f*a.blink+1.31f*a.bow;
  float squeeze=1-.015f*a.blink+.023f*a.curl;
  V pivot(2.89f-5.81f*nod-2.8f*late-1.59f*a.blink,51.38f-lift+.68f*nod-.41f*late,183.4f-3.33f*nod);
  Axes pad=rz(-13.6f*nod-1.2f*late)*ry(-6.7f+2.8f*nod)*rx(-8.9f*nod);
  struct Pad{V p;float cavity,grain,groove;};
  auto patch=[&](float u,float v){
   float theta=(u-.5f)*tau;
   float t=sinf((v-.5f)*(pi-.00004f));
   float end=t<0?6.59f:1.14f+2.33f*nod;
   float shape=sqrtf(sat(1.f-powf(abs(t),end)));
   float width=(22.7f-1.34f*nod)*squeeze*(1.f+.043f*bell((t+.57f)/.43f));
   float x=sinf(theta)*width*shape;
   float z=cosf(theta)*11.63f*shape*(1+.32f*sq(sinf(theta)));
   float y=(14.11f-1.34f*nod)*t+.66f*bell(x/13.4f)-.042f*x;
   y-=1.21f*s(-.39f,-1.f,t)*s(-16,21,x);
   float flare=.37f*a.blink+.94f*a.curl;
   float dx=x+9.71f+flare*.31f+.48f*nod;
   float dy=y-3.04f-.24f*dx+.053f*dx*dx+.77f*nod;
   float near=spot(dx/(4.56f+flare*.32f),dy/2.79f);
   dx=x-11.72f;dy=y-4.91f+.54f*dx+.029f*dx*dx;
   float far=spot(dx/4.13f,dy/1.76f);
   float hole=(near*(1+.22f*nod)+far*(1-.87f*nod-.56f*late))*s(3,8,z);
   float groove=bell((y+10.33f-.013f*x)/.75f)*s(16,5,abs(x));
   float pebble=eye.shadowOnly?0:stipple(x+.29f*z,y);
   z-=3.12f*hole;
   z+=.61f*bell((hole-.107f)/.079f);
   z-=.54f*groove+.64f*bell(x/1.64f)*s(2,12,y);
   z+=.323f*pebble+.148f*noise(V(x,y,z)*1.17f);
   y+=1.55f*bell(x/5.1f)*s(2.f,12.f,y);
   return Pad{V(x,y,z),hole,pebble,groove};
  };
  eye.mesh(329,117,[&](float u,float v){return r*(pivot+pad*patch(u,v).p);},
   [&](V p,V n,float u,float v){
    auto sample=patch(u,v);V q=sample.p;
    float albedo=1+.221f*fbm(q*.61f)+.43f*sample.grain;
    V sun=norm(V(.83f,-.47f,.36f));
    V flat=r.b*pad*norm(V(.027f*q.x,.039f*q.y,1));
    float key=s(-.54f,.87f,dot(norm(n*.46f+flat*.54f),sun));
    float side=s(-18.2f,-10.2f,q.x+.23f*q.y);
    float lobe=s(2.f,12.f,q.y);
    V c=mix(V(29,12,13),V(149,83,61),key);
    c+=V(22,11,9)*s(-11,17,q.x);
    c+=V(23,12,6)*s(-2,12,q.z);
    c=mix(V(16,17,25)+V(17,11,9)*key,c,.063f+.937f*side);
    c*=albedo*(1-.31f*lobe)*(1-.48f*sample.groove);
    float shine=powf(sat(dot(n,norm(V(.49f,-.62f,.67f)))),21.f);
    c+=V(55,39,27)*shine+V(18,8,6)*bell((q.y+11.8f)/.73f);
    c+=V(31,21,16)*bell((sample.cavity-.087f)/.067f)*s(.11f,.8f,n.z);
    c=mix(c,V(14,1,2),s(.124f,.417f,sample.cavity));
    c+=V(3,4,5)*sample.grain;
    c*=.831f-.054f*a.bow;
    return Coat{c};
   });
 }
 void arcade(float open){
  struct Tooth{float x,w,h,tilt,depth,sharp;};
  static constexpr Tooth upper[]={
    {-23.1f,3.1f,4.32f,13,-1.42f,.28f},{-14.6f,3.58f,7.54f,7,.18f,.31f},
    {4.63f,5.42f,7.16f,-6,.42f,.021f},{15.15f,4.41f,5.46f,-12,-.43f,.127f},
    {27.92f,3.04f,5.61f,-14,-1.17f,.58f}};
  static constexpr Tooth lower[]={
    {-20.6f,3.55f,4.42f,-1,-.32f,.17f},{-11.8f,4.48f,4.74f,-5,.73f,.09f},
    {-1.9f,4.43f,4.92f,-7,.97f,.053f},{8.16f,3.95f,4.42f,-11,.61f,.109f},
    {17.56f,3.82f,4.28f,-15,-.56f,.154f}};
  for(int bottom:{0,1})for(int j=0;j<5;++j){
   auto tooth=(bottom?lower:upper)[j];
   float x=tooth.x+.93f+.61f*a.slide;
   auto b=lips(x,0);
   float available=max(s(.049f,.22f,a.jaw),.73f*s(211,230,a.t));
   float h=tooth.h*(1.f+observe()*(bottom?.22f:.096f))*available*min(1.f,b.gap/(bottom?11.9f:15.1f))*(bottom?1.13f:.98f);
   float w=tooth.w*(1+observe()*(bottom?.109f:.031f))*max(s(.05f,.128f,a.jaw),.58f*s(211,230,a.t));
   if(h<.11f||w<.14f)continue;
   float y=bottom?b.lower-.23f:b.upper+4.79f-2.03f*s(211,230,a.t);
   float z=lipDepth(x,y)-(bottom?2.93f:1.33f)+tooth.depth+3.06f*s(211,230,a.t)+observe()*(bottom?.49f:.64f);
   float gap=bottom?-1:1;
   Axes turn=ry(x*.56f-9.2f)*rz(tooth.tilt)*rx(bottom?11:-6);
   V center{x,lipHeight(x,y),z};
   eye.mesh(52,32,[&](float u,float v){
    float th=(u-.5f)*tau,ph=(v-.5f)*(pi-.001f);
    float yy=spow(sinf(ph),.42f),xx=spow(sinf(th)*cosf(ph),.39f);
    float taper=1.f-tooth.sharp*s(-.36f,1.f,yy*gap);
    float edge=(.33f*xx-.37f*sq(xx))*gap*s(.1f,1.f,yy*gap);
    V q(w*xx*taper,h*yy+edge,3.02f*spow(cosf(th)*cosf(ph),.51f));
    q.z+=.18f*bell((q.x-.35f*w)/.66f)-.41f*sq(xx);
    // The roots turn back behind the curved gum. On the lower lip this
    // becomes more pronounced as the visible tip advances over the chin.
    if(bottom)q.z-=8.66f*s(-.13f,.52f,yy);
    return r*(center+turn*q);
   },[&](V p,V n,float u,float v){
    V local=turn.inv(r.local(p)-center);
    float enamel=s(-.61f,.81f,dot(n,norm(V(.78f,.11f,.61f))));
    float bright=s(-.4f,.82f,n.z+.13f*n.x);
    float gum=s(.53f,.91f,bottom?v:1-v);
    float occlusion=mix(bottom?.39f:.58f,1.f,s(2.7f,1.07f,abs(j-2.f)));
    float shade=(.35f+.65f*s(-.42f,.48f,n.x+.41f*n.z))*(.89f+.081f*rnd(352+j));
    float sides=s(.44f,.97f,abs(local.x)/w);
    V c=mix(V(34,9,5),V(292,251,208),enamel);
    c+=V(27,12,7)*bright;
    c*=1-.54f*sides;
    c*=bottom?.81f*shade:.82f;
    c*=1-.74f*s(.46f,.06f,a.jaw);
    c+=V(109,68,48)*s(211,230,a.t)*enamel*(bottom?.5f:.96f);
    c*=occlusion*(1-.7f*gum)*(.41f+.59f*open);
    float gloss=powf(sat(dot(n,norm(V(.47f,-.21f,.88f)))),29.f);
    c+=V(79,68,48)*gloss*open;
    c+=V(13,6,3)*s(.5f,.95f,local.y*gap/h);
    c*=1-.46f*(bottom?1:0)*s(.51f,.88f,v);
    float exposed=s(217,230,a.t)*s(1.77f,.71f,abs(j-1.76f));
    c+=V(74,56,43)*exposed*s(-.32f,.51f,n.z)*(bottom?.19f:1.f);
    c+=V(88,78,63)*exposed*s(.3f,.79f,n.x)*(bottom?.13f:.73f);
    return Coat{c};
   });
  }
 }
 void tongue(){
  float pull=s(.34f,.59f,a.jaw);
  if(pull<.01f)return;
  float left=center()-width()+4.37f-2.66f*observe();
  float end=mix(left+7.1f,-2.11f+.21f*a.slide,pull);
  float hook=a.curl;
  end-=3.31f*observe();
  float root=mix(left,end,.49f);
  Lp begin=lips(left,0),mid=lips(root,0),last=lips(end,0);
  float low=begin.upper+.13f,middle=mix(mid.upper,mid.lower,.636f);
  float high=last.lower-2.01f;
  // This muscular crescent rests over the near canine. Its left end
  // protrudes just at the crease, recoiling as the muzzle lifts.
  eye.mesh(90,137,[&](float u,float v){
   float theta=(u-.5f)*tau;
   float x=mix(left,end,v);
   float radius=powf(sat(4.f*v*(1-v)),.412f);
   float sweep=bell((v-.77f)/.281f);
   float d=sinf(theta)*radius;
   float r=cosf(theta)*radius;
   float y=mix(mix(low,middle,v),mix(middle,high,v),v);
   y+=d*(6.29f-.41f*hook)*pull;
   y+=1.52f*bell((v-.35f)/.22f)-2.93f*sweep-.76f*sweep*hook;
   y+=s(.76f,.99f,v)*2.03f-.95f*bell((v-.67f)/.14f);
   y-=1.3f*hook;
   y+=observe()*(.61f-2.64f*s(.47f,.86f,v));
   float z=lipDepth(x,y)-3.69f+11.91f*r;
   z+=1.52f*sweep+2.7f*hook*sweep-.85f*bell((d-.07f)/.27f);
   z-=6.81f*bell(v/.27f)+1.51f*s(.63f,.91f,v);
   V q(x,lipHeight(x,y),z);
   q.z+=.108f*noise(q*1.36f);
   return this->r*q;
  },[&](V p,V n,float u,float v){
   float side=s(0,.43f,v)*s(1.14f,.76f,v);
   float exposure=s(-.76f,.53f,n.z);
   float shine=powf(sat(dot(n,norm(V(.28f,.59f,.72f)))),22.f);
   float moist=powf(sat(dot(n,norm(V(-.17f,.36f,.92f)))),58.f);
   float line=bell((sinf((u-.5f)*tau)-.55f+.077f*sinf(10.81f*v))/.133f);
   V c=V(87,4,5)+V(142,43,35)*exposure;
   c*=.68f+.29f*side+.083f*noise(r.local(p)*1.36f);
   c+=V(102,76,55)*(shine+.36f*moist);
   c+=V(313,249,197)*(line*s(.17f,.29f,v)*s(.74f,.55f,v)*(.87f-.32f*bell((v-.42f)/.056f)));
   c+=V(191,152,121)*bell((v-.703f)/.049f)*bell((sinf((u-.5f)*tau)-.531f)/.151f);
   return Coat{c};
  },0,0,true);
 }
 void mouth(){
  float open=s(.045f,.51f,a.jaw);
  eye.mesh(127,36,[&](float u,float v){
   float x=center()+(2*u-1)*width();
   auto b=lips(x,0);
   float y=mix(b.upper,b.lower,v);
   float z=lipDepth(x,y)-mix(1.62f,9.21f,open)*sinf(v*pi)+1.97f*s(211,230,a.t);
   return r*V(x,lipHeight(x,y),z);
  },[&](V p,V n,float u,float v){
   float gum=bell((v-.89f)/.08f);
   float rim=bell((v-.053f)/.04f);
   V c=V(32,0,2)+V(8,3,2)*gum+V(7,1,3)*rim;
   c*=.62f+.62f*open;
   c+=V(15,2,1)*s(.47f,.14f,u)*s(.42f,.88f,v);
   return Coat{c};
  });
  arcade(open);
  tongue();

 }

 // Small rooted tufts spill over the lip and cover the outer corners of the
 // teeth. They move with the soft tissue instead of the bony jaw.
 template<class Surface> void fringe(Surface skin){
  if(eye.shadowOnly)return;
  eye.current=Skull;
  float openness=s(.1f,.59f,a.jaw);
  for(int i=0;i<128;++i){
   uint32_t tuft=hashU(362101u+i*57269u);
   float u=2*(i+.5f+.31f*rnd(tuft))*(1.f/128.f)-1.f;
   float x=center()+u*(width()+7.2f);
   float y=lips(x,0).upper;
   float lock=15.7f+5.42f*rnd(tuft+51);
   float drift=1.76f*rnd(tuft+23)+.031f*x;
   V location=skin(x,y-lock);
   V normal=norm(cross(skin(x+.5f,y-lock)-location,skin(x,y-lock+.5f)-location));
   float overhang=.8f-2.1f*a.bow-2.17f*s(211,230,a.t)+1.19f*rnd(tuft+378)-.56f*bell((x+28)/11.f);
   float z=lipDepth(x,y)+2.94f;
   V tip=r*V(x+drift,lipHeight(x,y)+overhang,z);
   V direction=norm(tip-location);
   float cream=s(-38.f,24.f,x);
   float west=s(-3,28,x);
   V pigment=mix(V(148,71,53),V(201,132,84),cream);
   pigment+=V(36,21,14)*west;
   pigment*=1-.19f*bell(x/15.f);
   pigment*=1-.24f*tuck();
   float direct=eye.lights.fill.light(location+normal*3.f);
   pigment*=.8f+.2f*direct;
   Knot guide{};guide.p=location;guide.n=normal;guide.d=direction;
   for(int j=0;j<37;++j){
    uint32_t seed=hashU(tuft+54297u*j);
    float rootX=x+1.51f*rnd(seed+314),rootY=y-lock+3.68f*rnd(seed+83);
    V p=skin(rootX,rootY)+normal*(.63f+.39f*rnd(seed+21));
    V d=tip-p+normal*(.76f*rnd(seed+71));
    float l=len(d)*(.869f+.063f*openness+.056f*rnd(tuft+361)-.09f*s(211,230,a.t));
    eye.fibre(p,normal,norm(d),normal*.095f,pigment,V(.039f,.091f,.091f),guide,tuft,l,.18f,.251f,.187f,seed);
   }
  }
 }
};
