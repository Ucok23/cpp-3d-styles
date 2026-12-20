#pragma once
#include "performance.hpp"

// A second camera faces away from the storefront. Its image covers the angular
// fields reflected by the two curved lenses and exists for this exposure only.
// Scene units here are metres. The pedestrian crossing is 11m from the wearer.
struct Opposite {
    const Performance &s;
    float t;
    Film glints;
    Draw r;
    vector<pair<V,V>> bulbs;
    float resolution;
    Opposite(const Performance& p):
        s(p),t(s.t),glints(p.close?1344:224,p.close?552:92),
        r(glints,Camera{185,435,198,{.086f*sinf(2.61f*t)+.044f*sinf(1.67f*t),1.615f+.033f*s.weight,.13f*sinf(2.01f*t)}}),
        resolution(glints.w/192.f) {}
    void box(V at,V span,V c){
        V a=at-span*.5f,b=at+span*.5f;
        V u{span.x,0,0},v{0,span.y,0},w{0,0,span.z};
        r.plane(b,b-u,b-u-v,b-v,c);
        if(at.x>0)r.plane(a,a+w,a+w+v,a+v,c*.67f);
        else r.plane(a+u,a+u+w,b,b-w,c*.69f);
        if(at.y<1.62f)r.plane(a+v,b-u,b,b-w,c*1.3f);
        else r.plane(a,a+w,a+w+u,a+u,c*.39f);
    }
    void lamp(V p,V color,float radius=.041f){
        V a=r.proj(p);
        if(a.z<0||a.y<-27||a.x<-27||a.y>=glints.h+27||a.x>=glints.w+27)return;
        float w=radius*resolution*37.f*a.z*.001f;
        bulbs.emplace_back(V(a.x,a.y,a.z),color*(.43f+clamp01(w*.62f)));
    }
    void gleam(){
        for(auto pair:bulbs){
            auto c=pair.first;V color=pair.second;
            int i=clamp(int(c.x+.5f),0,glints.w-1),j=clamp(int(c.y+.5f),0,glints.h-1);
            if(glints.z[j*glints.w+i]>c.z*1.017f)continue;
            float w=resolution*clamp(.21f+.0022f*c.z,.24f,1.06f);
            float support=5.1f*w;
            for(int y=max(0,int(c.y-support));y<min(glints.h,int(c.y+support+2));y++){
                for(int x=max(0,int(c.x-support));x<min(glints.w,int(c.x+support+2));x++){
                    float q=(sq(x-c.x)+sq(y-c.y)*.9f)/(w*w);
                    glints.at(x,y)+=color*(1.37f*expf(-q)+.086f*expf(-q*.101f)+.019f*expf(-q*.037f));
                }
            }
        }
    }
    void paving(){
        V eye=r.cam.eye;
        // Reflections in the wet stone travel with the lamps down the street.
        for(int y=0;y<glints.h;y++)for(int x=0;x<glints.w;x++){
            float u=(x+.5f)/resolution-87,v=39.6f-(y+.5f)/resolution;
            float mask=smooth(8,30,v);
            V c=V(10,10,17)+V(33,49,66)*(mask*smooth(6,42,abs(u)));
            if(v<0){
                float depth=-37*eye.y/v;
                float cross=u*depth/37+eye.x;
                float wet=sn(cross*1.6f,depth*4,71);
                float cell=sn(cross*16,depth*63,33);
                float a=u+2.3f*wet+.42f*cell;
                float f=smooth(0,10,-v);
                c=V(11,13,22)+V(21,25,35)*f;
                c+=V(13,18,22)*g((a+23)*.14f)*smooth(8,26,-v);
                c+=V(29,16,7)*g((a-5)*.89f)*g((v+13)*.27f);
                c+=V(61,36,21)*g((a-3.9f)*1.47f)*g((v+7)*1.76f);
                c+=V(27,41,53)*g((a+8)*.34f)*g((v+11)*.41f);
                c+=V(8,11,19)*g((a+43)*.089f);
                c+=V(4,4,6)*(wet*.79f+cell*.61f);
                c*=.51f+.49f*smooth(3.12f,4.95f,abs(cross)+depth*.16f);
            }
            glints.at(x,y)=c;
        }
        auto road=[&](float x,float near,float far,float width,V hue){
            r.patch(4,19,[&](float u,float v){
                float depth=mix(near,far,v);
                return V(x+width*(u-.5f),.018f,-depth);
            },[&](V p,V n,float u,float v){
                float wear=.84f+.13f*sn(p.x*4,p.z*1.6f)+.031f*sn(p.x*9,p.z*7);
                float sun=.96f-.34f*smooth(1.8f,4.8f,-p.x);
                return hue*(wear*sun*(.93f+.07f*sinf(.83f*t+p.x)));
            });
        };
        float approach=smooth(38.4f,37.21f,t)+.78f*smooth(38.39f,40.1f,t)*smooth(42.f,40.88f,t)
                    +.72f*g((t-49.41f)/.67f);
        if(approach>.003f)for(int i=0;i<6;i++)road(.126f+i*.387f,3.76f,6.73f,.197f,V(123,111,141)*approach+V(11,12,22));
        V cold(225,218,238);
        for(int i=0;i<7;i++){
            road(1.95f+1.99f*approach+.468f*i,2.886f,11.64f,.268f,cold);
            road(-4.03f+.489f*i,3.13f,11.39f,.247f,V(73,72,104));
        }
        for(int i=0;i<18;i++)road(-12.1f+.423f*i,3.56f,10.27f,.231f,V(74,98,138));
        for(int i=0;i<11;i++)road(-3.9f+.667f*i,10.97f,15.91f,.34f,V(87,88,109));
        road(5.63f,2.74f,29.6f,.12f,V(72,64,82));
        road(-4.37f,1.3f,21.6f,.17f,V(63,65,75));
    }
    void fronts(float side){
        Dice dice{side<0?601u:3107u};
        float gap=side<0?4.65f:6.11f;
        float x=gap*side;
        // A raised curb, shop windows inset behind masonry piers, entrance awnings.
        box({x+side*2.22f,.065f,-19.f},{4.4f,.13f,36.f},V(13,14,26));
        float d=2.52f;
        for(int i=0;i<13;i++){
            float width=dice.between(2.1f,3.79f),h=dice.between(5.f,12.4f);
            float k=d+.5f*width,ext=gap+dice.between(.95f,1.83f);
            float facade=side*ext;
            bool station=side>0&&(i<3);
            V shale=mix(V(14,20,31),V(52,37,49),dice());
            box({facade+side*3.95f,h*.5f,-k},{7.74f,h,width},shale*.77f);
            V warm=mix(V(9,10,18),V(59,37,41),dice());
            bool high=side<0&&(i==0||i==1||i==2||i==3);
            for(int floor=0;floor<4;floor++){
                float y=1.76f+floor*2.98f;
                float daylight=smooth(1.f,3.f,floor);
                V glass=warm*(.51f+.33f*dice())+V(9,19,27)*daylight;
                if(high&&floor==0)glass+=V(29,39,45);
                if(station&&floor==1)glass=V(38,69,101)+V(17,21,41)*dice();
                box({facade,y,-k},{.271f,2.53f,width*.97f},glass);
                for(int bay=0;bay<4;bay++){
                    float z=-(d+bay*width*.25f);
                    box({facade-.161f*side,y,z},{.129f,2.67f,.091f},shale*.46f);
                    if(dice()<.49f){
                        V c=high?V(156,132,99):V(49,35,32);
                        if(station)c=V(48,71,91);
                        box({facade-.149f*side,y+.64f,z-.41f},{.091f,.13f,.46f},c*dice());
                    }
                }
                box({facade-.212f*side,y-1.32f,-k},{.73f,.187f,width},shale);
                if(station&&floor==1){
                    // A glazed station concourse with its skylight behind.
                    float face=facade-.29f;
                    V sky=V(83,146,195);
                    for(int l=0;l<7;l++){
                        float z=-d-(l+.5f)*width/7;
                        float h=1.01f+.39f*sn(z*1.92f,i*2.f);
                        V c=mix(V(21,33,51),sky,smooth(12.f,4.f,-z))*dice.between(.76f,1.1f);
                        box({face,y+h*.31f,z},{.16f,h,width*.132f},c);
                        box({face-.17f,y-h*.11f,z},{.31f,.049f,width*.129f},V(47,61,63));
                    }
                }
            }
            box({facade-.25f*side,2.23f,-d},{.594f,4.3f,.19f},shale*.37f);
            V amber=V(231,141,79);
            if(i%4==1||high){
                float xx=facade-.51f*side;
                V where{xx,2.72f,-k};
                float gain=high?1.73f:.34f;
                V shell=side<0?V(121,81,42):V(116,49,27);
                box(where,{.28f,1.41f,.32f},shell*gain);
                box(where+V(-side*.16f,0,0),{.05f,1.4f,.21f},amber*(gain*.72f));
                for(int j=0;j<4;j++)lamp(where+V(-.29f*side,j*.29f-.47f,.19f),amber*(gain*.33f));
            }
            if(dice()<.46f)lamp({x-.05f*side,1.43f,-k},amber*dice.between(.48f,.92f));
            if(i>2&&(i%3!=2))lamp({facade-.69f*side,dice.between(2.3f,4.2f),-k},V(153,170,189));
            d+=width;
        }
    }
    void streetlight(float x,float z,float y,V color){
        box({x,y*.5f,-z},{.097f,y,.097f},V(10,12,19));
        box({x,.34f,-z},{.196f,.68f,.234f},V(11,13,21));
        box({x,y,-z},{.317f,.13f,.21f},V(20,22,36));
        lamp({x,y-.07f,-z+.113f},color,.071f);
    }
    void van(float x,float d,float yaw,float size,V paint,bool tail){
        Mat m=(::yaw(yaw)).at({x,.068f,-d});
        auto at=[&](float h,float u,float v){return m(h*size,u*size,v*size);};
        auto body=[&](float u,float v){
            float a=u*TAU;
            static constexpr float dims[][4]={
                {0,.78f,1.77f,.08f},{.21f,.951f,2.18f,.024f},{.46f,.948f,2.21f,.01f},
                {.63f,.902f,2.091f,-.061f},{.92f,.73f,1.481f,-.161f},{1,.472f,.81f,-.194f}};
            auto q=track(v,dims);
            return at(q[0]*signedpow(sinf(a),.31f),.12f+v*1.61f,q[1]*signedpow(cosf(a),.37f)+q[2]);
        };
        r.patch(36,21,body,[&](V p,V n,float u,float v){
            V eye=r.cam.view(p),rr=n*(2*dot(n,eye))-eye;
            V c=paint*(.58f+.32f*dot(n,eye));
            if(v>.61f&&v<.905f)c=V(7,7,12);
            c+=V(23,34,49)*g((rr.x+.39f)*6)*smooth(.024f,.93f,rr.y);
            c+=V(111,141,159)*g((rr.x-.67f)*19)*g((rr.y-.08f)*3)*smooth(.41f,.91f,v);
            return c;
        },Gouraud{},true);
        for(float side:{-1.f,1.f}){
            for(float z:{-1.1f,1.4f})r.orb(m.at(at(.84f*side,.291f,z)),V(.16f,.32f,.311f)*size,13,8,flat(V(6,8,16)));
            V bulb=at(.711f*side,.81f,2.067f);
            V c=tail?V(69,21,18):V(151,167,171);
            box(bulb,{.21f,.091f,.11f},c*.78f);
            lamp(bulb+Z*.139f,c,.039f);
        }
        box(at(0,.52f,2.26f),{.47f,.21f,.051f},V(33,39,46));
    }
    void people(){
        for(int j=0;j<14;j++){
            float h=1.59f+.21f*rnd(j+377);
            float stride=(j&1?-1.f:1.f);
            float a=(t-51)*.67f*stride+j*.73f;
            float d=4.68f+j*1.14f+.67f*stride*sinf(a);
            float x=5.97f-.77f*sinf(a);
            if(j==3)x=4.9f-.81f*sinf(a*.7f+1);
            if(j==4)x=1.3f+1.14f*sinf((t-51.1f)*.73f);
            if(j>8)x=-4.83f+.87f*cosf(a);
            V coat=mix(V(6,8,17),V(20,19,34),rnd(j+233));
            Mat body=yaw(42*sinf(a)).at({x,0,-d});
            V eye=body(0,h-.115f,0);
            r.orb(body.at(eye),V(.102f,.128f,.114f),13,7,flat(coat+V(8,1,1)));
            r.orb(body.at(body(0,h-.59f,0)),V(.249f,.443f,.193f),13,8,flat(coat));
            for(float s:{-1.f,1.f}){
                V knee=body(s*.112f,.45f,s*.113f*sinf(10*a));
                V shoe=body(s*.081f,.03f,s*.27f*sinf(10*a));
                r.line(body(s*.13f,h-.89f,0),knee,coat,coat,.143f);
                r.line(knee,shoe,coat,V(5,7,14),.116f);
                r.line(body(.232f*s,h-.37f,0),body(s*.31f,h-1.f,-s*.19f*sinf(10*a)),coat,coat,.106f);
            }
        }
    }
    // Across the intersection is a long gallery of glass. The warm lamps
    // hang above the pavement and become small, widely separated arcs in the
    // dark glasses. The lit facade slides across the two curved lenses.
    void concourse(){
        float pilot=smooth(50.93f,52.05f,t)*smooth(53.64f,53.12f,t);
        Dice dice{81243};
        float a=5.82f;
        V ink(6,8,13);
        V sky=mix(V(32,49,76),V(111,164,202),pilot);
        for(int j=0;j<9;j++){
            float z=-(2.2f+j*.987f);
            float y=3.24f+.24f*sinf(z*.83f);
            float h=1.31f+.81f*dice();
            V c=sky*(.61f+.36f*dice())+V(13,13,19)*(1-pilot);
            box({a,y,z},{.21f,h,.946f},c);
            box({a-.121f,y+h*.11f,z},{.043f,.041f,.883f},c*.52f);
            box({a-.134f,y-.33f*h,z},{.156f,.117f,.78f},c*.39f);
            for(int n=0;n<6;n++){
                float at=z-.415f+.149f*n;
                float top=.84f*dice()+.13f;
                box({a-.23f,y-.56f*h+top*.461f,at},{.093f,top,.145f},ink*(1+1.19f*dice()));
                if(n==3)box({a-.315f,y-.42f*h,at},{.137f,top*2,.026f},ink);
            }
            box({a-.19f,y,z-.468f},{.21f,h+.32f,.043f},ink);
            box({a-.321f,y-.511f*h,z},{.32f,.183f,.939f},ink);
            float slat=dice.between(.13f,.67f);
            V lobby=V(21,27,39)+V(37,18,14)*slat*(1-pilot);
            box({a-.23f,1.014f,z},{.71f,2.1f,.961f},lobby);
            box({a-.621f,1.41f,z},{.06f,.81f,.793f},ink);
            // Behind the glass a row of pendant lights and tables is broken by
            // the silhouettes of patrons at different depths.
            V amberLight=mix(V(224,124,64),V(197,179,129),slat);
            for(int row=0;row<3;row++){
                float w=z-.34f+.32f*row;
                float y=.87f+.41f*sn(j,row,213);
                float h=.341f+.67f*rnd(1771*j+row);
                box({a-.76f,y,w},{.101f,.21f,.14f},amberLight*(.19f+.07f*row));
                box({a-.88f,.51f*h,w-.05f},{.24f,h,.19f},lobby*.47f);
                if(rnd(91*j+row)>.57f){
                    float level=1.87f+.31f*row-.61f*slat;
                    lamp({a-.913f,level,w},amberLight*(.62f+.31f*pilot),.019f);
                }
            }
            if(j==3||j==7||j==1){
                float d=j==3?.26f:.14f;
                V amber=V(193,119,58)*(1-.63f*pilot);
                box({a-.73f,1.74f,z+d},{.13f,.14f,.07f},amber);
                lamp({a-.806f,1.74f,z+d},amber*.56f,.011f);
            }
        }
        // The lit upper deck of a vehicle moves past the nearest shop. It
        // occludes the amber signs when first visible in near profile.
        float pass=smooth(46.23f,47.66f,t);
        float travel=1.33f+.168f*sinf(t*3.77f)+pass*14.3f;
        if(travel<13.1f){
            float x=-3.97f;
            for(int i=0;i<8;i++){
                float z=-travel-1.04f*i;
                float level=dice.between(.47f,1.06f);
                V c=V(154,187,199)*level;
                box({x,1.93f,z},{.26f,3.13f,1.05f},V(33,40,49));
                box({x+.17f,2.49f,z},{.12f,1.12f,.98f},c);
                box({x+.23f,2.17f,z},{.071f,.48f,.87f},V(39,52,65));
                box({x+.19f,1.64f,z},{.081f,.24f,.99f},V(81,93,101));
                box({x+.24f,1.34f,z},{.16f,.07f,.84f},V(129,147,173));
                box({x+.27f,1.89f,z-.462f},{.14f,2.49f,.049f},V(181,197,211));
                if(i==3||i==5)lamp({x+.38f,2.17f,z+.16f},V(218,235,255),.058f);
            }
        }
        float x=-4.14f;
        for(float d:{4.03f,4.72f,5.19f,5.44f,6.83f,7.2f,8.44f,10.16f}){
            float top=3.15f+.81f*dice();
            V c=mix(V(211,54,16),V(255,201,88),dice());
            if(d>8)c=V(221,226,237);
            c=mix(c,V(117,136,163),.47f*g((t-45.83f)/.94f));
            box({x,top,-d},{.27f,2.29f,.22f},c);
            box({x+.148f,top-.02f,-d},{.06f,2.16f,.119f},c*1.14f);
            for(int j=-3;j<=3;j++){
                V glyph{x+.208f,top+.32f*j,-d};
                box(glyph,{.044f,.138f,.129f},V(247,229,196));
                if(j==0||j==3)lamp(glyph+X*.123f,c*.63f,.014f);
            }
        }
        box({x+.29f,1.085f,-6.84f},{.16f,.214f,5.37f},V(87,96,111));
        box({x+.31f,1.32f,-6.14f},{.13f,.053f,4.63f},V(119,129,151));
        box({x+.47f,2.74f,-7.74f},{.19f,5.4f,.147f},V(9,11,19));
        lamp({x+.58f,1.47f,-7.74f},V(176,31,21),.014f);
    }
    void render(){
        paving();fronts(-1);fronts(1);
        if(s.close)concourse();
        streetlight(-4.26f,4.63f,3.13f,V(181,153,103));
        streetlight(-3.91f,7.11f,3.71f,V(177,198,213));
        streetlight(.83f,9.63f,3.68f,V(158,161,163));
        streetlight(5.41f,6.61f,4.07f,V(253,219,162));
        streetlight(5.56f,8.42f,3.83f,V(183,157,123));
        streetlight(5.42f,12.5f,3.43f,V(194,154,101));
        streetlight(5.26f,23.54f,4.1f,V(193,149,101));
        for(float s:{-1.f,1.f})for(int i=0;i<5;i++){
            float d=15.f+i*4.63f;
            lamp({s*3.83f,.91f,-d},s<0?V(133,169,182):V(176,102,59),.083f);
            if(i%2==1)lamp({s*3.31f,4.4f,-d},V(157,174,192),.121f);
        }
        float run=.82f*sinf(t*.51f+.71f);float departing=12.41f*smooth(38.51f,37.21f,t);
        float coach=smooth(37.1f,40.52f,t)*smooth(42.87f,40.81f,t)+g((t-49.53f)*1.62f);
        if(coach>.008f){
            // The dark side of a slowly crossing bus brings a row of lights
            // and a red rear marker through both lenses at different times.
            float xc=7.36f*(1-coach)+.71f;
            V night{8,8,14};
            box({xc,1.938f,-4.36f},{3.66f,2.33f,2.22f},night);
            for(float spot:{-1.44f,-1.36f,-1.17f,-1.11f,-.81f,.34f,.47f,1.39f}){
                V f{xc+spot,1.75f+.106f*sinf(7.96f*spot),-3.22f};
                V base=spot<-1.2f?V(72,133,147):V(93,107,128);
                if(spot>1.f)base=V(182,78,34);
                box({f.x,f.y-.08f,f.z-.023f},{.16f,.094f,.039f},night*1.4f);
                if(spot<-.69f)lamp(f+Y*.36f,base*.49f,.016f);
                lamp(f,base,.031f);
            }
            box({xc-1.33f,1.68f,-3.22f},{.095f,.369f,.11f},V(221,6,28));
            for(int j=0;j<3;j++)lamp({xc-1.33f,1.53f+.113f*j,-3.13f},V(69,3,9),.041f);
            lamp({xc-1.89f,1.03f,-3.14f},V(173,162,159),.061f);
            lamp({xc-1.91f,.91f,-3.14f},V(146,146,151),.042f);
        }
        van(-.16f+run*.22f,6.61f+run+departing,-3.3f,.87f,V(13,13,21),true);
        van(-2.63f,7.77f+1.41f*sinf(t*.43f)+departing,4,.81f,V(13,14,18),false);
        van(-7.61f,12.1f,47,.89f,V(32,36,43),false);
        van(4.65f*sinf(t*.46f),16.1f,-78,.76f,V(31,23,30),true);
        people();
        // Tall sodium panel and two smaller red signals next to the traffic.
        box({1.16f,2.47f,-8.71f},{.183f,1.04f,.136f},V(226,126,53));
        box({1.28f,2.46f,-8.75f},{.136f,1.19f,.141f},V(76,39,22));
        if(coach<.86f)box({-3.03f,1.59f,-6.1f},{.12f,.62f,.084f},V(175,16,39));
        for(int j=0;j<4;j++)lamp({1.16f,2.09f+.251f*j,-8.61f},V(68,37,14));
        lamp({-3.03f,1.69f,-6.f},V(109,9,7)*smooth(.89f,.42f,coach));
        lamp({.49f,1.08f,-11.2f},V(244,123,47));
        lamp({.63f,1.11f,-11.2f},V(201,96,52));
        lamp({-2.21f,1.08f,-10.5f},V(149,197,231));
        lamp({-2.52f,1.07f,-10.5f},V(139,177,217));
        gleam();
    }
    V shade(float x,float y,float side)const{
        float angle=-s.headTurn;
        bool right=side>0;
        // Evaluate the field of the two wrapped lenses in angular millimetres.
        // The optical axes converge toward the bridge at steeper glancing angles.
        float head=.99f*angle+.0031f*sq(angle);
        float turn=smooth(8,38,-angle),across=smooth(8,39,angle);
        float center=right?3.9f:-35.2f;
        center+=.823f*head+(right?-5.61f:-52.31f)*across;
        // The inner corner of the far lens is shielded by the bridge. The
        // two apertures separate most at three-quarter view, before one turns
        // nearly edge on to the camera.
        float far=smooth(29,62,angle);
        if(!right)center-=5.1f*far;
        center-=turn*(right?7.1f:18.3f);
        float pan=smooth(7.f,24.f,-angle)*smooth(53.55f,52.8f,t);
        center-=pan*(right?15.8f:2.1f);
        float h=(right?-5.35f:-5.11f)-.72f*s.headLift;
        h-=1.46f*across+.31f*sinf(6.2f*t)+.167f*sinf(t*9.1f);
        float local=x-36.8f;
        float u=side*x-center-.0041f*local*local*side+.0028f*sq(y+6);
        u-=.21f*(right?1.f:-1.f)*(y+6)*smooth(12,31,abs(local));
        u+=.115f*sn(x*.32f,y*.48f);
        float v=y-h+.0014f*sq(local)+.0039f*sq(y+6)+.011f*local;
        v+=.027f*across*(x-27)-.041f*local*side;
        v+=.073f*sn(x*.46f,y*.34f);
        float field=(right?.94f:.92f)-.06f*across;
        if(!right)field-=.11f*far;
        u*=field;
        v*=.94f;
        float px=(87+u)*resolution-.5f,py=(39.6f-v)*resolution-.5f;
        float drift=s.turnRate*.0167f*resolution*(right?.89f:1.01f);
        float radius=(.28f+.14f*turn)*resolution;
        int samples=min(16,3+int(abs(drift)*.61f));
        V c(0);
        for(int j=0;j<samples;j++){
            float offset=(j+.5f)/samples-.5f;
            float q=2.4f*j+.41f;
            c+=glints.sample(px-drift*offset+radius*cosf(q),py+radius*sinf(q));
        }
        c*=1.f/samples;
        float incident=smooth(4,28,abs(local));
        float tint=(right?.91f:.76f)*(1-.21f*smooth(49,74,angle));
        if(!right)tint*=1-.21f*far;
        float tilt=smooth(1474,1497,s.frame)*smooth(1607,1596,s.frame);
        float outer=smooth(8,31,abs(local));
        float lane=smooth(-6,-16,y);
        if(!right)tint*=1-.51f*lane*smooth(12,26,u)*tilt;
        float mirrorOcclusion=smooth(27,48,angle)*smooth(6,21,-v);
        c*=tint*(1-.17f*incident)*(1-.16f*across);
        c=c*mix(V(1),V(.77f,.89f,1.01f),mirrorOcclusion);
        c+=V(12,19,32)*smooth(39,51,angle)*g((x-22)*.17f);
        if(!right)c+=V(21,24,29)*gauss((x-22)/14.f,(v+11)/9.f)*smooth(28,11,angle);
        c+=V(3,4,8)+V(7,11,17)*smooth(8,25,abs(u))*(.36f+.27f*incident);
        c+=V(19,22,31)*gauss((x-12-.26f*y)*.23f,(y+13)*.087f);
        c+=V(13,14,22)*pow8(incident);
        c+=V(31,51,64)*g((x-32)/19.f)*g((y-5)/10.f)*turn;
        // The short amber storefront tubes are above the reflected pedestrians.
        float shop=smooth(49.3f,51,t)*smooth(53.83f,53.54f,t);
        float lead=.13f*(4-v)-.097f*sn(u*.51f,v*.33f);
        float amber=gauss((u-4.71f+lead)/.57f,(v-4.01f)/2.91f);
        amber+=.57f*gauss((u-27.18f+lead)/.33f,(v-5.41f)/2.27f);
        amber+=.32f*gauss((u-38.87f+lead)/.79f,(v-2.01f)/2.1f);
        float white=gauss((u+9.47f+lead)*1.73f,(v-7.6f)*1.4f)+gauss((u-16.24f+lead)*2.23f,(v-6.61f)*1.51f);
        float glint=g((x-49+.18f*y)*.13f)*g((y-6)*.27f);
        c+=V(97,54,29)*amber*shop;
        c+=V(176,206,221)*white*shop;
        c+=V(24,38,49)*glint*shop*float(right);
        c+=V(15,17,22)*gauss((x-29+.09f*y)/15.9f,(y+17)/13.f)*shop;
        // Narrow side lamps illuminate the far lens during the glance. The
        // coated glass transmits a darker surround below the moving glints.
        float central=smooth(31,3,abs(local));
        float roll=g((y-4.f+.09f*local)/10.7f);
        float row=smooth(.17f,.68f,sn(u*.23f,v*.14f));
        float upper=g((u-43.f+1.4f*turn)/6.3f);
        c*=1-.17f*tilt*(1-.53f*lane)*smooth(136,38,lum(c));
        c+=V(39,62,81)*(central*roll*turn*(.39f+.37f*row));
        c+=V(94,101,123)*roll*upper*(.18f+.54f*row)*turn;
        c+=V(154,98,61)*amber*tilt*(.64f+.46f*outer);
        c*=1-.26f*turn*smooth(.49f,.86f,incident);
        if(angle<39){
            float dark=smooth(.13f,.77f,abs(u)*.029f)*smooth(3,12,v);
            c*=1-.33f*dark*(1-pan);
            c=c*V(.95f,.90f,.89f);
        }
        c+=V(49,21,13)*g((x-39-.2f*y)/6.f)*g((y-7)/16.f)*smooth(11,46,angle)*smooth(37.3f,40.3f,t);
        return c;
    }
};
