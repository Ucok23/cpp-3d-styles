#pragma once
// Angular buttresses stand either side of the western cove. See also the
// secondary breaker along this beach. Values are distances in metres.
namespace West {
 constexpr V ankle[]={
  {-271,223,3},{-202,226,3.6},{-181,236,3.1},{-165,253,4.4},
  {-145,260,4.1},{-123,240,4.3},{-111,301,3.7}
 };
 constexpr V rib[]={
  {-267,230,21},{-204,225,16},{-183,228,19},{-164,240,18.1},
  {-142,239,16},{-123,237,19},{-112,303,22}
 };
 constexpr V mantle[]={
  {-268,232,31},{-201,226,31},{-182,224,33},{-162,241,34.7},
  {-144,239,32.1},{-125,237,33},{-110,306,32}
 };
 inline V node(const V *chain,float q){
  int i=int(q);
  return spline(chain[max(i-1,0)],chain[i],chain[min(i+1,6)],chain[min(i+2,6)],q-i);
 }
 inline float grove(V p){
  float x=p.x,y=p.y,z=p.z;
  float broad=fb(p*.147f,3),q=fb(V(x*.43f,y*.16f,z*.139f),4);
  float slope=z-.47f*(x+148)+2.14f*broad+.94f*q;
  float toe=gate(x,-158,-130,9)*gate(slope,5.6f,16.23f,4.7f);
  float reach=pulse(x-.53f*z,-151,9)*pulse(z,19.3f,8.6f);
  return sat(toe+reach);
 }
 inline float split(V p){
  float x=p.x,y=p.y,z=p.z;
  float vertical=fb(V(x*.36f,y*.13f,z*.082f),4);
  return bell((x-.12f*z+167+1.07f*vertical)/11.91f)*S(37,25,z);
 }
 inline float amber(V p){
  float x=p.x,y=p.y,z=p.z;
  float roll=fb(V(x*.28f,y*.082f,z*.043f),4),coarse=fb(p*.145f,4);
  // Light from the sea reaches the two projected shoulders. The back wall
  // stays in shade, including the diagonal break at the base of the shelf.
  float face=x-.19f*(z-26)+1.17f*roll+1.53f*coarse;
  float east=gate(face,-148,-121,8)*S(13,24,z+.41f*(x+138)+2.87f*roll+1.73f*coarse);
  float sun=gate(face,-205,-184,12)*S(7,29,z-.73f*(x+189)+3.11f*roll+1.47f*coarse);
  float fall=pulse(x+.31f*z,-179,8)*S(17,31,z+1.67f*coarse);
  float gold=S(-137,-126,x+roll*1.74f)*S(3,12,z);
  return sat(east+sun+.71f*fall+gold);
 }
 inline Vertex surface(float k,float v,V bottom,V top){
  V a=node(ankle,k-1),b=node(rib,k-1),c=node(mantle,k-1);
  float z=mix(bottom.z,top.z,v);
  V p=z<a.z?Headland::ramp(bottom,a,z,.21f):
      z<b.z?Headland::ramp(a,b,z,.06f):
      z<c.z?Headland::ramp(b,c,z,.19f):Headland::ramp(c,top,z,.16f);
  float x=p.x,y=p.y,h=p.z;
  float tall=fb(V(x*.167f,y*.072f,z*.041f),4);
  float rain=fb(V(x*.41f,y*.127f,z*.086f),3);
  float large=fb(p*.112f,3),m=fb(p*.43f,4),f=fb(p*1.58f,3);
  float face=(x+.023f*z+.33f*(y-231)+.56f*large+.23f*m+.53f*tall);
  auto flank=strike(face,4.41f,616,.9f);
  auto cross=strike(x-.73f*h+.27f*y+1.74f*tall+.84f*large+.21f*m,6.87f,99621,.86f);
  float crack=bell(flank.distance/(.49f*flank.breadth));
  float chasm=bell(cross.distance/(.39f*cross.breadth));
  auto fracture=Headland::blocks(face,y+.83f*z+.47f*m,4.89f,96541);
  float shear=1.17f*Headland::angular(flank.distance,4.76f)-.62f*Headland::angular(cross.distance,4.71f);
  float displacement=.57f*shear-1.13f*crack-.84f*chasm;
  displacement+=1.46f*large+.96f*rain+.43f*m+.22f*f+1.63f*tall+.61f*fracture.lift;
  displacement+=.76f*atan_step(16.f*tall)+.63f*atan_step(14.63f*rain);
  displacement-=2.61f*bell((x+.09f*z+139.f+.31f*m)/1.19f);
  displacement+=2.89f*pulse(x-.07f*z,-130.7f,4.7f);
  displacement-=2.63f*pulse(x-.56f*z,-191.4f,2.27f);
  displacement-=5.38f*split(p);
  displacement+=4.67f*pulse(x,-190,16)*pulse(z,17,24);
  displacement+=4.23f*pulse(x-.19f*z,-138,8.3f)*pulse(z,24,14);
  displacement+=2.58f*pulse(x-.51f*z,-206,7.2f)*pulse(z,22,18);
  displacement-=2.83f*pulse(x-.57f*z,-194,3.1f)*S(27,12,z);
  displacement+=1.83f*pulse(x,-130,13)*S(19,4,z);
  float w=1-S(.79f,1,v);
  p+=V(.27f,-1,.091f)*(w*displacement);
  p.z+=w*(.63f*m+.21f*f+.69f*large);
  float foliage=grove(p);
  float light=amber(p);
  float dry=S(24,35,z+1.93f*large+2.17f*tall);
  V stone=mix(V(108,103,91),V(178,147,111),sat(.43f+.48f*large+.57f*tall+.21f*m));
  V warm=mix(V(197,132,68),V(237,184,104),sat(.47f+.37f*rain+.29f*large));
  stone=mix(stone,warm,light);
  V clay=mix(V(96,51,26),V(186,97,44),sat(.62f+.31f*m+.43f*rain+.37f*large));
  stone=mix(stone,clay,dry*S(33,39,z+.037f*(x+156)+1.37f*m));
  V olive=mix(V(31,34,16),V(64,71,29),sat(.47f+.64f*m+.33f*large+.23f*rain));
  stone=mix(stone,olive,foliage);
  stone*=1+.19f*m+.23f*rain+.13f*f-.64f*crack-.43f*chasm-.41f*fracture.chasm;
  stone*=1-.47f*S(7.37f,1.f,p.z+1.3f*m);
  return {p,stone,WEST};
 }
 inline float strand(float x){
  return 210.1f+.97f*(x+197)-.00247f*sq(x+197)+.43f*sinf(x*.39f);
 }
 // Sun reaches the uplifted columns at the front first, then the lower
 // fractured ledge. The depth of each recess is resolved by the light map.
 struct Column{
  V heel,crest;
  float sx,sy,roll;
 };
 inline void exposedRibs(Scene& s){
  const Column ribs[]={
   {{-151,248,11.1},{-149,242,35.3},3.1,4.3,.29},
   {{-149,245,15.1},{-147,241,38.3},3.6,4.7,.47},
   {{-145,248,12.3},{-146,238,36.7},2.3,4.1,.14},
   {{-143,243,13.1},{-141,242,37.8},2.7,5.3,.61},
   {{-140,241,12.2},{-139,240,36.9},3.7,5.7,.39},
   {{-138,241,13.2},{-136,237,37.9},2.3,4.1,.81},
   {{-134,237,13.1},{-134,237,34.9},3.5,6.3,.29},
   {{-131,234,19.1},{-130,235,38.4},3.1,5.7,.57},
   {{-127,237,15.1},{-129,237,35.7},3.7,5.3,.21},
   {{-125,236,17.2},{-123,238,38.1},2.3,4.1,.63},
   {{-124,238,10.6},{-121,240,36.1},3.1,3.9,.91},
   {{-190,232,2.6},{-191,224,36.7},4.1,5.3,.79},
   {{-187,231,3.1},{-186,225,37.6},3.1,5.6,.34},
   {{-184,235,.6},{-182,226,38.1},2.9,6.4,.11},
   {{-181,231,.1},{-179,229,36.7},3.3,4.1,.33},
   {{-178,237,4.7},{-176,231,36.5},3.3,4.9,.63},
   {{-174,238,2.6},{-172,232,34.1},3.1,5.5,.19},
   {{-170,245,6.1},{-167,236,36.5},3.7,6.1,.48}
  };
  for(const auto &r:ribs)s.grid(41,79,[&](float u,float v,int,int){
   float th=TAU*u+r.roll;
   float c=cosf(th),d=sinf(th);
   auto corner=[](float a){return std::copysign(powf(fabsf(a),.55f),a);};
   V side=V(corner(c)*r.sx,corner(d)*r.sy,0);
   float taper=S(0,.29f,v)*S(1,.87f,v);
   V p=mix(r.heel,r.crest,v)+side*(taper*(.81f+.24f*sin(v*4.8f+r.roll)));
   float q=fb(p*.18f,4),g=fb(p*.61f,3),f=fb(p*1.71f,3);
   float tilt=fb(V(p.x*.61f,p.y*.26f,p.z*.104f),4);
   float axis=p.x+.28f*(p.y-235)+.117f*p.z+.87f*q+.23f*g+.14f*f;
   auto a=Bedding::find(axis,2.39f,7148,.89f);
   auto b=Bedding::find(p.x+.44f*p.z+1.37f*q+.48f*tilt,3.73f,57923,.87f);
   float narrow=bell(a.d/.38f);
   float cut=bell(b.d/.29f);
   float lip=bell((a.t*a.width-.41f)/.36f);
   float lift=(.59f*q+.43f*g+.26f*f+.53f*tilt+.47f*(a.t-.31f)+.37f*lip-.91f*narrow-.48f*cut);
   p+=norm(side)*(lift*taper)+up*((.47f*q+.24f*g+.19f*f)*taper);
   float fall=S(19,33,p.z+3.2f*q+1.4f*tilt);
   float light=amber(p);
   V source=mix(V(144,132,99),V(231,177,97),sat(.59f*fall+.53f*light));
   source=mix(source,V(154,82,42),S(33,42,p.z+3.3f*q));
   source+=V(38,27,19)*lip;
   source*=1+.11f*f+.18f*g+.14f*tilt+.07f*q-.63f*narrow-.44f*cut;
   source*=1-.61f*S(7.3f,.73f,p.z+.71f*g);
   return Vertex{p,source,WEST};
  });
 }
}
