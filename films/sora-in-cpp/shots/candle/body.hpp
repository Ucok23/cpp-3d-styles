#pragma once
#include "paw.hpp"
// Smooth sweeps use anatomical stations. Adjacent stations carry position,
// girth and orientation, so a planted paw and its forearm share one skin.
template<class T,size_t N> inline T station(const std::array<T,N>& points,float u) {
 float t=sat(u)*(N-1);
 int j=min(int(N)-2,int(t));float f=t-j;
 return spline(points[max(0,j-1)],points[j],points[j+1],points[min(int(N)-1,j+2)],f);
}
struct Body {
 Plate& eye;
 const Pose& a;
 FurLight light;
 Body(Plate& e):eye(e),a(e.pose),light{a,eye.lights}{}
 float shadow(V p)const{
  V q=p-a.skull.o;
  return 1-.66f*spot((q.x+23)/114,(q.y-130)/52)*s(-90,74,q.z+68);
 }
 Coat hide(V p,V n,V axis,V seed,float length,float shade=1.f,float sun=1.f,
           float rust=.17f,float side=.97f,float through=.84f) const{
  V d=norm(axis+tousle(seed,.94f)*.122f);
  V c=eye.shadowOnly?V():light.evaluate(p,n,d,seed,through,.09f,rust,shade,sun,1,side);
  c*=.956f+.17f*noise(seed*.21f)+.072f*noise(seed*.43f);
  length*=1+.13f*noise(seed*.103f);
  return {c,d,length,.119f,.41f,.234f,.21f};
 }
 // One continuous surface from the shoulders, through the haunch, to the
 // weight-bearing heel. Each cross section is a smooth union of the trunk,
 // thigh and metatarsals. The hip rotates as the nose dips. The planted
 // heel determines the base of the skin, including contact flattening.
 struct Section {
  struct Oval {
   float x=0,z=0,rx=1,rz=1;
   float distance(V p)const{
    float u=(p.x-x)/rx,v=(p.z-z)/rz;
    return (rad(u,v)-1)*min(rx,rz);
   }
  };
  Oval trunk,knee,heel;
  V center;
  float leg,foot;
  static float weld(float a,float b,float radius){
   float t=sat(.5f+.5f*(b-a)/radius);
   return mix(b,a,t)-radius*t*(1.f-t);
  }
  float field(V p)const{
   float d=trunk.distance(p);
   d=weld(d,knee.distance(p)+(1-leg)*9.4f,13.61f);
   d=weld(d,heel.distance(p)+(1-foot)*7,8.7f);
   return d;
  }
  // A continuous inner axis keeps the outside solution unambiguous.
  V surface(float u)const{
   float angle=(u-.5f)*tau;
   V d{sinf(angle),0,cosf(angle)};
   float a=0,b=253;
   for(int k=0;k<17;++k){
    float t=(a+b)*.5f;
    V p=center+d*t;
    if(field(p)>0)b=t;else a=t;
   }
   V p=center+d*((a+b)*.5f);
   p.y=min(p.y,467.1f+.095f*p.z);
   return p;
  }
 };
 void torso(){
  float t=a.t;
  float bend=s(155,184,t)*(1-s(211,227,t));
  float late=s(187,212,t),settle=s(3,17,t),hold=s(165,202,t);
  float swing=s(189,204,t)*(1-s(214,225,t));
  float sx=a.seat.x,ox=a.skull.o.x,lean=ox-sx;
  float rise=sin(.157f*t)*1.28f+1.57f*a.breath;
  float compression=key(t,{{0,0},{9,.34f},{15,1},{20,.56f},{28,0},{69,.21f},{81,-.14f},{148,-.15f},{154,.06f},{170,.38f},{184,.84f},{200,1.15f},{210,.89f},{224,-.17f},{230,.1f},{255,.24f}});
  float weight=key(t,{{0,0},{6,-.05f},{16,.18f},{25,-.18f},{46,-.1f},{66,.05f},{84,.23f},{137,.26f},{150,.17f},{157,-.18f},{170,.28f},{183,.76f},{193,.92f},{199,1.03f},{206,.89f},{215,.67f},{222,-.13f},{231,-.32f},{250,-.02f}});
  constexpr int rows=198;
  std::array<Section,rows+1> sections;
  for(int j=0;j<=rows;++j){
   float v=float(j)/rows;
   float y=233.f+249.f*v;
   float Y=y-(rise+compression*5.f)*s(455,343,y);

   float chest=bell((Y-364)/43.f);
   V profile=key(Y,{
     {233,{ox-11,17,41}},{276,{ox-15-42*bend,15,65}},
     {311,{ox-18-51*bend+5*weight,11,83+7*bend}},
     {341,{sx+.53f*lean+11-33*bend+4*weight,4,96+3*bend}},
     {379,{sx+.41f*lean+3-22*bend+4*weight,2,98-4*settle+7*bend}},
     {406,{sx+.34f*lean+3-15*bend,-2,97-8*settle+8*bend}},
     {439,{sx+43+4*weight,-11,91-8*settle+5*bend}},
     {457,{sx+40,-17,80}},{471,{sx+39,-20,63}},{482,{sx+38,-23,32}}});
   float depth=key(Y,{{233,43},{314,68},{374,74},{412,75},{449,67},{470,58},{482,39}});
   float shift=swing*s(448,351,Y)*4.7f+chest*rise;
   Section q;
   q.trunk={profile.x+shift,profile.y,profile.z,depth};
   float advance=key(Y,{{265,0},{309,.23f},{342,.57f},{374,.91f},{399,1},{432,1},{463,.96f}});
   // The near hind leg doubles back. Its rounded knee rises in front
   // of the belly. Both flex by a little when the forepaw bears weight.
   float kneeCap=385.7f+5.9f*compression-4.9f*weight;
   float thighX=mix(profile.x-42,sx-24.7f+weight*4.2f,advance)-2.9f*bell((Y-419)/23.f);
   float thighZ=mix(11.f,56.5f,advance)+5.1f*s(386,417,Y)-7.f*s(424,444,Y)+3.1f*compression;
   q.leg=cap((Y-kneeCap-38.6f)/39.3f);
   float L=powf(q.leg,.93f);
   q.knee={thighX+3.67f,thighZ,3+(28.3f+1.7f*compression)*L,4+23.1f*L};
   q.trunk.x+=4.9f*s(337,394,Y)*s(465,418,Y);
   float footSize=cap((y-463.f)/28.f);
   q.foot=powf(footSize,.72f);
   q.heel={sx+1.47f+2.7f*late,71.f-2*late,3+(54.f+2.4f*compression)*q.foot,2+33*q.foot};
   float k=s(289,382,Y)*s(487,467,Y);
   q.center={mix(q.trunk.x,sx+14+4*weight,k),y,mix(q.trunk.z,23.f+3*late,k)};
   sections[j]=q;
  }
  eye.mesh(279,rows,[&](float u,float v){
   V p=sections[int(v*rows+.5f)].surface(u);
   float digits=s(435,452,p.y)*s(474,465,p.y)*s(42,86,p.z);
   float toe=cosf((p.x-sx)*.193f+.22f-.046f*(p.y-443));
   p.z+=2.36f*digits*toe;
   p.y+=.99f*toe*digits;
   return p;
  },[&](V p,V n,float u,float v){
   const Section& q=sections[int(v*rows+.5f)];
   float angle=(u-.5f)*tau,Y=p.y,x=p.x-sx;
   float haunch=s(16,-3,q.knee.distance(p))*q.leg;
   float foot=s(12,-3,q.heel.distance(p))*q.foot;
   float toe=s(-8,44,x);
   float balance=s(-47,53,x);
   float right=s(46,141,x)*s(-.75f,.49f,n.x);
   float fall=s(395,470,Y);
   float near=s(-.03f,.54f,n.z);
   V rest(sinf(angle)*84,v*248,cosf(angle)*73);
   V d=norm(V(-.28f+.51f*balance+.07f*weight,1,.17f*haunch));
   d=mix(d,norm(V(-.09f+.44f*toe,1,.09f)),foot);
   d=mix(d,norm(V(-.62f,1,.29f)),s(-.36f,-.91f,n.x)*.74f);
   float jointX=x+21.31f-3.73f*weight;
   float jointY=Y-384.7f-2.42f*compression;
   V guard=norm(V(-.06f+.021f*jointX,.84f+.57f*s(1.7f,22.f,jointY),.27f));
   d=mix(d,guard,.81f*haunch);
   d=mix(d,norm(V(-.11f,.99f,.06f)),foot*.81f);
   float contact=s(443,469,Y-.095f*p.z);
   float occl=shadow(p)*(1-.64f*contact);
   float fur=18.8f-3.27f*haunch+.62f*foot-4.51f*haunch*s(24.f,1.f,jointY);
   auto g=hide(p,n,d,rest,fur*(1-.58f*contact),occl,.98f,.071f,.27f,.8f);
   float seam=s(428,441,Y)*s(449,442,Y);
   float wave=noise(rest*V(.216f,.068f,.215f))+.52f*noise(rest*.53f);
   float roll=s(.41f,-.6f,n.x);
   float sky=s(-.02f,-.87f,n.y);
   float edge=s(-.07f,-.77f,n.x)*s(457,359,Y);
   float glow=s(22,-49,x)*s(448,374,Y);
   float stripe=spot((x+33)/24,(Y-398)/37);
   float seatFold=bell((x+3.4f)/37.f)*s(372,401,Y)*s(455,423,Y);
   float front=s(.11f,.68f,n.z);
   float rise=s(.22f,.78f,-n.y);
   float cold=s(317,395,Y)*s(446,412,Y)*near;
   // The upper mantle is sparse enough to admit the window, while the
   // dense crease between the thigh and the ribcage sees mostly skylight.
   V mantle=mix(V(93,56,43),V(39,44,51),cold);
   mantle+=V(42,19,7)*right;
   V c=.35f*g.c+.68f*mantle;
   c+=V(198,169,134)*edge;
   c+=V(65,51,32)*glow;
   c+=V(61,38,21)*sky*roll;
   c+=V(102,39,26)*right*occl;
   c+=V(25,16,7)*s(388,325,Y)*roll;
   c+=V(33,12,8)*s(331,389,Y)*s(35,72,x);
   c*=1-.28f*right*hold;
   c*=1-.28f*seatFold;
   c*=1-.21f*s(17,59,x)*cold;
   c*=1-.26f*spot((p.x-a.skull.o.x+21)/94,(p.y-a.skull.o.y-156)/30);
   c+=V(9,14,23)*cold*s(25,-5,x);
   c*=1-.31f*s(435,462,Y)*s(21,61,x);
   c*=1+.15f*wave;
   float contactRim=bell((jointY-14.71f)/21.f)*s(-.13f,-.98f,n.x);
   float bend=bell((jointY-6.3f)/12.6f);
   float hot=s(.19f,.78f,-n.x)*s(55,28,jointY);
   float rim=s(.23f,.77f,-n.x);
   V calf=mix(V(44,47,54),V(144,103,83),s(.51f,-.71f,n.x));
   calf+=V(114,101,79)*(hot+.27f*contactRim);
   calf+=V(98,71,47)*bend*rise;
   calf+=V(31,18,13)*stripe;
   calf*=1-.24f*s(29,61,jointY)*(1-rim);
   calf*=1+.26f*noise(rest*V(.39f,.078f,.39f))+.16f*wave;
   calf+=V(42,32,18)*bend*noise(rest*.62f);
   c=mix(c,calf,haunch);
   c*=1-.34f*s(0,18,jointX)*s(43,13,jointY);
   c+=V(57,45,31)*bell((jointY-12.4f)/4.71f)*haunch;
   float wrap=s(-2.f,-28.f,x)*s(453,402,Y)*s(41,77,p.z);
   float clavicle=s(397,331,Y)*s(56,11,x)*s(-67,-31,x);
   c+=V(46,39,27)*wrap;
   c+=V(39,35,24)*clavicle;
   c+=V(62,51,44)*s(-.25f,.91f,-n.x)*haunch*bell((jointY-29)/24.f);
   c=mix(c,c*V(.85f,.93f,1.08f),s(-28,-3,x)*s(352,418,Y)*near);

   // Irregular tufts curl over the flattened foot. The moving thigh
   // shelters most of it, leaving a few bright filaments just below the knee.
   V heel=mix(V(41,33,39),V(77,43,37),toe);
   heel+=V(36,23,15)*right;
   float lamp=bell((x+19.f)/15.6f)+.59f*bell((x+31.f)/11.f);
   float back=s(-27,-52,x);
   float begin=s(15,0,t)+s(224,254,t);
   heel+=V(94,57,46)*lamp;
   heel+=V(87,74,43)*s(28,14,t)*lamp;
   heel+=V(129,102,68)*lamp*begin;
   heel+=V(69,38,28)*back*(.24f+.71f*begin);
   heel+=V(21,21,18)*s(32,11,x);
   heel+=V(27,16,14)*s(11,52,x)*front;
   heel*=1-.21f*toe;
   heel+=V(11,12,17)*s(-2,16,x)*s(47,14,x);
   heel*=1-.48f*contact;
   heel*=1+.34f*noise(rest*V(.69f,.064f,.31f))+.106f*wave;
   c=mix(c,heel,foot);
   c*=1-.18f*seam*(1-.43f*toe);
   c*=1-.27f*fall*(1-foot)*(1-haunch);
   c+=V(9,1,0)*s(426,380,Y)*s(62,131,x)*right;
   c+=V(26,9,5)*s(53,116,x)*s(451,421,Y)*s(337,382,Y);
   c*=1-.65f*s(431,466,Y)*s(36,104,x);
   c*=1-.21f*spot((x-21)/35,(Y-419)/43);
   c*=1+.17f*noise(rest*V(.22f,.064f,.16f));
   g.c=c;g.spread=.11f+.05f*haunch;g.fuzz=.167f;g.lift=.234f;
   g.breadth=.329f+.034f*foot;
   return g;
  },8,847);
  V rear=a.seat+V(99+19*late,34,-43);
  eye.ball(rear,V(49,20,31),rz(3),[&](V p,V n,float,float){
   V rest=p-rear;
   auto g=hide(p,n,V(.43f,1.f,-.11f),rest,10.f,.39f,.24f,.36f,.3f);
   g.c+=V(34,9,6)*s(1,-16,rest.y);
   g.c*=1.f-.53f*s(2,16,rest.y);
   return g;
  },54,5,6312);
 }
 void brush(){
  float t=a.t;
  float angle=key(t,{{0,45},{6,33},{14,25},{25,20},{51,17},{78,14},{117,13},{143,15},
   {169,12},{183,14},{198,17},{213,17},{221,26},{232,35},{244,39},{255,42}});
  float floatUp=s(9,44,t)*s(227,201,t);
  angle-=6.71f*floatUp;
  V center=a.tail+V(20+4*s(16,0,t),4,6);
  center.y=key(t,{{0,394},{6,398},{12,404},{22,402},{32,402},{45,404},{66,405},
    {84,406},{118,405},{137,405},{161,400},{174,394},{183,401},{196,404},
    {207,401},{215,401},{225,398},{236,397},{246,400},{255,403}});
  center.y+=8.6f+4.8f*s(16,0,t)+2.4f*s(224,255,t);
  center.x-=7.6f;
  center.y-=4.39f*floatUp;
  Axes b=rz(angle)*ry(9);
  V base=a.seat+V(-45,5,-18);
  V joint=center+b*V(51,0,0);
  eye.sweep([&](float u){return curve(joint,joint+b.x*21,base-X*23,base,u);},Z,
   [](float angle,float v){return V(8+1.6f*cosf(8*v));},
   [&](V p,V n,float,float v){
    auto g=hide(p,n,-b.x,p-joint,7.8f,.61f,.38f,.03f,.26f);
    g.c+=V(4,11,18);return g;
   },31,38,5,1021);
  eye.mesh(214,128,[&](float u,float v){
    float theta=(u-.5f)*tau,t=(v-.5f)*(pi-.0001f);
    float x=sinf(t);
    float r=cosf(t)*(1-.11f*x-.35f*s(.39f,1,x));
    V q((60+4.8f*floatUp)*x,38.4f*r*sinf(theta),37*r*cosf(theta));
    q.y+=3.97f*bell((x-.36f)/.35f)+2.16f*bell((x+.71f)/.28f);
    return center+b*q;
   },[&](V p,V n,float u,float v){
    V local=b.inv(p-center);
    V delta=p-center;
    V flow=b*norm(V(-1,.021f*local.y-.11f-.17f*bell((local.x+29)/25.f),.009f*local.z));
    float base=s(19,58,local.x);
    float up=s(.16f,.82f,-n.y);
    float warm=s(16,-27,local.y);
    auto g=hide(p,n,flow,local,16.5f+2.f*up-7.4f*base,.82f,.91f,.07f,.24f,.87f);
    V c=g.c;
    c+=V(87,60,32)*s(.21f,.82f,-n.x);
    c+=V(191,172,141)*s(.11f,.82f,-n.y);
    c+=V(86,74,61)*s(.48f,.91f,-n.y);
    c+=V(51,17,8)*warm;
    c+=V(306,257,217)*s(21.f,63.f,-delta.x);
    c+=V(22,10,4)*s(-24,22,local.y)*s(47,-19,local.x);
    c*=1-.24f*s(-2,32,delta.y);
    c*=1-.19f*s(-51,-5,delta.x);
    c+=V(7,9,13)*s(.27f,.71f,base);
    c*=1-.54f*base;
    c+=V(6,17,23)*base;
    c*=1+.164f*noise(local*V(.069f,.24f,.21f));
    g.c=c;g.breadth=.384f;g.spread=.105f;g.lift=.251f+.145f*up;
    return g;
   },6,585,true);
 }
 // The forelimb lifts from the chest, lands, and briefly slides when the
 // weight moves back. The two hands do not exchange support simultaneously.
 void front(){
  float t=a.t;
  V base=key(t,{{0,{220,311,77}},{15,{222,304,79}},{36,{238,300,77}},
   {64,{253,300,75}},{88,{263,300,75}},{130,{276,309,72}},{158,{284,308,72}},
   {179,{293,309,78}},{190,{292,308,75}},{198,{289,309,79}},
   {205,{283,312,76}},{218,{275,306,78}},{226,{269,302,71}},{255,{271,312,73}}});
  V elbow=key(t,{{0,{280,375,132}},{5,{278,378,137}},{10,{275,396,146}},
   {15,{277,409,150}},{21,{283,409,146}},{32,{287,402,143}},{43,{295,399,144}},
   {65,{312,397,145}},{85,{324,397,143}},{109,{329,395,141}},{133,{336,398,142}},
   {161,{339,403,140}},{181,{337,400,142}},{193,{338,404,141}},
   {196,{328,398,151}},{199,{313,401,157}},{201,{304,407,160}},
   {205,{289,405,156}},{213,{284,401,155}},{221,{280,400,154}},{255,{284,405,151}}});
  float land=s(5,16,t),late=s(197,206,t);
  float nod=s(157,186,t)*(1-s(211,225,t));
  float pressure=key(t,{{0,0},{8,.18f},{16,1.1f},{22,.86f},{33,1},{64,.94f},{85,1.04f},{142,.93f},{190,1},{198,.88f},{203,1.12f},{210,1},{230,.81f},{255,.92f}});
  base+=V(12.f,4.f,-4.f)*land+V(19.f,8.f,-3.f)*nod;
  elbow+=V(-1.f,6.2f,0)*land*(1-late)+V(15.4f,1.f,3.f)*nod+V(11,0,3)*late;
  elbow+=V(6.8f,11.5f,4.1f)*(1-land);
  V palm=a.fore+V(3+7*late,.1f-2.4f*land,-2);
  V wrist=mix(elbow,palm,.5f);
  wrist+=V(-3.6f*late+3.8f*nod,8.2f*(1-land)+4.9f*pressure,9);
  wrist.x+=1.7f*pressure;
  wrist.y+=4.36f*pressure;
  base+=V(-7.f,-7.f,1.5f)+V(-3.7f,1.1f,-2.1f)*nod;
  V upper=mix(base,elbow,.47f)+V(8.64f,3.1f,14);
  V tip=palm+V(42.f+3.f*land,15.3f-.1f*land,-7);
  std::array<V,6> controls{{base,upper,elbow,wrist,palm,tip}};
  std::array<float,6> radii{{37.7f,32.3f,26.7f+pressure*1.1f,24.74f,21.1f-1.9f*land,.21f}};
  arm(controls,radii,true);
 }
 void reach(){
  float t=a.t;
  V root=key(t,{{0,{325,302,-27}},{18,{325,310,-33}},{41,{331,311,-44}},
   {63,{367,287,-28}},{89,{386,281,-29}},{132,{389,283,-32}},
   {151,{391,309,-34}},{166,{397,310,-39}},{180,{413,322,-31}},
   {192,{423,329,-28}},{198,{421,318,-38}},{213,{403,314,-40}},
   {225,{391,296,-38}},{255,{396,309,-36}}});
  V elbow=key(t,{{0,{389,390,-50}},{5,{372,396,-66}},{11,{355,398,-83}},
   {15,{358,394,-86}},{25,{377,391,-89}},{39,{417,376,-71}},{48,{433,373,-55}},
   {58,{451,351,-29}},{64,{462,347,-14}},{71,{473,363,-11}},{76,{478,362,-8}},
   {86,{482,350,-13}},{96,{481,352,-11}},{112,{481,355,-16}},
   {133,{484,355,-18}},{144,{478,367,-22}},{149,{470,380,-26}},
   {155,{434,394,-60}},{160,{435,394,-64}},{167,{453,390,-54}},
   {172,{472,394,-45}},{179,{492,411,-38}},{187,{493,409,-42}},
   {192,{476,417,-42}},{196,{450,404,-44}},{200,{440,406,-41}},
   {216,{436,405,-44}},{226,{432,398,-36}},{255,{440,407,-40}}});
  float m=a.plant;
  float recoil=s(142,154,t)*s(165,157,t);
  elbow+=V(8.4f,.6f,-1.3f)*recoil;
  float turn=s(177,188,t)*s(199,193,t);
  elbow+=V(-4.4f,-7.1f,0)*turn;
  elbow+=V(0.f,3.5f,0)*s(39,62,t)*s(142,98,t);
  V wrist=a.hand+V(-19.f-11*m,18.f-26.f*m,-24.f+17*m);
  wrist+=V(-3.5f,-16.9f,1.f)*recoil;
  float lift=s(29,56,t)*s(151,136,t);
  wrist+=V(.83f,8.73f,-2.31f)*lift+V(-5.82f,3.99f,-5.6f)*s(15,34,t)*s(56,49,t);
  wrist+=V(-3.4f,-11.f,-1.1f)*turn;
  float again=s(158,168,t)*s(195,189,t);
  elbow+=V(-4.31f,7.17f,-3.91f)*again;
  wrist+=V(-2.63f,.84f,-2.77f)*again;

  wrist+=V(-2.5f,-13.f,-1.f)*s(1,9,t)*s(34,19,t);
  V upper=mix(root,elbow,.47f)+V(-9.f,6.f,2)+V(-8.f,15.23f,-1.f)*again;
  V center=mix(a.hand+V(-9,9-10*recoil,-19),a.hand+V(-1,-3,0),m);
  V tip=mix(a.hand+V(1,3,-15),a.hand+V(44,12,-4),m);
  std::array<V,6> controls{{root,upper,elbow,wrist,center,tip}};
  std::array<float,6> radii{{32.f,28.8f,25.8f,23.9f-4.8f*m,14.3f+2.13f*m,.1f}};
  arm(controls,radii,false);
  Paw(eye).draw();
 }
 void arm(const std::array<V,6>& controls,const std::array<float,6>& radii,bool near){
  float motion=s(5,16,a.t),late=s(196,208,a.t);
  float plant=near?motion:a.plant;
  auto path=[&](float v){return station(controls,v);};
  eye.mesh(121,176,[&](float u,float v){
    float angle=(u-.5f)*tau;
    float f=sinf(angle),g=cosf(angle);
    V p=path(v),axis=norm(path(v+.014f)-path(v-.014f));
    V up=norm(cross(Z,axis)),depth=norm(cross(axis,up));
    float r=station(radii,v);
    if(v>.8f)r=radii[4]*cap((v-.8f)/.20001f);
    float digits=s(.62f,.86f,v)*(near?1.f:plant);
    float knuckle=.056f*cosf(f*10.8f-.64f)*digits;
    float deep=(near?1.06f:1.02f)+digits*(near?.39f:.31f);
    V q=p+depth*(r*f*deep*(1.f+knuckle))+up*(r*g*(1+knuckle));
    q+=axis*(knuckle*39.f);
    q.y=min(q.y,467.2f+.096f*q.z);
    return q;
  },[&](V p,V n,float u,float v){
    float angle=(u-.5f)*tau;
    V axis=norm(path(v+.027f)-path(v-.027f));
    V seed={sinf(angle)*31,v*211,cosf(angle)*31};
    float wrist=s(.47f,.73f,v);
    float ends=s(.72f,.91f,v);
    float contact=plant*s(445.f,469.f,p.y-.092f*p.z);
    float occ=shadow(p)*(1.f-.51f*contact);
    float warmth=near?.32f:.64f;
    V guide=norm(axis+Y*(.48f*wrist+.61f*ends));
    if(near){
     float hinge=s(.17f,.34f,v)*s(.61f,.46f,v);
     V fan=norm(V(.02f+.31f*n.x,1,.024f));
     guide=norm(mix(guide,fan,hinge*.92f));
     guide=norm(mix(guide,norm(V(-.34f,1,.04f)),s(.24f,.04f,v)*.79f));
    }
    float pile=near?17.6f:13.7f;
    float guard=pile*(1-.47f*contact-.16f*ends);
    auto g=hide(p,n,guide,seed,guard,occ*(near?.83f:.69f),near?.53f:.24f,warmth,near?.65f:.56f);
    V c=g.c;
    if(near){
     float under=s(.06f,-.71f,n.x),side=s(.18f,-.43f,n.x);
     float shadow=spot((p.x-a.skull.o.x+33.f)/88.f,(p.y-a.skull.o.y-147)/26.f);
     float root=s(.4f,.16f,v);
     float joint=bell((v-.38f)/.16f);
     float fold=bell((v-.108f)/.092f);
     float finger=s(.73f,.92f,v);
     float fire=s(-.51f,.67f,n.x);
     V copper=mix(V(75,46,42),V(156,76,57),fire);
     V cloth=mix(copper,V(91,63,56),root*.55f);
     c=.39f*c+.63f*cloth;
     c+=V(34,16,4)*joint+V(42,14,9)*fire*root;
     c+=V(25,7,2)*s(.18f,.52f,n.x)*bell((v-.29f)/.17f);
     c*=1-.51f*shadow;
     c*=1-.36f*fold;
     // A narrow rake of warm light falls across the back of the
     // shoulder and rolls away between the wet guard hairs on the elbow.
     float collar=bell((v-.202f)/.115f);
     float window=(.73f+.27f*noise(seed*.19f))*under;
     c+=V(71,51,38)*side*collar;
     c+=V(128,91,67)*window*collar;
     c+=V(138,89,57)*s(-.36f,-.89f,n.x)*joint;
     c+=V(76,54,38)*(1-motion)*bell((v-.703f)/.084f)*s(-.54f,.21f,n.z);
     c+=V(22,11,9)*s(-.51f,-.83f,n.x)*s(.23f,.42f,v);
     c*=1-.4f*motion*bell((v-.7f)/.134f);
     c+=V(14,28,31)*motion*bell((v-.72f)/.111f);
     c+=V(31,13,14)*ends;
     c*=1-.19f*s(.38f,.51f,v);
     c+=V(28,16,17)*finger*motion;
     c*=1-.16f*motion*s(.74f,.81f,v);
     c+=V(181,129,81)*late*bell((v-.69f)/.108f)*s(-.54f,.56f,n.z);
     c+=V(114,97,68)*late*s(-.27f,-.88f,n.x)*s(.21f,.4f,v);
     c*=1-.69f*contact;
     c*=1+.18f*noise(seed*V(.43f,.077f,.23f))+.14f*noise(seed*V(.37f,.14f,.43f));
     c*=.91f+.14f*noise(seed*.21f);
     c*=1-.21f*s(-.28f,.49f,n.x)*s(.54f,.38f,v);
     c*=1-.17f*joint;
     c+=V(19,16,13)*side*s(.37f,.24f,v);
     c*=1-.39f*spot((p.x-a.skull.o.x+16)/61,(p.y-a.skull.o.y-144)/26);
     c*=1-.35f*s(333.f,298.f,p.y);
     float drape=bell((v-.29f)/.23f)*s(.17f,-.81f,n.x);
     c+=V(19,11,7)*drape;
     c*=1-.13f*bell((v-.267f)/.076f)*s(-.26f,-.77f,n.x);
     float tip=bell((v-.457f)/.093f)*s(-.21f,-.87f,n.x);
     c+=V(55,41,32)*tip*(.81f+.22f*noise(seed*.13f));
     c+=V(19,7,12)*s(.24f,.45f,v)*s(.61f,.45f,v);
     c*=1-.24f*bell((v-.341f)/.075f)*s(-.28f,-.81f,n.x);
     g.lift+=.15f*tip;
     g.spread=.112f;
     g.fuzz=.129f;
     g.breadth=.329f;
    }else{
     c=c*V(.67f,.65f,.84f);
     c+=V(48,14,5)*s(.27f,.73f,v);
     c+=V(42,8,11)*a.palm*s(.43f,.87f,v);
     c*=1-.29f*s(.65f,.03f,v);
     c+=V(47,9,4)*s(.67f,.2f,v);
     c=mix(c,V(50,27,29)*(1+.37f*noise(seed*.25f))+V(76,18,7)*s(.43f,.85f,n.x),plant*s(.2f,.65f,v)*.66f);
     c+=V(17,12,11)*plant*ends;
     c*=1-.57f*contact;
     float transmission=s(142,58,len(a.emission()-p))*a.palm;
     c+=V(149,9,12)*s(.43f,.77f,v)*transmission;
     c+=V(93,16,18)*s(.47f,.82f,v)*a.palm;
     c+=V(43,19,11)*s(-.41f,-.7f,n.y)*(1-plant);
     c+=V(46,17,11)*s(-.23f,-.75f,n.y)*s(.53f,.11f,v);
     c+=V(14,13,20)*s(.38f,.89f,n.z)*(1-plant);
     c*=1-.08f*s(.22f,.59f,v)*(1-plant);
     c+=V(72,6,6)*transmission*s(.51f,.71f,v);
     c+=V(29,5,3)*a.palm*bell((v-.66f)/.117f);
     c*=1-.31f*(1-s(.38f,.73f,v))*(1-plant);
     c+=V(49,19,14)*s(.56f,.88f,-n.y);
     float bleed=s(.39f,.73f,v)*(1-plant);
     float reflected=s(184,73,len(a.emission(-.68f)-p))*a.palm;
     V fur=V(58,19,22)+V(64,25,21)*s(.24f,.93f,-n.y);
     fur+=V(109,12,5)*reflected;
     fur+=V(73,11,9)*s(.61f,.84f,v)*a.palm;
     c=mix(c,fur,.61f*bleed);
     c*=1-.216f*s(.43f,.66f,v)*s(.84f,.61f,v);
     c+=V(32,0,0)*reflected*bleed;
     float sleeve=s(.17f,.42f,v)*s(.92f,.82f,v)*(1-plant);
     c=mix(c,V(68,21,26)+V(63,26,19)*s(.24f,.81f,-n.y)+V(78,2,0)*reflected,.53f*sleeve);
     c+=V(31,4,2)*s(.54f,.8f,v)*a.palm;
     c*=1-.27f*s(.26f,.59f,v)*(1-reflected)*s(.03f,.74f,n.z)*(1-plant);
     g.length*=1.f-s(.49f,.72f,v)*(1-plant);
     g.breadth*=1-.12f*bleed;
     c=mix(c,V(75,26,28)+V(42,22,16)*s(.26f,.78f,-n.y)+V(85,1,4)*reflected,.47f*sleeve);
     c*=1-.26f*s(.28f,.53f,v)*s(.69f,.47f,v)*(1-plant);
     float late=s(157,164,a.t)*s(200,196,a.t);
     c*=1-.17f*late*s(-.04f,.82f,n.z);
     c+=V(54,16,8)*late*bell((v-.57f)/.13f)*a.palm;
     c+=V(34,8,5)*s(.43f,.84f,v)*a.palm*reflected;
     c*=1-.33f*s(.53f,.78f,v)*reflected;
    }
    g.c=c;
    return g;
  },7,near?718:132);
 }
 void draw(){
  eye.current=Brush;brush();
  eye.current=Pelt;torso();
  eye.current=BackArm;reach();
  eye.current=Forearm;front();
 }
};
