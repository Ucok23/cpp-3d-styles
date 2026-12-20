#pragma once
#include "alpine.h"

// Three trajectories of helical growth in the rigid cranial frame.
// Right and left teeth differ in length, outward turn and tip wear.
namespace Dentine {
inline V axis(int animal,float side,float t){
  bool right=side>0;
  if(animal==2){
    if(right)return spline<V>(t*7,{{.217f,1.702f,-.356f},{.32f,1.983f,-.547f},
       {.518f,2.301f,-.916f},{.648f,2.584f,-1.389f},{.69f,2.689f,-1.869f},
       {.574f,2.626f,-2.302f},{.444f,2.487f,-2.652f},{.315f,2.274f,-2.923f}});
    return spline<V>(t*7,{{-.217f,1.69f,-.352f},{-.327f,1.919f,-.733f},
       {-.448f,2.254f,-1.225f},{-.592f,2.449f,-1.664f},{-.816f,2.34f,-2.101f},
       {-.969f,2.074f,-2.361f},{-1.022f,1.762f,-2.544f},{-.918f,1.403f,-2.688f}});
  }
  V k=spline<V>(t*7,{{.289f,1.69f,-.372f},{.417f,2.019f,-.679f},{.675f,2.444f,-1.14f},
      {1.039f,2.663f,-1.493f},{1.333f,2.512f,-1.758f},{1.427f,2.112f,-1.982f},
      {1.361f,1.748f,-2.142f},{1.209f,1.529f,-2.302f}});
  float weight=step(.03f,.86f,t);
  k.x*=.942f*side;
  k.y+=side*(.074f*weight+.113f*step(.562f,1.f,t));
  if(animal==0){
    // The flatter lower arc of the left tusk turns more steeply at its
    // free end. The right tooth hooks farther outwards as it wears.
    V arc=right?V(-.001f,0,.005f):V(.008f,-.017f,-.005f);
    V hook=right?V(.016f,-.011f,.029f):V(-.01f,.016f,-.009f);
    k+=arc*(step(.125f,.436f,t)*step(.831f,.524f,t))+hook*step(.617f,.989f,t);
    k.x+=.109f*step(.615f,1.f,t);
    if(right)k.x+=.04f*step(.44f,1.f,t);
    k.y+=.035f*weight+(right?.018f:-.161f)*step(.49f,1.f,t);
    if(right)k.y+=.087f*step(.15f,.48f,t)*step(.979f,.54f,t);
    else {
      k.y+=.016f*step(.15f,.41f,t);
      k.z-=.17f*step(.47f,.94f,t);
    }
  }else{
    k.x*=right?1.067f:1.189f;
    k.y+=weight*(right?-.087f:-.048f);
    k.y-=step(.49f,1.f,t)*(right?.058f:.073f);
    if(!right)k.x-=.124f*step(.436f,.923f,t);
  }
  k.y+=.105f*weight+.102f*step(.48f,.97f,t);
  return k;
}
inline float radius(float t,float side,int animal){
  float r=path(t,{{0,.089f},{.132f,.091f},{.235f,.103f},{.366f,.114f},
             {.486f,.123f},{.697f,.108f},{.824f,.096f},{.916f,.076f},
             {.97f,.052f},{.987f,.039f},{1,.03f}});
  if(side>0)r*=.914f+.147f*step(.84f,.97f,t);
  r*=animal==0?1.f:animal==1?.927f:.826f;
  r*=safeSqrt(1-sq(sat((t-.978f)/.022f)));
  return r;
}
}
