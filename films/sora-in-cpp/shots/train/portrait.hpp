#pragma once
// The reflected near passenger, in carriage space.
#include "illumination.hpp"
struct Passenger:Model{
    FaceLighting complexion;
    size_t wireStart=0;
    // Cross sections, in head space. z+ points towards the rear doors. The front
    // half is a broad, flattened superellipse, with independent cheeks and jaw.
    static float width(float y){
        return max(.01f,through(y,{{135,.01},{146,40},{162,56},{192,66},{223,68.5},{242,69.3},{255,69.7},{266,68.8},{280,65},{292,62},{304,57},{312,53.7},{324,47.1},{338,35.4},{347,24.4},{350,14.4},{351,.01}}));
    }
    static float depth(float y){
        return max(.01f,through(y,{{135,.01},{145,38},{162,55},{188,63},{222,67},{246,64},{266,62},{301,57},{324,50},{341,41},{349,30},{351,.01}}));
    }
    static float eyeAxis(float u,float x=1){
        float t=(u-33)/18;
        return 247.76f-1.21f*t-.49f*t*t+(x<0?-.51f:.94f);
    }
    static float lipLine(float x){return 317.94f-.21f*ga((fabsf(x)-12.7f)/8.3f)-.00091f*x*x+.019f*x-.39f*ga((x-3.4f)/9);}
    static V skin(float a,float y){
        float x=width(y)*sinf(a)*(1+.041f*ga((y-267)/52));
        float v=cosf(a);
        float z=-depth(y)*v;
        float u=fabsf(x);
        float eye=eyeAxis(u,x);
        float mouth=lipLine(x);
        if(v>0){
            // Flatten the front, bring out the zygoma, carve eye socket, philtrum,
            // mouth corners and the subtle crease wrapping under the lower lip.
            z-=6.2f*sq(sinf(a))*smooth(0,.52f,v);
            float bump=3.3f*gxy(x,y,0,294,56,32)+(x<0?5.8f:5.4f)*gxy(u,y,39,271,24,24);
            bump-=7.1f*gxy(u,y,32,244,26,14);
            bump+=4.3f*gxy(u,y,33,227,27,9.5f);
            bump+=3.7f*gxy(u,y,32,eye-4,17,5.1f);
            bump-=1.9f*gxy(u,y,32,eye-1,19,1.67f);
            bump+=1.9f*gxy(u,y,30,eye+5,16,5.1f);
            bump-=1.5f*gxy(u,y,30,eye+10,17,2.8f);
            // Rhinion, tip, alae and separate recessed nostrils.
            // Rounded upper and lower lateral cartilage, with a small angular
            // asymmetry between the two sides of the septum.
            float dorsum=(x-.24f+.027f*(y-278));
            bump+=8.92f*gxy(dorsum,y,0,261.7f,10.8f,25.2f);
            bump+=12.17f*gxy(dorsum,y,.21f,280.21f,11.42f,9.68f);
            bump+=1.72f*gxy(abs(dorsum),y,2.89f,281.3f,3.72f,4.63f);
            bump+=7.19f*gxy(abs(dorsum),y,12.92f,283.91f,5.77f,7.09f);
            bump+=3.50f*gxy(dorsum,y,0,287.4f,4.69f,4.2f);
            bump-=3.7f*gxy(abs(dorsum),y,9.35f,289.1f,4.33f,2.49f);
            bump-=1.82f*gxy(abs(dorsum),y,17.36f,285.5f,2.47f,6.69f);
            bump-=1.1f*gxy(x,y,.2f,298,4.3f,9.4f);
            bump-=1.2f*gxy(u,y,18.8f+.42f*(y-288),297,3.6f,11.1f);
            bump+=3.71f*gxy(u,y,7,mouth-4,15.1f,5.9f)+5.68f*gxy(x,y,0,mouth+7.78f,16.2f,5.72f);
            bump+=.92f*gxy(u,y,6.5f,mouth+6.26f,5.26f,2.86f);
            bump-=4.1f*gxy(x,y,0,mouth,24,2.41f);
            bump-=2.1f*gxy(x,y,-.3f,mouth+14,15,3.7f);
            bump-=1.f*gxy(u,y,27,mouth,4.6f,4.8f);
            bump+=5.4f*gxy(x,y,-.7f,342,24,15);
            z-=bump*smooth(.03f,.48f,v);
        }
        if(y>296)z-=.22f*(y-296);
        return {x,y-250+3.9f*smooth(322,351,y),z};
    }
    // The albedo of the skin in head coordinates. Pigment distribution and
    // colour follow the local thickness and vascular region of the facial skin.
    // All incoming light, including occlusion from the lashes, is integrated
    // separately, in FaceLighting.
    static V skinTone(V p,V){
        float x=p.x,u=fabsf(x),y=p.y+250;
        float eye=eyeAxis(u,x),mouth=lipLine(x);
        V c(63.8f,35.9f,21.88f);
        float fine=fbm(x*.61f+2.2f,y*.77f,4)-.46f;
        float pigment=fbm(x*.097f+3.7f,y*.113f+1.1f,4)-.51f;
        float bloom=fbm(x*.039f,y*.041f,4)-.517f;
        float blush=gxy(u,y,48,270,22,19);
        float apples=ga((u-44)/16,(y-265)/13);
        c+=V(7,1.9f,2.6f)*(blush*(1+.42f*pigment));
        c+=V(19.1f,8.8f,5.6f)*gxy(x,y,-49,271,22.5f,27.2f);
        c+=V(28.1f,19.11f,16.01f)*gxy(x,y,48.7f,268.72f,26.67f,29.31f);
        c+=V(3.7f,1.9f,.9f)*gxy(x,y,60,271,13.14f,31.27f);
        c+=V(7.4f,5.3f,2.7f)*gxy(x,y,-47.1f,304,15,15);
        c+=V(3.3f,2.1f,.41f)*gxy(x,y,-19,280,32,31);
        c+=V(1.6f,1.1f,.74f)*gxy(x,y,19,279,25,37);
        c+=V(5.6f,1.9f,1.4f)*gxy(x,y,-48.4f,267,25,15);
        c+=V(1.6f,.81f,.43f)*gxy(x,y,47.1f,272,31,16);
        c+=V(5,.61f,1.76f)*gxy(x,y,-53,266,12.5f,14.13f);
        c+=V(3,1,2)*apples;
        float stipple=noise(x*1.43f+3.41f*pigment,y*.84f+1.32f*fine)-.47f;
        float capillaries=fbm(x*.26f+sin(y*.173f),y*.316f+1.26f*bloom,3)-.54f;
        c+=V(6,1.9f,1.7f)*bloom+V(11.2f,5.1f,4.1f)*pigment+V(11.1f,8.7f,6.7f)*fine;
        c+=V(9.1f,6.8f,4.1f)*stipple+V(7.3f,2.2f,1.14f)*capillaries;
        c*=1-.21f*ga((x-19.2f)/.72f,(y-274.7f)/.88f);
        c*=1-.18f*smooth(60,74,u);
        c*=.57f+.43f*smooth(184,236,y);
        c*=.026f+.974f*smooth(176,211,y);
        // Recessed orbit, brow hairs, cool blue tear trough.
        c+=V(32.f,18.2f,11.5f)*gxy(u,y,43,eye-9,11.94f,8.3f);
        c+=V(14,6.2f,3.2f)*gxy(x,y,-52,eye-6.14f,9.49f,5.01f);
        c+=V(12.21f,6.49f,3.1f)*gxy(x,y,37,eye-7,14.3f,8.11f);
        c*=1-.24f*gxy(u,y,34,eye-5,23,13);
        c*=1-.24f*gxy(u,y,34,eye-1,20,6.8f);
        c*=1-.25f*gxy(u,y,34,eye+8,19,4.4f);
        c*=1-.82f*gxy(u,y,34,228+.12f*(35-u),21,3.64f);
        c+=V(6,3.2f,3.1f)*ga((u-31)/18,(y-eye-11)/3);
        float lowerLid=eye+6.64f-.066f*(u-33)-.0071f*sq(u-33);
        c+=V(5.91f,2.43f,1.8f)*ga((u-32)/15,(y-lowerLid)/1.51f);
        c*=1-.41f*ga((u-34)/14,(y-lowerLid-1.27f)/1.48f);
        c+=V(7.5f,3.7f,1.1f)*gxy(u,y,36,eye+12.2f,18.2f,3.62f);
        c+=V(4.9f,2.8f,1.7f)*gxy(x,y,-34,eye+8.42f,13,3.06f);
        c*=1-.19f*ga((u-41)/8,(y-lowerLid-4.19f)/1.16f);
        // Alar fold and philtrum. The alae carry a warmer tone than the tip.
        c+=V(18,15.7f,11.3f)*gxy(x,y,.21f,265,6.21f,14);
        c+=V(5,3.7f,2.2f)*gxy(x,y,.42f,270,12.7f,18);
        c+=V(8,6,4.2f)*gxy(x,y,0,271,3.2f,6.7f);
        c+=V(10,6.9f,3.1f)*gxy(x,y,.11f,280,9.6f,4.7f);
        c+=V(5.6f,2.1f,1.5f)*gxy(u,y,12.61f,284,6.8f,6.8f);
        c+=V(6.21f,3.21f,1.12f)*gxy(u,y,10,278,5.1f,4.12f);
        c*=1-.08f*gxy(u,y,7.8f,273,3.1f,6.2f);
        c*=1-.22f*gxy(u,y,7.6f,278.2f,9.6f,5.2f);
        c+=V(9.2f,5.8f,2.85f)*gxy(x,y,.03f,280.41f,7.34f,3.18f);
        c*=1-.24f*gxy(x,y,1.12f,283.94f,7.32f,4.01f);
        c+=V(5.43f,-1.23f,-.48f)*gxy(u,y,12.3f,283.7f,5.11f,5.72f);
        c*=1-.27f*gxy(u,y,17.94f,284.1f,2.69f,5.07f);
        c*=1-.59f*gxy(x,y,.11f,289.19f,17.11f,5.22f);
        c-=V(.66f,.83f,2.84f)*gxy(x,y,.15f,286.4f,18.3f,7.34f);
        c+=V(3.2f,1.4f,.82f)*gxy(x,y,.07f,289,3.64f,4.26f);
        c*=1-.18f*gxy(u,y,9,290,6.4f,4.2f);
        c=mix(c,V(11.1f,1.2f,.27f),.74f*gxy(abs(x-.19f),y,9.99f,290.02f,5.33f,2.48f));
        c*=1-.13f*gxy(x,y,0,301,4.24f,7.3f);
        // Lip vermilion and the occluded, slightly parted line of the mouth.
        float cupid=mouth-6.91f*ga(u/19.83f)-1.06f*ga((u-5.87f)/6.3f);
        float bottom=mouth+17.49f*sat(1-sq((x+.87f)/23.81f));
        float mask=smooth(cupid-4.7f,cupid+1.65f,y)*smooth(bottom+3.28f,bottom-1.98f,y)*smooth(27.6f,12.1f,u);
        V lips=mix(V(29.5f,2.41f,2.01f),V(55.8f,8.18f,10.78f),smooth(mouth-.91f,mouth+6.84f,y));
        float crease=sin(2.89f*x+.12f*y+2.86f*fine);
        lips*=.979f+.046f*crease+.11f*fine;
        c=mix(c,lips,mask);
        float aperture=smooth(31,15,u);
        c=mix(c,V(17.67f,1.37f,.91f),smooth(4.4f,1.23f,fabsf(y-mouth))*aperture);
        c+=V(4.8f,1.4f,1.3f)*ga((x+8.1f)/9.1f,(y-mouth+4.37f)/1.41f);
        float swell=ga((u-3.2f)/14.4f,(y-mouth-8.5f+.018f*x*x)/4.37f);
        c+=V(3.86f,1.17f,.58f)*swell;
        c+=V(6.6f,3.77f,2.21f)*ga((x-1.62f)/9.11f,(y-mouth-7.17f+.016f*x*x)/1.83f);
        c*=1-.25f*ga((x-11.1f)/5.7f,(y-mouth-11.87f)/2.33f);
        c*=1-.35f*gxy(u,y,26.4f,mouth,6.31f,4.53f);
        c*=1-.61f*gxy(x,y+.014f*x*x,-1.1f,336.67f,17.51f,5.49f);
        c*=1-.28f*gxy(x,y,.3f,339.6f,14.2f,3.73f);
        c*=1-.28f*smooth(324,352,y);
        c*=1-.48f*gxy(u,y,36,335,21,19);
        c+=V(8.2f,4.7f,3.1f)*gxy(x,y,-.58f,346,22.1f,5.81f);
        c+=V(3.4f,1.7f,1.2f)*gxy(x,y,-5.1f,283,48.1f,27.81f);
        c+=V(7.1f,3.8f,1.8f)*gxy(x,y,29,eye-5,17.4f,4.3f);
        c*=1-.09f*gxy(u,y,25.7f,306.1f,23,6.4f);
        c+=V(3.7f,2.1f,1.61f)*gxy(x,y,36,316,24,17);
        return vmax(V(.06f),c);
    }
#include "orbit.hpp"
    // A wide lock has a curved cut and a loose edge. Individual hairs travel over
    // the skin of the lock, separating into small irregular tips near the cut.
    void fringe(V a,V b,V c,V d,float width,float bend,V hue,U seed){
        RNG rng(seed);
        auto strand=[&](float s,float t,float jitter){
            float q=s*width;
            V p=bez(a,b,c,d,t);
            p.x+=q*(.59f+.44f*sinf(t*2.22f))+1.33f*sinf(7.1f*t+q*.19f);
            float wave=1.2f*cosf(5.7f*s)+1.32f*sinf(13.1f*s+.1f*seed)+.69f*sinf(31.2f*s+.31f*seed);
            float separation=sq(s)*smooth(.31f,.92f,t);
            p.x+=.61f*separation*sinf((seed%13)*.7f+s*1.79f);
            p.y+=(-s*s*13.2f+bend*s+wave*1.44f+jitter)*t*t*t;
            p.z+=s*s*9.3f+2.2f*cosf(6.3f*t+q*.13f)-5.5f*ga((t-.62f)/.23f);
            return anchor(p.x,p.y,p.z);
        };
        auto tint=[&](float s,float t){
            float shine=1.19f*ga((t-.39f-.16f*s)/.095f)+.21f*ga((t-.76f-.13f*s)/.061f);
            float satin=ga((s+.42f)/.48f,(t-.64f)/.34f);
            float twist=.83f+.17f*cosf(17.1f*s+2.1f*t+.31f*seed);
            float shadow=.47f+.53f*smooth(.98f,.51f,t);
            if(seed==242){
                // A broad sweep of cool window light on the rolled centre lock.
                float strip=ga((s-.053f+.23f*t)/.58f,(t-.64f)/.36f);
                float edge=ga((s-.69f+.061f*t)/.27f,(t-.58f)/.37f);
                return hue*(.47f+.34f*satin+shine*.43f)*twist+
                    V(16.4f,8.3f,4.2f)*(strip+.37f*edge)*(.69f+.33f*twist);
            }
            float light=(seed==252||seed==246||seed==240)?1.21f:1;
            return hue*((.21f+.81f*satin+shine*(.21f+.77f*ga((s+.71f)/.49f)))*twist)*shadow*light;
        };
        m.grid(42,42,[&](float u,float v){
            float s=u*2-1;
            return Node{strand(s,v,0),tint(s,v)};
        });
        for(int j=0;j<int(3*width+29);j++){
            float q=rng(-1.19f,1.16f),loose=rng(-.27f,.21f);
            float dr=rng(-6.2f,8.39f),r=rng(.11f,.39f),l=rng(.38f,1.74f);
            tube(24,4,[&](float t){
                return strand(q+loose*sinf(t*4.2f),t,dr)+V(0,0,-1.6f);
            },[&](float t){return r*(1-.73f*smooth(.7f,1,t));},
            [&](float t,V n){return tint(q,t)*(l*(.87f-.17f*n.z));});
        }
    }
    Passenger(){
        const V center=anchor(565,250,1440);
        float scale=center.z/F;
        auto local=[&](V p){
            // Unequal cheek pads and a shallow turn of the mandible.
            float jaw=ga((p.y-68)/32);
            p.x-=.59f*ga((p.y-19)/29)-.81f*jaw+4.57f*jaw*smooth(-9,-46,p.x);
            p.x+=.91f*ga((p.x-35)/19,(p.y+4)/16);
            p.x+=.11f*ga(p.x/23,(p.y-32)/13);
            p.y-=.91f*ga((p.y-94)/9);
            return center+rotateZ(rotateY(p,.004f),.021f)*scale;
        };
        constexpr int gx=412,gy=312;
        m.grid(gx,gy,[&](float u,float v){
            float a=(u*2-1)*PI,y=135+216*v;
            V p=skin(a,y);
            V n=norm(cross(skin(a,y+.47f)-skin(a,y-.47f),skin(a+.007f,y)-skin(a-.007f,y)));
            V tint=skinTone(p,n);
            V normal=rotateZ(rotateY(n,.004f),.021f);
            complexion.vertex(normal,p,tint);
            return Node{local(p),tint};
        });
        eyes(local);
        auto onFace=[&](float x,float y,float protrusion){
            float half=width(y)*(1+.041f*ga((y-267)/52));
            V p=skin(asinf(std::clamp(x/half,-.998f,.998f)),y);
            p.z-=protrusion;
            return local(p);
        };
        for(float side:{-1.f,1.f}){
            // Eyebrow emergence between the lengths of the fringe.
            RNG r(side>0?988:133);
            for(int k=0;k<39;++k){
                float t=(k+r())/39;
                float x=16+39*t,y=228.4f-4.49f*sinf(PI*t)+r(-1.62f,1.73f);
                V a=onFace(x*side,y,1.5f);
                V b=onFace((x+3.16f)*side,y-1.3f+r(-.72f,1.4f),1.6f);
                line(a,b,r(.21f,.51f),V(13,5,2)*r(.49f,1.61f));
            }
            // Small nostrils, tucked into the round alae under the columella.
            auto wing=[&](float t,float dy){
                float u=3.18f+11.79f*t;
                float y=291.35f-2.97f*sinf(PI*t)+dy+.31f*side;
                return onFace(.17f+side*u,y,1.82f);
            };
            tube(25,8,[&](float t){return wing(t,0);},
                [](float t){return .5f+1.74f*sinf(t*PI);},[](float,V){return V(9.8f,1.11f,.36f);});
            tube(25,8,[&](float t){return wing(t,2.11f);},
                [](float t){return .41f+.66f*sinf(t*PI);},[](float,V n){
                    return lit(V(36,16,7),n,V(.3f,-.62f,-.71f),.61f);
                });
            // An interrupted slim highlight along the edge of the nose wing.
            stroke(onFace(side*8.1f,280.7f,.93f),onFace(side*12.45f,277.2f,1.27f),
                  onFace(side*17.3f,280.4f,1.52f),onFace(side*16.2f,285,1.14f),
                  .63f,V(84,46,27),17,6);
        }
        // Mouth opening and damp lower-lip catchlight. The upper corners turn
        // asymmetrically downwards by less than a millimetre.
        tube(48,7,[&](float t){
            float x=(t-.5f)*55.46f;
            return onFace(x,lipLine(x)-.26f+.34f*cosf(t*6.42f),1.15f);
        },[](float t){return .13f+1.56f*sq(sinf(t*PI));},[](float,V){return V(15.47f,1.03f,.84f);});
        // The damp inner rim wraps under the left half of the upper lip.
        tube(32,6,[&](float t){
            float x=(t-.52f)*32.f;
            return onFace(x,lipLine(x)+2.33f-.0029f*x*x,1.03f);
        },[](float t){return .09f+.64f*sq(sinf(t*PI));},[](float,V n){
            return lit(V(43,12,8),n,V(-.22f,-.62f,-.68f),.61f);
        });
        stroke(onFace(-9.25f,322.5f,.84f),onFace(-4,324.8f,1.11f),
              onFace(3,324.3f,.9f),onFace(8.3f,322.4f,.72f),.42f,V(94,40,29));
        auto hair=[&](V a,V b,V c,V d,float thick,float taper,V hue,U seed,int steps=28){
            RNG rng(seed);
            auto centerline=[&](float t){return bez(a,b,c,d,t);};
            auto radius=[&](float t){return thick*(.78f+.22f*sinf(PI*t))*(1-taper*smooth(.67f,1.f,t));};
            tube(steps,18,centerline,radius,[&](float t,V n){
                float glint=.52f*ga((t-.3f)/.12f)+.79f*ga((t-.75f)/.19f);
                return hue*(.31f+.42f*sat(dot(n,V(-.38,-.49,-.82)))+.32f*glint);
            });
            int n=int(thick*1.65f+8);
            for(int k=0;k<n;++k){
                float q=rng(-1.6f,1.6f),lift=rng(.93,1.09);
                V axis(cosf(q+PI*.5f),0,-cosf(q));
                V col=hue*rng(.44f,1.86f);
                float width=rng(.29f,.96f);
                auto line=[&](float t){
                    return centerline(t)+axis*(radius(t)*lift)+V(1.4f*sinf(t*6+q*3.55f),0,.7f*cosf(9*t+q));
                };
                tube(steps,4,line,[&](float t){return width*(1-.82f*smooth(.77f,1.f,t));},[&](float t,V n){
                    return col*(.55f+.45f*sat(-n.z)+.44f*ga((t-.34f)/.09f)+.51f*ga((t-.71f)/.13f));
                });
            }
        };
        // The rim follows the side light from the opposite door. A mass of
        // under-hair occludes the neck, leaving a triangular lit opening.
        bulb(558,259,1515,89,121,83,V(4,2,1));
        bulb(528,347,1600,90,130,76,V(2,1,1));
        bulb(591,316,1590,55,117,52,V(2,1,1));
        bulb(477,344,1530,39,78,44,V(3,1,1));
        hair(anchor(501,177,1391),anchor(458,194,1374),anchor(438,339,1337),anchor(441,383,1306),9.1,.71,{9,5,2.4},4801);
        hair(anchor(514,179,1391),anchor(447,204,1372),anchor(438,303,1312),anchor(434,372,1301),5.61,.88,{8,4,1.9},4802);
        bulb(566,172,1450,63,34,29,V(3,2,1));
        bulb(561,190,1480,74,46,39,V(7,4,1),.08);
        bulb(566,127,1509,73,35,57,V(9,8,4),-.04);
        bulb(564,130,1423,73,31,35,V(4,4,2),.055);
        hair(anchor(529,161,1456),anchor(465,183,1452),anchor(450,328,1410),anchor(474,421,1350),22,.83,{6,4,1},101);
        hair(anchor(610,170,1465),anchor(641,239,1444),anchor(643,330,1418),anchor(627,430,1330),18,.85,{4,3,1},202);
        hair(anchor(528,170,1382),anchor(467,189,1372),anchor(455,346,1320),anchor(503,441,1324),17,.77,{5,3,1},303);
        hair(anchor(589,159,1390),anchor(657,194,1365),anchor(651,340,1347),anchor(603,410,1310),12,.65,{3,2,1},407);
        hair(anchor(523,176,1393),anchor(486,191,1373),anchor(442,301,1343),anchor(497,419,1311),11,.93,{6,4,2},609);
        hair(anchor(603,172,1375),anchor(653,232,1393),anchor(648,320,1340),anchor(613,409,1316),8,.77,{4,2,1},713);
        hair(anchor(513,160,1375),anchor(473,195,1361),anchor(420,351,1327),anchor(456,392,1304),7.15,.95,{18,12,5},333);
        hair(anchor(524,159,1396),anchor(449,178,1371),anchor(457,299,1354),anchor(430,367,1332),6.9,.93,{12,8,3},3604);
        hair(anchor(523,160,1398),anchor(444,182,1356),anchor(456,334,1336),anchor(438,379,1312),5.8,.89,{16,11,6},3605);
        hair(anchor(507,173,1382),anchor(464,204,1356),anchor(434,321,1337),anchor(452,369,1322),5.9,.88,{9,5,2},3606);
        hair(anchor(532,156,1392),anchor(461,184,1355),anchor(450,252,1347),anchor(435,335,1307),2.1,.92,{27,18,7},3607);
        hair(anchor(520,163,1395),anchor(463,212,1360),anchor(442,300,1341),anchor(439,354,1311),1.1,.93,{23,16,6},3608);
        hair(anchor(517,164,1393),anchor(451,189,1358),anchor(428,327,1344),anchor(447,366,1314),.8,.96,{29,22,9},3609);
        hair(anchor(638,262,1432),anchor(641,288,1430),anchor(653,316,1382),anchor(638,391,1333),8.7,.54,{17,10,7},341);
        hair(anchor(640,275,1425),anchor(646,306,1405),anchor(656,322,1360),anchor(641,382,1328),5.51,.71,{10,6,4},342);
        hair(anchor(508,165,1385),anchor(471,214,1371),anchor(450,371,1321),anchor(494,407,1294),1.21,.92,{25,19,10},339);
        hair(anchor(490,184,1382),anchor(476,228,1360),anchor(445,336,1334),anchor(479,410,1298),2.62,.96,{26,19,9},340);
        fringe({540,147,1360},{526,163,1345},{507,179,1323},{501,224,1327},10.3,-4.7f,{24,12,6.4},240);
        fringe({576,143,1362},{595,151,1342},{610,176,1329},{616,220,1335},11.2,6.3f,{24,14,8},243);
        fringe({544,146,1346},{513,154,1341},{514,210,1306},{536,227.1f,1299},15.01f,3.7f,{5,1,.7},241);
        fringe({552,143,1347},{534,175,1331},{508,193,1318},{519,224,1294},9.17f,-1.9f,{7.2f,3.2f,1.f},251);
        fringe({547,145,1345},{531,165,1324},{508,189,1301},{527,230,1295},3.92f,-3.61f,{13,5,2.7},255);
        fringe({553,145,1347},{539,161,1323},{516,197,1296},{541,232,1294},7.72f,-1.71f,{11,6,3},256);
        fringe({555,145,1349},{540,159,1326},{534,203,1307},{549,224,1293},6.24f,-4.1f,{6,2,1},257);
        fringe({546,146,1347},{527,165,1328},{518,192,1314},{517,218,1306},6.9f,1.21f,{17,8,5},252);
        fringe({574,145,1355},{581,162,1336},{614,191,1307},{585,234.4f,1291},13.74f,-5.9f,{4.1f,1,.71},245);
        fringe({579,146,1353},{592,161,1335},{619,187,1311},{604,226,1304},9.31f,-5.3f,{9,4,1.5},267);
        fringe({578,147,1352},{597,161,1337},{617,186,1301},{599,233,1289},4.47f,-2.1f,{7,3,2},269);
        fringe({579,148,1357},{598,155,1341},{614,194,1299},{607,220,1291},4.3f,-4.2f,{16,7,3},270);
        fringe({567,147,1354},{575,171,1332},{580,204,1302},{582,231,1301},7.79f,-1.1f,{6,2,1.1},268);
        fringe({574,146,1359},{589,161,1331},{588,192,1321},{612,223,1299},10.1,2.4,{27,16,8.6},246);
        fringe({578,151,1363},{564,166,1341},{563,200,1311},{580,229,1302},11.2,2.9,{5,2,1},247);
        fringe({553,146,1349},{531,174,1324},{553,201,1296},{562,222,1284},15.61,1.31f,{16,8,3},242);
        fringe({541,145,1341},{529,164,1316},{546,212,1298},{541,230,1295},5.11f,-1.3f,{5,2,.5},253);
        fringe({557,146,1342},{541,184,1321},{561,213,1299},{564,218,1301},5.4f,2.1f,{9,4,1},254);
        // Loose strands break the cut line of the fringe. Each group has its
        // own turn around the bun and an individual, slightly separated tip.
        RNG wispy(57429);
        for(int j=0;j<154;j++){
            int group=j%4;
            float sign=group<2?-1.f:1.f;
            float off=wispy(-7.3f,7.1f);
            float root=562.f+sign*wispy(5.f,17.f);
            float end=group==0?510.f:group==1?540.f:group==2?585.f:608.f;
            float tip=group==0?224.f:group==1?231.f:group==2?234.5f:225.f;
            V a=anchor(root,145.f+wispy(-3.1f,1.7f),1325);
            V b=anchor(root+sign*22+off,174+wispy(-4,3),1311);
            V c=anchor(end+off+sign*13.7f,208+wispy(-7.1f,8.1f),1288);
            V d=anchor(end+off,tip+wispy(-6.1f,6.31f)-.063f*off*off,1291);
            float r=wispy(.063f,.32f);
            V col=V(12,5.9f,2.4f)*wispy(.15f,1.4f);
            tube(16,4,[&](float t){return bez(a,b,c,d,t)+X*(.59f*sinf(5.67f*t+off));},
               [&](float t){return r*(1-.78f*sq(t));},[&](float t,V n){
                   return col*(.51f+.23f*sat(-n.z)+.85f*ga((t-.7f-.02f*off)/.095f));
               });
        }
        // A few strays lift from the band and cross the temple. The broad
        // side is broken by a reflected streak and a narrower dark lock.
        hair(anchor(523,173,1368),anchor(484,200,1324),anchor(456,281,1291),anchor(478,390,1270),3.1,.87,{2,1,.4},4921);
        hair(anchor(514,174,1368),anchor(468,195,1318),anchor(465,307,1290),anchor(450,359,1269),2.6,.93,{23,14,7},4922);
        hair(anchor(493,213,1365),anchor(484,247,1328),anchor(463,318,1291),anchor(473,396,1274),3.2,.94,{4,2,.8},4923);
        for(int j=0;j<107;j++){
            float g=wispy(-1,1),h=wispy(-1,1);
            float endY=226.f+3.62f*g+wispy(-4.3f,4.8f)-4.7f*sq(h);
            V a=anchor(542+g*12,155+g*3,1311);
            V b=anchor(514+18*h,173+13*g,1302);
            V c=anchor(509+16*h,210+3*g,1281);
            V d=anchor(524+17*h,endY,1282);
            float r=wispy(.073f,.347f);
            V color=V(8.4f,3.3f,1.2f)*wispy(.11f,1.48f);
            tube(21,4,[&](float t){return bez(a,b,c,d,t)+X*.63f*sinf(t*4.39f+g*3);},
                [&](float t){return r*(1-.91f*sq(t));},[&](float t,V n){
                    return color*(.81f-.18f*n.z+.63f*ga((t-.7f-.1f*g)/.16f));
                });
        }
        for(int j=0;j<87;j++){
            float p=wispy(-1,1),g=wispy(-1,1);
            V a=anchor(511+4*p,164+13*g,1329);
            V b=anchor(463+10*g,207+p*7,1313);
            V c=anchor(455+12*g,307+p*23,1276);
            V d=anchor(450+13*p,357+32*g,1267);
            float r=wispy(.074f,.4f);
            V tint=V(18,12,6)*wispy(.26f,1.34f);
            tube(28,4,[&](float t){return bez(a,b,c,d,t)+X*1.51f*sinf(t*8.16f+g);},
                [&](float t){return r*(1-.86f*sq(t));},[&](float t,V n){
                    return tint*(.51f-.17f*n.z+1.26f*ga((t-.73f-.1f*g)/.143f));
                });
        }
        for(int k=0;k<77;k++){
            float u=wispy(-.9f,.82f);
            V p(561+61*u,104+18*u*u,1373);
            V q(609+32*u,109+4*u*u,1375);
            V r(616+4*u,145+14*u,1368);
            V s(558+64*u,148-9*u*u,1364);
            V col=V(11,8,4)*wispy(.23f,1.45f);
            stroke(anchor(p.x,p.y,p.z),anchor(q.x,q.y,q.z),anchor(r.x,r.y,r.z),anchor(s.x,s.y,s.z),wispy(.13f,.47f),col,17,4);
        }
        // Isolated escaped hairs cast thin, broken arcs across the temples.
        RNG wisps(6831);
        for(int s:{-1,1})for(int i=0;i<20;++i){
            float x0=563+s*wisps(42,56),x1=563+s*wisps(67,80);
            float y0=wisps(158,197),y1=wisps(246,329);
            V a=anchor(x0,y0,1335),b=anchor(x1+s*13,y0+18,1315);
            V c=anchor(x1-s*1.5f,y1-19,1295),d=anchor(x1+s*wisps(-9,4),y1,1289);
            stroke(a,b,c,d,wisps(.105f,.28f),V(12,8,4)*wisps(.51f,1.76f),22,4);
        }
        // Exposed throat under the jaw and a black coat with layered lapels.
        m.grid(82,69,[&](float u,float v){
            float a=u*PI*2;
            float x=563-36*v+sinf(a)*(37.44f+18*sq(v));
            float y=315+150*v;
            float tendon=ga((x-519-30*v)/6,(y-398)/44)+ga((x-598+47*v)/5,(y-401)/38);
            float hollow=ga((x-557+20*v)/11,(y-420)/15);
            float z=1500-54*cosf(a)-5.67f*tendon+4.11f*hollow;
            float k=smooth(350,413,y)*(.87f+.13f*cosf(a-.36f));
            k*=1-.35f*smooth(435,466,y);
            k*=.85f+.19f*ga((x-542)/29)-.42f*ga((x-582)/13);
            k*=1-.43f*ga((x-546)/31,(y-457)/20);
            k*=1-.21f*ga((x-546-6*sin(y*.09f))/42,(y-366)/4.8f);
            k*=1-.29f*ga((x-519)/17,(y-391)/26);
            k*=1-.32f*ga((x-556)/19,(y-441)/5);
            V c=V(4.3f,1.51f,.3f)+V(40,24,15)*k;
            c+=V(3.88f,1.89f,.82f)*(tendon-hollow);
            c+=V(2.65f,1.8f,1.12f)*(noise(x*.14f,y*.16f)-.51f);
            return Node{anchor(x,y,z),c};
        });
        bulb(501,400,1478,24,56,34,V(7,4,3),.31f);
        hair(anchor(495,319,1379),anchor(529,365,1360),anchor(478,372,1332),anchor(520,428,1321),11.4,.95,{3,2,1},3367);
        hair(anchor(498,325,1392),anchor(531,373,1369),anchor(485,382,1336),anchor(518,420,1324),6.8,.91,{4,2.3,1},3369);
        hair(anchor(626,304,1448),anchor(599,351,1430),anchor(565,364,1413),anchor(579,404,1394),8.7,.96,{4,2,1},3373);
        hair(anchor(625,315,1438),anchor(604,366,1420),anchor(592,395,1399),anchor(568,442,1356),4.4,.87,{5,3,1},3377);
        hair(anchor(474,330,1361),anchor(481,377,1361),anchor(473,426,1327),anchor(522,442,1304),8.8,.94,{8,5,3},335);
        hair(anchor(475,364,1361),anchor(489,398,1361),anchor(482,431,1327),anchor(527,455,1304),4.3,.92,{10,7,2},336);
        bulb(415,490,1515,99,115,103,V(3,2,3),.35f);
        m.grid(61,50,[&](float u,float v){
            float x=588+89*u+13*v+3.2f*cosf(7*v)*u;
            float y=383+22*u+169*v+4.7f*sq(u)+2.1f*sinf(4.5f*u);
            float z=1387-34*v+11*sinf(u*5+14*v)+5.6f*cosf(16*u+6*v);
            float fold=.61f+.17f*sinf(13*u+5*v)+.21f*sinf(23*u+9*v);
            V col=V(.92f,1.5f,2.73f)*(fold*(1.42f-.86f*v));
            col+=V(2.52f,2.13f,2.11f)*ga((u-.87f+.04f*v)/.03f);
            return Node{anchor(x,y,z),col};
        });
        // Overlapping folds of the turned collar close over the clavicle.
        m.grid(65,32,[&](float u,float v){
            float x=471+139*u+3*sinf(13*u+4*v);
            float y=414+37*ga((u-.41f)/.38f)+7*ga((u-.32f)/.136f)+v*52+2.57f*sinf(12.6f*u);
            float z=1360-25*v+10*sin(14*u+3*v);
            V col=V(2.6f,1.86f,1.65f)*(.71f+.31f*sin(19*u+7.1f*v));
            col+=V(2.11f,1.77f,1.63f)*ga((v-.08f)/.07f);
            return Node{anchor(x,y,z),col};
        });
        bulb(601,521,1520,87,138,93,V(2,2,4),-.25f);
        bulb(495,641,1495,194,187,105,V(3,2,3));
        bulb(351,628,1480,87,192,72,V(5,4,5),.165f);
        stroke(anchor(447,379,1440),anchor(453,438,1435),anchor(468,471,1440),anchor(511,519,1433),35,V(4,3,2));
        stroke(anchor(624,392,1455),anchor(614,412,1454),anchor(540,480,1422),anchor(528,524,1439),27,V(2,2,3));
        wireStart=m.vertices.size();
        stroke(anchor(616,309,1281),anchor(603,349,1274),anchor(609,425,1265),anchor(557,404,1263),.75,V(89,84,83),42);
        stroke(anchor(557,404,1263),anchor(535,394,1262),anchor(521,397,1262),anchor(507,402,1260),.63,V(67,62,54),27);
        complexion.prepare(m,center,gx,gy);
    }
};
