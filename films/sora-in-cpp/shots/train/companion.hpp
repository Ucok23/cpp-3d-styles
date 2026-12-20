#pragma once
// Rider beyond the strap. The skull is seen in three-quarter profile. The nose,
// eye socket, lips and jaw are formed as relief on a single continuous surface.
struct Companion:Model{
    static V point(float a,float y){
        float w=through(y,{{301,.01},{307,15},{318,24.7},{331,29.6},{340,30.5},{350,29.8},{363,26},{372,19},{377,8},{378,.01}});
        float r=through(y,{{301,.01},{310,21},{327,31},{348,31},{367,28},{376,12},{378,.01}});
        float v=sinf(a),t=cosf(a);
        float x=746.3f+v*w+6.16f*smooth(345,377,y);
        float z=-t*r;
        float nose=ga((v-.955f)/.181f,(y-347.51f)/5.31f)*3.44f+1.28f*ga((y-338.f)/10);
        float orbit=gxy(v,y,.62f,338,.24f,4.f)*3.1f;
        float lip=ga((v-.97f)/.22f,(y-359.4f)/4.f)*1.85f+.4f*ga((y-364.f)/2.1f);
        lip-=.93f*ga((y-361.1f)/.89f,(v-.91f)/.19f);
        float jawline=ga((y-369.4f)/4.16f,(v-.92f)/.32f)*.81f;
        float alar=ga((y-349.1f)/1.58f,(v-.76f)/.13f)*2.2f;
        float fold=ga((y-357.29f)/4.25f,(v-.713f)/.082f)*1.8f;
        float cheek=gxy(v,y,.45f,348,.37f,7.2f)*3.35f;
        float bumps=nose+lip-orbit+cheek+jawline+alar-fold;
        x+=bumps*v;z-=t*bumps;
        return {x,y,z};
    }
    Companion(){
        m.grid(76,36,[&](float u,float v){
            float a=(u-.5f)*PI;
            float y=385+80*v+31*sq(sinf(a));
            float x=737+88*sinf(a)*(1+.19f*v);
            float z=1990-78*cosf(a);
            V c=V(2,4,11)+V(5,8,13)*ga((a+.73f)/.76f,(v-.162f)/.24f);
            c+=V(5,8,12)*ga((a-.47f)/.32f,(v-.27f)/.076f);
            float folds=sinf(11*a+9*v+noise(a*4.1f,v*3.2f));
            return Node{anchor(x,y,z),c*(1+.19f*folds)};
        });
        bulb(735,378,1910,21,40,26,V(4,6,10),-.13);
        bulb(738,389,1870,23,14,22,V(4,6,9),-.05);
        // A rolled collar and the loose tuft of hair behind the jaw catch
        // stray blue light from the rear window each time the reader moves.
        bulb(747,382,1889,18.3f,17,18.9f,V(6,9,11),.14f);
        for(int j=0;j<17;++j){
            RNG r(13491+j);
            float v=j/17.f,h=r(380,393);
            V c=V(8,11,14)*r(.39f,1.42f);
            stroke(anchor(740+10*v,363,1859),anchor(751+7*v,378,1850),
                   anchor(753+8*v,382,1845),anchor(764+r(-6,1),h,1847),r(.34f,1.27f),c,12,4);
        }
        // A wool collar catches the cool window return on each folded edge.
        for(int k=0;k<6;k++){
            float y=374.8f+3.2f*k;
            stroke(anchor(713.1f,y-3.4f,1842),anchor(725,y+6.1f,1821),anchor(752,y+8.f,1810),anchor(758,y-2.4f,1832),.91f,V(11,15,18)*(k%2?.62f:1),19);
        }
        stroke(anchor(744,387,1827),anchor(751,393,1816),anchor(756,395,1813),anchor(761,411,1804),1.43f,{16,19,20});
        stroke(anchor(754,392,1819),anchor(759,396,1816),anchor(762,404,1811),anchor(763,411,1804),1.89f,{34,39,36});
        stroke(anchor(745,390,1801),anchor(753,397,1797),anchor(754,406,1793),anchor(756,415,1789),.79f,{63,67,60});
        stroke(anchor(735,373,1839),anchor(746,380,1820),anchor(753,388,1824),anchor(765,390,1830),1.3f,V(17,24,31));
        m.grid(154,108,[&](float u,float v){
            float a=(u*2-1)*PI,y=301+77*v;
            V p=point(a,y);
            V n=norm(cross(point(a,y+.18f)-point(a,y-.18f),point(a+.021f,y)-point(a-.021f,y)));
            float x=p.x;
            V c=lit({69,50,37},n,V(.54f,-.41f,-.73f),.49f);
            c*=1-.32f*gxy(x,y,759,338,9,5);
            c*=1-.51f*gxy(x,y,760,332,10,1.47f);
            c*=1-.92f*gxy(x,y,763,338,6.5f,1.53f);
            c*=1-.36f*gxy(x,y,761,342,6,1.7f);
            c+=V(7,6,3)*gxy(x,y,762,344,7,2.1f);
            c*=1-.21f*gxy(x,y,754,337,3,2);
            c*=1-.23f*gxy(x,y,769-.52f*(y-353),355,1.19f,4.74f);
            c+=V(15,15,13)*gxy(x,y,761,339,1.3f,.88f);
            c*=1-.42f*gxy(x,y,774,342,3,4);
            c*=1-.22f*gxy(x,y,769,352,6,4);
            c+=V(11,5.7f,5.4f)*gxy(x,y,755,347,9,5.11f);
            c*=1-.6f*gxy(x,y,776,350,4.2f,1.42f);
            c=mix(c,V(31,11,10),gxy(x,y,770.2f,361.28f,9.3f,3.48f));
            c*=1-.71f*gxy(x,y,769,360.21f,9,1.06f);
            c+=V(7,4.12f,3)*gxy(x,y,768,362.56f,6,1.07f);
            c*=1-.76f*gxy(x,y,773,349.61f,3.2f,1.06f);
            c*=1-.24f*gxy(x,y,769,366,7,2);
            c*=.44f+.56f*smooth(724,750,x);
            c*=.51f+.49f*smooth(310,333,y);
            c+=V(6,4,3)*(noise(x*.36f,y*.46f)-.5f);
            c*=1-.43f*gxy(x,y,754,367,16,6);
            c*=1-.17f*gxy(x,y,755,356,12,11);
            c+=V(11,7,5)*gxy(x,y,770,350,7.8f,5.5f);
            c+=V(6,5,4)*gxy(x,y,756,345,5,3);
            return Node{anchor(x-1.7f,y-.7f,1860+p.z*1.43f),c};
        });
        // Hair, with a narrow blue-green window rim on the crown.
        bulb(727,338,1870,21,38,28,V(3,8,9),.23f);
        bulb(729,352,1840,14.4f,21,26,V(2,6,8),-.41f);
        bulb(735,320,1812,20,19,25,V(7,14,16),.18f);
        for(int i=0;i<145;++i){
            RNG rng(331+i*37u);
            float t=i/144.f,dx=rng(-3.6f,2.1f),dy=rng(-2.8f,1.42f);
            float w=rng(.39f,1.48f);
            float q=754+16*t;
            float d=rng(1790,1820);
            V hue=V(5,9,12)*rng(.43f,1.25f);
            if(i%7==0)hue+=V(11,17,18);
            stroke(anchor(q+dx,318+t*7+dy,d),anchor(733+dx,292+dy*2+16*t,d),anchor(703+dx+t*33,311+dy,d),
               anchor(717+dx+22*t,357+dy,d),w,hue,24,4);
        }
        for(int i=0;i<42;++i){
            RNG rng(92937+i);
            float x=rng(713,732);
            stroke(anchor(x+4,326,1784),anchor(x-7,339,1778),anchor(x+6,367,1800),anchor(x+12,376,1784),rng(.32f,1.26f),{4,8,9},13,4);
        }
        for(int j=0;j<2;++j){
            float x=760.1f+14.41f*j,y=337.12f+.7f*j;
            tube(36,7,[&](float t){
                float a=t*2*PI;
                float u=cosf(a),v=sinf(a);
                float dx=(j?3.33f:10.11f)*u/std::pow(abs(u)+.02f,.35f);
                float dy=7.61f*v/std::pow(abs(v)+.02f,.44f);
                return anchor(x+dx+.33f*v-.79f*sq(v),y+dy+.063f*dx,1740+11.2f*j+6.31f*u);
            },[&](float t){return .99f+.32f*cosf((t+.17f)*2*PI);},[](float,V n){
                return lit(V(29,25,19),n,V(.1f,-.72f,-.69f),.44f);
            });
            rod(x-4,y-7,x+4,y-7,1720,.49f,{98,111,104});
            rod(x+3,y-5,x+1,y+4,1710,.46f,{74,89,88});
        }
        // Eyelid and its small corneal return sit behind the spectacle rim.
        bulb(761.9f,337.66f,1801,5.64f,1.79f,2.5f,{32,21,17},.07f);
        bulb(764.2f,337.55f,1795,2.36f,1.84f,1.41f,{6,4,4},.08f);
        stroke(anchor(755,337,1781),anchor(758,335.3f,1784),anchor(764,334.9f,1790),anchor(768,337.92f,1798),.78f,{9,6,5});
        stroke(anchor(756.34f,338,1785),anchor(759,340.8f,1788),anchor(764,340.7f,1793),anchor(767,339,1801),.51f,{32,19,12});
        bulb(764.5f,337.2f,1781,.74f,.46f,.37f,{79,81,78});
        stroke(anchor(749,332,1801),anchor(756,325.9f,1797),anchor(765,327.6f,1799),anchor(770,331.3f,1805),.89f,{21,15,11});
        stroke(anchor(764,359.7f,1791),anchor(767,360.6f,1798),anchor(771,360.7f,1809),anchor(775,359.9f,1816),.72f,{16,6,4});
        stroke(anchor(768,362.6f,1796),anchor(769,363.2f,1805),anchor(772,363.5f,1812),anchor(774,362.7f,1815),.54f,{55,31,24});
        stroke(anchor(769,348.2f,1798),anchor(770,350.2f,1805),anchor(774,350.3f,1815),anchor(775,349.9f,1819),.69f,{15,7,4});
        stroke(anchor(768,345,1801),anchor(766,347,1805),anchor(768,349,1811),anchor(770,349,1814),.58f,{31,20,13});
        rod(770,334,774,334,1720,1.07f,{47,40,29});
        rod(732,329,758,331,1750,1.23f,{53,43,34});
        rod(730,327,757,330,1730,.33f,{83,88,79});
        bulb(752,333,1722,1.4f,.6f,1,{118,127,111});
        // Several tens of distinct shorter hairs break up the lit silhouette.
        for(int k=0;k<55;++k){
            RNG rng(11923+k);
            float t=rng(0,1);
            float x=710+41*t;
            float h=300+12*sq(t-.69f)+rng(-3.9f,2.64f);
            V c=V(12,23,26)*rng(.7f,1.74f);
            stroke(anchor(x-3,322,1787),anchor(x-6,h+3,1788),anchor(x,h-2,1787),anchor(x+8,318,1772),rng(.24f,.98f),c,12,4);
        }
        for(int k=0;k<24;++k){
            RNG rng(19721+k);
            float x=733+rng(-2.4f,10.8f);
            stroke(anchor(x,322,1785),anchor(x+5,331,1784),anchor(x-7,339,1781),anchor(x-3,352,1780),rng(.26f,.95f),{3,6,7},14,4);
        }
        stroke(anchor(713,332,1751),anchor(723,330,1751),anchor(720,345,1749),anchor(746,342,1746),1.04f,{15,24,27});
        stroke(anchor(717,305,1730),anchor(716,313,1728),anchor(718,322,1722),anchor(739,320,1726),.85f,{29,44,46});
        // A stray lock curls across the temple. Two short contacts catch the
        // reflected strip when this rider turns towards the window.
        for(int j=0;j<49;j++){
            RNG r(71157+j);
            float t=j/49.f;
            V hue=V(13,16,17)*r(.27f,1.42f);
            stroke(anchor(739+8*t,309,1780),anchor(759+7*t,319,1776),anchor(728+9*t,337,1784),anchor(739+5*t,360+r(-1,6),1787),r(.18f,.64f),hue,16,4);
        }
        for(int k=0;k<31;k++){
            RNG r(5113+k);
            float f=k/30.f;
            float end=746+r(-3.4f,4.4f);
            V hue=V(8,9,11)*r(.3f,1.4f);
            stroke(anchor(749+8*f,321,1762),anchor(746+4*f,326,1756),
                   anchor(736+2*f,345,1748),anchor(end,364+11*f,1780),r(.33f,1.01f),hue,17,4);
        }
        rod(713,317,768,320,1740,.83f,{29,40,45});
        rod(711,319,751,321,1741,.48f,{19,23,28});
        // A loose curl outside the silhouette.
        stroke(anchor(723,320,1741),anchor(719,297,1740),anchor(732,298,1744),anchor(731,312,1742),1.6f,{28,41,41});
        stroke(anchor(720,326,1741),anchor(725,298,1740),anchor(724,296,1744),anchor(735,304,1742),.86f,{26,43,41});
        // Soft folded highlight travelling diagonally across her jacket.
        stroke(anchor(697,405,1800),anchor(709,399,1795),anchor(733,397,1786),anchor(748,389,1787),1.27f,{11,20,25});
        stroke(anchor(749,385,1782),anchor(755,388,1788),anchor(757,397,1782),anchor(763,403,1783),1.04f,{21,23,24});
    }
};
