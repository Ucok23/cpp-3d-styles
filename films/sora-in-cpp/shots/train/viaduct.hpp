#pragma once
#include "optics.hpp"
// The two end frames of the dark trackside bay. Local x runs INWARD along the
// fascia, y is height above the top edge and z is relief away from the train.
struct Viaduct{
    struct End{
        Mesh m,branches;
        void post(V a,V b,float radius,V paint,int sides=8){
            V t=norm(b-a);
            V i=norm(cross(t,fabsf(t.z)<.94f?V(0,0,1):V(1,0,0))),j=cross(t,i);
            m.grid(sides,1,[&](float u,float v){
                float phi=u*2*PI;
                V n=i*cosf(phi)+j*sinf(phi);
                float light=.72f+.49f*sat(dot(n,V(-.41f,.62f,-.67f)));
                return Node{mix(a,b,v)+n*radius,paint*light};
            });
        }
        void plate(V p,float w,float h,V c,V low){
            V a(w,0,0),b(0,h,0);
            m.shade(p,p+a,p+a+b,p+b,low,low*.87f,c,c*.92f);
        }
        void bend(V a,V b,V c,V d,float r,V paint){
            V p=a;
            for(int i=1;i<=14;++i){
                V q=bez(a,b,c,d,float(i)/14);
                post(p,q,r,paint,4);p=q;
            }
        }
        void tendrils(RNG& rng,V root,V up,float spread,float size,int count){
            // Foliage must move with the pier, including its thin highlights.
            V trunk(19,24,19);
            for(int i=0;i<count;++i){
                V tip=root+V(rng(-spread,spread),rng(.06f,size),rng(-.12f,.12f))+up*.17f;
                V elbow=mix(root,tip,.49f)+V(rng(-.11f,.14f),rng(-.1f,.14f),-.013f);
                V b=mix(elbow,tip,.68f)+V(rng(-.12f,.08f),rng(-.18f,.09f),.016f);
                bend(root,elbow,b,tip,rng(.004f,.022f),trunk*rng(.48f,1.11f));
                for(int j=0;j<24;j++){
                    float t=rng(.23f,1.f);
                    V p=bez(root,elbow,b,tip,t);
                    p+=V(rng(-.09f,.08f),rng(-.08f,.13f),rng(-.07f,.08f));
                    V r=norm(V(rng(-.7f,.8f),rng(.1f,.81f),rng(-.2f,.5f)))*rng(.029f,.14f);
                    V q=norm(V(-r.y,r.x,r.z*.18f))*rng(.011f,.072f);
                    V leaf=mix(V(6,12,11),V(35,46,31),t*.71f)*rng(.49f,1.42f);
                    if(rng.chance(.031f))leaf+=V(72,79,77)*rng(.21f,1.f);
                    m.shade(p,p+r*.44f+q,p+r,p+r*.61f-q,leaf*.62f,leaf*.73f,leaf*1.25f,leaf);
                }
            }
        }
        void ironwork(bool exit,RNG& rng){
            V up(0,1,0),across(1,0,0);
            V rust{42,42,35},steel{107,121,126},brushed{65,71,67};
            float span=exit?1.27f:1.71f;
            float h=exit?.71f:.59f;
            // Lattice, folded security fence and conduits hung in front of it.
            for(int k=0;k<=7;k++){
                V a(.07f+span*k/7.f,-.18f,-.21f);
                V b=a+up*(h+.17f)+V(.036f,0,-.017f);
                post(a,b,.008f,steel*.69f,5);
                if(k%3==0){
                    post(a-up*.33f,b+up*.06f,.024f,brushed,7);
                    post(b,b+V(.137f,.127f,-.09f),.011f,brushed,6);
                }
            }
            for(int k=0;k<5;k++){
                V p(.11f,-.06f+k*.134f,-.21f);
                post(p,p+across*(span-.051f),.0043f,steel,4);
            }
            for(int k=0;k<17;k++){
                V p(.13f+k*.073f,-.08f,-.232f);
                post(p,p+V(.27f,.58f,0),.0039f,brushed,4);
                post(p+V(.27f,0,0),p+V(0,.58f,0),.0035f,rust,4);
            }
            // Secondary lines loop under their own weight.
            for(int k=0;k<11;k++){
                V p(.51f,rng(.6f,1.79f),-.39f);
                V q(1.69f,rng(1.24f,2.36f),-.4f);
                V b=p+V(-rng(.33f,.72f),rng(-.08f,.26f),rng(-.13f,.11f));
                V c=q-V(rng(.28f,.94f),rng(-.21f,.76f),0);
                bend(p,b,c,q,rng(.005f,.014f),rust*rng(.21f,1.13f));
            }
            // The overhanging return wall is streaked with rain.
            for(int i=0;i<37;i++){
                float x=rng(.12f,1.12f),y=rng(-4.61f,.08f);
                float w=rng(.0039f,.031f),height=rng(.2f,2.21f);
                V c=brushed*rng(.55f,1.17f);
                plate({x,y-height,-.14f},w,height,c,c*.61f);
            }
            plate({.025f,-10.43f,-.34f},.046f,10.54f,steel*.41f,brushed*.35f);
            plate({.13f,-10.f,-.31f},.096f,10.18f,brushed*.71f,rust*.41f);
            plate({.36f,-9.4f,-.291f},.068f,9.45f,steel*.66f,brushed*.41f);
            plate({1.22f,-10.f,-.28f},.103f,10.29f,brushed*.51f,rust*.37f);
            // Behind the leading parapet, an unlit third window catches the
            // passing cars and the overhead lines in its dark return.
            if(!exit){
                m.shade({1.09f,-7,-.32f},{4,-7,-.32f},{4,.2f,-.32f},{1.16f,.27f,-.32f},
                    {4,9,8},{9,15,12},{3,9,7},{16,26,26});
                plate({1.81f,-.44f,-.29f},4.14f,3.68f,{8,15,16},{4,8,6});
                post({1.13f,.31f,-.41f},{1.18f,2.71f,-.44f},.073f,brushed);
                tendrils(rng,{.91f,-.46f,-.48f},up,.53f,.72f,41);
                tendrils(rng,{1.93f,-4.21f,-.67f},up,.67f,3.f,34);
                tendrils(rng,{2.91f,-6.99f,-.87f},up,.93f,3.6f,29);
                tendrils(rng,{2.36f,-.91f,-.53f},up,.88f,1.11f,37);
            }else{
                plate({.97f,-6.77f,-.35f},2.95f,4.04f,{26,32,29},{9,14,12});
                plate({1.67f,-4.6f,-.49f},.73f,1.94f,{35,41,39},{17,21,17});
                tendrils(rng,{.74f,-.37f,-.59f},up,.52f,.82f,26);
                tendrils(rng,{.47f,-7.83f,-.73f},up,.62f,2.13f,71);
                tendrils(rng,{1.49f,-7.4f,-.85f},up,.93f,1.33f,77);
                tendrils(rng,{2.44f,-6.42f,-.79f},up,1.07f,1.73f,87);
                tendrils(rng,{3.81f,-8.71f,-.54f},up,1.23f,3.11f,83);
            }
            // Brief glints on horizontal lines, broken up along their length.
            int runs=exit?24:12;
            for(int i=0;i<runs;i++){
                float y=rng(-7.39f,-2.84f);
                float x=exit?rng(.13f,4.3f):rng(1.f,3.7f);
                float d=rng(-1.16f,-.82f);
                float w=rng(.17f,1.13f);
                V a(x,y,d),b(x+w,y+rng(-.023f,.024f),d);
                post(a,b,rng(.004f,.012f),steel*rng(.27f,1.54f),5);
                for(int j=0;j<6;++j){
                    V q=mix(a,b,rng(.06f,.82f))+V(0,rng(-.078f,.077f),-.013f);
                    post(q,q+across*rng(.03f,.29f),rng(.002f,.008f),steel*rng(.46f,2.56f),5);
                }
            }
        }
        // The returning corner has a service ladder, a bundled run of
        // insulated cable and a junction box. The equipment and the brush
        // stand at distinct depths from the panel, so their speed differs.
        void returnServices(){
            V x(1,0,0),up(0,1,0),z(0,0,1);
            V frame(63,67,68),bright(129,142,138),rust(52,43,31),wire(16,22,19);
            for(float h:{-2.87f,-4.14f,-5.91f,-7.74f}){
                V a(.16f,h,-.44f),b(3.09f,h-.023f,-.451f);
                post(a,b,.034f,wire);
                post(a+up*.024f,b+up*.028f,.012f,bright);
                post(a-up*.076f,b-up*.069f,.008f,frame);
                for(int j=0;j<4;j++){
                    V here=mix(a,b,.19f+.233f*j);
                    post(here,here+up*.086f+z*.18f,.023f,rust);
                }
            }
            V pa(1.36f,-8.51f,-.83f),pb(1.49f,.23f,-.708f);
            post(pa,pb,.081f,frame);
            post(pa+x*.049f,pb+x*.049f,.023f,bright);
            post(pa+x*.11f,pb+x*.11f,.031f,rust);
            post(pa+x*.319f,pb+x*.39f,.045f,wire);
            for(int j=0;j<16;j++){
                V a=mix(pa,pb,(j+.26f)/18.f)-z*.06f,b=a+x*.51f;
                post(a,b,.021f,wire);
                post(a+up*.029f,b+up*.029f,.008f,bright);
            }
            V box(2.19f,-5.79f,-1.023f);
            plate(box,.67f,1.13f,frame,frame*.49f);
            plate(box+x*.04f+up*.041f-z*.023f,.58f,1.05f,frame*.83f,frame*.7f);
            plate(box+up*1.10f-z*.036f,.712f,.046f,bright,frame);
            plate(box+x*.068f+up*.726f-z*.030f,.469f,.093f,bright,bright*.81f);
            for(int j=0;j<4;j++){
                V a=box+V(.106f*j+.14f,.01f,-.009f);
                V b=a-up*.66f-x*.31f;
                bend(a,a-up*.47f,b+up*.21f,b,.018f,wire);
            }
            // A horizontal bundle has a separate strip of sky reflection on
            // its upper half. The supports interrupt it at uneven intervals.
            for(int j=0;j<9;j++){
                V a(.31f,-3.36f-.119f*j,-.57f-.031f*j);
                V b=a+V(.74f,-.16f,.081f),c=b+V(1.9f,.241f,-.07f),d=c+V(1.17f,.067f,.12f);
                bend(a,b,c,d,.019f,wire);
                bend(a+up*.022f,b+up*.021f,c+up*.023f,d+up*.019f,.007f,j%3?frame:bright);
            }
            for(float x0:{.72f,2.97f}){
                V a(x0,-6.72f,-1.19f);
                post(a,a+up*2.73f,.049f,wire);
                post(a+x*.033f,a+x*.025f+up*2.73f,.018f,bright);
                for(int j=0;j<4;j++){
                    V t=a+up*(.323f+.69f*j);
                    post(t-x*.12f,t+x*.09f,.04f,j%2?rust:bright*.67f);
                }
            }
        }
        void canopy(bool exit){
            // Leaves stand in front of the pier. Keeping this mesh apart from
            // the wall lets the daylight between the fronds survive the shutter.
            std::swap(m,branches);
            V up(0,1,0),bark(29,27,22);
            RNG rng(exit?921444u:90581u);
            if(exit){
                V root(.14f,-1.79f,-.74f),q(-.095f,-.15f,-.51f);
                bend(root,root+V(.29f,.79f,.01f),q-V(.27f,.31f,.11f),q,.043f,bark);
                tendrils(rng,q,up,.28f,.66f,11);
                tendrils(rng,q+V(.14f,-.44f,-.09f),up,.39f,.91f,18);
                tendrils(rng,root+V(.11f,.48f,-.14f),up,.48f,.89f,14);
                tendrils(rng,root+V(.06f,-2.27f,-.21f),up,.38f,1.41f,7);
                tendrils(rng,root+V(-.02f,-5.39f,-.62f),up,.46f,2.04f,25);
                tendrils(rng,root+V(.84f,-5.47f,-.52f),up,.73f,1.81f,21);
                // A low bush catches the light beyond the end of the short
                // fence, separate from the near black foliage of the corner.
                V low(-.22f,-7.86f,.24f);
                bend(low,low+up*.561f,low+V(-.16f,1.21f,.029f),low+V(-.61f,1.81f,.02f),.029f,bark);
                tendrils(rng,low+V(-.29f,.79f,.041f),up,.728f,1.31f,19);
                tendrils(rng,low+V(.36f,-.17f,.051f),up,.57f,1.81f,27);
                post({-.027f,.43f,-.42f},{-.034f,-8.42f,-.44f},.022f,{86,79,67},6);
            }else{
                V root(.13f,-2.81f,-.72f),q(-.031f,-.08f,-.88f);
                bend(root,root+V(.26f,1.23f,.04f),q-V(.126f,.68f,.057f),q,.039f,bark);
                tendrils(rng,q,up,.34f,.74f,19);
                tendrils(rng,q+V(-.068f,-.48f,-.17f),up,.37f,.96f,9);
                tendrils(rng,q+V(.13f,-1.36f,-.11f),up,.28f,.82f,7);
                tendrils(rng,root+V(.11f,-2.06f,-.23f),up,.19f,1.16f,11);
                tendrils(rng,root+V(.22f,-5.13f,-.32f),up,.59f,1.81f,22);
                post({-.017f,.39f,-.42f},{-.051f,-8.74f,-.45f},.024f,{84,73,55},6);
            }
            // Interrupted narrow conduit and two leafless, curved stems.
            for(int k=0;k<5;k++){
                V p(.061f,-1.15f-1.49f*k,-.51f);
                V tip=p+V(rng(-.43f,-.13f),rng(.09f,.57f),-.19f);
                bend(p,p+V(-.13f,.27f,.08f),tip-V(.06f,.19f,.15f),tip,.011f,bark);
                V b=p+V(.41f,.08f,-.09f);
                post(p,b,.012f,{81,87,77});
                post(b,b+up*.066f,.014f,{51,53,46});
            }
            std::swap(m,branches);
        }
        explicit End(bool exit){
            RNG rng(exit?6721:4183);
            V iron{43,49,48},dark{14,18,19},steel{84,89,86};
            // Folded steel corner and the return of the opaque exterior panel.
            plate({.002f,-13.f,0},1.03f,13.01f,exit?V(62,74,73):V(59,60,53),{20,25,23});
            plate({.07f,-12.96f,-.11f},.074f,13.03f,dark*.71f,dark*.55f);
            plate({.0f,-12.98f,-.13f},.04f,13.02f,steel,dark);
            plate({1.01f,-13.f,.18f},.37f,13.16f,iron*.63f,{11,16,16});
            plate({1.34f,-13.11f,.21f},1.97f,13.2f,dark*.84f,{3,8,6});
            plate({1.26f,-12.73f,-.05f},.16f,12.81f,iron*.58f,dark*.76f);
            plate({.11f,-.083f,-.03f},3.22f,.185f,{52,58,56},dark);
            plate({.29f,-.064f,.11f},2.4f,.32f,steel*.69f,iron*.74f);
            plate({1.41f,-.28f,.1f},2.12f,2.91f,{65,76,83},iron*.52f);
            plate({1.49f,-.28f,-.08f},.24f,2.82f,iron*.87f,dark*.91f);
            plate({1.91f,-.28f,-.05f},.72f,2.76f,{103,115,117},{40,44,40});
            plate({2.67f,-.26f,-.12f},.13f,2.71f,{63,65,62},dark);
            V up(0,1,0),across(1,0,0);
            for(int i=0;i<5;++i){
                V a(.13f,-1.58f-i*1.83f,-.023f);
                post(a,a+across*.88f,.012f,iron*.78f);
                post(a+up*.029f,a+up*.029f+across*.88f,.006f,steel*.78f);
                for(int j=0;j<2;j++){
                    V p=a+across*(.08f+.66f*j)+up*.071f;
                    post(p,p+V(0,0,-.035f),.019f,steel);
                }
            }
            // Rooftop equipment. Short conductors wrap around the insulators.
            V mast(.78f,rng(-.1f,.1f),-.27f);
            post(mast,mast+up*2.9f,.046f,iron);
            post({.19f,0,-.13f},{.19f,.55f,-.13f},.014f,iron);
            for(int k=0;k<4;++k){
                float y=.44f+.344f*k;
                V a=mast+V(-.58f,y,-.11f),b=a+V(1.24f,.084f,.05f);
                post(a,b,.022f,iron*.87f);
                post(mast+up*(y-.21f),a+across*.11f,.012f,iron);
                for(int j=0;j<3;++j){
                    V p=mix(a,b,.15f+j*.36f);
                    post(p,p+up*.126f,.016f,dark);
                    for(int z=0;z<3;++z)post(p+up*(.036f*z),p+up*(.036f*z+.016f),.036f,steel*.72f);
                    V lead=p+up*.13f;
                    bend(lead,lead+V(.17f,-.19f,.12f),lead+V(.32f,-.14f,.06f),lead+V(.8f,rng(-.12f,.08f),.25f),.009f,iron*.72f);
                }
            }
            for(int i=0;i<9;++i){
                V a(rng(.18f,.72f),rng(.33f,1.24f),rng(-.12f,.11f));
                V c(1.49f,rng(.3f,1.82f),.17f);
                bend(a,a+V(.21f,.39f,.06f),c-V(.31f,.21f,0),c,.012f,iron*.87f);
            }
            post({.16f,.0f,-.06f},{.13f,.52f,-.06f},.021f,steel);
            post({.15f,.46f,-.06f},{1.34f,.46f,-.06f},.018f,iron);
            post({.57f,0,-.07f},{.57f,.47f,-.07f},.018f,steel);
            if(exit){
                // A return wall and wet glazing on the trailing edge darken the
                // bright rear window before the last sliver of the rail vanishes.
                plate({.53f,-11.41f,-.21f},1.74f,11.31f,{46,52,54},{17,26,22});
                plate({.6f,-10.64f,-.24f},.14f,10.66f,{75,86,84},{25,31,34});
                plate({.93f,-10.71f,-.25f},.61f,10.74f,{53,51,38},{40,36,26});
                plate({1.57f,-10.75f,-.25f},.81f,10.8f,{19,24,23},{8,11,9});
                plate({2.29f,-8.06f,-.22f},1.41f,6.75f,{33,38,34},{9,19,14});
                for(int i=0;i<7;++i){
                    V a(.26f,-2.16f-.74f*i,-.35f);
                    post(a,a+across*2.69f,.014f,iron*.4f);
                }
            }
            ironwork(exit,rng);
            if(exit)returnServices();
            canopy(exit);
        }
    } entry{false},exit{true};
    RGB light,leafLight;
    Image<float> cover,leafAlpha;
    void prepare(Raster& sensor,const Shot& s,RGB& tmp){
        if(s.f<89||s.f>166)return;
        sensor.jitterX=.5f;sensor.jitterY=.5f;
        auto photograph=[&](bool canopy,int radius,RGB& image,Image<float>& matte){
        sensor.clear(V(0));
        for(int end=0;end<2;++end){
            float side=end?-1.f:1.f;
            float origin=end?s.shutterR:s.shutterL;
            if(origin<-480||origin>1800)continue;
            float unit=65+21*ga((s.f-(end?141:116))/13);
            float distance=850/unit;
            const auto& structure=end?exit:entry;
            sensor.draw(canopy?structure.branches:structure.m,[&](Node n){
                V p=n.p;
                float z=distance+p.z,scale=850/z;
                float rx=origin-640+side*p.x*unit;
                float yy=s.bayRoof(end,p.x*unit)-p.y*unit;
                float v=yy-185;
                float x=640+rx*distance/z+s.edgeShift(end,v);
                float y=185+(yy-185)*scale/unit;
                return Node{{x,y,1/z},n.c};
            });
        }
        blur(sensor.rgb,tmp,image,radius,1);
        // Coverage is integrated using exactly the same rectangular footprint.
        for(int y=0;y<H;y++){
            int j0=max(0,y-1),j1=min(H-1,y+1);
            auto col=[&](int x){return (sensor.invZ(x,j0)>0)+(sensor.invZ(x,y)>0)+(sensor.invZ(x,j1)>0);};
            int count=(radius+1)*col(0);
            for(int j=1;j<=radius;j++)count+=col(j);
            for(int x=0;x<W;x++){
                matte(x,y)=count/(3.f*(2*radius+1));
                count+=col(min(W-1,x+radius+1))-col(max(0,x-radius));
            }
        }
        };
        // The slender stems are nearer and smear slightly farther than the
        // steel behind them. The two exposures share the same camera path.
        int radius=3+int(5.6f*ga((s.f-128)/9)+2.3f*ga((s.f-151)/8));
        photograph(false,radius,light,cover);
        photograph(true,radius+3,leafLight,leafAlpha);
    }
};
