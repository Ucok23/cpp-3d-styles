#pragma once
#include "powder.h"
#include "valley.h"
#include "tracks.h"
struct Renderer{
 bool solo=std::getenv("SOLO"),skipGroom=std::getenv("NO_FUR");
 bool noLand=std::getenv("NO_LAND"),noPowder=std::getenv("NO_CLOUD");
 int samples;
 Landscape valley;
 Image canvas;
 Grid depth;
 Renderer(int aa):samples(aa),valley(noLand),canvas(W,H),depth(W,H){}
 void ground(const Camera& cam,const Stage& s){
   for(int y=602;y<1056;y++)for(int x=0;x<W;x++){
    float zd=depth(x,y);
    if(zd>76.f)continue;
    V surface=cam.point(x,y,zd);
    V trace=s.onGround(surface);
    float u=trace.x,v=trace.y;
    float horizon=clip(trace.z*focal/zd,-39.f,62.f);
    if(v<1||v>=s.cast.h-1)continue;
    float inLight=0;
    int w=0;
    float fade=0;
    for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
      float dx=u+i*1.98f,dy=v+j*1.36f;
      float q=s.cast.interp(dx,dy);
      float fibre=s.woolCast.interp(dx,dy);
      w++;inLight+=q>0?1:fibre/(1+fibre);
      fade+=step(.04f,1.72f,q);
    }
    float a=inLight/w;
    a*=.69f+.31f*sat(fade/w+.11f);
    float occ=s.contact.interp(x,y-536+.46f*horizon);
    if(a>0||occ>0){
     V col=canvas(x,y);
     float penumbra=step(247.f,130.f,lum(col));
     // Direct sun disappears in the shadow, while sky still lights
     // the rims of grains above the local snow horizon. Nearby bright
     // crests partly relight each other over the dark cores of old ruts.
     float top=step(-.093f,.137f,surface.y);
     float exposure=step(.093f,.831f,top+.143f*ns(surface.x*12.1f,zd*10.3f));
     V rim=V(.226f,.223f,.201f)*exposure;
     V tint=V(.296f,.353f,.437f)+rim+V(.086f,.056f,.039f)*penumbra;
     col=lerp(col,col*tint,(.884f+.093f*penumbra)*a);
     col*=1-.845f*occ;
     canvas(x,y)=col;
    }
   }
 }
 float zGuide(const Camera& cam,int x,int y)const{
   float z=depth(x,y);
   if(z>120.f)return 0;
   return clip(eye*focal/z-(y-cam.horizon),-11.f,18.f);
 }
 void place(const Stage&s){
   for(int y=s.y0;y<s.y1;y++)for(int x=s.x0;x<s.x1;x++){
     V sum(0);float nearest=depth(x,y);
     for(int sy=0;sy<s.aa;sy++)for(int sx=0;sx<s.aa;sx++){
       auto &px=s.animal((x-s.x0)*s.aa+sx,(y-s.y0)*s.aa+sy);
       if(px.z<depth(x,y)&&px.z<9000){
         float veil=step(12.f,51.f,px.z)*.092f;
         V subject=lerp(px.c,V(157,172,191)*px.alpha,veil);
         sum+=subject+canvas(x,y)*(1-px.alpha);
         if(px.alpha>.095f)nearest=min(nearest,px.z);
       }
       else sum+=canvas(x,y);
     }
     canvas(x,y)=sum/(s.aa*s.aa);
     depth(x,y)=nearest;
   }
 }
 void optics(int frame,bool sampled=false){
   // Keep just the preceding sensor line. A full second image is
   // unnecessary for this small point-spread kernel.
   vector<V> previous(W),current(W);
   std::copy_n(&canvas(0,1),W,previous.data());
   for(int y=2;y<H-2;y++){
     std::copy_n(&canvas(0,y),W,current.data());
     auto *next=&canvas(0,y+1);
     for(int x=2;x<W-2;x++){
       float z=depth(x,y);
       float blur=(z<55.f&&x>X0&&x<X1&&y<Y1)?(sampled?.58f:.68f):.14f;
       V b=(current[x-1]+current[x+1]+previous[x]+next[x])*.25f;
       V d=(next[x-1]+previous[x-1]+next[x+1]+previous[x+1])*.25f;
       V c=lerp(current[x],lerp(b,d,.31f),blur);
       if(!sampled)c+=V((rand2(x,y,frame)-.5f)*1.9f);
       canvas(x,y)=tone(c);
     }
     std::swap(previous,current);
   }
 }
 void expose(float frame,V pupil={},V sensor={},bool sampled=false){
   Camera cam(frame);
   cam.pupil=pupil;cam.sensor=sensor;
   Pose a(cam,0),b(cam,1),c(cam,2);
   cam.focus=a.crown.z-.72f;
   valley.expose(cam,canvas,depth);
   if(noLand)depth.fill(10000);
   Stage s(cam,samples);
   if(!solo){Beast(c,s).draw(!skipGroom);Beast(b,s).draw(!skipGroom);}
   Beast(a,s).draw(!skipGroom);
   if(!noLand)SnowContact(cam).track(valley,canvas,depth);
   ground(cam,s);
   if(!noPowder)Powder(cam).apply(canvas,depth,s,a,b,c);
   place(s);
   if(!noPowder)SnowContact(cam,&s).flurries(canvas,depth);
   optics(int(frame+.5f),sampled);
 }
 // Integrate three independent times and three samples on the pupil. The
 // pupil has a 7.2 mm diameter and a 48 mm focal length. The motion integral
 // spans a 164 degree shutter, with Gauss-Legendre nodes in time. The view
 // is resynthesised in full at each node, including strand shadows, footprints
 // and turbulent volumes. Integrate light before applying the output curve.
 static inline float linear(float x){
   x/=255.f;
   return x<=.04045f?x/12.92f:powf((x+.055f)/1.055f,2.4f);
 }
 static inline float encode(float l){
   float s=l<=.0031308f?12.92f*l:1.055f*powf(l,1/2.4f)-.055f;
   return s*255.f;
 }
 void filmFrame(int f,int temporal=3){
   if(temporal<=1){expose(f);return;}
   static const float nodes[3]={-.77459667f,0,.77459667f};
   static const float weights[3]={5/18.f,8/18.f,5/18.f};
   static const V pupil[3]={{-.00286f,-.00084f,0},{.00028f,.00211f,0},{.002412f,-.002536f,0}};
   static const V offset[3]={{.127f,-.146f,0},{-.134f,.0275f,0},{.0874f,.102f,0}};
   Image exposure(W,H);
   for(int j=0;j<3;j++){
     expose(f+nodes[j]*(164.f/720),pupil[j],offset[j],true);
     for(int i=0;i<W*H;i++){
       V c=canvas.data[i];
       exposure.data[i]+=V(linear(c.x),linear(c.y),linear(c.z))*weights[j];
     }
   }
   for(int y=0;y<H;y++)for(int x=0;x<W;x++){
      V c=exposure(x,y);
      float grain=(rand2(x,y,f)-.5f)*1.77f;
      canvas(x,y)=tone(V(encode(c.x),encode(c.y),encode(c.z))+V(grain));
   }
 }

};
