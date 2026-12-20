#pragma once
#include "ground.hpp"
// A wooded spur opposite the approach. The folds on this face are not
// parallel to the road. The rock dips beneath the cut near the switchback.
struct WesternSpur {
    static V face(float x,float z){
        float rounded=expf(-sq((x+3.f)/30.f)-sq((z-116.f)/61.f));
        float west=step(-14.f,-57.f,x);
        float mist=fbm(.042f*x,.039f*z,5,.52f);
        float bedding=fbm(.126f*x+.068f*z,.084f*z,4);
        float gully=step(17.f,46.f,x);
        float surface=-23.f+rounded*18.3f+west*(21.f+.092f*z);
        surface+=step(91.f,128.f,z)*7.9f*step(46.f,17.f,x);
        surface+=mist*10.2f+bedding*3.4f;
        surface-=step(159.f,194.f,z)*43.f+gully*13.f;
        surface-=step(81.f,44.f,z)*step(-4.f,21.f,x)*7.4f;
        return {x,surface,z};
    }
};
