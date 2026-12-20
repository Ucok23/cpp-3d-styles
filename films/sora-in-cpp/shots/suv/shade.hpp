#pragma once
#include "core.hpp"
// Solar footprints for distant vegetation. The contact layer of each
// shrub attenuates the underlying cut, preventing suspended silhouettes.
struct ShadeMap {
    static constexpr int w=1440,h=6900;
    vector<unsigned char> data;
    ShadeMap():data(w*h,0){}
    void stamp(float x,float s,float r,float k){
        float X=(x+39)*16,Y=(s+15)*16,R=r*16;
        int l=max(0,int(X-R)),u=min(w-1,int(X+R)),b=max(0,int(Y-R)),t=min(h-1,int(Y+R));
        for(int j=b;j<=t;j++)for(int i=l;i<=u;i++){
            float a=sat((1.f-(sq(i-X)+sq(j-Y))/sq(R))*2.f);
            unsigned char val=(unsigned char)(k*a*255);
            data[j*w+i]=max(data[j*w+i],val);
        }
    }
    float operator()(float x,float s)const{
        float X=(x+39)*16,Y=(s+15)*16;
        int i=int(X),j=int(Y);
        if(unsigned(i)>=w-1||unsigned(j)>=h-1)return 0;
        auto p=&data[j*w+i];
        return mix(mix(float(p[0]),float(p[1]),X-i),mix(float(p[w]),float(p[w+1]),X-i),Y-j)/255.f;
    }
} shadeMap;
