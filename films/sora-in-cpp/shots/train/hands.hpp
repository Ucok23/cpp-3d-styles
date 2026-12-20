#pragma once
// Screen stations are in the undistorted train camera. The curves are lifted into
// millimetres before the joint sections, pressure flats, pads and nails are built.
struct HandModel:Model{
    static V position(V p){return anchor(p.x,p.y,p.z);}
    template<class Center,class Form,class Shade>
    void silhouette(Center center,Form form,Shade skin,int along=48,int around=32){
        m.grid(along,around,[&](float t,float s){
            V p=position(center(t));
            V tg=norm(position(center(min(t+.002f,1.f)))-position(center(max(t-.002f,0.f))));
            V side=norm(cross(tg,Z));
            V top=cross(tg,side);
            V radii=form(t);float th=2*PI*(s-.5f)+radii.z;
            float u=sinf(th),v=cosf(th);
            float a=sqrtf(fabsf(u)+.07f),b=sqrtf(fabsf(v)+.07f);
            V offset=side*(u*radii.x/(.45f+.55f*a))+top*(v*radii.y/(.45f+.55f*b));
            V normal=norm(side*(u*a*radii.y)+top*(v*b*radii.x));
            return Node{p+offset*(p.z/F),skin(t,u,v,normal)};
        });
    }
};
#include "skin.hpp"
struct Grip:HandModel{
    Grip(){
        // A wool sleeve tapers to the cuff. The upper seam twists upward just
        // before the hand curls under the rail. The inside of the sleeve falls
        // into cool shadow under the weight of the hanging elbow.
        auto cloth=[&](float t,float angle,float lift){
            float a=angle-.15f-.26f*smooth(.57f,1,t);
            float ca=cosf(a),sa=sinf(a);
            float seam=.49f-.31f*t;
            float w1=ga((angle-seam)/.055f);
            float w2=ga((angle-seam-.061f)/.035f);
            float w3=ga((angle-.54f-.63f*(t-.67f))/.34f)*ga((t-.89f)/.19f);
            float w4=ga((angle-1.11f+1.21f*(t-.71f))/.091f)*ga((t-.76f)/.21f);
            float w5=ga((t-.82f+.088f*sinf(a+.21f))/.034f)*smooth(.35f,2.51f,a);
            float ring=ga((t-.974f)/.014f);
            float flare=ga((t-.91f-.046f*sa)/.046f);
            float corrugation=.73f*sinf(24*t+sin(3*a))+.41f*sinf(48*t+4*a);
            float w=4.6f*w1-1.8f*w2+5.1f*w3-2.89f*w4-4.4f*w5+1.41f*ring+2.8f*flare+.75f*corrugation;
            float x=674+124*t+2.1f*ca*t*t-1.3f*sa*t*t;
            x+=8.4f*sq(1-t)*sa;
            float top=451-38*t+1.3f*sinf(PI*t)-5.1f*ga((t-.76f)/.21f);
            float bottom=606-90*t-14*sq(t);
            float r=(bottom-top)*.5f;
            float y=(top+bottom)*.5f-ca*(r+w+lift);
            float z=1257-66*t-sa*(r*.85f+w+lift);
            return anchor(x,y,z);
        };
        m.grid(113,119,[&](float t,float v){
            float a=(v-.33f)*2*PI;
            auto surface=[&](float t,float a){return cloth(t,a,0);};
            V p=surface(t,a);
            V dx=surface(t+.003f,a)-surface(t-.003f,a);
            V dy=surface(t,a+.01f)-surface(t,a-.01f);
            V n=norm(cross(dy,dx));
            float facing=sat(dot(n,V(-.39f,-.57f,-.71f)));
            float seam=.49f-.31f*t;
            float exposure=.58f+.48f*facing;
            float navy=smooth(.21f,.67f,t);
            float back=smooth(2.72f,.41f,a);
            V c=mix(V(2.1f,22,31),V(3.7f,21,32),navy);
            c+=V(24.3f,11.7f,7.4f)*ga((t-.86f)/.19f,(a-1.07f)/.76f);
            c+=V(23.4f,15.9f,13.8f)*ga((t-.96f)/.094f,(a-.93f)/.71f);
            c+=V(10,7,6)*ga((a-seam)/.061f);
            c*=1-.83f*ga((a-seam-.111f)/.054f);
            c*=1-.22f*ga((t-.82f+.1f*sinf(a))/.051f);
            c*=1-.48f*ga((t-.914f)/.058f,(a-1.64f)/.48f);
            c*=1-.24f*ga((t-.99f)/.032f);
            c*=exposure*(.19f+.84f*back);
            c+=V(.9f,2.3f,3.9f);
            c+=V(2.1f,4.6f,6.9f)*(noise(t*216,a*12)-.45f);
            return Node{p,c};
        });
        // Pale broken stitches catch the passing light above a much darker welt.
        for(int i=0;i<42;i++){
            float t=.47f+.51f*i/42.f;
            float a=.49f-.31f*t;
            line(cloth(t,a,1.1f),cloth(t+.0081f,a-.004f,1.1f),.47f,{23,34,46});
        }
        // Underarm fold and the shadow of the phone on the back of the sleeve.
        m.shade(anchor(641,531,1317),anchor(786,471,1305),anchor(854,735,1348),anchor(631,733,1370),
            V(2,9,13),V(.5f,2.7f,4.2f),V(.1f),V(.1f));
        // Wrist supporting the outer hand. The cross sections are flattened as
        // the palm folds over a cylindrical post. Fingertips bend behind the post.
        {
            SkinSculpt hand({754,352,-50},{168,159,122},1190,.87f);
            hand.volume({{787,467,18,22},{804,457,8,23},{822,445,7,24},{837,424,4,29},{854,412,6,24}},.83f,{60,41,26},8,0,false);
            hand.volume({{828,422,8,23},{849,402,3,21},{859,394,3,17}},.85f,{59,39,24},8,0,false);
            hand.volume({{840,399,3,12},{861,388,1,11},{878,385,3,11},{889,390,8,10},{893,397,21,9}},.94f,{67,43,30},3.2f,.2f);
            hand.volume({{841,405,-5,13},{860,402,-5,12},{880,404,-1,11},{891,408,11,9},{892,415,23,8}},.93f,{64,41,27},6.5f,.28f);
            hand.volume({{839,418,-6,12},{857,417,-7,12},{878,418,-2,11},{889,423,14,9},{888,432,30,7}},.96f,{61,39,24},6.1f,.23f);
            hand.volume({{835,432,1,12},{858,431,-5,10.5f},{875,431,-2,9},{883,435,11,7},{882,441,24,5}},.93f,{58,39,24},5.4f,.2f);
            hand.volume({{835,454,11,11},{850,450,9,11},{864,444,13,10},{878,431,28,8}},.87f,{47,29,17},3.6f,.2f);
            size_t gripStart=m.vertices.size();
            hand.extract(m,{-.28f,-.44f,-.84f});
            for(size_t k=gripStart;k<m.vertices.size();k++){
                auto& a=m.vertices[k];
                float x=640+F*a.p.x/a.p.z,y=360+F*a.p.y/a.p.z;
                float knuckle=ga((x-839)/15,(y-406)/11)+.41f*ga((x-857)/13,(y-403)/9);
                a.c+=V(7,4.3f,3.1f)*knuckle;
                float crease=ga((x-842)/20,(y-445.4f+.64f*(x-842))/2.21f);
                float sheen=ga((x-853)/7,(y-406.1f+.54f*(x-853))/3.11f);
                a.c+=V(9,8,7)*sheen;
                a.c*=1-.53f*crease;
                a.c*=1-.23f*ga((x-851)/26,(y-452)/11);
                a.c*=1-.16f*ga((x-848)/19,(y-440+.44f*(x-846))/3.2f);
                a.c+=V(4,2,1)*ga((x-857)/23,(y-415)/27);
                a.c*=1-.16f*ga((x-880)/15,(y-433)/18);
                // Skin fill bounced from the broad fluorescent strip breaks up
                // the directional shadow where the fingers curl away.
                float bend=ga((x-867)/27,(y-414)/22);
                a.c=mix(a.c,V(56,36,23),bend*.43f);
                a.c+=V(12,7,6)*ga((x-847)/26,(y-405)/26);
                float curled=ga((x-883)/14,(y-422)/23);
                a.c+=V(8,5,3)*curled;
                a.p.x+=curled*2.77f;
                a.p.y+=curled*1.91f;
                a.c*=1-.15f*ga((x-873)/14,(y-390+.12f*(x-871))/3.2f);
                a.c+=V(4,4,3)*ga((x-867)/9,(y-387+.21f*(x-866))/3.7f);
            }
        }
        stroke(anchor(849,390,1157),anchor(863,393,1160),anchor(875,397,1164),anchor(890,397,1178),.53f,{24,14,9});
        // The dark lining rolls over the wrist. A thin visible edge of ribbed
        // material separates the skin from the outside of the sleeve.
        m.grid(79,29,[&](float u,float v){
            float a=(u-.33f)*2*PI;
            float t=1.f+.018f*v;
            V p=cloth(t,a,-4.18f*v);
            float roll=ga((v-.31f)/.169f);
            V c=V(2,5,9)+V(12,11,10)*(roll*smooth(1.91f,.32f,a));
            return Node{p,c};
        });
        // Earbud control loop and a small metal adjustment bead in warm reflected light.
        stroke(anchor(797,426,1139),anchor(795,434,1135),anchor(796,442,1134),anchor(799,445,1136),.55f,{84,62,42});
        bulb(804,438,1098,4.1,3.1,2.2,{79,46,22});
        bulb(804,439,1094,2.7,2.4,1.7,{31,14,3});
        bulb(803,437,1084,2.2,.88,.71,{244,190,120});
        bulb(808,445,1098,2.2,2.9,1.28,{125,95,70});
        stroke(anchor(805,439,1090),anchor(815,487,1090),anchor(822,493,1100),anchor(795,521,1100),.71,{129,117,103},32);
        stroke(anchor(795,521,1100),anchor(769,581,1016),anchor(757,610,989),anchor(714,581,1012),.61,{64,54,42},32);
    }
};
struct Hands:HandModel{
    size_t left{},right{};
#include "phone.hpp"
    Hands(){
        handset();
        left=m.vertices.size();
        {
            SkinSculpt hand({445,473,-54},{224,135,114},1040,.86f);
            hand.volume({{492,566,13,22},{491,545,8,20},{514,551,8,33},{536,552,12,30}},.84f,{46,26,17},12,0,false);
            hand.volume({{486,544,16,14},{485,523,7,15.3f},{493,512,3,14.6f},{509,511,1,12.5f},{526,512,1,12.7f},{536,512,4,13.6f},{543,515,10,12.5f},{547,515,22,9.4f},{549,514,29,7.1f}},.93f,{74,45,31},3.4f,.55f);
            // A thumb in opposition. The upper phalanx rides over the
            // metacarpal pad and rests on the bevel of the glass.
            hand.volume({{482,538,6,13},{490,514,4,13.4f},{499,509,1,11.7f},{509,509,2,9.1f}},.84f,{71,42,27},8.4f,0,false);
            hand.volume({{488,535,-6,14},{512,538,-12,14.6f},{545,539,-10,11.8f},{569,536,0,9.3f},{591,528,6,7.4f},{606,519,9,6.15f},{620,512,11,4.5f}},.96f,{37,22,16},8.7f,.3f);
            hand.volume({{488,558,-2,14.6f},{517,558,-7,14},{548,559,-11,12},{568,555,-7,10.8f},{596,546,-10,8.7f},{612,538,-9,8.1f},{630,524,-3,6.4f},{642,517,-2,5.4f}},.97f,{41,23,17},11.1f,.63f);
            hand.volume({{501,572,17,13},{521,574,11,12},{544,571,6,10},{566,563,8,7.4f},{576,555,6,5.1f}},.88f,{33,18,11},6.2f,.26f);
            hand.extract(m,{-.25f,-.84f,-.49f});
            for(size_t id=left;id<m.vertices.size();++id){
                auto& v=m.vertices[id]; V p=v.p;
                float x=640+p.x*F/p.z,y=360+p.y*F/p.z;
                float palm=ga((x-506)/43,(y-553)/25);
                float ridge=ga((y-540-.036f*(x-492))/5.81f,(x-501)/27.f);
                float contact=ga((y-522.1f-.106f*(x-511)-.0017f*sq(x-511))/1.91f,(x-528)/20.1f);
                v.c=mix(v.c,V(34,20,12.1),palm*.61f);
                float tendon=ga((x-515)/31,(y-523-.081f*(x-511))/2.47f);
                float socket=ga((x-542)/25,(y-524-.139f*(x-537))/3.2f);
                float cuticle=ga((x-530+.24f*(y-510))/2.3f,(y-511)/6.4f);
                v.c*=1-.11f*tendon-.18f*socket-.101f*cuticle;
                v.c+=V(11,8,6)*ga((x-501)/26,(y-531)/7);
                v.c+=V(5.4f,3.8f,1.1f)*ga((x-513)/31,(y-526)/10);
                v.c+=V(8,5,4)*ga((x-530)/24,(y-517)/7);
                v.c+=V(8,5,4)*ga((x-567)/23,(y-532)/9);
                v.c+=V(7,4,2)*ga((x-552)/19,(y-542)/5);
                v.c*=1-.52f*contact;
                v.c+=V(4.9f,2.3f,1.2f)*ridge;
                v.c*=1-.25f*ga((x-511)/46,(y-573)/8.2f);
                v.c*=1-.22f*ga((x-575)/22,(y-542+.29f*(x-575))/2.17f);
                v.c*=1-.41f*ga((x-594)/42,(y-526+.35f*(x-594))/6.67f);
                float fold=ga((x-531-.27f*(y-513))/2.3f,(y-514)/9.8f);
                float nail=ga((x-542)/7.1f,(y-513)/6.6f);
                float web=ga((x-548)/20,(y-524-.059f*(x-532))/2.1f);
                v.c*=1-.22f*fold-.51f*web-.27f*ga((x-593)/32,(y-525)/14);
                v.c+=V(7,1.6f,3.4f)*nail;
                v.c+=V(5.1f,1.7f,4)*ga((x-639)/8,(y-516)/7);
            }
            hand.nail(m,{541.66f,512.7f,0},8.15f,10.39f,.28f,{63,34,27},.38f);
            hand.nail(m,{637.78f,518.8f,0},5.94f,4.05f,-.47f,{28,15,16},.27f);
        }
        right=m.vertices.size();
        {
            SkinSculpt hand({591,500,-52},{189,140,113},1040,.83f);
            hand.volume({{735,583,16,23},{727,567,10,27},{709,571,14,27},{695,558,14,21}},.93f,{44,31,21},9,0,false);
            hand.volume({{738,577,11,16},{730,558,2,14.3f},{720,550,-4,13},{703,544,-6,12},{681,542,2,10},{659,537,4,7.3f},{643,533,10,5.7f}},.94f,{41,28,25},6,.61f);
            hand.volume({{731,576,-7,12.5f},{711,572,-11,10.3f},{682,565,-12,10.3f},{668,560,-6,9.7f},{646,545,-4,7.7f},{627,539,1,6.55f}},.96f,{37,21,19},4.3f,.26f);
            hand.volume({{721,589,-3,10.4f},{705,583,-8,10.6f},{680,580,-8,8.8f},{658,570,-4,8.2f},{645,557,-3,6.6f},{633,551,1,5.2f}},.96f,{40,24,21},3.3f,.47f);
            hand.volume({{714,600,-1,9},{699,597,0,7.7f},{682,595,-1,7.2f},{666,590,2,6.6f},{652,579,1,6},{644,568,3,4.4f}},.94f,{34,18,16},3.3f,.43f);
            hand.volume({{711,603,19,7},{695,602,12,7},{674,596,9,5},{654,582,4,4.2f}},.92f,{34,19,14},3.2f,.3f);
            hand.extract(m,{.33f,-.69f,-.60f});
            for(size_t id=right;id<m.vertices.size();++id){
                auto& v=m.vertices[id]; V p=v.p;
                float x=640+p.x*F/p.z,y=360+p.y*F/p.z;
                float contact=ga((x-678)/26,(y-545)/7.1f);
                float web=ga((x-715)/24,(y-561-.14f*(x-711))/3.4f);
                float crease=ga((x-668-.26f*(y-561))/2.1f,(y-561)/9.f);
                v.c*=1-.61f*contact-.48f*web-.46f*crease;
                v.c*=1-.38f*ga((x-699)/22,(y-551.8f-.19f*(x-702))/1.88f);
                v.c*=1-.43f*ga((x-710)/17,(y-570.2f-.16f*(x-711))/2.23f);
                v.c*=1-.38f*ga((x-701)/23,(y-588.1f-.17f*(x-699))/1.77f);
                v.c+=V(8,3.2f,4.1f)*ga((x-702)/21,(y-543)/7.1f);
                v.c+=V(11,9,8)*ga((x-740)/16,(y-580)/17);
                v.c*=1-.47f*ga((x-718)/23,(y-602)/11);
                v.c*=1-.22f*ga((x-681)/36,(y-567)/12);
                v.c+=V(2,3,6)*ga((x-656)/15,(y-540)/10);
                v.c+=V(9,4.6f,4.1f)*ga((x-711)/26,(y-579-.1f*(x-695))/3.46f);
                v.c+=V(8,4.2f,3.3f)*ga((x-706)/24,(y-592-.19f*(x-696))/3.83f);
            }
            hand.nail(m,{648.81f,534.f,0},5.01f,4.01f,3.33f,{32,20,19},.24f);
            hand.nail(m,{635.52f,543.21f,0},4.39f,3.4f,3.75f,{25,13,12},.22f);
        }
        // Curved glass rim and lower thumb reflected through the phone.
        m.grid(45,7,[&](float u,float v){
            float x=634+93*u;
            float y=516+13*sq(u)+1.73f*u+18*v*(.22f+.67f*sinf(u*PI));
            float z=1034+11*u+10*v;
            V tint=mix(V(10,15,20),V(22,24,30),u);
            tint*=.87f+.05f*sinf(u*55.f)+.12f*ga((v-.16f)/.15f);
            return Node{anchor(x,y,z),tint};
        });
        stroke(anchor(705,527,1009),anchor(729,504,1012),anchor(739,543,1005),anchor(752,560,996),.54,{76,78,73},18);
        stroke(anchor(707,526,1009),anchor(722,509,1012),anchor(742,548,1005),anchor(751,558,996),.45,{61,67,67},18);
    }
};
