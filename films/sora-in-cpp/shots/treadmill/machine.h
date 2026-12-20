#pragma once
#include "motion.h"

static void treadmill(Scene& s,const Camera& cam,const Performance& pose) {
    const float rise=cam.g*880;
    const float farSide=smooth(-26,33,rise);
    // The camera briefly clears the edge of the overhead diffuser.
    // Its elliptical face is suspended just in front of the main rig.
    // The boom swings toward the runner on the long return pan.
    static constexpr Key<2> boom[]={
        {0,{1801,909}},{106,{1791,900}},{119,{1777,891}},{124,{1771,880}},
        {129,{1777,898}},{164,{1800,901}},{190,{1783,890}},{198,{1775,883}},
        {205,{1773,893}},{210,{1769,894}},{216,{1775,898}},{223,{1773,895}},
        {228,{1781,894}},{232,{1789,894}},{237,{1795,901}},{242,{1799,906}},
        {247,{1791,912}},{254,{1796,921}},{280,{1807,920}},{598,{1807,920}}};
    auto swivel=at(boom,cam.t);
    V centre{swivel[0],swivel[1],150.f};
    s.grid(112,14,PAINT,[&](float u,float v)->Surface{
        float t=2*pi*u,r=.001f+.999f*v;
        float x=cosf(t)*r,y=sinf(t)*r;
        V face={114*x,65*y,7*sqrtf(sat(1-r*r))};
        float cloth=fiber({x*15,y*6,.6f});
        float rim=smooth(.956f,.999f,v);
        return {centre+face,V{.1f*x,.13f*y,1},241-6*x+2.1f*cloth-17*rim};
    },false);
    // Free-standing treadmill with the console on the left. The jogger
    // deliberately travels in the opposite direction from the controls.
    // Capped rollers carry the silver deck and its rubber conveyor.
    for(float z:{-93.f,87.f})for(float x:{46.f,801.f}){
        const V o{x+(x>130?1.4f:-.6f),-77.8f,z};
        // The rubber roller has a flat steel cheek and a dull axle
        // visible beside it at grazing incidence.
        const float bright=(x>130?75.f:65.f)*(z<0?.23f:1.f);
        s.grid(56,10,PAINT,[&](float u,float v)->Surface{
            constexpr float zrow[]={-19,-17,7,13,15,16,17,17,17,17,17};
            constexpr float radius[]={21,23.5f,23.5f,23.5f,23,22,20,16,10,4,.01f};
            int k=int(v*10+.5f);float a=u*2*pi;
            V r=V{cosf(a),sinf(a),0}*radius[k]+Z*zrow[k];
            float edge=gauss((k-5)*1.1f);
            float silver=gauss((cosf(a)+.76f)*3)*smooth(-.31f,.3f,sinf(a));
            float face=(1-.049f*cosf(a)+.092f*sinf(a))*(k<4?.81f:1.f);
            float edgeLight=(x>130?57.f:13.f)*silver*edge;
            float wear=fiber({r.x*.36f,r.y*.33f,x});
            return {o+r,r,bright*face+edgeLight+3.5f*wear};
        });
        if(z>0){
            s.grid(48,9,PAINT,[&](float u,float v)->Surface{
                V radial={cosf(u*2*pi),sinf(u*2*pi),0};
                float r=16.2f-1.6f*sq(2*v-1);
                return {o+radial*r+Z*mix(-53.f,-14.f,v),radial,47+18*radial.y+7*wave(3*v)};
            });
        }
        s.beam({x-21,-50,z-7},{x+22,-50,z-7},Y,32,18,4,31,DARK);
    }
    s.beam({-31,-28,-4},{889,-28,-4},Y,56,219,9,27,DARK);
    s.beam({-1,-44,104},{879,-44,104},Y,19,18,3,48,DARK);
    size_t brightStart=s.vertex.size();
    s.beam({1,-17,107},{879,-17,107},Y,36,36,16,2.7f,PAINT,
        [&](float t,float y,float z) {
            float glint=48*gauss(t*151)*smooth(.12f,.7f,z);
            float pool=6.1f*gauss((t-.67f-.25f*farSide)/.23f);
            float shadow=7.9f*gauss((t-.15f)/.25f)*smooth(-8,-42,rise);
            float abrasion=1.51f*fiber({t*34.f,y*9.f,z});
            float illumination=11.f*farSide+3.7f-30.f*gauss(t/.048f)-33.f*gauss((t-1)/.042f);
            return (152.f-36.f*t+illumination+pool-shadow+abrasion+5.3f*wave(cam.t/133.f-t*.3f))*(1+.102f*y)*(.73f+.27f*sat(z))
                +6*gauss((y-.88f)*13.f)+glint;
        },112);
    for(size_t k=brightStart;k<s.vertex.size();k++){
        auto& v=s.vertex[k];
        v.p.x+=.22f*(v.p.y+16)*smooth(64,3,v.p.x);
        v.p.x+=.064f*(v.p.y+16)*smooth(838,870,v.p.x);
    }
    s.beam({-2,5,104},{882,5,104},Y,9,22,2,35,DARK);
    s.beam({5,.7f,115},{876,.7f,115},Y,2.2f,2,.62f,176,PAINT);
    s.beam({6,5,115},{878,5,115},Y,2.5f,2,.9f,27,PAINT);
    s.beam({7,9,114},{878,9,114},Y,2.5f,2,.62f,88,PAINT);
    s.beam({-4,5,-108},{868,5,-108},Y,8,22,2,47,METAL);
    s.beam({82,12,-93},{819,12,-93},Y,7.5f,14,2,18,PAINT);
    s.beam({87,16,-92},{818,16,-92},Y,2.4f,12,.93f,63,PAINT);
    s.beam({83,8,-93},{83,15,-93},Z,15,5,1.3f,29,DARK);
    s.beam({-6,4,-4},{879,4,-4},Y,7,192,3,24,DARK);
    // Soft, moving heel and forefoot occlusion on the belt. The same
    // foot and rocker positions as the runner drive both penumbras.
    s.grid(173,31,PAINT,[&](float t,float u)->Surface{
        V pos{mix(68.f,821.f,t),9.95f,mix(-91.f,89.f,u)};
        float light=36.f-8.f*t+1.8f*wave(t*14+cam.t*.45f)+1.3f*wave(u*7+t*16);
        float shadow=0;
        for(const auto& f:pose.foot){
            for(float x:{-22.f,17.f,54.f,74.f}){
                float height=Performance::sole(x)+Performance::forefoot(x,f.flex);
                V pt=pose.P(f.press(f.shoe()(x,height,0),0.f));
                float dy=max(0.f,pt.y-pos.y);
                float d=sq((pos.x-pt.x-7.f-.5f*dy)/(26+.2f*dy))+sq((pos.z-pt.z+2+.35f*dy)/(21+.3f*dy));
                shadow=max(shadow,1.f/(1+d+.033f*dy));
            }
        }
        return{pos,Y,light*(1-.86f*shadow)};
    },false);
    for(float z:{-103.f,101.f}){
        s.beam({55,9,z},{832,9,z},Y,5,13,2,57,DARK);
        s.beam({105,11,z},{825,11,z},Y,2,9,.6f,57,METAL);
    }
    // Moulded end cover with a kicked lower lip. The belt disappears
    // behind a low, nearly black return roller set into the shell.
    s.grid(52,41,PAINT,[&](float u,float v)->Surface{
        float c=cosf(2*pi*u),q=sinf(2*pi*u);
        auto edge=[](float v){return copysignf(powf(fabsf(v),.31f),v);};
        float z=mix(-103.f,111.f,v);
        float r=1-.83f*sq(smooth(.93f,1,v));
        float y=-20+31.6f*edge(c);
        float kick=smooth(-30,-51,y);
        float x=886.2f+edge(q)*12.7f*r-10.8f*kick;
        float light=32.f+8.f*c+3.f*q;
        light+=10.6f*smooth(.49f,.98f,v)-22.5f*smooth(.98f,.25f,v);
        return {{x,y+2*r,z},{q,c,0},light};
    });
    s.grid(40,12,PAINT,[&](float a,float v)->Surface{
        V unit=V{cosf(a*2*pi),sinf(a*2*pi),0};
        return {V{840,-4,mix(-88.f,88.f,v)}+unit*13.6f,unit,22+6*unit.y};
    });
    // The far upright is set slightly ahead of the near one. A black
    // reveal separates their beveled, silver faces when the rig turns.
    for(int bank=0;bank<2;++bank){
        float z=bank?91:-89;
        float dx=bank?3.7f:8+11*smooth(.4f,-.66f,rise/55);
        float w=bank?28.8f:21.87f;
        V leg{-31+dx,-36,z},neck{70+dx,258,z};
        s.beam(leg,neck,Y,w+5,w+4,24,3,DARK,
            [](float,float,float){return 25.f;},24);
        size_t initial=s.vertex.size();
        s.beam(leg+Z*3,neck+Z*3,Y,w,w+.2f,25,3.4f,PAINT,[&](float t,float v,float z0){
            float reflection=gauss((v-.57f)*6.9f);
            float glint=13*gauss((v+.47f)*7)*farSide;
            return (bank?1.f:.96f)*(141+55*t-3*v-29*sq(z0-1)+49*reflection-17*sq(v)+glint);
        },58);
        if(bank){
            V centre=(neck-leg).unit();
            V trim=Z.cross(centre).unit();
            V tint=Z*16+trim*6.62f;
            s.beam(mix(leg,neck,.093f)+tint,mix(leg,neck,.96f)+tint,Y,
                2.4f,2.7f,1.3f,.53f,PAINT,[&](float t,float,float){
                    return 211-36*farSide+17*t;
                },18);
            s.beam(mix(leg,neck,.05f)+Z*15+trim*10.5f,mix(leg,neck,.18f)+Z*15+trim*10.5f,
                Y,7.2f,4.f,1.f,63,PAINT);
        }
        for(size_t k=initial;k<s.vertex.size();k++){
            auto& v=s.vertex[k];
            v.p.y+=.66f*(v.p.x-leg.x+16)*smooth(18,-26,v.p.y);
        }
        s.beam(leg-Y*8,leg+X*13+Y*28,Y,35,35,29,6,PAINT,
            [](float t,float v,float z0){return 29+5*t+v+z0;},12);
        if(bank){
            // A diagonal cap fits the angle of the deck.
            s.grid(18,16,PAINT,[&](float u,float t)->Surface{
                float x=mix(-41.f,-4.7f,t),a=2*pi*u;
                float high=mix(-19.f,13.f,t);
                float low=mix(-44.f,-52.f,smooth(0,.42f,t));
                float h=mix(low,high,.5f+.5f*cosf(a));
                return {{x+.174f*(h+20.f)*t,h,108+10*sinf(a)},{0,cosf(a),sinf(a)},34+3*sinf(a)+4*cosf(a)};
            });
        }
    }
    // As the camera arcs across the belt, a second upright and handrail
    // are revealed, the near handle casts a moving stripe on both knees.
    for(float z:{-92.f,95.f}){
        float sh=z<0?8-5*farSide:0;
        V base{118,287-sh,z},tip{489,252+6*farSide-sh,z};
        float height=29+5*farSide;
        s.beam(base,tip,Y,61,height,28,4,PAINT,[&](float t,float v,float w){
            float middle=211+8*farSide-31*t+5*v+19*gauss(t*48);
            float shoulder=1-.69f*smooth(.756f,1.026f,t);
            float trim=6*gauss((v-.78f)*5)+10*gauss((t-.967f)*64);
            trim+=7*gauss(t*122)+1.8f*wave(13*t+v*.4f);
            float reflected=z<0?(.17f+.81f*smooth(.13f,.32f,t))*(1-.73f*smooth(.71f,.96f,t)):1.f;
            return (middle*(.91f+.09f*sat(w))*shoulder+trim)*reflected;
        },100);
        s.beam(base+Y*31,tip+Y*(height*.5f),Y,4.5f,24,1.18f,38,DARK);
        s.beam(base-Y*31,tip-Y*(height*.5f),Y,4.1f,21,1.1f,23,DARK);
        // The extruded rail blends into a rolled end cap. A thin
        // reflection turns around its lip above the runner's knee.
        V dir=(tip-base).unit();
        V upper=Z.cross(dir);
        s.grid(48,14,PAINT,[&](float a,float v)->Surface{
            float x=cosf(2*pi*a),y=sinf(2*pi*a);
            float bulge=sqrtf(max(0.f,1-sq(v)))+.001f;
            V normal=upper*copysignf(powf(fabsf(y),.41f),y)*(height*.501f)+
                      Z*copysignf(powf(fabsf(x),.41f),x)*14.01f;
            V q=tip+normal*bulge+dir*(9.5f*v-1.1f);
            float glaze=gauss((v-.26f)/.19f)*smooth(-.13f,.75f,x);
            float lit=51+10.1f*y-21*v+19*glaze;
            return {q,normal+dir*(v*18),lit*(z<0?.24f:1.f)};
        });
        // Injection-moulded console end. The hood wraps around the side
        // rails and the lip underneath catches the low return light.
        float x0=z<0?40:28;
        s.grid(56,46,PAINT,[&](float u,float t)->Surface{
            float a=2*pi*u,co=cosf(a),si=sinf(a);
            float r=1-.97f*sq(smooth(.19f,0.f,t));
            float y=copysignf(powf(fabsf(co),.48f),co)*r;
            float zz=copysignf(powf(fabsf(si),.52f),si)*r;
            V o{mix(x0,121.f,t),mix(310.5f,286.5f,t),z};
            float offset=y*(26.3f+5.7f*t);
            float lit=99.f+41*farSide+30*y-4*t+81*gauss((t-.129f)*15)+
                31*gauss((y-.64f)*4)-37*smooth(-.36f,-.72f,y);
            lit+=7*gauss((y+.79f)*16)-11*gauss((t-.953f)*27);
            lit-=25*smooth(.5f,.98f,-zz);
            lit+=2.8f*fiber({t*7.1f,y*3.f,z});
            return {o+V{y*7.1f,offset,zz*17},{0,co,si},lit};
        });
    }
    s.beam({55,297,-78},{55,297,79},Y,26,19,8,34,DARK);
    s.beam({73,309,-79},{73,309,76},Y,10,58,3,41,DARK);
    s.beam({54,319,-85},{54,319,86},Y,7,19,3,47,DARK);
    // A single slab with rolled side edges surrounds the matte display.
    // The tip, hinge and inset are measured along its own inclined axes.
    V cap=cam.unproject(cam.ref-2,cam.refY-3,91)-Z*91;
    V joint{116,335,0};
    V run=(joint-cap).unit(),top=Z.cross(run).unit();
    float length=(joint-cap).len();
    Basis h{cap,run,top,Z};
    s.grid(92,90,PAINT,[&](float u,float v)->Surface{
        float c=cosf(2*pi*u),w=sinf(2*pi*u),d=length*v;
        float y=copysignf(powf(fabsf(c),.26f),c);
        float z=copysignf(powf(fabsf(w),.19f),w);
        float soft=1-sq(smooth(6.f,-3.4f,d))-.62f*sq(smooth(length-8,length,d));
        float y0=(9.38f-1.12f*v)*y*soft;
        float z0=(90.8f-1.67f*v)*z*soft;
        float side=smooth(.902f,.983f,z);
        float tone=19+10*y+6*farSide*sat(y);
        tone+=8*gauss((y-.81f)*11)*smooth(.38f,.96f,fabsf(z));
        float bezel=52+29*(1-v)+10*y+24*farSide+12*gauss((y-.68f)*5);
        bezel+=108*gauss((d-5)/5.4f);
        tone=mix(tone,bezel,side);
        tone+=19*gauss((d-6)/5.4f)+1.6f*wave(15*v+z);
        return {h(d,y0,z0),h.vec({0,c,w}),tone};
    });
    // Thin recessed border and glass, with a tight reflection on the
    // camera-facing rim, visible on the turn toward the front panel.
    s.beam(h(.142f*length,9,0),h(.747f*length,8.2f,0),Y,2.5f,151,.93f,35,DARK);
    s.beam(h(.174f*length,9.9f,0),h(.72f*length,9.25f,0),Y,1.3f,144,.5f,13,GLASS);
    for(int j=0;j<3;j++){
        V loc=h(length*(.796f+.038f*j),8.21f,0);
        s.beam(loc-Z*65,loc+Z*65,top,2.14f,4.26f,.71f,j==0?44:37,DARK);
    }
    s.beam({49,317,-79},{111,315,-79},Y,14,24,3,34,DARK);
    s.beam({43,329,88},{116,318,88},Y,8,22,3.5f,47,DARK);
    s.beam({106,318,71},{126,319,71},Y,35,28,4,40,DARK);
    s.beam({109,325,-79},{109,325,87},Y,19,25,5,36,DARK);
}
