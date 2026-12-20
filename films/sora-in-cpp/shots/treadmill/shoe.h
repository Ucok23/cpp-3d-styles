#pragma once
#include "motion.h"

// A lasted running shoe. Separate heel counter, ribbed midsole, mesh
// vamp, collar, tongue, eyelets, laces and flex grooves all turn and
// bend with the toe joint.
static void sneaker(Scene& s,const Foot& foot,float time){
    float side=foot.side;
    float sweep=wave(foot.phase*.5f+.19f);
    float fidget=wave(time*.089f+.25f*side);
    Basis b=foot.shoe();
    auto point=[&](float x,float y,float z=0){
        return foot.press(b(x,y+Performance::forefoot(x,foot.flex),z),z);
    };
    // Foam footbed, padding and mesh.
    for(int piece=0;piece<3;++piece){
        Finish finish=piece==0?FOAM:piece==1?MESH:LEATHER;
        s.grid(36,76,finish,[&](float u,float t)->Surface{
            float x=-40+124.4f*t;
            auto q=at(runningLast,x);
            float co=cosf(2*pi*u),si=sinf(2*pi*u);
            float low=Performance::sole(x);
            float seam=q[1]+1.3f*gauss((x-11)/14)*si-.91f*gauss((x+26)/17);
            seam+=.68f*wave(x*.037f+si*.051f)+.34f*fiber({x*.38f,si*4,0});
            float high=seam,wide=q[0],tone=0;
            float shine=fiber({x*.43f,co*6,si*5});
            float thread=fiber({x*1.63f,co*20,si*20});
            if(piece==0){
                float grooves=gauss((x+22)/2)+gauss((x-39)/1.9f)+gauss((x-60)/1.6f);
                float lip=gauss((co-.58f)/.16f);
                tone=222+11*lip-14*grooves-13*gauss((x-9)/10)+16.1f*thread+10*shine;
                tone-=68*smooth(42,84,x)+12*smooth(.13f,.82f,co);
                tone-=48*smooth(76,85,x)*smooth(-.86f,.66f,co);
                tone-=15*gauss((co+.6f)/.15f)+22*gauss((x+33)/3)*smooth(.21f,-.78f,co);
                // Rubber wraps around the footbed in a narrow lip.
                // Its top edge is clearest along the loaded sidewall.
                tone-=81*smooth(-.37f,-.82f,co)*(1-.69f*smooth(33,81,x));
                wide-=.87f*grooves;
            }else if(piece==1){
                wide-=.9f;
                low=seam-.45f;high=q[2];
                float heel=gauss((x+22)/16);
                float toe=gauss((x-56)/24);
                float nap=gauss((co-.34f)/.21f)*smooth(20,61,x);
                tone=74-10*heel+23*toe+8*nap+20*shine+13*thread;
                tone-=19*smooth(66,80,x)+11*gauss((x-41)/2.4f);
                tone+=7*gauss((x-38)/2.7f);
                wide+=.48f*shine+.34f*thread;
            }else{
                low=seam-1.23f;high=seam+1.13f;
                wide-=.13f;tone=36+10*shine;
            }
            float y=.5f*(low+high)+copysignf(powf(fabsf(co),.38f),co)*.5f*(high-low);
            float z=max(.1f,wide)*copysignf(powf(fabsf(si),.55f),si);
            return{point(x,y,z),b.vec({0,co,si}),tone};
        });
    }
    // Rubber tread in short, staggered bands. Toe and heel curves are
    // part of the same rocker used by the supporting leg.
    for(int i=0;i<14;++i){
        s.grid(10,4,RUBBER,[&](float u,float v)->Surface{
            auto q=Performance::tread(u,v,i);
            return{point(q.x,q.y,q.z),-b.v,52+11*wave(q.x*.16f)};
        },false);
    }
    // Curving tongue and a padded rim around the ankle.
    s.grid(30,20,MESH,[&](float u,float v)->Surface{
        float c=cosf(2*pi*u),h=sinf(2*pi*u),x=7+34*v;
        V p=point(x,14.1f-18*v+3.4f*c,13.5f*h);
        return{p,b.vec({0,c,h}),56+16*c+9*wave(v*7)};
    });
    s.grid(52,12,MESH,[&](float u,float v)->Surface{
        float a=u*2*pi,x=-5+22*cosf(a),z=18.6f*sinf(a);
        float o=cosf(v*2*pi),h=sinf(v*2*pi);
        float lift=2.4f+4.6f*sq(cosf(a))+2.2f*wave(u*2);
        return{point(x+3.3f*cosf(a)*o,lift+3*h,z+3.1f*sinf(a)*o),
               b.vec({cosf(a)*o,h,sinf(a)*o}),41+14*h+9*wave(u*4)};
    });
    // Padding between the sock and the lower edge of the collar.
    s.grid(40,8,MESH,[&](float u,float v)->Surface{
        float a=u*2*pi,co=cosf(a),si=sinf(a);
        float lip=2.1f+4.6f*co*co+2.2f*wave(u*2);
        float z=(20.1f+1.4f*v)*si,x=-4+23*co;
        return{point(x,mix(-9.f,lip,v),z),b.vec({co,0,si}),47+6.1f*wave(u*3)};
    });
    for(float outer:{-1.f,1.f}){
        // Stitched suede counter, a perforated midfoot saddle, two fabric
        // eye-stays and short diagonals with their own edge highlight.
        s.grid(9,15,MESH,[&](float u,float v)->Surface{
            float x=-34+30*v;
            float y=-14+u*(18-8*v)+3*sinf(pi*v);
            float z=at(runningLast,x)[0]+.63f-.28f*u;
            return{point(x,y,outer*z),b.w*outer,61-20*gauss((u-.74f)*15)+11*wave(v*3+u*.6f)};
        },false);
        for(int i=0;i<3;++i){
            float x=8+i*7.f;
            s.grid(4,10,MESH,[&](float u,float v)->Surface{
                float a=x+3.84f*u+(9.f+2*i)*v;
                float y=-18.7f+(22-2.9f*i)*v;
                float z=at(runningLast,a)[0]+1.12f-2.6f*v*v;
                float gray=(i==2?96.f:121.f)-28*sq(2*u-1);
                return{point(a,y,outer*z),b.w*outer,gray+7*wave(v*3)};
            },false);
        }
        s.line(point(11,4,outer*17),point(43,-5.4f,outer*17),2.43f,1.84f,51,MESH,10);
        s.line(point(-34,1,outer*15),point(-19,-9,outer*21),1.62f,2.1f,77,MESH,8);
        for(int i=0;i<5;++i){
            float x=13+i*6.f,y=6.6f-i*2.7f;
            V g=point(x,y,outer*(15.5f+i*.46f));
            s.oval({g},{2.3f,2.8f,1.1f},115,METAL,8,6);
            s.oval({g+b.w*outer},{1.3f,1.6f,.54f},25,MESH,6,5);
            V a=point(x-1.4f,y+1,outer*17);
            V t=point(x+2.3f,y+7.9f,0);
            V o=point(x+4.7f,y-1.6f,-outer*16);
            s.line(a,t,1.27f,1.41f,104,MESH,7);
            s.line(t,o,1.4f,1.19f,88,MESH,7);
        }
        // Slack lace ends lift and settle after the ankle turns.
        V start=point(18,13,outer*5);
        V knot=point(21+3*fidget,16+2.9f*sweep,outer*11);
        V tail=point(26+4*sweep,12+5.5f*fidget,outer*16);
        s.line(start,knot,1.38f,1.13f,86,MESH,7);
        s.line(knot,tail,1.11f,.89f,96,MESH,7);
    }
    s.beam(point(-31,2,-4),point(-29,13,5),Y,4.8f,5.8f,1.2f,53,LEATHER);
}

static void shoes(Scene& s,const Performance& p){
    for(const auto& f:p.foot){
        V calf=(f.ankle-f.knee).unit();
        s.grid(66,30,WOOL,[&](float u,float v)->Surface{
            float a=2*pi*u;
            V normal=Z.cross(calf).unit(),bin=calf.cross(normal);
            float thread=.46f*wave(u*21+.14f*v)*smooth(.04f,.26f,v);
            float folds=gauss((v-.64f+.022f*sinf(a))/.051f);
            float spring=wave(f.phase*.5f+.2f);
            float seam=gauss((v-.72f+.036f*sinf(a)+.028f*spring)/.021f);
            float r=17.69f+1.92f*(1-v)+thread+1.12f*folds-.81f*seam;
            // The knit bunches differently above the medial and lateral
            // malleoli. The lowest pleat expands on the loaded ankle.
            float outer=f.side*sinf(a);
            float rise=gauss((v-.28f+.052f*outer)/.109f)*sat(outer+.26f);
            float edge=v-.26f-.068f*cosf(a)-.035f*outer-.051f*spring;
            float tuck=gauss(edge/.044f)*smooth(.85f,-.41f,cosf(a));
            float ridge=gauss((edge-.08f)/.039f)*smooth(.98f,-.43f,cosf(a));
            float settle=f.compression*(.39f+.46f*sat(outer));
            r+=1.21f*rise+(1.f+.36f*settle)*(1.51f*ridge-1.23f*tuck);
            r+=.61f*fiber({cosf(a)*5.f,sinf(a)*4.f,v*7.7f});
            float tendon=gauss((cosf(a)+.87f)/.21f)*gauss((v-.53f)/.24f);
            float ankle=gauss((cosf(a)+.4f)/.34f)*gauss((v-.79f)/.09f);
            r+=1.02f*tendon+1.17f*ankle;
            r-=1.46f*gauss((v-.68f)/.16f)*smooth(.23f,.86f,cosf(a));
            r+=.68f*wave(v*2.8f+.15f*sinf(a)+.34f*spring);
            V offset=(normal*cosf(a)+bin*sinf(a))*r;
            float tone=209+6.7f*thread+7.3f*folds-26*seam;
            tone+=5*fiber({v*20,cosf(a)*19,sinf(a)*19});
            tone-=10*smooth(.76f,1,v);
            tone+=8*ridge-29*tuck+6.3f*rise;
            tone+=5.9f*fiber({v*7.3f,cosf(a)*4.6f,sinf(a)*4.9f});
            tone-=14*gauss((v-.26f-.031f*sinf(a))/.059f)*gauss((cosf(a)+.63f)/.41f);
            return{f.ankle-calf*mix(-3.5f,57.f,v)+offset,offset,tone};
        });
        sneaker(s,f,p.time);
    }
}
