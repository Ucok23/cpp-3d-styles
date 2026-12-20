#pragma once
// Nested inside the passenger rig. Every eye, lid margin, lash and brow
// vertex has independent motion relative to the moving skull.
struct EyeControls{
    float blink,lookX,lookY,upper;
    EyeControls(float f){
        blink=0;
        for(float t:{65.f,114.f,152.f,228.f}){
            float s=f-t;
            blink+=ga(s/(s<0?1.04f:1.67f));
        }
        // A small tracking adjustment on the screen. The upper lids remain
        // low through the entire central appearance of the carriage.
        lookX=through(f,{{0,.4},{55,-1.2},{115,-.8},{124,-1.49},{126,-.51},{129,.53},{131,.71},{133,-1.11},{137,-1.29},{143,-.57},{160,.42},{229,-1.3},{255,-.9}});
        lookY=through(f,{{0,.1},{87,.8},{113,.35},{123,.21},{126,.66},{130,.19},{133,.84},{137,1.14},{159,.42},{205,.29},{255,.14}});
        upper=through(f,{{0,.1},{40,.2},{121,.81},{125,.18},{127,-.01},{130,-.31},{132,-.09},{136,.51},{139,.88},{200,.22},{255,.03}});
        // A short refixation on the lower right of the device. The upper lid
        // settles several frames later, with the lower lid almost stationary.
        float read=smooth(121,126,f)*smooth(143,136,f);
        float flick=smooth(127.36f,129.12f,f)-smooth(131.37f,133.5f,f);
        lookX+=2.14f*read+1.19f*flick;
        lookY+=(2.37f-.34f*flick)*read;
        upper+=1.49f*read+.57f*smooth(128,131,f)*smooth(136,133,f);
    }
};
struct EyeKnot{
    V motion;
    float u=0,y=0,side=0,wet=0,lid=0;
};
size_t eyeStart=0;
vector<EyeKnot> knots;
template<class Pose>
void eyes(const Pose& local){
    eyeStart=m.vertices.size();
    auto surface=[&](float x,float y,float protrusion){
        float half=width(y)*(1+.041f*ga((y-267)/52));
        V p=skin(asinf(std::clamp(x/half,-.999f,.999f)),y);p.z-=protrusion;
        return local(p);
    };
    auto bind=[&](V p,V tint,V close,float u,float y,float side,float wet=0,float lid=0){
        knots.push_back({close,u,y,side,wet,lid});return m.add(p,tint);
    };
    for(float side:{-1.f,1.f}){
        bool far=side>0;
        float center=far?35.18f:34.05f;
        float half=far?19.57f:19.62f;
        auto opening=[](float t){return sat(4*t*(1-t));};
        auto top=[&](float t){
            float off=(far?.83f:.72f)-.19f*cosf(t*PI)+.39f*sinf(2*PI*t);
            float ridge=ga((t-.29f)/.22f);
            return off-(far?3.47f:3.88f)*std::pow(opening(t),1.36f)-.52f*ridge;
        };
        auto low=[&](float t){
            return (far?4.69f:5.37f)*std::pow(opening(t),1.28f)+.68f-.36f*sinf(t*2*PI);
        };
        auto surfaceAt=[&](float t,float y,float add){
            float u=center+(t*2-1)*half,yy=eyeAxis(u,side)+y;
            float spherical=3.8f*opening(t)*ga((y+.7f)/11.f);
            return surface(u*side,yy,1.58f+spherical+add);
        };
        constexpr int h=26,w=74;
        for(int j=0;j<=h;++j)for(int i=0;i<=w;i++){
            float t=float(i)/w,v=float(j)/h;
            float u=center+(2*t-1)*half,y=mix(top(t),low(t),v);
            V p=surfaceAt(t,y,0);
            float height=low(t)-top(t);
            float k=.15f+.85f*sat(opening(t)*2.8f);
            float corners=.47f*ga((t-.14f)/.11f)+.34f*ga((t-.88f)/.11f);
            float shade=.24f+.58f*smooth(.18f,.78f,v);
            V sclera=mix(V(34,15,10),V(19,7,3),corners)*shade*k;
            sclera+=V(6,3,2)*ga((v-.71f)/.19f)*smooth(.991f,.61f,t);
            sclera+=V(11,4,5)*ga((t-.28f)/.081f,(v-.83f)/.12f);
            sclera+=V(6,5,4)*ga((t-.76f)/.081f,(v-.81f)/.14f);
            V q=V(0,height*(.71f-v)*1.23f,-.36f);
            U at=bind(p,sclera,q,u,y,side,1,1-v);
            if(j&&i)m.quad(at-w-2,at-w-1,at,at-1);
        }
        // A curved rim on either side of the tear meniscus. The outer control
        // rings sit just below the surrounding skin and the inner rings wrap
        // around the cornea. The cut of the upper lid differs between eyes.
        for(bool upper:{false,true}){
            constexpr int h=16;
            for(int j=0;j<=h;++j)for(int i=0;i<=w;i++){
                float t=float(i)/w,v=float(j)/h;
                float u=center+(2*t-1)*half;
                float bump=opening(t);
                float base=upper?top(t):low(t);
                float y=base+(upper?-1:1)*v*(upper?7.53f:4.72f)*(.61f+.41f*bump);
                float protrusion=1.38f+.42f*sinf(PI*v)-6.98f*sq(v);
                V p=surfaceAt(t,y,protrusion);
                float height=low(t)-top(t);
                float closure=height*(upper?.72f:-.29f)*1.23f*(1-v);
                V shadow=upper?V(9.1f,3.7f,1.38f):V(10.4f,3.57f,1.21f);
                V hue=upper?V(58,32,17):V(53,26,15);
                float rim=upper?ga((v-.37f)/.13f):ga((v-.25f)/.12f);
                float occlude=ga((v-.7f)/.16f)*bump;
                hue=mix(shadow,hue,smooth(.05f,.73f,v));
                hue+=V(16,9,5)*(rim*bump);
                if(upper){
                    hue+=V(25,14,7)*(smooth(.09f,.66f,v)*ga((t-.69f)/.26f));
                    hue+=V(13.4f,7.5f,4.3f)*ga((t-.36f)/.23f,(v-.51f)/.18f);
                }else{
                    hue+=V(8.1f,5.5f,2.7f)*ga((t-.24f)/.18f,(v-.43f)/.14f);
                }
                hue*=1-.32f*occlude;
                hue*=.68f+.32f*bump;
                U at=bind(p,hue,{0,closure,-(1-v)*.89f},u,y,side,0,upper?1-v:0);
                if(j&&i)m.quad(at-w-2,at-w-1,at,at-1);
            }
        }
        // Fluid line and root of the upper eyelashes.
        for(int edge=0;edge<3;++edge){
            for(int i=0;i<=w;i++){
                float t=float(i)/w,u=center+(2*t-1)*half;
                float base=edge==0?top(t):low(t)+(edge==2?1.18f:-.33f);
                float radius=(.11f+.95f*opening(t))*(edge==0?1.24f:edge==1?.57f:.31f);
                V p=surfaceAt(t,base,1.74f);
                float closure=(low(t)-top(t))*(edge==0?.72f:-.29f)*1.23f;
                for(int j=0;j<=6;j++){
                    float a=j*PI/3.f;
                    V n=V(0,sinf(a),cosf(a));
                    V col=edge==0?V(2,.3f,.11f):edge==1?V(8,2,1):V(31,17,8);
                    if(edge==2)col+=V(19,16,10)*(ga((u-27)/6)*sat(-n.z));
                    U at=bind(p+n*radius,col,{0,closure,-.77f},u,base,side,0,edge==0?1:0);
                    if(j&&i)m.quad(at-8,at-7,at,at-1);
                }
            }
        }
        RNG r(far?1712:8341);
        for(int k=0;k<86;++k){
            float t=(k+r())/86.f;
            float u=center+(2*t-1)*half;
            float base=top(t);
            float longness=r(1.4f,4.1f)*(.48f+.65f*t);
            float taper=r(.105f,.32f);
            V p=surfaceAt(t,base+.08f,1.73f),bend(side*(.13f+.76f*t),r(-.5,.38),-.69f);
            float closure=(low(t)-base)*.72f*1.23f;
            V tint=V(4,1,.47f)*r(.48f,1.9f);
            for(int j=0;j<=6;j++)for(int i=0;i<2;i++){
                float s=j/6.f;
                V q=p+bend*(s*longness)-Y*(sq(s)*.96f)+Y*((i*2-1)*taper*(1-.79f*s));
                U at=bind(q,tint,V(0,closure+s*.77f,-.78f),u,base,side,0,1);
                if(i&&j)m.quad(at-3,at-2,at,at-1);
            }
        }
    }
    if(eyeStart+knots.size()!=m.vertices.size())std::abort();
}
void poseEye(size_t index,Node& n,const EyeControls& ctl)const{
    const EyeKnot& e=knots[index-eyeStart];
    n.p+=e.motion*ctl.blink+Y*(e.lid*ctl.upper);
    if(e.wet>0){
        float u=e.u-(32.41f+e.side*(ctl.lookX+.89f));
        float y=e.y-3.84f-ctl.lookY;
        float r=sqrtf(sq(u*.98f)+sq(y*1.27f));
        float iris=smooth(11.17f,9.41f,r);
        float ring=ga((r-8.14f)/.95f);
        float pupil=smooth(7.14f,5.88f,r);
        float fibers=sinf(atan2f(y,u)*48+2*sinf(u*3)+r*2.17f);
        V pigment=V(7.5f,2.9f,1.56f)*(.81f+.21f*fibers-.36f*ring);
        pigment=mix(pigment,V(.54f,.13f,.06f),pupil);
        n.c=mix(n.c,pigment,iris);
        // The curved cornea sees two thin light strips and a bright window.
        float glint=ga((u-e.side*3.17f)/1.13f,(y+2.74f)/.72f);
        float dot=ga((u-e.side*5.48f)/.63f,(y+3.18f)/.59f);
        float scale=e.side<0?.39f:.25f;
        float streak=ga((u+1.f)/4.64f,(y+2.73f-.049f*u)/.34f);
        float light=ga((u+e.side*5.61f)/1.37f,(y+.3f)/2.92f);
        n.c*=.67f;
        n.c+=V(80,64,41)*glint*scale+V(36,28,19)*dot*scale+V(6,4,3)*streak+V(6,4,2)*light;
        n.c*=1-.8f*ctl.blink;
    }
}
