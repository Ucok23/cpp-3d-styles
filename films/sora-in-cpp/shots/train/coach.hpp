#pragma once
#include "optics.hpp"
#include "viaduct.hpp"

// All objects are constructed in the mirrored car's coordinate system. The design
// coordinates for the construction planes come from the nominal centre exposure.
// An anchor lifts each station into millimetres along a pinhole camera ray.
namespace carriage {
constexpr float F=1170.f;
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
inline V anchor(float x,float y,float z){return {(x-640)*z/F,(y-360)*z/F,z};}
inline V rotateY(V p,float r){float c=cosf(r),s=sinf(r);return {c*p.x-s*p.z,p.y,c*p.z+s*p.x};}
inline V rotateX(V p,float r){float c=cosf(r),s=sinf(r);return {p.x,c*p.y-s*p.z,c*p.z+s*p.y};}
inline V rotateZ(V p,float r){float c=cosf(r),s=sinf(r);return {c*p.x-s*p.y,c*p.y+s*p.x,p.z};}
inline V lit(V color,V n,V l=V(.35f,-.59f,-.73f),float fill=.28f){
    return color*(fill+(1-fill)*sat(dot(n,l)));
}
inline V path4(V a,V b,V c,V d,float t){return bez(a,b,c,d,t);}
struct Model{
    Mesh m;
    // A tube is an actual surface with a tangent frame. Sections can expand,
    // flatten and roll along the spine, e.g. the fingers and hanging earphone wire.
    template<class Center,class Radius,class Shader>
    void tube(int ns,int rings,Center spine,Radius radius,Shader shader){
        for(int i=0;i<=ns;++i){
            float u=float(i)/ns;
            V a=spine(u);
            V t=norm(spine(min(1.f,u+.008f))-spine(max(0.f,u-.008f)));
            V r=norm(cross(t,fabsf(t.z)>.99f?X:Z)),v=cross(r,t);
            float rad=radius(u);
            for(int j=0;j<=rings;j++){
                float theta=j*PI*2/rings;
                V n=r*cosf(theta)+v*sinf(theta);
                U k=m.add(a+n*rad,shader(u,n));
                if(j&&i)m.quad(k-rings-2,k-rings-1,k,k-1);
            }
        }
    }
    void stroke(V a,V b,V c,V d,float w,V color,int ns=12,int rings=6){
        tube(ns,rings,[&](float u){return path4(a,b,c,d,u);},[&](float){return w;},[&](float,V n){return lit(color,n,V(.45,-.38,-.8),.54);});
    }
    void line(V a,V b,float w,V color,int ns=2){
        stroke(a,mix(a,b,.33f),mix(a,b,.66f),b,w,color,ns);
    }
    template<class Shader>
    void oval(V center,V r,Shader shader,float roll=0,float yaw=0,int nt=24,int ny=15){
        m.grid(nt,ny,[&](float u,float v){
            float phi=(2*u-1)*PI,k=(v-.5f)*PI;
            V n(sinf(phi)*cosf(k),sinf(k),-cosf(phi)*cosf(k));
            V p=rotateZ(rotateY(n*r,yaw),roll);
            V normal=norm(rotateZ(rotateY({n.x/r.x,n.y/r.y,n.z/r.z},yaw),roll));
            return Node{center+p,shader(normal,n)};
        });
    }
    void bulb(float x,float y,float d,float w,float h,float r,V color,float roll=0,float yaw=0){
        oval(anchor(x,y,d),V(w,h,r)*(d/F),[=](V n,V){return lit(color,n);},roll,yaw);
    }
    void sheet(float x0,float x1,float y0,float y1,float z,V c){
        m.quad(anchor(x0,y0,z),anchor(x1,y0,z),anchor(x1,y1,z),anchor(x0,y1,z),c);
    }
    void rod(float x0,float y0,float x1,float y1,float depth,float w,V color){
        line(anchor(x0,y0,depth),anchor(x1,y1,depth),w*depth/F,color);
    }
};
#include "opposite.hpp"
struct Cabin:Model{
    Cabin(){
        // Moulded ceiling panels, two luminous rails and the brushed-steel beam.
        auto curve=[](float x){float u=x-220;return u*.014f+u*u*.000085f;};
        float railDepth=2245;
        auto rail=[&](float from,float to,float axis,float h,V a,V b,int strips=1){
            railDepth-=1.8f;
            m.grid(78,strips,[&](float u,float v){
                float x=mix(from,to,u);
                float fraction=smooth(308.f,723.f,x);
                float at=axis+v*h;
                float y=at+curve(x)+1.69f+fraction*7.26f;
                y-=smooth(146,190,at)*(3.35f+fraction*6.2f);
                float z=railDepth+(x-590)*.087f;
                V c=mix(a,b,v)*(1.021f+.006f*cosf(x*.027f));
                if(at>120&&at<176){
                    c+=V(16,16,14)*ga((at-141)/4.31f);
                    c+=V(10,8,7)*ga((at-148)/4.1f);
                    c=c-V(11,14,3)*ga((at-168)/8);
                }
                c+=V(4,4,2)*(noise(x*.018f,at*.27f)-.52f);
                c*=1-.057f*ga((x-339)/9,(at-155)/5);
                c*=1-.091f*ga((x-982)/16,(at-141)/7);
                return Node{anchor(x,y,z),c,at>129&&at<183?-2.f:0.f};
            });
        };
        sheet(-220,1600,-170,870,3900,V(5,10,11));
        rail(-200,1600,46,97,{133,148,103},{69,92,51},12);
        rail(-200,1600,103,15,{86,109,68},{64,89,48},6);
        rail(-200,1600,117,4,{68,84,44},{30,44,19});
        rail(-200,1600,121,9,{30,47,20},{50,73,30});
        rail(-200,1600,130,7,{60,83,27},{103,134,57});
        rail(-200,1600,137,9,{143,172,89},{201,226,124},6);
        rail(-200,1600,146,11,{214,233,135},{222,240,144},7);
        rail(-200,1600,157,21,{216,237,142},{81,95,52},11);
        rail(-200,1600,178,5,{114,131,62},{42,57,29});
        rail(-200,1600,183,7,{87,108,62},{173,194,146},5);
        rail(-200,1600,190,17,{3,12,7},{2,11,4});
        rail(-200,1600,177,2,{53,68,29},{33,51,21});
        rail(-200,1600,207,3,{142,161,113},{37,47,24});
        m.grid(124,102,[&](float u,float v){
            float x=-240+u*1900,y=88+curve(x)+7.3f*smooth(308,723,x)-v*231;
            float wave=.35f+.52f*sinf(PI*u);
            V c=V(3,5,3)+V(21,22,13)*wave*smooth(.02f,.34f,v);
            c+=V(13,14,10)*(fbm(x*.006f,y*.018f,4)-.55f);
            c+=V(41,36,24)*ga((v-.263f)/.039f)*wave;
            c+=V(23,22,14)*ga((v-.273f)/.017f)*wave;
            c+=V(17,15,9)*(noise(x*.032f+v*.31f,v*7.72f)-.44f)*wave;
            c*=1-.24f*ga((x-475)/46,(v-.37f)/.18f);
            c+=V(37,33,20)*ga((v-.52f)/.052f)*wave;
            c+=V(9,10,5)*ga((v-.39f)/.04f);
            return Node{anchor(x,y,1480+v*111),c};
        });
        // Rear doors, exterior window and gasket inside the reflection.
        m.grid(88,90,[&](float u,float v){
            float x=249+578*u-13*v,yt=212+(x-260)*.046f;
            float y=yt+242*v;
            V c=mix(V(223,243,238),V(113,166,173),smooth(.18,.72,v));
            float sun=gxy(x,y,383,258,150,45);
            c+=V(21,23,18)*sun;
            c+=V(14,21,23)*ga((x-345)/106,(v-.39f)/.19f);
            c+=V(6,12,14)*ga((x-706)/111,(v-.44f)/.22f);
            c+=V(51,36,28)*(fbm(x*.013,y*.092,4)-.45f);
            c+=V(8,8,8)*ga((v-.20f)/.064f);
            c=c-V(6,9,9)*ga((v-.347f)/.022f);
            c+=V(9,9,9)*ga((v-.374f)/.023f);
            c*=1-.043f*ga((v-.31f)/.013f);
            c*=1-.035f*ga((v-.28f)/.008f);
            c=mix(c,V(56,101,107),smooth(.58,.95,v));
            return Node{anchor(x,y,3120),c,-1};
        });
        auto post=[&](float x,float y,float low,float half,float drift,float d,V color){
            m.grid(22,4,[&](float u,float v){
                float a=(u-.5f)*PI;
                float xx=x+half*sinf(a)+drift*v;
                float z=d-half*cosf(a)*d/F;
                V tint=color*(.72f+.37f*sin(9*u)+.31f*cos(18*u));
                tint+=V(112,128,101)*ga((u-.29f)/.065f)*smooth(.55f,0.f,v);
                tint+=V(123,124,104)*ga((u-.75f)/.03f)*smooth(.42f,0.f,v);
                return Node{anchor(xx,mix(y,low,v),z),tint*(x<230?.28f:.89f)};
            });
        };
        post(257,206,496,18,-16,2740,V(93,107,87));
        post(420,204,460,10,-12,2860,V(103,108,85));
        post(680,219,497,12,-13,2780,V(91,99,76));
        post(830,235,500,20,-20,2720,V(67,68,45));
        for(int i=0;i<3;i++)rod(258,211+3*i,821,238+3*i,2680,1.45f,V(126,144,104)*(i?.83f:1));
        sheet(-200,222,206,725,2640,V(6,11,12));
        post(166,49,672,45,-21,1880,V(76,62,26));
        post(205,131,725,12,-19,2110,V(62,51,22));
        // Amber return on an anodized mullion. The off-axis glints are
        // clipped by the sill on the near side of the door.
        m.grid(28,33,[&](float u,float v){
            float x=209+37*u-19*v,y=172+278*v;
            float r=ga((u-.71f)/.09f)+.41f*ga((u-.91f)/.022f);
            float bright=.47f+.53f*ga((v-.29f)/.26f);
            V c=V(41,36,15)*(1-.47f*u)+V(109,114,81)*r;
            c*=bright*(.91f+.16f*noise(u*8,v*9));
            c+=V(34,61,59)*ga((u-.88f)/.048f,(v-.5f)/.34f);
            return Node{anchor(x,y,1860-13*sinf(PI*u)),c};
        });
        rod(218,168,203,428,1790,1.22f,{36,42,29});
        rod(227,176,213,417,1820,.78f,{63,57,28});
        sheet(837,1350,246,533,2690,V(8,16,16));
        sheet(858,979,262,417,2620,V(15,27,26));
        rod(990,269,968,465,2560,4,V(31,41,33));
        rod(924,248,1180,275,2430,2.6f,V(160,172,109));
        rod(839,423,1233,469,2310,26,V(29,36,25));
        rod(844,430,1191,474,2280,1.1f,V(59,71,53));
        // Strap and its curved handhold, fixed to the overhead rail.
        stroke(anchor(882,140,1640),anchor(858,171,1645),anchor(857,176,1640),anchor(807,177,1630),3.8f,{43,53,20});
        stroke(anchor(874,147,1631),anchor(857,175,1638),anchor(832,175,1631),anchor(801,176,1625),.92f,{177,193,134});
        rod(777,130,772,146,1660,1.5f,V(33,45,24));
        bulb(801,195,1770,13,22,8,V(114,121,79),.65f);
        bulb(798,196,1712,6,11,6,V(55,66,27),.65f);
        bulb(801,198,1704,4,6,3,V(109,120,77),.65f);
        stroke(anchor(815,182,1698),anchor(822,194,1701),anchor(808,205,1700),anchor(795,213,1698),1.2f,V(55,68,29));
        rod(791,203,784,219,1699,2.8f,V(113,129,84));
        rod(806,179,782,217,1740,1.1,V(50,58,30));
        rod(793,205,789,222,1710,2.1,V(59,73,32));
        bulb(786,230,1640,8,11,7,V(62,70,42));
        rod(777,236,789,236,1550,1.2f,V(129,142,91));
        rod(777,246,791,247,1550,1.6f,V(31,39,20));
        bulb(783,240,1600,10,5,4,V(84,99,67));
        // Seat and a cropped rider near the opposite door.
        // Another passenger looks down from the adjacent seat. Her near
        // temple, earlobe and the outline of an earbud cross the jamb.
        size_t adjacent=m.vertices.size();
        // The neck and coat occlude the narrow gap under the bowing head.
        bulb(823,386,2647,17,34,29,V(21,18,18),-.18f);
        bulb(808,402,2664,28,17,23,V(6,9,10),.74f);
        bulb(817,406,2644,24,15,24,V(4,10,15),.33f);
        stroke(anchor(803,382,2509),anchor(809,384,2517),anchor(815,397,2517),
               anchor(831,402,2519),1.48f,V(59,61,59));
        bulb(818,344,2633,27,39,32,V(25,22,20),.16f);
        bulb(814,338,2608,28,35,36,V(6,11,15),.36f);
        bulb(823,365,2563,20,27,32,V(33,29,27),.31f);
        bulb(813,364,2522,5.89f,8.71f,2.9f,V(56,44,38),.19f);
        bulb(813,364,2519,3.41f,5.01f,1.2f,V(28,23,21),.19f);
        bulb(814,367,2515,1.94f,2.94f,2.1f,V(174,182,174),.22f);
        stroke(anchor(815,367,2510),anchor(817,382,2513),
               anchor(818,390,2515),anchor(834,402,2516),.84f,V(56,59,61));
        for(int k=0;k<86;k++){
            RNG rng(82357+k);
            float u=k/85.f,dx=rng(-1.12f,1.38f);
            stroke(anchor(817+u*11,304+7*u,2545),anchor(786+dx,307+17*u,2546),
                   anchor(779+dx+14*u,341+31*u,2543),anchor(795+u*16,372+dx*5,2538),
                   rng(.42f,1.1f),V(7,14,18)*rng(.3f,1.16f),19,4);
        }
        for(size_t i=adjacent;i<m.vertices.size();i++)m.vertices[i].finish=2;
        m.shade(anchor(830,258,2530),anchor(854,262,2510),anchor(842,456,2510),anchor(815,449,2530),
                V(42,42,28),V(16,19,15),V(21,25,20),V(29,29,18));
        rod(826,246,811,425,2300,1.8f,V(86,103,98));
        rod(836,248,823,424,2290,1.35f,V(29,22,17));
        bulb(831,492,2410,106,74,36,V(43,54,51),-.3f);
        // A scuffed aluminium partition, the back of the bench and lower trim.
        m.shade(anchor(822,449,1670),anchor(912,465,1670),anchor(918,575,1660),anchor(819,566,1660),V(15,23,21),V(20,30,28),V(31,45,43),V(33,47,49));
        rod(910,467,938,580,1630,3,V(36,53,51));
        rod(928,469,956,581,1640,1.3f,V(88,85,77));
        m.shade(anchor(760,552,1160),anchor(1114,550,1160),anchor(1134,735,1170),anchor(778,735,1170),V(10,16,19),V(11,16,17),V(2,4,3),V(4,4,5));
        rod(756,552,1114,550,1146,.74f,V(84,92,96));
        m.shade(anchor(862,451,1260),anchor(930,471,1260),anchor(918,558,1210),anchor(837,559,1210),
            V(28,35,29),V(18,25,23),V(33,48,46),V(36,50,46));
        rod(923,462,942,554,1198,1.39f,V(36,42,40));
        rod(929,462,951,557,1192,1.1f,V(58,63,56));
        rod(858,570,872,565,1143,2.6f,V(42,50,56));
        // The pole sits in front of the light. The cool/warm longitudinal glints migrate
        // slightly relative to the reflected riders as the viewpoint changes.
        m.grid(88,68,[&](float u,float v){
            float a=(u-.5f)*PI;
            float x=907-53*v+28*sinf(a),y=129+443*v,z=1310-41*cosf(a);
            V c=V(14,18,9)+V(32,39,27)*ga((u-.24f)/.16f)+V(17,18,12)*ga((u-.72f)/.126f);
            c+=V(34,36,18)*ga((u-.17f)/.037f);
            c+=V(36,40,36)*ga((u-.301f)/.012f);
            c+=V(14,18,12)*ga((u-.635f)/.08f,(v-.28f)/.21f);
            c+=V(45,42,25)*ga((u-.222f)/.045f,(v-.18f)/.08f);
            c*=1-.41f*ga((u-.37f)/.05f,(v-.27f)/.21f);
            c*=1-.59f*ga((v-.613f)/.004f);
            c*=.51f+.66f*ga((v-.27f)/.24f);
            c*=.28f+.72f*smooth(.02f,.13f,v);
            c+=V(8,7,6)*(fbm(u*16,v*8,4)-.51f);
            return Node{anchor(x,y,z),c};
        });
        m.shade(anchor(868,136,1270),anchor(945,142,1270),anchor(933,173,1280),anchor(876,167,1280),
            V(5,9,3),V(4,7,3),V(17,24,11),V(11,18,8));
        rod(872,143,939,148,1260,.81f,{36,38,24});
        rod(866,181,848,372,1252,.65f,{96,105,80});
        rod(852,287,841,368,1254,.95f,{51,64,58});
        rod(885,399,908,404,1240,.89f,{8,11,5});
        // Moving specular details, ventilation slots, door jamb and glazing seals.
        for(float x:{266.f,421.f,680.f,814.f}){
            float y=207+(x-265)*.048f;
            rod(x+3,y-3,x-9,y+194,2595,1.47f,{169,169,136});
            rod(x+6,y-4,x-5,y+193,2596,.98f,{33,42,29});
            rod(x+8,y-3,x-2,y+192,2596,.64f,{127,154,123});
            rod(x+2,y-5,x+1,y+28,2580,.86f,{224,233,184});
        }
        rod(265,210,824,238,2480,2.13f,{222,243,181});
        rod(264,206,827,234,2460,2.28f,{7,12,10});
        rod(265,213,824,241,2440,1.83f,{225,242,207});
        rod(269,217,817,245,2450,1.21f,{68,81,56});
        rod(269,219,817,247,2448,.9f,{104,118,99});
        rod(281,281,410,287,2420,.46f,{95,116,117});
        rod(281,284,409,290,2420,.44f,{166,189,186});
        rod(290,288,416,292,2420,.49f,{151,176,177});
        rod(693,275,807,281,2440,1.27f,{177,209,206});
        rod(693,277,807,283,2440,1.2f,{189,214,202});
        rod(921,248,1097,264,2335,1.54f,{168,181,133});
        rod(955,231,1151,259,1961,1.7f,{158,176,121});
        rod(1140,169,1132,258,1916,3.97f,{2,6,3});
        rod(1146,165,1139,257,1916,1.75f,{52,68,48});
        rod(925,250,1097,267,2335,.68f,{35,44,31});
        rod(944,266,1088,279,2300,2.7f,{6,14,13});
        rod(925,437,1129,463,2200,1.05f,{65,73,59});
        rod(920,430,1129,459,2200,2.1f,{8,13,9});
        rod(935,271,908,407,2260,2.21f,{31,38,23});
        m.shade(anchor(918,368,2270),anchor(1047,380,2270),anchor(1044,445,2270),anchor(910,432,2270),
                V(13,21,17),V(5,10,10),V(2,5,2),V(4,6,3));
        m.shade(anchor(985,273,2190),anchor(1124,284,2190),anchor(1121,456,2170),anchor(976,443,2170),
                V(4,7,7),V(2,4,3),V(2),V(8,10,6));
        // The scuffed trim of the seat falls out of focus below the forearm.
        m.grid(184,33,[&](float u,float v){
            float x=763+278*u,y=552+63*v-.003f*(x-760);
            float scratches=sq(noise(x*.17f,y*.67f))*noise(x*.11f,y*.6f);
            V c=V(1.2f,3.6f,4.7f)+V(9,11,16)*ga((v-.08f)/.23f)+V(29,37,41)*scratches*(1-v);
            c*=1-.5f*smooth(.23f,.61f,v);
            return Node{anchor(x,y,1150),c};
        });

    }
};
#include "glass.hpp"
#include "backseat.hpp"
#include "companion.hpp"
#include "portrait.hpp"
#include "hands.hpp"
struct Coach{
    Viaduct viaduct;
    Cabin room;
    Companion rider;
    BackSeat farDoor;
    Passenger foreground;
    Hands phone;
    Grip grip;
    RGB dim,transmitted,halo;
    // Reciprocal distances of reflected surfaces after the pane. The depth
    // response controls the relative prominence of the nearer silhouettes
    // in daylight and the angular spread of the opposing window.
    // x is diffuse skin or cloth, y is the open opposing window and z is
    // the fluorescent diffuser. Their source radiances overlap near edges.
    Image<V> interfaces;
    // Compartment and camera share train translation. For the family of mirror
    // cameras the traveller near the glass shifts faster than the far door.
    void expose(Raster& lens,const Shot& s,float jitterX,float jitterY){
        float f=s.f;
        lens.clear(V(3,4,5));
        if(lens.finish.w==1)lens.finish=Image<float>(W,H);
        lens.finish.fill(0);
        lens.jitterX=jitterX;lens.jitterY=jitterY;
        // Constrain one camera rig by the near pole, bottom of the black trim
        // and rear mullion. Translation in screen space scales with inverse depth.
        float poleX=through(f,{{0,-32},{20,-16},{50,-24},{75,-28},{97,-58},{110,-64},{117,-40},{120,-32},{122,-30},{124,-18},{126,-7},{128,0},{131,7},{136,14},{150,-11},{178,2},{210,-1},{237,6},{255,21}});
        float poleY=through(f,{{0,45},{36,43},{65,33},{101,-5},{111,-9},{117,-6},{119,-6},{122,-11},{124,-11},{126,-5},{128,0},{131,6},{136,16},{146,32},{176,49},{211,61},{255,78}});
        float backX=through(f,{{0,26},{16,29},{43,19},{61,14},{79,-6},{100,-30},{113,-14},{119,-4},{122,-7},{125,-3},{128,0},{132,7},{135,11},{142,9},{155,3},{166,16},{200,10},{229,8},{255,34}});
        float backY=through(f,{{0,36},{32,34},{60,30},{86,6},{106,-7},{119,-3},{123,-8},{125,-6},{128,0},{132,7},{136,12},{154,32},{177,40},{203,45},{224,54},{255,72}});
        // The reflected aperture is slightly larger as the photographer
        // approaches the glass. The rear seat and foreground reader move by
        // different amounts relative to it.
        float approach=smooth(121,92,f);
        float retreat=smooth(145,185,f);
        float moving=approach+retreat;
        float seatShift=through(f,{{0,21},{40,22},{74,9},{117,-7},{128,0},{154,10},{178,18},{225,8},{255,-5}});
        float leanBack=through(f,{{0,-11},{22,-9},{70,-13},{98,-11},{117,-5},{128,0},{141,-4},{184,-8},{219,-6},{255,-4}});
        float sideShift=through(f,{{0,-5},{18,0},{53,6},{78,-4},{99,10},{112,3},{131,5},{157,2},{190,-1},{225,7},{255,-6}});
        float sideLift=through(f,{{0,-19},{30,-21},{63,-18},{93,-12},{114,-8},{124,-1},{128,0},{142,-3},{161,-13},{195,-16},{221,-22},{255,-27}});
        auto regular=[&](Node n){
            V p=n.p;
            float dz=1/p.z,x=640+F*p.x*dz,y=360+F*p.y*dz;
            float d=sat((dz-1.f/2820)/(1.f/1270-1.f/2820));
            x+=mix(backX,poleX,d);
            y+=mix(backY,poleY,d);
            float roll=s.skyRoll-.055f;
            float rear=smooth(2130,2490,p.z);
            x+=sideShift*rear;
            x-=smooth(668,837,x)*rear*moving*11.76f;
            if(n.finish>1){
                float lean=smooth(94,119,f)*smooth(129,119,f);
                x+=6.94f-36.8f*lean;
                y+=1.19f-3.51f*lean;
                n.finish=1;
            }
            y+=sideLift*rear*.51f;
            y+=moving*rear*(y-301.f)*.048f;
            // Angle of the rear glazing relative to the handheld camera. The
            // far window sees aerials in the opposite direction, causing a
            // separate, faint return behind the reflected travellers.
            if(p.z>3090.f){
                float throughWall=smooth(112,124,f)*smooth(149,136,f);
                float rise=.928f+.089f*throughWall+.037f*sinf(.087f*f+.031f*sinf(f*.27f));
                float cloud=fbm((x-3.61f*f)*.003f+.47f,(y+.91f*f)*.029f,4);
                n.c*=rise*(.971f+.087f*cloud);
                n.c+=V(6,2,1)*cloud;
            }
            y+=roll*(x-560)*.32f;
            return Node{{x,y,dz},n.c,n.finish};
        };
        lens.draw(room.m,regular);
        Opposite(s,backX+sideShift,backY+sideLift*.51f).expose(lens);
        size_t backPart=0;
        lens.draw(farDoor.m,[&](Node node){
            auto q=regular(node);
            // The passenger by the opposite door leans away from the aisle.
            q.finish=1;
            if(node.p.z>2390&&q.p.x>320+backX){
                float shoulder=smooth(315,370,q.p.x-backX);
                q.p.x+=shoulder*(seatShift+8.81f*smooth(144,154,f)*smooth(234,191,f));
                q.p.y+=shoulder*7.31f*smooth(145,154,f)*smooth(231,201,f);
                q.p.y+=shoulder*8.91f*smooth(353,301,q.p.y-backY);
            }
            if(backPart++>=farDoor.arm){
                q.p.y+=leanBack;
                q.p.x+=.43f*seatShift;
                float flex=sinf((f-128.f)*.182f);
                float k=smooth(323,261,q.p.y-backY);
                q.p.x+=flex*k*.83f;
                q.p.y+=flex*k*1.71f;
            }
            return q;
        });
        float shiftGrip=through(f,{{0,13},{33,29},{61,28},{93,44},{110,34},{120,1},{128,0},{141,-2},{174,-13},{208,1},{227,-4},{255,-14}});
        float gripSway=through(f,{{0,-4},{33,-2},{70,5},{106,-3},{117,5},{121,3},{126,.9},{128,0},{133,-1},{152,4},{179,2},{225,-5},{255,2}});
        lens.draw(grip.m,[&](Node n){
            Node a=regular(n);
            float wrist=smooth(896,785,a.p.x-poleX);
            a.p.x+=shiftGrip;
            a.finish=1;
            a.p.y+=.32f*sideLift;
            a.p.x+=through(f,{{0,15},{18,8},{33,7},{46,13},{60,-9},{77,-15},{90,-2},{110,-4},{119,0},{125,0},{255,0}});
            a.p.y+=through(f,{{0,-15},{18,-21},{45,-24},{66,-8},{82,-2},{94,5},{106,16},{114,6},{119,0},{126,0},{157,-2},{189,4},{204,-7},{231,-9},{255,-17}});
            a.p.y-=smooth(147,191,f)*smooth(247,210,f)*(16+9*smooth(707,856,a.p.x));
            a.p.x-=smooth(90,118,f)*smooth(124,118,f)*9.56f;
            float loose=smooth(464,532,a.p.y-poleY);
            float move=sinf(.154f*(f-128));
            a.p.x+=wrist*(gripSway+loose*move*3.5f);
            a.p.y+=wrist*move*1.8f+loose*move*1.2f;
            float x=a.p.x-poleX,y=a.p.y-poleY;
            float occlusion=.73f*ga((x-652)/32,(y-501)/69)+.33f*ga((x-714)/76,(y-544)/34);
            a.c*=1-.76f*occlusion;
            a.c*=1-.34f*ga((x-792)/11,(y-430)/42);
            a.c*=1-.19f*ga((x-717)/31,(y-455)/37);
            a.c+=V(5,4,3)*smooth(803,837,x)*smooth(415,385,y);
            float exterior=smooth(69,94,f)*smooth(117,106,f);
            float skin=smooth(798,847,x)*smooth(481,444,y);
            a.c+=V(23,8,2)*skin*exterior;
            return a;
        });
        float riderRoll=.045f*sinf((f-128)*.034f)+.018f*sinf((f-128)*.167f);
        float riderYaw=through(f,{{0,-.29},{36,-.14},{91,-.24},{115,-.09},{122,-.03},{128,0},{139,.042},{166,.01},{205,-.01},{222,.085},{238,.155},{255,.16}});
        float riderTilt=through(f,{{0,-.04},{40,.06},{88,-.09},{121,-.04},{128,0},{140,.038},{190,-.03},{245,.02},{255,.021}});
        lens.draw(rider.m,[&](Node n){
            V p=n.p-originRider;
            float k=smooth(119,24,p.y);
            n.p=originRider+rotateZ(rotateX(rotateY(p,riderYaw*k),riderTilt*k),riderRoll*k);
            Node a=regular(n);
            float tall=smooth(91,15,p.y);
            a.p.x+=3.1f*sinf(.136f*(f-128));
            a.p.x+=tall*(approach*(7+24*ga((f-96)/24))-7*retreat);
            a.p.x+=tall*(.007f*p.x+1.67f);
            a.p.x-=tall*.92f*ga((p.y-32)/19)*smooth(20,47,p.x);
            a.p.y+=tall*(1.41f+.116f*max(0.f,p.x-20.f));
            a.p.y+=tall*1.13f*smooth(-.5f,31.f,p.y);
            a.c*=1-.15f*smooth(-12,36,p.y)*smooth(25,42,p.x);
            a.p.y+=tall*sideLift*.77f;
            a.finish=1;
            a.p.y+=1.4f*sinf(.129f*(f-128));
            return a;
        });
        float headX=through(f,{{0,-7},{17,-2},{37,-7},{55,-13},{68,-27},{87,-75},{103,-92},{113,-66},{119,-46},{122,-36},{124,-26},{126,-12},{128,0},{131,14},{134,19},{137,11},{139,-2},{143,-22},{163,-15},{180,-20},{200,-8},{223,-8},{246,5},{255,12}});
        float headY=through(f,{{0,55},{45,53},{65,46},{95,0},{115,-6},{121,-11},{124,-12},{126,-7},{128,0},{131,8},{134,13},{138,16},{143,27},{148,38},{185,62},{222,81},{255,86}});
        float nod=through(f,{{0,-.06},{41,.03},{103,.012},{118,-.061},{125,-.024},{128,.0},{136,.038},{145,.063},{204,-.042},{255,.024}});
        float sway=through(f,{{0,-.05},{55,-.035},{115,-.067},{124,-.023},{128,0},{134,.024},{139,.044},{161,.017},{195,.027},{255,-.02}});
        float turn=through(f,{{0,.10},{39,.02},{74,-.08},{110,-.05},{122,-.021},{128,0},{136,.014},{148,-.01},{212,.052},{255,-.04}});
        headX+=through(f,{{0,11},{20,17},{48,12},{73,18},{93,38},{107,45},{116,21},{123,3},{128,0},{135,0},{141,5},{163,6},{179,1},{198,11},{225,9},{255,3}});
        headY+=.71f*sideLift;
        float settle=smooth(122,127,f)*smooth(143,138,f);
        nod+=.025f*settle+.008f*ga((f-132)/2.4f);
        sway+=.011f*settle-.014f*ga((f-126)/2.8f);
        turn+=.017f*settle+.008f*ga((f-130)/3.4f);
        Passenger::EyeControls eyes(f);
        auto meter=foreground.complexion.meter(f,turn,nod);
        size_t bodyVertex=0;
        float breath=sinf((f-128)*.09f);
        float release=sinf((f-128)*.169f);
        float drift=sinf(.125f*(f-128))+.35f*sinf(.316f*(f-128));
        // Short locks react after the head changes direction. Damping is
        // greatest near the roots and changes with the length of the lock.
        float read=through(f,{{0,.12},{122,.2},{125,-.19},{128,.11},{132,.36},{134,.71},{138,.69},{142,.24},{255,.07}});
        float pendulum=through(f,{{0,.1},{20,-.1},{50,.07},{75,.16},{95,-.3},{111,.16},{121,-.28},{124,-.74},{128,0},{131,.65},{134,.91},{138,.12},{142,-.24},{149,.18},{164,-.07},{240,-.14},{255,.07}});
        lens.draw(foreground.m,[&](Node n){
            size_t id=bodyVertex++;
            if(id<foreground.complexion.baked.size())n.c=foreground.complexion.develop(id,meter);
            if(id>=foreground.eyeStart&&id<foreground.eyeStart+foreground.knots.size())
                foreground.poseEye(id,n,eyes);
            V p=n.p-originHead;
            float k=smooth(186,-60,p.y);
            float subtle=smooth(-22,-59,p.z);
            if(subtle>0){
                float mouth=smooth(48,67,p.y)*smooth(111,92,p.y)*smooth(46,15,fabsf(p.x));
                float lower=smooth(71,89,p.y)*smooth(112,90,p.y);
                p.x-=mouth*(lower*read*1.76f+.37f*release+.82f*settle);
                p.y+=mouth*lower*(1.27f*read+settle*.51f);
                p.z-=mouth*lower*.71f*read;
                p.y+=subtle*mouth*(.72f*breath+.91f*release);
                float eye=smooth(-40,-28,p.y)*smooth(-3,-13,p.y)*smooth(43,29,fabsf(fabsf(p.x)-41));
                p.y+=subtle*eye*.19f*release;
            }
            float locks=smooth(59,195,p.y)*smooth(-11,-47,p.z);
            float sideLock=smooth(-75,-119,p.x)*smooth(-16,-62,p.z);
            p.x+=sideLock*(1.41f*pendulum+.93f*drift)*smooth(-84,121,p.y);
            if(id>=foreground.wireStart){
                float loose=smooth(43,165,p.y)*smooth(-39,0,p.x);
                // The wire lags the skull on the approach and swings back when
                // the passenger steadies the phone, both endpoints restrained.
                float swing=sinf(.187f*(f-127.6f))+.37f*sinf(.32f*(f-126));
                p.x+=loose*(2.73f*swing-1.94f*pendulum);
                p.y+=loose*(1.81f*swing+2.12f*pendulum);
                p.z+=loose*3.64f*breath;
            } else if(id>=foreground.eyeStart+foreground.knots.size()){
                float bang=smooth(-111,-8,p.y)*smooth(2,-16,p.y)*smooth(-79,-124,p.z);
                float spring=.71f+.34f*sinf(p.x*.094f)+.23f*sinf(p.x*.31f);
                float wisp=.53f*sinf(.56f*(f-127)+p.x*.051f);
                p.x-=bang*(pendulum*3.83f+wisp)*spring;
                p.y+=bang*(pendulum*1.32f+wisp)*spring;
                p.z+=bang*(pendulum*.91f+breath*.48f);
            }
            p.x+=locks*drift*4.6f;p.z-=locks*breath*2.2f;
            p.y+=smooth(84,245,p.y)*breath*1.56f;
            V q=originHead+rotateZ(rotateX(rotateY(p,turn*k),nod*k),sway*k);
            float x=640+F*q.x/q.z+headX;
            float y=360+F*q.y/q.z+headY;
            y+=1.39f*smooth(128,136,f)*smooth(145,138,f);
            float par=smooth(86,184,p.y);
            x-=k*(35.f*turn+.86f*release);
            y-=k*57.f*nod;
            y+=par*(poleY-headY)*.42f;
            x+=par*(poleX-headX)*.24f;
            return Node{V(x,y,1/q.z),n.c,1};
        });
        // The two grips pivot differently around the phone. A tiny left thumb
        // flex and a compensated right wrist motion keep their tips in contact.
        float leftX=through(f,{{0,-19},{13,-7},{28,1},{52,-46},{70,-83},{85,-178},{98,-209},{112,-155},{121,-83},{125,-28},{126,-16},{128,0},{130,9},{132,13},{134,11},{137,-1},{140,-25},{143,-52},{153,-43},{191,-24},{223,-11},{255,19}});
        float leftY=through(f,{{0,28},{17,31},{34,61},{53,96},{72,86},{89,79},{104,63},{114,54},{119,37},{123,16},{125,-4},{128,0},{131,12},{134,18},{137,23},{140,40},{143,46},{166,67},{181,86},{212,90},{255,92}});
        float rightX=through(f,{{0,-18},{20,11},{57,-44},{89,-109},{107,-85},{117,-45},{120,-35},{122,-27},{125,-10},{128,0},{130,4},{133,0},{135,-12},{145,-36},{176,-34},{209,-18},{238,-7},{255,23}});
        float rightY=through(f,{{0,17},{24,32},{52,78},{90,61},{109,30},{117,15},{120,7},{123,-3},{125,-5},{128,0},{131,9},{134,23},{136,35},{142,44},{166,65},{181,80},{225,88},{255,94}});
        leftX+=through(f,{{0,28},{17,17},{46,-4},{70,-23},{98,-29},{114,-26},{122,-9},{126,0},{130,0},{141,6},{167,22},{200,18},{229,5},{255,-5}});
        leftY+=through(f,{{0,-11},{18,-8},{43,0},{67,5},{94,22},{113,18},{123,-3},{128,0},{139,-7},{161,8},{197,19},{233,7},{255,-4}});
        float wrist=through(f,{{0,.018},{11,-.013},{28,-.12},{54,.12},{86,.08},{106,.13},{122,.032},{128,0},{135,.017},{148,.051},{219,.16},{255,-.1}});
        // At the low point of the camera swing, the reader raises the
        // device toward the pane and rolls it in the supporting hand. The
        // thumb knuckle acts as a pivot. Both hands share that 3D motion.
        float reach=through(f,{{0,0},{49,0},{62,.08f},{72,.68f},{79,.86f},{91,1},{105,.93f},{115,.63f},{120,.27f},{124,0},{126,0},{255,0}});
        float pitch=through(f,{{0,0},{66,0},{74,-.067f},{85,.041f},{94,.14f},{111,.09f},{121,0},{127,0},{255,0}});
        float swivel=through(f,{{0,0},{57,0},{74,-.175f},{80,-.092f},{87,.067f},{94,.134f},{103,.164f},{110,.094f},{119,-.014f},{124,0},{128,0},{255,0}});
        V pivot=anchor(492,511,1040);
        float lift=through(f,{{0,0},{59,0},{73,15},{81,11},{92,3},{101,9},{108,11},{117,12},{124,0},{126,0},{255,0}});
        float draw=through(f,{{0,0},{55,0},{71,33},{78,41},{90,32},{103,19},{117,-17},{124,0},{126,0},{255,0}});
        float gripSettle=smooth(119,128,f)*smooth(141,134,f);
        leftY+=5.19f*gripSettle;leftX+=2.9f*gripSettle;
        float exposure=smooth(58,78,f)*smooth(112,92,f);
        size_t part=0;
        lens.draw(phone.m,[&](Node n){
            V p=n.p-originPhone;
            bool left=part>=phone.left&&part<phone.right,right=part>=phone.right;
            ++part;
            float dx=640+F*n.p.x/n.p.z;
            float dy=360+F*n.p.y/n.p.z;
            // Articulation decays to zero as the grip reaches the rigid rim.
            // In particular the thumb pad should not slide along the case when
            // the left wrist changes angle in the lead-up to the dark bay.
            float k=left?.48f*smooth(488,558,dx):right?.48f+.52f*smooth(651,729,dx):.48f;
            if(left){
                float thumb=smooth(526,512,dy)*smooth(502,546,dx);
                p.y-=thumb*release*1.43f;
                p.x+=thumb*breath*.95f;
                float tendon=ga((dx-566)/46,(dy-549)/19);
                p.y+=tendon*(1.21f*drift-.63f*release);
                p.z+=thumb*.96f*release;
                n.c+=V(4.3f,2.1f,1.3f)*gripSettle*ga((dy-557)/33,(dx-541)/53);
                float curl=smooth(581,643,dx)*smooth(561,516,dy);
                p.z+=curl*(5.7f+.42f*breath);
                p.y+=curl*(3.37f+.44f*release);
                p.x-=curl*(1.84f+.71f*breath);
            } else if(right){
                float fingertip=smooth(692,643,dx);
                float flex=ga((dy-562)/18,(dx-679)/42);
                p.z+=flex*2.16f*release;
                p.y-=flex*.92f*drift;
                p.x-=fingertip*.68f*release;
                p.x+=fingertip*2.71f;
                p.y-=fingertip*(.72f-.41f*drift);
                p.z+=fingertip*(3.1f+.21f*breath);
            }
            V q=originPhone+rotateZ(rotateY(p,.039f*drift),wrist);
            if(reach>.001f){
                V shift=anchor(492,511,-148*reach)+V(draw,lift,0);
                q=pivot+shift+rotateZ(rotateX(q-pivot,pitch),swivel);
                if(left){
                    float back=smooth(630,514,dx),pressure=smooth(567,524,dy);
                    float fingertips=smooth(497,591,dx);
                    n.c*=1+exposure*(.21f+.11f*back+.10f*pressure)-.41f*reach*smooth(93,114,f);
                    // Reflected skylight reaches the extended phalanges before
                    // the support passes back into the shadow of the seat.
                    n.c+=V(4.3f,1.9f,1.1f)*exposure*back;
                    n.c+=V(22.8f,10.3f,6.4f)*(fingertips*exposure*ga((dy-542)/33));
                }
            }
            float x=640+F*q.x/q.z+mix(leftX,rightX,k);
            float y=360+F*q.y/q.z+mix(leftY,rightY,k);
            n.p={x,y,1/q.z};n.finish=1;
            return n;
        });
    }
    void render(Raster& lens,const Shot& s,RGB& temp,RGB& out){
        // During the central reveal the returning image is sharp enough that
        // movement during an exposure matters, especially on the bright rail.
        if(s.f>112&&s.f<151){
            transmitted.fill(V(0));
            for(int i=0;i<3;i++){
                float dt=(i-1)*.149f;
                expose(lens,Shot(s.f+dt),.5f+.312f*(i-1),.5f+.312f*(((i+1)%3)-1));
                for(int k=0;k<N;++k)transmitted.data[k]+=lens.rgb.data[k]*(1.f/3);
            }
            std::swap(transmitted.data,lens.rgb.data);
        }else expose(lens,s,.5f,.5f);
        blur(lens.rgb,temp,out,1,1);
        blur(out,temp,dim,2,2);
        Pane glass(s);
        // Double glazing. Sum the four specular returns using the projected depth
        // of each object. Refraction makes the apparent glass shallower than air.
        for(int y=0;y<H;++y)for(int x=0;x<W;++x){
            float u=x-640,v=y-360;
            float z=max(0.f,lens.invZ(x,y));
            float a=1/sqrtf(1+sq(u/F)+sq(v/F));
            float k=1-a,k2=k*k;
            float fr=.043f+.957f*k2*k2*k;

            float thin=2.f*4.f/1.52f*z;
            float gap=2.f*9.5f*z;
            auto ray=glass.reflected(u,v,z);
            float ax=x+ray.x,ay=y+ray.y;
            float bx=x+ray.outerX,by=y+ray.outerY;
            V l=mix(lens.rgb.sample(ax,ay),dim.sample(ax,ay),.151f);
            V glint=out.sample(ax+thin*u,ay+thin*v);
            V outer=dim.sample(bx+(thin+gap)*u,by+(thin+gap)*v);
            V last=dim.sample(bx+(2*thin+gap)*u,by+(2*thin+gap)*v);
            float q=(.155f-.061f*smooth(.00058f,.00078f,z))*ray.flare;
            V reflected=l*(.797f-q)+glint*.203f+(outer*.65f+last*.35f)*q;
            transmitted(x,y)=reflected*(1+(fr-.043f)*9);
            // A blurred pupil samples the passengers and the opposite glazing
            // at different distances, with a separate aperture from the forward lens.
            auto sampleFinish=[&](int i,int j){
                float m=lens.finish(std::clamp(i,0,W-1),std::clamp(j,0,H-1));
                return m>.5f?V(1,0,0):m< -1.5f?V(0,0,1):m<-.5f?V(0,1,0):V(0);
            };
            int i=int(ax+.5f),j=int(ay+.5f);
            V pupil=sampleFinish(i,j)*.24f;
            pupil+=(sampleFinish(i-1,j)+sampleFinish(i+1,j)+
                    sampleFinish(i,j-1)+sampleFinish(i,j+1))*.119f;
            pupil+=(sampleFinish(i-2,j+2)+sampleFinish(i+2,j-2)+
                    sampleFinish(i+2,j+2)+sampleFinish(i-2,j-2))*.071f;
            pupil.x*=.68f+.32f*smooth(.00032f,.00061f,z);
            interfaces(x,y)=pupil;
        }
        // Unfocused return of the outer pane and a fainter ghost from the inner vinyl.
        blur(transmitted,temp,out,6,4);
        blur(out,temp,dim,5,4);
        // A wider lobe from the scuffed, out-of-focus outer coating. It is
        // only apparent when the reflected interior is veiled by daylight.
        blur(dim,temp,halo,21,17);
        viaduct.prepare(lens,s,temp);
    }
    V returnLight(int x,int y,const Shot& s,V outside)const{
        float u=x,v=y-185.f;
        // Ray intersection with the dark trackside bay. Its oblique sides and edge
        // velocity give the rolling reveal of the reflected carriage at the midpoint.
        float near=s.shutterL+s.edgeShift(false,v);
        float far=s.shutterR+s.edgeShift(true,v);
        float t=s.f;
        float leading=u-near,trailing=far-u;
        float returnCorner=max(smooth(132,140,t),smooth(-66,66,leading-trailing)*smooth(117,124,t));
        float yA=mix(s.bayRoof(false,leading),s.bayRoof(true,trailing),returnCorner);
        float dRoof=y-yA;
        float feather=7.31f+6.7f*ga((t-129)/6)+5.9f*ga((t-142)/6);
        // The matte is a shutter integral of the crossing. Angle-dependent
        // diffusion in the window scatters a little direct light beyond it.
        feather+=.0041f*fabsf(v);
        float shadow=smooth(-feather,feather,leading)*smooth(-feather,feather,trailing)*smooth(-5,12,dRoof);
        float gateSpread=ga((leading-24)/82)*smooth(129,122,t)+ga((trailing-32)/112)*smooth(130,137,t);
        float interiorBlend=ga(leading/139)*smooth(128,116,t)+ga(trailing/127)*smooth(132,142,t);
        float edgeDist=min(leading,trailing);
        V cabin=transmitted(x,y);
        V wall=V(.13f,.17f,.1f);
        if(t>88&&t<167){
            float lip=ga((leading-36)/29)*smooth(119,97,t)+ga((trailing-78)/40)*smooth(139,153,t);
            float rim=smooth(125,113,t)*ga((leading-30)/58)+smooth(131,149,t)*ga((trailing-38)/77);
            wall+=V(14,17,21)*gateSpread;
            wall+=V(9,11,12)*interiorBlend;
            wall+=V(25,33,39)*ga((edgeDist-9)/12)*gateSpread;
            wall+=V(17,25,29)*ga((edgeDist-79)/18)*interiorBlend;
            wall+=V(36,39,40)*rim;
            float strut=ga((leading-4)/4)*smooth(123,111,t)+ga((trailing-13)/9)*smooth(133,146,t);
            wall*=1-.68f*strut;
            float fader=smooth(135,149,t);
            wall+=V(19,26,27)*ga((trailing-40)/15)*fader;
            wall+=V(15,19,16)*ga((trailing-153)/61)*fader;
            wall+=V(42,52,51)*ga((trailing-134)/40,(y-394)/78)*fader;
            float stain=ga((trailing-65)/57)*fader+ga((leading-25)/42)*smooth(123,103,t);
            if(stain>.001f)wall+=V(23,25,23)*(stain*(fbm((leading+v*.17f)*.049f,y*.005f,4)-.47f));
            wall+=V(52,56,46)*lip;
            wall+=V(33,34,29)*ga((leading-57)/4)*smooth(117,106,t);
            float fadeR=smooth(136,156,t);
            wall+=V(15,19,18)*ga((trailing-30)/28)*fadeR;
            float coverage=viaduct.cover(x,y);
            if(coverage>0){
                float nearTime=max(smooth(125,111,t),smooth(133,145,t));
                float weight=smooth(64,-13,dRoof)+nearTime*.87f*smooth(-13,64,dRoof);
                float glint=ga((edgeDist-22)/17.f);
                V matte=viaduct.light(x,y);
                wall=mix(wall,matte/max(coverage,.05f),sat(weight*coverage))*(1+.09f*glint);
                if(dRoof<9)outside=outside*(1-coverage)+matte;
            }
        }
        float lum=.25f*outside.x+.65f*outside.y+.10f*outside.z;
        float pass=smooth(217,126,lum);
        float window=smooth(206+s.lampY,262+s.lampY,y)*smooth(484+s.lampY,387+s.lampY,y);
        float profile=smooth(164,236,fabsf(u-555-s.lampX));
        V ghost=dim.sample(x+8.2f+.009f*(x-640),y-2.4f+.011f*(y-330));
        // Reflected colours become less coherent as the glass receives more
        // daylight. The bright rear lamp is much weaker than the open sky.
        V returnType=interfaces(x,y);
        float nearDepth=returnType.x;
        float diffuser=returnType.z;
        float pane=returnType.y;
        float bright=smooth(132,216,lum);
        float daylightScatter=.313f+.09f*smooth(297,116,y)+.074f*nearDepth+.264f*bright;
        V daylightGhost=mix(ghost,dim(x,y),.57f*bright+.22f);
        V scatter=mix(cabin,daylightGhost,daylightScatter);
        float milky=smooth(166,218,t);
        scatter=mix(scatter,halo(x,y),nearDepth*(.149f+.518f*milky));
        float fixture=smooth(24,66,scatter.y-scatter.z)*smooth(78,145,scatter.y);
        float fluorescent=max(diffuser,fixture);
        // The lamp emission and the rear sky have quite different luminances
        // despite clipping at similar signal levels during the dark interval.
        float strip=smooth(184,213,lum);
        float rearRail=smooth(412,293,y)*smooth(174,219,y);
        float gloss=smooth(58,135,scatter.y);
        float metal=sat(1-.96f*pane-.8f*nearDepth-.96f*fluorescent)*gloss*rearRail;
        scatter=mix(scatter,daylightGhost,.51f*metal);
        scatter*=1-.56f*metal;
        scatter=mix(scatter,V(scatter.y*.997f,scatter.y,scatter.y*.986f),.86f*fluorescent);
        scatter*=1-(.71f+.13f*strip)*fluorescent;
        // In daylight, reflected light from the opposite window is stronger than
        // the unlit passengers. Low local contrast hides facial detail between passes.
        float shade=.98f-.038f*profile-.06f*smooth(400,629,y);
        float lamp=smooth(50,144,cabin.y)*(.18f+.82f*pane)*(1-.96f*fluorescent);
        float high=smooth(160,98,lum)*smooth(248+s.lampY,186+s.lampY,y);
        float strength=mix(.178f,.465f,smooth(417,503,y));
        strength=mix(strength,.58f+profile*.081f,lamp*window);
        strength=mix(strength,.21f,high);
        float late=smooth(144,189,t);
        float sunken=window*lamp;
        float gain=strength*pass*(.81f+.097f*late);
        gain+=sunken*(.12f+.103f*late)*smooth(226,125,lum);
        gain+=pass*smooth(114,42,t)*(.26f*smooth(463,551,y)+.44f*gxy(x,y,815,451,65,61));
        float gripTone=smooth(5,19,scatter.x-scatter.y);
        gain+=pass*smooth(412,538,y)*gripTone*(.23f+.09f*smooth(109,82,t));
        gain+=pass*smooth(173,218,t)*.28f*gxy(x,y,853,458,105,64);
        float travel=smooth(85,113,t)*smooth(168,142,t);
        float floor=smooth(422,508,y);
        float lowDark=smooth(127,33,lum);
        float atGlass=lowDark*floor*pass;
        gain+=atGlass*(.13f+.15f*travel);
        // The lower hand slips into the shadow of the seat, then swings
        // back into the skylight as the train passes the dark structure.
        float low=smooth(482,542,y),raised=smooth(714,830,x);
        float leave=smooth(142,195,t);
        float earlyShade=smooth(13,54,t)*smooth(107,78,t);
        gain*=1-(.66f*leave+.48f*earlyShade)*low;
        gain*=1-.43f*smooth(12,31,t)*smooth(66,46,t)*low;
        gain+=pass*nearDepth*low*(.14f*smooth(28,7,t)+.28f*ga((t-87)/15));
        gain+=pass*gripTone*raised*smooth(502,439,y)*(.103f*smooth(117,78,t));
        gain*=1-.44f*leave*raised*gripTone;
        gain+=.108f*pass*gripTone*raised*smooth(88,16,t)*smooth(529,407,y);
        float daylight=.96f+.04f*profile;
        float aperture=window*lamp*smooth(227,130,lum);
        float blueLeak=smooth(389,458,y)*smooth(566,480,y);
        V cool=V(-3,3,4)*aperture;
        V c=outside*(mix(1.f,shade,pass)*daylight*(1-(.32f+.14f*late)*aperture))+scatter*gain+cool;
        c+=V(2.8f,3.3f,3.7f)*blueLeak*pass;
        // Aerial light in the window opposite the camera. As the grey block
        // arrives, its wall replaces the sky, reflecting more of that window.
        float clear=smooth(143,212,t);
        // Sum both skylights in radiance space to preserve the sign of
        // contrast across silhouetted aerials near the high exposure limit.
        float reach=smooth(173+s.lampY,228+s.lampY,y)*smooth(453+s.lampY,356+s.lampY,y);
        float upper=smooth(s.bearing(x)+33,s.bearing(x)-47,y);
        float rearSky=pane*reach*(1-.25f*upper*(1-.65f*clear));
        if(rearSky>.002f){
            float horizon=smooth(212,306,y-s.lampY);
            V opposing=mix(scatter,dim(x,y),.38f);
            opposing*=V(.959f,.995f,1.011f);
            float rearGain=.755f+.045f*horizon+.046f*clear-.083f*upper*(1-.55f*clear);
            float transfer=.821f+.039f*bright-.047f*clear;
            V colour=opposing*rearGain+V(1,3.5f,4.64f);
            V intensity=outside*outside*(transfer*transfer)+colour*colour;
            auto rollOff=[](float q){
                float signal=sqrtf(q);
                if(signal<=192)return signal;
                return 192.f+64.f*(1.f-expf(-(signal-192.f)/64.f));
            };
            V light(rollOff(intensity.x),rollOff(intensity.y),rollOff(intensity.z));
            c=mix(c,light,rearSky);
        }
        // The dark passenger reflects less of the sky than the bright
        // surroundings. The roofline remains visible through the dark cloth.
        float film=smooth(209+s.lampY,268+s.lampY,y)*smooth(513+s.lampY,389+s.lampY,y);
        float backlight=film*nearDepth*smooth(69,21,scatter.y);
        float bodyLight=nearDepth*(.38f+.62f*smooth(209,141,lum));
        float skyShare=smooth(86,187,lum);
        // The return from the opposing sky disappears behind the rider.
        // Direct daylight still passes through the pane across that silhouette.
        float blackCoat=ga((t-32)/59)+.63f*ga((t-93)/39)+.41f*ga((t-174)/31);
        c*=1-(.12f-.070f*skyShare+(.019f+.046f*skyShare)*blackCoat)*backlight;
        c*=1-.026f*bodyLight*smooth(82,159,lum)*smooth(151,60,scatter.y);
        float rich=film*nearDepth*smooth(8,24,scatter.x-scatter.y)*smooth(142,69,lum);
        c+=V(4.1f,1.9f,1.1f)*(rich*blackCoat);
        float pigment=smooth(3,24,scatter.x-scatter.y);
        float body=nearDepth*film*smooth(183,92,lum);
        c+=scatter*(.209f*body*(.34f+.74f*pigment));
        c+=V(6.1f,4.7f,3.2f)*body*(1-pigment);
        float stripLight=smooth(14,68,scatter.y-scatter.z);
        c=c-V(3.9f,3.3f,1.7f)*(stripLight*skyShare*smooth(279,213,y));
        float overhead=smooth(80,130,scatter.y)*smooth(20,67,scatter.y-scatter.z);
        float hot=smooth(132,204,t)*smooth(298,225,y);
        c+=scatter*(.045f*hot*overhead*smooth(174,83,lum));
        // Soft white return of the lamp visible through the high sky.
        c+=V(10,10,7.4f)*(fluorescent*smooth(63,187,lum)*(.62f+.21f*clear));
        // The fluorescent diffuser has a narrow direct streak and a wider
        // secondary return in the coating. The latter follows the lamp when
        // a pale wall takes the place of the bright exterior sky.
        V secondary=halo(x,y);
        float tube=smooth(19,78,secondary.y-secondary.z)*smooth(51,146,secondary.y);
        float flare=smooth(88,196,lum);
        float luminous=tube*(.33f+.41f*clear+.67f*milky)*(.74f+.26f*flare);
        c+=V(18,18,11)*luminous;
        c+=V(16,13,6)*fluorescent*(.29f+.75f*milky)*(.33f+.62f*flare);
        if(milky>.001f){
            float rail=smooth(38,190,secondary.y)*smooth(179,217,y)*smooth(341,281,y);
            c+=V(18,17,13)*rail*milky*(.92f-.54f*flare);
        }
        c+=V(7,5,3)*(nearDepth*gripTone*(1-low)*smooth(75,28,t)*pass);
        c+=V(4.2f,2.1f,1.1f)*(nearDepth*gripTone*pass*film*(1-raised));
        c+=V(7,9,8)*ga((y-253-s.lampY)/17)*ga((x-744)/211)*clear*pass;
        float facade=smooth(355,450,y)*smooth(620,520,y);
        float reflectedWall=smooth(105,132,t)*smooth(192,157,t);
        c+=V(8,12,15)*reflectedWall*facade*smooth(770,1035,x)*pass;
        // Towards the lower seal the near glass also catches eaves, trees
        // and the shadowed wrist. They veil the bright wall in this direction.
        c*=1-.119f*clear*smooth(427,593,y)*smooth(1160,976,x);
        c*=1-.13f*smooth(125,85,t)*smooth(94,31,lum)*smooth(383,572,y);
        float transit=smooth(74,93,t)*smooth(124,113,t);
        c*=1-.14f*transit*smooth(456,543,y)*smooth(98,53,lum);
        c+=V(3,8,7)*smooth(37,112,t)*gxy(x,y,635+s.lampX,353+s.lampY,29,57);
        // Offset silhouettes reflected in two extra optical surfaces remain
        // visible on the dark roof before the wall arrives.
        c+=V(10,4,1)*gxy(x,y,500+s.portraitX,548+s.portraitY,107,63)*atGlass;
        c+=V(7,5,3)*gxy(x,y,707+s.portraitX,579+s.portraitY,58,33)*atGlass;
        c+=V(7,4,2)*gxy(x,y,820+s.lampX,417+s.lampY,44,42)*pass;
        c=c-V(4,2,1)*nearDepth*clear*gripTone*low;
        float vbox=smooth(193,249,y)*smooth(634,334,y);
        c+=ghost*.035f*vbox;
        c+=V(11,3,1)*gxy(x,y,539+s.portraitX,331+s.portraitY,99,145)*pass;
        c+=V(9,4,3)*gxy(x,y,780+s.portraitX,412+s.portraitY,66,116)*pass;
        c+=V(16,9,3)*gxy(x,y,420+s.portraitX,516+s.portraitY,82,76)*pass;
        // Broad daylight off the bevel of the final block lifts the darks
        // inside the window recesses. The dark coat occludes the return from
        // the far glass. The rough outer pane spreads the passenger's image.
        if(milky>.002f){
            float coat=nearDepth*smooth(239,307,y)*smooth(569,417,y);
            float wash=coat*milky;
            V haze=V(77,77,79)+halo(x,y)*.21f;
            c=mix(c,haze,wash*.427f);
            c+=V(9.4f,8.5f,7.8f)*(wash*smooth(390,273,y));
            float opposing=window*reach*(1-nearDepth)*clear;
            c=mix(c,c*.89f+halo(x,y)*.103f,opposing);
        }
        // Lamp ghost in the outer sheet and a small return off the opposite
        // car window. The latter picks up moving lines and periodic highlights.
        if(shadow>0){
            float wallThick=smooth(90,175,edgeDist);
            float nearLip=(1-wallThick)*sat(gateSpread+interiorBlend);
            float lower=smooth(245,363,y);
            // The near return fades as the trailing jamb sweeps over its
            // reflection. Scattered foliage remains visible through the glass.
            float jamb=smooth(138,151,t)*smooth(331,139,trailing);
            if(jamb>0){
                float upright=ga((trailing-69)/31);
                float foliage=fbm((x-s.shutterR)*.021f,y*.052f,4);
                wall*=.53f+.51f*foliage;
                wall+=V(9,13,11)*(foliage*lower);
                float bright=smooth(61,181,cabin.y);
                float low=smooth(365,477,y);
                cabin*=1-jamb*(.14f+.27f*lower+.34f*low)*(1-.85f*bright);
                cabin*=1-smooth(152,160,t)*jamb*(.21f+.56f*low);
                cabin*=1-.29f*smooth(146,155,t)*ga((trailing-31)/32);
                wall*=1-.27f*low;
                float speck=ga((trailing-263)/38,(y-492)/65);
                wall+=V(65,76,77)*speck;
                cabin+=V(14,16,11)*upright;
            }
            float arriving=smooth(118,107,t);
            float leaving=smooth(133,144,t);
            float lowGlass=smooth(225,267,y);
            float upper=smooth(174,94,y);
            float darks=smooth(112,19,cabin.y);
            float beam=ga((leading-39)/27);
            float metalShadow=smooth(98,91,t);
            cabin*=1-arriving*(.21f*lowGlass*darks+.26f*upper);
            cabin*=1-.6f*arriving*smooth(60,146,leading)*lowGlass*darks;
            cabin*=1-.74f*metalShadow;
            cabin*=1-.59f*smooth(115,108,t)*smooth(265,344,y);
            cabin*=1-.33f*smooth(122,116,t)*smooth(423,501,y)*darks;
            cabin*=1-.35f*leaving*darks*smooth(338,461,y);
            cabin=cabin+V(24,23,21)*beam*arriving;
            float reflectedPost=smooth(53,127,leading)*smooth(222,141,leading);
            wall*=1-.38f*arriving*reflectedPost*lowGlass;
            float v1=ga((leading-23)/6);
            wall*=1-.83f*v1*arriving;
            float amp=nearLip*(.026f+.118f*lower);
            cabin=mix(cabin,ghost,amp*(1-.82f*jamb));
            // The end of the pillar briefly darkens the thin strips of the
            // doorway and sends a veil of cool light towards the jaw.
            float openEdge=ga((trailing-62)/58)*smooth(132,141,t);
            float veil=openEdge*smooth(490,306,y)*smooth(138,367,y);
            // The reader clears the jamb just after the face turns away.
            // Face and fingers sit closer to the glass than the far doors.
            float skin=smooth(6,27,cabin.x-cabin.y)*nearDepth;
            float fade=smooth(133,140,t)*smooth(147,143,t);
            cabin*=1+.109f*skin*fade;
            cabin+=V(4,8,11)*veil;
            float rim=ga((edgeDist-45)/70)*gateSpread;
            cabin+=V(12,15,18)*(rim*lower);
            float drift=(x+t*1.94f)*.016f;
            float rear=smooth(412,324,y)*smooth(209,239,y)*smooth(200,275,x)*smooth(842,759,x)*smooth(26,126,cabin.y);
            float cross=ga((y-s.lampY-289-.064f*(x-330)-3*sinf(drift))/2.7f);
            float rail=ga((y-s.lampY-281-.058f*(x-330))/6.7f);
            float glint=ga((x-417-s.lampX)/12,(y-277-s.lampY)/37);
            cabin+=V(4,6,8)*(cross+.17f*rail)*rear;
            cabin+=V(47,46,32)*glint;
            cabin+=V(28,29,24)*ga((x-421-s.lampX)/4,(y-281-s.lampY)/3.2f);
            cabin+=V(5,16,18)*gxy(x,y,745+s.lampX,311+s.lampY,28,14);
            cabin+=V(21,23,24)*ga((x-723-s.lampX)/1.5f,(y-317-s.lampY)/19);
            // Cool edge of the second pane at the upper edge of the device.
            cabin+=V(2.4f,7,12)*gxy(x,y,674+s.portraitX,531+s.portraitY,63,16);
            cabin+=V(4,4,5)*gxy(x,y,601+s.portraitX,472+s.portraitY,55,3);
            cabin+=V(7,8,8)*gxy(x,y,457+s.portraitX,204+s.portraitY,15,83);
            cabin+=V(15,17,11)*ga((x-453-s.portraitX)/2.4f,(y-296-s.portraitY)/71);
            float leak=smooth(192,71,edgeDist)*.016f*sat(gateSpread+interiorBlend);
            cabin+=outside*(leak*smooth(188,339,y));
            float lipLight=.67f-.46f*smooth(115,125,t)*smooth(149,140,t);
            lipLight*=1-.23f*leaving*smooth(425,559,y);
            lipLight*=1-.38f*arriving*smooth(191,475,y)*smooth(75,147,leading);
            float lipScatter=smooth(132,140,t)*smooth(150,143,t);
            cabin+=V(14.7f,17.2f,15.7f)*lipScatter*ga((trailing-47)/51,(y-212)/141);
            float shadowRim=ga((trailing-77)/43,(y-61)/59);
            wall+=V(55,68,77)*leaving*shadowRim;
            float sideShade=ga((trailing-13)/16,(y-329)/136);
            wall+=V(38,45,47)*lipScatter*sideShade;
            // Moving glaze over the train windows. The bright trim is sharp
            // at the middle of the passage and hazes over under the guard rail.
            float roughness=ga((trailing-70)/64)*leaving+ga((leading-64)/59)*arriving;
            float edgeHaze=roughness*(.13f+.29f*smooth(100,13,y));
            cabin=mix(cabin,ghost,edgeHaze);
            cabin*=1-.13f*arriving*ga((y-180)/48);
            float dimPanel=smooth(516,627,y)*smooth(461,209,x);
            cabin*=1-.57f*dimPanel;
            float glancing=smooth(33,121,x)*smooth(232,177,x);
            float obscure=smooth(135,148,t)*smooth(151,140,t);
            cabin+=V(11,9,3)*(glancing*smooth(577,301,y)*obscure);
            cabin*=1-.35f*glancing*smooth(412,558,y);
            // The deep cropped compartment is below the catchlight of the
            // bench trim, except for a seam of reflected chrome.
            cabin*=1-.78f*darks*smooth(554,595,y)*smooth(827,957,x);
            cabin*=1-.61f*darks*smooth(875,1060,x)*smooth(256,412,y);
            cabin*=1-.098f*leaving*ga((y-183)/52);
            float reveal=smooth(141,133,t)*smooth(115,124,t);
            float stage=ga((t-128)/8.3f)*smooth(316,491,y);
            cabin*=1+stage*.02f;
            float rearTint=rear*smooth(137,223,cabin.y);
            cabin*=V(1-.077f*rearTint,1-.042f*rearTint,1-.049f*rearTint);
            float brightRail=smooth(225,161,y)*smooth(102,141,cabin.y);
            cabin+=V(2.8f,3.9f,7.9f)*brightRail;
            cabin*=1-.31f*reveal*smooth(419,540,y)*smooth(47,15,min(leading,trailing));
            // Warm reflected light survives on the wet leading edge. Gentle
            // veiling glare softens the fluorescent reflection over the seal.
            float glintL=ga((leading-16)/14)*gateSpread;
            float glintR=ga((trailing-12)/21)*interiorBlend;
            float fine=ga((edgeDist-5.6f)/3.6f);
            V amber=V(17,13,6)*(.47f*glintL+.59f*glintR+.28f*fine);
            float warmth=smooth(327,151,y)*smooth(23,122,y);
            amber+=V(13,9,4)*(warmth*ga((edgeDist-37)/49));
            float smear=smooth(115,16,edgeDist)*(.13f+.19f*warmth);
            cabin=mix(cabin,dim(x,y),smear);
            c=mix(c,cabin+wall*lipLight+amber,shadow);
        }
        if(t>=89&&t<=166){
            float a=viaduct.leafAlpha(x,y);
            if(a>.001f){
                float green=smooth(118,107,t)+smooth(135,149,t);
                float interception=.146f+.59f*green;
                float sky= smooth(239,61,y);
                interception*=.83f+.17f*sky;
                float energy=.64f+.36f*green;
                c=c*(1-a*interception)+cabin*(a*interception*.84f)+viaduct.leafLight(x,y)*(interception*energy);
            }
        }
        return c;
    }
    V originRider=anchor(744,341,1870);
    V originHead=anchor(565,258,1440);
    V originPhone=anchor(609,566,1050);
};
} // namespace carriage
