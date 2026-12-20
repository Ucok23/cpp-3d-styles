#pragma once
#include "base.hpp"
// Shot blocking. Frame time drives both cameras and the physical obstruction.
// The wall accelerates across the field and recedes on the far side of the glass.
struct Shot{
    // Overscan the pinhole to retain the detail of distant open railings
    // before applying radial lens distortion and resampling at native size.
    static constexpr float samplesPerPixel=1.5f;
    float f,top,bottom,tilt,tiltB,left,right,lean,skyRoll,horizon,eyeX,eyeY,skyX,panX,field;
    float lampX,lampY,portraitX,portraitY,shutterL,shutterR,wallEdge;
    float wire1,wire2,wire3,travel;
    Shot(float t):f(t){
        // Window trim: wide-angle distortion, car roll, and the photographer drawing back.
        top=through(t,{{0,44},{7,35},{16,27},{22,30},{33,42},{48,43},{55,46},{62,39},{72,29},{84,10},{95,-6},{110,-20},{124,-21},{130,-8},{138,7},{148,29},{160,36},{166,45},{174,55},{181,52},{193,53},{201,51},{210,55},{218,62},{225,71},{231,70},{235,74},{240,70},{251,70},{255,74}});
        tilt=through(t,{{0,.063},{20,.058},{54,.063},{70,.091},{97,.113},{115,.118},{131,.097},{155,.079},{177,.082},{208,.07},{229,.058},{255,.064}});
        bottom=through(t,{{0,661},{14,677},{19,677},{33,663},{46,656},{55,655},{68,662},{72,663},{84,684},{90,689},{95,680},{103,676},{114,659},{128,664},{136,668},{145,668},{152,671},{164,683},{170,676},{181,665},{194,662},{204,660},{211,654},{225,643},{233,649},{240,653},{249,647},{255,646}});
        tiltB=through(t,{{0,.006},{60,.006},{93,.019},{105,.019},{129,-.003},{160,-.001},{185,-.006},{210,-.013},{236,-.023},{255,-.018}});
        left=through(t,{{0,-75},{16,-92},{43,-64},{60,-68},{93,-172},{115,-166},{134,-174},{150,-96},{168,-34},{188,-20},{208,-23},{218,-12},{225,-3},{235,24},{240,19},{246,26},{250,39},{255,72}});
        right=through(t,{{0,1210},{10,1253},{18,1269},{24,1251},{33,1218},{43,1208},{55,1201},{61,1212},{65,1207},{71,1179},{79,1187},{87,1167},{95,1169},{104,1161},{115,1165},{120,1208},{128,1268},{133,1271},{150,1204},{155,1213},{161,1208},{170,1164},{176,1156},{188,1171},{201,1189},{206,1191},{218,1165},{225,1150},{234,1168},{240,1183},{255,1201}});
        // The lip of the seal stands about 8 design units in front of the trim.
        right+=through(t,{{0,9},{55,9},{71,6},{94,1},{104,-11},{110,-16},{118,-5},{128,9},{150,6},{181,7},{223,9},{242,10},{251,1},{255,5}});
        lean=through(t,{{0,-.018},{50,-.018},{84,-.063},{128,-.059},{165,-.027},{220,.009},{255,.023}});
        // The exterior is more stable than the trim. The speed change is deliberate.
        horizon=through(t,{{0,299},{20,299},{37,301},{54,300},{65,287},{80,272},{95,258},{112,255},{125,262},{139,279},{153,301},{170,314},{183,312},{202,313},{220,326},{242,336},{255,337}});
        skyRoll=through(t,{{0,.020},{35,.017},{70,.036},{101,.059},{123,.055},{159,.04},{179,.031},{217,.016},{255,.006}});
        // Bundle fit to 28 measured roof, vent, window, tower and hedge landmarks.
        // x is travel along track. The small independent azimuth displacement
        // accounts for the passenger panning relative to the overhead wires.
        eyeX=through(t,{{-2,-.61},{0,0},{15,4.71},{30,10},{45,14.97},{60,19.73},{75,24.55},{90,29.16},{105,33.69},{117,37.69},{128,41.46},{142,45.12},{155,47.58},{170,50.64},{185,53.86},{200,57.19},{215,60.70},{230,65.19},{245,70.09},{255,73.33},{257,73.98}});
        panX=through(t,{{0,-8.04},{15,-3.10},{30,-6.66},{45,-7.88},{60,-3.09},{75,-6.71},{90,-11.62},{105,-15.10},{117,-20.62},{128,-27.45},{142,-25.58},{155,-19.94},{170,-17.76},{185,-14.70},{200,-9.12},{215,-2.60},{230,-1.61},{245,-2.74},{255,-3.54}});
        eyeY=through(t,{{0,8.71},{15,8.77},{30,8.78},{45,8.73},{60,8.76},{75,8.84},{90,8.78},{105,8.79},{117,8.91},{128,9.02},{142,8.75},{155,8.71},{170,8.73},{185,8.83},{200,8.99},{215,8.83},{230,8.64},{245,8.75},{255,8.8}});
        skyX=through(t,{{0,0},{18,4},{60,-18},{95,-64},{111,-62},{129,-7},{178,-32},{224,-15},{255,14}});
        field=through(t,{{0,1},{18,1.038},{48,.997},{71,1.015},{98,1.105},{116,1.12},{134,1.086},{163,1.02},{193,1},{220,.969},{255,.958}});
        // Parallax inside. A separate, smaller offset on the far doors keeps their mullions
        // fixed to the car while the much nearer passenger moves with the camera.
        lampX=through(t,{{0,26},{17,29},{43,19},{61,14},{79,-6},{100,-30},{117,-5},{128,0},{135,3},{148,2},{166,16},{200,10},{229,8},{255,34}});
        lampY=through(t,{{0,36},{32,34},{60,30},{86,6},{106,-7},{118,-5},{128,0},{137,11},{154,32},{177,40},{203,45},{224,54},{255,72}});
        portraitX=through(t,{{0,-7},{17,-2},{37,-7},{55,-13},{68,-27},{87,-75},{103,-92},{113,-66},{119,-44},{124,-23},{128,0},{132,11},{137,7},{143,-13},{163,-15},{180,-20},{200,-8},{223,-8},{246,5},{255,12}});
        portraitY=through(t,{{0,55},{45,53},{65,46},{95,0},{115,-6},{123,-6},{128,0},{136,17},{148,38},{185,62},{222,81},{255,86}});
        // Angular span of a concrete and wire fence directly beside the track (nominal y=185).
        shutterL=through(t,{{0,2500},{85,1325},{94,1136},{101,1008},{108,864},{116,678},{120,596},{122,546},{123,510},{125,415},{128,246},{131,52},{133,-61},{140,-500},{255,-3200}});
        shutterR=through(t,{{0,4200},{93,1820},{110,1430},{118,1360},{124,1257},{126,1158},{128,1065},{131,925},{134,780},{137,660},{138,628},{142,548},{147,429},{153,273},{157,162},{161,47},{165,-67},{255,-2800}});
        wallEdge=through(t,{{0,215},{90,208},{94,152},{101,125},{104,109},{109,76},{115,35},{121,-46},{130,-116},{140,-53},{149,64},{154,99},{158,119},{165,159},{255,233}});
        wire1=through(t,{{0,40},{17,31},{39,40},{55,40},{65,27},{81,-2},{97,-23},{108,-28},{124,-14},{137,1},{154,25},{170,42},{185,40},{200,40},{216,55},{227,62},{239,65},{255,69}});
        wire2=through(t,{{0,138},{15,131},{33,130},{55,130},{65,121},{79,102},{92,89},{106,86},{118,94},{124,92},{132,106},{144,129},{153,139},{163,145},{175,156},{185,158},{205,163},{225,172},{240,179},{255,182}});
        wire3=through(t,{{0,223},{27,218},{53,221},{65,208},{81,192},{94,181},{104,178},{123,185},{131,193},{144,209},{170,222},{192,227},{213,234},{231,244},{255,249}});
        // Carriage hunt and individual rail bumps. The passenger and hand-held
        // camera have mass and move against the smaller, faster window vibration.
        float roll=.0181f*ga((t-82)/20)+.0119f*ga((t-189)/32);
        float heavy=.48f*sinf(.316f*t+1.34f)+.27f*sinf(.479f*t+.28f)+.19f*sinf(.916f*t+1.4f);
        float rail=.12f*sinf(1.36f*t+.54f)+.11f*sinf(.656f*t+.99f)+.075f*cosf(2.63f*t);
        float rumble=(.23f+.77f*sq(sinf(t*.051f)))*(.15f*sinf(.51f*t)+.22f*sinf(1.46f*t)+.37f*sinf(.82f*t));
        float lateral=.34f*sinf(.27f*t)+.29f*cosf(.63f*t+2)+.13f*cosf(1.7f*t);
        float stroke=heavy+rail+rumble;
        top+=stroke;bottom+=stroke;left+=lateral;right+=lateral;
        horizon+=stroke+.27f*heavy;panX+=lateral;
        // Solve the lens tilt from the high terrace and the two close eaves.
        // Keep an equivalent pivot near the front roof as the camera rises.
        float tiltChange=through(t,{{0,1},{26,3},{48,4},{64,10},{76,16},{92,18.5},{108,17},{119,12},{128,6},{138,4},{154,7},{174,6},{191,3},{215,0},{255,0}});
        float anchor=through(t,{{0,.021f},{53,.011f},{76,.006f},{92,.068f},{105,.188f},{124,.104f},{141,.084f},{176,.105f},{211,0},{255,0}});
        horizon+=tiltChange;
        skyRoll+=.0132f*ga((t-89)/20)-.002f*ga((t-160)/21);
        eyeY-=anchor;
        // Vertical parallax of the roof aperture and the towers behind it as
        // the camera rises away from the door following the sharp swing.
        eyeY+=through(t,{{0,0},{131,0},{142,-.043f},{154,0},{161,.054f},{170,.085f},{181,.092f},{190,.073f},{199,.027f},{213,0},{255,0}});
        wire1+=stroke;wire2+=stroke;wire3+=stroke;
        skyRoll+=roll*.44f+(.00046f*heavy+.00024f*rail);
        tilt+=.0133f*ga((t-85)/17)+.00073f*heavy;
        lampY+=stroke*.83f;lampX+=lateral*.81f;
        portraitX+=lateral*.81f;portraitY+=stroke*.68f;
        shutterL+=lateral;shutterR+=lateral;
        // The near corner peels away to the left while the return travels
        // along the far side of the crossing. Different depths alter the roll.
        shutterL+=through(t,{{0,0},{93,0},{107,-9},{114,10},{120,8},{125,10},{129,6},{132,4},{137,0},{255,0}});
        shutterR+=through(t,{{0,0},{119,0},{125,-2},{128,2},{133,8},{136,7},{142,-2},{150,-4},{158,0},{255,0}});
        // Travel in one sensor readout. Lines near the bottom see a later
        // slice of each passing roof than the top of the same frame.
        travel=.38f*through(t,{{0,.321f},{25,.345f},{60,.32f},{110,.305f},{126,.338f},{149,.175f},{175,.216f},{209,.23f},{228,.327f},{255,.324f}});
    }
    float edgeShift(bool outgoing,float v)const{
        // Different vanishing angles of the near pier and the distant return.
        if(!outgoing){
            float swing=smooth(92,109,f)*smooth(122,107,f);
            return -.089f*v+.000065f*v*v+swing*(9-.080f*v);
        }
        float swing=smooth(133,143,f)*smooth(160,152,f);
        return -.112f*v-.000047f*v*v-swing*(4+.104f*v);
    }
    float bayRoof(bool outgoing,float inward)const{
        if(!outgoing){
            float crown=wallEdge+33*ga((f-104)/7.7f);
            // An opaque cap covers the corner behind the wire frame.
            // The first support starts one pier-width inside the opening.
            return crown+.041f*inward-99*smooth(83,166,inward);
        }
        // A return to the main structure climbs away from the lower end
        // of the guardrail, which is only briefly visible above the door.
        float reveal=smooth(129,141,f);
        float edge=wallEdge-9.4f*reveal;
        float slope=mix(.083f,-.176f,reveal);
        return edge+slope*inward-reveal*smooth(27,133,inward)*58;
    }
    float yTop(float x)const{float u=x-620;return top+tilt*u+.000092f*u*u;}
    float yBot(float x)const{float u=x-620;return bottom+tiltB*u-.000092f*u*u;}
    float xLeft(float y)const{float u=y-200;return left-.013f*u+.00030f*u*u;}
    float xRight(float y)const{float u=y-200;return right+lean*u-.000318f*u*u;}
    float bearing(float x)const{return horizon+skyRoll*(x-640);}
    V project(V p)const{
        float iz=1/p.z;
        float vy=(eyeY-p.y)*850*iz;
        float row=(vy*field+horizon-445)/720;
        float ux=(p.x-eyeX-travel*row)*850*iz;
        return {(872+ux*field)*samplesPerPixel,(346+vy*field)*samplesPerPixel,iz};
    }
    V filmToLens(float x,float y)const{
        float yy=y-bearing(x);
        float xx=x-640-panX+yy*(.046f+skyRoll*.51f);
        float r=(xx*xx+yy*yy)*(1.f/(640*640));
        return {(872+xx*(1+.112f*r))*samplesPerPixel,(346+yy*(1+.079f*r))*samplesPerPixel,0};
    }
};
#include "atmosphere.hpp"
struct Daylight{
    RGB clouds{1760,620};
    Daylight(){
        for(int j=0;j<clouds.h;++j)for(int i=0;i<clouds.w;++i)
            clouds(i,j)=Atmosphere::sample(float(i-230),float(j-158));
    }
    V at(float x,float y,const Shot&s)const{
        float u=x-s.skyX-640;
        float xx=640+u/s.field+s.f*.046f;
        float yy=299+(y-s.bearing(x))/s.field-.000014f*(x-330)*(x-330);
        return clouds.sample(xx+230,yy+158);
    }
};
// Curved overhead conductors. Their catenaries have almost no horizontal motion in
// the parallel tracking view. Each wire has a dark core and a faint reflected edge.
inline void conductors(RGB& img,const Shot& s){
    // Separate runs of feeder and suspension cable converge as the train
    // clears the bay. The lower group passes a new support by the far house.
    float span=through(s.f,{{0,19.1f},{52,19.3f},{78,20.2f},{103,17.3f},{121,16.8f},{150,19.6f},{171,13.8f},{197,10.4f},{222,8.5f},{255,9.1f}});
    float drop=through(s.f,{{0,30.1f},{45,32.8f},{85,34.5f},{106,33.3f},{121,35.4f},{143,31.7f},{165,26.5f},{189,33.1f},{228,35.3f},{255,48.6f}});
    float join=smooth(57,94,s.f),split=smooth(122,166,s.f);
    for(int x=0;x<W;++x){
        float t=(x-300)*.001f;
        float c=t*t*83.0f+t*(10.8f+1000*(s.skyRoll-.02f)*.93f);
        c+=t*(21.4f*ga((s.f-82)/19)+12.1f*ga((s.f-189)/35)+3.7f);
        float mod=.54f*sinf(s.f*.087f+x*.004f);
        auto line=[&](float yc,float r,float alpha){
            int j0=max(0,int(yc-r-1)),j1=min(H-1,int(yc+r+2));
            for(int j=j0;j<=j1;++j){
                float d=j+.5f-yc,aa=sat(.5f+r-fabsf(d));
                auto& col=img(x,j);
                col=mix(col,V(9,21,30),aa*alpha);
                col+=V(8,9,10)*sat(1-fabsf(d-r-.8f))*alpha;
            }
        };
        float a=s.wire1+c+mod;
        float slope=1.71f*t+.94f*mod;
        line(a,.58f,.95f);line(a+10.3f+slope,.87f,.98f);
        line(a+23.1f-smooth(65,135,s.f)*6,.67f,.72f);
        line(a+29.3f-smooth(50,143,s.f)*7+.32f*slope,.48f,.61f);
        float b=s.wire2+c*.87f-.5f*mod;
        line(b,.68f,.9f);
        line(b+10.6f+2*sinf(s.f*.04f)+.76f*slope,.97f,.98f);
        line(b+21.4f+3*sinf(.021f*s.f)+.37f*slope,.81f,.98f);
        line(b+16.f+2*mod,.46f,.67f*smooth(72,93,s.f));
        float d=s.wire3+c*.64f;
        float glint=.87f+.103f*sinf(.013f*x+.23f*s.f)+.061f*cosf(.019f*x-.14f*s.f);
        line(d,.47f,.53f*glint);
        line(d+span-.43f*slope,.47f,.58f*glint);
        line(d+drop+.34f*slope,.46f,.64f*glint);
        line(d+drop+3.6f+4.4f*split,.36f,.47f*join);
        line(d+span+4.5f+slope,.37f,.42f*join);
        if(split>.01f){
            line(d+span+9.51f+2.6f*t,.35f,.44f*split);
            line(d+drop+13.43f+3.1f*t,.37f,.51f*split);
        }
    }
}
// A turned metal window profile. Local surface normal changes along the curved
// extrusions produce moving specular streaks, dark gaskets and reflected daylight.
inline V metal(float d,float across,int side,float time){
    bool vert=side>=2;
    float t=across,phase=.009f*t+.003f*time;
    float edge=.45f+.55f*sinf(.0019f*t+side*2.1f);
    float grain=rnd(U(int(d*37))+U(t*.064f)*210123u)-.5f;
    float gloss=.55f+.45f*cosf(.008f*t+.039f*time+side*1.32f);
    V c=V(4,5,7);
    if(d<0)return V();
    if(side==0){
        c=V(2,2,5)+V(5,10,17)*ga((d-20)/22);
        c+=V(10,15,21)*ga((d-16)/1.65f)*(.25f+.5f*gloss);
        c+=V(19,22,26)*ga((d-26)/1.2f)*.25f;
        c*=1-.69f*ga((d-12)/1.9f)-.45f*ga((d-33)/2.4f);
        if(d>=46){
            c=V(6,6,7)+V(31,29,23)*ga((d-51.5f)/.9f)*(.26f+.65f*gloss)+V(66,54,38)*ga((d-67)/.85f)*smooth(211,236,time);
            c+=V(7,6,5)*ga((d-59)/4);
            c+=V(116,97,66)*ga((d-51.5f)/.71f)*(.23f+.62f*gloss)*smooth(854,1247,t);
            c+=V(47,42,35)*ga((d-55.5f)/.66f)*(.62f+.37f*edge);
            if(d>73)c=V(17,15,12)+V(18,14,8)*ga((d-79)/4);
        }
    } else if(!vert){
        float lit=.4f+.58f*ga((t-629)/537)+.06f*gloss;
        float blackout=smooth(114,126,time)*smooth(146,134,time);
        blackout*=smooth(150,391,t)*smooth(1063,865,t);
        float shade=lit*(1-.69f*blackout);
        c=V(3,4,7);
        c+=V(37,53,70)*ga((d-3)/1.4f)*shade;
        c+=V(57,71,79)*ga((d-7)/1.8f)*shade;
        c+=V(62,72,81)*ga((d-10.7f)/1.07f)*shade;
        c+=V(42,48,53)*ga((d-16)/2)*shade;
        c+=V(108,120,118)*ga((d-19)/1.25f)*shade;
        c+=V(61,62,58)*ga((d-20)/.59f)*shade;
        c+=V(38,41,44)*ga((d-26)/2.3f)*shade;
        c+=V(91,89,76)*ga((d-27)/.73f)*shade;
        c+=V(48,50,52)*ga((d-34)/3.2f)*shade;
        c+=V(229,224,212)*ga((d-37.5f)/1.13f)*shade;
        c+=V(96,93,87)*ga((d-42)/.89f)*shade;
        c+=V(82,70,50)*ga((d-53)/1.3f)*shade;
        c+=V(174,151,99)*ga((d-59)/.93f)*(.53f+.24f*gloss)*(1-.52f*blackout);
        float pulse=ga((time-128)/9.1f),band=.38f+.59f*ga((t-627)/493);
        float roll=.77f*sinf(.005f*t+.16f*time)+.28f*sinf(.022f*t+.27f*time);
        float metal=.23f+.61f*pulse+.18f*gloss;
        c+=V(67,58,36)*ga((d-14.8f-.27f*roll)/.84f)*band*metal;
        c+=V(91,74,45)*ga((d-26.7f-.44f*roll)/1.04f)*band*metal;
        c+=V(61,47,23)*ga((d-38.1f-.52f*roll)/.83f)*band*metal;
        c+=V(143,132,113)*ga((d-48.8f+.37f*roll)/1.12f)*band*metal;
        c+=V(55,49,36)*ga((d-45.9f+.24f*roll)/2.89f)*band*metal;
        c+=V(49,45,37)*ga((d-36.1f)/2.14f)*shade*band;
        c+=V(99,88,65)*ga((d-60.1f+.21f*roll)/.94f)*band*metal;
        if(d>66)c=V(12,10,7)+V(24,21,14)*ga((d-70)/2);
    } else{
        // The window moulding wraps three separate polished ridges around
        // the bevel. At the upper corners the lights appear in each surface.
        float late=smooth(147,232,time);
        float w=1.014f-.16f*late+.068f*ga((time-113)/17);
        float d1=d/w;
        float h=ga((t-175)/125)+.19f*ga((t-344)/174);
        float h2=ga((t-79)/29)+.28f*ga((t-145)/64);
        float lip=ga((t-437)/224);
        float shine=.91f+.36f*late-.11f*ga((time-95)/28);
        float polar=1-.19f*ga((time-122)/13);
        if(side==2){h*=.66f;h2*=.38f;shine*=.84f;}
        c=V(2,3,5)+V(5,9,14)*ga((d1-3.7f)/3.2f);
        c+=V(19,26,32)*ga((d1-8.6f)/1.83f);
        c+=V(29,32,34)*ga((d1-23)/4.1f)*h;
        c+=V(48,57,65)*ga((d1-30.3f)/6.3f)*(.33f+.71f*h);
        c+=V(29,35,44)*ga((d1-32.4f)/4.2f)*(.4f+1.21f*h);
        c+=V(47,57,61)*ga((d1-28.7f)/1.66f)*(.51f+h);
        c+=V(46,43,33)*ga((d1-35.3f)/.91f)*(.58f+.56f*h);
        c+=V(25,16,9)*ga((d1-43.7f)/3.2f)*shine;
        c+=V(10,11,9)*ga((d1-47.7f)/2.4f)*gloss;
        c+=V(129,115,78)*ga((d1-49.9f)/1.43f)*shine*(.33f+.62f*h);
        c+=V(49,48,43)*ga((d1-52.2f)/1.91f)*shine*(.58f+.57f*h);
        c+=V(93,89,69)*ga((d1-59.9f)/1.59f)*shine*(.17f+.76f*h);
        c+=V(128,101,54)*ga((d1-65.3f)/3.3f)*h2;
        c+=V(88,84,52)*ga((d1-74.3f)/1.5f)*shine*(.16f+.78f*h);
        c+=V(39,33,18)*ga((d1-90)/17)*shine*(.18f+.77f*h);
        c+=V(57,51,40)*ga((d1-95)/2)*shine*(.13f+.43f*h+.26f*lip);
        c+=V(71,63,38)*ga((d1-113)/4.1f)*shine*(.19f+.46f*h+.58f*lip);
        c+=V(33,29,19)*ga((d1-145)/5.3f)*shine*(.28f+.52f*lip);
        c+=V(126,99,58)*ga((d1-46.1f)/3.81f)*h2;
        c+=V(160,143,96)*ga((d1-48.4f)/1.41f)*h2;
        c+=V(162,145,95)*ga((d1-76.1f)/2.02f)*h2;
        float edgeSun=(.37f+.58f*ga((time-115)/18)+.37f*ga((time-214)/11));
        edgeSun*=.23f+.61f*ga((t-127+21*sinf(time*.11f))/151);
        c+=V(99,81,51)*ga((d1-41.16f)/.72f)*edgeSun;
        c+=V(157,125,76)*ga((d1-62.71f)/.89f)*edgeSun;
        c+=V(129,108,57)*ga((d1-71.46f)/1.17f)*edgeSun;
        c+=V(98,76,48)*ga((d1-96.8f)/2.38f)*h2;
        c*=polar*(.81f+.17f*edge+.039f*gloss);
        c+=V(20,29,36)*ga((d1-22)/7.6f)*ga((t-313)/177);
        c+=V(51,65,75)*ga((d1-27)/4.6f)*ga((t-266)/111);
        c+=V(67,74,76)*ga((d1-18.6f)/1.4f)*ga((t-321)/223);
        c+=V(57,66,72)*ga((d1-11.1f)/1.07f)*ga((t-290)/128);
        c+=V(33,25,17)*ga((d1-53.6f)/1.17f)*ga((t-180)/180);
        c*=1-.26f*ga((t-96)/220)*smooth(247,179,time);
        if(side==2)c+=V(44,43,28)*ga((d1-41)/4.17f)*ga((t-104)/246);
    }
    return c*(.97f+grain*.044f+.03f*cosf(phase));
}
