#pragma once
#include "portrait.hpp"
#include "reflections.hpp"

struct Eyewear : Portrait {
    using Portrait::Portrait;
    static V outline(float u){
        static constexpr V rim[]={
            {7,4.7f},{16,9.3f},{30,12.5f},{46,13.7f},{61,13.3f},{69,12.4f},
            {69.3f,7},{69.1f,-.8f},{64.7f,-5},{60.3f,-16},{54,-24.f},{45,-27.1f},{31,-27.95f},
            {21,-25.8f},{14.8f,-19.2f},{9.2f,-8},{6,-2}};
        return spline(u,rim,true);
    }
    V glass(float x,float y,float side,float z=0)const{
        float X=side*x;
        float turn=-s.headTurn;
        float offtoe=4.23f*smooth(47,61,turn)*smooth(89,72,turn);
        float toe=side<0?(5.8f+offtoe)*smooth(19,68,x)*smooth(41,76,turn):0;
        float pitch=smooth(1352,1368,s.frame)*smooth(1504,1473,s.frame);
        float lift=smooth(1457,1476,s.frame)*smooth(1635,1619,s.frame);
        // A slight pitch at the temples, a deeper lower rim and a small
        // asymmetry of the fit on her nose.
        float skip=smooth(1490,1502,s.frame)*smooth(1517,1505,s.frame);
        float height=lift*(.061f*y-.79f*side*smooth(8,43,x)+1.69f*skip);
        float front=smooth(32,51,s.headTurn);
        float lateral=lift*(1.59f+.81f*front)*smooth(29,69,x);
        return H(X-side*lateral,y+2.67f*pitch+height,104+toe-.00214f*x*x-.00389f*sq(y+6)+z);
    }
    V acetate(V p,V n,float u,float v)const{
        V eye=d.cam.view(p);V R=n*(2*dot(eye,n))-eye;
        float edge=1-abs(dot(eye,n));
        float strip=g((R.y-.68f)*9.f)*(.42f+.52f*R.x);
        float white=pow16(pos(dot(R,unit(V(-.35f,.84f,.29f)))));
        float orange=pow8(pos(dot(R,unit(V(-.84f,.21f,.23f)))));
        V c=V(3,3,9)+V(9,15,23)*pow4(edge)+V(6,9,12)*smooth(.0f,.89f,R.y);
        c+=V(166,193,238)*strip+V(218,234,251)*white+V(211,131,60)*orange*pow8(edge);
        c+=V(141,171,193)*g((R.x+.58f)*18)*smooth(.08f,.69f,R.y);
        c+=V(107,149,175)*g((R.y-.74f)*13)*smooth(-.2f,-.82f,R.x);
        c+=V(191,126,76)*g((R.y+.38f)*24)*smooth(.11f,.81f,-R.x);
        float sideLight=smooth(35,81,-s.headTurn);
        float stipple=.79f+.21f*sn(78*u,53*v);
        c+=V(169,199,220)*(g((R.x+.72f)*17)*smooth(.65f,.49f,abs(R.y))*(.22f+.78f*sideLight)*stipple);
        c+=V(181,158,131)*g((R.y+.14f)*23)*smooth(.34f,.75f,R.x)*sideLight;
        c+=V(117,144,173)*g((R.z+.33f)*19)*smooth(.62f,.14f,abs(R.x))*stipple;
        return c;
    }
    V mirror(V q,const Opposite& lane)const{
        float x=q.x,y=q.y,side=q.z;
        float turn=-s.headTurn,profile=smooth(51,70,turn);
        float yawed=smooth(14,47,turn);
        V c=lane.shade(x,y,side);
        float sideRay=x-.16f*y+time*.78f+turn*.97f;
        float broad=.84f*g((x-14)*.098f)+.38f*g((x-42)*.13f)+.54f*g((x-58)*.31f);
        float strip=fract(sideRay*.046f+.18f*sn(x*.17f,y*.051f));
        float outside=smooth(-16,11,y)*(.6f+1.4f*yawed);
        V sky=V(68,99,128)*broad*outside;
        sky+=V(69,91,131)*g((strip-.32f)*8.8f)*smooth(-11,5,y);
        sky+=V(195,91,45)*(g((strip-.79f)*7.2f)*g((y-1)*.18f));
        float orange=g((x-36+.49f*(turn-70)-.34f*y)*.113f)*g((time-47.87f)*.77f);
        sky+=V(170,66,37)*orange;
        float warm=gauss((x-36+.27f*y)/11.f,(y-7)/16.f);
        sky+=V(109,94,74)*warm;
        sky+=V(88,119,145)*g((x+.13f*y-26.f)*.56f)*smooth(-18,7,y);
        sky+=V(129,138,163)*g((x+.18f*y-18.f)*.81f)*g((y+4)*.071f);
        float mottled=.83f+.18f*sn(x*.62f,y*.37f)+.13f*sn(x*.33f,y*.23f);
        sky*=mottled*.52f;
        float lift=smooth(-16,7,y);
        float bronze=g((time-48.19f)/1.2f);
        c=mix(c,c*(1.08f+.09f*bronze)+V(9,14,19)+sky*(.39f+.31f*lift),profile);
        float tip=smooth(48,78,turn)*g((x-42.f+.02f*y)*.42f);
        c+=V(87,121,144)*tip*smooth(-19,3,y);
        float spin=smooth(18,37,-turn);
        c=mix(c,c*.89f+sky*.09f+V(11,16,24)*g((y-4)*.09f),.9f*spin);
        float graze=g((x-13.7f-.35f*y)*.61f)*g((y+9)*.12f);
        c+=V(87,129,145)*(graze*(.23f+.77f*profile));
        if(side<0){
            float line=g((x-57.7f-.43f*y)*.49f);
            float shaft=g((x-41.6f+.12f*y)*.69f)*g((y+11)*.094f);
            float plane=smooth(42,72,turn);
            c+=V(73,102,131)*(line+.57f*shaft)*plane;
            c+=V(38,31,26)*g((y+1)*.109f)*plane;
        }
        c+=V(49,64,91)*g((y-10.9f+.0025f*sq(x-38))*.81f)*g((x-34)*.068f);
        c+=V(12,28,43)*g((x-59.5f)*.41f)*g((y-4)*.106f);
        return c;
    }
    void render(){
        Opposite lane(s);lane.render();
        for(float side:{-1.f,1.f}){
            int N=count(34,65,124);
            d.patch(N,count(8,17,35),[&](float u,float v){
                V p=mix(V(37,-6),outline(u),v*.975f);
                return glass(p.x,p.y,side,-.6f);
            },[&](V p,V n,float,float){V q=H.local(p);return V(abs(q.x),q.y,side);},
            [&](V q,int,int){V c=mirror(q,lane);
                if(!s.close)c=mix(V(10,11,19),c,.47f);
                return c;},true);
            d.patch(N,count(9,16,24),[&](float u,float v){
                V p=outline(u),tang=unit(outline(u+.0005f)-outline(u-.0005f));
                V normal={-tang.y,tang.x,0};
                float a=v*TAU;
                float thickness=1.02f+.84f*smooth(-3,9,p.y)+1.64f*g((p.x-65)*.1f);
                p+=normal*(thickness*signedpow(cosf(a),.74f));
                return glass(p.x,p.y,side,2.7f*signedpow(sinf(a),.74f));
            },[&](V p,V n,float u,float v){
                V c=acetate(p,n,u,v);
                V q=H.local(p);
                float x=q.x*side;
                float crown=smooth(6,13,q.y);
                float key=g((x-46+.83f*s.headTurn+31)*.11f);
                float profile=smooth(37,72,-s.headTurn);
                float glint=profile*crown*(.37f+.63f*key)*smooth(-.07f,.93f,n.y);
                c+=mix(V(146,201,239),V(236,168,72),g((time-48.4f)/.92f))*glint;
                float line=smooth(61,71,x)*smooth(12,2,q.y)*smooth(-5,2,q.y);
                c+=V(37,46,58)*line;
                return c;
            },Gouraud{},true);
            auto arm=[&](float u,float v){
                float z=94-109*u;
                float turn=-s.headTurn;
                float offtoe=4.23f*smooth(47,61,turn)*smooth(89,72,turn);
                if(side<0)z+=(5.8f+offtoe)*smooth(41,76,turn)*smooth(.43f,0,u);
                float height=7.8f-4.6f*smooth(.04f,.83f,u);
                float pitch=smooth(1352,1368,s.frame)*smooth(1504,1473,s.frame);
                float lift=4-2.11f*u-8.6f*smooth(.87f,1,u)+2.67f*pitch*smooth(.95f,.33f,u);
                float x=70+.9f*sinf(PI*u)+2.2f*signedpow(cosf(v*TAU),.4f)-9.38f*smooth(.846f,1,u);
                return H(side*x,lift+height*signedpow(sinf(v*TAU),.4f),z);
            };
            d.patch(34,count(8,16,22),arm,[&](V p,V n,float u,float v){return acetate(p,n,u,v);});
            auto silver=[&](V p,V n,float,float){return chrome(n,d.cam.view(p));};
            d.orb(H.at(glass(68,6,side,3.2f)),V(1.2f,.9f,.66f),13,8,silver);
            // A miniature double-line cursive inscription engraved on the hinge.
            // Coordinates below are in millimetres along the arm.
            if(lod>1){
                auto at=[&](float a,float b){
                    float u=.089f+.0099f*(a+.36f*b);
                    float pitch=smooth(1352,1368,s.frame)*smooth(1504,1473,s.frame);
                    float y=4-2.11f*u+b+2.67f*pitch;
                    float x=70+.9f*sinf(PI*u)+2.43f-.006f*b*b;
                    return H(side*x,y,94-109*u);
                };
                auto mark=[&](float x,float y,float w,float h,int mode){
                    V p;
                    static constexpr V loop[]={{0,.1f},{.28f,.88f},{.5f,.97f},{.74f,.69f},
                        {.67f,.38f},{.21f,.31f},{.56f,-.01f},{.99f,.53f}};
                    static constexpr V k[]={{0,.41f},{.16f,.84f},{.43f,.97f},{.5f,.49f},{.39f,.01f},
                        {.73f,.74f},{.93f,.83f},{.82f,.13f},{1.2f,.42f}};
                    for(int j=0;j<=32;j++){
                        float v=j/32.f;
                        V q=mode?spline(v,k):spline(v,loop);
                        V b=at(x+w*q.x,y+h*q.y);
                        if(j){
                            V hue=mix(V(123,138,163),V(219,235,248),.5f+.49f*sinf(21*v+3*x+y));
                            d.line(p,b,hue,hue,.69f+.17f*sinf(17*v),.94f,.00017f);
                        }
                        p=b;
                    }
                };
                mark(-.8f,-1.84f,4.1f,6.34f,1);
                mark(2.7f,-1.81f,3.64f,6.12f,1);
                mark(6.38f,-.07f,3.17f,3.11f,0);
                mark(9.12f,-.36f,3.42f,3.3f,1);
                mark(12.f,-.57f,3.22f,4.14f,0);
                mark(15.3f,-.4f,1.74f,3.12f,1);
                mark(6.1f,-3.92f,3.71f,2.72f,0);
                mark(9.46f,-3.56f,2.74f,2.26f,1);
                mark(12.03f,-3.64f,2.67f,2.51f,0);
                d.line(at(-1.1f,2.9f),at(5.2f,4.1f),V(153,176,181),V(203,225,236),.71f,.78f);
            }
        }
        d.patch(24,count(8,19,30),[&](float u,float v){
            float x=u*18-9;float a=v*TAU;
            float pitch=smooth(1352,1368,s.frame)*smooth(1504,1473,s.frame);
            float seat=smooth(1457,1476,s.frame)*smooth(1635,1619,s.frame);
            float skip=smooth(1490,1502,s.frame)*smooth(1517,1505,s.frame);
            float wing=x*x;
            float top=.19f-.022f*wing+seat*1.69f*skip;
            float girth=4.74f+seat*1.1f+.039f*wing;
            return H(x,2.67f*pitch+top+girth*signedpow(sinf(a),.63f),104.1f+3.1f*signedpow(cosf(a),.61f));
        },[&](V p,V n,float u,float v){return acetate(p,n,u,v);});
    }
};
