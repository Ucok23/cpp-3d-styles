#pragma once
#include "epidermis.h"
#include "mouth.h"
#include "beret.h"
#include "deformation.h"
namespace studio {
struct Expression {
 face::Cutis skin;
 face::Arc frons;
 float eyebrow,orbital,fold;
 Expression(const V&p):skin(p.x,p.y),frons(p.x,p.y),eyebrow(0),orbital(0),fold(0){
  float x=p.x,y=p.y;
  if(y>20&&y<154)eyebrow=face::forehead(x,y);
  if(y>140&&y<268)orbital=face::crows(x,y);
  if(x>399&&x<565&&y>244&&y<380){
   float yy=y-286;
   float d=x-(526-1.2f*yy+.0044f*yy*yy);
   fold=(1.4f*bell((d+18)/15)-1.04f*bell((d+.2f)/4.2f))*bell((y-328)/29);
  }
 }
};
struct LivePortrait {
 Model actor,upper;
 ScatterPatch skin,nose,ear;
 vector<Expression> tension;
 LightSet lights;
 float strength;
 LivePortrait(float weight=1):strength(weight){}
 void bind(Model&rest,Model&muzzle){
  actor=rest;upper=muzzle;
  skin.bind(rest.sheets[0],Dermis);
  nose.bind(rest.sheets[1],Alar);
  ear.bind(rest.sheets[5],Cartilage);
  tension.reserve(rest.sheets.front().samples.size());
  for(auto&s:rest.sheets.front().samples)tension.emplace_back(s.p);
 }
 void warp(const Model&source,Model&current,const Action&a,int region,bool centerLit){
  for(size_t j=0;j<source.sheets.size();j++){
   auto&old=source.sheets[j].samples;
   auto&out=current.sheets[j].samples;
   for(size_t i=0;i<old.size();i++){
    const Sample&p=old[i];auto&q=out[i];
    if(!centerLit)q=p;
    q.p=a.move(p.p,region);
    if(!region&&!j){
     const auto&e=tension[i];
     const auto&fr=e.frons;
     const auto&texture=skin.material[i].relief;
     float shortening=.63f+.26f*a.browPinch+.041f*a.browLift;
     q.p.z+=texture.height()*(.81f+.17f*a.malar);
     q.p.z+=.72f*fr.width+.58f*fr.brow-.33f*fr.line;
     q.p.z+=shortening*(1.37f*fr.width+.61f*fr.brow-.59f*fr.line);
     q.p.z+=1.67f*fr.sag*(.43f+a.malar);
     q.p.y+=.28f*fr.brow*a.browLift-.39f*fr.line*a.browPinch;
     q.p.z+=e.eyebrow*(.009f+.023f*a.browPinch);
     q.p.z+=e.orbital*(.012f+.042f*a.orbital);
     q.p.z+=e.fold*(.72f+1.77f*a.malar);
     auto&cut=e.skin;
     float weight=.32f+.72f*a.malar+.36f*a.focus;
     float creases=cut.furrow*weight;
     q.p.z+=.72f*creases+.124f*cut.striae+.28f*cut.brow+1.75f*cut.drain*a.malar;
     if(centerLit)continue;
     float dry=.53f+.14f*a.browPinch+.026f*a.browLift;
     q.c+=V(1,.91f,.86f)*(11.1f*fr.width+12.4f*fr.brow-11.4f*fr.line)*dry;
     q.c+=V(3,4,6)*fr.temple;
     q.c+=V(1,6,8)*fr.sag*(1-.14f*a.malar);
     q.c+=V(1,.89f,.86f)*(e.orbital*(.15f+.74f*a.orbital)+.19f*e.eyebrow*a.browPinch+e.fold*a.malar*4.11f);
     q.c+=V(1,.93f,.87f)*(17*creases+8.6f*cut.striae+12.3f*cut.brow);
     q.c+=V(6,7,9)*cut.drain*(1+a.malar);
     q.c+=V(5,1,-1)*e.fold*a.malar;
    }else if(!region&&j==1){
     q.p.z+=nose.material[i].relief.height()*1.23f;
    }
   }
  }
  for(size_t i=0;i<source.hairs.size();i++){
   const auto&h=source.hairs[i];auto&q=current.hairs[i];
   if(!centerLit)q=h;
   q.a=a.comb(h.a,region,h.root);q.b=a.comb(h.b,region,h.tip);
  }
 }
 void keratin(Model&live,const Action&a,bool upperLip){
  V main=lights.key.axis,window=lights.sky.axis;
  V kh=unit(a.rotZ+main),wh=unit(a.rotZ+window);
  for(auto&h:live.hairs){
   V p=(h.a+h.b)*.5f;
   V dir=unit(h.b-h.a);
   bool cap=p.y<94&&p.x<584;
   bool crown=p.x<351&&p.y<328;
   bool brow=p.x>=432&&p.y<147;
   float warm=lights.key.fiberVisibility(p),sky=lights.sky.fiberVisibility(p);
   float outer=smooth(498,641,p.x);
   float glossWidth=crown?.19f:brow?.25f:.26f;
   float mainShine=bell((dot(dir,kh)+.06f)/glossWidth);
   float windowShine=bell((dot(dir,wh)-.13f)/glossWidth);
   float pigment=smooth(6,149,h.color.x);
   V amber=V(29,21,11)*(.07f+.93f*outer),ice=V(7,13,18)*(1-.73f*outer);
   if(cap)ice*=.34f;
   if(brow){ice*=.44f;amber*=.56f;}
   V glossy=(amber*(warm*mainShine)+ice*(sky*windowShine))*(.33f+.67f*pigment);
   float transmission=mix(sky,warm,outer);
   float base=(crown?.87f:.835f)+.34f*transmission;
   float diffuse=cap?.87f+.25f*transmission:base;
   if(upperLip){
    // Thick fibres near the roots see little sky under the nose.
    float root=gate(522,645,37,p.x)*gate(293,312,18,p.y);
    diffuse*=1-.58f*root;
    glossy*=1-.78f*root;
   }
   if(crown){
    diffuse*=.993f;
    diffuse*=1-.18f*gate(211,287,21,p.x)*gate(271,318,32,p.y);
    diffuse*=1-.095f*gate(297,347,18,p.x)*gate(172,248,26,p.y);
    glossy*=1-.41f*gate(213,292,21,p.x)*gate(247,309,32,p.y);
   }
   if(upperLip){
    float central=gate(492,596,49,p.x);
    float back=1-smooth(617,654,p.x);
    diffuse*=1-.097f*smooth(306,367,p.y)-.16f*central-.064f*back;
    glossy*=1-.65f*central-.20f*(1-central);
   }
   if(!upperLip&&p.y>326&&p.y<438&&p.x>440){
    float lipShadow=gate(489,625,46,p.x)*gate(355,390,29,p.y);
    float hairline=smooth(621,558,p.x);
    float fraction=(.19f+.22f*hairline+.09f*a.downjaw)*lipShadow;
    float direct=.3f+.7f*warm;
    diffuse*=1-fraction*(1.21f-.42f*direct);
    glossy*=1-.67f*lipShadow;
   }
   V lit=h.color*diffuse+glossy;
   if(crown){
    float roll=gate(203,282,19,p.x)*gate(261,292,28,p.y);
    float shadow=gate(219,304,34,p.x)*gate(306,339,22,p.y);
    lit*=1-.39f*shadow;
    float caudal=gate(234,289,17,p.x)*gate(297,320,16,p.y);
    lit+=V(13,15,18)*caudal;
    lit*=1-.21f*gate(231,289,14,p.x)*gate(311,333,8,p.y);
    float underEar=gate(242,291,19,p.x)*gate(241,293,13,p.y);
    lit*=1-.14f*underEar;
    float skyWash=gate(174,202,36,p.x)*gate(197,264,36,p.y);
    lit+=V(11,11,9)*skyWash;
    lit+=V(11,19,25)*roll;
    float lap=gate(209,245,21,p.x)*gate(155,243,73,p.y);
    lit*=1-.13f*lap;
    float mass=gate(122,212,32,p.x)*gate(176,261,29,p.y);
    lit=mix(lit,V(156,185,203),.22f*mass);
    lit+=V(7,9,13)*mass;
    lit*=1-.11f*gate(331,360,24,p.x)*gate(143,257,21,p.y);
   }
   if(!upperLip&&!crown&&p.y>225){
    float growth=gate(350,493,48,p.x)*gate(253,429,33,p.y);
    lit*=V(1-.09f*growth,1-.16f*growth,1-.14f*growth);
    float flush=gate(429,540,35,p.x)*gate(383,432,33,p.y);
    lit*=V(1-.03f*flush,1-.08f*flush,1-.09f*flush);
    float copper=gate(549,617,26,p.x)*gate(368,424,17,p.y);
    lit+=V(13,4,1)*copper;
    float bristle=gate(541,598,46,p.x)*gate(386,473,33,p.y);
    lit*=1-.16f*bristle;
    lit+=V(3,3,3)*gate(423,512,29,p.x)*gate(422,483,14,p.y);
   }
   if(upperLip){
    float weight=gate(477,619,48,p.x);
    lit*=V(1.02f,.998f-.068f*weight,.97f-.052f*weight);
    lit+=V(8,3,1)*weight;
    lit+=V(14,6,3)*gate(603,646,14,p.x)*gate(346,363,16,p.y);
    lit*=1-.12f*gate(497,619,19,p.x)*gate(324,361,21,p.y);
   }
   if(!upperLip&&p.y>371&&p.x>465){
    float area=gate(515,612,32,p.x)*gate(389,416,28,p.y);
    lit+=V(10,5,2)*area;
    lit+=V(8,5,1)*gate(593,628,23,p.x)*gate(372,399,18,p.y);
    lit+=V(4,3,2)*gate(466,519,29,p.x)*gate(395,429,29,p.y);
    lit*=1-.146f*gate(498,561,24,p.x)*gate(377,401,26,p.y);
    lit+=V(14,2,1)*gate(532,607,37,p.x)*gate(385,428,33,p.y);
    lit+=V(17,14,7)*gate(592,628,27,p.x)*gate(429,466,28,p.y);
    float warm=gate(578,637,34,p.x)*gate(423,488,28,p.y);
    lit=mix(lit,V(185,139,89),.29f*warm);
    lit*=1-.17f*gate(516,573,34,p.x)*gate(452,503,37,p.y);
   }
   if(!upperLip){
    float border=gate(338,431,44,p.x)*gate(285,412,41,p.y);
    float longCurl=gate(384,511,48,p.x)*gate(345,438,51,p.y);
    lit-=V(4,5,5)*border+V(1,1,2)*longCurl;
    float jowl=gate(445,521,31,p.x)*gate(373,428,33,p.y);
    lit*=1-.189f*jowl;
    lit*=1-.089f*gate(356,433,35,p.x)*gate(288,398,61,p.y);
    lit*=1-.17f*gate(622,657,39,p.x)*gate(398,436,42,p.y);
    if(crown){
     float curl=gate(229,286,24,p.x)*gate(288,301,8,p.y);
     lit+=V(3,9,11)*curl;
     lit*=1-.19f*gate(248,295,25,p.x)*gate(309,336,9,p.y);
     lit+=V(11,18,23)*gate(222,256,16,p.x)*gate(297,316,20,p.y);
     lit-=V(6,9,11)*gate(296,357,25,p.x)*gate(149,265,31,p.y);
    }
   }
   h.color=mix(h.color,lit,strength);
  }
 }
 void undercoat(Model&live,const Action&a,int layer){
  auto&g=live.sheets[layer];
  g.shadeNormals([&](Sample&s,V n,float u,float v){
   float warm=lights.key.fiberVisibility(s.p),sky=lights.sky.fiberVisibility(s.p);
   float k=sat(dot(n,lights.key.axis)),b=sat(dot(n,lights.sky.axis));
   float t=smooth(503,644,s.p.x);
   float f=mix(sky*(.62f+.38f*b),warm*(.71f+.29f*k),t);
   V color=s.c*(.75f+.44f*f);
   if(!layer)color*=V(.922f,.845f,.853f);
   if(layer&&s.p.y>356)color*=1-.23f*gate(495,616,35,s.p.x)*gate(354,393,26,s.p.y);
   color+=V(13,19,21)*(sky*b*.44f)+V(24,16,6)*(warm*k*t*.44f);
   s.c=mix(s.c,color,strength);
  });
 }
 void reconcileEyes(Model&eyes,const Model&restEyes,const Action&a){
  auto&live=actor.sheets.front();
  for(size_t j=0;j<eyes.sheets.size();j++){
   auto&g=eyes.sheets[j];auto&base=restEyes.sheets[j];
   if(g.ny==54||g.ny==11){
    // The curved tear film and the sclera share the moving shadows of the
    // upper lash, nose and bridge. Specular pinpricks survive soft occlusion.
    for(int j=0;j<=g.ny;j++)for(int i=0;i<=g.nx;i++){
     Sample&s=g.at(i,j);
     tissue::Surface point{g,i,j};
     V n=point.normal(2);
     float warm=lights.key.visibility(s.p,n)*lights.key.extinction(s.p);
     float cold=lights.sky.visibility(s.p,n)*lights.sky.extinction(s.p);
     float bounce=lights.roof.visibility(s.p,n);
     float glint=smooth(61.f,143.f,s.c.x);
     float flux=.91f+.17f*warm+.1f*cold+.057f*bounce;
     if(g.ny==11)flux*=.91f+.12f*warm;
     s.c*=mix(flux,1.04f,glint);
    }
    continue;
   }
   bool far=g.nx<155,top=g.ny==67;
   for(int y=0;y<=g.ny;y++)for(int x=0;x<=g.nx;x++){
    auto&s=g.at(x,y);
    float v=float(y)/g.ny;
    float u=float(x)/g.nx;
    V rest=base.samples[y*(g.nx+1)+x].p;
    V adj=skin.sampleAt(live,rest.x,rest.y);
    float edge=max(smooth(top?.26f:.32f,.87f,v),1-gate(.29f,.72f,far?.25f:.18f,u));
    V raw=a.sunlight(s.c,s.gain);
    tissue::Surface tissue{g,x,y};
    V n=unit(tissue.normal(2)+tissue.normal(6));
    float k=lights.key.visibility(s.p,n)*lights.key.extinction(s.p);
    float b=lights.roof.visibility(s.p,n);
    float s0=lights.sky.visibility(s.p,n)*lights.sky.extinction(s.p);
    float sun=std::max(0.f,dot(n,lights.key.axis));
    float shade=.88f+.12f*b+.08f*k+.04f*s0;
    if(!top&&far)shade*=.91f;
    if(!far&&!top)shade*=1-.14f*smooth(154,173,rest.y);
    if(far&&!top)shade*=1-.12f*smooth(205,178,rest.y);
    V spec=V(79,56,38)*(gloss(n,a.rotZ,lights.key.axis,.47f)*k);
    V reflected=V(11,8,5)*(.31f+.69f*sun)*(far?.55f:.9f)*k;
    raw=raw*shade+spec+reflected;
    s.gain=0;
    s.c=mix(raw,adj,edge*strength);
   }
  }

 }
 void animate(const Action&a,const Model&rest,const Model&muzzle,const Model&frames,Model&eyes,Model&lip,bool centerLit){
  warp(rest,actor,a,0,centerLit);warp(muzzle,upper,a,1,centerLit);
  Model restEyes=eyes;
  for(auto&grid:eyes.sheets){
   bool upper=grid.ny==67;
   bool lid=upper||grid.ny==78;
   for(int y=0;y<=grid.ny;y++)for(int x=0;x<=grid.nx;x++){
    auto&s=grid.at(x,y);
    V p=s.p;
    s.p=a.move(p);
    if(!lid)continue;
    // Fit the soft skin at the outer edge of the tarsal plate to the
    // live cheek. A differentiable contact constraint keeps raised bags,
    // fine folds and the small wet rim above the deformed base surface.
    V floor=skin.sampleAt(actor.sheets.front(),p.x,p.y,true);
    float v=float(y)/grid.ny,u=float(x)/grid.nx;
    float end=max(smooth(.27f,.94f,v),1-gate(.23f,.78f,.18f,u));
    V anchor=a.move(V(p.x,p.y,face::skull(p.x,p.y)));
    V diff=floor-anchor;
    s.p+=diff*end;
    float push=s.p.z-floor.z;
    float eps=.13f+.63f*gate(.17f,.73f,.24f,u)*smooth(.07f,.48f,v);
    float d=push-eps;
    float smoothMax=.5f*(sqrtf(.47f+d*d)-d);
    s.p.z+=smoothMax*smooth(.0f,.13f,v);
   }
  }
  for(auto&h:eyes.hairs){h.a=a.move(h.a);h.b=a.move(h.b);}
  // For short exposures reuse the midpoint irradiance in material
  // coordinates on broad diffuse surfaces and on the moving hairs.
  // Eyelids, tears, the cornea, lens and moving lip reflect at each
  // sample. Every instant rasterizes a separately posed 3D subject.
  if(!centerLit){
  lights.illuminate(a,actor,frames,upper,eyes,lip);
  skin.light(actor.sheets[0],rest.sheets[0],a,lights,strength);
  nose.light(actor.sheets[1],rest.sheets[1],a,lights,strength,&actor.sheets[0]);
  ear.light(actor.sheets[5],rest.sheets[5],a,lights,.39f*strength);
  undercoat(actor,a,8);undercoat(upper,a,0);
  for(auto&grid:actor.sheets)if(grid.nx==947)bonnet::directional(grid,a);
  keratin(actor,a,false);keratin(upper,a,true);
  }
  face::wetLip(lip,a,&lights);
  reconcileEyes(eyes,restEyes,a);
 }
};
}
