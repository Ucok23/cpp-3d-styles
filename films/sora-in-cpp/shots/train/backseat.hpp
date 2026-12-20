#pragma once
#include "skin.hpp"
// A second hand and the rebated seam of the dark cuff at the far side door.
// The back of the hand is mostly in shadow. A thin reflection from the
// chromium trim shows through the gap between the middle and index fingers.
struct BackSeat:Model{
    size_t arm=0;
    BackSeat(){
        // Moquette and the brushed-aluminium return at the end of the bench.
        m.grid(74,52,[&](float u,float v){
            float q=u*2-1;
            float x=305+34*q-3.3f*v,y=354+45*v+2.7f*sq(q)+11*sq(sat(-q));
            float z=2531-42*cosf(q*1.56f)+52*sq(v);
            float dye=fbm(x*.93f,y*.29f,4);
            float edge=ga((u-.104f-.031f*v)/.021f);
            float shadow=ga((u-.55f)/.13f)+ga((u-.68f)/.031f);
            V c=V(27,17,17)*(.66f+.54f*dye-.58f*shadow)+V(36,32,27)*edge;
            c*=1-.42f*smooth(.12f,.23f,v)*smooth(.97f,.31f,v);
            return Node{anchor(x,y,z),c};
        });
        stroke(anchor(276,368,2420),anchor(278,389,2423),anchor(280,397,2425),anchor(279,412,2427),
            1.27f,V(89,85,76));
        stroke(anchor(255,393,2360),anchor(305,398,2356),anchor(328,387,2348),anchor(340,411,2338),
            6.11f,V(5,16,16));
        sheet(188,329,422,821,2100,V(5,8,8));
        // The shoulders of the seat appear below its upholstered top.
        m.shade(anchor(251,392,2158),anchor(302,399,2160),anchor(334,423,2151),
                anchor(251,429,2147),V(7,11,12),V(12,18,18),V(6,10,11),V(4,7,8));
        m.shade(anchor(301,399,2157),anchor(336,392,2156),anchor(349,417,2147),
                anchor(323,430,2144),V(8,13,14),V(12,16,15),V(3,6,7),V(10,11,13));
        rod(189,420,313,425,2090,2.6,V(33,39,36));
        // Upper sleeve and the compressed creases turning down towards the elbow.
        m.grid(90,81,[&](float u,float v){
            float a=(u-.5f)*PI*2;
            float x=384+13*v + (35+54*v)*sinf(a)-12*sq(1-v);
            float y=318+120*v + 18*sq(sinf(a)) - 8*sq(cosf(a));
            float p=sin(9*a+11*v)+.6f*cosf(13*a-8*v);
            float z=2510-(68+p*4.5f)*cosf(a)+32*v;
            float b=sat(cosf(a+.65f));
            float f=.66f+.25f*b+.12f*p+.16f*cosf(a*21-6*v)+.24f*ga((v+.033f*p-.374f)/.079f);
            V c=mix(V(8,17,21),V(32,51,58),smooth(.31f,.41f,v))*max(.16f,f);
            c*=1-.69f*ga((x-409.f)/31,(y-345)/28);
            return Node{anchor(x,y,z),c};
        });
        // The flared front of the cuff.
        m.grid(51,33,[&](float u,float v){
            float a=PI*(u-.5f);
            float x=412+sin(a)*(26-v*3.7f)+5*v;
            float y=307+55*v+7.7f*sq(sin(a))+2.21f*sin(3*a+v);
            float z=2291-39*cosf(a)+22*v;
            V c=V(5,8,11)+V(8,11,14)*sat(cosf(a+.77f));
            c*=.63f+.34f*ga((v-.13f)/.14f)+.11f*sinf(38*v+a*3.2f);
            c*=1-.68f*smooth(.49f,.69f,v);
            return Node{anchor(x,y,z),c};
        });
        // A thin lacquered edge and a line of broken silver chain stitches.
        stroke(anchor(384,337,2191),anchor(383,293,2196),anchor(419,299,2197),anchor(442,314,2197),
            1.56f,V(68,67,59),24);
        stroke(anchor(386,323,2185),anchor(387,334,2189),anchor(416,329,2186),anchor(436,332,2184),
            1.05f,V(66,68,68));
        stroke(anchor(355,341,2179),anchor(372,342,2177),anchor(406,341,2179),anchor(444,343,2183),
            1.37f,V(101,105,107));
        stroke(anchor(376,345,2176),anchor(384,345,2178),anchor(409,346,2178),anchor(443,345,2183),
            .79f,V(75,79,81));
        for(int j=0;j<10;++j){
            float x=356+2.88f*j;
            rod(x,342,x+3.46f,338,2168,.55f,V(80,88,92));
            rod(x+.83f,343,x+4.46f,339,2167,.39f,V(23,22,28));
        }
        arm=m.vertices.size();
        {
            SkinSculpt hand({369,228,-46},{94,130,100},2340,.667f);
            hand.volume({{403,322,7,13},{409,308,3,17},{408,295,7,13}},.86f,{43,29,22},6,0,false);
            hand.volume({{399,311,6,7.2f},{398,291,4,8.1f},{410,285,1,6.3f},{416,277,4,4.2f}},.98f,{64,43,37},3.7f,.5f);
            hand.volume({{406,314,-2,7.1f},{407,298,-7,6.2f},{410,290,-6,5.8f},{419,289,3,4.8f},{426,294,8,4.4f}},.92f,{49,31,27},3.6f,.48f);
            hand.volume({{412,316,-3,8.7f},{412,303,-10,7.4f},{419,297,-8,5.2f},{428,300,2,4.8f}},.83f,{48,34,26},3.8f,.34f);
            hand.volume({{414,321,-7,6.8f},{419,311,-12,6.35f},{427,307,-8,5.5f},{432,307,5,3.6f}},.85f,{43,32,23},3.5f,.32f);
            hand.volume({{412,293,13,9.5f},{418,282,14,6.4f},{420,270,11,5.7f},{420,257,14,5}},.91f,{57,39,26},3.65f,.61f);
            hand.extract(m,{-.31f,-.69f,-.66f});
        }
        // The post's etched highlight cuts off under the gripping thumb.
        rod(422,274,421,321,2275,1.35f,V(52,42,33));
        stroke(anchor(418,281,2240),anchor(419,280,2240),anchor(421,281,2240),anchor(423,281,2240),
               4.9f,V(183,181,147));
    }
};
