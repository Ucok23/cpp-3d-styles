#pragma once
#include "material.hpp"
#include "surface.hpp"

// The palm coordinate origin is 46 mm above the band of the cuff. The
// metacarpals fan out in the dorsal plane of the hand. Distal phalanges
// rotate underneath the grip or around an invisible relaxed palm centre.
struct Hands {
    Draw &d;
    const WardrobeLight& world;
    const Performance& s;
    Mat H;
    bool grip;
    float sign,drop,phase;
    struct Finger {V mcp,pip,dip,tip;float r;};
    array<Finger,5> fingers;
    Hands(Draw &draw,const WardrobeLight &light,const Performance &pose,Mat joint,float side):
            d(draw),world(light),s(pose),H(joint),grip(side<0),sign(side),
            drop(smooth(55.5f,58.46f,s.t)),phase(s.phase){
        Finger relaxed[]={
            {{-34,-72,5},{-39.7f,-104.8f,4.1f},{-33.4f,-124.4f,1.7f},{-26.8f,-136.1f,-3.8f},9.9f},
            {{-14,-75.2f,9},{-16.4f,-111.4f,3.5f},{-4.1f,-122.1f,-14.9f},{3.4f,-118.2f,-31.7f},10.6f},
            {{5,-74.2f,8.5f},{6.9f,-110.9f,4.9f},{15.1f,-119.2f,-13.1f},{23.2f,-114.6f,-26.6f},10.2f},
            {{22.3f,-68.6f,5.8f},{26.7f,-103.3f,3.1f},{29.7f,-108.5f,-10.2f},{31.4f,-103.7f,-25.9f},8.9f},
            {{-22.3f,-32.6f,-6.8f},{-28,-52.9f,-14.7f},{-23.3f,-74.4f,-23.8f},{-18.3f,-92.4f,-24.1f},10.9f}
        };
        for(int i=0;i<5;i++){
            auto f=relaxed[i];
            float p=.67f*sinf(phase+.527f*i)+.22f*sinf(phase*1.61f+1.73f*i);
            float wave=p+1.29f*sinf(s.t*4.12f+i);
            if(!grip&&i<4){
                float k=1-drop;
                f.pip+=V(wave*.52f,1.17f*p,1.49f*wave);
                f.dip+=V(1.18f*p,1.41f*wave,1.61f*wave);
                f.tip+=V(1.28f*p,.94f*wave,2.3f*wave);
                // In the walking shot the palm is less bent, with a small
                // outward splay and changing tension as her forearm reverses.
                V a=f.mcp;
                float a1=(i-1.5f)*1.28f;
                f.pip=mix(f.pip,a+V(a1,-34.f+3*(i==3),-.9f+wave),k);
                f.dip=mix(f.dip,f.pip+V(a1+.31f*p,-18.6f+2*(i==3),-6.3f-1.78f*p),k);
                f.tip=mix(f.tip,f.dip+V(a1+.41f*p,-11.8f+1.9f*p,-11.f-2.66f*p),k);
            }
            if(grip){
                if(i==4){
                    f={{-24,-38,-8},{-32,-59,-17},{-24.3f,-66.4f,-29},{-8.6f,-67,-28},11.2f};
                }else{
                    float x=(i-1.5f)*18.3f;
                    f.mcp={x,-67+1.1f*sq(i-1.f),3};
                    f.pip={x*1.03f,-93.3f+.89f*p,-7.9f};
                    f.dip={x*.98f,-84.1f,-28};
                    f.tip={x*.89f,-65.8f,-29.1f};
                }
            }
            f.mcp.x*=sign;f.pip.x*=sign;f.dip.x*=sign;f.tip.x*=sign;
            fingers[i]=f;
        }
    }
    V skin(V p,V n,float tension,float warmth,float shadow=1)const{
        V q=H.local(p-H.o);
        V eye=d.cam.view(p);
        float eyeDot=clamp01(dot(n,eye));
        V light=world.incident(p,n,.48f);
        V solar=unit(V(-.72f,.34f,.94f));
        float turn=pos(dot(n,solar));
        float back=pow4(1-eyeDot)*(.29f+.78f*turn);
        float rose=smooth(-64,-125,q.y);
        float blue=.19f*sn(q.x*.13f,q.y*.07f);
        V hue=V(.709f,.433f,.502f)+V(.036f,-.062f,-.042f)*(warmth+.12f*rose);
        hue+=V(.013f,.021f,.041f)*blue;
        float ivory=pow8(pos(dot(n,unit(solar+eye))));
        float shine=pow32(pos(dot(n,unit(V(-.41f,.56f,.71f)+eye))));
        V room(.105f,.066f,.127f);
        V illumination=(room+light*V(.83f,.91f,1.05f))*(.73f+.27f*tension);
        V diffuse=hue*illumination*shadow;
        float backShade=smooth(-73,-129,q.y);
        float radial=smooth(-28,21,q.x);
        diffuse=diffuse*mix(V(1,1,1),V(.59f,.46f,.52f),.77f*backShade+.23f*radial);
        diffuse+=V(.081f,.017f,.001f)*g((q.y+79)*.029f)*smooth(14,3,q.z)*shadow;
        V specular=(V(.082f,.112f,.172f)*ivory+V(.124f,.147f,.188f)*shine)*shadow;
        diffuse+=V(.13f,.097f,.116f)*back*shadow;
        V c=WardrobeLight::output(diffuse+specular);
        if(!s.close){
            float dusk=.74f+.14f*smooth(18,26,s.t)+.067f*sinf(.44f*s.t);
            float ambient=.78f+.19f*smooth(-.66f,.84f,dot(n,unit(V(-.71f,.84f,.61f))));
            c=c*V(1.06f,.94f,.83f)*(dusk*ambient);
            c+=V(7,1,3)*smooth(.39f,.1f,eyeDot);
        }
        return c;
    }
    void carpus(){
        int m=s.close?93:41,h=s.close?76:24;
        auto palm=[&](float u,float v){
            float a=u*TAU;
            float depth=-7+88*v;
            float x=signedpow(sinf(a),.77f),z=signedpow(cosf(a),.57f);
            float y=-depth;
            float width=25.7f+11.6f*smooth(21,69,depth)+1.11f*g((depth-24)*.09f);
            width+=.41f*sn(v*4,u*5);
            float taper=sqrtf(max(.041f,1-sq(smooth(67.f,81.f,depth))));
            float mid=-4.7f*smooth(27,73,depth)*(1-grip);
            float h=x*width+mid;
            float dorsal=15.6f+3.21f*g((depth-57)*.029f)+.77f*g((depth-27)*.14f);
            dorsal-=4.53f*x*x*smooth(17,61,depth);
            float base=-2.6f*g((depth-35)*.038f);
            float d=0;
            for(int i=0;i<4;i++){
                V q=fingers[i].mcp;
                float s=mix(q.x*.53f,q.x,smooth(23,69,depth));
                float t=(h*sign-s)/5.3f;
                d+=1.83f*g(t)*g((depth-53)*.049f);
                d+=1.47f*gauss(t*.66f,(depth+q.y+3)*.19f);
                d-=.68f*g(t-1.33f)*g((depth-62)*.043f);
            }
            float rise=1.64f*g((h+13-.26f*depth)*.17f)*g((depth-41)*.128f);
            float thumb=1.72f*g((depth-47)*.081f)*smooth(-.13f,-.81f,x);
            h-=thumb;
            float height=dorsal*z+pos(z)*(d+rise)+base;
            float arch=4.61f*sq(x)*smooth(.43f,.81f,v)+1.76f*x*smooth(.63f,.99f,v);
            return H((h*taper+mid*(1-taper))*sign,y+arch,height*taper);
        };
        d.patch(m,h,palm,[&](V p,V n,float u,float v){
            V q=H.local(p-H.o);
            float compression=smooth(-48,-78,q.y);
            float veins=g((q.x-.412f*q.y-11.3f)*.82f)*g((q.y+46)*.061f);
            float crease=g((q.y+39.7f-.091f*q.x)*1.7f)*g((q.x-6)/11.f);
            return skin(p,n,1,.19f+.42f*compression,1-.074f*veins-.11f*crease);
        },Gouraud{},true);
    }
    void flesh(){
        TissueNet field({-64,-157,-51},{63,19,46},.89f);
        // Cross-sections of the lower radius, carpal arch and the
        // metacarpal heads form a single fitted dorsal surface.
        field.inside({-56,-93,-37},{54,17,36},[&](int i,V p){
            float depth=-p.y;
            float x0=-5.78f*smooth(28,69,depth)*(1.f-grip);
            float x=p.x-x0-11.1f*smooth(46,12,depth);
            float width=26.04f+12.38f*smooth(24,69,depth);
            float thickness=16.2f+2.1f*g((depth-44)*.042f);
            float height=-1.1f-3.2f*g((depth-39)*.059f)+1.82f*g((depth-68)*.08f);
            float z=p.z-height;
            float lateral=x/width;
            float ridge=0;
            for(int j=0;j<4;j++){
                V q=fingers[j].mcp;
                float target=mix(q.x*.59f,q.x,smooth(19,74,depth));
                float gX=g((p.x-target)/5.28f);
                ridge+=gX*(1.95f*g((depth-56)/20.f)+1.34f*g((depth-68)/7.f));
                ridge-=.64f*g((p.x-target-6)/2.7f)*g((depth-60)/17.f);
            }
            ridge+=.81f*g((x-.26f*depth+9)/3.11f)*g((depth-42)/13.6f);
            z-=ridge*smooth(2,16,z);
            float down=pos(depth-55.6f+sq(lateral)*3.3f)/17.3f;
            float front=pos(24-depth)/14.1f;
            float axial=down+front;
            float q=pow4(lateral)+pow4(z/thickness)+pow4(axial);
            field.shell[i]=(sqrtf(sqrtf(q))-1)*thickness;
        });
        // The thumb and finger capsules blend at the webbing only. Distal
        // joints retain their individual silhouette even when the tips meet.
        for(int j=4;j>=0;--j){
            auto f=fingers[j];
            V points[5]={f.mcp+V(-f.mcp.x*.32f,18,-2),f.mcp,f.pip,f.dip,f.tip};
            auto at=[&](float u){return spline(u,points);};
            auto width=[&](float u){
                float radius=f.r*(1.024f-.312f*u+.081f*g((u-.25f)*22)+.052f*g((u-.51f)*19));
                radius+=.47f*g((u-.79f)*17)-.67f*g((u-.934f)*21);
                return radius;
            };
            for(int k=0;k<21;k++){
                float a=k/21.f,b=(k+1)/21.f;
                field.bone(at(a),at(b),width(a),width(b));
            }
            field.unite({-62,-154,-49},{59,8,38},[&](V p){
                return .38f+(j==4?12.f:8.91f)*smooth(-98,-67,p.y);
            });
        }
        // Knuckle folds are carved into the outer surface, not painted seams.
        field.inside({-54,-125,4},{46,-64,24},[&](int i,V p){
            if(abs(field.shell[i])>6.7f)return;
            float inc=0;
            for(int k=0;k<4;k++){
                auto f=fingers[k];
                float x=p.x-f.pip.x,y=p.y-f.pip.y;
                float crease=y+.034f*x*x;
                inc+=g(x*.17f)*(.45f*g(crease*1.1f)+.18f*g((crease-2.17f)*1.1f));
                inc-=.81f*gauss((p.x-f.mcp.x)*.146f,(p.y-f.mcp.y)*.18f);
            }
            field.shell[i]+=inc*smooth(4,12,p.z);
        });
        field.emit(d,H,[&](V p,V n,V q){
            float warm=.14f+.12f*sn(q.x*.086f,q.y*.131f);
            float depth=.91f;
            for(int k=0;k<4;k++){
                auto f=fingers[k];
                float x=q.x-f.pip.x,y=q.y-f.pip.y;
                float j=gauss((q.x-f.mcp.x)*.128f,(q.y-f.mcp.y)*.131f);
                warm+=.66f*j+.59f*gauss(x*.12f,y*.18f);
                depth-=.083f*g((y+.034f*x*x)*1.13f)*g(x*.137f);
                depth-=.21f*gauss((q.x-f.mcp.x-3)*.18f,(q.y-f.mcp.y+3)*.18f);
            }
            depth*=.65f+.35f*smooth(-14,9,q.z);
            depth*=.89f+.11f*smooth(-151,-96,q.y);
            return skin(p,n,.97f,warm,depth);
        });
    }
    void digit(int j,bool net){
        Finger f=fingers[j];
        bool thumb=j==4;
        V joint[5]={f.mcp+V(-f.mcp.x*.26f,thumb?14.f:19.3f,-3.2f),f.mcp,f.pip,f.dip,f.tip};
        auto center=[&](float s){return spline(s,joint);};
        auto frame=[&](float s){
            V local=center(s);
            V a=unit(center(min(1.f,s+.001f))-center(max(0.f,s-.001f)));
            V crossAxis=unit(cross(a,X));
            if(thumb)crossAxis=unit(cross(a,X*sign+Z*.36f));
            V inward=-a;
            V lateral=unit(cross(inward,crossAxis));
            Mat localFrame{lateral,inward,crossAxis,local};
            return H*localFrame;
        };
        auto radius=[&](float s){
            float r=f.r*(1.047f-.213f*s+.086f*g((s-.253f)*17)+.069f*g((s-.498f)*19));
            r+=.34f*g((s-.76f)*26)-.39f*g((s-.541f)*37);
            float end=sqrtf(max(.0001f,1-sq(smooth(.881f,1,s))));
            return r*end*smooth(0,.079f,s);
        };
        auto tube=[&](float u,float v){
            Mat m=frame(v);
            float a=TAU*u,r=radius(v);
            float folds=g((v-.473f)*97.f)+.76f*g((v-.518f)*117.f)+.42f*g((v-.739f)*139.f);
            float z=r*cosf(a)-.39f*folds*pos(cosf(a));
            z+=.76f*g((v-.261f)*19)*pos(cosf(a));
            float scallop=1-.17f*pow4(cosf(a))*(1-smooth(.18f,.67f,v));
            return m(r*sin(a)*scallop,0,z);
        };
        if(!net)d.patch(s.close?36:16,s.close?94:31,tube,[&](V p,V n,float u,float v){
            float crease=g((v-.473f)*87.f)+.71f*g((v-.518f)*127.f)+.41f*g((v-.739f)*117.f);
            float colour=.27f+.44f*g((v-.248f)*17)+.52f*g((v-.51f)*21)+.19f*g((v-.813f)*21);
            float fall=.83f+.17f*smooth(.74f,.41f,v);
            float space=abs(sinf(u*TAU));
            float dark=1-.12f*crease*pos(cosf(u*TAU))-.24f*space*smooth(.43f,.17f,v);
            float cuff=smooth(.12f,.48f,v);
            return skin(p,n,1,colour,dark*fall);
        },Gouraud{},true);
        // A crescent nail wraps the more rigid section of the final phalanx.
        d.patch(s.close?17:8,s.close?13:6,[&](float u,float v){
            float a=(2*u-1)*.796f;
            float s=.771f+.229f*v+.037f*a*a*(1-v);
            Mat tip=frame(s);
            float r=radius(.851f)*(.91f+.11f*(1-v));
            float y=-v*6.73f+3.74f*sq(a)*(2*v-1);
            return tip(r*sinf(a),y,(r+.21f)*cosf(a));
        },[&](V p,V n,float u,float v){
            float tip=smooth(.77f,.91f,v);
            V c=skin(p,n,.81f,.86f);
            float gloss=pow16(pos(dot(n,unit(d.cam.view(p)+V(-.31f,.66f,.52f)))));
            return c*V(1.08f,.92f,.84f)+V(43,42,31)*tip+V(64,69,78)*gloss;
        });
        if(!grip&&j==1){
            Mat m=frame(.392f);
            float r=radius(.392f)-.29f;
            d.patch(49,12,[&](float u,float v){
                float a=TAU*u,b=TAU*v;
                float width=r+.52f+.48f*cosf(b);
                return m(width*sinf(a),.63f*sinf(b)-.67f*sinf(a),width*cosf(a));
            },[&](V p,V n,float u,float v){
                return chrome(n,d.cam.view(p),.71f)*.91f;
            },Gouraud{},true);
        }
    }
    void draw(){
        bool sculpted=!grip&&drop>.43f&&!d.receiver;
        if(sculpted)flesh();else carpus();
        for(int j=4;j>=0;--j)digit(j,sculpted);
    }
};
