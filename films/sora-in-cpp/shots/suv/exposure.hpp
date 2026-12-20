#pragma once
#include "talus.hpp"
#include "optics.hpp"
#include "verge.hpp"

// Keep time continuous through the shutter. A short global exposure follows
// the painted roofline, with a fixed focus near the rear door. The positions
// form a rotated stratified pattern on the sensor and a disk at the pupil.
struct Take {
    int w,h,aa,samples;
    Landscape landscape;
    Talus talus;
    Forest forest;
    Ridge ridge;
    Verge verge;
    Optics lens;
    Take(int width,int quality):w(width),h(width*9/16),aa(quality<3?quality:1),
        samples(quality<3?1:quality),lens(w,h,aa){}
    Shot shoot(int frame,vector<unsigned char>& output){
        float middle=frame*(1.f/30.f);
        float shutter=.0134f;
        float half=shutter*.5f/samples;
        float focus=790.f/pose(middle).k;
        for(int i=0;i<samples;i++){
            float fraction=(i+.5f)/samples-.5f;
            Shot sh(middle+shutter*fraction,w*aa,h*aa);
            if(samples>1){
                int jump=samples==4?3:samples==6?5:samples==8?5:7;
                int ix=(jump*i+1)%samples;
                int iy=((samples==6?3*i+i/2:i)+(samples/2))%samples;
                float x=(ix+.5f)/samples-.5f;
                float y=(iy+.5f)/samples-.5f;
                if(samples==4){
                    static constexpr float dx[]={-.375f,.375f,.125f,-.125f};
                    static constexpr float dy[]={-.125f,.125f,-.375f,.375f};
                    x=dx[i];y=dy[i];
                }
                float a=tau*frac(.61803398875f*i+.159f);
                float r=.00314f*sqrtf((ix+.5f)/samples);
                sh.cam.aperture(x,y,r*cosf(a),r*sinf(a),focus);
            }
            Buffer g(sh.cam.w,sh.cam.h);
            Truck truck(sh,g);truck.render();
            landscape.project(sh,g);talus.render(sh,g);
#ifndef ISOLATE
            forest.render(sh,g);ridge.render(sh,g);verge.render(sh,g);
#endif
            lens.shade(sh,g,truck);
            lens.expose(sh,truck,half,samples,i);
        }
        lens.finish(output,frame);
        return Shot(middle,w*aa,h*aa);
    }
};
