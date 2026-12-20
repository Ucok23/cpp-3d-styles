#pragma once
#include "raster.hpp"
namespace wake {
// A soap cap is a flattened sphere in a frame tangent to the moving
// liquid. Analytic intersections preserve the glints at macro scale.
struct Pearls {
 const Stage& stage;
 int w,h;
 vector<Env>& out;
 float zoom,early;
 Pearls(const Stage& s,int width,int height,vector<Env>& pixels):
    stage(s),w(width),h(height),out(pixels),zoom(s.zoom),early(step(3.9f,1.78f,s.t)){}
 #include "jets.hpp"
 void cap(V center,float r,float c,V normal,float density,float tone){
  V s=view(center),n=view(normal);
  float extent=1.23f*r;
  int x0=max(0,int((s.x-extent)*zoom)),x1=min(w-1,int((s.x+extent)*zoom));
  int y0=max(0,int((s.y-extent)*zoom)),y1=min(h-1,int((s.y+extent)*zoom));
  if(x0>x1||y0>y1)return;
  float stretch=1.f/(c*c)-1.f;
  float A=1.f+stretch*n.z*n.z;
  float alpha=clamp((r*zoom-.21f)*1.36f)*density;
  for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
   auto& dst=out[y*w+x];
   if(dst.z>s.z+1.41f*r||dst.z<s.z-9*r-2)continue;
   float X=((x+.5f)/zoom-s.x)/r,Y=((y+.5f)/zoom-s.y)/r;
   float u=n.x*X+n.y*Y;
   float halfB=stretch*n.z*u;
   float D=halfB*halfB-A*(X*X+Y*Y+stretch*u*u-1.f);
   if(D<0){
    float shade=step(-.48f,.03f,D)*step(-.59f,.41f,X*.87f+Y*.52f);
    dst.c*=1-.137f*shade*alpha;
    continue;
   }
   float z=(sqrt(D)-halfB)/A;
   float height=u+n.z*z;
   if(height<-.02f)continue;
   float depth=s.z+z*r;
   if(depth<dst.z-.56f)continue;
   V m=unit(unview(V(X,Y,z)+n*(stretch*height)));
   float grain=waveNoise(center.x*1.47f+X*3,center.z*1.31f+Y*3);
   m=unit(m+V(.033f*grain,.025f*grain,.051f*grain));
   V q=reflected(m);
   float a=clamp(dot(m,eye));
   float rim=step(.5f,.03f,a);
   float sun=clamp(.36f+.78f*dot(m,key));
   float bright=step(.11f,.73f,q.y)*step(.45f,-.39f,q.z);
   float sharp=eighth(eighth(clamp(dot(m,halfKey))));
   // The thin membrane transmits the dark cavity underneath. At macro
   // scale the bright window and occluded cavity occupy opposite sides.
   float cavity=clamp(.34f+.48f*tone+.15f*early+.24f*step(1.3f,5.4f,r));
   V caramel=mix(V(28,11,4),V(163,98,41),.17f+.74f*sun);
   V tint=dst.c*(.67f+.29f*sun);
   V c=mix(tint,caramel,cavity*(.56f+.32f*step(.94f,.28f,sun)));
   c*=.72f+.28f*a;
   c+=V(82,87,92)*bright+V(273,252,218)*sharp+V(77,68,61)*rim;
   c=mix(c,V(246,241,232),step(.81f,.99f,q.y)*sun*.8f);
   c*=1-.24f*step(.24f,.0f,height);
   dst.c=mix(dst.c,capped(c),alpha*step(-.025f,.067f,height));
   dst.z=mix(dst.z,max(depth,dst.z),alpha);
   dst.foam=max(dst.foam,alpha);
  }
 }
 template<class Surface,class Drift>void advected(const Surface& surf,const Drift& wash){
  for(const auto& e:wash.birth){
   float age=e.age/e.life;
   float a=step(.02f,.16f,e.age)*step(1,.66f,age);
   if(a<.01f)continue;
   float r=e.radius*(.05f+.26f*sq(uniform(e.id+13)))*(.68f+.94f*age);
   if(r*zoom<.27f)continue;
   auto bubbleAt=[&](V p,float radius,float tone){
    p+=e.speed*(stage.t-roundf(stage.t*30)/30.f);
    float x=p.x,z=p.z*se;
    if(x<0||x>=sw)return;
    int ix=clamp(int(x*zoom),0,w-1);
    auto q=surf.eval(x,z,surf.waves[ix+1]);
    float y=z-ce*q.h;
    if(y<0||y>=sh||q.breaker>.87f)return;
    int iy=clamp(int(y*zoom),0,h-1);
    auto& dst=out[iy*w+ix];
    V center(x,q.h,p.z);
    if(dst.n.y<.18f||fabs(view(center).z-dst.z)>3*radius+2)return;
    cap(center,radius,.26f+.43f*tone,dst.n,a*step(.05f,.39f,q.foam),tone);
   };
   bubbleAt(e.center,r,uniform(e.id+27));
   if(r<1.62f)continue;
   for(int j=1;j<4;j++){
    float angle=uniform(e.id+j*1531)*6.28f;
    float radius=r*(.18f+.26f*uniform(e.id+231*j));
    V offset(cosf(angle),0,sinf(angle));
    bubbleAt(e.center+offset*(r+1.36f*radius),radius,uniform(e.id+42*j));
   }
  }
 }
 template<class Surface>void draw(const Surface& surf,float spacing,int seed){
  float t=stage.t,scroll=t*18.3f;
  int x0=int(floorf((scroll-28)/spacing));
  int x1=int(ceilf((scroll+sw+28)/spacing));
  int y0=int(floorf((-34-t*5)/spacing/.56f));
  int y1=int(ceilf((400-t*5)/spacing/.56f));
  for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
   unsigned id=hash32(i*153731u+j*475887u+seed);
   float ax=spacing*(i+uniform(id+35));
   float az=.56f*spacing*(j+uniform(id+96));
   float x=ax-scroll+11*noise(ax*.017f,az*.026f+.23f*t)+5*noise(ax*.038f+t*.31f,az*.055f);
   if(x<0||x>=sw)continue;
   float z=az+t*5+5*noise(.022f*ax+.29f*t,.052f*az)+1.7f*sinf(.065f*ax+.036f*az+1.3f*t);
   float cluster=noise(.053f*ax,.07f*az)+.62f*noise(.123f*ax,.18f*az);
   float r=(.061f+.312f*sq(uniform(id+5)))*spacing*(.91f+.33f*cluster);
   r*=1+.36f*early;
   if(r*zoom<.25f)continue;
   int ix=clamp(int(x*zoom),0,w-1);
   auto e=surf.eval(x,z,surf.waves[ix+1]);
   float field=cluster+.09f+.48f*early;
   float pop=step(-.36f,.72f,field+1.57f*uniform(id+55)-.66f);
   float alpha=step(.16f,.77f,e.foam)*pop;
   if(spacing>19)alpha*=step(.12f,.83f,field+.16f*early-.15f)*(.71f+.25f*early);
   if(spacing<5)alpha*=.67f;
   alpha*=1-step(.19f,.69f,e.breaker);
   if(alpha<.02f)continue;
   float y=z-ce*e.h;
   if(y<0||y>=sh)continue;
   int iy=int(y*zoom);
   auto& liquid=out[iy*w+ix];
   if(liquid.n.y<.22f)continue;
   V p(x,e.h,z/se);
   if(abs(view(p).z-liquid.z)>4*r+2)continue;
   float shape=.26f+.41f*uniform(id+37);
   cap(p,r,shape,liquid.n,alpha,.12f+.87f*uniform(id+54));
  }
 }
};
} // namespace wake
