#pragma once
#include "motion.h"

// The gaze holds out to camera right. Halfway through the performance the
// head lifts, turns very slightly away, then looks nearer the camera again.
// Independent of the shoulder winding, the nod settles just after impact.
struct Look {
    Basis b;
    float yaw,turn,blink,effort,breath,breathing,mouth,extension;
    explicit Look(const Performance& p){
        // Rotation about the neck, chin lift, side drift, ear height.
        static constexpr Key<4> regard[]={
            {0,{8,1,3,34}},{5,{4,-3,1,36}},{16,{-4,-1,0,37}},
            {28,{0,-2,0,36}},{46,{-4,3,0,37}},{72,{-2,3,0,36}},
            {108,{5,4,0,37}},{129,{6,6,0,37}},{149,{0,5,0,36}},
            {165,{4,4,0,36}},{181,{0,3,-1,37}},{208,{8,5,0,36}},
            {240,{9,7,0,38}},{263,{6,4,0,37}},{282,{4,4,0,37}},
            {291,{15,8,2,33}},{305,{19,6,1,33}},{312,{17,5,6,33}},
            {319,{14,3,10,33}},{327,{17,4,7,32}},{340,{17,5,4,31}},
            {350,{13,8,1,32}},{367,{14,4,1,32}},{381,{14,5,1,32}},
            {392,{11,7,0,31}},{408,{14,5,0,32}},{420,{12,9,0,32}},
            {432,{9,7,0,33}},{445,{13,9,0,33}},{455,{6,7,0,36}},
            {470,{0,1,0,37}},{486,{1,2,0,37}},{500,{6,4,0,36}},
            {511,{17,6,1,31}},{522,{14,6,0,31}},{539,{10,4,0,32}},
            {544,{5,4,-1,35}},{550,{-3,3,-8,39}},{555,{-5,4,-7,39}},
            {562,{-5,4,-2,39}},{572,{-3,1,0,38}},{580,{-2,5,0,39}},
            {590,{2,6,0,37}},{598,{10,8,0,32}}};
        auto pose=at(regard,p.time);
        effort=.55f+.32f*wave(p.time*.011f)+.13f*wave(p.time*.032f);
        breath=wave(p.time*.018f+.18f)+.25f*wave(.5f*(p.stride+p.step));
        breathing=.5f+.5f*wave(.0179f*p.time-.11f+.018f*wave(p.time*.009f));
        mouth=.18f+.8f*breathing+.23f*wave(p.step-.06f)+.14f*effort;
        float follow=wave(p.step-.24f);
        float oblique=smooth(8.f,15.f,pose[0]);
        yaw=rad(pose[0]-2.78f*oblique+.98f*p.arm+.69f*wave(p.time*.093f));
        // The jaw lifts forward of the base of the neck on
        // the first acceleration, then settles over the sternum.
        extension=.69f*smooth(78,13,p.time)-.36f+.068f*wave(p.step-.28f);
        extension+=.4f*smooth(276,303,p.time);
        yaw-=rad(6.64f*extension+.26f);
        float recoil=.34f*wave((p.stride+p.step)*.5f+.102f);
        turn=rad(1.15f*pose[1]+.91f*follow+.48f*breath+1.38f+recoil);
        b=Basis{{pose[2]+.44f*follow-.58f*oblique+4.62f*extension+.43f,-pose[3]-.51f*breath+.27f,0}}.sub({},yaw,turn);
        blink=0;
        for(int at:{42,145,211,287,352,461,568})
            blink=max(blink,gauss((p.time-at)*.86f));
    }
    V operator()(float x,float y,float z=0)const{return b(x,36-y,z);}
};

// Latitude, occiput, glabella or maxilla profile, half width.
static constexpr Key<3> skull[]={
    {-26,{-12,-11,.3f}},{-24,{-23,5,15}},{-19,{-35,16,25}},
    {-13,{-41,24,30}},{-4,{-47,30,36}},{7,{-49,32,38}},
    {16,{-50,34,39}},{22,{-49,35,39}},{25,{-49,33,39}},
    {30,{-48,32,38}},{34,{-46,31,37}},{40,{-43,31,37}},
    {44,{-43,32,36.5f}},{49,{-41,32,36}},{54,{-40,32,34}},
    {58,{-40,34,33}},{61,{-40,33,32}},{64,{-40,31,30}},
    {69,{-40,32.3f,29}},{73,{-40.5f,31,27.7f}},{77,{-41,26,25}},
    {79,{-41,18,24}},{81,{-41,10.6f,23.5f}},{84,{-41,5.6f,23.5f}},
    {91,{-41,3,23}},{100,{-42,-1,21}},{109,{-43,-15,19}},{117,{-44,-18,18}}};

inline float fadeLine(float a){
    float co=cosf(a);
    return 3.8f-7.9f*smooth(.48f,.59f,co)+14.9f*smooth(-.21f,-.92f,co)
           -.63f*gauss((co+.28f)/.22f)+.23f*sinf(15*a)+.19f*sinf(23*a);
}

static Surface cranialSurface(const Look& h,float u,float v){
    // Bony landmarks, cheek pads, temporal hollows, jaw hinge, nasolabial
    // plane and beard all turn with the skull. No decal sits on this mesh.
        float a=u*2*pi,co=cosf(a),si=sinf(a),lat=-26+143*v;
        auto k=at(skull,lat);
        float mid=mix(.5f*(k[0]+k[1]),-12.5f,smooth(43,72,lat));
        float x=mid+co*(co>0?k[1]-mid:mid-k[0]);
        float chin=smooth(51,74,lat)*smooth(89,78,lat)*sat(co);
        float z=k[2];
        float cheek=gauss((lat-43)/8.f)*gauss((co-.57f)/.31f);
        float temple=gauss((lat-19)/10.f)*gauss((co-.31f)/.26f);
        float brow=gauss((lat-23)/3.5f)*gauss((co-.78f)/.22f);
        float socket=gauss((lat-32)/5.9f)*gauss((co-.83f)/.21f);
        float jaw=gauss((lat-60)/7.3f)*gauss((co-.20f)/.42f);
        float jowl=gauss((lat-57)/6.3f)*gauss((co-.60f)/.27f);
        float lip=gauss((lat-61)/2.1f)*powf(sat(co),10);
        float fold=gauss((co-.94f+.007f*(lat-48))/.039f)*gauss((lat-54)/7.7f);
        float angle=gauss((co-.61f)/.12f)*gauss((lat-64)/9.f);
        x+=1.65f*cheek+1.47f*brow-1.21f*socket+1.7f*lip-.42f*fold;
        z+=2.3f*cheek-1.3f*temple+2.5f*brow-2.43f*socket+.92f*jaw-1.3f*jowl-1.1f*angle;
        V tissue={x,lat,z*si};
        float pore=fiber(tissue*.72f);
        float root=fiber(tissue*.33f);
        float grain=fiber(tissue*.18f);
        float chatter=.67f*pore+.41f*grain+.24f*root;
        float stubble=smooth(48,65,lat-3*co+1.7f*root)*smooth(-.10f,.63f,co);
        z+=.41f*chatter*(.55f+.58f*stubble);
        float hairline=smooth(fadeLine(a)+14.63f,fadeLine(a)-7.5f,lat+.56f*grain+.37f*pore);
        float crop=smooth(-.27f,-.89f,co)*gauss((lat-23)/19);
        hairline=max(hairline,.54f*crop);
        float sideburn=gauss((co-.10f)/.073f)*smooth(31,12,lat);
        float band=gauss((lat-8)/11)*smooth(-.65f,.24f,co);
        float marbling=gauss((co-.2f)/.31f)*gauss((lat-18)/17);
        float cavity=gauss((co-.975f)/.076f)*gauss((lat-36)/11);
        float tone=171+11*cheek+5*temple-5*jaw-12*jowl;
        tone-=25*socket+18*brow+93*cavity+21*fold+18*angle+24*lip;
        float socketRim=gauss((co-.88f)/.12f)*gauss((lat-40.7f)/3.54f);
        tone+=9*socketRim;
        z+=.48f*socketRim;
        tone-=35*gauss((lat-53)/2.65f)*powf(sat(co),9);
        tone-=6*gauss((co-.03f)/.24f)*gauss((lat-38)/10);
        tone-=15*band+14*marbling;
        tone+=5.8f*chatter+4*grain+3*root;
        tone+=6*temple+5*cheek;
        float nasalPlane=gauss((x-21)/8.23f)*gauss((lat-23)/12.2f);
        tone+=43*nasalPlane;
        tone-=7*gauss((x-12)/5)*gauss((lat-40)/8);
        tone-=20*stubble*sat(.5f+1.8f*pore);
        // Cheekbone, nasolabial groove and the corner of the jaw cast
        // narrow, asymmetric relief under the broad softbox.
        float hollow=gauss((x-16.8f)/5.3f)*gauss((lat-51)/6.7f);
        float masseter=gauss((x-8.4f)/6.2f)*gauss((lat-58)/9.2f);
        float mandible=gauss((lat-60.1f-.38f*x)/2.83f)*gauss((x-12)/12);
        float pad=gauss((x-22)/9.2f)*gauss((lat-66)/3.7f);
        z+=-1.97f*hollow+1.67f*masseter+1.32f*mandible+1.6f*pad;
        tone+=-18*hollow+9*masseter-30*mandible+20*pad;
        tone-=17*gauss((lat-69)/5.5f)*gauss((x-4)/8);
        tone+=9*gauss((lat-39)/7)*gauss((x-6)/10);
        tone+=22*gauss((lat-57)/7)*gauss((x-18)/13);
        tone-=11*gauss((lat-53)/7)*gauss((x-26)/11);
        tone-=11*gauss((x-24)/7)*gauss((lat-57)/5);
        tone+=2*gauss((x-9)/7)*gauss((lat-41)/12);
        tone*=1-.074f*stubble-.15f*sideburn;
        tone-=9*gauss((lat-61.8f-.27f*x)/3.2f)*gauss((x-16)/12);
        tone-=24*smooth(63,78,lat)*smooth(-5,6,x)*smooth(86,79,lat);
        tone+=12*smooth(-7,-31,x)*gauss((lat-54)/27);
        tone+=9*gauss((x+17)/15)*gauss((lat-49)/13);
        tone*=1-.22f*smooth(0,.28f,h.yaw)*smooth(.27f,.96f,co);
        tone=mix(tone,18.7f+5*grain+6*root+7*pore,hairline);
        // Continuous nape, jaw hinge and sternocleidomastoid. The ridge
        // attaches behind the ear and rolls away from the raised chin.
        float throat=smooth(37,68,lat);
        float u0=(lat-46)/50;
        float tendon=gauss((co-.36f*u0)/.20f);
        float muscle=gauss((co-.38f*u0+.11f)/.29f);
        z+=throat*(1.92f*tendon+.35f*muscle+1.2f*h.breath*sat(co));
        tone+=throat*(3.4f+8*tendon+4.2f*muscle)*smooth(.52f,0,co);
        tone+=8*gauss((lat-65)/9)*gauss((x-14)/13);
        tone-=15*gauss((lat-86+14*co)/2.1f)*smooth(.23f,.78f,co);
        tone-=throat*9*gauss((co-.41f*u0-.28f)/.14f);
        float stem=gauss((x+5-.13f*(lat-52))/5.4f)*smooth(30,54,lat);
        tone+=1*stem;
        tone-=19*smooth(-4,3,x)*smooth(12,1,x)*smooth(45,66,lat);
        float sterno=gauss((x+9-.12f*(lat-57))/7.5f)*smooth(43,61,lat);
        float ridge=gauss((lat-61.1f-.41f*x)/2.3f)*gauss((x-7)/13);
        z+=2.7f*sterno+1.8f*ridge;
        tone+=11*ridge;
        float junction=gauss((lat-66.9f-.39f*x)/2.44f)*gauss((x-8)/12);
        z-=2.4f*junction;
        tone-=17*junction;
        float shadow=gauss((x+.32f*(lat-71))/3.2f)*gauss((lat-68)/13.3f);
        tone-=21*shadow;
        z-=1.46f*shadow;
        tone+=1*sterno;
        tone-=18*gauss((lat-82)/4)*gauss((x-11)/12);
        z+=1.2f*stem;
        tone*=1-.37f*smooth(77,86,lat)*smooth(.1f,.73f,co);
        float drop=(-.46f+.58f*h.breath+1.71f*h.mouth)*chin;
        tone-=11*gauss((lat-58.3f)/12)*gauss((x-8.3f)/9.7f);
        tone+=20*gauss((x-13)/15)*gauss((lat-56)/15);
        tone+=10*gauss((x-21)/11)*gauss((lat-71)/8);
        tone-=20*gauss((lat-69.8f-.29f*x)/2.f)*gauss((x-17)/14);
        x-=.91f*h.mouth*chin;
        float smile=gauss((lat-61.5f)/4.1f)*smooth(.77f,1,co);
        x-=.5f*h.effort*smile;
        z+=.85f*smile*h.mouth;
        float w=smooth(43+29*sat(co),97+9*sat(co),lat);
        float back=smooth(.04f,-.95f,co);
        x+=back*(1.9f+1.48f*smooth(41,62,lat));
        x+=.63f*back*smooth(54,80,lat);
        float neckSlope=gauss((lat-78)/23);
        x-=back*(.82f+5.1f*h.extension)*neckSlope;
        x+=back*(.89f-1.91f*h.extension)*gauss((lat-34)/16);
        x-=.61f*chin;
        tone+=5*gauss((lat-75)/13)*gauss((x+25)/11);
        tone+=22*gauss((lat-67.2f)/12)*gauss((x-9.6f)/13);
        tone+=13*gauss((lat-56.7f)/8.1f)*gauss((x-7.3f)/12);
        tone-=31*gauss((lat-61.3f)/8.6f)*gauss((x-21.1f)/5.2f);
        tone-=8*gauss((lat-51)/7)*gauss((x+9)/7);
        float swallow=.7f*h.breath*gauss((lat-83)/6)*smooth(.6f,1,co);
        x+=swallow;
        // The ramus recedes into the nape. A narrow tendon emerges
        // from the mastoid instead of a bright wedge behind the jaw.
        float collar=smooth(37,64,lat)*smooth(13,-6,x);
        tone-=collar*(3.1f+13*gauss((x+1)/14));
        tone-=6*gauss((x+24)/17)*gauss((lat-32)/13);
        tone+=7*gauss((x+8)/11)*gauss((lat-42)/9);
        tone-=13*gauss((x-19)/16)*gauss((lat-72)/6);
        float notch=gauss((x+3.12f-.093f*(lat-42))/2.9f)*gauss((lat-31)/10.6f);
        tone+=18*notch;
        float sheen=gauss((x+16.1f)/6.73f)*gauss((lat-23)/8.3f);
        tone+=9*sheen-11*gauss((x-12)/3.3f)*gauss((lat-37)/12);
        float eye=gauss((x-26.4f)/3.96f)*gauss((lat-35)/9.4f);
        tone-=12*eye;
        float hinge=gauss((x+1)/8.1f)*gauss((lat-58)/16);
        tone+=15*hinge+19*gauss((x+4.3f)/8)*gauss((lat-78)/11);
        tone+=14*gauss((x+3.7f)/5.2f)*gauss((lat-67)/18);
        tone-=11*gauss((x-1.3f)/2.21f)*gauss((lat-72)/14.5f);
        tone+=1*gauss((x+19)/14)*gauss((lat-69)/16);
        tone-=15*gauss((x-2.1f)/3.7f)*gauss((lat-61.3f)/8.2f);
        tone-=22*gauss((x-9.f)/9.2f)*gauss((lat-65.6f-.27f*x)/2.1f);
        tone+=20*gauss((x-15.f)/8.2f)*gauss((lat-59.6f)/5.7f);
        tone-=25*gauss((x-2.3f)/6.6f)*gauss((lat-48.7f)/6.1f);
        z-=.9f*eye;
        z+=.71f*collar*gauss((x+15)/9);
        V loc=mix(h(x,lat+drop,z*si),V{x,-lat,z*si},w);
        return{loc,h.b.vec({co,0,si}),tone};
}

static void skin(Scene& s,const Look& h){
    s.grid(148,158,PORTRAIT,[&](float u,float v){return cranialSurface(h,u,v);});
}

static void features(Scene& s,const Look& h){
    // Bridge and alar cartilages. The bridge falls out of the light during
    // the turn, briefly leaving just a sliver on the ball of the nose.
    static constexpr Key<3> bridge[]={
        {21,{28.1f,34.2f,2}},{25,{27,35,4}},{31,{26.6f,37.9f,4.47f}},
        {36,{27,40.2f,5.04f}},{41,{28.5f,42.9f,5.37f}},{44,{29.2f,44.51f,5.96f}},
        {46,{29.2f,45.25f,6.29f}},{48,{29,45.3f,6.54f}},
        {50,{28.2f,44.61f,5.29f}},{52,{29.1f,36.25f,3.37f}},{54,{29,33,1.1f}}};
    float bright=202-134*smooth(.17f,.313f,h.yaw);
    s.grid(48,37,PORTRAIT,[&](float u,float v)->Surface{
        float co=cosf(2*pi*u),si=sinf(2*pi*u),y=21+33*v;
        auto r=at(bridge,y);
        float alar=gauss((y-46)/3.9f)*gauss((co-.1f)/.46f);
        float bridge=smooth(27,38,y)*smooth(49,42,y);
        float groove=gauss((y-43.7f)/4.67f)*gauss((co-.5f)/.16f);
        float recess=gauss((y-48.5f)/2.65f)*gauss((co-.3f)/.43f);
        float x=mix(r[0],r[1],.5f+.5f*co);
        float z=r[2]+.9f*alar-.81f*groove-1.71f*recess;
        x+=.9f*smooth(27,38,y)*smooth(46,38,y);
        x-=.77f*gauss((y-46.1f)/3.2f);
        float tone=bright*(.18f+.82f*smooth(28,36,y))*(1-.82f*smooth(47,51,y));
        float sill=smooth(36,46,y);
        tone*=.24f+.83f*smooth(-.22f-.6f*sill,.36f-.31f*sill,co);
        tone+=8*bridge-16*groove-31*recess;
        return{h(x,y-1.48f*smooth(26,42,y),z*si),h.b.vec({co,0,si}),tone};
    });
    // Cupid's bow and the fleshy lower lip are separate curved volumes.
    for(int lip:{-1,1}){
        s.grid(18,26,PORTRAIT,[&](float u,float v)->Surface{
            float co=cosf(2*pi*u),si=sinf(2*pi*u),w=2*v-1;
            float j=sqrtf(sat(1-w*w))+.03f;
            float x=34.66f-6.13f*w*w+1.66f*co*j;
            float y=59.2f+1.62f*w*w+lip*(1.78f*j+.89f*h.mouth+.22f*h.effort);
            y+=1.64f*si*j+.64f*h.mouth;
            return {h(x,y,w*16),h.b.vec({co,-si,0}),lip==1?137.f:127.f};
        });
    }
    for(float side:{1.f,-1.f}){
        s.oval(h.b.sub({34.4f,-9.67f,side*6.3f}),{4.08f,4.06f+.31f*h.effort,3.67f},bright*.74f,PORTRAIT);
        s.oval(h.b.sub({38,-13,side*6.6f}),{2.47f,1.5f,2.6f},32,PORTRAIT);
        // The helix is attached to an asymmetric bowl. The tragus
        // crosses the ear canal. The lower lobe turns into the jaw.
        Basis ear=h.b.sub({-11.85f,1.47f,side*37.05f},0,rad(6.1f));
        s.grid(60,36,PORTRAIT,[&](float u,float v)->Surface{
            float a=2*pi*u,sn=sinf(a),cs=cosf(a),r=.006f+1.14f*v;
            float x=7.49f*cs*r*(1-.23f*smooth(-.3f,-.84f,sn));
            x+=2.64f*r*sn+.83f*r*sinf(2*a+.2f);
            float y=15.1f*sn*r+.45f*r*cosf(3*a);
            float helix=gauss((r-.804f-.036f*sinf(3*a))/.105f)*smooth(-.94f,-.47f,sn);
            float scapha=gauss((r-.675f)/.071f)*smooth(-.73f,-.18f,sn);
            float ridge=gauss((r-.52f+.08f*cs)/.105f)*smooth(-.7f,-.02f,sn);
            float canal=gauss((x-.89f)/1.61f)*gauss((y+.6f)/2.66f);
            float cava=gauss((x+.35f)/3.2f)*gauss((y-.92f)/4.8f);
            float notch=gauss((x-2.1f)/2.35f)*gauss((y+5.2f)/1.56f);
            float lobe=gauss((y+9.4f)/3.74f)*gauss((x-.6f)/4.9f);
            float raised=gauss((y-1.1f-.83f*x)/1.3f)*gauss((x-1.8f)/3.2f);
            float z=2.41f+.71f*helix+.68f*ridge+.61f*raised+.78f*lobe;
            z-=.47f*scapha+.62f*cava+.28f*canal+.72f*notch;
            z-=2.9f*smooth(.72f,1.19f,r);
            float tone=191-9*helix+11*ridge+13*raised-22*lobe;
            tone-=55*gauss((x+1.9f)/1.75f)*gauss((y-2.4f)/4.39f);
            tone+=24*gauss((x-2.25f)/2.4f)*gauss((y-6.1f)/2.91f);
            tone-=58*scapha+6*cava+139*canal+52*notch;
            tone+=16*gauss((x+2.6f)/2.87f)*gauss((y+6.5f)/3.24f);
            tone-=49*gauss((x-1.2f)/1.36f)*gauss((y-1.7f)/3.25f);
            tone+=13*gauss((x-.4f)/2.7f)*gauss((y+6.7f)/1.9f);
            tone+=3*gauss((x+.41f)/2.2f)*gauss((y+8.14f)/1.7f);
            tone+=36*gauss((x-3.51f)/1.55f)*gauss((y+1.81f)/3.2f);
            tone+=4*gauss((x+3)/3.2f)*gauss((y+3.2f)/8);
            tone-=53*gauss((x-.58f)/4.1f)*gauss((y-6.5f-.44f*x)/1.6f);
            tone-=54*gauss((x-2.68f)/2.28f)*gauss((y+10.7f)/1.51f);
            tone+=5.8f*fiber({.48f*x,.53f*y,side+3});
            return {ear(x,y,z*side),ear.vec({.22f*cs,.24f*sn,side}),tone};
        });
        s.oval(ear.sub({3.13f,-1.57f,2.32f*side}),{1.31f,2.81f,1.37f},179,PORTRAIT);
        s.line(ear(-3.61f,5.2f,side*2.44f),ear(.6f,1.32f,side*3.05f),.62f,.79f,181,PORTRAIT,7);
        s.line(ear(.5f,5.7f,side*2.59f),ear(-1,3.47f,side*3.f),1.12f,.96f,172,PORTRAIT,7);
        // The eyes are recessed and shaded by a full supraorbital ridge.
        float blink=h.blink;
        Basis e=h.b.sub({25.1f,4.f,17.2f*side},-side*.52f);
        s.oval(e,{4.4f,2.45f-2.27f*blink,6.2f},91,PORTRAIT);
        s.oval(e.sub({3.5f,.3f,-1.4f*side}),{2,2.2f-2*blink,2.2f},31,PORTRAIT);
        for(int j=0;j<8;j++){
            float a=-6+1.5f*j,b=a+1.5f;
            V x=e(3.5f,(2.1f-4*blink)*(1-sq(a/6.2f)),a);
            V y=e(3.5f,(2.1f-4*blink)*(1-sq(b/6.2f)),b);
            s.line(x,y,.75f,.74f,34,PORTRAIT,6);
        }
        // The moving lids wrap over the eyeball and close underneath
        // a narrow strip of short hairs along the brow ridge.
        for(float top:{1.f,-1.f}){
            s.grid(20,8,PORTRAIT,[&](float u,float v)->Surface{
                float z=(2*u-1)*6.65f;
                float width=sqrtf(sat(1-sq(z/6.75f)));
                float height=top>0?2.04f-3.71f*blink:-1.67f;
                float y=(height+top*v*3.45f)*width;
                float x=4.23f*width-.98f*v-1.79f*v*v;
                float tone=top>0?104+13*v:126-14*v;
                tone-=46*gauss(v/.15f);
                return{e(x,y,z),e.vec({1,.42f*top,0}),tone};
            },false);
        }
        for(int j=0;j<81;++j){
            float a=rand01(1763*j+4);
            float z=(a-.5f)*21;
            float lift=8.12f-.037f*z*z+.75f*rand01(527*j+11)+.47f*h.effort;
            float depth=3.94f-.046f*z*z+rand01(1476*j+23);
            V root=e(depth,lift,z);
            V tip=e(depth+.74f,lift+1.74f,side*2.79f+z);
            s.line(root,tip,.27f,.12f,22+21*rand01(j*2),HAIR,3);
        }
        // Upper and lower lip. The jaw parts slightly on exhalation.
        for(int j=0;j<9;j++){
            float a=j/9.f,b=(j+1)/9.f;
            auto line=[&](float d){return h(35.8f-6*d*d,59.22f+.64f*h.mouth+1.4f*d*d,side*d*16);};
            s.line(line(a),line(b),.58f+.51f*h.mouth,.68f+.34f*h.mouth,32,PORTRAIT,8);
        }
    }
}

static void hair(Scene& s,const Look& h,float t){
    // Short curls, close fade and clipped beard with coarser strands along
    // the silhouette. Roots stay fixed on the moving surface.
    for(unsigned i=0;i<3260;++i){
        bool beard=i>=2500;
        float u=rand01(i*47+5);
        float a=2*pi*(beard?.34f*(u-.5f):u);
        float co=cosf(a),si=sinf(a);
        float lim=fadeLine(a)-5+.68f*wave(u*13)+.5f*wave(u*22);
        float y=beard?mix(47.f,74.f,rand01(i+102)):mix(-25.f,lim+9,rand01(i+876));
        V o=cranialSurface(h,a/(2*pi),(y+26)/143).p;
        float wobble=.28f*wave(.067f*t+u*6)+.12f*wave(.16f*t+.59f*y);
        float len=beard?.95f+rand01(i+716)*1.2f:
            (1.7f+4.5f*rand01(i+839))*smooth(lim+7,lim-14,y);
        V tip=o+h.b.vec({co*.67f+.31f+wobble,beard?-.84f:.79f,si*.76f})*len;
        float tone=beard?72+68*rand01(i+920):18+13*rand01(i+920);
        // Keep short fade hairs below the exposed temple.
        float size=beard?.21f:.28f;
        s.line(o,tip,size,.12f,tone,beard?PORTRAIT:HAIR,3);
    }
}

static void portrait(Scene& s,const Performance& p){
    Look h(p);
    skin(s,h);
    features(s,h);
    hair(s,h,p.time);
}
