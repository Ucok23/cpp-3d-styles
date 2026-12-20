#pragma once
#include "surface.hpp"

namespace wake {
class Ship {
 const Pose& boat;
 HullMesh& buf;
 const bool silver;
 const float t;
 float length,beam;
 V P(V p) const{return boat.toWorld(p);}
 V N(V v) const{return unit(boat.vec(v));}
 void quad(V a,V b,V c,V d,Paint m){
  V n=N(cross(b-a,d-a));buf.quad({P(a),n},{P(b),n},{P(c),n},{P(d),n},m);
 }
 // Tessellate in material space. Differentiating the displaced vertices
 // after transforming to world space keeps the changing light tied to cloth.
 template<class F>void patch(int nu,int nv,Paint paint,F fn){
  int stride=nu+1;
  uint32_t start=uint32_t(buf.vertices.size());
  buf.vertices.resize(start+stride*(nv+1));
  Vertex* grid=buf.vertices.data()+start;
  for(int j=0;j<=nv;++j)for(int i=0;i<=nu;++i){
   auto& v=grid[i+j*stride];
   v.u=float(i)/nu;v.v=float(j)/nv;
   v.p=P(fn(v.u,v.v,v.u,v.v));
  }
  for(int j=0;j<=nv;++j)for(int i=0;i<=nu;++i){
   auto v=&grid[i+j*stride];
   V udir=v[i<nu].p-v[-(i>0)].p;
   V vdir=v[(j<nv)?stride:0].p-v[(j>0)?-stride:0].p;
   v[0].n=unit(cross(udir,vdir));
  }
  for(int j=0;j<nv;++j)for(int i=0;i<nu;++i){
   uint32_t v=start+i+j*stride;buf.quad(v,v+1,v+stride+1,v+stride,paint);
  }
 }
 void spar(V a,V b,float r,Paint paint=oak,int sides=6,float taper=1){
  V len=b-a;
  if(dot(len,len)<.000001f||r<.005f)return;
  V w=unit(len),u=unit(cross(w,(fabs(w.y)<.82f?V(0,1,0):V(1,0,0)))), v=cross(w,u);
  V U=boat.vec(u),W=boat.vec(v);
  V p=P(a),q=P(b);
  float ds=sinf(2*pi/sides),dc=cosf(2*pi/sides),s=0,c=1;
  float span=mag(len),start=.17f*a.x+.29f*a.z+.11f*a.y;
  for(int i=0;i<=sides;++i){
   V k=U*c+W*s,n=unit(k);
   Vertex A{p+k*r,n,i/float(sides),start}, B{q+k*(r*taper),n,i/float(sides),start+span};
   uint32_t e=buf.add(A);buf.add(B);
   if(i)buf.quad(e-2,e,e+1,e-1,paint);
   float w=c*dc-s*ds;s=c*ds+s*dc;c=w;
  }
 }
 void bead(V center,V size,Paint m,int cuts=8){
  patch(cuts,max(4,cuts/2),m,[&](float u,float v,float&,float&){
   float a=pi*2*u,b=pi*(v-.5f);
   return center+size*V(cosf(a)*cosf(b),sinf(b),sinf(a)*cosf(b));
  });
 }
 void block(V center,V size,Paint mat){
  V a=center-size*.5f,b=center+size*.5f;
  V b1(b.x,a.y,a.z),b2(a.x,b.y,a.z),b3(a.x,a.y,b.z),
    b4(a.x,b.y,b.z),b5(b.x,a.y,b.z),b6(b.x,b.y,a.z);
  quad(a,b1,b6,b2,mat);quad(a,b3,b4,b2,mat);quad(b3,b5,b,b4,mat);
  quad(b1,b5,b,b6,mat);quad(b2,b6,b,b4,mat);quad(a,b1,b5,b3,mat);
 }
 // Main stays and braces are shallow catenaries. Slack sheets droop further.
 void wire(V a,V b,float r=.18f,float sag=.56f,Paint m=cord,int pieces=5){
  if(sag<.18f||pieces==1){spar(a,b,r,m,4);return;}
  V from=a;
  for(int i=1;i<=pieces;++i){
   float f=float(i)/pieces;
   V p=mix(a,b,f)-V(0,4*sag*f*(1-f),0);
   spar(from,p,r,m,4);
   from=p;
  }
 }
 #include "blackdeck.hpp"
 #include "silverdeck.hpp"
 V hull(float u,float drop,float side)const{
  return silver?silverHull(u,drop,side):blackHull(u,drop,side);
 }
 V boomEnd()const{return silver?silverBoom():blackBoom();}
 // Loose flags take up gusts much faster than the loaded sails. The hoist
 // follows the rake of its actual staff and is secured by two small rings.
 void flag(V stem,float width,float height,bool red,bool triple,float phase,int dir=-1,V staff=V(0,1,0)){
  bool stern=red&&dir>0;
  float rake=stern?(.32f+.33f*step(3,4,t)*step(8,7,t)):(silver?-.31f:-.174f);
  V along=boat.toLocal(boat.origin+V(float(dir),rake,0))*boat.scale;
  V around=boat.toLocal(boat.origin+V(0,0,1))*boat.scale;
  float flutter=t*(stern?9.61f:8.17f)+phase+1.24f*sinf(t*3.7f+phase);
  float gust=.68f*sinf(t*3.31f+.38f*phase)+.25f*sinf(t*4.71f-1.11f*phase);
  float beat=.63f*sinf(t*2.42f+phase)+.28f*sinf(t*7.25f+phase);
  float snap=step(.37f,.91f,sinf(t*3.67f-.43f*phase)-.13f*sinf(t*5.23f+phase));
  auto silk=[&](float a,float b){
   float nick=red?(stern?.17f:.39f):.19f;
   float cut=nick*sq(sinf(b*pi))+.084f*sinf(11*b+phase+.34f*flutter);
   float whisk=.049f*noise(32*b,phase+.21f*t)+.027f*noise(19*b,t*.31f);
   float u=a-sq(a)*cut+fourth(a)*whisk;
   float ridge=sinf(10.2f*u-flutter+.49f*b+.83f*gust);
   float curl=sinf(18.7f*u-1.41f*flutter+1.33f*b-.46f*gust);
   float tip=step(.42f,.96f,u)*sinf(7*b-.31f*flutter);
   float gustlet=sinf(21*u-1.97f*flutter+.77f*b);
   float pitch=3.48f*ridge+1.76f*curl+3.91f*beat+1.97f*tip+snap*gustlet*1.22f;
   float lift=stern?pitch:.82f*pitch;
   float stretch=1-.125f*u*sq(ridge)-.076f*u*gust+.094f*snap;
   float span=width*u*stretch;
   V p=stem-staff*(height*b)+along*span+V(0,u*lift,0);
    if(silver&&!red)p+=staff*(u*(1-2*b)*2.57f+u*2.91f*beat);
   p+=around*(width*u*.29f*(ridge+.45f*curl+.48f*tip+.26f*gustlet*snap));
   if(stern){
     float roll=sinf(.81f*flutter+1.73f*b+.23f*u);
     float haul=step(2.97f,4.12f,t)*step(8.26f,6.82f,t);
     p+=around*(6.4f*sq(u)*(1-b)*sinf(1.1f+flutter*.51f)+3.3f*u*roll);
     p+=staff*((1-2*b)*u*(-2.86f+4.1f*roll)-3.f*haul*u);
    }
   return p;
  };
  Paint material(red?ensign:bunting,1,red?(stern?1:0):(triple?1:0));
  patch(47,19,material,[&](float u,float v,float&,float&){return silk(u,v);});
  for(float b:{0.f,1.f}){
   V point=silk(0,b);
   spar(point-staff*.46f,point+staff*.53f,1.57f,Paint(brass,.81f),9,.98f);
   V old=point;
   for(int i=1;i<=17;i++){
    V p=silk(i/17.f,b);
    spar(old,p,red?.184f:.137f,Paint(rope,.63f),4,.94f);old=p;
   }
  }
  if(stern){
   // The diagonal seam on the tattered stern ensign catches the light
   // when the lower clew swings towards the lens.
   V old=silk(0,.96f)+around*.21f;
   for(int j=1;j<=21;j++){
    float q=j/21.f;
    V p=silk(q,.96f-.856f*q)+around*.21f;
    spar(old,p,.214f,Paint(rope,1.67f),4,.96f);
    old=p;
   }
  }
 }
 // Return the coordinate in the mast plane. A small rake on each spar
 // lets the yards scissor across one another as the helms cross.
 struct Mast{
  V p,axis;
  float H;
  V operator()(float y)const{return p+axis*y;}
 };
 void mast(const Mast& m,float nest){
  V top=m(m.H),a=m(silver?2.f:-10.f);
  spar(a,top,silver?2.7f:3.13f,oak,11,.287f);
  if(!silver){
   float z=m.p.x<0?5.f:-10.1f;
   for(int j=0;j<3;j++)spar(m(z+j),m(z+j+1.1f),6.13f-j*.81f,rail,11,.91f);
   for(float h:{15.f,48.f,72.f,98.f,137.f,159.f,181.f,199.f}){
    float size=3.7f-2.f*h/m.H;
    spar(m(h),m(h+2),size,rail,9);
    spar(m(h+1.8f),m(h+2.4f),size+.23f,brass,9,.92f);
   }
  }
  bead(top,V(1.83f),brass);
  for(float y:{7.f,11.f,35.f,nest-13,nest,nest+3,m.H-16,m.H-7}){
   spar(m(y),m(y+1.52f),3.1f-1.78f*y/m.H,rail,8);
   spar(m(y+1.36f),m(y+1.87f),3.28f-1.78f*y/m.H,brass,8);
  }
  if(!silver&&m.p.x<0){
   for(int i=0;i<4;i++){
    V p=m(nest-2+i*2.f);
    spar(p,p+m.axis*1.9f,6.7f-i*.58f,rail,12,.69f);
   }
   spar(m(nest+52),m(nest+53.5f),5.2f,oak,10);
   spar(m(nest+76),m(nest+77.5f),4.3f,rail,10);
  }else{
   float r=silver?8.4f:10.8f;
   spar(m(nest-4),m(nest-1),3.2f,oak,12,2.06f);
   spar(m(nest-1),m(nest+.38f),r*.86f,Paint(rail,.71f),16);
   for(int j=0;j<8;j++){
    V k=rotY({r,0,0},j*2*pi/8),l=rotY({r,0,0},(j+1)*2*pi/8);
    spar(m(nest)+k*.69f,m(nest+6)+k,1.06f,iron,6,.91f);
    spar(m(nest+6)+k,m(nest+6)+l,1.21f,rail,6);
   }
   if(!silver){
    float y=nest+41;
    spar(m(y-2),m(y),4.7f,iron,9);
    spar(m(y+2),m(y+3.2f),5.3f,rail,10);
    for(int k=-1;k<=1;k++)
     spar(m(y-1)+V(0,0,k*3.2f),m(y+3)+V(0,0,k*4.1f),.88f,iron,5);
   }
  }
  for(float side:{-1.f,1.f}){
   // Tarred shrouds, ratlines, deadeyes.
   V b0=hull((m.p.x-12)/length,.2f,side),b1=hull((m.p.x+12)/length,.2f,side);
   if(!silver&&m.p.x>0){
    float run=side>0?17.f:-1.f;
    b0=hull((m.p.x+run-10)/length,-4.3f,side);
    b1=hull((m.p.x+run+12)/length,-4.3f,side);
   }
   V k0=m(nest)+V(-2,0,side*6),k1=m(nest)+V(2,0,side*6);
   for(int j=0;j<5;j++){
    V p=mix(b0,b1,j*.25f);
    wire(p,mix(k0,k1,j*.25f),silver?.54f:.45f,.17f,Paint(cord,.61f),2);
    bead(p+V(0,2,0),V(1.05f),rail,5);
   }
   for(float y=7;y<nest-4;y+=silver?5.2f:6.5f)
    wire(mix(b0,k0,y/nest),mix(b1,k1,y/nest),silver?.31f:.27f,0,Paint(cord,.67f),1);
   if(silver)wire(b0,top,.24f,1,cord,4);
  }
 }
 // Construct a bent and gathered square sail between its three-dimensional
 // corners. The clew arch exposes the deck, and the center bellies to wind.
 void sail(const Mast& m,float top,float h,float w,float yaw,float cant,float billow,Paint mat,float phase=0){
  float twist=yaw*rad;
  V across=boat.toLocal(boat.origin+V(cosf(twist),0,sinf(twist)))*boat.scale;
  V wind=boat.toLocal(boat.origin+V(-sinf(twist),0,cosf(twist)))*boat.scale;
  float luff=phase+t*3.19f+.79f*sinf(t*2.15f+phase);
  float gust=step(-.72f,.63f,sinf(t*2.84f+phase*1.7f)+.24f*sinf(t*5.36f));
  V center=m(top)+wind*(silver?4.f:4.4f);
  bool main=!silver&&phase>1.1f&&phase<1.3f;
  bool mainTop=!silver&&phase>1.7f;
  bool royal=!silver&&phase>1.51f&&phase<1.69f;
  bool aft=!silver&&phase<.66f;
  bool aftTop=!silver&&phase>.7f&&phase<1;
  V vertical=boat.toLocal(boat.origin+V(0,1,0))*boat.scale;
  // Sheet tension and reefing, in rig coordinates. Unlike the spar,
  // the two loose lower corners are hauled independently by their lines.
  V port,starboard;
  float crossing=step(6.5f,9.9f,t)*step(12.44f,10.85f,t);
  if(main){
   constexpr float clews[][5]={
    {0,2,9,-23,-5},{45,-7,-4,-18,-4},{90,-10,2,-15,2},
    {119,-9,3,-7,3},{145,-14,7,-6,-2},{169,-17,9,-1,-4},
    {190,-11,8,-15,-3},{215,-8,8,-29,5},{230,-9,7,-31,2},
    {250,-13,9,-22,4},{270,-13,16,-15,7},{290,-17,21,-14,11},
    {308,-21,20,-17,11},{330,-13,23,-17,11},{350,-13,15,-4,6},
    {370,-12,8,4,13},{390,-3,5,8,15},{410,2,9,13,19},
    {430,4,10,6,20},{449,6,9,9,20}
   };
   auto trim=interpolate(clews,30*t);
   float leave=step(9.6f,14.1f,t);
   float squeeze=step(1.68f,.55f,t)+step(4.16f,4.86f,t)*step(6.05f,5.23f,t);
   float portHaul=-.8f-3.7f*squeeze-2.14f*step(8.3f,10.25f,t)*step(11,10.34f,t);
   float leeHaul=-1.47f-4.2f*squeeze-6.1f*bell((t-7.16f)/.67f)-5.3f*bell((t-4.54f)/.48f);
   port=across*(trim[0]+portHaul)+vertical*(trim[1]+1.51f+2.1f*crossing+leave);
   // Pull the forward clew up and in as the fore course fills at the
   // reversal. Its bolt rope stretches between the live clew and the yard.
   float catchWind=bell((t-7.04f)/.44f);
   float load=step(3.35f,4.36f,t)*step(8.36f,7.41f,t);
    port+=vertical*(3.3f*bell((t-6.61f)/.78f)-6.7f*load);
    port-=across*(3.31f*load);
   starboard=across*(trim[2]+leeHaul-13.9f*catchWind)
       +vertical*(trim[3]+1.46f+2.21f*crossing+3.33f*leave
           +15.1f*catchWind+3.94f*bell((t-6.01f)/.73f)-2.8f*load);
   // The assembled parrel cradles the horizontal yard in front of the
   // shrouds. As the vessel comes about the spar slides to leeward.
   float slide=-2.51f-1.78f*step(0,2,t)*step(7.4f,5.8f,t)+2.f*crossing+7.53f*leave;
   center+=boat.toLocal(boat.origin+unview(V(slide,.73f+1.39f*leave,11.85f)));
   wire(m(top),center,1.35f,0,Paint(oak,.54f));
   for(float s:{-1.f,1.f})wire(m(top-3)+V(1,0,s*3),center+across*(4*s),.51f,.65f,cord);
  }else if(aft){
   float passing=step(2.36f,3.11f,t)*step(7.55f,5.96f,t);
    center+=vertical*(9*bell((t-9.18f)/.77f)+3*crossing-2.1f*passing)+across*(-3.f+4.2f*crossing+7.96f*passing);
   port=across*(4-20*crossing+9.3f*passing)+vertical*(-2.f+14*crossing+3.f*passing);
   starboard=across*(-3-9*crossing-5.3f*passing)+vertical*(-3.f+13*crossing+6.f*passing);
  }else if(aftTop){
   center+=vertical*(6.3f*bell((t-9.17f)/.73f)+1.6f*crossing);
   port=across*(-8-7*crossing)+vertical*(-1+6*crossing);
   starboard=across*(.5f-5*crossing)+vertical*(8+3*crossing);
  }else if(mainTop||royal){
   float swing=step(10.81f,13.6f,t);
   port=across*(-13+8*crossing-9*swing)+vertical*(2+4*swing);
   starboard=across*(4+5*crossing-12*swing)+vertical*(-1+6*swing);
   if(royal){port*=.63f;starboard*=.52f;center+=across*(-4.5f+13*step(6.9f,8.5f,t)*step(11.5f,9.7f,t)+3.8f*step(3.7f,5,t));
    center+=across*1.7f*step(3.11f,4.52f,t)*step(8.51f,6.18f,t);
    center-=vertical*(7.2f*bell((t-7.02f)/.46f)+4.5f*bell((t-2.94f)/.63f));}
   else center+=across*(-4.7f*step(4.1f,2.81f,t)-7.63f*step(10.68f,13.2f,t));
  }
  if(silver){
   float transit=step(3.6f,5.06f,t)*step(8.37f,7.1f,t);
   center+=boat.toLocal(boat.origin+V(-12.f,0,11.f))*transit;
   if(phase>1.4f&&phase<1.6f){
    float broadside=step(6.2f,8.45f,t);
    V lean=boat.toLocal(boat.origin+unview(V(-2,-1.7f,46)))*broadside;
    center+=lean;
    wire(center,m(top),1.21f,1.5f,rail);
    wire(center+across*(-.45f*w),m(top+35),.44f,1.9f,cord);
    wire(center+across*(.45f*w),m(top+35),.44f,1.9f,cord);
   }
  }
  float arm=(w>84?.725f:.68f)*w;
  V yard=across*arm+V(0,cant*arm,0);
  auto sweep=[&](float side){
   if(!aft)return V();
   float angle=step(8.1f,10.91f,t);
   float depth=side<0?5.f:24.f-10*angle;
   return across*(side<0?-7.f:-11.f)-vertical*depth-wind*(side<0?2.f:8.f);
  };
  auto bent=[&](float s){return center+yard*s+sweep(s)*fabs(s);};
  float radius=w>76?2.34f:1.48f;
  for(float side:{-1.f,1.f}){
   V yard=bent(side)-center;
   yard*=side;
   spar(center,center+yard*side,radius,Paint(oak,1.52f),10,.57f);
   spar(center+V(0,radius*.76f,0),center+yard*side+V(0,radius*.57f,0),.6f,Paint(rail,1.35f),5,.34f);
   for(int j=0;j<6;j++){
    float s=(j+1)/6.6f;
    V a=center+yard*(s*side);
    float r=radius*(1.16f-.47f*s);
    spar(a,a+yard*(side*.031f),r,Paint(iron,.84f),8);
    spar(a,a+yard*(side*.009f),r+.1f,Paint(rail,1.32f),8);
    V end=center+yard*(side*(s+.093f));
    wire(a,end,.14f,.9f,rope);
   }
  }
  for(float side:{-1.f,1.f}){
   V end=bent(side);
   wire(end,m(min(top+.31f*h,m.H)),.29f,.9f,cord,5);
   wire(end,bent(side*.57f),.27f,4,cord,6);
   wire(end,bent(side*.75f),.24f,2.1f,cord,6);
   bead(bent(side*.96f),V(1.16f),iron,5);
   spar(bent(side*.70f),bent(side*.74f),1.21f,brass);
  }
  auto canvas=[&](float a,float v){
   float s=a*2-1,width=1-(silver?.153f:aftTop?.105f:aft?.096f:.083f)*sinf(pi*v)+(silver?.063f:-.044f)*v;
   float yawLoad=step(7.1f,10.35f,t)*step(13.5f,11.88f,t);
   if(main)width*=1-.113f*yawLoad-.143f*sq(v)*yawLoad;
   float u=.5f*s*width*w;
   if(main)u+=v*(11.8f-10.6f*yawLoad)-s*sq(sinf(pi*v))*2.83f*step(4.6f,11.17f,t);
   if(silver)u-=sinf(pi*v)*step(4.7f,7,t)*(.161f*w-1.5f*s);
   float dart=sq(v)*(1-s*s)*h*(silver?.302f:main?.244f:aft?.272f:.223f);
    if(main){
     // A loaded foot twists under the windward clew before it draws
     // tight against the farther sheet as the ship turns to camera.
     float hook=bell((t-7.02f)/.42f)*step(.53f,.96f,a);
     u-=hook*(6.6f*sinf(pi*v)+5.7f*v);
     dart+=hook*4.31f*v;
    }
   float breath=.63f*sinf(a*13+v*4+luff)+.37f*sinf(a*24-v*4+2*luff);
   // Wrinkles fan inwards from the corners under load, deep at the
   // sheet ring and nearly lost across the taut center of the panel.
   float pleat=step(.39f,1,v)*step(.13f,.99f,abs(s));
   float fan=sin(45.f*(1-abs(s))/(1.29f-v)+.3f*luff);
   float corner=pleat*(fan+.29f*sinf(97.f*a-v*6.5f+luff));
   float rib=(.41f*sinf(2*pi*a*12)+.35f*sinf(58*a+v*1.1f)+breath*.89f)*(.36f+.64f*v)+.49f*corner;
   float curl=3.13f*sq(s)*sinf(pi*v)*(silver?1.f:.4f);
   float seam=1.54f*sinf(6*a+v*.6f+luff*.16f)*sinf(pi*v);
   float tieCount=main?6.f:(aftTop||mainTop||aft)?4.f:3.f;
   float line=fract(a*tieCount+.003f*sinf(luff));
   float hang=(silver?1.74f:mainTop?3.07f:royal?1.68f:1.41f)*sqrt(max(0.f,4*line*(1-line)));
   float toe=step(.75f,1.f,v);
   V belly=mix(port,starboard,a)*v*(.61f+.39f*v);
   belly+=sweep(s)*(fabs(s)*.5f*w/arm*(1-v));
   belly-=vertical*(hang*fourth(1-v));
   if(!silver){
    float grip=sin(pi*v)*s;
     float fold=sin(6.21f*a+1.13f*luff-v*3.13f)*sinf(pi*v);
     belly+=wind*(2.16f*fold+1.39f*corner);
     belly+=vertical*(1.57f*fold+1.29f*toe*corner);
    belly+=vertical*((.72f*corner+.41f*breath)*v);
    float bow=main?1.4f:mainTop?1.66f:.9f;
    float carry=main?step(8.6f,10.4f,t)*step(12.7f,11.45f,t):0;
    float tension=main?5.1f:mainTop?4.6f:royal?2.9f:1.3f;
    belly+=across*(tension*sin(pi*v)-(bow+1.76f*carry)*grip-1.34f*sin(pi*v*1.73f));
    if(main)belly+=wind*(sin(pi*v)*3.5f);
    float returnLift=step(5.27f,6.12f,t)*step(8,6.86f,t);
    float haul=(main?1:.46f)*returnLift;
    belly+=across*(.88f*grip*gust+1.54f*breath*v);
    belly-=vertical*(haul*(1.3f+2.1f*s*s)*v+1.12f*breath*v);
    belly+=wind*((2.17f*gust-1.2f)*sin(pi*v)+1.34f*breath*v);
    belly+=wind*(.47f*hang*sq(1-v)+1.61f*toe*breath);
   }
   float lift=sinf(pi*v)*(1-.5f*s*s)*billow*(1+.171f*sinf(luff))+curl+seam+
              .025f*w*(1-s*s)*v+.37f*breath*v;
   return center+belly-m.axis*(v*h-dart)+across*(u+v*breath-2.5f*sin(pi*v)+
                (silver?0:sin(phase)*6.6f*sq(v)*cosf(t*.45f)))+wind*(lift+rib)+
          V(0,cant*u*(1-v*.77f)+1.44f*breath*v-1.1f*sinf(pi*a)-1.1f*cosf(9*a)*sq(v),0);
  };
  if(mat.type==pirate)mat.aux=phase;
  patch(int(max(34.f,w*.94f)),22,mat,[&](float u,float v,float&,float&){return canvas(u,v);});
  for(float a:{0.f,1.f}){
   V p=canvas(a,0);
   for(int i=1;i<=14;i++){
    V q=canvas(a,i/14.f);
    spar(p,q,.29f,cord,4);p=q;
   }
   auto lower=m.p+V((a-.5f)*23,8,(a-.5f)*49);
   if(main){
    float side=a>.5f?-1.f:1.f;
    V pin=hull(.667f,-6.5f,side)+V(2.32f,1.4f,side*.16f);
    wire(p,pin,.46f,1.4f,Paint(cord,.67f),6);
    wire(p,hull(.57f,-3,side),.41f,1.73f,Paint(cord,.54f),6);
    wire(p,hull(.714f,-3,side),.4f,2.15f,Paint(cord,.63f),6);
    V ring=bent((a*2-1)*.92f);
    wire(p,ring,.18f,3.1f,cord);
   }else if(aftTop||mainTop||royal){
    float side=a*2-1;
    V pin=bent(side*.87f);
    V receipt=p+across*side*3.14f+wind*2.f-vertical*1.27f;
    wire(pin,receipt,.23f,2.84f,Paint(cord,.77f),9);
    // Small hemp tackles and a return bridle hang clear of the lee cringle.
    for(int j=1;j<7;++j){
     float f=j/7.f;
     V tag=mix(pin,receipt,f)-V(0,11.36f*f*(1-f),0);
     if(j%2==0)bead(tag,V(.46f,1.07f,.48f),Paint(rail,.48f),5);
    }
    wire(receipt,p,.25f,3.2f,Paint(cord,.49f),5);
    wire(p,m(top-h-8),.19f,4,cord);
    if(mainTop||aftTop){
      V foot=m(top-h-15)+across*(side*(mainTop?39.f:46.f));
      wire(receipt,foot,.21f,2.6f,cord,6);
      wire(foot,m(top-h-14),.22f,1.21f,cord,5);
    }
   }else if(top-h<43)wire(p,lower,.23f,1.45f,cord);
   else wire(p,m(top-h-8),.19f,4,cord);
  }
  int ties=main?6:(aftTop||mainTop||aft)?4:3;
  if(silver)ties=9;
  for(int i=0;i<=ties;i++){
   float a=i/float(ties);
   V p=canvas(a,0),q=bent((a*2-1)*(.5f*w/arm));
   spar(p-V(0,1.7f,0),q+V(0,.95f,0),.48f,cord,5);
   if(!silver){
    wire(p-vertical*1.21f,q+across*1.21f+vertical*.98f,.24f,1.1f,rope);
    bead(p-vertical*1.27f,V(.73f),iron,5);
   }
  }
 }
 void buccaneer(){
  // The yards brace around as the ship comes about. Sweep is measured in the
  // global crosswind so the deck, sails and sheets keep their own inertia.
  // Exposure, fore-course hoist, mast sweep, windward trim, brace angle.
  constexpr float braces[][6]={
   {  0,83, 4,-.02f, -2},{ 45,78, 2,-.14f,-21},{ 90,80,4,-.24f,-32},
   {119,78,-1,-.19f,-25},{145,80,-1,-.16f,-23},{169,79,-3,-.15f,-19},
   {190,82,-5,-.11f,-15},{210,80,-6,-.11f,-12},{230,79,-8,-.07f,-7},
   {250,81,-9,-.02f,-2},{270,84,-9,.01f, 3},{290,84,-11,-.06f,-3},
   {308,83,-8,-.13f,-6},{330,82, 2, .01f, 4},{350,77, 4,.12f,13},
   {370,76,8,.21f,27},{390,76,12,.28f,36},{410,71,18,.34f,41},
   {430,71,19,.37f,43},{449,65,17,.35f,45}
  };
  auto k=interpolate(braces,30*t);
  float hoist=k[0],windward=k[1],slope=k[2],brace=k[3];
  float yardCant=(sinf(brace*rad)*se-slope*cosf(brace*rad))/(ce+.03f);
  float f=step(2,8,t),g=step(7,13,t);
  float settle=step(13,15,t),approach=step(7,10,t);
  V leeward=boat.toLocal(boat.origin+V(windward/hoist,0,0));
  V trimA=boat.toLocal(boat.origin+V(-.089f*step(11,14,t),0,0));
  Mast aft{{-50,0,0},V(.091f,1,-.019f)+trimA,214};
  Mast fore{{30,0,0},V(-.057f,1,0)+leeward,205};
  float aftHead=91+4*step(11,15,t);
  mast(aft,aftHead);mast(fore,hoist+13);
  flag(aft(210-4*step(0,1.3f,t)*step(4,2.7f,t)-7.2f*step(2.27f,3.24f,t)*step(4.77f,3.6f,t)),39,21,false,true,0,-1,aft.axis);
  sail(aft,89,83,79-9.2f*step(2.46f,3.33f,t)*step(7.48f,5.96f,t),-17+14*g,.036f,14,pirate,.5f);
  sail(aft,156+5*approach,68,62,24-7*f,-.105f,15,pirate,.8f);
  sail(fore,hoist,74+2*approach,89+3*approach,brace,yardCant,18,pirate,1.2f);
  float climb=step(7.55f,10,t)*step(12.1f,11.4f,t);
  float reef=step(1.54f,2.76f,t)*step(5.76f,4.36f,t);
   float foreRake=track({{0,.03f},{6,.032f},{7.5f,-.048f},{8.82f,-.164f},
   {9.45f,-.111f},{10.3f,.04f},{11.25f,-.08f},{12.84f,-.31f},{15,-.24f}},t);
  sail(fore,hoist+72+6*climb,52,56,-24+15*g+15*settle,foreRake,13,pirate,1.8f);
  sail(fore,hoist+111+6*climb+1.4f*reef,32-13.9f*reef,40-17*reef,-17+15*g-11.f*reef,.047f-.13f*g+.056f*climb,9-5.1f*reef,pirate,1.6f);
  for(int j=0;j<4;j++){
   V spar=boomEnd(),base={length-8,blackSheer(1)-2,0};
   V end=mix(base,spar,1-j*.196f);
   V head=fore(203-j*18);
   V block=head+V(.9f,.4f,-4.f);
   wire(head,block,.86f,0,Paint(rail,.74f));
   wire(block,end,j<2?.73f:.41f,j<2?1.54f:2.52f,Paint(cord,j<2?.54f:.77f),12);
   if(j<2){
    V lower=mix(block,end,.94f)-V(0,.38f,0);
    wire(lower,end+V(-7,1,0),.37f,.8f,Paint(cord,.56f));
    bead(lower,V(.74f,1.12f,.8f),Paint(iron,.65f));
   }
  }
  wire(aft(214),fore(205),.46f,4.9f,cord,9);
   // Peak stays, cross trees and a small open frame around the lookout.
   for(float h:{hoist+14.1f,hoist+68.6f}){
    float r=h>hoist+51?6.8f:11.2f;
    V seat=fore(h);
    spar(seat-V(0,1.3f,0),seat+V(0,.7f,0),r*.73f,Paint(rail,.78f),13,1.31f);
    for(int j=0;j<9;j++){
     V a=rotY(V(r,0,0),2*pi*j/9),b=rotY(V(r,0,0),2*pi*(j+1)/9);
     V knee=seat+a*.81f;
     V upper=seat+a+aft.axis*5.36f;
     spar(knee,upper,1.06f,Paint(rail,.58f),6,.83f);
     spar(upper,seat+b+aft.axis*5.36f,1.04f,Paint(rail,.76f),6);
    }
   }
   V base=fore(hoist+14.6f);
   for(float sign:{-1.f,1.f}){
    V point=base+V(sign*10.4f,0,.92f);
    V other=base+V(sign*10.8f,7.43f,1.49f);
    spar(point,other,1.21f,Paint(oak,.39f),7);
    wire(other,fore(hoist+43),.56f,.71f,Paint(cord,.49f));
    wire(point,aft(89),.47f,1.94f,Paint(cord,.63f));
    for(float level:{0.f,3.8f,7.12f})
     spar(point+V(0,level,0),point+V(0,level,9.1f),.78f,Paint(rail,.74f),6);
    spar(point+V(0,0,9.1f),other+V(0,0,9.1f),.88f,Paint(rail,.63f),6);
   }
   for(float level:{0.f,3.8f,7.12f})
    spar(base+V(-10.4f,level,10.14f),base+V(10.4f,level,10.14f),.94f,Paint(rail,.54f),6);
  wire(fore(143),aft(90),.38f,7.3f,cord);
  // Backstays, collar tackles and bowsprit shrouds.
  for(float side:{-1.f,1.f}){
   V lead=hull(.79f,-8,side),anchor=hull(.48f,-8,side);
   wire(fore(167),hull(.87f,-8,-1),.24f,2.3f+side,cord,10);
   wire(fore(109),aft(156),.31f,6,cord,6);
   wire(aft(130),hull(-.86f,-9,side),.29f,6.1f,cord);
   wire(aft(181),hull(-.58f,-8,side),.29f,5.9f,cord);
   wire(aft(89),hull(-.72f,-8,side),.33f,6,cord);
   for(float d:{0.f,7.f,13.f}){
    V p=lead-V(d,0,0),q=p+V(0,1.1f,0);
    spar(p,q,.48f,rope);
    bead(q,V(1.36f,1.7f,1.5f),iron,7);
    wire(q,anchor,.25f,1.6f,cord);
   }
  }
 }
 #include "brigging.hpp"
public:
 Ship(const Pose& b,HullMesh& mesh):boat(b),buf(mesh),silver(b.silver),t(b.t){
  length=silver?83:110; beam=silver?31:41;
  if(silver){silverCastle();silverBowsprit();frigate();}
  else{blackCastle();blackBowsprit();buccaneer();}
 }
};
} // namespace wake
