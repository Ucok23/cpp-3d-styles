#pragma once
#include "core.hpp"
// Three incident terms are summed in linear light. Reflectance is specified
// by its appearance on a reference surface at noon. The soft toe leaves a
// little colour in the deepest occlusion without clipping nearby detail.
inline V energy(V c){
    c=V(max(0.f,c.x),max(0.f,c.y),max(0.f,c.z));
    return c*c*(1.f/65025.f);
}
// Inverse of the film response. Leave headroom for glints above white.
inline V irradiance(V c){
    c=V(clamp(c.x,0.f,432.f),clamp(c.y,0.f,432.f),clamp(c.z,0.f,432.f));
    return c*(c+V(30.022f))*(1.f/(269.6f*269.6f));
}
inline V record(V e){
    V r{sqrtf(max(0.f,e.x)+.0031f),sqrtf(max(0.f,e.y)+.0031f),sqrtf(max(0.f,e.z)+.0031f)};
    return (r-V(.05567764f))*269.6f;
}
inline V illuminate(V reflectance,float sun,float sky,float bounce){
    V incident=V(1.013f,.977f,.938f)*sun+V(.018f,.027f,.054f)*sky+V(.055f,.039f,.025f)*bounce;
    return record(energy(reflectance)*incident);
}
// Cosine-weighted horizon loss on the irregular cut. Use the terrain's
// actual geometry at eight bearings, from the ground foot to the far
// bank. Only needed once for a given construction of the pass.
struct SkyField {
    static constexpr int density=4,W=324,H=1748;
    vector<float> openness;
    SkyField():openness(W*H,.96f){}
    template<typename Surface>
    void build(Surface surface){
        vector<float> y(W*H);
        for(int k=0;k<H;k++)for(int i=0;i<W;i++)
            y[k*W+i]=surface(float(i)/density-34.f,float(k)/density-12.f);
        for(int k=0;k<H;k++)for(int i=0;i<W;i++){
            float obscured=0;
            for(int side=0;side<8;side++){
                int dx=int(roundf(cosf(side*pi*.25f))),dz=int(roundf(sinf(side*pi*.25f)));
                float s=sqrtf(float(dx*dx+dz*dz))/density;
                float skyline=0;
                for(int r:{2,5,11,24,49,99}){
                    int x=i+dx*r,z=k+dz*r;
                    if(unsigned(x)>=W||unsigned(z)>=H)break;
                    skyline=max(skyline,(y[z*W+x]-y[k*W+i]-.07f)/(s*r));
                }
                obscured+=sq(skyline)/(1.f+sq(skyline));
            }
            openness[k*W+i]=1.f-obscured*.125f;
        }
    }
    float operator()(float x,float s)const{
        float u=(x+34.f)*density,v=(s+12.f)*density;
        int i=int(u),j=int(v);
        if(unsigned(i)>=W-1||unsigned(j)>=H-1)return .87f;
        auto p=&openness[i+j*W];
        return mix(mix(p[0],p[1],u-i),mix(p[W],p[W+1],u-i),v-j);
    }
} skylight;
