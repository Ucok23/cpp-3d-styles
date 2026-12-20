#pragma once
#include "coast.hpp"

// Strands of the coastal scrub creep over the lip. Each is rooted on the
// displaced cliff. The soft lower shoots hang farther from the rock as they
// descend. The outer lobes dry to rust before the foliage overhead does.
void hangingScrub(Scene& s){
 Dice g{139117u};
 const size_t limit=s.verts.size()+178000;
 for(int j=0;j<16600;j++){
  float u=g.range(.094f,.541f),v=g.range(.47f,1.f);
  Vertex root=bluff(u,v);
  V p=root.p;
  if((root.mat!=SHRUB&&root.mat!=CANOPY)||p.z<16.f||p.x>5||p.y>293)continue;
  if(Terrace::corridor(p)>.05f)continue;
  float sun=spot(p,-28,274,29,39)+spot(p,-59,263,14,34)+.51f*spot(p,-93,254,31,29);
  float lobes=fb(V(p.x*.23f,p.y*.054f,p.z*.14f),4);
  float growth=.69f+.21f*sun+.61f*lobes;
  if(g.pick()>growth)continue;
  if(s.verts.size()>limit)break;
  float live=S(21,35,p.z+5.37f*lobes+2.18f*fb(p*.42f));
  float green=S(.43f,.93f,sun+.43f*lobes+.36f*live+.18f*g.pick());
  float amber=pulse(p.x,-8,11)*pulse(p.z,27,8)+.69f*pulse(p.x,-97,17)*pulse(p.z,30,8);
  V stem=mix(V(119,65,34),V(151,129,37),live);
  stem=mix(stem,V(119,148,40),green);
  stem=mix(stem,V(184,92,42),sat(amber));
  stem*=g.range(.69f,1.37f)*(.91f+.47f*lobes);
  float width=g.range(.149f,.55f)*(.89f+.46f*growth);
  float bend=g.range(-.65f,.53f);
  float tail=width*g.range(1.69f,6.48f);
  V lead=bluff(u,max(.18f,v-tail/41.f)).p;
  V down=lead-p;
  if(len2(down)>9.41f*sq(tail))continue;
  down=mix(down,V(bend,-.24f,-tail),.32f);
  float angle=g.pick()*TAU;
  float reach=width*g.range(.63f,1.56f);
  u32 first=s.verts.size();
  const int rings=4,sides=5;
  for(int i=0;i<rings;i++){
   float along=float(i)/(rings-1);
   float rad=width*(1.14f-.97f*along)*(.71f+.43f*bell((along-.36f)/.43f));
   V offset{.18f*bend*along,-reach*(.43f+1.6f*along-.93f*sq(along)),.24f*width};
   V center=p+down*along+offset;
   V tint=stem*(1.37f-.71f*along);
   for(int n=0;n<sides;n++){
    float a=n*TAU/sides+angle+.14f*along;
    float r=rad*g.range(.66f,1.27f);
    V circum{cosf(a)*r,sinf(a)*r,.13f*r*sinf(a)};
    u32 k=s.add(center+circum,tint*g.range(.88f,1.23f),SHRUB);
    if(i){
     u32 next=n==sides-1?k+1-sides:k+1;
     s.quad(k-sides,next-sides,next,k);
    }
   }
  }
  for(int n=1;n<sides-1;n++)s.tri(first,first+n,first+n+1);
 }
}
// The canopy is made of overlapping, irregular crowns. Rounded ends face the
// light while the lower fronds taper under the overhang. Each colony has one
// pigment, so dead and living branches grow together in identifiable patches.
void crowns(Scene &s){
 const size_t limit=s.verts.size()+276000;
 Dice g{479105};
 constexpr int sides=6;
 auto grow=[&](V center,V half,V col,float bend){
  u32 k=s.verts.size();
  float phi=g.range(0,TAU);
  for(int j=0;j<3;j++){
   float h=(j-1)*.62f;
   for(int m=0;m<sides;m++){
    float d=phi+TAU*(m+.21f*j+g.range(-.15f,.15f))/sides;
    float r=(1.f-.49f*h*h)*g.range(.72f,1.34f);
    V local{r*cosf(d)+bend*h,r*sinf(d)+h*.32f,h+g.range(-.26f,.28f)};
    V tint=col*((1.01f+.11f*h)*g.range(.71f,1.19f));
    s.add(center+local*half,tint,CANOPY);
   }
  }
  u32 down=s.add(center+V(-bend,-.13f,-1.21f)*half,col*.36f,CANOPY);
  u32 up=s.add(center+V(bend,.21f,1.1f)*half,col*1.07f,CANOPY);
  for(int m=0;m<sides;m++){
   u32 a=k+m,b=k+(m+1)%sides;
   s.tri(a,down,b);
   for(int i=0;i<2;i++){
    s.quad(a,b,b+sides,a+sides);
    a+=sides;b+=sides;
   }
   s.tri(a,b,up);
  }
 };
 for(int j=0;j<2300&&s.verts.size()<limit;j++){
  float u=g.range(.091f,.53f),v=g.range(.46f,1);
  Vertex parent=bluff(u,v);
  V p=parent.p;
  if(parent.mat!=CANOPY||p.y>294||p.x>10.3f)continue;
  float zone=spot(p,-24,269,31,38)+1.38f*spot(p,-58,245,14,17)+.88f*spot(p,-92,253,21,23);
  float stress=fb(V(p.x*.19f,p.y*.064f,p.z*.12f),4);
  float chance=.74f+.34f*zone+.67f*stress;
  if(g.pick()>chance)continue;
  float age=S(17,37,p.z+stress*4.9f);
  if(p.x>-67&&p.x<-54&&p.z<29.37f+.18f*(p.x+59))continue;
  if(p.x>-98&&p.x<-87&&p.z<30.63f)continue;
  if(p.x>-41&&p.x<-24&&p.z<25.15f)continue;
  float canopy=S(.36f,.92f,zone+.23f*age+.37f*stress+g.range(-.24f,.21f));
  float orange=sat(.86f*pulse(p.x,-104,16)+pulse(p.x,-9,6)*pulse(p.z,24,7));
  V tint=mix(V(88,47,26),V(131,103,41),age);
  tint=mix(tint,V(96,116,24),canopy);
  tint=mix(tint,V(174,87,27),orange);
  tint*=g.range(.71f,1.16f)*(.93f+.41f*stress);
  float radius=g.range(.74f,2.29f);
  float reach=g.range(.61f,1.07f);
  float turn=g.range(-.46f,.46f);
  int count=int(g.range(6,14));
  for(int i=0;i<count;++i){
   float dx=g.range(-1,1),dv=g.range(-1,1);
   float sz=radius*g.range(.19f,.51f);
   float tall=sz*g.range(.91f,1.96f);
   float flare=radius*(.41f-.19f*dx*dx)*reach;
   V root=p+V(radius*(dx+dv*.14f),dv*radius*1.06f-flare,radius*dv*.71f);
   if(i==0){root=p+V(0,-.24f,.09f)*radius;sz=radius*.79f;tall=.81f*radius;}
   V scale{sz,sz*g.range(.68f,1.24f),tall};
   grow(root,scale,tint*g.range(.83f,1.17f),turn+g.range(-.19f,.23f));
  }
 }
}

// A narrow exposed root just below the bright sage.
void exposedRoot(Scene& s){
 V tones(198,151,89);
 V stroke[]={{-65.3,233.24,25.41},{-63.61,232.43,26.57},{-62.7,232.67,27.35},{-60.41,232.77,27.89},{-58.18,233.26,28.37},{-55.41,234.2,28.93},{-53.9,235.3,29.02}};
 for(int j=0;j<6;j++){
  float r=.19f+.057f*cosf(j*.74f);
  s.cylinder(stroke[j],stroke[j+1],r,.186f,8,tones,LIGHTWALL);
 }
}
// Evergreen pocket in the wet wall above the sandy western strand.
void shelteredCopse(Scene &s){
 Dice g{148943};
 for(int n=0;n<2630;++n){
  float k=g.range(3.97f,6.08f);
  Rim r=rim(promontory,k/float(promontory.size()));
  float v=g.range(.15f,.73f);
  r.top.z=backgroundSlope(r.top.x,r.top.y);
  Vertex q=West::surface(k,v,r.bottom,r.top);
  float density=West::grove(q.p);
  if(density<g.pick()*.79f+.17f)continue;
  float width=g.range(.19f,.57f)*(1+.63f*density);
  float height=g.range(.71f,1.76f)*width;
  V center=q.p+V(.049f,-.37f,-.24f)*width;
  float fresh=S(8,24,q.p.z+2.73f*fb(q.p*.3f,3));
  V leaves=mix(V(35,41,24),V(84,89,35),fresh)*g.range(.59f,1.16f);
  crown(s,center,width,width*.89f,height,leaves,g,5,WEST);
 }
 for(int i=0;i<631;i++){
  float x=g.range(-179,-134);
  float y=251+g.range(-4,9);
  V p{x,y,0};
  float pile=spot(p,-149,257,17,11);
  p.z=.127f*(p.y-West::strand(p.x))+1.13f*spot(p,-145,261,27,12);
  float radius=g.range(.14f,1.3f)*(.47f+.71f*pile);
  p.z-=radius*.29f;
  if(p.z<.37f||g.pick()>.14f+1.23f*pile)continue;
  V tint=mix(V(112,89,66),V(224,176,121),g.pick());
  crown(s,p,radius,1.13f*radius,.71f*radius,tint,g,6,WEST);
 }
}
