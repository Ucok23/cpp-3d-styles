#pragma once
#include "street.hpp"
struct Commuters : Street {
    using Street::Street;
    void walker(float x,float r,float angle,float rate,int id,int costume=-1,float pace=1.f)const{
        if(x<-44||x>1002||r<1)return;
        Dice rand{u32(id)*147u};
        float rhythm=rand()*TAU;
        float stride=TAU*rate*t+rhythm+.29f*sinf(1.78f*t+rhythm)+.11f*sinf(4.86f*t+rhythm);
        float lean=.032f*sinf(stride+.18f*rhythm);
        float impact=cosf(2*stride-.37f);
        float weight=sinf(stride-.34f);
        float mass=rand(),scale=1.52f+.34f*rand();
        float unitSize=scale/1.7f;
        bool woman=rand()>.49f;
        if(costume==9||costume==12||costume==13)woman=false;
        if(costume==8||costume==10||costume==11||costume==14)woman=true;
        if(woman)unitSize*=.952f;
        float tilt=.9f+rand()*.4f;
        Mat stand=yaw(angle+3.1f*sinf(.77f*t+rhythm)).at(place(x,S+1.11f*r,r));
        Mat model=stand*yaw(4.51f*pace*cosf(stride-.31f))*roll(1.31f*weight+1.16f*sinf(t+rhythm));
        V hip=stand(lean*unitSize,(.858f-.024f*impact*pace)*unitSize,0);
        auto at=[&](float X,float Y,float Z){return hip+model.dir(V(X,Y,Z)*unitSize);};
        static constexpr V fabric[]={V(22,28,39),V(16,22,33),V(12,15,24),V(102,101,103),V(14,31,43),V(47,55,79),V(31,35,41),V(141,125,113),V(92,16,33),V(160,153,146),V(131,145,178),V(12,13,21),V(22,32,42),V(43,46,56),V(219,211,195)};
        V coat=costume>=0?fabric[costume]:fabric[int(rand()*7)];
        V pants=costume==9?V(156,146,135):fabric[int(rand()*6)]*.82f;
        if(costume==10||costume==14)pants=V(158,137,124);
        if(costume==12)pants=V(77,76,79);
        if(costume==11||costume==8)pants=V(37,24,29);
        V hair=V(9,11,17)+V(38,26,17)*sq(rand());
        V skin=mix(V(75,54,51),V(181,131,112),rand());
        float sideW=(woman?.132f:.149f)+.043f*mass;
        bool masked=rand()>.64f;
        if(costume>=8)masked=false;
        bool backpack=rand()>.74f&&costume<7;
        bool bagged=rand()>.5f;
        bool open=rand()>.39f;
        bool formal=costume==13||costume==9||costume==14;
        bool skirt=costume==8||costume==11||costume==14||(woman&&id%6==1);
        bool scarf=id%7==1&&costume<7;
        bool hood=id%5==1&&costume<7;
        float phone=id%11==7&&costume<7?1.f:0.f;
        float coatLength=(woman?.21f:.09f)+.31f*rand();
        if(costume==8)coatLength=.45f;
        if(costume==9)coatLength=.06f;
        if(costume==11||costume==10)coatLength=.09f;
        if(costume==14)coatLength=.21f;
        if(costume==12)coatLength=.111f;
        float close=clamp01((r-21)*.035f);
        int slices=r>36?12:8;
        auto dye=[&](V color){
            return [&,color](V p,V n,float u,float v){
                float lit=.42f+.49f*pos(dot(n,unit(V(-.6f,.62f,.31f))))+.11f*n.y;
                float headlight=pow8(pos(dot(n,unit(V(.68f,.53f,.11f)))));
                float edge=pow4(1-clamp01(dot(d.cam.view(p),n)));
                float shoulder=.68f*pow4(pos(-n.x))+.45f*pow4(pos(n.x));
                return color*lit+V(14,21,33)*(.31f+shoulder)+V(9,11,16)*(1-close)
                    +V(26,31,38)*(edge+headlight)+V(38,19,11)*headlight*.65f;
            };
        };
        auto round=[&](V c,V size,V color){
            d.orb(model.at(c),size*unitSize,slices,6,dye(color));
        };
        auto cloth=[&](V a,V b,float width,float cuff,V color){
            V y=unit(b-a),z=unit(cross(y,model.x)),x=cross(z,y);
            d.patch(slices,7,[&](float u,float v){
                float crease=.048f*sinf(25*v+5*sinf(u*7+rhythm))+.061f*sinf(44*v+u*16);
                float radius=mix(width,cuff,v)*(1+.16f*sinf(PI*v))*(1+crease+.063f*sinf(u*TAU*3+v*2));
                return mix(a,b,v)+(x*cosf(TAU*u)+z*sinf(TAU*u))*radius;
            },dye(color),Gouraud{},true);
        };
        if(!mirrored){
            d.orb(stand.at(stand(0,.004f,0)),V(.163f,.004f,.31f),10,4,flat(V(16,19,27)));
        }
        for(int side:{-1,1}){
            float a=side*cosf(stride)*pace,swing=pos(-side*sinf(stride))*pace;
            float heel=smooth(.66f,1.f,a);
            float bend=sin(1.23f*PI*swing)*.08f;
            V thigh=at(side*.09f,0,0);
            V knee=at(side*(.084f+.021f*swing),-.414f+.072f*swing,.127f*a+.186f*swing+.031f);
            V boot=stand(side*(.086f+.025f*swing)*unitSize,
                (.057f+.118f*swing+.016f*heel)*unitSize,(.309f*a-.049f*swing)*unitSize);
            float broad=costume==9?.012f:0;
            cloth(thigh,knee,.089f+broad,.073f+broad,pants);cloth(knee,boot,.078f+broad,costume==9?.098f:(skirt?.038f:.058f),pants);
            Mat shoe=stand*pitch(8.f*heel-23*swing);
            d.orb(shoe.at(boot+shoe.z*.066f),V(.059f,.052f,.136f)*unitSize,10,5,
                dye(costume==9?V(153,142,121):V(14,14,19)));
            if(!mirrored)d.orb(shoe.at(boot+shoe.z*.067f-shoe.y*.042f),V(.064f,.012f,.143f)*unitSize,10,4,
                dye(costume==9?V(194,203,219):V(18,19,27)));
        }
        if(skirt||costume==10){
            float hem=costume==10?.22f:.53f+.074f*sin(rhythm);
            V shade=costume==8?V(97,15,36):costume==10?V(173,156,135):coat*.71f;
            d.patch(slices+3,9,[&](float u,float v){
                float a=u*TAU,y=-hem*v+.038f+.013f*sin(stride+a);
                float r=.154f+.071f*v+.019f*sinf(9*a+2*v);
                return at(r*sinf(a),y,r*cosf(a)+v*.106f*pace*cosf(stride)*sinf(a));
            },dye(shade),Gouraud{},true);
        }
        d.patch(slices+3,12,[&](float u,float v){
            float a=u*TAU;
            float y=mix(-coatLength,.57f,v);
            float rx=sideW+.023f+.033f*(1-v)-.041f*g((y-.16f)*6)-.073f*pow8(v);
            float ry=.138f+.059f*pow8(1-v)-.036f*pow8(v);
            rx+=.011f*sin(32*u+v*7)+.01f*g((v-.25f)*9)*sinf(17*u+rhythm);
            ry+=.015f*sinf(8*a+4*v)+.008f*sinf(29*v+a);
            y+=.024f*pow4(1-v)*sinf(stride+u*12);
            return at(rx*sinf(a),y,ry*cosf(a)+.061f*v+.037f*pow4(1-v)*sinf(stride)*sinf(a));
        },dye(coat),Gouraud{},true);
        if(r>20){
            V shirt=formal?V(203,209,216):V(73,75,86);
            V stitch=coat*.45f;
            auto seam=[&](V a,V b,V c,float width){d.line(a,b,c,c*.71f,width,.96f,.0002f);};
            seam(at(0,.51f,.177f),at(0,-coatLength+.023f,.192f),stitch,.016f);
            if((open||formal)&&!scarf){
                V tip=at(0,.246f,.194f);
                V a=at(-.087f,.51f,.179f),b=at(.084f,.51f,.181f);
                d.plane(a,b,tip,tip,shirt*.61f);
                if(formal)seam(at(0,.47f,.192f),tip,coat*.38f,.034f);
                for(float s:{-1.f,1.f}){
                    V first=at(.084f*s,.558f,.171f),corner=at(.137f*s,.395f,.173f);
                    d.plane(first,corner,tip,tip,coat*.811f);
                    seam(first,tip,stitch,.019f);
                    seam(corner,tip,coat*.73f,.014f);
                }
            }
            for(int j=0;j<3;j++)round(at(.014f,.206f-.094f*j,.168f),V(.011f),V(87,74,61));
            if(backpack){
                round(at(0,.274f,-.159f),V(.213f,.276f,.138f),V(17,20,27));
                for(float s:{-1.f,1.f})seam(at(.151f*s,.531f,.059f),at(.131f*s,.1f,.16f),V(13,16,27),.056f);
            }
            if(hood)round(at(0,.516f,-.081f),V(.172f,.136f,.138f),coat*1.23f);
            if(scarf){
                V wool=id%2?V(77,31,47):V(109,114,121);
                round(at(0,.534f,.045f),V(.173f,.081f,.164f),wool);
                seam(at(-.123f,.515f,.194f),at(-.057f,.188f,.198f),wool,.063f);
            }
        }
        round(at(0,.57f,.034f),V(.078f,.137f,.072f),skin*.75f);
        float nod=(costume==9||phone>0)?.151f:.026f+.04f*sin(rhythm+1.41f*t);
        V face=at(.009f*sinf(.87f*t+rhythm),.698f-nod*.26f,.061f+nod*.41f);
        Mat look=model*yaw(13*sinf(t*1.13f+rhythm)+3*cosf(stride))*pitch(-103*nod+1.41f*impact);
        look=look.at(face);
        round(face,V(.094f,.124f,.109f),skin);
        d.orb(look.at(look(0,.064f,-.029f)),V(.109f,.102f,.132f)*unitSize,slices,6,dye(hair));
        if(r>23){
            for(float sign:{-1.f,1.f}){
                V a=look(sign*.016f,.019f,.109f),b=look(sign*.058f,.014f,.091f);
                d.line(a,b,V(21,18,22),V(37,31,28),.014f,1,.00006f);
                round(look(sign*.094f,-.002f,0),V(.017f,.028f,.014f),skin*.84f);
            }
            d.line(look(-.032f,-.061f,.096f),look(.036f,-.063f,.093f),
                V(73,36,33),V(82,39,37),.011f);
        }
        if(woman&&costume!=9)round(face-model.y*.053f-model.z*.08f,V(.135f,.194f,.088f),hair);
        if(masked&&costume!=9)round(face+model.z*.077f-model.y*.038f,V(.078f,.052f,.061f),V(201,215,228));
        else round(face+model.z*.094f,V(.022f,.035f,.024f),skin);
        for(int side:{-1,1}){
            float a=side*pace*cosf(stride-.12f);
            V shoulder=at(side*sideW,.49f,.036f);
            V elbow=at(side*(sideW+.047f),.206f,.031f-.11f*a);
            V hand=at(side*(sideW+.081f),-.057f+.042f*sq(a),.105f-.266f*a);
            if((costume==9||phone>0)&&side>0){
                elbow=at(side*(sideW+.032f),.264f,.125f);
                hand=at(side*.044f,.412f,.244f);
            }
            if(costume==9&&side<0){
                elbow=at(-.219f,.183f,.149f);hand=at(.071f,.21f,.245f);
            }
            if(costume==11&&side>0){
                elbow=at(.227f,.177f,.026f);hand=at(.061f,.168f,.244f);
            }
            cloth(shoulder,elbow,.088f,.069f,coat);cloth(elbow,hand,.07f,.051f,coat);
            round(shoulder,V(.076f,.072f,.083f),coat);
            round(hand,V(.037f,.063f,.045f),skin*.78f);
            if(((side<0&&bagged&&costume<7)||(side>0&&(costume==11||costume==13)))){
                float sway=.043f*sinf(stride-.49f);
                V bag=hand-model.y*.218f+model.z*sway;
                V tint=costume==11?V(217,225,236):costume==13?V(128,21,32):id%3?V(53,39,43):V(143,147,158);
                for(int o:{-1,1})d.line(hand,bag+model.z*(.089f*o),tint*.53f,tint*.35f,.014f);
                d.patch(slices,5,[&](float u,float v){
                    float a=u*TAU;
                    return bag+model.dir(V(.072f*signedpow(sinf(a),.45f),.244f*(v-.5f),.138f*signedpow(cosf(a),.37f)));
                },dye(tint),Gouraud{},true);
            }
        }
        if(costume==9){
            round(at(0,.443f,.253f),V(.039f,.082f,.019f),V(28,33,43));
            V a=at(.178f,.56f,.109f),b=at(-.162f,.093f,.25f);
            d.line(a,b,V(41,39,38),V(62,59,61),.039f);
            round(at(-.177f,.021f,.172f),V(.157f,.132f,.096f),V(86,106,123));
            d.line(at(-.294f,.086f,.244f),at(-.076f,.084f,.241f),V(27,37,46),V(39,46,57),.028f);
            d.line(at(-.294f,.106f,.249f),at(-.076f,.102f,.243f),V(175,176,179),V(156,157,162),.009f);
        }
    }
    void draw()const{
        if(L.close)return;
        Dice rng{7813u};
        // Distances evolve in metres. Groups drift through each crossing under
        // the two perspective directions, with a mix of approaches and departures.
        for(int j=0;j<48;j++){
            int gate=j<31?0:1;
            float vp=gate?L.other:L.lane;
            float z0=rng.between(31,89);
            float distance=rng.between(.35f,1.51f);
            float lane=(rng()-.46f)*4.66f;
            float gait=rng.between(.31f,.65f);
            int direction=j%4==0?-1:1;
            float speed=(.68f+.45f*gait)*gait*2.24f;
            float z=z0+(.47f-direction*speed*.63f)*t;
            float r=950.f/max(14.f,z);
            float walk=lane+.23f*sin(.43f*t+.77f*j)+.31f*sin(.15f*t+.65f*j);
            float v=distance*4.1f*cosf(.53f*t+.77f*j)+9.5f*cosf(.15f*t+.65f*j);
            walker(vp+r*walk,r,(direction<0?180:0)+v,gait,150+j,-1,distance*.43f+.41f);
        }
        // Small formations entering the crossing at staggered beats.
        for(int j=0;j<20;j++){
            float z=rng.between(19,33)+.48f*t;
            float r=950/z;
            float at=(j%5)*.73f+5.75f*floorf(j/5.f);
            float zShift=rng.between(-.46f,.46f);
            float path=.37f-(t-at)*rng.between(.43f,.72f)+zShift;
            if(path>2.1f)continue;
            float turn=smooth(1.7f,-.2f,path);
            walker(L.lane+r*path,r,-43-27*turn+7.51f*cosf(t*.57f+j),
                .38f+.17f*rng(),200+j,j%8==2?13:-1);
        }
        for(int j=0;j<6;j++){
            float r=950/(18.1f+2.26f*(j%3)+t*.61f);
            float offset=-(4.31f-j*.317f)-t*(.56f+.076f*(j%2));
            walker(L.lane+r*offset,r,-76-8*sinf(t*.41f+j),.39f+.033f*(j%3),310+j,j==2?12:-1,.92f);
        }
        // Two smaller groups at the wedge. Shops are behind this line, so
        // pedestrians pass in and out of pools of amber window light.
        for(int j=0;j<6;j++){
            float r=950/(24.4f+1.81f*(j%3)+t*.16f);
            float x=L.corner+W*(107+48*j)+r*(.31f*sinf(.61f*t+j)-.19f*t);
            walker(x,r,-24+9.14f*sinf(.94f*t+j),.32f+.041f*(j%4),717+j,-1,.74f);
        }
        for(int j=0;j<8;j++){
            float r=950/(29.81f+1.41f*j+.44f*t);
            float x=L.other+r*(-2.12f+j*.54f+t*.031f+.16f*sinf(j+t*.71f));
            walker(x,r,j%3?178.f:11.f,.41f+.021f*j,600+j,-1,.89f);
        }
        // People whose relative paths run across several seconds of the dolly.
        static constexpr float beige[][4]={
            {0,377,55,-11},{4,285,54,-15},{8,241,58,-17},{10,249,62,-8},{13,321,64,-15},
            {16,375,56,-19},{18,390,54,-22},{20,356,55,-7},{22,291,52,-17},{24,216,51,-13},
            {25,204,52,-12},{27,225,52,-6},{30,180,50,-6},{33,151,46,-3},{36.6f,158,47,-9}};
        static constexpr float port[][4]={
            {0,552,48,-57},{2,449,49,-61},{4,369,52,-69},{8,238,53,-64},
            {10,190,53,-72},{14,161,52,-62},{16,108,51,-73},{19,-51,52,-69},{22,-201,48,-68}};
        static constexpr float pale[][4]={
            {0,589,45,-34},{4,524,41,-19},{8,481,39,-17},{12,541,39,6},
            {16,573,39,11},{20,541,37,1},{25,342,41,-21},{28,246,41,-17},{32,151,42,-8},{36.6f,69,42,-9}};
        static constexpr float black[][4]={
            {0,621,46,-21},{4,548,42,-11},{9,509,44,-8},{12,565,43,5},
            {16,611,43,9},{20,591,44,11},{25,412,46,-14},{28,287,47,-16},{32,231,54,2},{36.6f,192,52,-2}};
        static constexpr float bag[][4]={
            {0,634,49,36},{4,611,50,41},{9,641,56,52},{12,728,61,59},{16,805,63,61},
            {19,996,64,64},{21,1118,66,67}};
        static constexpr float crossing[][4]={
            {0,339,34,-31},{4,268,41,-42},{8,230,46,-57},{11,201,58,-69},
            {15,162,61,-83},{16,121,60,-87},{19,-23,59,-84},{21,-187,55,-77}};
        auto animate=[&](auto& path,int id,int costume,float speed,float amplitude){
            auto a=track(t,path);
            float sway=sinf(t*speed*TAU+.65f*id);
            walker(a[0]+1.33f*sway,a[1],a[2],speed,id,costume,amplitude);
        };
        animate(beige,106,9,.427f,.61f);
        animate(port,118,8,.452f,.84f);
        animate(pale,91,10,.458f,.75f);
        animate(black,514,11,.396f,.76f);
        animate(bag,416,11,.446f,.71f);
        animate(crossing,712,12,.467f,.88f);
    }
};
