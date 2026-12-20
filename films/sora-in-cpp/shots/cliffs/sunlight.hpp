#pragma once
#include "geometry.hpp"
#include "chaparral.hpp"
const V sunDir=norm(V(-.93f,-.48f,.33f));
const V sunset=norm(V(.51f,-.84f,.37f));
struct Irradiance{V n;float sun,ambient;V bounced;};
void directional(const Scene& s,vector<Irradiance>& light,V axis,bool sunlight,bool local,bool raking=false){
 V r=norm(cross(axis,up)),t=norm(cross(axis,r)),center=local?V(-50,280,14):V(-153,643,24);
 float fac=local?(sunlight?10.8f:5.f):1.65f;
 int width=local?(sunlight?3744:1800):2780;
 int height=local?(sunlight?2416:1592):1610;
 Buffer sun(width,height,!sunlight);
 vector<V> map(s.verts.size());
 for(size_t k=0;k<s.verts.size();k++){
  V v=s.verts[k].p-center;
  map[k]={.5f*width+fac*dot(v,r),.5f*height+fac*dot(v,t),2400-dot(v,axis)};
 }
 if(sunlight){
  for(auto tri:s.tris)sun.raster<false>(map[tri.a],map[tri.b],map[tri.c]);
 }else{
  // Colour transported by a nearby blocker. The albedo carried on this
  // map is modulated by the direct lighting computed in the earlier pass.
  auto exitance=[&](u32 k){
   float direct=sqrtf(sat(dot(light[k].n,sunDir)))*light[k].sun;
   return s.verts[k].col*(.24f+.69f*direct);
  };
  for(auto tri:s.tris){
   const V& p=map[tri.a];
   if(p.x<-39||p.x>width+39||p.y<-39||p.y>height+39)continue;
   sun.raster<true>(p,map[tri.b],map[tri.c],exitance(tri.a),exitance(tri.b),exitance(tri.c));
  }
 }
 for(size_t k=0;k<s.verts.size();k++){
  V v=map[k];
  int x=int(v.x+.5f),y=int(v.y+.5f);
  if(x<2||y<2||x>=width-2||y>=height-2)continue;
  float nd=dot(light[k].n,axis);
  float bias=(.72f+.54f*(1-sat(nd)))/fac;
  auto test=[&](int dx,int dy){
   float gap=v.z-sun.depth[(y+dy)*width+(x+dx)];
   if(sunlight)return S(bias*2.5f,bias,gap);
   return S(bias*2.6f,bias,gap)+.24f*S(4,19,gap);
  };
  float visibility=test(0,0);
  if(sunlight){
   visibility=visibility*.5f+.125f*(test(1,0)+test(0,1)+test(-1,0)+test(0,-1));
   u32 mat=s.verts[k].mat;
   if(!raking||mat==WEST||mat==SANDSTONE||mat==PINNACLE||mat==LEE)light[k].sun=visibility;
  }else{
   light[k].ambient+=visibility*sat(.5f+.5f*nd);
   if(nd>.0f&&visibility<.99f){
    float gap=v.z-sun.depth[y*width+x];
    float local=S(.19f,.76f,gap)*S(31.4f,4.7f,gap);
    light[k].bounced+=sun.color[y*width+x]*(nd*local*(1-visibility));
   }
  }
 }
}
void expose(Scene& s,bool fast){
 vector<Irradiance> info(s.verts.size());
 for(auto t:s.tris){
  V a=s.verts[t.a].p,b=s.verts[t.b].p,c=s.verts[t.c].p;
  V n=norm(cross(b-a,c-a));
  info[t.a].n+=n;info[t.b].n+=n;info[t.c].n+=n;
 }
 for(auto& q:info){q.n=norm(q.n);q.sun=1;}
 directional(s,info,sunDir,true,false);
 directional(s,info,sunDir,true,true);
 // Warm reflected light from the exposed sky over the east opening.
 // Occlusion on the return is evaluated from its own direction.
 directional(s,info,sunset,true,true,true);
 if(!fast){
  for(int l=0;l<10;++l){
   float phi=l*TAU/10;
   V d=norm(V(sinf(phi),cosf(phi),l%2?1.76f:.33f));
   directional(s,info,d,false,true);
  }
 }
 Buffer canopy(Chaparral::W,Chaparral::H,false);
 Chaparral::project(s,canopy,false);
 for(size_t i=0;i<s.verts.size();++i){
  auto& e=s.verts[i];
  V q=e.p,b=e.col;
  V n=info[i].n;
  float nd=sat(dot(n,sunDir));
  float ao=1;
  if(!fast&&q.y>115&&q.y<414&&q.x>-174&&q.x<105)ao=.38f+.62f*S(.39f,6.1f,info[i].ambient);
  float sky=sat(.50f+.5f*n.z);
  float dir=info[i].sun*sqrtf(nd);
  V fill=V(.18f,.23f,.31f)*(.64f+.72f*sky);
  V sun=V(1.03f,.91f,.65f)*dir;
  V reflected=V(1.8f,3.8f,7.2f);
  float mist=0;
  switch(e.mat){
   case SPALL:{
    float wet=S(5.11f,2.13f,q.z+.47f*fb(q*.63f,3));
    float pale=S(13,1,q.x);
    float open=S(.14f,.81f,sky);
    float lower=S(4.87f,13.4f,q.z);
    float face=sat(.26f-.61f*n.y+.19f*n.z);
    float strength=sqrtf(info[i].sun*nd);
    V ambient=mix(V(.24f,.33f,.43f),V(.37f,.41f,.48f),open);
    ambient+=V(.14f,.076f,.039f)*face*pale;
    V key=V(1.03f,.92f,.76f)*strength;
    V all=ambient*ambient+key*key;
    fill=V(sqrtf(all.x),sqrtf(all.y),sqrtf(all.z));
    fill*=1-.43f*wet;
    sun=V(.076f,.061f,.023f)*face*lower;
    reflected=V(9,12,15)+V(13,6,2)*pale*(.69f+.31f*face);
    reflected+=V(11,5,0)*lower*S(-17,-43,q.x);
    reflected*=1-.47f*wet;
    ao=.16f+.84f*ao;
    break;
   }
   case BEDS:{
    float quartz=quartzZone(q);
    float wet=S(5.17f,1.9f,q.z+.48f*fb(q*.42f,3));
    float overhang=S(.29f,-.93f,n.z);
    float block=sat(.49f-.56f*n.y+.31f*n.z);
    float low=S(7,17,q.z);
    float west=1-quartz;
    float sunlit=sqrtf(sat(nd*info[i].sun));
    float returned=sat(.31f+.37f*n.z-.26f*n.y);
    V irradiance=V(1.04f,.93f,.743f)*sunlit;
    V diffuse=mix(V(.31f,.38f,.49f),V(.38f,.411f,.447f),west);
    V reef=mix(V(.18f,.101f,.056f),V(.13f,.14f,.19f),S(1,8,q.x));
    diffuse+=reef*block;
    diffuse*=.73f+.43f*sky;
    diffuse*=1-.34f*wet-.13f*overhang;
    V all=diffuse*diffuse+irradiance*irradiance;
    fill={sqrtf(all.x),sqrtf(all.y),sqrtf(all.z)};
    sun=V(.13f,.084f,.031f)*returned*low;
    ao=mix(ao,.18f+.82f*ao,west);
    reflected+=V(14,11,6)*block*(1-.41f*wet);
    reflected+=V(16,9,3)*quartz*sat(.94f-.51f*wet-.74f*overhang);
    float face=S(22,13,q.x)*S(29,18,q.z);
    float glint=sat(.41f+.37f*n.z-.3f*n.y-.18f*n.x);
    fill+=V(.29f,.21f,.12f)*quartz*face*glint;
    fill+=V(.31f,.19f,.04f)*quartz*S(9,3,q.z)*(1-.77f*wet);
    fill+=V(.067f,.061f,.047f)*west*(1-.68f*wet);
    fill+=V(.09f,.081f,.049f)*west*S(17,26,q.z);
    reflected+=V(9,4,2)*west*(1-wet);
    float glaze=gate(q.x,-5,10,8)*gate(q.z,15,24,5);
    fill+=V(.09f,.066f,.041f)*glaze*glint;
    reflected+=V(11,9,8)*glaze;
    float warm=gate(q.x,-101,-55,24)*gate(q.z,5,15,3);
    fill+=V(.043f,.016f,.004f)*warm;
    break;
   }
   case CANOPY:{
    fill=V(.28f,.27f,.29f)*(.64f+.51f*sky);
    sun=V(1.16f,1.05f,.87f)*dir;
    reflected=V(7,4,2);
    break;
   }
   case COPSE:{
    float orientation=sat(.31f+.51f*n.z-.41f*n.y-.26f*n.x);
    fill=V(.31f,.31f,.29f)*(.57f+.64f*sky);
    sun=V(.79f,.66f,.53f)*dir;
    reflected=V(6,3,1)+V(12,9,4)*orientation;
    break;
   }
   case CLIFF:{
    float west=gate(q.x,-123,-17,15)*S(281,254,q.y);
    float quartz=quartzZone(q);
    float seaLight=sat(.57f-.45f*n.y+.21f*n.z);
    fill*=mix(.72f,1.19f,S(-1,16,q.z));
    fill+=V(.13f,.088f,.042f)*(west*seaLight);
    sun*=mix(.95f,1.07f,S(.64f,5,q.z));
    sun+=V(.21f,.15f,.073f)*sat(n.z+.61f)*S(9,24,q.z);
    float strip=q.x-.66f*q.z+6.86f;
    float light=S(-13,-3,strip)*S(11,1,strip);
    sun*=1-quartz*(.66f-.83f*light);
    fill*=1-quartz*.08f;
    reflected+=V(18,12,4)*(west*seaLight);
    break;
   }
   case SANDSTONE:{
    float slope=sat(dot(n,sunset));
    float seen=info[i].sun;
    float margin=q.x+.14f*(q.z-22)+.071f*(q.y-311);
    float opening=S(17,31,margin+1.63f*fb(q*.18f,3));
    float apex=S(19.4f,29.8f,q.z+.81f*fb(q*.31f,3));
    float bright=sat(.23f*apex+.91f*opening);
    float west=1-S(8,24,q.x);
    float lee=1-S(4,19,q.z+.14f*(q.x-31));
    float light=bright*sqrtf(slope*seen);
    fill=V(.29f,.32f,.38f)*(.71f+.49f*sky)*(.87f+.29f*opening);
    fill*=1-.69f*west-.24f*lee;
    sun=V(1.03f,.93f,.71f)*light;
    sun+=V(.41f,.31f,.17f)*apex*(1-.56f*west);
    sun+=V(.29f,.22f,.14f)*bright*(1-lee*.81f);
    reflected+=V(15,12,4)*bright;
    float face=S(.19f,.84f,apex-.21f*west);
    fill+=V(.16f,.13f,.083f)*face;
    float salt=S(26,41,q.x)*pulse(q.z,16,9);
    fill+=V(.32f,.24f,.13f)*salt;
    sun*=1-.37f*apex*S(39,29,q.x);
    float shoulder=gate(q.x,17,31,7)*gate(q.z,16,29,6);
    fill+=V(.17f,.14f,.059f)*shoulder*(1-.38f*west);
    sun*=1-.21f*apex;
    break;
   }
   case PINNACLE:case LEE:{
    bool leeward=e.mat==LEE;
    float slope=sat(dot(n,sunset));
    float direct=sqrtf(slope*info[i].sun);
    float warm=S(.69f,7.47f,q.z);
    float side=S(-.24f,.49f,n.x);
    fill=V(.39f,.36f,.37f)*(.68f+.44f*sky)*(.73f+.31f*warm);
    sun=V(.93f,.81f,.61f)*direct*(.61f+.39f*warm);
    sun+=V(.31f,.27f,.13f)*warm*sat(.37f+.45f*sky+.23f*side);
    reflected=V(23,14,7)*warm;
    fill+=V(.16f,.14f,.11f)*S(1,6,q.z);
    if(leeward){fill=V(.42f,.47f,.53f);sun*=.37f;reflected=V(2,3,4);}
    break;
   }
   case GRANITE:
    fill=V(.22f,.26f,.32f);
    sun=V(1.26f,1.08f,.88f)*sqrtf(sat(dot(n,norm(V(.84f,-.5f,.39f)))))*S(19,48,q.x);
    break;
   case SHRUB:case HILLS:
    fill*=.93f;
    sun*=1.19f;
    reflected=V(0,1,1);
    break;
   case MOOR:
    fill=V(.57f,.51f,.46f);
    sun=V(.63f,.61f,.47f)*dir;
    break;
   case TALUS:
    fill=V(.54f,.51f,.47f);
    sun=V(.74f,.73f,.59f)*dir;break;
   case INLET:
    fill=V(.41f,.39f,.39f);
    sun=V(.61f,.53f,.36f)*dir;break;
   case PACIFIC:case CAPE:
    fill=V(.51f,.47f,.41f);
    sun=V(.76f,.73f,.59f)*dir;break;
   case DRYGRASS:
    fill=V(.46f,.41f,.35f)*(.71f+.42f*sky);
    sun=V(.86f,.84f,.73f)*(.13f+.87f*sqrtf(sat(dot(n,norm(V(.36f,-.84f,.49f))))));
    if(q.y>842)sun*=.53f;
    break;
   case GULLY:case FOREST:case REDHILL:
    fill=V(.29f,.27f,.31f)*(.71f+.53f*sky);
    sun=V(.97f,.79f,.53f)*dir;
    if(e.mat==REDHILL)sun+=V(.11f,.06f,.031f);
    break;
   case TRACK:fill=V(.93f,.91f,.87f);sun*=.24f;break;
   case WEST:{
    float direct=sqrtf(sat(dot(n,sunset)*info[i].sun));
    float open=West::amber(q),dark=West::split(q);
    float gorge=West::grove(q);
    float overhang=sat(.54f+.64f*n.z-.31f*n.y);
    float shelter=gate(q.x,-178,-149,7)*S(37,23,q.z);
    float pale=S(-177,-188,q.x)*S(26,9,q.z);
    fill=V(.38f,.39f,.41f)*(.67f+.31f*sky+.29f*overhang);
    fill+=V(.18f,.21f,.21f)*pale;
    fill*=1-.24f*shelter-.24f*dark;
    sun=V(1.01f,.91f,.63f)*direct*open;
    sun+=V(.32f,.22f,.10f)*open*overhang;
    sun+=V(.21f,.19f,.13f)*pale*(1-shelter);
    sun*=1-.79f*gorge;
    float exposed=S(-159,-126,q.x)*S(20,34,q.z);
    fill+=V(.13f,.11f,.053f)*exposed*(1-gorge);
    fill*=1-.46f*gorge;
    sun*=1-.41f*S(-185,-196,q.x);
    reflected=V(9,6,2)*open+V(2,3,6)*(1-open);
    float cave=gate(q.x,-180,-157,8)*S(1,15,q.z);
    reflected+=V(18,15,12)*cave*sky;
    float low=gate(q.x,-163,-136,13)*S(6,1,q.z);
    fill+=V(.49f,.36f,.19f)*low;
    reflected+=V(31,24,13)*low;
    ao=.39f+.61f*ao;
    break;
   }
   case PASTURE:
    fill=V(.12f,.15f,.19f);
    sun=V(1.17f,.95f,.68f)*sqrtf(sat(dot(n,norm(V(.65f,-.3f,.38f)))))*S(.04f,.91f,.41f+.7f*N(q.x*.095f,q.y*.091f));
    break;
   case DARKROCK:case SLATE:case FORESHOAL:case FOREWET:
    fill*=.52f;sun*=.64f;reflected=V(0,0,1.8f);break;
   case SAND:
    fill=V(.70f,.72f,.75f);
    sun=V(.33f,.32f,.31f)*dir;break;
   case FARROCK:fill*=1.23f;sun*=1.16f;break;
   case BRIGHTROCK:fill*=.86f;sun*=.96f;sun+=V(.59f,.43f,.24f)*S(2,12,q.z);break;
   case APRON:fill=V(.78f,.79f,.87f);sun*=.1f;ao=.71f+.29f*ao;break;
   case RAILING:fill=V(.93f,.87f,.67f);sun*=.27f;ao=1;break;
   case LANTERN:{
    float back=S(-.07f,.67f,n.x);
    fill=mix(V(1.07f,1.08f,1.12f),V(.84f,.92f,1.03f),back);
    sun*=.39f;ao=1;
    break;
   }
   case LANE:fill=V(.53f,.55f,.61f);sun*=.35f;break;
   case LIGHTWALL:fill=V(1.03f,1.06f,1.08f);sun*=.48f;ao=1;break;
   case WINDOW:fill=V(.79f,.77f,.65f);ao=1;break;
   case TILE:fill=V(.42f,.36f,.28f);break;
   case EMISSIVE:fill=white;sun=reflected=V(0);ao=1;break;
   default:break;
  }
  V c=b*(fill+sun)*ao+reflected;
  if(!fast&&q.z>-.5f&&q.y>164&&q.y<380&&q.x>-161&&q.x<96){
   V shade=info[i].bounced*V(.00049f,.00047f,.00042f);
   c+=b*shade*(1-.53f*dir);
  }
  if(Chaparral::near(q)&&Chaparral::covered(e.mat)){
   float visible=Chaparral::visible(canopy,q,n);
   float sunlight=S(.09f,.93f,dir+.19f*n.z);
   float under=S(.89f,.31f,visible);
   float skyRim=visible*(1-under)*sunlight;
   c*=.99f-.54f*under;
   c+=V(18,16,7)*skyRim;
   c+=V(6,4,4)*visible*(1-sunlight);
  }
  mist=.032f*S(250,770,q.y)+.49f*S(834,1450,q.y);
  float pacific=S(17,175,q.x)*S(771,1098,q.y);
  mist+=.23f*pacific;
  if(e.mat==FARROCK||e.mat==DARKROCK){
   float back=S(543,849,q.y)*S(111,291,q.x);
   c+=V(33,21,12)*back;
   c+=V(33,28,21)*S(831,1178,q.y);
   mist+=.17f*back;
  }
  mist=sat(mist);
  e.col=mix(c,V(236,225,209),mist);
 }
}
