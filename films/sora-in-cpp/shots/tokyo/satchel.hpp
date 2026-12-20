#pragma once
#include "material.hpp"
#include "carry.hpp"

struct Satchel {
    Draw& d;
    const WardrobeLight& env;
    const Performance& s;
    Mat hand,box;
    V grip;
    float angle,time,phase;
    Satchel(Draw& d,const WardrobeLight& env,const Performance& s,Mat hand):d(d),env(env),s(s),hand(hand){
        time=s.t;phase=s.phase;
        grip=hand(-2,-76,-17);
        Carry c=Carry::at(s.frame);
        Carry prev=Carry::at(s.frame-2.7f),next=Carry::at(s.frame+2.7f);
        // A damped angular response to hand acceleration. In the second
        // shot only the cuff remains, so there is no bag in that take.
        float rollRate=next.roll-prev.roll;
        float flex=.31f*(next.grip.x-2*c.grip.x+prev.grip.x);
        float lag=1.12f*sinf(2*phase-.43f)+.77f*sinf(5.8f*time-.37f);
        float heading=c.yaw+2.1f*lag+.71f*flex;
        float lean=c.roll-.16f*rollRate+.93f*lag;
        float bob=4.7f*sinf(phase*2+.42f);
        float fore=34.6f*sinf(phase-.53f)+13*sinf(time*2.41f);
        V center=grip+V(c.lateral+flex+2.1f*lag,-c.drop+bob,fore);
        box=roll(lean)*yaw(heading)*pitch(1+6.4f*sinf(phase-.51f));
        box.o=center+box.y*100;
    }
    V alloy(V p,V n,float u=0,float v=0)const{
        return chrome(n,d.cam.view(p),.196f)*(.94f+.54f*g((n.x+.37f)*6));
    }
    void chain(V start,V finish,float tension,float scale,float phase)const{
        if(d.receiver)return;
        V dir=unit(finish-start);
        V x=unit(cross(dir,Z)),z=unit(cross(x,dir));
        V sag=V(0,-tension,0)+x*(tension*.39f)+z*(tension*.29f);
        auto at=[&](float v){return mix(start,finish,v)+sag*(4*v*(1-v));};
        float distance=length(start-finish);
        int count=max(3,int(distance/(6.3f*scale)));
        for(int j=0;j<count;j++){
            float v=(j+.5f)/count;
            float a=phase+1.62f*j+.32f*sinf(v*9+.56f*phase);
            V p=at(v),axis=unit(at(v+.01f)-at(v-.01f));
            V lateral=x*cosf(a)+z*sinf(a);
            V last,lastC;
            for(int k=0;k<=9;k++){
                float t=TAU*k/9.f;
                V q=p+lateral*(scale*2.35f*cosf(t))+axis*(distance/count*.71f*sin(t));
                V n=unit((q-p)+d.cam.view(q)*1.21f);
                V c=alloy(q,n)*(.28f+.16f*cosf(4.f*t));
                c+=V(121,171,196)*pow8(pos(dot(n,unit(V(-.43f,.74f,.47f)))));
                if(k){
                    d.line(last,q,V(4,5,11),V(4,5,11),2.1f*scale,.96f);
                    d.line(last,q,lastC,c,.84f*scale,.92f,.000031f);
                }
                last=q;lastC=c;
            }
        }
    }
    template<class F>void welt(F at,int count,float width,V c,float opacity){
        V p=at(0.f);
        for(int i=1;i<=count;i++){
            V q=at(float(i)/count);
            d.line(p,q,c,c,width,opacity,.00003f);
            p=q;
        }
    }
    void draw(){
        auto body=[&](float u,float v){
            float a=TAU*u;
            float x=signedpow(sinf(a),.209f),z=signedpow(cosf(a),.241f);
            float radius=94.f-5.73f*smooth(.02f,.91f,v)-3.43f*smooth(.93f,1,v);
            float y=-v*201-4.3f*g(x*1.3f)*g(v*4.1f);
            float side=29.9f+3.1f*sinf(v*PI);
            float pleat=2.37f*g((abs(x)-.93f)*21.f)*cosf(a*13-2*v);
            return box((radius+pleat)*x,y,z*(side+.67f*sn(x*3.4f,v*2.7f)));
        };
        auto leather=[&](V p,V n,float u,float v){
            float edge=1-clamp01(dot(n,d.cam.view(p)));
            V c=env.leather(p,n,d.cam.view(p),.329f,.76f,.001f);
            c+=V(4,6,11)*pow4(edge);
            c+=V(3,3,4)*sn(u*32,v*18);
            return c;
        };
        d.patch(104,36,body,leather,Gouraud{},true);
        for(float face:{0.f,1.f}){
            d.patch(104,4,[&](float u,float v){return mix(box(0,-201*face,0),body(u,face),v);},leather,Gouraud{},true);
        }
        for(float face:{-1.f,1.f}){
            auto top=[&](float v){return box(mix(-91,91,v),.16f,face*4+1.11f*sinf(v*PI));};
            welt(top,24,4,V(6,7,11),1);
            welt([&](float v){return top(v)+box.y*2;},32,1.44f,V(83,86,91),.81f);
            for(float side:{-1.f,1.f}){
                auto seam=[&](float v){return box((90-4.1f*v)*side,-v*201,face*29);};
                welt(seam,22,3.f,V(4,5,9),1);
                welt(seam,22,.74f,V(56,57,62),.77f);
                V connector=box(side*59,-7,face*32);
                Mat ferrule=box.at(connector);
                d.orb(ferrule,V(6.9f,7.3f,3.9f),13,7,[&](V p,V n,float u,float v){return alloy(p,n)*.53f;});
                d.orb(box.at(box(side*59,-19,face*32)),V(6,17,2.1f),9,6,flat(V(4,7,12)));
                V loop=grip+hand.dir(V(side*17,3,face*4.6f));
                chain(connector,loop,2.9f+face*1.22f,1.03f,side*1.11f+phase*.67f+face*.49f);
            }
        }
        // Folded black handles run through the closed fist.
        Mat hold=hand.at(grip+hand.z*7.86f+hand.y*6);
        d.orb(hold,V(28,12,10),18,12,flat(V(5,5,10)));
        V charm=box(-89,-8,32);
        float pendulum=13.1f*sinf(phase-.61f)+4.13f*sinf(time*7.3f)+3.1f*sinf(time*9.1f);
        Mat ribbon=box*roll(pendulum);
        V knot=charm+ribbon.dir(V(3,-53,3));
        chain(charm,knot,1.81f,.88f,phase);
        for(float sign:{-1.f,1.f}){
            Mat tag=(ribbon*roll(sign*21.2f)).at(knot+ribbon.dir(V(sign*4,-8,2)));
            d.orb(tag,V(3.83f,11.9f,2.61f),11,8,[&](V p,V n,float u,float v){return alloy(p,n);});
        }
        for(float side:{-1.f,1.f}){
            V pin=box(-83+side*6,-15,32);
            d.orb(box.at(pin),V(2,4,2),10,6,[&](V p,V n,float u,float v){return alloy(p,n);});
        }
    }
};
