#pragma once
#include "sun.hpp"
#include "radiance.hpp"
// Lighting at the back door is dominated by diffuse reflection from the
// dry road, skylight through the stand behind, and the nearby spare wheel.
// Trace those paths in chassis space, transforming the ground hits back
// into the coordinates of the road.
struct RearGlass {
    static constexpr V spare{-.107f,1.203f,-.162f};
    struct Response {float sky,ground,clear;};
    const Shot &sh;
    Space rig;
    static constexpr int W=13,H=10;
    Response probes[W*H];
    static float spareDistance(V p,V ray){
        // Round the shoulder at the front and rear lips of the tire.
        p-=spare;
        float v=1.f/min(-.002f,ray.z);
        float lo=max(0.f,(.119f-p.z)*v),hi=(-.121f-p.z)*v;
        if(hi<=lo)return 1.f;
        float t=clamp(-(p.x*ray.x+p.y*ray.y)/max(.001f,sq(ray.x)+sq(ray.y)),lo,hi);
        V d=p+ray*t;
        float z=step(.071f,.132f,fabsf(d.z));
        return sqrtf(sq(d.x)+sq(d.y))-.394f+.032f*z;
    }
    float roadEnergy(V track,V ray)const{
        float d=max(0.f,-ray.y);
        if(d<.048f)return .062f;
        float dist=clamp(track.y/d,.07f,15.f);
        V hit=track+ray*dist;
        float station=sh.s+hit.z;
        float floor=step(2.64f,.74f,hit.x)*step(-6.49f,-3.97f,hit.x);
        float light=clearing(hit.x,station);
        float roadBounce=(.124f+.857f*light)*(.21f+.79f*floor);
        float contact=step(-.61f,.16f,hit.z)*step(1.28f,.54f,fabsf(hit.x));
        float shadow=step(-1.f,-.21f,hit.z)*step(1.1f,.19f,hit.x)*step(-2.66f,-1.9f,hit.x);
        return roadBounce*(1.f-.96f*max(shadow,contact));
    }
    RearGlass(const Shot& shot):sh(shot),rig(shot.body){
        rig.origin-=rig.y*sh.JH;
        for(int j=0;j<H;j++)for(int i=0;i<W;i++){
            V p{2.04f*i/(W-1)-1.02f,.61f+1.34f*j/(H-1),-.021f};
            V track=sh.track.from(rig.at(p));
            float sky=0,ground=0,clear=0;
            constexpr int n=28;
            for(int k=0;k<n;k++){
                float a=tau*frac(k*.61803398875f+.113f);
                float b=(k+.5f)/n;
                V dir{sqrtf(b)*cosf(a),sqrtf(b)*sinf(a),-sqrtf(1.f-b)};
                V ray=sh.track.local(rig.world(dir));
                float visibility=step(-.04f,.09f,spareDistance(p,dir));
                if(dir.y>0){
                    float ledge=step(1.73f,1.96f,p.y)*step(.77f,.43f,fabsf(p.x+.143f*dir.x));
                    visibility*=1.f-ledge*step(.51f,.94f,dir.y);
                }
                clear+=visibility;
                if(ray.y<0)ground+=visibility*roadEnergy(track,ray);
                else {
                    float trees=step(5.f,1.5f,sh.t)+window(8.f,9.f,11.f,11.73f,sh.t);
                    float east=step(-.11f,.66f,ray.x);
                    float slice=step(.18f+.21f*trees+.13f*east,.81f,ray.y);
                    sky+=visibility*(.24f+.76f*slice);
                }
            }
            probes[j*W+i]={sky*2.f/n,ground*2.f/n,clear/n};
        }
    }
    V indirect(V local)const{
        float u=clamp((local.x+1.02f)/2.04f*(W-1),0.f,W-1.001f);
        float v=clamp((local.y-.61f)/1.34f*(H-1),0.f,H-1.001f);
        int i=int(u),j=int(v);
        auto p=probes+i+W*j;
        auto value=[&](float Response::*m){
            return mix(mix(p[0].*m,p[1].*m,u-i),mix(p[W].*m,p[W+1].*m,u-i),v-j);
        };
        return {value(&Response::sky),value(&Response::ground),value(&Response::clear)};
    }
    V pane(V local,V track,V normal,V v,bool center,bool side)const{
        // The tempered quarter windows sit in deep rubber channels and
        // have a slight crown. A second, forward reflection is visible on
        // the tinted safety laminate at grazing angles.
        float x=local.x-(center?-.032f:(local.x<0?-.699f:.649f)),y=local.y-1.595f;
        float u=x/(center?.35f:.145f),b=y/.195f;
        float channel=step(.77f,1.01f,max(fabsf(u),fabsf(b)));
        float ripple=noise(x*29.47f,y*11.2f)*.002f+noise(x*5.81f,y*13.1f)*.007f;
        V n=unit(normal+V(u*.014f+ripple,.012f*b+.004f,0));
        V r=reflect(v,n);
        V ray=sh.track.local(rig.world(r));
        V hit=track+ray*clamp(track.y/max(.054f,-ray.y),.23f,13.4f);
        float wash=fbm(hit.x*.91f,hit.z*.52f,3);
        float shadow=roadEnergy(track,ray);
        float dirt=step(.28f,.47f,noise(local.x*115.f,local.y*177.f));
        float open=window(4.55f,5.91f,8.31f,8.99f,sh.t);
        float gorge=window(8.57f,8.94f,11.19f,11.49f,sh.t);
        float start=step(4.6f,1.3f,sh.t);
        float clear=1.f-gorge*.959f;
        float rim=step(.17f,-.14f,y)*(.3f+.7f*step(.61f,1.f,fabsf(u)));
        float light=(.41f+.67f*shadow+.174f*wash)*(1.f-.39f*rim);
        float shoulder=step(-.074f,.042f,y+.019f*wash);
        float tint=light*(.78f+.28f*shoulder);
        V col;
        if(center){
            float stamp=step(-.17f,.074f,x);
            float shelter=step(.003f,.092f,spareDistance(local-Y*.061f,r));
            float back=step(.1f,.34f,fabsf(x+.025f-.53f*r.x));
            float power=.54f+.43f*stamp+.119f*back+.31f*start+open*(.81f+1.28f*back);
            col=V(1.9f,2.f,4.1f)+V(34,32,31)*(power*tint*clear);
            // A second silhouette is visible through the tinted pane.
            // It is the back of the seat and the reflection of the spare.
            V centerBack={-.044f-v.x*.44f,1.389f-.11f*v.y,-.09f};
            float head=step(.284f,.242f,len((local-centerBack)*V(.873f,1.04f,.25f)));
            col*=1.f-.42f*head;
            V reflected=V(1.5f,2.f,4.8f)+V(3,4,6)*(clear*max(0.f,b));
            col=mix(reflected,col,shelter);
            col*=1.f-.21f*channel;
        }else{
            float seat=step(.011f,-.008f,y+.057f-.016f*u+.055f*sh.ax);
            float curtain=step(.21f,.026f,fabsf(u+.36f+2.56f*sh.ax+.24f*b));
            float passenger=step(.42f,.78f,local.x);
            float glint=step(.093f,.011f,fabsf(fabsf(local.x)-.68f+1.57f*sh.ax+.027f*wash));
            float signal=(1.04f-.42f*seat+.55f*start+1.76f*open)*tint*clear;
            col=V(1.61f,1.47f,4.f)+V(13.1f,11.7f,10.6f)*signal;
            col+=V(13,12,10)*((.13f+.87f*passenger)*glint+.21f*curtain)*clear;
            float recess=step(-.43f,-.22f,u+.17f*b+.147f*wash);
            float roadLight=window(11.21f,11.78f,14.52f,15.57f,sh.t);
            float bar=step(.063f,.019f,fabsf(u+.04f-.19f*b));
            float gleam=step(.85f,.27f,fabsf(u+.13f-.41f*b));
            col+=V(29,25,17)*passenger*roadLight*clear*recess*(.54f+.49f*gleam+.47f*wash-.36f*bar);
            float interior=window(-.89f,-.61f,.43f,.9f,u)*step(-.36f,-.77f,b);
            col+=V(8,6,6)*(1.f-passenger)*interior*clear;
            col*=1-.37f*channel;
            if(side)col=col*.49f+V(1.5f,2.5f,4.5f);
        }
        return col+V(2.7f,2.4f,2.1f)*(dirt*clear);
    }
};
