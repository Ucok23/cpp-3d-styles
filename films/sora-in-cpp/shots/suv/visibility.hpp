#pragma once
#include "core.hpp"
// Conservative depth bounds allow complete stands on the back slope to
// disappear behind the terrain before their individual needles are visited.
struct Visibility {
    static constexpr int tile=16;
    int width,height;
    vector<float> depth;
    explicit Visibility(const Buffer& g):width((g.w+tile-1)/tile),height((g.h+tile-1)/tile),depth(width*height){
        update(g);
    }
    void update(const Buffer& g){
        std::fill(depth.begin(),depth.end(),1.e7f);
        for(int y=0;y<g.h;y++){
            const auto *p=&g.pix[y*g.w];
            float* row=&depth[(y/tile)*width];
            for(int i=0;i<g.w/tile;i++,p+=tile){
                float lowest=p[0].iz;
                for(int u=1;u<tile;u++)lowest=min(lowest,p[u].iz);
                row[i]=min(row[i],lowest);
            }
            if(g.w%tile)row[width-1]=0.f;
        }
    }
    bool hidden(Camera const& cam,V a,V b,float radius)const{
        float near=min(a.z,b.z)-radius,far=max(a.z,b.z)+radius;
        if(far<.43f)return true;
        if(near<.5f)return false;
        float xl=min(a.x,b.x)-radius,xh=max(a.x,b.x)+radius;
        float yl=min(a.y,b.y)-radius,yh=max(a.y,b.y)+radius;
        float zNear=cam.f/near,zFar=cam.f/far;
        int x0=max(0,int((cam.w*.5f+xl*(xl<0?zNear:zFar)-2)/tile));
        int x1=min(width-1,int((cam.w*.5f+xh*(xh>0?zNear:zFar)+2)/tile));
        int y0=max(0,int((cam.h*.5f-yh*(yh>0?zNear:zFar)-2)/tile));
        int y1=min(height-1,int((cam.h*.5f-yl*(yl<0?zNear:zFar)+2)/tile));
        float limit=1.f/near;
        for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++)
            if(depth[y*width+x]<limit)return false;
        return true;
    }
};
