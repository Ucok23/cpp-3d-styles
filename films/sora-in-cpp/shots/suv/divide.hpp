#pragma once
#include "shot.hpp"

// High back wall above the switchback. The road turns back underneath
// this buttress. The stand at its top is across the ravine, well behind
// the road-cut pines.
namespace Divide {
inline float arc(float x){
    return window(-162.f,-136.f,-34.f,16.f,x);
}
inline float ridge(float x){
    float low=-16.51f+.268f*(x+137.f);
    float seat=window(-119.f,-101.f,-91.f,-75.f,x);
    return low+2.41f*noise(x*.123f,4.129f)+4.17f*noise(x*.057f,59)+1.94f*seat;
}
inline float cross(float x){return 412.f+noise(x*.084f,51.f)*8.2f+2.5f*noise(x*.16f,13);}
}
