#pragma once
#include "coiffure.h"
namespace bonnet {
// The nape consists of two families of hair. Fine, less reflective wool
// carries most of the volume. Broad locks sweep through it and end in flat
// fans with gaps wide enough to see the cafe. Their lift away from the
// dark roots increases the cool scattering along the upper edge.
struct NapeLock {
 V guide[5];
 float width,depth,brightness;
 int tufts;
 void lay(Model&m,Rand&r)const{
  bool fringe=guide[4].x<174;
  bool loop=guide[4].x>245;
  bool key=brightness>144;
  for(int t=0;t<tufts;t++){
   float bank=r.range(-.86f,.93f);
   float twist=r.range(-1.44f,2.36f);
   float splay=r.normal()*.74f;
   float phase=r.range(0,tau);
   float offset=r.normal()*.58f;
   float strandDepth=r.normal()*.46f;
   float roll=r.normal()*2.1f;
   float arc=r.range(.77f,1.09f);
   float tint=r.range(.74f,1.22f);
   float loosen=r.range(.31f,1.18f);
   float angle=r.range(6,10);
   int count=3+int(r.u()*7);
   for(int n=0;n<count;n++){
    bool solo=n==0;
    float radius=r.range(.55f,1.18f);
    float chord=std::clamp(arc+r.normal()*(solo?.13f:.038f),.68f,1.19f);
    float x0=offset+.16f*r.normal(),z0=strandDepth+.13f*r.normal();
    float unravel=r.normal()*(solo?2.4f:.54f);
    float jitter=r.range(-.52f,.52f);
    float opacity=r.range(.51f,.87f);
    float w=r.range(.44f,.83f)*(solo?.79f:1);
    float dye=tint*r.range(.83f,1.17f);
    V last;
    constexpr int segments=25;
    for(int j=0;j<=segments;j++){
     float u=j/float(segments),v=u*chord,b=sat(v),flex=b*b;
     V g=spline(guide,b);
     V along=unit(spline(guide,min(1.f,b+.018f))-spline(guide,max(0.f,b-.018f)));
     V axis=unit(cross({0,0,1},along));
     V normal=cross(along,axis);
     if(v>1)g+=along*(v-1)*(fringe?80.f:109.f);
     float bend=bank+twist*b;
     V lateral=axis*cosf(bend)+normal*sinf(bend);
     V soft=cross(along,lateral);
     float grain=sinf(phase+angle*b+jitter);
     float spring=(1.3f*grain+.57f*cosf(5.7f*b+2*phase))*(.41f+loosen*flex);
     float free=flex*(splay+unravel);
     float cone=(.47f+.73f*sinf(pi*b))*(1-.54f*flex);
     float ripple=(.46f+.51f*flex)*cosf(phase+b*13+1.7f*jitter);
     float dx=x0*width*cone+spring+free+ripple;
     float dz=z0*depth*cone+roll+radius*cosf(phase+angle*b);
     V p=g+lateral*dx+soft*dz;
     if(loop){
      float marcel=gate(236,296,23,p.y)*gate(208,284,31,p.x);
      p.x+=1.13f*marcel*sinf(p.y*.39f+phase);
      p.y+=1.21f*marcel*sinf(p.x*.31f+phase);
     }
     if(j){
      float cut=smooth(0,.19f,u)*smooth(1,.77f,u);
      float turn=bell((dot(soft,unit({-.66f,-.49f,.62f}))-.53f)/.37f);
      float sky=brightness*dye*(.72f+.31f*turn+.11f*ripple);
      float shadow=bell((p.x-220-.084f*(p.y-170))/6.74f)*gate(154,213,41,p.y);
      float back=smooth(119,175,p.y);
      sky*=1-.68f*shadow;
      sky*=.35f+.65f*back;
      if(loop)sky*=1-.47f*smooth(260,301,p.y);
      V c=silverLight(sky,.032f);
      c+=V(13,19,23)*(turn*back);
      if(!key)c*=.84f;
      float d=w*(1-.71f*sq(u));
      m.hair(last,p,c,d,opacity*cut,0,(j-1)/float(segments),u);
     }
     last=p;
    }
   }
  }
 }
};
inline void recut(Model&m,size_t start){
 // Comb the wisps that lie flush against the ear into separate families.
 // At the free edge, a sparse collection of longer hairs escapes the part.
 auto wall=[](V p){
  float length=gate(143,224,43,p.y)*smooth(219,144,p.x);
  float weight=smooth(-148,-236,p.z);
  float tail=smooth(252,315,p.y)*smooth(229,175,p.x);
  p.x+=length*(9.3f+6.8f*weight);
  p.x+=3.74f*gate(226,266,21,p.y)*smooth(181,147,p.x);
  p.x-=tail*4.8f;
  float split=gate(217,254,21,p.x)*gate(180,258,46,p.y);
  p.x-=2.41f*split;
  float canal=gate(267,313,36,p.x)*gate(208,252,23,p.y)*smooth(-181,-118,p.z);
  p.x+=6.82f*canal;
  float hook=gate(226,279,29,p.x)*gate(265,301,25,p.y);
  p.y-=1.36f*hook;
  p.z+=6.81f*hook;
  return p;
 };
 for(size_t j=start;j<m.hairs.size();j++){
  auto&h=m.hairs[j];
  V p=(h.a+h.b)*.5f;
  if(p.x>389||p.y<88)continue;
  h.a=wall(h.a);h.b=wall(h.b);
  float fly=smooth(199,151,p.x)*gate(157,248,42,p.y);
  float outside=smooth(176,132,p.x)*gate(153,266,34,p.y);
  float open=gate(213,229,7,p.x)*gate(140,201,37,p.y);
  float wind=gate(126,207,54,p.x)*gate(171,242,31,p.y);
  float low=gate(189,284,33,p.x)*gate(272,334,21,p.y);
  float knot=gate(254,325,35,p.x)*gate(142,209,31,p.y);
  float edge=gate(178,202,33,p.x)*gate(243,297,36,p.y);
  float channel=gate(219,286,28,p.x)*gate(244,298,21,p.y);
  h.alpha*=1-.76f*fly;
  h.alpha*=1-.69f*outside;
  h.alpha*=1-.37f*wind;
  h.alpha*=1-.67f*open;
  h.alpha*=1-.36f*channel;
  h.width*=1-.09f*low;
  h.color*=1-.15f*wind-.13f*low;
  h.color*=1-.46f*open;
  h.color+=V(11,9,11)*knot+V(16,19,21)*edge;
  h.color*=1-.17f*gate(240,317,43,p.x)*gate(122,163,17,p.y);
  h.color+=V(14,19,16)*gate(148,197,24,p.x)*gate(185,230,41,p.y);
 }
 Rand r(448941);
 static const NapeLock locks[]={
  // Three lifted bundles, with weaker flyaway points between them.
  {{{218,145,-267},{199,173,-259},{176,187,-248},{161,198,-247},{142,205,-250}},7,7,181,14},
  {{{213,153,-241},{202,178,-262},{184,203,-274},{167,215,-277},{143,222,-282}},6,6,209,17},
  {{{211,158,-257},{198,190,-263},{174,218,-272},{162,232,-268},{127,247,-270}},5,8,204,12},
  {{{224,120,-279},{209,151,-287},{190,170,-290},{170,188,-285},{145,198,-274}},6,9,152,13},
  {{{227,123,-261},{211,153,-274},{193,185,-283},{172,193,-276},{158,209,-266}},9,7,107,9},
  {{{226,131,-249},{205,168,-257},{184,196,-264},{163,205,-259},{138,215,-258}},6,7,213,18},
  {{{221,143,-235},{202,172,-254},{186,201,-256},{162,210,-261},{146,224,-254}},5,6,179,12},
  {{{223,146,-248},{207,170,-246},{183,199,-241},{166,218,-235},{138,230,-233}},4,5,88,9},
  {{{223,152,-246},{205,186,-241},{180,217,-237},{160,232,-237},{134,248,-242}},6,8,207,14},
  {{{221,154,-254},{208,187,-242},{192,213,-238},{174,229,-239},{153,250,-239}},8,6,189,11},
  {{{221,157,-247},{203,195,-252},{186,219,-243},{156,241,-235},{142,264,-238}},5,7,143,6},
  {{{209,165,-238},{193,209,-237},{182,237,-243},{168,251,-232},{158,279,-229}},5,5,173,8},
  // Swept-down undercolour and broken points overlapping the collar.
  {{{222,140,-275},{199,184,-267},{183,231,-263},{182,275,-252},{193,321,-249}},10,9,163,13},
  {{{222,149,-251},{197,198,-244},{190,259,-239},{199,292,-228},{216,334,-229}},9,8,184,14},
  {{{221,146,-241},{211,198,-234},{196,249,-229},{214,291,-223},{243,328,-211}},8,7,42,12},
  {{{221,160,-241},{208,209,-243},{203,260,-245},{218,298,-239},{232,335,-224}},8,8,141,9},
  {{{213,170,-232},{205,224,-226},{209,265,-224},{229,306,-219},{259,336,-211}},7,5,68,11},
  {{{209,167,-240},{204,208,-218},{211,249,-215},{231,287,-201},{267,320,-201}},6,6,157,14},
  // A pair of looped locks arcs up tightly against the back of the lobe.
  {{{220,168,-214},{220,219,-208},{237,264,-198},{261,291,-174},{299,296,-169}},5,6,39,16},
  {{{213,175,-213},{219,233,-207},{237,270,-184},{260,293,-167},{293,298,-163}},5,5,184,19},
  {{{208,180,-197},{213,239,-195},{232,279,-188},{258,304,-177},{295,299,-173}},3,5,117,14},
  {{{209,178,-211},{206,236,-209},{225,277,-195},{246,303,-192},{279,313,-182}},6,6,47,12},
  {{{213,158,-209},{203,230,-199},{217,270,-196},{233,301,-191},{270,325,-184}},4,5,166,9}
 };
 for(const auto&lock:locks)lock.lay(m,r);
}
}
