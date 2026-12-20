#pragma once
#include "performance.hpp"

// Modal cloth around each skirt ring. Each moving node carries a radial
// deflection, a vertical shortening and a sideways excursion. The top ring
// is sewn to the waist. Springs carry the pressure of the stepping knee
// vertically and across each bias, with free edges on the two coat fronts.
struct Drape {
    static constexpr int rows=10,cols=24,size=rows*cols;
    struct Sheet {
        array<V,size> p{},speed{};
        array<float,cols> front,side,edge;
        float weight,damp;
        bool tube;
        void mount(int layer){
            tube=layer==0;
            weight=tube?1.12f:.86f;
            damp=tube?11.3f:8.1f;
            for(int x=0;x<cols;x++){
                float u=x/float(tube?cols:cols-1);
                float a=tube?u*TAU:mix(.58f,PI,u);
                front[x]=smooth(-.51f,.85f,cosf(a));
                side[x]=sinf(a)*(layer==2?-1.f:1.f);
                edge[x]=tube?0.f:sq(1-smooth(.01f,.31f,u));
            }
        }
        void tick(float phase,float t,float dt){
            float twist=sinf(phase-.4f);
            float push=-cosf(phase-.1f);
            float impact=cosf(phase*2-.27f);
            float offset=.72f*sinf(t*2.31f)+.79f*sinf(t*3.28f+.51f);
            float rear=abs(sinf(phase-.74f));
            for(int y=1;y<rows;y++){
                float v=y/float(rows-1),skirt=v*v*(3-2*v);
                float hem=pow4(v);
                float wind=3.9f*sinf(3*v+timeWarp(phase,t));
                float cross=-6.5f*sin(phase*1.111f+.55f)-9.64f*twist-3.42f*impact;
                float pulse=8.4f*impact-6.11f*sin(phase-2*v);
                for(int x=0;x<cols;x++){
                    int i=y*cols+x;
                    int up=i-cols,down=(y==rows-1?i:i+cols);
                    int prev=x?i-1:(tube?i+cols-1:i);
                    int next=x+1<cols?i+1:(tube?i-cols+1:i);
                    float leading=pos(push*side[x]);
                    float trailing=pos(-push*side[x]);
                    float driving=front[x]*leading;
                    float peel=edge[x];
                    float knee=skirt*(33*driving+8*front[x]*abs(push));
                    float updraft=hem*(19*driving-9*trailing*front[x]+8*rear+3.26f*offset);
                    float wake=(1-front[x])*v*(8*impact-5*twist);
                    float slit=peel*skirt*(26.f*push-6*side[x]*offset+15.3f*impact*side[x]);
                    float xLoad=knee+v*wind+7.2f*side[x]*offset*hem+wake;
                    float height=skirt*pulse+updraft+peel*hem*(10*side[x]*push-6*impact);
                    float hip=skirt*(cross+8.46f*driving-5.32f*rear*side[x])+slit;
                    V target{xLoad,height,hip};
                    V longitudinal=p[up]+p[down]-2*p[i];
                    V transverse=p[prev]+p[next]-2*p[i];
                    V tension=longitudinal*(223.f-97.f*v)+transverse*(tube?67.f:56.f);
                    V acceleration=tension+(target-p[i])*V(141.f,148.f,92.f)*weight-speed[i]*damp;
                    speed[i]+=acceleration*dt;
                }
            }
            for(int i=cols;i<size;i++)p[i]+=speed[i]*dt;
        }
        static float timeWarp(float phase,float t){
            return phase*.71f+.274f*sinf(t*3.7f);
        }
        V at(float u,float v,bool velocity=false)const{
            auto& q=velocity?speed:p;
            auto lane=[&](int y){
                return path(u,q.data()+clamp(y,0,rows-1)*cols,cols,tube);
            };
            float a=v*(rows-1);int j=int(a);
            return cat(lane(j-1),lane(j),lane(j+1),lane(j+2),a-j);
        }
    };
    Sheet satin,left,right;
    explicit Drape(float time){
        satin.mount(0);left.mount(2);right.mount(1);
        constexpr float dt=1.f/64;
        // A fixed preroll makes any output range frame-independent. Damping
        // removes the earlier transient before any of these poses is exposed.
        for(int i=107;i>=0;i--){
            float t=time-dt*i;
            float phi=PI*Performance::stride(t);
            satin.tick(phi,t,dt);
            left.tick(phi-.07f,t,dt);
            right.tick(phi-.03f,t,dt);
        }
    }
    V at(bool coat,float side,float u,float v)const{
        return (!coat?satin:side<0?left:right).at(u,v);
    }
};
