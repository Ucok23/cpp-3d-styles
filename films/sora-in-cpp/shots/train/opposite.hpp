#pragma once
// The sky through the opposite train doors. A ray is already in carriage
// coordinates at this point. Outside the opposite pane it crosses a shallow
// field of electricity lines and sunlit buildings on the other side of the
// railway. The atmospheric scatter between the train and that distant row
// makes its silhouette much fainter than the nearer side of the district.
struct Opposite{
    float offX,offY,slope,track,horizon,farScale,arm;
    explicit Opposite(const Shot& s,float x,float y):
        offX(x),offY(y),slope(.049f+(s.skyRoll-.055f)*.78f),
        track(s.eyeX),horizon(278.4f+2.3f*sinf(s.f*.041f)+.46f*(s.horizon-303.f)),
        farScale(.85f+.15f*s.field),arm(smooth(121,127,s.f)*smooth(140,134,s.f)){}
    V sky(float x,float y,V tint)const{
        // The two doors are not coplanar. A shallow shift in the glass
        // changes the apparent elevation and position of the far ridge.
        float side=smooth(503.f,589.f,x);
        float u=(x-offX-513)/1160.f;
        float v=(y-offY-horizon-slope*(x-402)-4.3f*side)/1160.f;
        float bend=.00113f*sinf(x*.053f+y*.017f)+.00038f*sinf(x*.13f+y*.048f);
        u+=bend+.00187f*side;
        v+=.37f*bend;
        // The mirror exchanges left and right. Use the same eye translation
        // as the street and the actual depth of each group, in metres.
        auto distance=[&](float z){return track-u*z/farScale;};
        float X=distance(137.f);
        float h=8.56f-v*137.f/farScale;
        float air=fbm(X*.044f+17.19f,h*.79f,4);
        float cloud=noise(X*.036f+4.8f,h*.19f);
        V c=tint;
        c+=V(33,26,23)*((air-.486f)*(.63f+cloud));
        c+=V(26,26,18)*ga((h-11.8f-.071f*X)/.97f)*(cloud-.28f);
        c-=V(18,9,7)*ga((h-7.21f-.027f*X)/.51f);
        // The paired drop wires hang from independent catenaries. Strands
        // with different directions catch different patches of white sky.
        for(int i=0;i<2;i++){
            float z=i?46.3f:58.7f;
            float p=distance(z)-7.6f*i;
            float spacing=i?24.f:18.51f;
            float s=fract(p/spacing);
            float sag=(.22f+.13f*i)*(4*s*(1-s));
            float shoulder=(i?.55f:-.61f);
            float dy=(v*z+shoulder-sag)*1160.f/z;
            float gleam=sat(.09f+.87f*noise(p*.21f,.39f+i));
            float strike=ga(dy/1.16f)+.47f*ga((dy-3.05f)/.91f);
            c-=V(35,33,28)*(strike*gleam);
            c+=V(14,13,10)*ga((dy+2.33f)/1.12f);
            float post=ga((min(s,1.f-s)*spacing)/.132f);
            c-=V(23,27,19)*(post*smooth(-4,19,dy));
        }
        // Hazy roof ridges behind the wires. The occluded lower street is
        // never visible because the sill stands well above the horizon.
        float xRoad=distance(156.f)+34.f;
        float a=xRoad/4.68f;
        float span=fract(a);
        U lot=U(int(floorf(a)));
        float cornice=6.38f+1.59f*rnd(lot*97);
        float roof=rnd(lot+731)>.63f?.71f-.73f*fabsf(2*span-1):.097f;
        float hRoad=8.56f-156.f*v/farScale;
        float edge=smooth(cornice+roof+.21f,cornice+roof-.23f,hRoad);
        float shade=ga((hRoad-cornice)/.17f);
        float line=smooth(.15f,.34f,abs(fract(3*span)-.5f))*ga((hRoad-cornice+.77f)/.41f);
        V cast=V(38,34,21)*(.19f+.27f*rnd(lot)+.31f*shade+.21f*line);
        c-=cast*edge*smooth(.106f,.019f,v);
        float diffuse=smooth(.081f,-.07f,v);
        c+=V(4,9,7)*diffuse;
        return mix(tint,c,.8f-.13f*arm);
    }
    void expose(Raster& aperture)const{
        for(int y=154;y<585;y++)for(int x=158;x<951;x++){
            float code=aperture.finish(x,y);
            if(code<-.51f&&code>-1.46f)
                aperture.rgb(x,y)=sky(x+.5f,y+.5f,aperture.rgb(x,y));
        }
    }
};
