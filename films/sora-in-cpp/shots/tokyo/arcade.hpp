#pragma once
// The exterior is laid out as pairs of granite faces meeting at reveals.
// Negative offsets are the two end bays seen before the arrow sign.
struct Arcade {
    const District& l;
    float x,h,z0,ratio,drop,gap,scale,tilt,lens;bool close;
    explicit Arcade(const District& l):l(l),x(l.banner),h(l.bottom),close(l.close){
        float q=l.time;
        if(close){
            scale=.884f+.1f*smooth(42,49,q)-.13f*smooth(52,54,q);
            gap=1.f+.129f*smooth(51.71f,53.31f,q)-.063f*smooth(54,58,q);
            z0=51.f-23.f*smooth(52,53.4f,q);
            ratio=.142f-.068f*smooth(52,53.6f,q);
            drop=13.1f;tilt=.543f;lens=1.04f;
        }else{
            scale=clamp(.97f+.055f*(33.f-q),.851f,1.91f);
            gap=clamp(1.f+.084f*(33.4f-q)-.09f*g((q-28.7f)/1.7f),.79f,2.68f);
            z0=43.6f+24.f*smooth(34,22,q);
            ratio=.135f;
            drop=22*scale;tilt=.614f;lens=1;
        }
    }
    float at(int j)const{
        static constexpr float near[]={-99,-58,-32,16,56,93,141,207,275,368,548,771,1043,1511};
        static constexpr float far[]={-142,-119,-65,14,28,94,144,179,229,312,417,557,757,1030};
        float offset=close?far[j]:near[j];
        if(!close&&j<3)offset*=mix(1.f,.34f,smooth(26,16,l.time));
        return x+gap*offset;
    }
    float width(int j)const{
        static constexpr float near[]={17,19,30,36,35,48,32,58,21,133,137,171,206};
        static constexpr float far[]={18,19,34,11,48,41,22,33,21,55,104,111,144};
        return min((close?far[j]:near[j])*scale,(at(j+1)-at(j))*.927f);
    }
    float z(float a)const{return z0+max(-143.f,a-x)*ratio;}
    float canopy(float a)const{return h-drop-(a-x)*tilt;}
    float floor(float a)const{return l.sky+1.11f*z(a);}
    float handle(int j)const{return at(j)-9.7f*scale;}
};
