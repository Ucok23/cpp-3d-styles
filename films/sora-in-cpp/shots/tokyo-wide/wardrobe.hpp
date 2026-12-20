#pragma once
#include "hands.hpp"
#include "satchel.hpp"
#include "drape.hpp"
#include "pattern.hpp"
struct Wardrobe {
    Draw& d;const Performance& s;
    Mat B;
    float t,stride,walk,fade,shoulderLag;
    bool close;
    WardrobeLight light;
    Wardrobe(Draw& d,const Performance& p):d(d),s(p),B(p.torso),t(p.t),stride(p.phase/PI),
        walk(cosf(p.phase)),fade(s.throwBack),shoulderLag(sinf(p.phase+.8f)),close(p.close){}
    V metal(V p,V n,float,float)const{return chrome(n,d.cam.view(p),.096f);}
    V hide(V p,V n,float high=1.f,float gloss=1.f,float cobalt=0)const{
        return light.leather(p,n,d.cam.view(p),high,gloss,cobalt);
    }
    V hideGrain(V c,int i,int j)const{
        float depth=1000.f/d.f.z[j*d.f.w+i];
        V p=B.local(d.cam.eye+V(((i+.5f)/d.f.s-d.cam.sx)/d.cam.lens,(d.cam.sy-(j+.5f)/d.f.s)/d.cam.lens,-1)*depth-B.o);
        float x=p.x-.42f*p.z*copysignf(1,p.x);
        float pores=sn(x*.86f,p.y*.86f);
        float rub=sn(x*.17f,p.y*.15f,127);
        float scuff=g(sn(x*.095f+rub*.1f,p.y*.049f,41)*11.f)*smooth(.14f,.83f,pores);
        c*=1+.082f*pores+.061f*rub;
        return c+V(10,14,21)*scuff;
    }
    V patent(V p,V n,float u,float v)const{
        V eye=d.cam.view(p),r=n*(2.f*dot(n,eye))-eye;
        // Lacquer retains the narrower emitting strips above the road. The
        // leading toe picks up the red and amber signals between two white
        // reflections. A larger pool grazes the curved upper and heel.
        float up=smooth(-.54f,.58f,r.y);
        float u0=p.x*.034f+p.z*.021f;
        float gloss=.74f+.16f*sn(u0*2,p.y*.07f)+.11f*sn(u0*7,p.y*.21f);
        float shift=.115f*sinf(t*.77f)+.052f*sinf(t*1.36f);
        float front=smooth(-.13f,.58f,r.z);
        float arc=.03f*sn(p.z*.061f,p.y*.121f);
        float stripe=g((r.x-.26f+.116f*r.y+shift+arc)*23.f);
        float sign=g((r.x+.79f+.21f*shift-.16f*r.y+arc)*15.f);
        float breakage=.61f+.39f*sin(r.y*29+p.y*.082f);
        float sky=pow16(pos(dot(r,unit(V(-.73f,.29f,.67f)))));
        float scar=pow4(pos(dot(r,unit(V(.26f,.91f,.52f)))));
        float led=g((r.x+.13f-.1f*shift)*13.7f)*g((r.y-.57f)*3.2f);
        float peak=g((r.x+.48f-.17f*shift-.06f*r.y)*33.f)*smooth(-.42f,.31f,r.y);
        V c=V(2,2,6)+V(6,9,14)*(up*.67f+sky*.61f);
        c+=V(19,28,44)*(scar*gloss);
        c+=V(179,196,211)*(stripe*front*gloss*breakage);
        c+=V(96,149,189)*(sign*gloss*(.26f+.74f*up));
        c+=V(114,139,164)*(peak*gloss*front);
        c+=V(149,36,17)*(led*front*gloss);
        c+=V(53,61,74)*pow4(1-clamp01(dot(n,eye)));
        return c;
    }
    template<class Curve>void seam(Curve curve,int N,float width,V color,float opacity=1,float dash=0)const{
        V last=curve(0.f);
        for(int i=1;i<=N;i++){
            V a=curve(i/float(N));
            if(!dash||fmodf(i,dash)>0)d.line(last,a,color,color,width,opacity,.00002f);
            last=a;
        }
    }
    void stud(V p,float r,Mat mat=Mat(),bool bright=false)const{
        d.orb(mat.at(p),V(r*1.18f,r*1.18f,r*.38f),28,11,[&](V a,V n,float u,float v){return hide(a,n,.59f,.81f);});
        d.orb(mat.at(p+mat.z*(.39f*r)),V(r,r,.235f*r),32,14,[&](V a,V n,float u,float v){
            float ring=smooth(.61f,.92f,dot(n,d.cam.view(a)));
            V c=metal(a,n,u,v);
            c+=V(73,89,112)*ring;
            return mix(c,V(223,241,253),bright?.89f:.32f);
        });
    }
    V form(float y)const{
        static constexpr float rows[][4]={
            {78,49,49,-26},{127,60,55,-20},{151,76,62,-12},{170,118,78,-9},
            {191,161,89,-9},{221,176,96,-8},{267,164,110,-2},
            {319,158,131,1},{364,151,130,1},{431,139,109,-1},{495,127,92,-9},
            {540,129,91,-16},{606,143,106,-21},{665,163,124,-23},{723,169,134,-22},{825,155,119,-25}};
        auto a=track(y,rows);
        float taper=close?1:1-.029f-.051f*smooth(331,607,y);
        return {a[0]*taper,a[1],a[2]};
    }
    void shirt(){
        int U=close?207:77,VV=close?233:92;
        auto body=[&](float u,float v){
            float a=TAU*u;
            float y=(close?147.f:151.f)+v*509+(16+fade*9)*cosf(a)*pow8(1-v);
            if(close)y-=(9.61f*smooth(53.29f,52.01f,t)+1.19f*sinf(4.1f*t))*pow8(1-v);
            V f=form(y);
            float fold=(1.22f+.24f*fade)*sinf(y*.108f+sin(-a*7+v*6))*(1-pow4(v));
            fold+=1.56f*sin(14*a+6.31f*v+walk*.4f)*smooth(.03f,.49f,v);
            V p((f.x+fold)*sinf(a),-y,(f.y+fold)*cosf(a)+f.z+6-65*smooth(504,623,y));
            return B(p);
        };
        d.patch(U,VV,body,[&](V p,V n,float u,float v){
            V q=B.local(p-B.o);float x=abs(q.x),y=-q.y;
            float key=.57f+.26f*pos(dot(n,unit(V(-.8f,.5f,1))));
            float occ=smooth(9,93,x);
            float seam=smooth(.026f,.013f,v);
            V c=V(133,1,22)*(key*(.72f-.36f*occ))*(1+.05f*sn(x*.92f,y*.7f));
            c*=1-.74f*smooth(256,346,y)*smooth(624,449,y)*(1-fade);
            c+=V(4,2,6)+V(33,7,13)*seam;
            c*=1+fade*(.53f+.11f*sn(q.x*.04f,y*.041f));
            V sun=light.incident(p,n,.17f);
            c=c*(V(.61f)+sun*.47f);
            float angle=smooth(54,58,t);
            float across=q.x+.081f*(y-284);
            float local=sn(q.x*.131f,.106f*y);
            float polka=cosf((across-.27f*y)*.29f);
            float clasp=gauss((across+4)/66,(y-276+.15f*across+1.31f*local)/16);
            float patch=gauss((q.x-23)/19,(y-221+.73f*q.x+1.69f*local)/14);
            float lower=gauss((q.x+22)/67,(y-415+.13f*q.x)/20);
            float motif=smooth(.28f,.41f,max(max(clasp,patch),lower));
            V black=V(3,5,11)+V(24,36,49)*pow4(pos(sn(q.x*.078f,y*.13f)));
            black+=V(31,39,57)*pow8(pos(polka))*pow4(pos(cosf(.27f*y+.19f*across)));
            if(!close)c=mix(c,black,fade*motif);
            float visible=smooth(103-28*fade,67-11*fade,x)*smooth(.46f,.74f,cosf(u*TAU));
            visible*=1-.85f*smooth(368,531,y)*(1-fade);
            visible*=1-fade*smooth(325,427,y)*smooth(19,43,x);
            return mix(black,c,visible);
        },[&](V c,int i,int j){
            if(!close)return c;
            float depth=1000.f/d.f.z[j*d.f.w+i];
            V q=B.local(d.cam.eye+V(((i+.5f)/d.f.s-d.cam.sx)/d.cam.lens,(d.cam.sy-(j+.5f)/d.f.s)/d.cam.lens,-1)*depth-B.o);
            float y=-q.y;
            float a=q.x+.081f*(y-284);
            float rough=sn(a*.14f,y*.09f);
            float lane=sin(.29f*a-.071f*y)*.41f+sn(.038f*a,.041f*y)*.37f;
            float fibers=sn(.38f*q.x,1.21f*q.y);
            float band=gauss((a+4)/66,(y-270+.15f*a+1.31f*rough)/17);
            float patch=gauss((q.x-23)/19,(y-217+.75f*q.x+1.27f*lane)/13);
            float lower=gauss((q.x+22)/67,(y-415+.13f*q.x)/20);
            float mask=smooth(.321f,.366f,max(max(band,patch),lower)+.018f*fibers);
            V black=V(3,5,11)+V(22,31,44)*pow4(pos(sn(a*.064f,y*.12f)));
            black+=V(41,47,53)*pow8(pos(cosf(.37f*a+.03f*y)))*pow4(pos(cosf(.28f*y-.23f*a)));
            float jet=smooth(50.53f,52.17f,t);
            c=mix(c,black,jet*mask);
            float occlusion=smooth(44,58,abs(a))*smooth(259,187,y);
            float street=smooth(1578,1607,s.frame);
            V red=V(116,3,25)+V(19,1,6)*smooth(52,-9,q.x);
            red*=.93f+.069f*sn(q.x*.043f,y*.051f,319)+.07f*sn(q.x*.118f,y*.031f);
            float tint=smooth(1552,1578,s.frame)*smooth(1654,1622,s.frame);
            c=mix(c,red,tint*(.56f+.24f*street)*(1-mask)*smooth(52,13,abs(a))*.96f);
            return mix(c*(1+.043f*fibers+.023f*lane),V(5,7,11),occlusion);
        },true);
        if(close){
            // A folded ribbed binding on the jersey follows the moving neckline.
            auto binding=[&](float u,float v){
                float a=(u-.5f)*.159f;
                V p=body(a,.0001f+.019f*v);
                float h=.87f+1.31f*sinf(PI*v)+.14f*sinf(836*u);
                return p+B.dir(V(sinf(TAU*a)*h,.69f*(1-v),cosf(TAU*a)*h));
            };
            d.patch(247,17,binding,[&](V p,V n,float u,float v){
                float r=.8f+.08f*cosf(v*TAU)+.09f*sinf(v*TAU+1.31f);
                float rim=.91f+.08f*cosf(836*u)+.17f*sn(78*u,v*7);
                return V(121,4,21)*(r*rim)*(.73f+.22f*smooth(.88f,.26f,u));
            });
            seam([&](float u){return binding(u,.976f);},125,.64f,V(53,5,13),.91f,4);
        }
        seam([&](float u){return body((u-.5f)*(close?.159f:.286f),0);},96,2.7f,V(62,3,14));
        if(!close)for(float gap:{.002f,.011f})seam([&](float u){
            V p=body((u-.5f)*.155f,.255f+.023f*cosf(PI*(u-.5f))+gap);
            return p+B.z*10;
        },49,1.58f,V(186,132,85),.72f,3);
        if(!close){
            d.patch(47,67,[&](float u,float v){
                float y=309+217*v;
                float a=(u-.5f)*1.24f;
                V f=form(y);
                return B((f.x-3)*sinf(a),-y,(f.y+8)*cosf(a)+f.z+4.1f*sn(u*2,v*2));
            },[&](V p,V n,float u,float v){return hide(p,n,.69f,.39f)*V(.68f,.67f,.71f);});
            V buckle=B(0,-486,118);
            d.patch(29,9,[&](float u,float v){
                float a=TAU*u,w=TAU*v;
                return buckle+B.dir(V((14+2.6f*cosf(w))*sinf(a),(10+2.6f*cosf(w))*cosf(a),2.3f*sinf(w)));
            },[&](V p,V n,float u,float v){return chrome(n,d.cam.view(p),.49f)*.52f;},Gouraud{},true);
        }
    }
    void jacket(){
        // The shoulder line on camera-left rises into the key light before
        // the chest catches up in the turn. Joint offsets are in millimetres.
        static constexpr float blouse[][5]={
            {1317,0,0,0,0},{1350,14,16,4,0},{1368,17,18,6,-2},
            {1390,15,15,7,-1},{1410,16,15,5,-2},{1440,13,16,7,1},
            {1461,19,21,8,2},{1490,18,23,7,1},{1533,24,26,8,-3},
            {1548,24,21,9,-3},{1554,22,21,8,-1},{1560,19,20,6,-2},
            {1576,6,7,1,-4},{1591,1,3,-1,-6},{1604,4,5,2,2},
            {1625,6,6,4,2},{1649,10,8,4,-4},{1666,5,3,1,1},{1700,0,0,0,0}};
        auto motion=track(s.frame,blouse);
        // Back collar and facing bridge the neck, the shoulder tabs and the outer shell.
        d.patch(114,41,[&](float u,float v){
            float a=mix(1.462f,TAU-1.462f,u);
            float spread=(close?43:61)+(close?70:52)*smooth(.16f,.98f,v);
            float y=mix(close?134:119,201,v)+7*cosf(a)-4*sinf(2*a)*s.weight;
            return B(spread*sinf(a),-y,-6+(61+32*v)*cosf(a));
        },[&](V p,V n,float u,float v){
            return hide(p,n,.73f+.24f*g(v*14),.61f,.18f*fade);
        },[&](V c,int i,int j){return hideGrain(c,i,j);});
        for(float side:{-1.f,1.f}){
            auto facing=[&](float u,float v){
                float y=mix(146,665,v);
                V f=form(y);
                float gap=.47f-.389f*smooth(167,303,y)+.074f*smooth(421,685,y)+fade*.27f;
                gap+=.81f*smooth(196,153,y);
                float a=mix(gap,1.86f,u);
                float fold=1.72f*sinf(a*16+4*v)+1.23f*sn(12*u,16*v);
                float sink=51*smooth(499,609,y);
                return B(side*(f.x+3+fold-sink*.72f)*sinf(a),-y,(f.y+9+fold-sink)*cosf(a)+f.z+6);
            };
            d.patch(49,77,facing,[&](V p,V n,float u,float v){
                float sheen=.29f+.11f*g((v-.49f)*4);
                return hide(p,n,.63f,sheen)*V(.68f,.61f,.67f);
            });
            float enlarg=close?.64f+.36f*fade:.03f+.97f*fade;
            float load=smooth(1578,1602,s.frame)*smooth(1662,1649,s.frame);
            float rise=side<0?motion[0]-6.7f+2*load:motion[2]-4.5f;
            float highNeck=side<0?motion[1]:motion[3];
            auto panel=[&](float u,float v){
                float y=mix(124,637+23*fade,v)+42*(1-expf(-u*11))*pow8(1-v)+13*sinf(u*11+side)*pow8(v);
                V f=form(y);
                float opening=.706f-.51f*smooth(157,329,y)+.081f*smooth(433,611,y)+fade*.113f;
                opening-=.072f*(1-fade)*smooth(414,607,y);
                opening+=.34f*smooth(193,133,y);
                float a=mix(opening,PI,u);
                float noise=sn(u*13,v*17+side);
                float crease=-4.1f*g((u-.144f-.022f*sinf(6*v+side))/.018f)*smooth(.22f,.74f,v);
                crease+=5.7f*sinf(u*39-1.6f*sinf(v*11))*smooth(.12f,.71f,v);
                crease+=3.6f*sinf(v*51+u*19+sinf(u*15+side))*smooth(.49f,.64f,v)*smooth(.04f,.26f,u);
                crease+=3.17f*sinf(54*u+3.16f*v+side*.37f)*smooth(.21f,.69f,v);
                crease-=5.1f*g((u-.081f-.019f*sinf(7*v+side))/.009f)*smooth(.08f,.41f,v);
                crease-=3.17f*g((u-.237f+.033f*cosf(9*v))/.012f)*smooth(.02f,.37f,v);
                crease+=2.7f*sin(48*v+u*35+side*1.2f)*g((v-.61f)*6)*smooth(.13f,.4f,u);
                float thickness=15.1f+5.3f*smooth(503,620,y)+noise*1.42f+crease*(.63f+.12f*cosf(1.93f*t));
                thickness+=3.3f*g((u-.134f)*13)*sinf(7*v+.78f*s.phase+side);
                thickness+=4.26f*sinf(8.78f*v+11*u+1.27f*side)*g((u-.33f)*7.3f);
                thickness-=6.31f*g((v-.61f+.19f*u)*12.f);
                V p{side*(f.x+thickness)*sinf(a),-y,(f.y+thickness)*cosf(a)+f.z+5};
                p.x*=1-.064f*fade*smooth(369,154,y);

                p.y+=14.6f*(1-fade)*smooth(427,630,y);
                p.y-=smooth(364,150,y)*fade*8.1f;
                if(side<0){
                    float open=fade*smooth(329,631,y);
                    p.x-=46*open;
                    p.z+=49*open;
                    p.y-=125*open*pow4(v);
                }
                if(close)p.x-=12*load*smooth(84,162,abs(p.x))*smooth(139,228,y);
                return B(p);
            };
            int M=close?176:123,N=close?211:127;
            d.patch(M,N,panel,[&](V p,V n,float u,float v){
                float shadow=.7f+.23f*smooth(.035f,.14f,u)-.38f*smooth(.21f,.32f,u);
                shadow*=.6f+.4f*smooth(.09f,.31f,v);
                V y=hide(p,n,.21f+.97f*shadow,1.14f+.39f*fade);
                V b=light.kidskin(p,n,d.cam.view(p),u,v)*(.37f+.42f*shadow);
                float white=smooth(.07f,.32f,u)*g((v-.24f)*4);
                V jet=mix(y,b,fade);
                return jet*(.84f+.16f*fade)+V(14,19,24)*white*(1-fade);
            },[&](V c,int i,int j){return hideGrain(c,i,j);});
            for(float u:{.001f,.205f,.316f}){
                seam([&](float v){return panel(u,v)+B.z*1.1f;},107,u<.01f?3.2f:1.6f,V(3,4,10));
                seam([&](float v){return panel(u+.0018f,v)+B.z*2.1f;},113,.69f,V(66,92,118),.57f,3);
            }
            auto zip=[&](float v){
                float k=.093f+.019f*sinf(7.1f*v+.87f*side)+.025f*g((v-.53f)/.19f);
                return panel(k,v)+B.z*2.9f;
            };
            seam(zip,171,3.7f,V(3,6,14),.96f);
            seam(zip,243,1.65f,V(123,137,153),side>0?.71f:.45f);
            seam([&](float v){return zip(v)+B.z*1.1f;},261,.82f,V(223,231,236),.76f,3);
            seam([&](float u){return panel(u,.996f)+B.z;},131,5.4f,V(5,7,14));
            seam([&](float u){return panel(u,.982f)+B.z;},128,1.54f,V(73,97,117),.89f,3);
            // Pattern changes across the cut. Notch and collar roll independently;
            // as the right shoulder comes forward the lower facing swings open.
            float swing=smooth(55.1f,57.84f,t);
            float front=smooth(53.66f,55.12f,t);
            V walkIn[]={{49,-125,17},{47,-173,89},{36,-219,125},{24,-266,149},{17,-303,151}};
            V walkOut[]={{69,-133,4},{137,-183,64},{91,-201,116},{114,-224,117},{17,-303,151}};
            V broadIn[]={{48,-119,24},{46,-179,91},{39,-251,147},{29,-331,167},{31,-624,162}};
            V broadOut[]={{66,-139,7},{121,-197,89},{71,-219,148},{165,-278,136},{31,-624,162}};
            V nearIn[]={{38,-127,31},{44,-172,98},{37,-225,151},{38,-292,171},{-19,-596,188}};
            V nearOut[]={{65,-136,11},{159,-179,112},{125,-211,159},{217,-247,132},{-19,-596,188}};
            V farIn[]={{58,-129,36},{42,-188,103},{42,-238,143},{37,-292,158},{48,-442,157}};
            V farOut[]={{76,-138,9},{149,-198,93},{67,-221,142},{124,-268,144},{48,-442,157}};
            // A slight bias in the jacket moves the two fasteners by different
            // amounts as the arm pulls on the outside of each fold.
            if(close){
                broadOut[1]+=V(side>0?-2:-7,side>0?-5:6,2)*load;
                broadOut[2]+=V(side>0?-9:-16,side>0?-9:12,0)*load;
                broadOut[3]+=V(side>0?(8-17*front):(-5-11*front),side>0?(-18+16*front):14,0)*load;
            }
            for(int i=0;i<5;i++){
                if(i==1)broadOut[i].x+=front*4;
                if(i==2)broadOut[i].x+=front*7;
                if(i==3)broadOut[i].x+=front*14;
                if(side>0&&i>1)broadIn[i].x-=14;
                broadIn[i]=mix(broadIn[i],side>0?nearIn[i]:farIn[i],swing);
                broadOut[i]=mix(broadOut[i],side>0?nearOut[i]:farOut[i],swing);
            }
            // Drop the standing collar around the actual turning throat. The
            // roll line passes inside the neck silhouette at the shirt opening.
            if(close){
                Portrait h(d,s);
                float follow=1-smooth(55.4f,57.6f,t);
                V target;
                float distance=-1.e6f;
                for(int i=0;i<96;i++){
                    V p=h.throat(i/96.f,(123-35)/183.f);
                    float x=d.proj(p).x*side;
                    if(x>distance){target=B.local(p-B.o);distance=x;}
                }
                float notch=clamp(side*target.x+2.f,22.f,61.f);
                float followX=mix(42,notch,.78f);
                for(int i=0;i<2;i++){
                    float contact=i?.42f:.92f;
                    float x=mix(followX,39,float(i)*.61f);
                    float fitted=mix(broadIn[i].x,x,follow*contact);
                    float size=fitted-broadIn[i].x;
                    broadIn[i].x=fitted;
                    broadOut[i].x+=size*(i?.11f:.63f);
                }
            }
            RiderPattern pattern(d,s,light,side);
            auto lapel=[&](float u,float v){
                int span=min(3,int(v*4));float q=4*v-span;
                V a=mix(spline(v,walkIn),spline(v,broadIn),enlarg);
                V b=mix(spline(v,walkOut),spline(v,broadOut),enlarg);
                V corner=mix(mix(walkOut[span],walkOut[span+1],q),mix(broadOut[span],broadOut[span+1],q),enlarg);
                b=mix(b,corner,.84f);
                V p=mix(a,b,u);
                float peak=sin(PI*u),fold=smooth(.42f,.51f,v);
                float body=1-.92f*fade;
                p.z+=8+peak*(9+4*cosf(5*v+side))*(1-v)+.81f*sn(v*10,u*6);
                p.z+=6.41f*sinf(PI*v*2.01f)*u;
                p.z+=9.61f*g((v-.31f)*5.31f)+7.15f*g((v-.15f)*9.4f);
                p.z-=7.31f*fold*(1-smooth(.48f,.64f,v))*(1-u);
                p.z+=body*(2.11f*sin(u*11+v*7+side+1.7f*t));
                p.z+=fade*.8f*sn(u*7,v*29)*smooth(.83f,.36f,v);
                p.x*=side;p.x+=side*peak*4.5f*(1-v);
                if(close){
                    float apex=smooth(.39f,.01f,v);
                    float edge=smooth(.36f,.0f,u);
                    float bust=smooth(.71f,.12f,v);
                    float fold=.73f*sn(7*u,23*v)+.44f*sn(27*u+4*v,11*v);
                    p.x-=side*edge*apex*(5.5f+3.71f*fade);
                    float press=smooth(-.021f,.113f,v)*smooth(.39f,.199f,v);
                    float compression=side<0?smooth(-21,38,-s.headTurn):.16f;
                    p.x-=side*edge*press*compression*(9.f-5.8f*fade);
                    p.x+=edge*apex*6.1f*g((s.frame-1534)/12.1f);
                    if(side<0){
                        float base=g((s.frame-1462)/14.f);
                        float chin=g((s.frame-1444)/11.f);
                        float end=g((s.frame-1649)/19.f);
                        float lift=4.1f*base+2.2f*chin+1.61f*end;
                        float nudge=11.91f*base+1.21f*chin+6.31f*end+4.87f*g((s.frame-1533)/12.2f);
                        p.x+=edge*nudge*smooth(.34f,.17f,v);
                        p.y+=lift*apex;
                    }
                    p.x+=side*smooth(.57f,.98f,u)*smooth(.52f,.76f,v)*smooth(.88f,.74f,v)*(-9.f*fade);
                    p.y+=highNeck*apex+rise*smooth(.01f,.29f,v)*bust*.44f;
                    p.y+=9.f*fade*smooth(.59f,.76f,v)*smooth(.879f,.74f,v)*u;
                    p.y+=.41f*fold;
                    p.z+=fold+1.33f*cosf(19*v+2.7f*side+u*9)*u;
                    p.z+=.46f*sn(21*u+27*v,43*v)+.31f*sn(43*u,47*v+11*u);
                    p.z+=5.8f*press*edge;
                    p.z+=9.f*apex*edge+4.1f*g((v-.243f)*37.f)*(1-.52f*edge);
                }
                return B(pattern.surface(p,u,v));
            };
            d.patch(close?129:39,close?240:68,lapel,[&](V p,V n,float u,float v){
                float press=.81f+.064f*sinf(6.2f*v+u*4.1f)+.17f*smooth(.09f,.33f,v);
                float sheen=.81f-.38f*fade;
                float cobalt=fade*(.09f+.67f*smooth(.02f,.61f,v));
                if(close)cobalt+=.22f*(1-fade)+.047f;
                float roll=g((v-.44f-.12f*u)*16);
                float crease=1-.19f*roll;
                V color=hide(p,n,press*crease,sheen,cobalt);
                V grain=B.local(p-B.o);
                float rub=sn(grain.x*.087f+grain.z*.026f,grain.y*.087f);
                float rollEdge=g((v-.77f-.41f*u)*8)*g((u-.89f)*4);
                color+=V(7,15,18)*fade*(.13f+.37f*rub+rollEdge);
                if(close){
                    float azure=g((v-.72f-.08f*u)*8.3f)*smooth(.16f,.98f,u);
                    color+=V(17,22,21)*(azure+.44f*rollEdge);
                    color=color*V(.81f,.95f,1.f);
                    color*=1-.23f*smooth(.47f,.06f,v)+.041f*sn(29*u,57*v);
                    float rim=smooth(.67f,.96f,u)*smooth(.44f,.17f,v);
                    color+=V(81,72,61)*rim*pos(-side);
                    color=pattern.finish(p,n,color,u,v);
                }
                return color;
            },[&](V c,int i,int j){return hideGrain(c,i,j);});
            pattern.welt(lapel);
            for(int outside:{0,1}){
                if(close&&outside)continue;
                auto hem=[&](float v,float offset){
                    V p=lapel(outside?1-offset:offset,v);return p+B.z*1.5f;
                };
                seam([&](float v){return hem(v,.002f);},146,4.f,V(4,8,14),.9f);
                seam([&](float v){return hem(v,.006f);},146,1.5f,V(59,93,121),.92f);
                if(outside){
                    seam([&](float v){return hem(.47f+.53f*v,.002f);},188,1.37f,V(164,179,193),.86f);
                    seam([&](float v){return hem(.47f+.53f*v,.018f);},196,1.41f,V(48,66,79),.95f,3);
                }
                seam([&](float v){return hem(v,.043f);},191,1.3f,V(7,11,20),.91f,4);
                seam([&](float v){return hem(v,.056f);},192,.68f,V(91,108,116),.78f,3);
            }
            if(close){
                auto join=[&](float u,float v){
                    V near=lapel(.033f+.91f*u,.001f)-B.z*.36f;
                    V far=B(side*(53+34*u),-156,-33+46*u);
                    return mix(near,far,v)-B.z*(v*3.8f);
                };
                d.patch(43,21,join,[&](V p,V n,float u,float v){
                    return hide(p,n,.81f,.71f,.28f);
                });
                if(side<0){
                    seam([&](float v){return lapel(.978f,v*.246f)+B.z*.7f;},62,1.26f,V(251,212,158),.93f);
                    seam([&](float v){return lapel(.932f,v*.24f)+B.z*1.1f;},73,.61f,V(237,211,176),.78f,3);
                }
            }
            if(fade>.12f){
                // A black return joins the turned leather to the shoulder.
                // It continues down to the waist so the open notch has a lining.
                d.patch(37,86,[&](float u,float v){
                    V a=lapel(.18f,v)-B.z*12;
                    V b=lapel(.94f,v)-B.z*19;
                    V cloth=facing(.204f,.19f+.77f*v);
                    return bez(a,b,cloth,u);
                },[&](V p,V n,float u,float v){
                    return hide(p,n,.37f,.46f,.021f);
                });
                // Beneath each notched edge a triangular snapped-down tongue is visible.
                V flapCorner=lapel(1,.487f)+B.z*(-4);
                V tabA=lapel(.87f,.25f),tabB=lapel(.94f,.68f);
                V wing=mix(tabA,tabB,.49f)+B.dir(V((27-load*(side>0?2:12))*side,-9-4*side*load,9));
                auto tabbed=[&](float u,float v){
                    V a=bez(tabA,flapCorner,tabB,v)-B.z*7;
                    V b=bez(tabA,wing,tabB,v);
                    return mix(mix(a,b,u)-B.z*6.f,pattern.tongue(u,v),pattern.fit);
                };
                d.patch(52,56,tabbed,[&](V p,V n,float u,float v){
                    float edge=smooth(.11f,.006f,min(min(u,1-u),1-v));
                    V original=hide(p,n,.93f,.97f,.13f);
                    V pad=light.kidskin(p,n,d.cam.view(p),u,v)*.89f+V(4,6,11);
                    return mix(original,pad*(1-.31f*edge),pattern.fit);
                });
                if(pattern.fit>.01f){
                    for(float edge:{.079f,.921f})seam([&](float v){return tabbed(edge,v*.917f)+B.z*.71f;},
                        54,.76f,V(31,52,71),pattern.fit,4);
                    seam([&](float v){return tabbed(.079f+.841f*v,.917f)+B.z*.91f;},
                        53,.77f,V(38,53,73),pattern.fit,3);
                }
                V pin=mix(flapCorner,wing,.59f)+B.z*2.f;
                pin=mix(pin,pattern.tongue(.5f,.719f)+B.z*3.f,pattern.fit);
                float tilt=side>0?29.f:-24.f;
                float slope=side>0?26.f:-49.f;
                stud(pin,8.71f,B*roll(tilt)*yaw(slope),true);
                float seat=side>0?.817f:.838f;
                V bottom=lapel(seat,.746f)+B.z*3.91f;
                stud(bottom,8.87f,B*roll(-19*side)*pitch(-26),true);
            }else{
                stud(lapel(.74f,.681f)+B.z*2,7.3f,B*yaw(14*side));
                stud(lapel(.67f,.312f)+B.z*4,6.61f,B*yaw(16*side));
            }
            auto shoulder=[&](float u,float v){
                float x=62+140*v-load*side*(7*v+6*v*v);
                float a=TAU*u;
                float y=141+42*powf(v,.78f)+34*powf(v,6.f)+fade*(3+8*v);
                if(close)y-=rise*(1-.36f*v);
                float crease=pattern.open*(1-.57f*smooth(.71f,.97f,v));
                float lift=side<0?7.1f+2.7f*pattern.turned:-1.6f;
                y-=lift*crease;
                float glance=g((s.frame-1571.2f)/13.7f);
                float out=smooth(.19f,.89f,v);
                float taperShift=side<0?13.1f+12.f*glance:15.8f*glance;
                x-=taperShift*out*pattern.open;
                y+=pattern.open*(4.7f*glance+2.16f)*out;
                if(side<0)y+=pattern.open*(5.1f+1.3f*glance)*(1-out);
                x+=load*pattern.turned*(side<0?7.4f:-7.1f)*smooth(.21f,.61f,v);
                float taper=1-.43f*load*smooth(.751f,1.f,v);
                // Close the rounded cap smoothly into the upper sleeve.
                float dart=smooth(.827f,.999f,v)*pattern.open;
                taper*=sqrtf(max(.0001f,1-sq(dart)));
                y+=dart*(36+9.2f*load);
                x-=dart*(side>0?16.3f:7.4f);
                float r=(65.f-16.f*v)*taper;
                float z=(54+18*sinf(v*PI))*taper;
                float darts=4.11f*sinf(6*a+2.1f*v+side)*pow4(v)+2.4f*sinf(9*a-3.2f*v);
                float stress=g((a-1.71f)*.92f)*smooth(.24f,.71f,v)*pattern.open;
                float diagonal=v-.721f-.079f*cosf(2.14f*a+.37f*side+.24f*pattern.tilt);
                float fold=4.33f*RiderPattern::wrinkle(diagonal,.044f);
                fold+=4.29f*RiderPattern::wrinkle(diagonal+.113f,.061f);
                fold+=2.61f*RiderPattern::wrinkle(diagonal-.076f,.054f);
                fold+=1.91f*RiderPattern::wrinkle(.28f-a*.1f+.15f*v,.037f);
                darts+=.34f*fold*stress;
                float bow=stress*(19.37f+fold+4.91f*cosf(a*1.46f-v*6.17f+side))*(1-dart);
                darts*=1-dart;
                float armhole=21.f*load*smooth(.24f,.72f,v);
                return B(x*side*(1-.063f*fade),-y-r*(1-cosf(a))+darts,(z+darts+bow)*sinf(a)-4+armhole);
            };
            d.patch(close?109:67,close?94:57,shoulder,[&](V p,V n,float u,float v){
                V c=mix(hide(p,n,.86f,1.04f,.072f*fade),light.kidskin(p,n,d.cam.view(p),u,v),.94f*fade);
                float shadow=.43f*g((u-.061f)*19)*smooth(.21f,.37f,v);
                V eye=d.cam.view(p),R=n*(2*dot(n,eye))-eye;
                float splash=pow4(pos(dot(R,unit(V(-.72f,.47f,.41f)))));
                return c*(1.f-shadow*fade)+V(19,36,53)*(load*splash);
            },[&](V c,int i,int j){return hideGrain(c,i,j);},true);
            if(close){
                auto stitch=[&](float x,float off){
                    float angle=.055f+.164f*x;
                    float v=.44f+.387f*x+off+.044f*cosf(6.2f*x+.14f*pattern.tilt);
                    return shoulder(angle,v)+B.dir(V(side,.21f,1.9f));
                };
                seam([&](float x){return stitch(x,.0f);},124,2.1f,V(6,9,13),.94f*pattern.open);
                seam([&](float x){return stitch(x,.013f);},98,1.3f,V(52,73,94),.61f*pattern.open,4);
                seam([&](float x){return stitch(x,.026f);},124,.84f,V(4,5,9),.93f*pattern.open);
            }
            // The epaulette is a turned, backed strip under tension. Both the
            // underside and the rolled edge conform to the jacket shoulder.
            float shortSide=side>0?smooth(1542,1574,s.frame):0;
            auto saddle=[&](float u,float v,float thickness=1.f){
                float edge=smooth(.19f,.01f,v);
                float angle=mix(-.018f,.149f,u)+.013f*v;
                if(close&&side<0)angle=mix(-.027f,.089f,u)+.009f*v;
                if(close&&side>0)angle=mix(angle,mix(-.042f,.117f,u)+.007f*v,shortSide);
                float corner=.123f*edge*sq(2*u-1);
                float shell=mix(.141f+.23f*shortSide,.959f-.051f*shortSide,v)+corner;
                if(close&&side>0){
                    float start=.374f-.029f*pattern.turned;
                    float end=.653f-.019f*pattern.turned;
                    shell=mix(shell,mix(start,end,v)+corner*.49f,shortSide);
                }
                if(close&&side<0)shell=mix(.063f,.919f,v)+corner*.49f;
                V base=shoulder(angle,shell);
                if(close&&side>0){
                    float tucked=smooth(1553,1581,s.frame)*smooth(1652,1621,s.frame);
                    V correction=V(2.11f*v,-3.7f+17.2f*v,-2.3f+9.11f*v)*tucked;
                    base+=B.dir(correction);
                }
                V outward=unit(B.dir(V(side*(.21f+.33f*pow4(v)),cosf(angle*TAU),sinf(angle*TAU))));
                float shape=6.1f+2.13f*sin(PI*v)+.54f*sn(3*u,4*v);
                shape+=pattern.open*(side<0?2.7f:3.4f)*g((v-.41f)*3.7f);
                float pull=g((u-.56f)*6.7f)*g((v-.26f)*6.3f);
                shape-=1.28f*pull;
                shape-=1.72f*pow4(2*u-1);
                shape-=2.3f*pow8(v);
                shape+=pattern.open*(1.23f*g((u-.87f)*19)+.91f*g((u-.13f)*17)-.79f*g((u-.81f)*21));
                return base+outward*mix(-1.7f,shape,thickness);
            };
            auto tab=[&](float u,float v){return saddle(u,v);};
            d.patch(23,36,tab,[&](V p,V n,float u,float v){
                V c=hide(p,n,.97f,1.05f,.18f*fade)+V(8,19,31)*fade;
                if(close&&side<0)c+=V(163,137,116)*g((u-.61f)*6.32f);
                if(close){
                    float ridge=g((u-.77f)*11);
                    float beam=g((u-.241f)*6.3f)*(.53f+.39f*sn(13*u,43*v));
                    c+=V(88,116,147)*(beam*pos(-side)+ridge*.39f)*pattern.open;
                    c*=.91f+.13f*sn(23*u,62*v);
                }
                float ao=g((u-.56f)*3.1f)*g((v-.26f)*4.84f);
                return c*(1-.4f*ao-.23f*pow8(v));
            },[&](V c,int i,int j){return hideGrain(c,i,j);});
            for(float edge:{0.f,1.f}){
                auto backing=[&](V p,V n,float u,float v){
                    return hide(p,n,.69f,.39f,.12f*fade)*(.41f+.51f*u);
                };
                d.patch(6,31,[&](float u,float v){return saddle(edge,v,u);},backing);
                d.patch(5,19,[&](float u,float v){return saddle(v,edge,u);},backing);
            }
            float rivet=close&&side<0?.207f+.101f*pattern.open:.312f;
            V anchor=tab(.512f,rivet);
            V tx=unit(tab(.512f,rivet+.01f)-tab(.512f,rivet-.01f))*side;
            V tz=unit(cross(tab(.522f,rivet)-tab(.502f,rivet),tx));
            V ty=unit(cross(tz,tx));
            Mat seat{tx,ty,tz};
            float radius=mix(7.1f,8.32f,fade);
            d.orb(seat.at(anchor+tz*.54f),V(radius*1.39f,radius*1.39f,2.86f),25,11,
                [&](V a,V n,float u,float v){return hide(a,n,.51f,.46f);});
            d.orb(seat.at(anchor+tz*2.37f),V(radius,radius,2.23f),31,14,
                [&](V a,V n,float u,float v){
                    V eye=d.cam.view(a);
                    float glint=smooth(.43f,.92f,dot(n,eye));
                    float groove=g((v-.69f)*19);
                    V reflected=chrome(n,eye,.051f);
                    V c=mix(reflected,V(181,212,242),.21f+.21f*fade);
                    c+=V(156,167,178)*pow4(glint);
                    c+=V(63,37,11)*fade*pos(-side);
                    if(close&&side<0){
                        glint=g((n.z-.51f)*5.73f);
                        V brass=V(34,26,19)+reflected*V(.71f,.49f,.22f);
                        brass+=V(251,221,183)*glint;
                        c=mix(c,brass,.93f);
                    }
                    return c*(1-.57f*groove);
                });
            if(close&&side<0){
                float pin=.761f;
                V base=tab(.57f,pin);
                V U=unit(tab(.57f,pin+.01f)-tab(.57f,pin-.01f));
                V W=unit(tab(.6f,pin)-tab(.54f,pin));
                V H=unit(cross(U,W));if(H.y<0)H=-H;
                auto ring=[&](float u,float v){
                    float a=TAU*u,b=TAU*v;
                    return base+H*(3.1f+1.42f*sinf(b))+(U*cosf(a)+W*sinf(a))*(8.7f+1.42f*cosf(b));
                };
                d.patch(54,12,ring,[&](V p,V n,float u,float v){
                    return chrome(n,d.cam.view(p),.38f)+V(94,66,37);
                },Gouraud{},true);
                seam([&](float v){return tab(.093f,v)+B.y*1.61f;},87,1.33f,V(231,198,163),.81f);
                seam([&](float v){return tab(.586f,v)+B.y*1.71f;},104,1.37f,V(248,217,183),.89f);
            }
            if(close&&side>0&&pattern.open>.01f){
                float far=.738f;
                V base=tab(.58f,far);
                float r=6.27f*pattern.open;
                d.orb(seat.at(base+tz*1.47f),V(r,r*.87f,1.49f),29,12,[&](V p,V n,float,float){
                    V c=chrome(n,d.cam.view(p),.28f);
                    return mix(c,V(139,177,201),.53f);
                });
            }
            seam([&](float v){return tab(.84f,v)+B.y*.73f;},85,1.12f,V(149,156,164),.61f,3);
            seam([&](float v){return tab(.93f,v);},51,1.2f,V(64,92,117),.83f,4);
            seam([&](float v){return tab(1.f,v);},51,2.4f,V(4,7,13));
            seam([&](float v){return tab(.978f,v)+B.y*.66f;},51,1.3f,V(127,137,149),.72f);
            seam([&](float u){return tab(u,.063f)+B.y*.51f;},41,1.11f,V(140,160,175),.64f,3);

        }
    }
    void skirt(){
        Drape fabric(t);
        Step steps[2]={footprints(-1),footprints(1)};
        auto surround=[&](float x,float y,float z,float a,bool coat){
            float f=-10000;
            for(auto &st:steps){
                float j=y-st.knee.y;
                V lower=st.knee+(st.ankle-st.knee)*(j/(st.ankle.y-st.knee.y));
                V upper=st.knee+(st.hip-st.knee)*(j/(st.hip.y-st.knee.y));
                V knee=B.local(mix(lower,upper,smooth(-103,103,j))-B.o);
                float gap=x-knee.x;
                float envelope=67+12*smooth(st.knee.y-63,st.knee.y+81,y)+(coat?25:0);
                float push=knee.z+envelope-.0021f*gap*gap;
                f=.5f*(f+push+sqrtf(sq(f-push)+324));
            }
            float delta=f-z;
            return z+.5f*(delta+sqrtf(delta*delta+361))*smooth(.06f,.76f,cosf(a))*smooth(-790,-1033,y);
        };
        // Front and back cloth layers respond to the knees through a smooth
        // envelope. A delayed wave propagates from hip to hem on each transfer.
        auto cloth=[&](float u,float v,bool coat,float side){
            float phase=s.phase-.71f*v+.09f*sinf(t*2.15f);
            float sweep=cosf(phase);
            float flap=sinf(phase+.34f);
            V dynamics=close?V{}:fabric.at(coat,side,u,v);
            float strideLead=clamp((steps[1].ankle.z-steps[0].ankle.z)/537.f,-1.f,1.f);
            float gap=.084f+.551f*smooth(.01f,.59f,v);
            gap+=pow4(v)*(.067f+.041f*sweep+.048f*side*flap+.021f*sinf(3.9f*t+side));
            gap+=.07f*flap*side*smooth(.08f,.61f,v);
            gap+=.12f*strideLead*side*smooth(.18f,.89f,v);
            gap-=.081f*smooth(21,28,t)*smooth(.22f,.63f,v);
            float a=coat?mix(gap,PI,u):u*TAU;
            float opening=sinf(a)*side;
            float h=smooth(0,.33f,v);
            float rim=pow4(v);
            float length=681+(coat?49:0);
            float wave=9.2f*sinf(a*3+phase)+4.9f*sinf(11*a+side*1.31f)+8*opening;
            float leg=side*cosf(phase-.44f)*smooth(-.21f,.67f,cosf(a));
            float y=547+v*length+rim*(wave+18*leg+4.2f*sinf(5*v+side+t*3.8f))-dynamics.y;
            float width=126+38*h-16*smooth(.54f,.99f,v)+(coat?13+5*v:0);
            width+=5.7f*g((v-.34f)*4.1f);
            float depth=91+33*h+(coat?19:0)+11*v;
            float fold=(2+3.6f*v)*(sinf(a*11+.66f*sinf(v*6+phase))+.67f*sinf(16*a+4*v+.31f*flap));
            fold-=7.4f*g((abs(opening)-.48f)/.087f)*smooth(.17f,.66f,v);
            fold+=3.7f*sn(a*7,v*2.8f)*smooth(.17f,.86f,v);
            float bow=powf(v,2.16f)*(17*abs(sweep)-30*sweep*opening)*smooth(-.15f,.92f,cosf(a));
            float pleat=(coat?3.3f:5.4f)*smooth(.36f,.96f,v);
            fold+=pleat*(sin(23*a+.74f*v+1.1f*flap)*.55f+sin(13*a+v*2.74f+side*.91f)*.72f);
            fold+=.36f*dynamics.x;
            float lateral=(10*sinf(phase-.3f)+3.2f*sinf(2*phase+.54f))*smooth(.05f,.82f,v);
            float counter=sin(atan2f(B.x.y,B.y.y))*y;
            lateral-=counter*smooth(.05f,.51f,v)*1.04f;
            lateral+=1.17f*dynamics.z+rim*8.3f*flap;
            lateral-=smooth(21,26,t)*smooth(.31f,.89f,v)*(16.8f+7.6f*s.weight);
            float x=opening*(width+fold)+lateral+2.3f*v*sinf(18*v+2*phase);
            float z=(depth+fold+.77f*dynamics.x)*cosf(a)+bow-21-5*v;
            if(!coat)z+=rim*37*smooth(-.2f,.54f,cosf(a));
            V hip=B(x,-y,surround(x,-y,z,a,coat));
            hip.x-=v*(10*s.weight+side*.43f);
            return hip;
        };
        // The longer black wrap comes around both hips as the turn settles.
        if(fade>.7f){
            // Inner facing visible beneath the far skirt panel.
            d.patch(17,69,[&](float u,float v){
                V a=B(-65,-329-554*v,98+32*sinf(PI*v));
                V b=B(-177+4*sinf(6*v),-449-502*v,36+23*fade);
                return mix(a,b,u)-B.z*(27*sin(PI*u));
            },[&](V p,V n,float u,float v){return hide(p,n,.36f,.47f)*V(.57f,.68f,.69f);});
            d.patch(93,97,[&](float u,float v){
                float y=434+531*v;
                float a=u*TAU;
                float rad=154-16*g((y-486)/78.f)+41*smooth(539,756,y);
                float folds=3.2f*sin(14*a+5.4f*v)+2.11f*sinf(9*a-4*v);
                return B((rad+folds)*sinf(a),-y,(81+folds+47*smooth(482,698,y))*cosf(a)+7);
            },[&](V p,V n,float u,float v){
                float width=smooth(.64f,.16f,cosf(TAU*u));
                return V(2,4,9)+hide(p,n,.29f,.46f)*width;
            },Gouraud{},true);
        }
        d.part=Part::satin;
        d.patch(121,85,[&](float u,float v){return cloth(u,v,false,1);},
        [&](V p,V n,float u,float v){
            V radial=B.dir(V(sinf(u*TAU),0,cosf(u*TAU)));
            n=unit(n+radial*.81f);
            float hot=pos(dot(n,unit(V(-.26f,.16f,1))));
            float occ=smooth(.34f,.89f,cosf(u*TAU));
            float rim=.57f+.37f*smooth(.26f,.91f,v);
            float sideLight=pow4(pos(dot(n,unit(V(-.64f,.26f,.72f)))));
            float grazing=1-clamp01(dot(n,d.cam.view(p)));
            float reflected=pow8(pos(dot(n,unit(V(.78f,.36f,.69f)))));
            V c=V(14,1,6)+V(85,0,15)*hot*occ*rim;
            c+=V(16,4,7)*sideLight+V(23,4,5)*reflected+V(11,12,24)*sq(grazing);
            float fold=.6f+.34f*smooth(.16f,.76f,v)+sn(52*u,32*v)*.034f;
            float hem=1-.24f*smooth(.98f,.993f,v);
            float seam=1-.18f*g((v-.981f)*281);
            c*=hem*seam;
            c*=fold*(1-.29f*g((v-.39f)*3.8f));
            return mix(c,V(4,5,10),fade);
        },Gouraud{},true);
        d.part=Part::coat;
        for(float side:{-1.f,1.f}){
            d.patch(98,79,[&](float u,float v){return cloth(u,v,true,side);},[&](V p,V n,float u,float v){
                float shade=smooth(-.41f,.86f,dot(n,unit(V(-.67f,.44f,.48f))));
                float ridge=pow4(1-clamp01(dot(n,d.cam.view(p))));
                float flux=.68f+.24f*sinf(27*u+v*2+side)+.37f*v+.069f*sn(26*u,v*31);
                float stripe=pow8(pos(dot(n,unit(V(-.93f,.13f,.48f)))));
                float roll=smooth(.08f,.42f,u);
                V c=V(3,4,10)+V(11,12,19)*(shade*flux)+V(11,14,22)*ridge;
                c+=V(17,31,47)*stripe*.61f;
                c*=1-.39f*roll+.08f*sn(v*27,u*24);
                return c;
            });
            seam([&](float v){return cloth(.003f,v,true,side);},91,3.7f,V(2,2,9));
            seam([&](float v){return cloth(.012f,v,true,side);},93,1.53f,V(26,30,37),.68f,4);
            seam([&](float u){return cloth(u,.985f,true,side);},89,2.86f,V(9,10,17));
        }
    }
    float ground()const{return -1621.f+12*cosf(s.phase*2-.31f)-3.14f*cosf(3.3f*t)-9.1f*g((t-2.08f)/.71f);}
    struct Step{V ankle,knee,hip;Mat foot;float weight;};
    Step footprints(float side)const{
        float p=fract(.5f*(stride+(side>0?1:0)))*2;
        static constexpr float stridePose[][5]={
            {0,272,0,9,46},{.123f,205,0,0,45},{.42f,44,0,0,41},{.8f,-163,0,-3,38},
            {1,-271,3,-15,36},{1.16f,-345,19,-34,43},{1.32f,-352,46,-43,59},
            {1.53f,-107,78,-29,90},{1.71f,145,60,-10,99},{1.855f,264,30,7,77},{2,272,0,9,46}};
        auto r=track(p,stridePose);
        float footX=side*r[3]+5.2f*sinf(.62f*s.phase)+8.4f*s.weight+2.1f;
        float toeYaw=-10.6f+23.1f*smooth(1.26f,1.77f,p)*smooth(2,1.82f,p);
        // Her far heel crosses the centre line twice in the opening while
        // the leading foot turns out, then plants and pivots on its ball.
        float first=smooth(.443f,.76f,t)*smooth(1.43f,1.02f,t);
        float third=smooth(2.86f,3.21f,t)*smooth(4.38f,3.66f,t);
        if(side<0){
            footX-=31*first+49*third;
            toeYaw+=16*first+21*third;
        }else{
            footX+=18*first+44*third-31*g((t-1.43f)/.27f)+8*smooth(.71f,.04f,t);
            toeYaw+=8*first+9*third-5*g((t-1.39f)/.24f);
        }
        // Her first long step lands to the outside. In the next pair the
        // right boot travels across her midline as the skirt swings back.
        float outward=smooth(13.16f,12.68f,t);
        float crossStep=smooth(12.75f,13.25f,t)*smooth(13.98f,13.51f,t)
                       +.79f*smooth(14.68f,15.2f,t)*smooth(16.07f,15.59f,t);
        footX+=side*17.f*outward;
        footX-=side*(side>0?42.f:8.f)*crossStep;
        footX-=side*11.f*smooth(1.19f,1.64f,p)*smooth(2.f,1.81f,p);
        footX+=side*6.f*sinf(2.1f*t+side);
        toeYaw+=outward*9.4f+4.1f*crossStep;
        toeYaw+=3.81f*sinf(t*2.65f+side);
        toeYaw+=11.1f*sq(pos(sinf(.63f*t+1.9f)))*smooth(3.5f,6.7f,t);
        Mat rotation=yaw(side*(toeYaw+3.1f*sinf(t*2.13f+side)))*pitch(r[2]);
        float low=min(rotation(0,-101,-31).y,min(rotation(0,-100,109).y,rotation(0,-88,166).y));
        float ankleHeight=ground()-low+r[1]+7.5f*smooth(1.1f,1.54f,p)*smooth(2.f,1.77f,p);
        V ankle(footX,ankleHeight,r[0]-31);
        V hip=B(side*68+11*sinf(s.phase),-703+9*side*walk+6*side*s.weight,-32-28*walk*side);
        hip.x-=B.x.y*493;
        hip.x-=14.1f*smooth(21,26,t);
        V axis=unit(ankle-hip);
        V d=unit(Z-axis*axis.z-X*side*.067f);
        float L=length(ankle-hip);
        float mid=(sq(431)-sq(437)+L*L)/(2*L);
        V knee=hip+axis*mid+d*sqrtf(max(0.f,431*431-mid*mid));
        Mat foot=rotation.at(ankle);
        return {ankle,knee,hip,foot,smooth(77,1,r[1])};
    }
    void legs(){
        Portrait body(d,s);
        for(float side:{-1.f,1.f}){
            Step step=footprints(side);
            auto [ankle,knee,hip,foot,weight]=step;
            auto shin=[&](float u,float v,bool boot){
                V axis=unit(knee-ankle);V x=unit(cross(axis,Z)),z=cross(x,axis);
                float a=u*TAU;
                float f=boot?(v*.479f-.078f):v;
                V p=mix(ankle,knee,f);
                float radius;
                if(boot){
                    radius=34.8f+5.5f*v+3.1f*g((v-.15f)*5)-2.4f*g((v-.47f)*7);
                    radius+=(1.83f*sinf(55*v+1.67f*sinf(a*2))+.62f*sinf(24*v+3*a))*g((v-.36f)*3.77f);
                    radius+=.96f*g((v-.976f)*91);
                    radius+=.61f*sn(13*sinf(a),21*v);
                }
                else radius=29.1f+14.7f*g((v-.64f)*4)+10.3f*v;
                if(!boot)radius*=1-.89f*smooth(.76f,.968f,v);
                return p+x*(radius*sinf(a))+z*((radius+4)*cosf(a)-14*g((f-.7f)*6));
            };
            d.patch(32,26,[&](float u,float v){return shin(u,v,false);},[&](V p,V n,float u,float v){
                float key=pow4(pos(dot(n,unit(V(.41f,.31f,.76f)))));
                float fill=pos(dot(n,unit(V(-.94f,.23f,.54f))));
                float back=smooth(-256.f,113.f,p.z);
                float occlusion=.96f-.67f*smooth(.55f,.93f,v);
                V c=V(112,81,69)+V(91,80,68)*key+V(67,76,89)*fill;
                return c*((.46f+.54f*back)*occlusion);
            },Gouraud{},true);
            d.patch(66,65,[&](float u,float v){return shin(u,v,true);},
                [&](V p,V n,float u,float v){return patent(p,n,u,v);},Gouraud{},true);
            seam([&](float u){return shin(u,.988f,true);},49,2.46f,V(46,61,81));
            seam([&](float u){return shin(u,.965f,true);},48,2.16f,V(7,8,13));
            seam([&](float v){return shin(side*.044f,.24f+.74f*v,true)+Z;},64,1.98f,V(89,94,107),.53f,4);
            seam([&](float v){return shin(side*.047f,.24f+.74f*v,true)+Z;},64,1.66f,V(7,8,13));
            seam([&](float v){return shin(side*.244f,v,true);},43,2,V(131,126,114),.71f,3);
            auto shoe=[&](float u,float v){
                float z=mix(-64.f,172.f,v),a=TAU*u;
                static constexpr float cut[][4]={
                    {-64,3,-27,-55},{-54,30,11,-61},{-29,42,32,-62},{16,41,44,-66},{52,41,11,-82},
                    {94,42,-38,-95},{131,40,-54,-93},{156,29,-58,-89},{168,19,-64,-87},{172,2,-71,-81}};
                auto r=track(z,cut);
                float h=mix(r[2],r[1],.5f+.5f*signedpow(cosf(a),.72f));
                float crease=(1.34f*sinf(47*v+3*sinf(a))+.79f*sinf(76*v+cosf(2*a)))*g((z-71)/29);
                h+=crease*pos(cosf(a));
                return foot(r[0]*signedpow(sinf(a),.79f)+.05f*z*side,h,z);
            };
            d.patch(71,56,shoe,[&](V p,V n,float u,float v){return patent(p,n,u,v);},Gouraud{},true);
            d.patch(30,13,[&](float u,float v){
                float a=TAU*u;
                return foot((29+7*v)*signedpow(sinf(a),.52f),-101+49*v,(19+9*v)*signedpow(cosf(a),.52f)-31);
            },flat(V(4,4,9)),Gouraud{},true);
            d.patch(39,8,[&](float u,float v){
                float a=TAU*u;
                float q=signedpow(cosf(a),.74f);
                float w=signedpow(sinf(a),.7f);
                float rise=6*smooth(.52f,1,q)+13*smooth(-.42f,-1,q);
                return foot(4*side+(42.1f+.71f*sinf(v*PI))*w,-101.3f+v*13+rise,109+62*q);
            },[&](V p,V n,float u,float v){
                return V(3,4,8)+V(14,19,22)*pos(dot(n,unit(V(.31f,.17f,.61f))))*g((v-.83f)*17);
            },Gouraud{},true);
            d.orb(foot.at(foot(4*side,-97.3f,108)),V(41,3,58),27,7,flat(V(4,5,8)));
        }
    }
    struct Elbow{V start,mid,end;float reach,swing;};
    Elbow armPose(float side)const{
            float reach=smooth(55.1f,58.9f,t);
            float swing=(close?.23f:(side<0?.83f:1.08f))*side*(cosf(s.phase-.22f)+.16f*sinf(2.6f*t+side));
            float tighten=fade*(1-smooth(56,58,t)*.68f);
            V start=B((159+4.8f*side*s.weight-14*tighten)*side,-226+5.7f*side*walk-13*tighten,-7);
            V delta0((48+10*sinf(3*t)+3.5f*side*s.weight-15*tighten)*side,-269,swing*83-39);
            V delta1((19+(side<0?28:0)+5.48f*sinf(s.phase-.82f))*side,-265,swing*136+69);
            if(!close){
                // The bag restrains the right arm. Her free hand arcs toward
                // the front of the dress as that elbow bends.
                delta1.x+=side<0?7.f-6.51f*sinf(s.phase-.95f):-24.f*swing;
                delta1.z+=13.f*sinf(s.phase-.84f)*side;
                delta0.x+=side<0?-2.f:3.7f;
            }
            if(close){
                float load=smooth(1577,1597,s.frame)*smooth(1678,1649,s.frame);
                start+=B.dir(V(side<0?-14.f:-17.f,4,11))*load;
                float glance=smooth(1544,1566,s.frame)*smooth(1607,1591,s.frame);
                start+=B.dir(V(side<0?18.f:-12.f,-3.f,4.f))*glance;
                if(side>0)start+=B.dir(V(-10,-7,9))*(load*smooth(1605,1648,s.frame));
                delta0.x-=(side>0?19.f:32.f)*load;
                delta0.z+=63.f*load;
            }
            if(side>0){
                delta0=mix(delta0,V(61,-233,49),reach);
                delta1=mix(delta1,V(-55,-227,176),reach);
            }
            Mat fall=close?B:yaw(s.swivel*.47f)*roll(B.x.y/DEG*.12f);
            V mid=start+fall.dir(unit(delta0)*292);
            V end=mid+fall.dir(unit(delta1)*290);
            if(side>0){
                mid=mix(mid,B(177,-393,23),reach);
                end=mix(end,B(69-31*smooth(58.8f,60,t),-591-8*sinf(2.7f*t),185),reach);
            }else{
                mid=mix(mid,B(-202,-456,42),reach);
                end=mix(end,B(-211,-604,82),reach);
            }
            if(close){
                float final=smooth(58.55f,59.99f,t);
                end+=V(-12+22*final,-18-20*final,0)*reach*float(side>0);
                if(side<0){
                    // Her far forearm falls away and the fingers slip behind
                    // the open front panel of the coat in the final tilt down.
                    mid=mix(mid,B(-189,-426,-6),reach);
                    end=mix(end,B(-191,-606,-53),reach);
                }
            }
            if(!close){
                Carry c=Carry::at(s.frame);
                V delta=side<0?c.grip:c.free;
                float sway=sinf(s.phase*2.17f-.31f*side);
                float relax=sin(t*8.11f+side);
                delta+=V(.9f*relax+1.9f*side*sway,1.87f*sway+.74f*relax,0);
                end+=delta;
                start+=V(.18f*delta.x,.14f*delta.y,0);
                // Two-link solve with shoulder compliance. Preserve the
                // established crease direction through the straight span.
                V axis=unit(end-start);
                float extent=length(end-start);
                V bend=mid-start-axis*dot(mid-start,axis);
                V pole=V(side*13,0,-43);
                pole-=axis*dot(axis,pole);
                bend+=pole*(1-smooth(3,41,length(bend)));
                float offset=extent*.5f+2;
                float L=max(294.f,extent*.503f+2.f);
                float d=sqrtf(pos(sq(L)-sq(offset)));
                V solved=start+axis*offset+unit(bend)*d;
                mid=mix(mid+delta*.35f,solved,.46f);
            }
            return {start,mid,end,reach,swing};
    }
    Mat handPose(float side,Elbow joint)const{
            auto [start,mid,end,reach,swing]=joint;
            float twist=side*(side<0?48+11*s.fling:45-33*reach+11*s.fling);
            Mat hand=(B*roll(side>0?-28*reach:2)*yaw(twist)*pitch(-7+13*swing)).at(end+Y*14);
            if(side>0){
                Mat finish=roll(-17.5f+2.14f*sinf(3.17f*t))*yaw(5.1f+4.1f*sinf(3.2f*t))*pitch(-4.5f);
                V y=unit(mix(hand.y,finish.y,reach));
                V x=unit(cross(y,mix(hand.z,finish.z,reach)));
                hand=Mat{x,y,cross(x,y),end+y*(18.f+28.f*reach)};
            }
            return hand;
    }
    void arms(){
        for(float side:{-1.f,1.f}){
            auto [start,mid,end,reach,swing]=armPose(side);
            auto shape=[&](float u,float v){
                float a=TAU*u;
                float height=.119f-.041f*fade;
                float p=clamp(v*(1+height)-height,-height,1.f);
                V axis=unit(mix(mid-start,end-mid,smooth(.37f,.62f,p)));
                V c=mix(start,mid,p*2);
                if(p>.5f)c=mix(mid,end,(p-.5f)*2);
                V dz=unit(cross(axis,B.x)),dx=unit(cross(dz,axis));
                float r=41.2f-9*p+5*g((p-.14f)*6)+4*g((p-.71f)*7);
                float transverse=sinf(a);
                float visible=cosf(a),lateral=transverse*side;
                float loose=.15f*sinf(t*1.42f+side)+.21f*walk;
                float shine=fade*(side>0?1.f:.58f);
                // Radial tension from the armhole and shoulder cap. The
                // peaks spiral partway around the arm as it pronates.
                float grip=smooth(.03f,.21f,p)*smooth(.53f,.27f,p);
                float phi=a*side+1.45f*p+.171f*sinf(6*p+swing);
                float body=(3.38f*sinf(6.21f*phi)+1.98f*sinf(9*phi+2*loose))*grip;
                body+=1.52f*sinf(14*a+9*p-1.5f*side)*g((p-.043f)*7);
                body-=5.12f*g((lateral+.53f-.51f*p)*12)*grip;
                body+=2.13f*g((lateral+.46f-.46f*p)*12)*grip;
                float spin=sinf(s.phase-.44f*p+.53f*side);
                auto fold=[&](float center,float width,float amp,float across,float sag,float angle){
                    float bend=cosf(a+angle+loose*.31f);
                    float diagonal=p-(center+across*lateral+sag*bend+.007f*spin);
                    float radius=diagonal/width;
                    float deep=.94f*g(radius)-.86f*g((radius-.91f)*1.52f);
                    float path=smooth(-.96f,.39f,bend);
                    return amp*deep*(.39f+.61f*path);
                };
                // The three elbow folds and the oblique ridge against the
                // cuff shorten on the inside of the bend, opening outside.
                body+=fold(.316f,.028f,5.81f,-.026f,.021f,-.51f);
                if(close){
                    float load=smooth(1533,1595,s.frame)*smooth(1697,1653,s.frame);
                    float shoulder=g((p-.081f)*7.13f);
                    float radial=a*side-2.41f*p+.149f*cosf(13.1f*p+.37f*spin);
                    body+=load*(fold(.161f,.021f,7.18f,.037f,.017f,-.13f)
                          +fold(.092f,.034f,4.91f,-.041f,.012f,.17f)
                          +fold(.201f,.029f,5.86f,.033f,-.011f,.13f));
                    body+=load*shoulder*(4.17f*cosf(6*radial+.11f*spin)+2.31f*cosf(10*radial-.71f));
                    body+=.61f*load*sn(24*u,31*p,739);
                }
                body+=fold(.391f,.021f,7.12f,.0071f,-.018f,.32f);
                body+=fold(.475f,.023f,8.71f,.032f,-.013f,.02f);
                body+=fold(.527f,.026f,6.38f,.043f,.014f,-.66f);
                body+=fold(.731f,.049f,8.92f,-.047f,.009f,.36f);
                body+=fold(.799f,.022f,8.61f,-.041f,.016f,-.31f);
                body+=fold(.866f,.018f,5.72f,-.018f,.031f,.39f);
                body+=2.25f*sinf(3*a+12*p+.26f*swing);
                body+=.73f*sn(7*u+1.51f*side,p*17);
                float dress=.48f+.31f*fade+.23f*reach;
                r+=body*dress*(1-.87f*smooth(.853f,.916f,p));
                r+=8.3f*sqrtf(pos(fade))*(1-.81f*p)-3*fade*(1-p);
                r+=reach*7.9f*g((p-.43f)*5);
                r+=3.31f*fade*g((p-.558f)*4.3f);
                r-=2.4f*(1-fade)*g((p-.17f)*5.4f);
                r*=sqrtf(max(.001f,1-sq(pos(-p/height))));
                r+=2.4f*smooth(.888f,.91f,p)+1.2f*g((p-.981f)*111);
                r+=.64f*g((p-.928f)*161)-.82f*g((p-.914f)*131);
                r+=.91f*g((p-.995f)*189);
                return c+dx*(r*sinf(a))+dz*((r+8.6f)*cosf(a));
            };
            d.patch(close?112:47,close?266:111,shape,[&](V p,V n,float u,float v){
                V c=hide(p,n,.67f+.18f*smooth(.04f,.22f,v),1.3f+.32f*fade,.013f*fade);
                return close?mix(c,light.kidskin(p,n,d.cam.view(p),u,v),.72f+.28f*fade):c;
            },[&](V c,int i,int j){return hideGrain(c,i,j);},true);
            for(float v:{.909f,.924f,.979f,.994f}){
                seam([&](float u){return shape(u,v);},85,1.67f,V(5,7,12));
                seam([&](float u){return shape(u,v+.0031f);},96,.78f,V(62,85,116),.63f,4);
            }
            seam([&](float v){return shape(.153f*side+.5f,v);},97,2,V(5,9,15));
            Mat hand=handPose(side,{start,mid,end,reach,swing});
            Hands(d,light,s,hand,side).draw();
            if(side<0&&!close){d.part=Part::bag;Satchel(d,light,s,hand).draw();d.part=Part::body;}
        }
    }
    void garments(){
        if(!close&&!d.receiver){d.part=Part::leg;legs();}
        if(!close||t>55){d.part=Part::coat;skirt();}
        d.part=Part::body;
        d.patch(90,46,[&](float u,float v){
            float a=TAU*u;
            float vz=sin(v*1.57f);
            float spread=132*smooth(.22f,.84f,v);float taper=41*smooth(.66f,0,v);
            return B((53+spread)*sinf(a),-149-taper-139*v+24*abs(sinf(a))*sinf(PI*v),-12+(46+54*vz-.71f*taper)*cosf(a));
        },[&](V p,V n,float u,float v){return hide(p,n,.87f,.54f);},Gouraud{},true);
        for(float side:{-1.f,1.f}){
            d.orb(B.at(B((137-13*fade)*side,-230-6*fade,-7)),V(59-11*fade,47-6*fade,56),44,32,[&](V p,V n,float,float){return hide(p,n,.86f,.65f);});
        }
        shirt();jacket();arms();
    }
    void render(){
        light.begin(s);
        d.receiver=&light;
        auto occluder=[&](Mat m,V size){
            d.orb(m,size,32,19,flat(V(0)));
        };
        occluder(s.head.at(s.head(0,5,5)),V(72,111,88));
        occluder(B.at(B(0,-98,-6)),V(47,89,48));
        for(float side:{-1.f,1.f}){
            V h=mix(s.head(76*side,-41,-31),B(101*side,-145,-49),.57f);
            occluder(B.at(h),V(39,103,52));
        }
        garments();
        d.receiver=nullptr;
        garments();
    }
};
