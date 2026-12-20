#pragma once
#include "alpine.h"
#include "wool.h"
#include "bounce.h"

// Rasterise camera and light using identical geometry. Values are scene RGB with
// an exposure shoulder applied per material, in a 0..255 working space.
constexpr int X0=392, X1=1570, Y0=0, Y1=1020;
struct Stage {
 const Camera& cam;
 int x0,y0,x1,y1;
 Film animal;
 Grid cast, contact, woolCast;
 int aa;
 Stage(const Camera& c,int scale):cam(c),
   x0(int(568-131*step(140,291,c.frame))),
   y0(max(0,int(301.f-1.22f*c.frame))),
   x1(int(1521+49*step(195,281,c.frame))),
   y1(min(1020,int(903+.396f*c.frame))),
   animal((x1-x0)*scale,(y1-y0)*scale),cast(W,520),contact(W,520),woolCast(W,520),aa(scale){}
 V project(V p)const{
  V q=cam.image(p);
  return {(q.x-x0)*aa-.5f,(q.y-y0)*aa-.5f,q.z};
 }
 template<class Fn>static void raster(int w,int h,V a,V b,V c,Fn fn){
   int x0=max(0,(int)ceilf(min({a.x,b.x,c.x}))),x1=min(w-1,(int)floorf(max({a.x,b.x,c.x})));
   int y0=max(0,(int)ceilf(min({a.y,b.y,c.y}))),y1=min(h-1,(int)floorf(max({a.y,b.y,c.y})));
   if(x0>x1||y0>y1)return;
   float dx1=b.x-a.x,dx2=c.x-a.x,dy1=b.y-a.y,dy2=c.y-a.y,t=dx1*dy2-dy1*dx2;
   if(abs(t)<1e-8f)return;
   float du=dy2/t,dv=-dy1/t,deltaU=-dx2/t,deltaV=dx1/t;
   float p0=(x0-a.x)*du+(y0-a.y)*deltaU,p1=(x0-a.x)*dv+(y0-a.y)*deltaV;
   for(int y=y0;y<=y1;y++,p0+=deltaU,p1+=deltaV){
     float u=p0,v=p1;
     for(int x=x0;x<=x1;x++,u+=du,v+=dv)if(u>=-.0001f&&v>=-.0001f&&u+v<=1.0001f)fn(x,y,u,v);
   }
 }
 void triangle(V a,V b,V c,V ca,V cb,V cc){
   raster(animal.w,animal.h,a,b,c,[&](int x,int y,float u,float v){
    float z=a.z+(b.z-a.z)*u+(c.z-a.z)*v;Pixel& pix=animal(x,y);
    if(z<pix.z)pix=Pixel(ca+(cb-ca)*u+(cc-ca)*v,z);
   });
 }
 // A subpixel strand with centreline in 3D, projected as a tapered ribbon.
 // The strand's depth is interpolated in the same coordinates as the skin.
 void fiber(V p,V q,V ca,V cb,float w0,float w1){
   float dx=q.x-p.x,dy=q.y-p.y;
   bool vert=abs(dy)>=abs(dx);if(!vert){std::swap(dx,dy);std::swap(p.x,p.y);std::swap(q.x,q.y);}
   if(abs(dy)<1e-6f)return;
   if(dy<0){std::swap(p,q);std::swap(ca,cb);std::swap(w0,w1);dx=-dx;dy=-dy;}
   int w=vert?animal.w:animal.h,h=vert?animal.h:animal.w;
   int j=max(0,(int)ceilf(p.y)),end=min(h,(int)ceilf(q.y));
   if(j>=end)return;
   float inv=1.f/dy,inc=dx*inv,x=p.x+(j-p.y)*inc,t=(j-p.y)*inv;
   float elong=sqrtf(1+inc*inc);
   for(;j<end;j++,t+=inv,x+=inc){
     float z=lerp(p.z,q.z,t),r=lerp(w0,w1,t)*elong*.5f;
     V col=lerp(ca,cb,t);
     int ia=max(0,(int)ceilf(x-r-.5f)),ib=min(w-1,(int)floorf(x+r+.5f));
     for(int i=ia;i<=ib;i++){
       Pixel &px=vert?animal(i,j):animal(j,i);
       if(px.z+.0008f>=z){
         float alpha=sat(min(2*r,r+.5f-abs(i-x)));
         if(alpha>.04f){
           px.c=lerp(px.c,col,alpha);
           px.alpha=lerp(px.alpha,1.f,alpha);
           if(alpha>.22f||px.z>9000)px.z=z;
         }
       }else if(px.alpha<.999f){
         float a=sat(min(2*r,r+.5f-abs(i-x)))*(1-px.alpha);
         px.c+=col*a;px.alpha+=a;
       }
     }
   }
 }
 void ambientSpot(V p,float rx,float rz,float darkness){
  float k=focal/p.z;V cp=cam.image({p.x,0,p.z});
  float wx=rx*k,wy=max(2.f,rz*k*eye/p.z);cp.y-=536;
  int x0=max(0,(int)(cp.x-wx*1.8f)),x1=min(W-1,(int)(cp.x+wx*1.8f));
  int y0=max(0,(int)(cp.y-wy*1.8f)),y1=min(contact.h-1,(int)(cp.y+wy*1.8f));
  for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++) {
    float a=sq((x-cp.x)/wx)+sq((y-cp.y)/wy);
    contact(x,y)=max(contact(x,y),expf(-a)*darkness);
  }
 }
 V onGround(V p)const{
  // The meadow falls away beneath the mountain, compressing long shadows.
  V groundRay(1,.551f,-.649f+.484f*step(27.f,13.f,p.z));
  V q=cam.project(p-groundRay*(p.y/groundRay.y));
  return {q.x,q.y-536,p.y};
 }
 void softShadow(V a,V b,float coverage){
   V d=b-a;
   int n=max(1,int(.75f*max(abs(d.x),abs(d.y))));
   if(max(a.x,b.x)<0||min(a.x,b.x)>=W-1||max(a.y,b.y)<0||min(a.y,b.y)>=woolCast.h-1)return;
   d=d/float(n);
   V p=a+d*.5f;
   for(int k=0;k<n;k++,p+=d){
     if(p.x<0||p.y<0||p.x>=W-1||p.y>=woolCast.h-1||p.z<.01f)continue;
     int i=int(p.x),j=int(p.y);
     if(cast(i,j)>.136f)continue;
     float u=p.x-i,v=p.y-j;
     woolCast(i,j)+=coverage*(1-u)*(1-v);
     woolCast(i+1,j)+=coverage*u*(1-v);
     woolCast(i,j+1)+=coverage*(1-u)*v;
     woolCast(i+1,j+1)+=coverage*u*v;
   }
 }
 void shadow(V a,V b,V c){
   if(max({a.z,b.z,c.z})<0)return;
   raster(cast.w,cast.h,a,b,c,[&](int x,int y,float u,float v){
     cast(x,y)=max(cast(x,y),.05f+a.z+(b.z-a.z)*u+(c.z-a.z)*v);
   });
 }
};
enum Surface {Hide,Coat,Trunk,Tusk,Toe,Eye,Lid,Brim,Orifice,Sheath,Sole,Pinna};
const V herdKey=normalized(V(1,.565f,.315f));
struct Point{
 V p,n,tint;
 float ao=1,glow=0;
};
struct SurfaceSample{
 V p,n,tint;
 float ao,glow;
 // c holds a ground projection during the shadow pass and is reused
 // for the final radiance once the three shadow buffers are complete.
 V tex,light,c,envelope;
};
struct Batch {
 Surface mat;
 int begin,nu,nv;
 inline int id(int i,int j)const{return begin+i+j*(nu+1);}
};
struct Mesh {
 Stage& st;
 V origin,lx,ly;
 int mapSize;
 float density;
 Grid shadowMap;
 const FiberShadow *fuzz=nullptr;
 DiffuseField indirect;
 bool juvenile=false;
 vector<SurfaceSample> vs;
 vector<Batch> patches;
 Mesh(Stage &stage,V center,int resolution=1024):st(stage),origin(center),
 lx(normalized(cross(herdKey,V(0,1,0)))),ly(cross(herdKey,lx)),
 mapSize(resolution),density(resolution/8.5f),shadowMap(resolution,resolution) {
  vs.reserve(resolution>=1200?1008000:342000);shadowMap.fill(-100.f);
 }
 V lightProject(V p)const{
   p-=origin;
   return {mapSize*.5f+density*dot(p,lx),mapSize*.5f+density*dot(p,ly),dot(p,herdKey)};
 }
 template<class Fun>Batch add(Surface mat,int nu,int nv,Fun eval,bool explicitN=false,bool wrap=true){
   Batch m={mat,(int)vs.size(),nu,nv};patches.push_back(m);vs.resize(vs.size()+(nu+1)*(nv+1));
   for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
     Point q=eval(i/(float)nu,j/(float)nv);auto &v=vs[m.id(i,j)];
     v.p=q.p;v.n=q.n;v.envelope=q.n;v.tint=q.tint;v.ao=q.ao;v.glow=q.glow;
     v.tex=st.project(q.p);v.light=lightProject(q.p);v.c=st.onGround(q.p);
   }
   if(!explicitN)for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
     V nx=vs[m.id(i==nu?(wrap?1:i):i+1,j)].p-vs[m.id(!i?(wrap?nu-1:0):i-1,j)].p;
     V ny=vs[m.id(i,min(nv,j+1))].p-vs[m.id(i,max(0,j-1))].p;
     auto &v=vs[m.id(i,j)]; V n=cross(nx,ny);if(dot(n,v.n)<0)n=-n;
     v.n=normalized(n+v.n*1.e-12f);
   }
   return m;
 }
 template<class Fn>void triangles(const Batch& p,Fn fn){
   for(int j=0;j<p.nv;j++)for(int i=0;i<p.nu;i++){
     int k=p.id(i,j);
     auto &a=vs[k],&b=vs[k+1],&c=vs[k+p.nu+1],&d=vs[k+p.nu+2];
     fn(a,b,d);fn(a,d,c);
   }
 }
 void sunFace(V a,V b,V c){
   Stage::raster(mapSize,mapSize,a,b,c,[&](int x,int y,float u,float v){
     float z=a.z+(b.z-a.z)*u+(c.z-a.z)*v;shadowMap(x,y)=max(shadowMap(x,y),z);
   });
 }
 float shadowAt(V p,float bias)const{
  int x=(int)p.x,y=(int)p.y;
  if(x<1||y<1||x>=mapSize-2||y>=mapSize-2)return 1;
  float z=p.z+bias,fx=p.x-x,fy=p.y-y;
  auto tap=[&](int i,int j){return (float)(shadowMap(i,j)<z);};
  float q=0;for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
    q+=tap(x+i,y+j)*((i<0?1-fx:i?fx:1)*(j<0?1-fy:j?fy:1));
  }
  return q*.25f;
 }
 void bounce(){
   if(!indirect.active())return;
   for(auto &patch:patches){
    for(int j=0;j<patch.nv;j++)for(int i=0;i<patch.nu;i++){
      int k=patch.id(i,j);
      auto &a=vs[k],&b=vs[k+1],&c=vs[k+patch.nu+1],&d=vs[k+patch.nu+2];
      float area=.5f*norm(cross(d.p-a.p,b.p-c.p));
      if(area<1e-10f)continue;
      float facing=sat(dot(a.n,herdKey));
      float key=facing*shadowAt(a.light,.026f);
      if(fuzz&&key>.006f)key*=expf(-.61f*fuzz->depth(a.p+herdKey*.029f));
      V center=(a.p+b.p+c.p+d.p)*.25f;
      indirect.surface(center,a.tint,area,key,a.ao);
    }
   }
   indirect.snow([&](V x){
      float sky=shadowAt(lightProject(x),.016f);
      if(fuzz)sky*=expf(-.62f*fuzz->depth(x));
      return sky;
   });
   indirect.integrate();
 }
 void shade(SurfaceSample& a,Surface mat){
   V n=a.n,view=-normalized(a.p-V(0,eye,0));
   float ndotl=dot(n,herdKey),ndotv=sat(dot(view,n)),facing=safeSqrt(sat(ndotl));
   float vis=shadowAt(a.light,(.017f+.025f*(1-facing))*1024.f/mapSize);
   float screened=1;
   if(fuzz){
     V u=fuzz->project(a.p);
     float depth=fuzz->sample(u);
     vis*=expf(-.71f*depth);
     u.z+=fuzz->dz*.105f;
     float local=max(0.f,depth-fuzz->sample(u));
     screened=.36f+.64f*expf(-.34f*local);
   }

   bool bounce=indirect.active();
   auto field=indirect.at(a.p+n*(.811f*indirect.pitch));
   V environment=field.incident(n);
   float freeLight=step(.041f,.406f,lum(environment));
   float s=vis*facing,rim=sq(1-ndotv);
   V halfv=normalized(view+herdKey);float spec=sat(dot(n,halfv));
   V c;
   switch(mat){
    case Coat: {
     c=a.tint*((.19f+.08f*n.y)*a.ao+.68f*s+.24f*rim*vis);
     c+=V(8,6,6)*a.ao;
     if(juvenile){
       V local=a.p-origin;
       float flank=step(.161f,.691f,local.x+.083f*local.z);
       float coat=flank*step(.813f,2.244f,a.p.y);
       c+=V(101,96,88)*coat*(.691f+.31f*freeLight);
     }
    }break;
    case Eye: {
     c=a.tint*(.64f+.42f*s);
     c+=V(18,21,24)*sq(sat(n.y*.81f+.26f))*a.ao;
     c+=V(226)*powf(spec,129.f)*vis;
     c+=V(286)*powf(sat(dot(n,normalized(V(.396f,.215f,-1)))),397.f)*(.519f+.481f*a.glow);
     c+=V(136,143,153)*powf(sat(dot(n,normalized(V(-.414f,.161f,-1)))),241.f)*(.43f+.57f*a.glow);
     c+=V(14,15,18)*gauss((n.y+.277f)/.12f)*a.glow;
     if(bounce)c+=field.incident(2*n*ndotv-view)*V(35,37,43)*a.glow;
    }break;
    case Lid:{
     float key=sat(.09f+.93f*ndotl);
     float snow=.147f+.163f*sat(-n.y)+.073f*sat(-n.x);
     float ao=a.ao*(.87f+.13f*a.ao);
     c=a.tint*(snow+.971f*vis*powf(key,.49f))*ao;
     c+=V(43)*vis*powf(spec,17.f)*ao;
     c+=V(43,40,36)*rim*ao*(.31f+.71f*s);
     c*=.783f+.231f*step(-.17f,.273f,n.x);
     c+=V(143)*powf(spec,18.f)*a.glow;
    }break;
    case Pinna:{
     float translucent=.138f*step(-.09f,.3f,n.y)*a.glow;
     c=a.tint*((.15f+.079f*n.y+.12f*rim)*a.ao+.61f*s+translucent);
     c+=V(58,51,39)*vis*rim*a.glow+V(9,6,3)*a.ao+V(17,12,8)*a.glow*a.ao*step(.018f,.68f,n.y);
    }break;
    case Tusk: {
     float t=abs(a.glow)-1;
     bool near=a.glow<0;
     float facingSnow=step(.16f,-.69f,n.y);
     float facingSky=step(.24f,.87f,n.y);
     float arc=step(.21f,.36f,t)*step(.811f,.53f,t);
     float bottom=step(.195f,.396f,t)*step(.785f,.533f,t);
     float tip=step(.758f,.95f,t);
     float back=step(-.66f,.85f,-ndotl);
     float shadow=a.ao;
     // Broad bounce from bright snow below and red-brown light from fur.
     V under=lerp(V(.325f,.295f,.257f),V(.492f,.461f,.423f),facingSnow);
     under+=V(.143f,.18f,.22f)*facingSky;
     under+=V(.105f,.094f,.08f)*(1-ndotv);
     float key=vis*(.453f*facing+.111f*step(-.22f,.49f,ndotl));
     V direct=V(1.f,1.f,1.f)*key*shadow;
     float transmitted=(.115f+.21f*tip)*vis*sq(1-ndotv);
     if(near){
       // On the left arc snow and sunlight enter from opposite directions.
       float passage=(.122f+.232f*step(-.5f,.2f,ndotl))*vis*bottom;
       under+=V(.182f,.191f,.217f)*back;
       under+=V(.079f)*tip;
       direct+=V(1.f,1.02f,1.05f)*passage;
       transmitted+=.071f*step(.85f,.42f,t)*vis;
     }else{
       under+=V(.111f,.103f,.094f)*step(.26f,-.49f,n.y);
       under+=V(.232f,.224f,.208f)*step(.485f,.908f,t);
       direct*=.48f+.271f*step(.48f,.93f,t);
       direct*=1-.67f*arc*facingSky;
       transmitted+=.151f*facingSnow;
       under*=1-.13f*arc;
       under+=V(.053f,.032f,.021f)*arc;
     }
     c=a.tint*(under*(.56f+.44f*shadow)+direct+V(transmitted));
     c+=V(23)*powf(spec,31.f)*vis;
     c+=V(8,13,21)*(1-vis);
     c+=V(15,19,23)*rim*.7f;
     if(bounce){
       c*=.803f+.162f*freeLight+.063f*vis;
       c+=environment*V(29,26,24)*shadow;
     }
     if(!near){
       c*=1-.196f*step(.816f,.991f,t);
       float upper=step(-.02f,.617f,n.y+.19f*n.x);
       float root=step(.591f,.216f,t);
       c+=V(82,72,61)*root*upper*(.63f+.41f*vis);
       c+=V(39,32,28)*step(.299f,.73f,facingSnow)*root*(.37f+.63f*shadow);
       c*=1-.247f*arc*step(.062f,-.31f,n.y);
     }
     c*=1-.166f*step(.317f,.152f,t);
     if(near)c*=1-.147f*arc*step(.13f,.79f,ndotv);
     auto curve=[](float x){return x<212.f?x:212.f+42.f*(1-expf(-(x-212.f)/49.f));};
     c=V(curve(c.x),curve(c.y),curve(c.z));
    }break;
    case Sheath:
    case Trunk:{
     // A narrow solar key at a grazing angle, with cold skylight and snow
     // reflected in the left rim. The tip is flushed and translucent.
     V key=normalized(V(1,.476f,.516f));
     float positive=sat(dot(n,key));
     float slope=dot(a.envelope,key);
     float bright=step(-.09f,.417f,slope);
     float k=powf(positive,.432f)*vis;
     if(mat==Trunk)k=k*(.713f+.159f*bright)+.246f*bright*vis;
     float sky=sat(.36f+.63f*n.y-.12f*n.x);
     float ground=sat(.28f-.41f*n.y-.42f*n.x);
     float occlusion=a.ao*(.81f+.19f*a.ao);
     float sheen=powf(sat(dot(n,normalized(view+key))),19.f);
     V amb=V(.017f,.014f,.011f)+V(.085f,.087f,.09f)*sky+V(.088f,.078f,.069f)*ground;
     amb+=V(.077f,.097f,.109f)*step(-.34f,-.87f,n.x);
     float roll=sq(sat(.27f-n.y));
     c=a.tint*(amb+V(k*(.813f+.648f*step(1.169f,2.29f,a.p.y)))*(.76f+.24f*a.ao))*occlusion;
     c+=V(42,38,31)*sheen*vis*a.ao;
     c+=V(37,42,47)*rim*(.73f+.56f*k)*a.ao+V(1,1,2);
     c+=V(45,28,19)*a.glow*a.ao*(.86f-.31f*n.y);
     c+=V(23,23,23)*roll*a.ao;
     if(mat==Trunk){
       // Diffuse caustic from the ivory arcs beside the upper trunk.
       float caustic=gauss((a.p.y-2.08f)/.61f)*
                    sat(.106f+1.33f*abs(n.y)+.14f*n.x);
       c+=V(67,53,44)*caustic*sq(a.ao);
       c+=V(43,34,27)*step(.146f,.59f,n.x)*step(1.18f,1.97f,a.p.y)*(1-vis)*(.6f+.4f*n.y)*a.ao;
       float upper=step(1.21f,2.06f,a.p.y);
       c+=V(19,24,29)*step(-.25f,-.831f,n.x)*(1-upper)*a.ao;
       c+=V(34,32,29)*step(.067f,.592f,n.x)*(1-upper)*a.ao;
       c*=1-.566f*a.glow*step(.01f,.53f,ndotl);
       float far=step(13.1f,24.f,a.p.z);
       c*=1-far*.399f*step(-.058f,.449f,ndotl);
       c+=V(15,11,7)*far*a.ao*(1-.61f*s);
       c*=1-.311f*upper*step(.37f,-.139f,ndotl);
       c*=.786f+.249f*step(.026f,.453f,ndotl);
       c+=V(33,27,21)*bright*upper*a.ao;
       c*=1-.076f*upper*(1-bright);
       // Snowlight from below clears the convex lips of the wrinkles,
       // catching the front of the nasal ridge between the tusks.
       float roll=step(.068f,.782f,n.x+.221f*n.y);
       float frontal=gauss((a.envelope.x-.118f)/.237f)*step(.611f,.919f,-a.envelope.z);
       float glint=frontal*step(2.081f,2.74f,a.p.y)*step(3.366f,2.998f,a.p.y);
       float solar=glint*roll*(.753f+.437f*vis);
       c+=V(251,233,221)*solar*sq(a.ao);
       c+=V(94,84,73)*glint*step(.164f,.533f,n.y)*a.ao;
       float reflected=step(.131f,.71f,-n.y)*step(-.38f,.479f,n.x)*frontal;
       c+=V(63,55,48)*reflected*upper*sq(a.ao);
       float raked=step(.13f,.89f,n.x)*step(.124f,.511f,-n.y);
       c+=V(51,43,39)*raked*step(1.69f,2.38f,a.p.y)*a.ao;
       float shadowRim=step(.544f,.899f,a.envelope.x);
       c*=1-.582f*shadowRim*(.978f-.488f*upper);
       c*=1-.334f*(1-upper)*step(-.33f,.057f,n.x)*(1-a.glow);
       float lambert=step(.281f,.641f,n.y)*(.37f+.69f*step(-.27f,.48f,n.x));
       c+=V(107,92,81)*lambert*(1-upper)*a.ao*(.409f+.754f*step(.04f,.673f,a.envelope.x))*(1-a.glow);
       c+=V(68,59,51)*step(.282f,.763f,-n.y)*step(.01f,.391f,n.x)*(1-upper)*a.ao*(1-a.glow);
       c*=1-.27f*(1-upper)*step(.207f,-.119f,a.envelope.x)*(1-a.glow);
       c+=V(16,13,12)*step(-.29f,-.91f,n.x)*upper*a.ao;
       c+=V(7,4,3)*upper*step(.21f,-.579f,a.envelope.x)*a.ao;
       if(bounce){
         c*=.782f+.235f*freeLight+.041f*k;
         c+=environment*V(31,25,21)*(.24f+.76f*a.ao)*(.793f+.19f*upper);
       }
     }
    }break;
    case Sole:{
     c=a.tint*(.298f+.311f*sat(-n.y)+.565f*s)*a.ao;
     c+=V(12,8,6)*sat(-n.y)+V(18,12,8)*a.glow;
    }break;
    case Toe: {
      float sky=sat(.35f+.52f*n.y+.23f*n.x);
      float base=.274f+.391f*sky+.426f*sat(n.y+.221f);
      float edge=step(.154f,.523f,.769f*a.glow-.287f*n.y);
      c=a.tint*(a.ao*(base+.476f*s))+V(7)*s*powf(spec,11.f);
      V buff=a.tint*V(.881f,.709f,.484f)*(.639f+.393f*s)*(.871f+.177f*n.y)*(.727f+.273f*a.ao);
      c=lerp(c,buff,edge*(.431f+.557f*step(.51f,-.178f,n.y)));
    }break;
    case Orifice:c=a.tint;break;
    default: {
     float amb=(.152f+.063f*n.y+.091f*rim)*a.ao;
     float diffuse=s*(1.09f-.12f*max(0.f,-n.y))*(.26f+.74f*a.ao);
     c=a.tint*(amb+diffuse)*V(1.02f,1,1)+V(5,7,11)*a.ao;
     c+=V(34,36,40)*vis*powf(spec,11.f);
     c+=V(51,54,61)*rim*(.24f+.76f*s)*a.ao;
     if(mat==Trunk)c+=V(9,6,4)*a.ao*step(.35f,-.2f,ndotl);
    }
   }
   if(bounce&&mat!=Eye&&mat!=Trunk&&mat!=Tusk&&mat!=Orifice){
     float body=mat==Toe?.211f:.415f;
     c*=1-body*(1-freeLight)*(.829f-.351f*s);
     c+=environment*V(26,22,17)*(a.ao*.867f+.133f)*(1-.61f*s);
   }
   a.c=tone(c*screened+V(a.glow*(mat==Eye||mat==Toe||mat==Tusk?0:1)));
 }
 void draw(){
   if(getenv("COST"))fprintf(stderr,"Patches %zu, points %zu/%zu\n",patches.size(),vs.size(),vs.capacity());
   for(auto &p:patches)triangles(p,[&](const auto& a,const auto& b,const auto& c){
     sunFace(a.light,b.light,c.light);st.shadow(a.c,b.c,c.c);
   });
   bounce();
   bool exhaustive=std::getenv("ALL_SAMPLES");
   // The body has substantially more surface samples than the camera sees.
   // All triangles participate in the shadows and diffuse integration.
   // Shade a vertex for the sensor only when the first visible triangle
   // touches it. That preserves the original interpolation at every sample.
   vector<uint8_t> used(vs.size(),0);
   for(auto &p:patches){
     if(exhaustive){
       for(int i=p.begin;i<=p.id(p.nu,p.nv);i++)shade(vs[i],p.mat);
       triangles(p,[&](const auto& a,const auto& b,const auto& c){
         st.triangle(a.tex,b.tex,c.tex,a.c,b.c,c.c);
       });
       continue;
     }
     auto evaluate=[&](SurfaceSample& point){
        uint8_t& flag=used[&point-vs.data()];
        if(!flag){shade(point,p.mat);flag=1;}
     };
     triangles(p,[&](SurfaceSample& qa,SurfaceSample& qb,SurfaceSample& qc){
       auto a=qa.tex,b=qb.tex,c=qc.tex;
       bool ready=false;
       Stage::raster(st.animal.w,st.animal.h,a,b,c,[&](int x,int y,float u,float v){
         float z=a.z+(b.z-a.z)*u+(c.z-a.z)*v;
         Pixel& pix=st.animal(x,y);
         if(z>=pix.z)return;
         if(!ready){evaluate(qa);evaluate(qb);evaluate(qc);ready=true;}
         pix=Pixel(qa.c+(qb.c-qa.c)*u+(qc.c-qa.c)*v,z);
       });
     });
   }
 }
 struct Root {V p,n,c;float ao;};
 Root root(Batch b,float u,float v)const{
   float x=sat(u)*(b.nu-.0001f),y=sat(v)*(b.nv-.0001f);int i=(int)x,j=(int)y;
   float w=x-i,h=y-j;
   auto &a=vs[b.id(i,j)],&d=vs[b.id(i+1,j+1)],&e=vs[w>=h?b.id(i+1,j):b.id(i,j+1)];
   float r=1-max(w,h),s=min(w,h),t=1-r-s;
   return {a.p*r+d.p*s+e.p*t,normalized(a.n*r+d.n*s+e.n*t),a.tint*r+d.tint*s+e.tint*t,
     a.ao*r+d.ao*s+e.ao*t};
 }
};
