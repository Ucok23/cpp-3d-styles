#pragma once
#include "transport.h"
#include "skin_light.h"
#include "portrait.h"
#include "relief.h"
namespace studio {
enum Tissue{Dermis,Alar,Cartilage};
struct DermalPoint {
 V albedo,reference;
 float roughness,ambient,inset;
 face::Relief relief;
};
// Melanin is patchy, especially in the sun-exposed forehead. Haemoglobin
// becomes more visible on the nose, near the eyelids and above the beard.
inline DermalPoint tissuePoint(const Sample&base,Tissue layer,const tissue::Surface&surface){
 float x=base.p.x,y=base.p.y;
 float melt=noise(x*.058f,y*.055f,731u),blotch=noise(x*.019f,y*.028f,34u);
 float salt=noise(x*.181f,y*.142f,112u),thread=noise((x-.42f*y)*.26f,(y+.18f*x)*.43f,309u);
 float spot=smooth(.56f,.9f,salt)*smooth(-.13f,.38f,melt)+.43f*smooth(.46f,.89f,thread);
 float dry=smooth(179,75,y);
 float age=1-.14f*spot-.053f*melt-.049f*blotch-.048f*salt-.041f*thread;
 V albedo=V(.552f,.284f,.177f)*age;
 float flush=.6f*g(x,y,496,242,68,67)+.23f*g(x,y,563,111,49,36)+.28f*blotch+.25f*melt;
 if(layer==Alar)flush+=.84f+.43f*g(x,y,612,295,54,19);
 if(layer==Cartilage)flush+=.72f;
 albedo+=V(.051f,-.037f,-.010f)*flush;
 float vascular=smooth(.45f,.84f,noise((x+.7f*y)*.49f,y*.062f,571u))*smooth(.1f,.62f,salt);
 albedo-=V(.022f,.039f,.015f)*vascular;
 float upperFace=smooth(110,39,y);
 albedo+=V(.014f,.021f,.014f)*upperFace;
 float socket=g(x,y,511,161,67,43)+.66f*g(x,y,660,160,29,38);
 float glabella=g(x,y,582,114,53,34)+.84f*g(x,y,648,135,39,19);
 float whiskers=smooth(347,294,x)*gate(143,320,65,y)+smooth(289,405,y);
 float tint=1-.41f*socket-.18f*glabella-.29f*whiskers;
 if(layer==Alar)tint*=1-.33f*g(x,y,578,299,34,11);
 albedo*=tint;
 float creases=face::forehead(x,y)+face::crows(x,y);
 albedo*=1+.0036f*std::clamp(creases,-56.f,29.f);
 V n=surface.normal(7);
 float ao=surface.visibility(n);
 float tooth=face::roughness(x,y);
 float rough=.43f+.065f*dry+.043f*melt+.046f*salt+.028f*thread+.029f*tooth;
 if(layer==Alar)rough-=.055f;
 if(layer==Cartilage)rough+=.05f;
 // The wide unoccluded diffuse field is used to white-balance the
 // artist's under-skin chroma in linear light. It never includes a shadow
 // or glint. These are integrated with the actual angular lighting below.
 V wide=surface.normal(19);
 float shutter=553+.36f*std::clamp(y,0.f,199.f)-32*smooth(201,285,y);
 float door=smooth(shutter-46,shutter+51,x+.04f*(base.p.z+45));
 V warm=V(1.06f,.913f,.536f)*(.071f+.93f*door);
 V window=V(.153f,.305f,.536f)*(.69f+.31f*smooth(617,412,x));
 V white=V(.122f,.178f,.211f);
 float nl=dot(wide,unit(V(.932f,-.322f,.306f))),ns=dot(wide,unit(V(-.862f,-.266f,.409f))),nu=dot(wide,unit(V(-.19f,-.82f,.48f)));
 float ambient=.058f+.032f*sat(wide.y)+.052f*sat(nu);
 V floor=V(.31f,.119f,.059f)*(ss((.24f+wide.y)*1.3f)*.32f+.12f);
 V reference=warm*sat((nl+.09f)*.92f)+window*sat((ns+.18f)*.86f)+white*sat((nu+.22f)*.84f);
 reference+=V(1.f,.77f,.84f)*ambient+floor;
 reference*=albedo;
 face::Relief relief(x,y,layer==Alar);
 rough+=.052f*relief.channel-.043f*relief.oil+.036f*relief.pitting;
 return {albedo,reference,std::clamp(rough,.277f,.68f),ao,tooth,relief};
}
struct Irradiance {
 float key=0,sky=0,bounce=0,tuft=0;
 Irradiance operator+(const Irradiance&q)const{return {key+q.key,sky+q.sky,bounce+q.bounce,tuft+q.tuft};}
 Irradiance operator-(const Irradiance&q)const{return {key-q.key,sky-q.sky,bounce-q.bounce,tuft-q.tuft};}
 Irradiance operator*(float f)const{return {key*f,sky*f,bounce*f,tuft*f};}
};
inline float gloss(V n,V eye,V light,float alpha){
 float nl=sat(dot(n,light)),nv=sat(dot(n,eye));
 V h=unit(eye+light);
 float nh=sat(dot(n,h)),vh=sat(dot(eye,h));
 if(nl<1e-4f||nv<1e-4f)return 0;
 float rough=alpha*alpha;
 float a2=rough*rough;
 float d=a2/sq(1+nh*nh*(a2-1));
 float k=.5f*rough;
 float fresnel=.031f+.969f*sq(sq(1-vh))*(1-vh);
 float g=nl/((nv*(1-k)+k)*(nl*(1-k)+k));
 return .25f*d*fresnel*g;
}
inline V display(V c){
 return {255*sqrtf(max(0.f,c.x)),255*sqrtf(max(0.f,c.y)),255*sqrtf(max(0.f,c.z))};
}
struct ScatterPatch {
 Tissue layer;
 vector<DermalPoint> material;
 void bind(Grid&g,Tissue type){
  layer=type;
  material.resize(g.samples.size());
  for(int y=0;y<=g.ny;y++)for(int x=0;x<=g.nx;x++){
   tissue::Surface patch{g,x,y};
   material[y*(g.nx+1)+x]=tissuePoint(g.at(x,y),type,patch);
  }
 }
 // Separable diffusion integrates a narrow cellular lobe and a broad
 // dermal lobe. The latter transports red light further than blue.
 // Distance is measured on the deformed surface, including across a fold.
 void diffuse(Grid&g,vector<V>&temp,bool horizontal){
  int stride=horizontal?1:g.nx+1;
  int len=horizontal?g.nx:g.ny;
  int steps=layer==Alar?2:1;
  for(int y=0;y<=g.ny;y++)for(int x=0;x<=g.nx;x++){
   int id=y*(g.nx+1)+x;
   auto&s=g.samples[id];
   int offset=horizontal?x:y;
   auto sample=[&](int j)->V{return horizontal?g.samples[j].c:temp[j];};
   V local=sample(id);
   V narrow=local*.39f,broad=local*.235f;
   for(int sign:{-1,1}){
    auto path=[&](int r){
     int i=id+stride*std::clamp(r*steps*sign,-offset,len-offset);
     V d=g.samples[i].p-s.p;
     return mix(sample(i),local,sat(.0071f*dot(d,d)));
    };
    V one=path(1),two=path(2),four=path(4),seven=path(7),eleven=path(11);
    narrow+=one*.21f+two*.095f;
    broad+=one*.074f+two*.11f+four*.093f+seven*.071f+eleven*.0345f;
   }
   V filtered=local*V(.11f,.27f,.38f)+narrow*V(.44f,.54f,.54f)+broad*V(.45f,.19f,.08f);
   if(horizontal)temp[id]=filtered;else s.c=filtered;
  }
 }
 V sampleAt(Grid&skin,float x,float y,bool position=false)const{
  float v=sat((y+106)/620);
  float left=face::nearEdge(y),right=face::farEdge(y);
  float u=sat((x-left)/max(.01f,right-left));
  float i=min(skin.nx-.001f,u*skin.nx),j=min(skin.ny-.001f,v*skin.ny);
  int l=int(i),t=int(j);
  auto fetch=[&](int u,int v){
   auto&s=skin.at(u,v);
   return position?s.p:s.c;
  };
  return mix(mix(fetch(l,t),fetch(l+1,t),i-l),mix(fetch(l,t+1),fetch(l+1,t+1),i-l),j-t);
 }
 void light(Grid&g,const Grid&base,const Action&a,const LightSet&light,float blend,Grid*skin=nullptr){
  constexpr int stride=3;
  int nx=(g.nx+stride-1)/stride+1,ny=(g.ny+stride-1)/stride+1;
  vector<Irradiance> lighting(nx*ny);
  for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
   int x=min(i*stride,g.nx),y=min(j*stride,g.ny);
   V p=g.at(x,y).p;
   tissue::Surface point{g,x,y};
   V n=point.normal(6);
   float k=light.key.visibility(p,n),s=light.sky.visibility(p,n),r=light.roof.visibility(p,n);
   float keyTransmission=light.key.extinction(p,.16f),skyTransmission=light.sky.extinction(p,.28f);
   lighting[j*nx+i]={k*(.08f+.92f*keyTransmission),s*(.11f+.89f*skyTransmission),r,.5f*(keyTransmission+skyTransmission)};
  }
  vector<V> highlight(g.samples.size()),temp(g.samples.size()),tonality(g.samples.size());
  for(int y=0;y<=g.ny;y++)for(int x=0;x<=g.nx;x++){
   int id=y*(g.nx+1)+x;
   int i=min(nx-2,x/stride),j=min(ny-2,y/stride);
   float u=float(x-i*stride)/stride,v=float(y-j*stride)/stride;
   const auto*l=&lighting[j*nx+i];
   Irradiance q=mix(mix(l[0],l[1],u),mix(l[nx],l[nx+1],u),v);
   auto&s=g.samples[id];
   V p=s.p;
   float X=p.x,Y=p.y;
   tissue::Surface patch{g,x,y};
   V n=unit(patch.normal(4)*.6f+patch.normal(11)*.4f);
   V fine=unit(patch.normal(1)*1.37f-n*.37f);
   const auto&mat=material[id];
   float nl=dot(n,light.key.axis),ns=dot(n,light.sky.axis),nu=dot(n,light.roof.axis);
   // The warm light falls across the face through the narrow cafe door.
   // Below the sill there is a broader, dimmer return.
   float shutter=553+.36f*std::clamp(Y,0.f,199.f)-32*smooth(201,285,Y);
   float door=smooth(shutter-46,shutter+51,X+12*a.yaw+.04f*(p.z+45));
   float keyStrength=.071f+.93f*door;
   float ambient=.058f+.032f*sat(n.y)+.052f*sat(nu);
   float sphere=.24f+.76f*(q.key*.51f+q.sky*.34f+q.bounce*.15f);
   float horizon=.28f+.72f*mat.ambient;
   float fill=smooth(617,412,X);
   float spill=ss((.24f+n.y)*1.3f)*.32f+.12f;
   V window=V(.153f,.305f,.536f)*(.69f+.31f*fill);
   V warm=V(1.06f,.913f,.536f)*keyStrength;
   V white=V(.122f,.178f,.211f);
   V floor=V(.31f,.119f,.059f)*spill;
   float main=sat((nl+.09f)*.92f)*q.key;
   float cool=sat((ns+.18f)*.86f)*q.sky;
   float skylight=sat((nu+.22f)*.84f)*q.bounce;
   float ambientMask=horizon*sphere*(.28f+.72f*q.tuft);
   V irradiance=(warm*main+window*cool+white*skylight)*horizon;
   irradiance+=(V(1.0f,.77f,.84f)*ambient+floor)*ambientMask;
   tonality[id]=a.sunlight(s.c,s.gain*.83f);
   const face::Relief&cells=mat.relief;
   if(layer!=Cartilage){
    float weight=(layer==Alar?1.42f:.92f)*smooth(19,118,tonality[id].x);
    tonality[id]+=cells.transmission()*weight;
    float perfusion=.61f+.39f*a.breath+.22f*a.orbital;
    tonality[id]+=V(5,-1,-2)*cells.vascular*perfusion;
   }
   if(layer==Dermis&&X>407&&X<548&&Y>185&&Y<287){
    // A tight return through the lower quadrant of the lens on the
    // raised cheek. Project the ray onto the physical spectacle plane.
    V lamp=light.key.axis;
    float lensZ=23-.388f*(X-464)+.09f*(Y-180);
    float travel=(lensZ-p.z)/max(.14f,lamp.z+.388f*lamp.x-.09f*lamp.y);
    V hit=p+lamp*travel;
    float u=(hit.x-526)/66.f,v=(hit.y-182)/54.f;
    float aperture=smooth(1.55f,.68f,u*u+v*v)*smooth(-4,7,travel);
    float band=::g(u,v,-.12f,.865f,.61f,.56f)*aperture;
    float concentration=band*smooth(201,226,Y)*smooth(285,249,Y);
    float angle=.17f+.83f*smooth(.03f,.269f,a.yaw);
    float focus=.53f+.47f*sat(.8f*a.malar+.7f*a.focus);
    float gain=concentration*angle*focus*(.78f+.22f*q.key);
    irradiance+=V(.121f,.091f,.056f)*gain;
    tonality[id]+=V(30,22,13)*gain;
   }
   s.c=mat.albedo*irradiance;
   float spec=gloss(fine,a.rotZ,light.key.axis,mat.roughness);
   float bounce=gloss(fine,a.rotZ,light.sky.axis,min(.76f,mat.roughness+.095f));
   float up=gloss(fine,a.rotZ,light.roof.axis,min(.76f,mat.roughness+.075f));
   V reflection=warm*(q.key*spec*.59f)+window*(q.sky*bounce*.64f)+white*(q.bounce*up*.77f);
   float slip=sat(dot(fine,light.key.axis)),skylightFine=sat(dot(fine,light.sky.axis));
   float relief=.054f*(slip-sat(nl))*q.key*keyStrength+.041f*(skylightFine-sat(ns))*q.sky;
   reflection+=V(1,.81f,.72f)*relief;
   if(layer!=Cartilage){
    // The oily stratum gives a second narrow reflection. Broken skin
    // around follicles interrupts it, especially across the nose ridge.
    float film=.73f+.61f*cells.oil+.24f*cells.water;
    float specWidth=std::clamp(mat.roughness-.085f,.235f,.47f);
    float slick=gloss(fine,a.rotZ,light.key.axis,specWidth);
    float coolSpot=gloss(fine,a.rotZ,light.sky.axis,specWidth+.083f);
    float cap=std::min(.39f,slick)*q.key;
    float reflected=std::min(.317f,coolSpot)*q.sky;
    V lobe=warm*cap+window*reflected;
    float peak=(layer==Alar?.41f:.23f)*film*cells.oil;
    reflection+=lobe*peak;
    // Small ridges and the shadowed side of the same duct share one
    // footprint. Their glancing angles change with the turn.
    float scuff=sat(.67f+.41f*cells.water-.3f*cells.pitting);
    float glancing=(layer==Alar?.83f:.43f)*scuff;
    reflection+=V(.81f,.77f,.61f)*glancing*relief;
   }
   highlight[id]=reflection*horizon;
  }
  diffuse(g,temp,true);diffuse(g,temp,false);
  for(int y=0;y<=g.ny;y++)for(int x=0;x<=g.nx;x++){
   int id=y*(g.nx+1)+x;
   auto&s=g.samples[id];
   const auto&raw=base.samples[id];const auto&mat=material[id];
   V guide=tonality[id];
   float f=layer==Alar?.16f:(layer==Cartilage?.052f:.187f);
   V old=mat.reference;
   V relative{
    std::clamp(s.c.x/max(.006f,old.x),.22f,1.91f),
    std::clamp(s.c.y/max(.006f,old.y),.22f,1.91f),
    std::clamp(s.c.z/max(.006f,old.z),.22f,1.91f)};
   V chroma=guide*(1.f/255);
   V linear=chroma*chroma*mix(V::all(1),relative,.58f);
   V broad=mix(linear,s.c,f);
   V protectedSpec=highlight[id]*(smooth(11,86,guide.x)*(layer==Alar?1.39f:1.f));
   V physical=display(broad+protectedSpec);
   const auto&cells=mat.relief;
   float brow=layer==Dermis?::g(raw.p.x,raw.p.y,599,67,107,69):0;
   float surfaceTooth=(layer==Alar?14.8f:6.2f+3.8f*brow)*mat.inset;
   if(layer!=Cartilage){
    float scatter=(layer==Alar?1.29f:.91f)*smooth(26,111,physical.x);
    float cavities=1.21f*cells.pitting+cells.channel-.57f*cells.crest;
    physical+=V::all(scatter*(4.9f*cells.water-5.1f*cavities));
   }
   physical+=V(-5,-1,1)*brow;
   physical+=V::all(surfaceTooth)*smooth(24,115,physical.x);
   if(layer==Alar&&skin){
    float u=x/float(g.nx),v=y/float(g.ny);
    float edge=smooth(.0f,.153f-.094f*smooth(.61f,.84f,v),u)*smooth(.011f,.2f,v);
    float side=::g(u,v,.25f,.94f,.23f,.061f);
    physical=mix(physical,guide,.43f*side);
    physical+=V(5,2,0)*side;
    physical-=V(4,3,3)*::g(u,v,.16f,.87f,.12f,.05f);
    physical=mix(sampleAt(*skin,raw.p.x,raw.p.y),physical,edge);
   }
   s.c=mix(guide,physical,blend);
   s.gain=0;
  }
 }
};
}
