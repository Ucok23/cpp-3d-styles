#pragma once
#include "blocking.hpp"
namespace wake {

// The captain's mark, carved analytically into sailcloth in its own UV frame.
struct Captain {
 static constexpr int dims=384;
 uint8_t dye[dims*dims];
 static float dist(float x,float y,float a,float b,float c,float d){
  float u=clamp(((x-a)*(c-a)+(y-b)*(d-b))/(sq(c-a)+sq(d-b)+1e-9f));
  return sqrt(sq(x-mix(a,c,u))+sq(y-mix(b,d,u)));
 }
 // Enamel, scuffed through to the dark canvas along the mouth and brow.
 struct Point{float x,y;};
 static float ink(float x,float y){
  auto oval=[](float a,float b,float w,float h){return sq(a/w)+sq(b/h)<1;};
  auto line=[&](float a,float b,float c,float d,float r){return dist(x,y,a,b,c,d)<r;};
  auto stroke=[&](float r,std::initializer_list<Point> p){
   Point a=*p.begin();
   for(auto it=p.begin()+1;it!=p.end();++it){
    if(line(a.x,a.y,it->x,it->y,r))return true;
    a=*it;
   }
   return false;
  };
  // A dark sailor's cap, a split plume and the two fine tails of its knot.
  if(y<-.15f){
   if(stroke(.021f,{{-.40f,-.21f},{-.43f,-.46f},{-.29f,-.61f},{-.11f,-.68f},{.09f,-.68f},{.24f,-.62f},{.39f,-.51f}}))return .95f;
   if(stroke(.019f,{{-.37f,-.27f},{-.35f,-.41f},{-.25f,-.51f},{-.12f,-.53f}}))return .91f;
   if(stroke(.025f,{{.38f,-.21f},{.36f,-.36f},{.28f,-.52f},{.38f,-.44f},{.48f,-.46f}}))return .88f;
   if(stroke(.038f,{{.38f,-.43f},{.51f,-.47f},{.56f,-.55f},{.59f,-.66f}}))return 1.f;
   if(line(.38f,-.55f,.30f,-.69f,.022f)||line(.50f,-.55f,.58f,-.71f,.021f)||
      line(-.39f,-.35f,-.53f,-.46f,.025f)||line(-.52f,-.44f,-.54f,-.54f,.018f))return .9f;
  }
  if(y>-.14f){
   // Frayed ends and a pale border around the falling black braid.
   if(stroke(.022f,{{-.28f,-.05f},{-.32f,.03f},{-.28f,.14f},{-.32f,.29f},{-.46f,.38f},{-.57f,.42f},{-.64f,.56f},{-.59f,.68f}}))return .85f;
   if(stroke(.022f,{{-.19f,.08f},{-.19f,.19f},{-.13f,.29f},{-.035f,.34f},{.10f,.37f},{.24f,.33f},{.28f,.28f}}))return .79f;
   if(line(-.20f,.34f,.02f,.35f,.017f)||line(-.27f,.12f,-.29f,.20f,.037f))return .81f;
   if(line(-.02f,.44f,-.38f,.65f,.054f)||line(-.37f,.65f,-.49f,.68f,.043f)||
      line(-.64f,.56f,-.67f,.68f,.047f)||line(-.56f,.68f,-.62f,.75f,.054f)||
      line(-.66f,.77f,-.71f,.85f,.041f))return .92f;
   bool bone=stroke(.058f,{{.082f,.427f},{.19f,.49f},{.45f,.56f},{.58f,.65f}})
    ||line(.30f,.47f,.47f,.51f,.067f)||line(.39f,.46f,.49f,.51f,.057f)
    ||line(.52f,.51f,.59f,.70f,.044f)||line(.52f,.57f,.72f,.53f,.038f)
    ||oval(x-.50f,y-.61f,.13f,.074f);
   if(bone){
    if(line(.20f,.469f,.38f,.516f,.012f)||line(.49f,.56f,.55f,.64f,.016f))return .33f;
    return .94f;
   }
   if(stroke(.017f,{{.56f,.59f},{.67f,.69f},{.68f,.78f},{.65f,.92f}}))return .91f;
  }
  // The exposed cheek and broken jaw turn slightly towards starboard.
  float bend=x-.101f*y-.032f;
  float a=fabs(bend);
  bool crown=oval(bend,y+.18f,.333f,.26f);
  bool cheek=oval(bend,y+.017f,.319f,.111f);
  bool jaw=oval(bend-.031f,y-.17f,.191f,.159f);
  if(!crown&&!cheek&&!jaw)return 0;
  if(fabs(y+.218f+.49f*a-2.57f*sq(a))<.012f)return .58f;
  float socket=y+.079f-.17f*a;
  if(oval(a-.129f,socket,.11f,.076f)||line(-.143f,-.098f,.176f,-.105f,.015f))return .025f;
  if(y>-.004f&&y<.108f&&(.04f+.33f*y)>a)return .05f;
  float lip=y-.148f+1.43f*sq(bend-.026f);
  if(lip>-.014f&&lip<.012f&&a<.164f)return .08f;
  if(lip>.076f&&lip<.139f&&a<.136f)return .14f;
  if(lip>.014f&&lip<.105f&&fract(bend*18+.43f)<.32f)return .43f;
  return y<-.17f?.90f:1;
 }
 Captain(){
  for(int y=0;y<dims;y++)for(int x=0;x<dims;x++)
   dye[y*dims+x]=uint8_t(255*ink(x*2.f/dims-1,y*2.f/dims-1));
 }
 float operator()(float x,float y)const{
  x=(x+1)*.5f*dims; y=(y+1)*.5f*dims;
  if(x<0||y<0||x>=dims-1||y>=dims-1)return 0;
  int u=int(x),v=int(y);auto p=&dye[v*dims+u];
  return mix(mix(float(p[0]),float(p[1]),x-u),mix(float(p[dims]),float(p[dims+1]),x-u),y-v)/255.f;
 }
};
inline Captain captain;

enum Kind:unsigned char {
 oak,brass,iron,cord,rope,rail,anchor,
 planking,gunwale,decking,cabin, // wood UVs are given in world units
 pirate,standard,flax,jib,ensign,bunting,tarnished,mahogany,filigree,warmGlass, // sails and flags have normalised UVs
};
struct Paint {
 Kind type;
 float gain=1,aux=0;
 constexpr Paint(Kind k=oak,float l=1,float a=0):type(k),gain(l),aux(a){}
};
struct Vertex{
 V p,n;float u=0,v=0;
 Vertex()=default;
 Vertex(V point,V normal,float x=0,float y=0):p(point),n(normal),u(x),v(y){}
};
// The camera, reflected rays and the light integral all see the same
// indexed mesh. A grid vertex is transformed once per view even where it
// belongs to eight different triangles.
struct Panel {
 uint32_t a,b,c,d;
 Paint mat;
};
struct Face {
 const Vertex &a,&b,&c;
 const Paint& mat;
};
struct HullMesh {
 vector<Vertex> vertices;
 vector<Panel> panels;
 explicit HullMesh(bool silver=false){
  vertices.reserve(silver?76000:138000);
  panels.reserve(silver?67000:106000);
 }
 uint32_t add(const Vertex& v){
  uint32_t id=uint32_t(vertices.size());vertices.push_back(v);return id;
 }
 void quad(uint32_t a,uint32_t b,uint32_t c,uint32_t d,Paint m){
  panels.push_back({a,b,c,d,m});
 }
 void quad(Vertex a,Vertex b,Vertex c,Vertex d,Paint m){
  uint32_t first=add(a);add(b);add(c);add(d);
  quad(first,first+1,first+2,first+3,m);
 }
 int count()const{return int(panels.size()*2);}
 Face face(uint32_t i)const {
  auto& q=panels[i/2];
  if(i%2)return {vertices[q.c],vertices[q.d],vertices[q.a],q.mat};
  return {vertices[q.a],vertices[q.b],vertices[q.c],q.mat};
 }
};

// Broad photographic sky and two soft cards. The cards carry over from
// varnished wood to the wet metalwork and the liquid.
inline const V key=unit({-.76f,1.22f,-.665f});
inline const V halfKey=unit(key+eye);
inline const V halfRim=unit(V(.8f,.4f,-.82f)+eye);
inline float highPower(float an){return eighth(eighth(max(0.f,an)));}
#include "blackFinish.hpp"
inline V paint(V n,float u,float v,Paint m,float visibility,float t,bool second){
 n=unit(n);if(dot(n,eye)<0)n=-n;
 float lambert=max(0.f,dot(n,key)),facing=dot(n,eye);
 float edge=fourth(1-facing);
 float sky=clamp(n.y*.62f+.38f);
 float light=(.27f*sky+.06f+.78f*lambert*visibility);
 float spec=highPower(dot(n,halfKey))*visibility+.48f*highPower(dot(n,halfRim));
 V ray=reflected(n);
 float strip=step(.15f,.49f,ray.y)*step(.79f,.49f,ray.y)*step(.55f,-.42f,ray.x);
 float line=step(.52f,.85f,-ray.x)*step(-.19f,.12f,ray.y);
 float glancing=step(.25f,.80f,ray.y)*step(-.18f,-.62f,ray.z);
 float gleam=spec*1.43f+edge*(.51f+.82f*sky)+.44f*strip+.24f*line+.28f*glancing;
 // A stripbox seen in the varnish, strongest across the shadowed ports.
 float varnish=.41f*strip+.49f*line+.32f*eighth(max(0.f,dot(n,halfRim)));
 V c;
 switch(m.type) {
  case warmGlass:{
   // The opened oilcloth over each pane throws a moving shadow onto
   // a warm, burnished lining. The glint belongs to the window glass.
   float frame=step(3.68f,5.38f,t)*step(7.97f,7.16f,t);
   float refract=step(-.14f,.76f,dot(eye,n))*(.49f+.51f*sky);
   float pane=m.aux;
   float flicker=.76f+.23f*sin(5.28f*t-1.39f*pane)+.11f*sin(8.43f*t+1.04f*pane);
   float beam=step(-.91f,.69f,sin(2.81f*t+.87f*pane-.53f)+.22f);
   float glow=frame*flicker*(.31f+.64f*beam)*(.59f+.86f*refract);
   c=V(11,7,5)+V(111,64,36)*glow+V(127,127,103)*(refract*gleam+.18f*strip);
   break;
  }
  case mahogany:{
   // Curved planks sawn from different cuts of rosewood. The bevels and
   // varnished lip follow the sheer instead of the silhouette of the ship.
   float w=v+.082f*noise(.035f*u,.61f*v);
   float joint=fract(w/4.46f),plank=floorf(w/4.46f);
   float growth=.53f+.28f*noise(u*.061f,plank+.17f)+.19f*noise(u*.041f,v*.072f);
   float grain=.5f*noise(.09f*u,2.24f*w)+.43f*noise(.136f*u,6.3f*w)+.17f*noise(.93f*u,1.21f*w);
   float bevel=step(.106f,.28f,joint)*step(.93f,.61f,joint);
   float seam=step(.031f,.141f,joint)*step(.984f,.881f,joint);
   float groove=step(.70f,.86f,joint)*step(.99f,.87f,joint);
   float dry=step(-19,-4,v);
   float stain=clamp(.33f+.59f*growth+.28f*grain);
   float gloss=step(.26f,.98f,stain+.32f*bevel+.09f*noise(1.17f*u,.87f*v));
   float edge=step(.23f,.92f,-n.x)+.49f*step(.88f,.09f,n.z)*sky;
   float shutter=step(.37f,.99f,visibility);
   float strength=(.15f+.49f*light+.23f*shutter)*(.36f+.36f*dry+.19f*bevel);
   V wood=mix(V(40,14,9),V(137,65,31),stain);
   c=wood*(strength*(.41f+.59f*seam));
   c+=V(61,52,50)*(.49f*gleam+.24f*edge+.29f*groove)*gloss;
   c+=V(27,26,31)*gloss*dry*(.32f+.32f*bevel)*seam;
   c+=V(145,136,137)*(.36f*line+.16f*glancing)*step(.45f,.91f,stain);
   float shade=step(3.25f,4.16f,t)*step(7.75f,6.8f,t);
   float broad=step(6.35f,8.28f,t)*step(13.75f,11.16f,t);
   float slat=step(.07f,.74f,growth+.31f*grain+.21f*bevel)*step(.46f,.91f,gloss);
   float deckGlow=step(.0f,.4f,cosf(.11f*u+.32f))*.63f+.21f;
   c+=V(39,24,19)*(slat*deckGlow*dry)*(.64f+.47f*shutter);
   c*=.89f-.46f*shade-.39f*step(11.3f,13.4f,t)-.25f*step(2.35f,.92f,t)-.12f*broad;
   c+=V(71,47,34)*broad*step(-17,5,v)*step(.54f,.14f,n.y)*step(-.17f,-.73f,n.x)*slat;
   break;
  }
  case filigree:{
   float glow=step(.41f,.93f,sky);
   float weather=.79f+.21f*noise(12*u,.31f*v)+.18f*noise(23*u,1.86f*v);
   c=(V(113,87,62)*(.068f+.65f*light)+V(211,210,202)*(.51f*spec+.53f*gleam+.28f*glow))*weather;
   c*=1.27f-.59f*step(2.82f,4.15f,t)*step(7.81f,6.68f,t);
   break;
  }
  case oak:c=V(58,37,29)*light+V(166,161,152)*gleam;break;
  case brass:c=V(137,107,75)*light+V(226,221,208)*gleam;break;
  case iron:c=V(43,43,45)*light+V(157,155,159)*gleam;break;
  case cord:c=V(38,27,24)*(.17f+light)+V(88,85,81)*gleam;break;
  case rope:c=V(84,62,44)*(.16f+light)+V(166,151,129)*gleam;break;
  case rail:c=V(44,35,29)*light+V(217,218,225)*(gleam+.28f*varnish);break;
  case anchor:{
   float pitting=.73f+.35f*noise(24*u,29*v)+.16f*noise(72*u,69*v);
   float panel=step(.13f,.59f,n.y+.14f*noise(u*10,v*15))*step(.78f,-.02f,n.x);
   c=V(79,45,35)*(.15f+.67f*light)+V(241,230,210)*(gleam+.65f*panel)*pitting;
   break;
  }
  case planking:
  case gunwale:
  case cabin:{
   float w=v+.15f*noise(.06f*u,.53f*v);
   float joint=fract(w/5.12f);
   float seam=step(.0f,.058f,joint)*step(1,.94f,joint);
   float hi=step(.83f,.96f,joint)*seam;
   float plank=uniform(6081+int(floorf(w/5.12f)));
   float grain=1+.29f*noise(.19f*u,2.7f*w)+.08f*noise(.47f*u,6.f*w)+.27f*(plank-.5f);
   float h=m.type==cabin?1.14f:m.type==gunwale?.75f:.93f;
   float wet=step(-11,-30,v);
   float aged=.67f+.35f*noise(u*.143f,w*.69f)+.24f*noise(u*.73f,w*2.f);
   float golden=step(-32,-3,v)*step(0,.67f,-n.x+.06f);
   c=(second?V(180,85,35):V(72,39,40))*(h*grain*(light+.13f*golden)*(.35f+.65f*seam));
   c+=V(77,73,69)*(aged*(.43f*golden+.41f*varnish));
   c+=V(77,93,138)*(.19f*wet*varnish);
   c+=V(112,113,122)*((.53f*hi+.03f)*light+.47f*gleam+.16f*wet*spec)*grain;
   c+=V(6,9,15)*(1-light)*(.6f+plank*.4f);
   c*=(1-.62f*wet)*(.45f+.21f*sky+.16f*light+.08f*grain);
   c+=V(58,47,43)*(.08f+hi)*(.16f+varnish)*grain;
   if(m.type==gunwale)c+=V(92,87,77)*varnish;
   float strip=step(-.23f,.45f,-n.x)*step(-.52f,.28f,n.y)*step(.85f,.45f,n.y);
   float soft=(.36f+.57f*grain+.16f*noise(u*.04f,w*.13f))*step(-36,-7,v);
   c+=(second?V(31,16,13):V(7,6,8))*strip*soft;
   if(m.type!=gunwale){
    float bevel=step(.12f,.37f,joint)*step(.89f,.51f,joint);
    float gap=step(.99f,.14f,joint);
    c*=.58f+.47f*bevel+.12f*gap;
    c*=.85f+.29f*aged;
    c+=V(16,14,13)*bevel*step(.6f,.15f,n.y)*step(-.06f,.72f,-n.x)*clamp(.5f+.42f*noise(.053f*u,.113f*w)+.24f*noise(.31f*u,.16f*w));
    c*=.48f+.41f*strip+.11f*step(6,-30,u);
    c*=1-.79f*step(37,80,u)*(second?.23f:1.f);
   }
   break;
  }
  case decking:{
   float j=fract((u+.055f*noise(.5f*u,.03f*v))/8.9f);
   float seam=step(.0f,.065f,j)*step(1,.92f,j);
   float variation=noise(floorf(u/6),.021f*v)*.18f+noise(u*.14f,v*2.f)*.08f;
   float pool=step(17,43,u)*step(108,82,u);
   float patina=clamp(.49f+.42f*noise(.061f*u,.15f*v)+.3f*noise(.09f*u,.45f*v));
   c=V(112,124,132)*(.91f+variation)*light*(.07f+.93f*seam)+V(177,184,196)*(gleam+.21f*varnish);
   c*=.2f+.34f*pool+.19f*patina+.28f*visibility;
   c+=V(114,129,145)*(eighth(max(0.f,n.y))*(.10f*pool+.04f*patina)*seam);
   c*=second?.29f:.74f;
   if(!second){
    float caustic=step(.0f,.75f,1-sq((v+5)/41)-sq((u-55)/45));
    float wet=caustic*(.49f+.2f*patina+.26f*pool)*seam;
    c=c*(.44f+.31f*pool+.34f*visibility)+V(78,89,93)*wet;
    c*=.87f+.15f*step(.05f,.32f,j)+.032f*noise(u*.65f,v*.063f);
    c*=.59f+.41f*pool;
   }
   break;
  }
  case pirate:
  case standard:
  case flax:
  case tarnished:
  case jib:{
   float panel=(u+.006f*sinf(8*v+u*11))*(m.type==jib?9:13);
   float f=fract(panel);
   float stripe=step(.0f,.069f,f)*step(1,.89f,f);
   float linen=.985f+.062f*noise(37*u,21*v)+.027f*noise(184*u,152*v)+.089f*noise(16*u,1.1f*v);
   float hemming=step(.0f,.014f,u)*step(1,.987f,u)*step(.0f,.02f,v)*step(1,.98f,v);
   float thread=1+.053f*noise(u*213.f,v*19.f)+.062f*noise(u*92.f,v*63.f);
   linen*= (.71f+.29f*stripe)*(.55f+.45f*hemming)*thread;
   float rolled=step(.03f,.29f,u)*step(1,.53f,u);
   float crease=step(.018f,.12f,v)*step(.86f,.49f,v);
   float halo=.27f*step(.85f,1.f,u)+.38f*step(.13f,.0f,u);
   float cylindrical=clamp(.76f*rolled+.61f*crease-.39f*sq(v-.47f)
      -.46f*step(.73f,1,v)+.23f*(.5f-u)-.17f);
   float grazing=step(.36f,.92f,fabs(n.y));
   float glaze=.8f*eighth(max(0.f,dot(n,halfKey)))+.2f*gleam;
   float a=.8f*lambert+.45f*sky;
   float b=step(0,.38f,v)*step(1,.72f,v);
   float form=(.36f+.64f*visibility);
   float sun=(.2f+.8f*form)*(.12f+.6f*a+.2f*glaze+.06f*b+.12f*(1-facing));
   V tar=V(4,8,11)+V(23,29,33)*(sun*linen+.14f*spec+.09f*edge+.35f*cylindrical+.16f*halo);
   tar*=.26f+.74f*b;
   tar+=V(22,29,34)*(.21f*glaze+.39f*varnish+.12f*crease);
   tar*=linen;
   float ribbon=step(.07f,.37f,v)*step(.97f,.51f,v);
   float raised=step(.10f,.48f,f)*step(.96f,.72f,f);
   float seamShade=step(.10f,.54f,abs(f-.16f));
   float knot=noise(u*37,v*9)+.39f*noise(u*89,v*26);
   float floss=.56f*noise(u*18,v*1.8f)+.21f*knot;
   float worn=(.56f+.37f*raised+.19f*floss-.04f*seamShade)*linen;
   // The pronounced sheen follows the loaded warp direction. Near the foot
   // its lobes turn away from the large soft card over the coffee table.
   float bowCard=step(.1f,.51f,v+.043f*floss)*step(.93f,.55f,v)*(.26f+.76f*rolled);
   float shadeYard=step(.036f,.22f,v+.03f*floss)*step(.99f,.79f,v);
   float weather=clamp(.42f+.39f*noise(5.2f*u,4.3f*v)+.1f*floss);
   tar*=.52f+.24f*shadeYard;
   tar+=V(28,32,33)*worn*(.09f+.93f*bowCard+.62f*ribbon*glaze)*(.17f+weather);
   tar+=V(12,20,24)*(worn*step(.87f,.67f,u)*.17f);
   tar*=.35f+.65f*shadeYard;
   tar+=V(21,26,30)*(.38f*linen)*step(.15f,.38f,v)*step(.73f,.40f,v)*step(.58f,.27f,u);
   tar+=V(82,86,86)*(.07f*glancing+.06f*edge)*shadeYard;
   float pile=step(.09f,.62f,f)*step(.91f,.35f,f);
   float warp=noise(31*u+v*.72f,3*v)+.55f*noise(117*u,11*v)+.27f*noise(239*u,7*v);
   float seamLight=step(.08f,.18f,f)*step(.39f,.22f,f);
   float dust=.52f*noise(u*33,v*64)+.41f*noise(u*193,v*92)+.29f*noise(u*107,v*157);
   tar*=V(.84f,.75f,.71f)*(.91f+.17f*pile+.087f*warp+.12f*dust);
   tar+=V(19,21,20)*shadeYard*(.32f*weather+.26f*seamLight+.12f*warp+.11f*dust)*linen;
   bool fore=m.aux>1.1f&&m.aux<1.3f;
   float returnTrip=step(10.94f,12.67f,t);
   float swing=step(5.47f,9.12f,t)*step(12.77f,10.43f,t);
   bool hat=m.aux>1.51f&&m.aux<1.7f;
   bool rear=m.aux>.29f&&m.aux<.66f;
   bool mizzen=m.aux>.66f&&m.aux<.99f;
   float logo=.36f+.156f*swing;
   if(fore)logo=.356f-.048f*swing-.047f*returnTrip-.044f*bell((t-4.5f)/.83f)
       -.081f*bell((t-11.32f)/.67f)+.051f*bell((t-14.93f)/.61f)
       -.038f*bell((t-3.99f)/.39f)+.036f*bell((t-4.85f)/.41f);
   if(hat)logo=.341f+.185f*swing;
   if(rear)logo=.41f-.072f*swing;
   if(mizzen)logo=.53f;
   float skew=mizzen?.32f:rear?.096f:fore?.29f+.18f*returnTrip:-.11f;
   float dx=(u-logo)*(fore?4.47f:rear?4.89f:hat?4.48f:4.56f)+skew*(v-.388f);
   if(fore)dx*=1+.18f*step(8.3f,10.4f,t)*step(11.9f,11,t);
   float dy=(v-(rear?.352f:.36f))*(fore?3.15f:3.39f);
   if(fore)dy+=.091f+returnTrip*.164f;
    if(fore)dx*=.93f;
   // Interlaced bone and braid are pulled askew by each canvas' warp.
   float slack=step(1.81f,3.08f,t)*step(8.87f,7.11f,t);
   float bite=fore?.048f:rear?.11f:mizzen?-.21f:.14f;
   dx-=bite*dy+.073f*step(.02f,.86f,dy);
   dx*=fore?.97f:rear?1.06f:1.05f;
   dy*=1-.078f*slack;
   if(fore){
     dy+=.072f+.041f*returnTrip-.091f*bell((t-6.9f)/.61f);
     float tack=step(8.71f,9.54f,t)*step(11.22f,10.41f,t);
     float tilt=step(10.39f,11.91f,t)*step(13.33f,12.74f,t);
     dx*=1-.21f*tack-.18f*tilt;
     dx-=.086f*tack+.17f*tilt;
     dy+=.11f*tilt*dx;
    }
    if(rear)dx+=.18f*step(2.3f,3.44f,t)*step(7,5.41f,t);
   if(mizzen){dx-=.12f*dy;dy+=.17f*dx;}
   if(mizzen)dy-=.18f*dx;
   if(hat)dy-=.062f;
   float mark=(m.type==pirate||m.type==tarnished)?captain(dx,dy):0;
   float emulsion=clamp(.77f+.43f*sun+.094f*floss+.081f*knot);
   float lap=step(.18f,.32f,v)*step(.69f,.54f,v);
   float under=step(.31f,.15f,v)*step(.04f,.15f,v);
   tar*=.96f-.52f*under+.09f*lap;
   tar+=V(29,30,29)*(.42f*weather+.44f*step(.46f,.2f,u))*(.39f+.61f*sky)*lap*worn;
   // The shadow of a rotating yard crosses the luff. The warp catches
   // flecks of diffuse white through the rubbed black dressing.
   float batten=v+.041f*noise(8.3f*u,4.7f*v)+.026f*warp-.023f*sinf(4*t+7*u);
   float penumbra=step(.013f,.26f,batten);
   float texture=.32f*noise(68*u,.88f*v)+.046f*noise(15*u,9*v)+.071f*dust;
   tar*=.71f+.29f*penumbra+.36f*texture;
   tar+=V(31,29,24)*weather*(.19f+.81f*penumbra)*(.28f+.54f*texture)*step(.04f,.38f,v)*step(.93f,.57f,v);
   tar+=V(24,21,17)*ribbon*step(.03f,.53f,weather)*(.46f*thread-.63f*raised+.15f*floss);
    tar=mix(tar,V(171,175,173)*emulsion*(.66f+.32f*linen+.18f*texture),mark*.984f);
   float hullShadow=step(.22f,.71f,visibility);
   float billow=(.19f*sun+.46f*cylindrical+.07f*halo+.16f*glaze+.12f*step(.5f,1,grazing));
   V raw=V(224,237,241)*billow*linen*(.84f+.16f*hullShadow)+V(5,7,10);
   raw+=V(82,90,100)*(.24f*step(.6f,.0f,v)*crease*rolled+.17f*halo);
   raw*=.61f+.26f*raised+.19f*floss+.26f*weather;
   raw*=.31f+.69f*shadeYard;
   raw*=.56f+.46f*step(.98f,.53f,v)+.096f*noise(11.f*u,8.f*v);
   raw+=V(137,142,146)*(.1f*glaze+.09f*strip)*worn;
   raw+=V(211,226,231)*(worn*.31f*step(.13f,.56f,v)*step(.74f,.41f,v)*step(.76f,.22f,u));
   if(m.type==flax||m.type==jib){
    c=raw*(m.type==jib?.86f:1.f);
   }else if(m.type==standard){
    float distress=.5f+.57f*fbm(u*15,v*10)+.27f*noise(u*89,v*66);
    float diagonal=cosf((u+v*.22f+.063f*noise(8*u,4*v))*pi*3.7f);
    float d=step(.54f,.93f,distress+.31f*diagonal+.14f*floss);
    float ropeShadow=step(.31f,.62f,distress+.28f*diagonal-.09f*raised);
     V old=mix(V(41,13,8),V(184,171,159),d)*(.39f+sun)*linen*(.57f+.43f*shadeYard);
    float bleach=.56f*noise(92*u+v*21,67*v)+.39f*noise(u*154,v*123)+.38f*noise(u*40,19*v);
    old=mix(old,V(231,226,209),step(.48f,.88f,bleach+.18f*sun)*(.19f+.57f*ropeShadow));
    old=mix(old,V(35,13,8),step(.43f,.88f,-bleach)*.73f);
    c=mix(old,raw*(1-.31f*step(12.1f,15,t)),m.aux);
   }else if(m.type==tarnished)c=mix(tar*1.38f,raw*(1-.39f*step(12.1f,15,t)),m.aux);
   else c=tar;
   if(second){
    // The small ship is backlit. We see its weathered warp, shadows of
    // battens and a pale band where sky light penetrates the fabric.
    float silver=step(4.12f,5.41f,t);
    float windward=step(.41f,.98f,n.y+.16f);
    float edgeLight=.37f+.63f*step(.83f,.21f,u);
    float softness=step(.01f,.28f,v)*step(.97f,.55f,v);
    float refraction=clamp(.34f*sky+.55f*lambert+.11f*windward+.38f*softness-.16f);
    float bounce=.41f+.59f*step(.9f,.16f,v);
    float weft=step(.32f,.62f,fract(v*4.f))*step(.89f,.49f,fract(v*4.f));
    float crossing=step(.14f,.04f,fract(v*5+.19f*u))*step(.0f,.07f,fract(v*5+.19f*u));
    float patched=.36f*noise(8*u,7*v)+.56f*noise(17*u,21*v)+.34f*noise(61*u,55*v);
    float thread=.064f*warp+.089f*dust+.069f*weft+.17f*patched;
    float panel=.65f+.28f*stripe-.23f*crossing+.087f*seamLight+.09f*raised;
    float cast=.52f+.34f*visibility+.16f*step(.61f,.23f,u);
    float curve=.62f*refraction+.43f*softness+.29f*edgeLight-.21f;
    float hem=.34f+.66f*hemming;
    float edgeFade=step(.004f,.19f,v)*step(.995f,.61f,v);
    float vellum=clamp(curve)*panel*hem*cast*(.54f+.46f*edgeFade);
    float late=step(11.82f,13.9f,t);
    float k=m.type==jib?.77f:m.type==tarnished?1.07f:.91f;
    float turning=step(3.31f,4.92f,t)*step(7.97f,6.64f,t);
    float sheenAlong=step(.21f,.78f,1-n.z-.29f*n.x+.081f*warp);
    float runoff=waveNoise(11.7f*u-.51f*v,3.3f*v+.14f*warp);
    float burnish=clamp(.76f+.23f*runoff+.16f*warp+.14f*thread);
    float taper=step(.11f,.33f,u)*step(.81f,.45f,u);
    V canvas=V(6,7,9)+V(114,127,131)*(vellum*k*(1-.32f*late)*(1+thread));
    canvas+=V(81,86,87)*(.18f*spec+.28f*glancing+.14f*edge)*edgeLight*panel*softness;
    float sheen=step(.031f,.205f,u)*step(.51f,.21f,u)*step(.15f,.3f,v)*step(.71f,.37f,v);
    canvas+=V(56,57,58)*(sheen*.73f+.34f*seamLight)*panel*bounce*(.36f+.64f*windward);
    canvas*=.68f+.38f*burnish+.157f*runoff;
    float fold=(.62f+.38f*sheenAlong)*cast*burnish*softness;
    canvas+=V(119,117,111)*turning*fold*(.54f+.62f*taper+.21f*runoff);
    canvas+=V(67,63,56)*fold*(.31f*edgeLight+.16f*seamLight+.47f*runoff);
    c=mix(c,canvas,silver*.91f);
    // Transmitted daylight concentrates on the windward fold. Water
    // staining and the ropes above leave irregular, darker bands.
    float lightEdge=step(.03f,.18f,u)*step(.71f,.31f,u);
    float eroded=.76f+.17f*warp+.23f*patched+.14f*dust;
    float seam=step(.045f,.19f,f)*step(.96f,.77f,f);
    float panelLight=step(.01f,.26f,v)*step(.96f,.42f,v);
    float tilt=step(5.27f,7.19f,t)*step(12.11f,10.73f,t);
    float backlit=lightEdge*eroded*panelLight*tilt;
    c+=V(35,37,38)*backlit*(.39f+.65f*seam);
     float face=step(7.12f,8.41f,t)*step(12.56f,11.7f,t);
     float stripe=step(.58f,.1f,u)*step(.98f,.51f,v)*step(0,.17f,v);
     float spill=step(.23f,.83f,u)*step(.91f,.43f,v);
     float scale=.83f+.24f*step(.1f,.7f,hem)+.21f*eroded;
     c*=1-.28f*face*spill;
     c+=V(57,54,48)*(stripe+.34f*seam)*face*scale*panelLight;
    if(m.type==jib&&m.aux>.8f){
     float stretch=step(.09f,.58f,v)*step(1,.7f,v);
     float passing=step(6.35f,7.88f,t)*step(13.66f,11.3f,t);
     float gather=.21f*warp+.13f*dust+.11f*floss+.46f*seam+.57f;
     V gray=V(34,35,35)+V(79,82,81)*stretch*eroded*gather;
     gray+=V(39,41,42)*(1-u)*eroded*step(.02f,.45f,v);
     gray*=.57f+.24f*windward+.23f*softness;
     c=mix(c,gray,.76f*passing);
    }
   }
   break;
  }
  case ensign:case bunting:{
   bool red=m.type==ensign||int(v*(m.aux>0?5:3))%2;
   float weave=.057f*noise(89*u,27*v)+.067f*noise(53*u,8*v);
   float hem=step(.121f,.012f,min(v,1-v));
   float crease=step(.11f,.84f,n.y-.11f*n.x+.14f*sinf(15*u+3*v));
   float back=step(-.57f,.62f,-dot(n,key));
   float turn=.72f+.31f*step(.43f,.84f,1-facing);
   float shimmer=step(.61f,.94f,fabs(n.y-.14f*n.z));
   float edge=step(.018f,.11f,u)*step(.98f,.73f,u);
   float folds=clamp(.33f+.23f*light+.23f*sky+.34f*crease+.12f*back+.11f*edge+weave);
   c=(red?V(181,3,12):V(261,256,247))*folds;
   c+=V(98,95,86)*(.39f*spec+.17f*gleam+.27f*shimmer)*(.19f+.81f*edge);
   if(m.type==ensign){
    float stern=clamp(m.aux);
    float belly=step(.06f,.61f,u+.14f*crease)*step(1,.77f,u);
    float shadow=step(.94f,.28f,crease+.16f*back)*step(.61f,.97f,u);
    float slash=step(.74f,.96f,sinf(8.73f*u+5.4f*v-1.42f*t+.91f*crease));
    c*=turn*(.86f+.21f*stern+.19f*belly-.38f*shadow);
    c+=V(103,8,14)*slash*belly*(.53f+.43f*sky);
    c+=V(91,53,53)*step(.67f,.93f,shimmer+.31f*crease)*(.33f+.41f*hem);
    c*=1-.29f*hem;
     float edgeFlow=step(.17f,.87f,sinf(6.81f*u+3.6f*v+t*4.1f+.84f*crease));
     c*=.51f+.34f*edgeFlow+.16f*crease;
     c+=V(106,96,91)*shimmer*edgeFlow;
   }
   break;
  }
 }
 if(m.type<=rail){
  float pores=noise(19*u,v*.21f)+.61f*noise(u*41,v*1.43f);
  float weave=step(.32f,.91f,pores);
  c*=.78f+.29f*visibility+.24f*pores;
  c+=V(136,137,139)*weave*(.16f*varnish+.27f*strip+.43f*spec);
 }
 if(second){
  float against=step(2,4.1f,t)*step(8.2f,7.1f,t);
  if(m.type<=cabin)c*=.78f-.40f*against;
  if(m.type==rail||m.type==brass||m.type==oak)c+=V(44,41,39)*gleam*against;
  else if(m.type==standard||m.type==jib||m.type==tarnished){
   float scatter=step(.53f,.12f,u)*step(.92f,.78f,v)*step(.0f,.13f,v);
   float lightwell=step(.46f,.11f,abs(u-.28f))*step(.92f,.57f,v);
   float weave=.76f+.23f*noise(u*21,v*3)+.12f*noise(u*111,v*47);
   c+=V(119,129,132)*(.36f*scatter+.53f*lightwell)*weave*against*step(3.94f,4.79f,t);
   float broad=step(.036f,.31f,u)*step(.87f,.32f,u)*step(.83f,.44f,v);
   c+=V(73,71,61)*broad*weave*against*step(3.91f,5.28f,t);
   c+=V(63,68,76)*(m.aux*.16f*lightwell);
  }
 }
 if(!second&&m.type<=cabin)c=blackFinish(c,n,u,v,m,visibility,t);
 return capped(c*m.gain,295.f);
}
} // namespace wake
