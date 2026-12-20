#pragma once
#include "sea.hpp"
// Billows leaving the lip, impact sheets and airborne drops share the same
// gravity. The emitter, initial velocity and lifetime belong to a particle's
// birth time. A view from a different frame sees it continue along its arc.
struct Spindrift{
 Buffer &buf;
 const Camera& cam;
 const CoastDistance& coast;
 const Surge& response;
 float t;
 void ball(V p,float radius,V c,float opacity){
  V q=cam.project(p);
  if(q.z<10||p.z<-.6f)return;
  float r=radius*cam.f/q.z;
  if(q.x<-r||q.x>=cam.w+r||q.y<-r||q.y>=cam.h+r)return;
  if(r<.9f)opacity*=r/.9f,r=.9f;
  buf.splat(q.x,q.y,q.z-radius*.42f,r,c,sat(opacity));
 }
 void lip(){
  constexpr float rate=21.f,pitch=.58f;
  int end=int(floorf(t*rate));
  for(int j=end-31;j<=end;j++){
   for(int i=90;i<550;i++){
    Dice dice{1283u*u32(i)+29361493u*u32(j)};
    float a=(i+dice.pick())*pitch;
    float birth=(j+dice.pick())/rate;
    float age=t-birth;
    float turnover=birth-crestTime(a);
    if(age<=0||turnover<-.17f)continue;
    float group=.6f*fb(a*.20f,birth*.83f,3)+.34f*N(a*.49f,birth*1.49f);
    float energetic=sat(.49f+1.09f*group+.24f*sinf(a*.136f+birth*.81f));
    float release=S(-.13f,.69f,turnover)*gate(a,76,256,55);
    float energy=release*(.35f+.65f*energetic);
    if(energy<.048f||dice.pick()>.39f+.6f*energy)continue;
    float phase=phaseAt(a,birth);
    V seed=spanWave*a+normalWave*(phase+dice.range(-1.26f,.18f));
    Wave lip=surface(seed,birth,coast);
    V start=lip.at;
    float speed=11.36f-.58f*birth;
    float push=speed+dice.range(-1.73f,2.87f);
    float rise=energy*dice.range(2.51f,5.58f);
    V initial=normalWave*push+spanWave*dice.range(-1.36f,1.36f)+up*rise;
    V center=start+initial*age-up*(4.905f*age*age);
    float opacity=energy*gate(age,.15f,.68f,.44f)*S(-.09f,.16f,age);
    float radius=dice.range(.19f,.47f)+age*.57f;
    V pale=mix(V(149,190,222),V(253,248,238),sat(.53f+.57f*group+dice.range(-.15f,.2f)));
    ball(center,radius*1.31f,pale,opacity*.14f);
    for(int b=0;b<6;b++){
     V dispersion=V(dice.range(-1,1),dice.range(-1,1),dice.range(-1,1));
     V p=center+dispersion*(radius*.66f);
     float intensity=opacity*dice.range(.33f,.74f);
     if(b<4){
      ball(p,radius*dice.range(.39f,.83f),pale+V(dice.range(-14,11)),intensity);
     }else{
      p+=dispersion*age*.93f;
      ball(p,dice.range(.018f,.12f),pale+V(21),intensity);
     }
    }
   }
  }
 }
 void shoreBreak(){
  // A much shorter breaker crosses the western shallows behind the main
  // crest. Its leading edge crumbles after meeting the outgoing current.
  if(t<1.f)return;
  int last=int(floorf(t*29));
  for(int j=last-31;j<=last;j++){
   for(int k=0;k<117;k++){
    Dice rng{u32(j)*33285833u+k*157157u};
    float birth=(j+rng.pick())/29;
    float a=t-birth;
    if(a<0)continue;
    float along=122.6f+(k-58+rng.pick())*.41f;
    float phase=shelfPhase(along,birth);
    V p=spanWave*along+normalWave*(phase+rng.range(-1.89f,.51f));
    Wave wave=surface(p,birth,coast);
    float energy=shelfChurn(along,birth)*(1-.58f*S(5.1f,8.14f,birth));
    float velocity=1.28f+12.6f*expf(-.63f*max(.0f,birth-2.79f));
    V speed=normalWave*velocity+V(rng.range(-1.37f,.94f),rng.range(-.99f,.87f),energy*rng.range(1.27f,3.31f));
    V center=wave.at+speed*a-up*(4.9f*a*a);
    float opacity=energy*gate(a,.14f,.42f,.31f);
    V c=mix(V(114,156,178),V(231,241,249),rng.pick());
    ball(center,.17f+.48f*a,c,.47f*opacity);
    ball(center+V(.12f,.09f,0),rng.range(.06f,.22f),c,opacity*.71f);
   }
  }
 }
 void impact(){
  for(const Impact& f:response.sprays){
   float a=t-f.when;
   if(a<0||a>1.59f)continue;
   V p=f.origin+f.velocity*a-up*(4.905f*a*a);
   V screen=cam.project(p);
   if(p.z<-.24f||screen.x<-60||screen.x>buf.w+60||screen.y<-60||screen.y>buf.h+60)continue;
   float shade=S(11,56,f.origin.x)*.41f+.41f;
   float fade=S(-.06f,.17f,a)*S(1.42f,.59f,a)*f.intensity;
   V milky=mix(V(110,156,197),V(242,244,247),shade);
   Dice dice{f.seed+909};
   float radius=(.20f+.39f*a)*dice.range(.74f,1.28f);
   ball(p,radius,milky,fade*.24f);
   for(int i=0;i<11;++i){
    V v=V(dice.range(-1,1),dice.range(-1,1),dice.range(-1,1));
    V q=p+v*(.14f+a*.73f);
    V c=milky+V(dice.range(-16,29));
    float r=i<4?radius*dice.range(.2f,.47f):dice.range(.025f,.112f);
    ball(q,r,c,fade*dice.range(.19f,.73f));
   }
  }
 }
};
void wetFaces(Buffer& frame,const Camera& cam,const Surge& r,float t){
 for(int y=frame.h/3;y<frame.h;y++)for(int x=0;x<frame.w;x++){
  int k=y*frame.w+x;
  if(frame.material[k]>=254||frame.depth[k]>415)continue;
  V p=cam.o+cam.ray(x,y)*frame.depth[k];
  if(p.z>5.97f)continue;
  Backwash b=r.get(p.x,p.y);
  V &c=frame.color[k];
  if(b.soak>.02f){
   float chains=N(3.8f*p.x+1.45f*p.y,1.17f*p.z+3.26f*t);
   float run=fb(V(1.4f*p.x,p.y*1.18f,.42f*p.z+2.13f*t),3);
   float dripping=S(-.13f,.7f,run+.36f*chains);
   c=mix(c,c*.41f+V(4,10,17)*dripping,.91f*b.soak);
   float strike=spot(p,83,180,15,12)*S(.82f,.13f,t);
   c=mix(c,V(220,224,230),sat(strike*(.56f+.49f*run+.34f*dripping)));
   float wetEdge=S(.11f,.91f,b.foam+run*.45f+.16f*chains)*b.soak;
   float spit=S(.89f,.23f,p.z-b.rise-.23f*chains-.29f*run);
   c=mix(c,V(155,192,224),sat((.84f*spit+.13f*dripping)*wetEdge));
  }
 }
}
