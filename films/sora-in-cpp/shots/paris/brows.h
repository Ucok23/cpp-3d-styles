#pragma once
#include "portrait.h"
namespace face {
inline void brows(Model&m){
 Rand r(0x8af0163);
 for(bool far:{false,true}){
  // Aged, sparse at the temple, broader over the medial brow ridge.
  int count=far?1296:2372;
  for(int h=0;h<count;h++){
   float u=r.u();
   float x=far?(630+66*u):(467+111*u);
   float y=far?(130+18*sq((x-681)/44)):(131+.0041f*sq(x-539));
   float center=far?bell((x-673)/21):bell((x-530)/42);
   if(r.u()>.34f+.68f*center)continue;
   float plume=r.normal()*(6.71f+2.39f*center);
   bool stray=h%34==0;
   y+=plume+noise(x*.073f,u*38,7u)*1.7f+1.83f*sinf(x*.11f);
   float touch=(stray?1.46f:1.f)*(.77f+.4f*center);
   float len=r.range(6,16)*touch;
   float dir=(far?1.f:-1.f)*len;
   float tall=smooth(far?673:530,far?643:579,x);
   float up=r.range(-9.95f,1.58f)-5.72f*tall;
   float curl=r.range(3,11)*touch,depth=r.range(1.1f,4.f);
   float colour=r.u();
   V c=mix(V(9,4,5),far?V(64,28,12):V(41,24,19),colour);
   if(r.u()<.062f)c=far?V(137,91,57):V(101,82,68);
   if(stray)c=far?V(148,101,68):V(31,20,17);
   float wave=r.range(0,tau);
   m.filament(8,c,r.range(.31f,.86f),r.range(.47f,.89f),[&](float t){
    float xx=x+dir*t*(1-.55f*tall)+1.1f*sinf(t*6+wave);
    float yy=y+up*t+sq(t)*curl+.81f*sinf(7*t+wave);
    return V{xx,yy,skull(xx,yy)+depth+2.4f*t+2.5f*sinf(pi*t)};
   });
  }
 }
}
}
