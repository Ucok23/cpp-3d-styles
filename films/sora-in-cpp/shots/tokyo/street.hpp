#pragma once
#include "signs.hpp"
#include "performance.hpp"

struct District {
    float time;
    bool close;
    float sky,lane,corner,k,lantern,bulb,other,shop,banner,bottom,exit;
    float crossline;
    Camera cam;
    explicit District(const Performance& p):time(p.t),close(p.close){
        // Street survey. Two vanishing directions, the wedge, overhead lamp,
        // colonnade and signs give anchors for optical drift through the bend.
        static const float route[][12]={
        //t  eyeline left wedge size  lamp  h   right store arrow h     close post
        {0,268,289,496,1,664,-98,777,1032,1340,-816,4500},
        {2,269,264,477,.987f,636,-62,748,982,1310,-717,4218},
        {4,269,239,448,.961f,601,-26,701,920,1234,-629,3874},
        {6,271,223,438,.933f,593,-12,679,905,1157,-518,3495},
        {8,273,205,432,.907f,591,12,665,849,1050,-420,3184},
        {10,274,229,450,.88f,598,43,687,821,1020,-351,2913},
        {12,276,259,487,.846f,625,66,715,832,1004,-261,2707},
        {14,278,296,520,.818f,657,95,729,832,987,-196,2534},
        {16,280,313,526,.788f,645,117,702,801,936,-125,2334},
        {18,283,313,531,.778f,646,133,693,801,899,-59,2081},
        {20,284,261,471,.75f,584,141,631,719,783,45,1842},
        {22,286,167,366,.723f,478,152,524,617,685,80,1621},
        {24,288,87,264,.705f,375,158,430,517,563,112,1437},
        {25,288,73,242,.692f,352,160,404,490,537,123,1342},
        {27,288,29,208,.673f,325,163,371,449,508,138,1175},
        {30,287,-46,137,.648f,253,166,298,368,431,148,1048},
        {32,285,-89,82,.625f,190,169,238,309,374,153,933},
        {33,284,-96,71,.617f,180,171,226,296,360,158,891},
        {34,284,-95,70,.6f,187,173,226,297,377,164,865},
        {35,283,-100,63,.595f,177,176,215,285,366,168,816},
        {36.6f,282,-107,55,.584f,177,177,208,281,363,171,790}};
        static const float detail[][7]={
        // t   eyeline arrow h   post    crossing
            {36.6f,292,359,184,968,836,88},{37.6f,292,282,178,896,806,14},
            {38.6f,291,222,171,891,787,-40},{39.6f,291,155,166,921,770,-106},
            {40.6f,290,116,164,952,751,-147},{41.6f,289,78,164,1015,738,-183},
            {42.6f,290,77,168,1053,722,-187},{43.6f,291,86,172,1082,700,-176},
            {44.6f,292,114,173,1037,681,-150},{45.f,292,126,177,1006,675,-134},
            {45.6f,291,150,178,956,666,-105},{46.33f,290,152,176,923,656,-117},
            {46.93f,289,121,177,877,648,-133},{47.6f,289,118,179,837,633,-148},
            {48.f,289,110,179,812,621,-149},{48.7f,291,74,181,745,605,-177},
            {49.f,291,55,180,727,601,-184},{49.6f,292,29,180,676,589,-197},
            {50.1f,292,19,182,655,583,-201},{50.6f,293,49,181,697,579,-198},
            {51.1f,293,73,180,769,573,-191},{51.62f,292,85,178,798,571,-176},
            {52.f,286,88,166,777,557,-161},{52.41f,277,84,139,756,538,-146},
            {52.6f,269,84,131,741,525,-139},{52.9f,252,92,104,730,484,-135},
            {53.1f,247,94,90,720,462,-138},{53.47f,243,102,83,704,455,-135},
            {54.1f,255,104,99,684,463,-120},{54.6f,263,130,112,906,472,-110},
            {55.1f,264,154,117,905,480,-90},
            {55.6f,261,163,113,899,467,-82},{56.1f,244,159,93,911,417,-87},
            {56.6f,210,124,61,887,366,-123},{57.1f,178,114,38,829,316,-135},
            {57.6f,149,100,6,794,270,-142},{58.1f,142,97,-2,794,255,-145},
            {58.6f,133,98,-11,788,239,-144},{59.1f,132,96,-11,775,238,-144},
            {59.6f,146,83,-4,745,250,-158},{60,159,74,8,705,258,-166}
        };
        if(close){
            auto w=track(time,detail);
            sky=w[0];banner=w[1];bottom=w[2];exit=w[3];crossline=w[4];other=w[5];
            k=.74f;corner=other-173;lantern=other-57;bulb=sky-139;shop=other+124;lane=corner-182;
        }else{
            auto a=track(time,route);
            sky=a[0];lane=a[1];corner=a[2];k=a[3];lantern=a[4];bulb=a[5];other=a[6];shop=a[7];banner=a[8];bottom=a[9];exit=a[10];crossline=1234;
        }
        cam={950,480,sky,V(0,1.11f,0)};
    }
};
#include "arcade.hpp"
struct Street : NightSigns {
    mutable Draw d;
    const District& L;
    bool mirrored;
    float t,S,W;
    V place(float x,float y,float ratio)const{
        return {(x-480)/ratio,1.11f+(S-y)/ratio,-950/ratio};
    }
    Vertex vertex(float x,float y,float scale,V c)const{
        return {d.proj(place(x,y,scale)),c};
    }
    Street(Film& f,const District& l,bool refl=false):d(f,l.cam),L(l),mirrored(refl),t(l.time),S(l.sky),W(l.k){
        if(mirrored)d.cam.eye.y=-d.cam.eye.y;
    }
    template<class Shader>void face(float x,float top,float bot,float r,float x1,float top1,float bot1,float r1,Shader shader)const{
        if(max(x,x1)<-1||min(x,x1)>961)return;
        if(top>bot||top1>bot1)return;
        d.quad(vertex(x,top,r,V(0,0,r)),vertex(x1,top1,r1,V(r1,0,r1)),vertex(x1,bot1,r1,V(r1,r1,r1)),vertex(x,bot,r,V(0,r,r)),[&](V uv,int i,int j){return shader(uv.x/uv.z,uv.y/uv.z);});
    }
    void wall(float x,float top,float bot,float r,float x1,float top1,float bot1,float r1,V color)const{
        if(max(x,x1)<-1||min(x,x1)>961)return;
        d.quad(vertex(x,top,r,color),vertex(x1,top1,r1,color),vertex(x1,bot1,r1,color),vertex(x,bot,r,color));
    }
    void rect(float x,float y,float w,float h,float r,V c)const{wall(x,y,y+h,r,x+w,y,y+h,r,c);}
    template<class Shader>void poster(float x,float y,float w,float h,float r,Shader shade)const{
        face(x,y,y+h,r,x+w,y,y+h,r,shade);
    }
    void bar(float x,float y,float x1,float y1,float w,float r,V c)const{
        float tx=(y-y1),ty=x1-x;
        float inv=w*.5f/sqrtf(tx*tx+ty*ty+.001f);
        tx*=inv;ty*=inv;
        d.quad(vertex(x+tx,y+ty,r,c),vertex(x1+tx,y1+ty,r,c),vertex(x1-tx,y1-ty,r,c),vertex(x-tx,y-ty,r,c));
    }
    void disc(float x,float y,float rad,float r,V c)const{
        if(x+rad<0||x-rad>960||y-rad>540)return;
        if(rad<1.25f){rect(x-rad,y-rad,rad*2,rad*2,r,c);return;}
        int n=rad>5?17:9;
        Vertex a=vertex(x,y,r,c),b=vertex(x+rad,y,r,c);
        for(int j=1;j<=n;j++){
            float u=j*TAU/n;
            Vertex e=vertex(x+rad*cosf(u),y+rad*sinf(u),r,c);
            d.triangle(a,b,e);b=e;
        }
    }
    void billboard(float x,float y,float width,float height,float ratio,int seed,int panels=1)const{
        if(x>960||x+width<0)return;
        rect(x-1.3f,y-1,width+3,height+4,ratio-.015f,V(29,28,34));
        rect(x-1.1f,y,width*.11f,height,ratio-.01f,V(86,91,107));
        poster(x,y,width,height,ratio,[&](float u,float v){return stack(u,v,seed,panels);});
        rect(x+width*.954f,y,width*.046f,height,ratio+.01f,V(163,168,177));
    }
    void farStreet(float van,float k,int seed)const{
        Dice R{unsigned(seed)};
        for(int side:{-1,1}){
            for(int j=0;j<24;j++){
                float factor=.1f+.9f*powf(j/23.f,1.7f);
                float x=van+side*factor*119*k;
                float width=(.43f+R()*.6f)*factor*86*k;
                float r=1.9f+factor*17;
                float top=S-(121+202*R())*factor*k;
                float ground=S+1.11f*r;
                float h=ground-top;
                V paint=mix(V(9,12,21),V(64,74,87),R());
                rect(x,top,width*side,h,r,paint);
                float y=top+2;
                for(int i=0;i<6;i++){
                    float wh=(.28f+R()*.61f)*width;
                    rect(x+width*.09f*side,y,wh*side,h*.1f,r+.043f,mix(deep,ice,pow4(R())));
                    for(int j=0;j<6;j++)if(R()>.6f)rect(x+wh*side*(.1f+.16f*j),y+R()*.026f*h,wh*.09f*side,h*.025f,r+.053f,(R()>.5f?ice:ivory)*R());
                    y+=h*.112f;
                }
                float yShop=S-factor*k*(38+R()*64);
                rect(x,yShop,width*side,ground-yShop,r+.07f,mix(V(33,36,38),V(256,221,184),R()));
                rect(x,yShop-4*factor*k,width*side,5*factor*k,r+.09f,paint*.67f);
                for(int i=0;i<4;i++)rect(x+i*.25f*width*side,yShop,width*.022f,ground-yShop,r+.093f,deep);
                float signH=(72+74*R())*factor*k;
                float signY=S-(129+125*R())*factor*k;
                int key=R()>.59f?6+(iSeed(seed,j,side)%4):iSeed(seed,j,side)%3;
                billboard(x-7*factor*k,signY,13*factor*k,signH,r+.12f,key,1+(j%3));
                for(int m=0;m<4;m++){
                    disc(x+8*factor*side*R(),yShop+R()*.21f*signH,1+R()*3*factor,r+.16f,(R()>.68f?ivory:ice)*1.19f);
                }
            }
        }
        for(int i=2;i<3;i++){
            float rk=powf(.6f,i),width=(117*rk)*k;
            float y=S-rk*94*k;
            rect(van-width,y,2*width,5*rk*k,10.8f-i,V(103,117,142));
            for(int side:{-1,1}){
                disc(van+.56f*width*side,y+1,10*rk*k,11-i,ivory*1.5f);
                rect(van+.56f*width*side-3,y-8,7,2,11.2f-i,grey);
            }
        }
    }
    static int iSeed(int seed,int j,int side){return int(hash32(seed+j*69+side*713)%333);}
    void darkTower()const{
        if(L.lane<-80)return;
        float x=L.lane,y=S-191*W;
        rect(x-34,y,113,238*W,3,V(2,6,11));
        for(int row=0;row<3;row++){
            for(int i=0;i<13;i++){
                float q=rnd(91+row*71+i);
                float xx=x+W*(2+3.6f*i),yy=y+W*(6+10*row);
                V c=(q<.35f?gold:q<.58f?white:q<.76f?rose:jade);
                rect(xx,yy,2.7f*W,3.7f*W,4,c*(.2f+.76f*rnd(i*81+row)));
            }
        }
    }
    void tree(float x,float sc,float r,int seed)const{
        float y=S+1.11f*r;
        rect(x-3*sc,y-110*sc,5*sc,110*sc,r,V(41,34,34));
        Dice rng{unsigned(seed)};
        for(int i=0;i<153;i++){
            float v=rng(),h=rng()*2-1;
            float dx=h*(6+11*v);
            float yy=y-(158-121*v)*sc;
            V c=mix(V(12,28,19),V(69,86,49),(.25f-.23f*h)*rng()+.45f*rng());
            disc(x+dx*sc,yy,sc*rng()*6,r+.09f*v,c);
        }
    }
    void cornerStore()const{
        float x=L.corner,r=39*W;
        float left=x-106*W,rr=x+48*W,right=x+159*W;
        float ground=S+r*1.11f;
        auto wallPanels=[&](float u,float v){
            float b=fract(u*8),h=fract(v*12);
            V c=V(68,84,108)*(.7f+.23f*v+.18f*rnd(int(u*8)+int(v*12)*81));
            if(b<.04f||h<.035f)c*=.51f;
            if((v>.33f&&v<.42f)||(v>.51f&&v<.56f)){
                c=V(23,36,54);
                if(b<.27f)c=V(89,106,127);
                if(h>.64f)c+=V(41,50,64);
            }
            if(v>.81f)c=mix(deep,V(139,115,94),(.41f+.36f*rnd(int(u*8))));
            if(v>.87f){
                c=V(73,57,59)*(.9f+.1f*sinf(128*u));
                if(b<.08f)c*=.5f;
                if(v>.923f&&b>.2f)c+=V(52,46,34);
            }
            return c;
        };
        face(left,S-r*8.64f,S+r*.73f,r*.66f,x,S-r*13,ground,r,wallPanels);
        face(x,S-r*13,ground,r,rr,S-r*12.4f,S+r*1.08f,r*.98f,wallPanels);
        face(rr,S-r*12.4f,S+r*1.08f,r*.98f,right,S-r*7.4f,S+r*.66f,r*.61f,[&](float u,float v){
            float g=fract(u*6.0f),h=fract(v*13.6f);
            V c=V(65,42,39);
            if(v>.21f&&v<.73f){
                c=mix(V(212,111,16),V(329,237,72),rnd(int(v*13.6f)*48+int(u*6)));
                if(v<.43f)c=mix(V(203,218,250),V(227,31,29),rnd(int(u*9)));
            }
            if(g<.081f||h<.085f)c*=.18f;
            if(v>.76f&&g>.16f)c=mix(V(82,74,72),white,rnd(int(u*6)+416));
            return c;
        });
        // Large white advertising wall; irregular brush marks are illuminated from behind.
        float top=S-267*W+22*smooth(11,28,t),bot=S-74*W+19*smooth(11,28,t);
        wall(x-57*W,top+45*W,bot+9*W,r*.89f,x+2*W,top-5*W,bot+3*W,r+.1f,V(17,23,35));
        face(x-55*W,top+46*W,bot+6*W,r*.891f,x,top,bot,r+.21f,[&](float u,float v){
            V c=white*1.025f;
            if(v>.53f&&v<.76f)c=mix(c,V(255,164,172),.71f*glyph.row(u*1.1f,(v-.53f)*4.34f,3,157));
            if(v<.21f)c=mix(c,aqua,.47f*glyph(16,u,v*4.8f));
            if(v>.77f&&v<.84f&&u>.45f&&u<.86f)c=V(47,84,106);
            return c;
        });
        float adx=x+5*W,ady=S-171*W;
        rect(adx-2,ady-2,47*W,84*W,r+.28f,V(18,31,41));
        poster(adx,ady,43*W,77*W,r+.36f,[&](float u,float v){
            V c=v<.51f?aqua*1.22f:white;
            if(v<.51f)c=mix(c,white,glyph.row(u*1.01f,v*2,2,41));
            else c=mix(c,blue,.78f*glyph.row(u,(v-.51f)*2.3f,3,223));
            return c;
        });
        rect(x+18*W,S-241*W,15*W,41*W,r+.09f,V(111,112,103));
        disc(x+23*W,S-219*W,15*W,r+.21f,V(76,90,121));
        bar(x+22*W,S-234*W,x+23*W,S-203*W,7*W,r+.28f,V(242,207,81));
        billboard(x-112*W,S-219*W,13*W,152*W,r*.82f,2,2);
        billboard(x-83*W,S-187*W,12*W,108*W,r*.81f,9,2);
        billboard(x+52*W,S-334*W,15*W,216*W,r+.72f,5,3);
        billboard(x+73*W,S-194*W,12*W,136*W,r+.61f,0,3);
        billboard(x+119*W,S-274*W,18*W,170*W,r*.86f,1,2);
        billboard(x+119*W,S-133*W,11*W,96*W,r*.87f,9,2);
        tree(x-86*W,W,r+.2f,893);
        tree(x-242*W,W*.86f,r+.67f,222);
        for(int j=0;j<5;j++){
            float px=L.other-W*(108-14*j);
            tree(px,W*(.57f-.045f*j),r*(.82f-.05f*j),55+j*41);
        }
    }
    void rightShop()const{
        float x=L.shop,r=53*W;
        float left=L.other+37*W;
        float ground=S+1.11f*r;
        if(x<12)return;
        face(left,S-292*W,S+.72f*r,r*.67f,x,S-463*W,ground,r,[&](float u,float v){
            float i=fract(u*9),j=fract(v*13);
            V c=V(107,92,97)*(1+.1f*sn(83*u,v*37));
            if(i<.031f||j<.012f)c*=.32f;
            if(v>.71f)c=V(19,32,52)*(1+.25f*sinf(v*928));
            if(v>.68f&&v<.71f)c=V(12,19,31);
            if(v<.42f)c=V(26,46,66)*(1+.42f*sn(35*u,11*v));
            if(i<.071f&&v<.49f)c+=V(73,77,88);
            return c;
        });
        if(!L.close)face(x,S-382*W,ground,r,x+161*W,S-519*W,ground+24,r*1.42f,[&](float u,float v){
            V c=V(40,39,39);
            float q=fract(u*3.2f);
            if(v>.71f){
                c=mix(V(61,47,61),V(236,199,150),.5f+.4f*sn(16*u,11*v));
                c+=V(63,53,58)*sn(u*39,v*41);
                if(q<.074f||v>.977f)c=deep;
            }
            if(v>.57f&&v<.71f&&u<.24f)c=mix(V(94,82,75),deep,glyph.col(u*4,(v-.57f)*7.14f,2,18));
            return c;
        });
        billboard(left-4*W,S-322*W,23*W,226*W,r*.76f,5,2);
        billboard(left+25*W,S-185*W,13*W,98*W,r*.87f,0,2);
        billboard(x-15*W,S-328*W,26*W,230*W,r+1.6f,2,4);
        poster(x-15*W,S-99*W,26*W,150*W,r+1.68f,[&](float u,float v){
            if(v>.21f&&v<.39f){
                float rr=hypotf(u-.48f,(v-.3f)*5.4f);
                return rr<.39f?gold*(.88f+.12f*sinf(rr*86)):V(5,8,14);
            }
            return mix(V(4,6,10),ivory,glyph.col(u,v,7,18));
        });
        float farX=L.other-67*W;
        billboard(farX,S-172*W,22*W,118*W,28*W,6,2);
        bar(L.other-119*W,S-137*W,L.other+71*W,S-157*W,5*W,31*W,V(81,108,138));
        disc(L.other+15*W,S-141*W,9*W,31.5f*W,ivory);
        disc(L.other-64*W,S-133*W,9*W,31.5f*W,ivory);
        for(int i=0;i<10;i++)disc(L.other-53*W+i*6*W,S-112*W+sinf(i*.7f)*8*W,1.51f*W,30*W,ivory);
    }
    void streetLamp()const{
        float x=L.lantern,y=L.bulb,r=43*W;
        float width=(106-25*smooth(9,21,t))*W;
        float k=W;
        float ground=S+1.11f*r;
        float mast=x-17*k;
        bar(mast-4*k,ground,mast-4*k,y-81*k,10*k,r,V(37,43,59));
        bar(mast-7*k,ground,mast-7*k,y-81*k,2*k,r+.07f,V(94,104,118));
        bar(mast-4*k,ground,mast-4*k,ground-56*k,15*k,r+.12f,V(31,36,45));
        bar(mast-4*k,y+15*k,x,y+32*k,4*k,r+.14f,V(169,98,54));
        bar(x,y+32*k,x,y+13*k,4*k,r+.24f,amber);
        disc(x,y,21*k,r+.24f,V(50,16,22));
        disc(x,y,16*k,r+.32f,V(175,9,17));
        disc(x,y+4*k,10*k,r+.45f,V(435,217,137));
        disc(x,y+6*k,7*k,r+.64f,ivory*1.43f);
        rect(x-18*k,y-8*k,36*k,6*k,r+.96f,V(241,53,18));
        rect(x-10*k,y-14*k,20*k,4*k,r+1.11f,V(239,68,27));
        bar(mast-4*k,y-54*k,mast+192*k,y-65*k,4*k,r+.41f,V(68,93,125));
        poster(x+6*k,y-76*k,47*k,31*k,r+1.42f,[&](float u,float v){return mix(deep,white*1.25f,glyph.row(u,v,2,18));});
        float top=y+46*k+61*smooth(4.f,.01f,t);
        face(x-7*k,top,top+39*k,r+2,x+width-7*k,top-7*k,top+32*k,r+2.5f,[&](float u,float v){return avenue(u,v);});
    }
#include "arcade-store.hpp"
#include "frontages.hpp"
#include "district-lights.hpp"
    void paintDistrict()const{
        d.f.clear(V(2,6,15));
        farStreet(L.lane,W,51);farStreet(L.other,W,17);
        darkTower();
        farLights(L.lane,1902);farLights(L.other,2136);
        farArcade(L.lane,0);farArcade(L.other,1);
        northBlock();cornerStore();cinema();rightShop();eastSide();
        bladeSigns();streetLamp();signalPoles();colonnade();
    }
};
