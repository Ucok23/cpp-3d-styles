#pragma once
#include "transport.h"

// One camera sample sends rays toward three studio panels, samples
// radiance returned by a neighbouring surface, and tests thin skin
// against the back light. Surface values are mapped to print density
// only after computing the irradiance in a linear scale.
struct StudioLight: Transport {
    struct Card { V centre,right,up; float energy; };
    static constexpr Card cards[]={
        {{-598,571,915},{163,0,228},{24,365,-24},.872f},
        {{995,415,835},{271,0,-169},{24,271,-16},.263f},
        {{-151,890,-371},{241,0,-302},{164,175,37},.29f}};
    struct Sampler {
        uint32_t seed;
        float next(){seed+=12289u;return rand01(seed);}
        V lightPoint(const Card& c){
            return c.centre+c.right*(2*next()-1)+c.up*(2*next()-1);
        }
        V hemisphere(V n){
            float t=next(),a=next()*2*pi;
            V x=(fabsf(n.z)<.91f?Z:Y).cross(n).unit(),y=n.cross(x);
            return n*sqrtf(1-t)+(x*cosf(a)+y*sinf(a))*sqrtf(t);
        }
    };
    float ambient(V p,V n,Sampler& s)const{
        V d=s.hemisphere(n);
        Hit hit(109.f);
        if(!cast<false>(Ray(p,d),hit))
            return .105f+.037f*d.y;
        auto v=sample(hit.face,hit.u,hit.v);
        V normal=v.n;
        if(normal.dot(d)>0)normal=-normal;
        V light=s.lightPoint(cards[0])-v.p;
        V incoming=light.unit();
        float shade=sat(normal.dot(incoming));
        if(shade>.001f&&!clear(v.p+normal*.18f,incoming,light.len()))shade=0;
        float rho=sq(sat(v.tone/235));
        float bounced=.022f+.36f*rho*(.065f+.93f*shade);
        return mix(bounced,.09f,smooth(38,109,hit.distance));
    }
    float diffuse(const Vertex& v,V eye,uint32_t id)const{
        Sampler r{id};
        bool skin=v.finish==SKIN||v.finish==PORTRAIT;
        bool fabric=v.finish==FABRIC||v.finish==TWILL||v.finish==WOOL;
        V n=v.n;
        if(n.dot(eye)<-.1f)n=-n;
        float facing=sat(n.dot(eye));
        float wrap=skin?.31f:fabric?.18f:.05f;
        float irradiance=0,shine=0,main=0;
        V p=v.p+n*.154f;
        for(auto& light:cards){
            V delta=r.lightPoint(light)-p;
            V d=delta.unit();
            float cosine=n.dot(d);
            if(cosine<=.018f){
                if(skin&&cosine<-.025f){
                    Hit thickness(10.5f);
                    if(cast<false>(Ray(v.p-n*.23f,d),thickness)){
                        float transmitted=expf(-thickness.distance*.27f);
                        irradiance+=.31f*light.energy*transmitted*sat(-cosine);
                    }
                }
                continue;
            }
            if(!clear(p,d,delta.len()))continue;
            float centred=n.dot((light.centre-p).unit());
            float lobe=sat((mix(cosine,centred,.78f)+wrap)/(1+wrap));
            float h=sat(n.dot((d+eye).unit()));
            float h8=sq(sq(sq(h)));
            float spec=skin?h8*h8*h8:fabric?h8*.43f:h8*h8;
            shine+=light.energy*spec;
            irradiance+=light.energy*lobe;
            if(&light==cards)main=light.energy*lobe;
        }
        float edge=1-facing;
        float reflected=ambient(p,n,r);
        float energy=irradiance+reflected;
        if(v.finish==SKIN){
            // A low frontal return card is cut by a horizontal flag.
            // The lower wrist falls into the body's shadow at crossover,
            // then the fingers catch the white card on the upswing.
            constexpr Card fill={{425,-417,856},{166,0,26},{12,64,0},.183f};
            V ray=r.lightPoint(fill)-p;
            V d=ray.unit();
            float height=p.y+(120-p.z)*ray.y/ray.z;
            // The lower edge of the front card clears the far hand
            // only when the forearm has rolled up through its arc.
            float farSide=smooth(7,-22,p.z);
            float aperture=smooth(274+20*farSide,318+12*farSide,height);
            float horizontal=p.x+(120-p.z)*ray.x/ray.z;
            aperture*=1-.84f*smooth(579,622,horizontal)*smooth(54,18,p.z);
            float side=sat(n.dot(d)+.29f);
            float bounce=side>.01f&&aperture>.001f&&clear(p,d,ray.len())?side*fill.energy:0;
            float key=.901f*main+.055f+.16f*reflected+.044f*shine;
            float exposed=.557f*energy+.298f+.018f*shine+.062f*edge*edge;
            // The back hand catches a sliver of side light as it emerges.
            float edgeCard=smooth(283,322,height)*smooth(9,-45,p.z);
            key*=1-.77f*farSide*smooth(431,474,p.x)*smooth(304,276,height);
            float returnLight=side*edgeCard*.047f;
            energy=mix(key,exposed+bounce,aperture)+returnLight;
        }
        else if(skin)energy=.749f*energy+.179f+.092f*shine+.068f*edge*edge;
        else if(fabric)energy=.72f*energy+.155f+.126f*edge*edge;
        else energy=.84f*energy+.11f+.107f*shine;
        if(v.finish==FABRIC){
            // A narrow, flagged key catches the white cotton on the
            // runner's back. Its low angle casts the cuff across the ribs.
            Card strip={{117,632,1182},{129,0,112},{2,109,-32},1};
            V ray=r.lightPoint(strip)-p;
            V path=ray.unit();
            float lambert=sat((n.dot(path)+.73f)/1.73f);
            float key=lambert>.001f&&clear(p,path,ray.len())?lambert:0;
            float vertical=smooth(347,433,p.y)*smooth(575,525,p.y);
            float angle=smooth(4,42,p.z)*smooth(85,68,p.z);
            float lift=angle*vertical;
            energy=(.481f-.075f*lift)*energy+(.59f+.065f*lift)*key+.059f-.003f*lift;
        }
        if(v.finish==TWILL){
            // The low light on the trousers sees both the actual handrail
            // and the other leg. Two opposite parts of its aperture give
            // a changing penumbra as the knee travels under the rail tip.
            constexpr Card low={{-1190,662,1018},{163,0,252},{24,198,-40},1};
            V jitter=low.right*(2*r.next()-1)+low.up*(2*r.next()-1);
            float key=0;
            for(float side:{-1.f,1.f}){
                V ray=low.centre+jitter*side-p;
                V path=ray.unit();
                float cosine=n.dot(path);
                if(cosine<=.002f||!clear(p,path,ray.len()))continue;
                float nap=smooth(.0f,.19f,cosine);
                key+=.5f*nap*(.385f+.381f*energy+.283f*cosine);
            }
            // Integrated return from the broad white card below the key.
            // The front of the kneecap is still visible to this card
            // when it turns away from the directional source.
            float delta=123-p.z;
            float u=p.x-1.68f*delta;
            float centre=282-.1f*(u-118)-.344f*delta;
            float penumbra=12.4f+.118f*delta;
            float radius=30-.021f*(u-118);
            float cover=smooth(519,477,u)*smooth(radius+penumbra,radius-penumbra,fabsf(p.y-centre));
            float diffuse=(.476f+.46f*energy)*sq(1-.829f*cover);
            float moving=smooth(87,26,p.z);
            float weight=.23f+.15f*smooth(0,.45f,key)+moving*.32f;
            energy=mix(diffuse,.019f+.061f*energy+key,weight);
        }
        // Around the crossover the leading ankle masks the low strip.
        // Its aperture is broader below the rail, so the darkening
        // rolls over the instep and follows the recovering heel.
        bool shoe=v.finish==FOAM||v.finish==MESH||v.finish==RUBBER||v.finish==LEATHER;
        if((v.finish==WOOL||v.finish==TWILL||shoe)&&p.z<55&&p.y<315){
            constexpr Card kick={{-180,336,771},{218,0,164},{0,84,0},1};
            V uv=kick.right*(2*r.next()-1)+kick.up*(2*r.next()-1);
            float covered=0;
            for(float side:{-1.f,1.f}){
                V ray=kick.centre+uv*side-p;
                V d=ray.unit();
                float reach=max(.7f,(40.6f-p.z)/d.z);
                if(!clear(p+d*reach,d,84))covered+=.5f;
            }
            float far=smooth(55,29,p.z)*smooth(315,266,p.y);
            float strength=v.finish==TWILL?.78f:v.finish==WOOL?.83f:.53f;
            energy*=1-far*strength*covered;
        }
        if(v.finish==HAIR)energy=.39f*energy+.28f*shine;
        return max(.008f,energy);
    }
    static float print(float tone,float energy) {
        float value=tone*sqrtf(max(.008f,energy));
        if(value>195)value=195+(value-195)/(1+(value-195)*.0135f);
        return max(6.f,value);
    }
};
