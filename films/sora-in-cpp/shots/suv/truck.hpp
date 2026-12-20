#pragma once
#include "rear_glass.hpp"
inline float height(float x,float s);

// All body dimensions are in metres in a frame whose origin is the centre
// of the back door seam. The suspension offset is removed while modelling.
enum Part {EMPTY=0,BRUSH=1,EARTH=2,SAGE=3,FIR=4,SHADOW=5,SCHIST=6,QUARTZ,RUST,GRANITE,CHALK,PAINT=11,ROOF,TRIM,TYRE,TREAD,BAR,SEAM,BADGE,OPAQUE,GLASS,CENTREGLASS,CHROME,STEEL,RIM,PANEL,PLASTIC,LENS,AMBER,RED,BURGUNDY,BRIGHT,ALLOY,CASE,CASETOP,SMOKE,PLATE,DIRT,GRILLE,SILVERLIP,HUB,FLANGE,RECESS,BRASS,THREAD,CASECATCH,CRATE,FRAME};
struct Truck {
    const Shot& sh;
    Buffer& buf;
    Buffer shade,shell;
    float lx,lz;
    Space rig;
    RearGlass cabin;
    Truck(Shot const& shot,Buffer& buffer):sh(shot),buf(buffer),shade(872,872),lx(sh.sun.x/sh.sun.y),lz(sh.sun.z/sh.sun.y),cabin(shot){
        rig=sh.body;
        rig.origin-=rig.y*sh.JH;
    }
    V shadowPixel(V q)const{
        return {(q.x-q.y*lx+3.7f)*116,(q.z-q.y*lz+2.30f)*116,q.y+1};
    }
    float visibility(V q,float bias=.032f,Buffer const* map=nullptr)const{
        V p=shadowPixel(q);
        Buffer const& pass=map?*map:shade;
        float a=p.x-.5f,b=p.y-.5f;
        if(a<0||b<0||a>=shade.w-1||b>=shade.h-1)return 1;
        int x=int(a),y=int(b);
        auto t=&pass.pix[y*shade.w+x];
        auto light=[&](int i){return step(-.012f,.008f,p.z+bias-t[i].iz);};
        return mix(mix(light(0),light(1),a-x),mix(light(shade.w),light(shade.w+1),a-x),b-y);
    }
    // The load rack is fine enough to partially obscure the sun. Integrate
    // the solid body and the smaller moving penumbra of the wire separately.
    // The rack still casts a sharp contact shadow on the nearby roof.
    float penumbra(V q)const{
        V p=shadowPixel(q);
        if(p.x<0||p.x>=shade.w-2||p.y<0||p.y>=shade.h-2)return 1.f;
        V delta=q-V(-.96f,0,1.31f);
        if(fabsf(delta.x)>2.27f||fabsf(delta.z)>3.94f)return 1.f;
        float main=visibility(q,.019f,&shell)*2.f,bars=0.f;
        constexpr float radius=.0172f;
        for(int k=0;k<8;++k){
            float theta=tau*k*.125f;
            V off(cosf(theta),0,sinf(theta));
            main+=visibility(q+off*radius,.019f,&shell);
            bars+=visibility(q+off*(.037f+.009f*(k&1)),.021f);
        }
        float body=step(.021f,.961f,main*.1f);
        float fringe=.865f+.135f*bars*.125f;
        return body*fringe;
    }
    void triangle(V a,V b,V c,V an,V bn,V cn,int mat){
        V a3=rig.at(a),b3=rig.at(b),c3=rig.at(c);
        V p=shadowPixel(sh.track.from(a3)),q=shadowPixel(sh.track.from(b3)),r=shadowPixel(sh.track.from(c3));
        shade.projected({p,{}},{q,{}},{r,{}},1,true);
        if(!mat)return;
        buf.triangle(sh.cam,{sh.cam.from(a3),an},{sh.cam.from(b3),bn},{sh.cam.from(c3),cn},mat);
    }
    void quad(V a,V b,V c,V d,V n1,V n2,V n3,V n4,int mat){
        triangle(a,b,c,n1,n2,n3,mat);triangle(c,d,a,n3,n4,n1,mat);
    }
    void quad(V a,V b,V c,V d,int mat){
        V n=unit(cross(b-a,d-a));quad(a,b,c,d,n,n,n,n,mat);
    }
    void rect(V p,V u,V v,int mat){
        quad(p-u-v,p+u-v,p+u+v,p-u+v,mat);
    }
    void block(V p,V u,V v,V w,int mat){
        for(int t:{-1,1}){
            rect(p+w*t,u,v,mat);rect(p+u*t,w,v,mat);rect(p+v*t,u,w,mat);
        }
    }
    void box(V p,V size,int mat){
        block(p,X*(size.x*.5f),Y*(size.y*.5f),Z*(size.z*.5f),mat);
    }
    // Bevel the rear fixtures as a series of rounded rectangle sections.
    void round(V p,V u,V v,float radius,float bevel,int mat,int seg=4){
        V r=unit(u),t=unit(v),n=-unit(cross(r,t));
        float w=len(u),h=len(v);
        radius=min(radius,min(w,h));
        V A,B,N;
        for(int k=0;k<=4*(seg+1);k++){
            int j=(k/(seg+1))%4;
            float a=(j+(k%(seg+1))/float(seg))*pi*.5f;
            V z=r*cosf(a)+t*sinf(a);
            V centre=p+r*((j==0||j==3)?w-radius:radius-w)+t*((j<=1)?h-radius:radius-h);
            V P=centre+z*radius,Q=P+(n-z)*bevel;
            if(k){
                triangle(p+n*bevel,B,Q,n,n,n,mat);
                if(bevel>0)quad(A,P,Q,B,N,z,n,n,mat);
            }
            A=P;B=Q;N=z;
        }
    }
    void panel(float x,float y,float z,float w,float h,float radius,float bevel,int m){
        round({x,y,z},X*(w*.5f),Y*(h*.5f),radius,bevel,m);
    }
    void tube(V a,V b,float ra,float rb,int mat,int sides=7,bool caps=true){
        V d=unit(b-a),u=perp(d),v=cross(d,u),L=u;
        for(int j=1;j<=sides;j++){
            float ang=tau*j/sides;
            V R=u*cosf(ang)+v*sinf(ang);
            quad(a+L*ra,b+L*rb,b+R*rb,a+R*ra,L,L,R,R,mat);
            if(caps){
                triangle(a,a+L*ra,a+R*ra,-d,-d,-d,mat);
                triangle(b,b+L*rb,b+R*rb,d,d,d,mat);
            }
            L=R;
        }
    }
    void rod(V a,V b,float r,int mat=BAR,int sides=7){tube(a,b,r,r,mat,sides);}
    void path(std::initializer_list<V> p,float r,int mat=BAR){
        for(auto i=p.begin()+1;i!=p.end();++i)rod(*(i-1),*i,r,mat);
    }
    void bolt(V p,float r,int mat,V axis=-Z,float h=.008f,int sides=12){
        tube(p,p+axis*h,r,r*.94f,mat,sides);
    }
    void rim(V p,V u,V v,V n,float a,float b,float za,float zb,int mat,int sides=36){
        V L=u;float dr=b-a,dz=zb-za;
        for(int j=1;j<=sides;j++){
            float an=tau*j/sides;V R=u*cosf(an)+v*sinf(an);
            V nl=unit(n*dr-L*dz),nr=unit(n*dr-R*dz);
            quad(p+n*za+L*a,p+n*zb+L*b,p+n*zb+R*b,p+n*za+R*a,nl,nl,nr,nr,mat);
            L=R;
        }
    }
    void wheel(V p,bool spare,int side=1,float steer=0){
        Basis wheelFrame=Basis{}.yaw(steer);
        V n=spare?unit(V(0,.087f,-1)):wheelFrame.x*side;
        V u=spare?X:wheelFrame.z,v=spare?unit(V(0,1,.087f)):Y;
        float angle=spare?-.23f:-sh.s/.39f;
        float k=spare?.994f:.983f;
        auto band=[&](float r1,float r2,float y1,float y2,int m){
            rim(p,u,v,n,r1*k,r2*k,y1,y2,m,spare?64:36);
        };
        band(.217f,.242f,.123f,.128f,TYRE);
        band(.242f,.252f,.128f,.124f,TYRE);
        band(.252f,.261f,.124f,.129f,TYRE);
        band(.261f,.279f,.129f,.128f,TYRE);
        band(.279f,.321f,.128f,.125f,TYRE);
        band(.321f,.335f,.125f,.126f,TYRE);
        band(.335f,.34f,.126f,.125f,TYRE);
        band(.34f,.367f,.125f,.115f,TYRE);
        band(.367f,.386f,.115f,.095f,TREAD);
        band(.386f,.386f,.095f,-.095f,TYRE);
        band(.386f,.359f,-.095f,-.122f,TREAD);
        band(.359f,.01f,-.122f,-.125f,TYRE);
        // Individual blocks continue across the shoulders of the spare.
        int teeth=spare?57:39;
        for(int i=0;i<teeth;i++){
            float a=i*tau/teeth+angle;
            if(spare&&sinf(a)<-.15f&&(i&1))continue;
            for(int j=spare?-2:-1;j<=(spare?2:1);j++){
                float ang=a+(abs(j)&1)*.039f+.013f*rand01((i+19)*393u+u32(j));
                V radial=u*cosf(ang)+v*sinf(ang),tangent=-u*sinf(ang)+v*cosf(ang);
                float shift=j*(spare?.045f:.077f);
                V c=p+radial*(.387f*k-((abs(j)==2)?.006f:0))+n*shift;
                V halfdir=n*(spare?.018f:.036f)+tangent*((j<0)?.007f:-.007f);
                V dx=tangent*(spare?.016f:.024f),dz=radial*(.006f+float(i%3)*.002f);
                rect(c+dz,dx,halfdir,TREAD);
                rect(c+halfdir,dx,dz,TREAD);
                rect(c-dx,halfdir,dz,TYRE);rect(c+dx,halfdir,dz,TREAD);
            }
        }
        if(spare){
            // The pressed rim has a shallow bowl. A ring of oval vents,
            // galvanised edges and five recessed lug positions around
            // the locking wheel cap are all separate pieces.
            p+=v*.012f;
            band(.187f,.228f,.139f,.119f,TYRE);
            band(.185f,.194f,.138f,.134f,ALLOY);
            band(.181f,.185f,.137f,.138f,STEEL);
            band(.177f,.181f,.131f,.137f,FLANGE);
            band(.164f,.180f,.117f,.136f,RIM);
            band(.146f,.164f,.109f,.117f,RIM);
            band(.141f,.149f,.118f,.111f,ALLOY);
            band(.14f,.146f,.111f,.109f,FLANGE);
            band(.131f,.14f,.116f,.111f,RECESS);
            band(.128f,.131f,.125f,.116f,ALLOY);
            band(.118f,.128f,.133f,.125f,FLANGE);
            band(.107f,.118f,.131f,.133f,STEEL);
            band(.089f,.107f,.138f,.131f,STEEL);
            band(.076f,.092f,.148f,.136f,FLANGE);
            band(.069f,.076f,.141f,.148f,ALLOY);
            band(.064f,.073f,.142f,.148f,RECESS);
            bolt(p+n*.113f,.064f,HUB,n,.029f,32);
            band(.056f,.064f,.149f,.142f,BRASS);
            bolt(p+n*.141f,.051f,HUB,n,.012f,16);
            band(.049f,.054f,.155f,.152f,BRASS);
            band(.043f,.049f,.149f,.155f,RECESS);
            bolt(p+n*.148f,.043f,HUB,n,.007f,10);
            bolt(p+n*.155f,.026f,BRASS,n,.002f,12);
            bolt(p+n*.157f,.022f,HUB,n,.003f,9);
            for(int i=0;i<10;i++){
                float a=tau*i/10+angle;
                V R=u*cosf(a)+v*sinf(a);
                V T=-u*sinf(a)+v*cosf(a);
                V center=p+n*.129f+R*.108f;
                for(int j=0;j<11;j++){
                    auto arc=[&](int k){float q=tau*k/11;
                        return center+T*(.022f*cosf(q))+R*(.0141f*sinf(q));};
                    V a=arc(j),b=arc(j+1);
                    triangle(center+n*.012f,a+n*.008f,b+n*.008f,n,n,n,GRILLE);
                    quad(a+n*.008f,b+n*.008f,b+n*.012f,a+n*.012f,RECESS);
                }
                if(!(i&1)){
                    bolt(p+n*.135f+R*.084f,.0128f,RECESS,n,.009f,8);
                    bolt(p+n*.144f+R*.084f,.0092f,BRASS,n,.009f,6);
                    bolt(p+n*.153f+R*.084f,.004f,STEEL,n,.002f,6);
                }
            }
            return;
        }
        band(.216f,.227f,.117f,.122f,TRIM);
        band(.190f,.217f,.122f,.121f,TYRE);
        band(.182f,.194f,.128f,.122f,ALLOY);
        band(.177f,.183f,.095f,.128f,RIM);
        band(.137f,.177f,.085f,.095f,RIM);
        band(.135f,.143f,.106f,.090f,ALLOY);
        band(.128f,.135f,.105f,.106f,CHROME);
        band(.114f,.128f,.11f,.104f,RIM);
        band(.09f,.114f,.116f,.11f,PANEL);
        band(.060f,.09f,.119f,.116f,STEEL);
        bolt(p+n*.088f,.067f,HUB,n,.033f,20);
        bolt(p+n*.121f,.046f,HUB,n,.006f,16);
        band(.041f,.047f,.127f,.129f,STEEL);
        band(.059f,.065f,.128f,.126f,HUB);
        band(.06f,.067f,.123f,.122f,CHROME);
        for(int i=0;i<10;i++){
            float a=tau*i/10+angle;
            V R=u*cosf(a)+v*sinf(a);
            bolt(p+n*.109f+R*.107f,.0135f,GRILLE,n,.008f,8);
            if(!(i&1))bolt(p+n*.116f+R*.077f,.012f,CHROME,n,.011f,6);
        }
    }
    void chassis(){
        box({0,.523f,1.87f},{1.54f,.30f,3.66f},TRIM);
        box({0,.67f,1.945f},{1.86f,.135f,3.81f},GRILLE);
        for(float z:{.785f,3.47f}){
            rod({-.871f,.42f,z},{.871f,.42f,z},.081f,TRIM);
            for(int d:{-1,1}){
                V nominal=rig.at({.86f*d,.395f,z});
                float station=sh.s+z;
                V base=road.center(station);
                V right=road.right(station);
                float lateral=dot(nominal-base,right);
                float floor=height(lateral,station);
                V ground={nominal.x,base.y+floor,nominal.z};
                V hub=rig.from(ground+sh.track.y*.38f);
                float curve=(road.angle(station+1.5f)-road.angle(station-1.5f))/3.f;
                float steer=z>1.f?atanf(2.69f*curve/(1.f-lateral*curve)):0.f;
                wheel(hub,false,d,steer);
                for(int j=0;j<18;j++){
                    float a=pi*j/18,b=pi*(j+1)/18.f;
                    V centre={d*.963f,.485f,z};
                    V n0=Z*cosf(a)+Y*sinf(a),n1=Z*cosf(b)+Y*sinf(b);
                    quad(centre+n0*.486f,centre+n0*.463f+X*(d*.112f),centre+n1*.463f+X*(d*.112f),centre+n1*.486f,TRIM);
                    quad(centre+n0*.464f+X*(d*.112f),centre+n0*.423f+X*(d*.112f),centre+n1*.423f+X*(d*.112f),centre+n1*.464f+X*(d*.112f),TRIM);
                }
                box({d*.864f,.339f,z-.444f},{.287f,.429f,.043f},TYRE);
            }
        }
        // The bonnet and the guard extend in front of the cab, with
        // a raised centre, curved wing ends and tubular bumper.
        box({0,1.031f,3.921f},{1.71f,.601f,.736f},PAINT);
        box({0,1.361f,3.926f},{1.19f,.084f,.682f},PANEL);
        for(int d:{-1,1}){
            box({d*.893f,1.106f,3.836f},{.163f,.431f,.641f},PAINT);
            rod({d*.779f,1.31f,4.253f},{d*.909f,1.268f,4.169f},.061f,PAINT);
        }
        rod({-.947f,.778f,4.329f},{.947f,.778f,4.329f},.067f,TRIM);
        // Axle differential and transverse suspension links.
        bolt({0,.407f,.662f},.153f,GRILLE,Z,.272f,15);
        rod({-.701f,.462f,.524f},{.723f,.371f,.641f},.037f,STEEL);
        rod({.481f,.401f,.488f},{.884f,.511f,.362f},.021f,CHROME);
        // A plated stay catches a narrow moving line of light between
        // the spare tyre and the inboard edge of the right mudflap.
        rod({.277f,.328f,.087f},{.647f,.163f,.096f},.012f,RECESS);
        rod({.285f,.333f,.074f},{.608f,.188f,.083f},.0047f,CHROME);
        rod({.388f,.35f,.077f},{.613f,.255f,.094f},.0064f,STEEL);
        bolt({.661f,.18f,.092f},.021f,STEEL,-Z,.023f,8);
        rod({-.493f,.372f,.546f},{-.904f,.41f,.297f},.022f,ALLOY);
        box({0,.483f,.024f},{.716f,.165f,.08f},TRIM);
        panel(.136f,.556f,-.031f,.263f,.081f,.009f,.004f,PLATE);
        for(int i=0;i<6;i++){
            float h=.05f+rand01(671+i)*.016f;
            box({.024f+i*.042f,.551f,-.037f},{.006f,h,.008f},GRILLE);
        }
        panel(-.191f,.544f,-.032f,.084f,.071f,.009f,.003f,STEEL);
        bolt({-.188f,.544f,-.038f},.018f,GRILLE);
        box({-.165f,.45f,-.051f},{.082f,.092f,.121f},TRIM);
        bolt({-.17f,.459f,-.118f},.019f,TRIM);
    }
    void badge(){
        // An overhanging rear visor casts a distinct second step in
        // the shadow. End caps roll into the top and bottom rails.
        constexpr float z=-.176f;
        box({-.007f,2.033f,-.078f},{.994f,.141f,.187f},BADGE);
        for(int side:{-1,1})
            rod({side*.485f,2.027f,-.171f},{side*.485f,2.027f,.019f},.081f,BADGE,22);
        panel(-.007f,2.026f,z,1.125f,.201f,.084f,.009f,BADGE);
        panel(-.006f,1.944f,z,1.148f,.041f,.009f,.006f,TRIM);
        panel(-.006f,2.054f,z-.012f,.939f,.074f,.037f,.003f,STEEL);
        // Compact hand-built lettering on the upper nameplate.
        const char* strokes[]={
            "006081929485660600","064096 2474","06009690",
            "006081929485660600","004690","90000696 0383","06007081927303 4396"};
        for(int i=0;i<7;i++){
            const char* s=strokes[i];
            V previous;bool start=true;
            while(*s){
                if(*s==' '){s++;start=true;continue;}
                float x=(*s++-'0')*.0064f,y=(*s++-'0')*.0071f;
                V point{-.305f+.0928f*i+x,2.076f-y,z-.021f};
                if(!start)rod(previous,point,.0069f,GRILLE,8);
                previous=point;start=false;
            }
        }
    }
    // Form the aluminium body from sections of different width. Its
    // back corners have small return radii, the waist protrudes, and the
    // sides are trimmed around the moving tire envelopes.
    void coach(){
        struct Strip {float y,x,w,z;int mat;};
        static constexpr Strip section[]={
            {.673f,.947f,.055f,.031f,PAINT},
            {.685f,.962f,.047f,.004f,PAINT},
            {.702f,.968f,.043f,.000f,PAINT},
            {1.278f,.977f,.041f,.000f,PAINT},
            {1.295f,.982f,.061f,-.005f,PAINT},
            {1.301f,.986f,.061f,-.009f,PANEL},
            {1.315f,.986f,.061f,-.009f,PANEL},
            {1.326f,.976f,.059f,-.004f,PAINT},
            {1.336f,.953f,.051f,.000f,PAINT},
            {1.368f,.951f,.05f,.000f,PAINT},
            {1.851f,.921f,.046f,.000f,PAINT},
            {1.877f,.922f,.048f,.000f,PAINT},
            {1.885f,.93f,.052f,-.005f,PAINT},
            {1.897f,.93f,.052f,-.004f,PAINT}
        };
        constexpr float length=3.591f;
        for(unsigned j=1;j<std::size(section);j++){
            Strip a=section[j-1],b=section[j];
            quad({a.w-a.x,a.y,a.z},{a.x-a.w,a.y,a.z},{b.x-b.w,b.y,b.z},{b.w-b.x,b.y,b.z},b.mat);
            quad({a.x-a.w,a.y,length},{a.w-a.x,a.y,length},{b.w-b.x,b.y,length},{b.x-b.w,b.y,length},b.mat);
            for(float d:{-1.f,1.f}){
                auto arc=[&](Strip s,float angle,bool front){
                    float dx=sinf(angle),dz=cosf(angle);
                    V normal{d*dx,0,front?dz:-dz};
                    V p{d*(s.x-s.w),s.y,front?length-s.w:s.z+s.w};
                    return Vertex{p+normal*s.w,normal};
                };
                for(bool front:{false,true}){
                    for(int k=0;k<6;k++){
                        float l=k*pi/12,r=(k+1)*pi/12;
                        auto A=arc(a,l,front),B=arc(a,r,front),C=arc(b,r,front),D=arc(b,l,front);
                        quad(A.p,B.p,C.p,D.p,A.a,B.a,C.a,D.a,b.mat);
                    }
                }
                int count=b.y<1.1f?92:1;
                auto side=[&](Strip q,float u){
                    float z=mix(q.z+q.w,length-q.w,u);
                    float e=min(fabsf(z-.785f),fabsf(z-3.47f));
                    float cut=e<.458f?.485f+sqrtf(max(0.f,.458f*.458f-e*e)):.66f;
                    float y=clamp(max(q.y,cut),a.y,b.y);
                    return V(q.x*d,y,z);
                };
                for(int k=0;k<count;k++){
                    float u=float(k)/count,v=float(k+1)/count;
                    quad(side(a,u),side(a,v),side(b,v),side(b,u),b.mat);
                }
            }
        }
        // Quarter panels and the thin horizontal rain gutter.
        for(int side:{-1,1}){
            float d=float(side);
            rod({d*.933f,1.891f,.061f},{d*.933f,1.891f,3.481f},.009f,PAINT);
            rod({d*.972f,1.321f,.069f},{d*.972f,1.321f,3.514f},.006f,CHROME);
            for(float y:{.758f,1.235f})bolt({d*.901f,y,-.006f},.0064f,PANEL);
        }
    }
    void body(){
        coach();
        panel(-.041f,1.285f,-.016f,.894f,1.176f,.011f,.002f,SEAM);
        panel(-.041f,1.284f,-.020f,.878f,1.161f,.009f,.002f,PAINT);
        panel(-.034f,1.592f,-.024f,.719f,.419f,.006f,.004f,TRIM);
        panel(-.034f,1.592f,-.032f,.692f,.384f,.004f,.004f,CENTREGLASS);
        bolt({-.072f,1.698f,-.041f},.012f,BRIGHT);
        for(int d:{-1,1}){
            float centre=d<0?-.697f:.655f;
            float pane=d<0?.295f:.32f;
            panel(centre,1.584f,-.008f,pane+.026f,.423f,.019f,.003f,PAINT);
            panel(centre,1.589f,-.016f,pane+.005f,.399f,.017f,.002f,TRIM);
            panel(centre,1.589f,-.022f,pane-.012f,.377f,.012f,.003f,GLASS);
            box({centre,1.371f,-.022f},{pane+.005f,.009f,.01f},CHROME);
            float light=d<0?-.841f:.864f;
            float lamp=d<0?1.032f:1.035f;
            panel(light,lamp,-.014f,.137f,.141f,.029f,.007f,TRIM);
            panel(light,lamp,-.023f,.115f,.113f,.021f,.008f,AMBER);
            for(int k=-3;k<=3;k++){
                float x=light+.013f*k;
                rod({x,lamp-.042f,-.031f},{x,lamp+.042f,-.031f},.0016f,BRASS,5);
            }
            rod({light-.038f,lamp-.046f,-.032f},{light+.038f,lamp-.046f,-.032f},.0026f,STEEL);
            rod({light-.038f,lamp+.042f,-.032f},{light+.038f,lamp+.042f,-.032f},.002f,GRILLE);
            for(float sx:{-.043f,.043f})bolt({light+sx,lamp,-.031f},.0028f,TRIM);
            float low=d<0?.018f:.003f;
            panel(.796f*d,.871f-low,-.015f,.214f,.153f,.023f,.006f,TRIM);
            panel(.851f*d,.872f-low,-.024f,.094f,.133f,.018f,.006f,d<0?RED:BURGUNDY);
            panel(.745f*d,.872f-low,-.024f,.082f,.129f,.012f,.004f,d<0?BURGUNDY:GRILLE);
            for(int i=0;i<4;i++)rect({d*.851f,.842f-low+i*.023f,-.032f},X*.034f,Y*.0029f,BURGUNDY);
            rod({d*.794f,.815f-low,-.034f},{d*.794f,.93f-low,-.034f},.0067f,d<0?STEEL:BURGUNDY);
            for(int i=0;i<3;i++)bolt({d*(.72f+.026f*i),.828f,-.034f},.0041f,i==1?BRASS:STEEL);
            bolt({d*.738f,.878f,-.039f},.009f,BRASS);
            bolt({d*.734f,.884f,-.041f},.005f,FLANGE);
            bolt({d*.745f,.891f,-.03f},.013f,PLATE);
            bolt({d*.87f,.805f,-.03f},.008f,STEEL);
            rod({d*.89f,1.887f,-.005f},{d*.471f,1.887f,-.005f},.006f,CHROME);
            for(float z:{.111f,1.48f,2.38f,3.31f}){
                box({d*.987f,1.032f,z},{.009f,.538f,.014f},SEAM);
                box({d*.937f,1.61f,z},{.011f,.554f,.018f},SEAM);
            }
            for(int j=0;j<3;j++){
                float z=j==0?.78f:(j==1?1.918f:2.842f),w=j==0?1.189f:.795f;
                box({d*.935f,1.598f,z},{.032f,.498f,w},TRIM);
                box({d*.955f,1.602f,z},{.009f,.45f,w-.065f},SMOKE);
                box({d*1.019f,1.226f,z-w*.395f},{.046f,.05f,.155f},TRIM);
            }
            box({d*.963f,.606f,2.142f},{.144f,.07f,1.73f},TRIM);
            path({{d*.934f,1.502f,3.29f},{d*1.141f,1.522f,3.163f},{d*1.169f,1.635f,3.119f}},.022f);
            panel(d*1.169f,1.606f,3.123f,.147f,.187f,.032f,.012f,TRIM);
            panel(d*1.169f,1.606f,3.107f,.128f,.165f,.024f,.01f,SMOKE);
            // Rolled aluminium gutter and roof return over the windscreen.
            for(int j=0;j<27;j++){
                auto corner=[&](float z,float y,float x){
                    float arch=window(.026f,.784f,3.317f,3.592f,z);
                    return V(d*(x+.063f*arch),y+.074f*arch,z);
                };
                float a=.068f+j*.129f,b=a+.129f;
                V u=corner(a,1.966f,.937f),v=corner(b,1.966f,.937f);
                V r=corner(a,1.919f,.946f),s=corner(b,1.919f,.946f);
                V N=unit(V(d*.49f,.83f,-.07f));
                V M=unit(V(d*.93f,.32f,-.07f));
                quad(u,v,s,r,N,N,M,M,ROOF);
                quad(u,v,v+V(-d*.145f,.012f,0),u+V(-d*.145f,.012f,0),ROOF);
                quad(r,s,corner(b,1.838f,.896f),corner(a,1.838f,.896f),PAINT);
                rod(r,s,.0081f,FRAME);
            }
        }
        bolt({.755f,1.758f,-.032f},.022f,FLANGE);
        bolt({.754f,1.761f,-.041f},.013f,BRIGHT);
        bolt({-.721f,.963f,-.042f},.063f,TRIM);
        bolt({-.721f,.963f,-.051f},.043f,BURGUNDY);
        bolt({-.721f,.965f,-.059f},.016f,HUB);
        bolt({-.798f,1.515f,-.034f},.003f,TRIM);
        for(float y:{.865f,1.253f}){
            panel(.394f,y,-.031f,.093f,.084f,.005f,.004f,PAINT);
            rod({.413f,y-.031f,-.045f},{.413f,y+.031f,-.045f},.009f,y<1.f?PANEL:SEAM);
        }
        panel(.466f,1.205f,-.028f,.031f,.132f,.008f,.003f,TRIM);
        path({{.357f,.841f,-.046f},{.469f,.841f,-.046f},{.469f,.723f,-.046f}},.004f,PANEL);
        bolt({.411f,.759f,-.051f},.009f,GRILLE);
        rod({.463f,1.176f,-.038f},{.463f,1.257f,-.038f},.007f,STEEL);
        panel(.218f,1.034f,-.074f,.179f,.253f,.013f,.007f,TRIM);
        bolt({-.107f,1.197f,-.036f},.228f,TRIM,-Z,.102f);
        wheel(RearGlass::spare,true);
        // Superelliptic rolled roof with a stamped drip sill and curved cap.
        auto cap=[&](float u,float v){
            float cx=sqrtf(max(0.f,1.f-powf(fabsf(u),5.43f)));
            float cz=sqrtf(max(0.f,1.f-powf(fabsf(v),12.f)));
            V p{u*.94f,1.892f+.182f*cx*cz,1.743f+v*1.763f+.117f*powf(fabsf(u),9.f)};
            V n=unit(V{.845f*powf(fabsf(u),5.f)*u*cz,cx*cz+.001f,1.267f*powf(fabsf(v),9.f)*v*cx});
            return Vertex{p,n};
        };
        for(int j=0;j<20;j++){
            float v=-cosf(j*pi/20),v2=-cosf((j+1)*pi/20);
            for(int i=0;i<22;i++){
                float u=-cosf(i*pi/22),u2=-cosf((i+1)*pi/22);
                auto a=cap(u,v),b=cap(u2,v),c=cap(u2,v2),d=cap(u,v2);
                quad(a.p,b.p,c.p,d.p,a.a,b.a,c.a,d.a,ROOF);
            }
        }
        rod({-.91f,1.892f,-.022f},{.91f,1.892f,-.022f},.009f,FRAME);
        rod({-.89f,1.877f,-.019f},{.89f,1.877f,-.019f},.0039f,SEAM);
        for(float d:{-1.f,1.f}){
            bolt({d*.862f,1.875f,-.024f},.0091f,TRIM);
            rod({d*.519f,2.052f,.146f},{d*.519f,2.071f,1.102f},.0047f,FRAME);
            bolt({d*.601f,2.069f,.471f},.011f,BAR,Y,.009f,7);
        }
        // End caps and wiper valance over the windshield. Narrow
        // aluminum moldings protect both sides of the roof gutter.
        for(int d:{-1,1}){
            auto sill=[&](float u){
                float z=.031f+3.5f*u;
                float x=d*(.923f+.028f*window(.011f,.071f,.84f,.992f,u));
                return V(x,1.928f+.043f*step(.01f,.06f,u),z);
            };
            for(int k=0;k<40;k++){
                V a=sill(k/40.f),b=sill((k+1)/40.f);
                V e(d*.082f,0.f,0.f);
                V l(-d*.002f,.024f,0.f);
                V lip(0.f,.044f,.0f);
                quad(a-e,a,b,b-e,ROOF);
                quad(a,a+l,b+l,b,FRAME);
                quad(a-e-lip,a-lip,b-lip,b-e-lip,PAINT);
                quad(a-lip,a,b,b-lip,ROOF);
            }
            for(int i=0;i<9;i++){
                float u=i/9.f,v=(i+1)/9.f;
                auto corner=[&](float t){return V(d*(.927f-.128f*t*t),
                    1.915f-.084f*t*t,3.47f+.281f*t);};
                V a=corner(u),b=corner(v);
                quad(a,b,V(0,b.y+.032f,b.z),V(0,a.y+.032f,a.z),ROOF);
            }
        }
        badge();
    }
    // Raised powder-coated rack with wire outriggers, the folded straps,
    // the two empty pockets on each side and a pressed ABS cargo case.
    void rack(){
        for(int d:{-1,1}){
            float s=float(d),x=s*.791f;
            // Wrap-around rear supports. The outer stirrup overshoots
            // the drip moulding and doubles back underneath the upper rail.
            path({{s*.943f,1.996f,.396f},{s*.969f,2.009f,.441f},{s*.977f,2.081f,.531f},
                  {s*.967f,2.094f,.542f},{s*.945f,2.136f,.669f},{s*.916f,2.163f,.783f},
                  {s*.852f,2.184f,.946f},{s*.818f,2.196f,1.063f},{x,2.211f,1.152f}},.013f);
            path({{s*.942f,1.996f,.396f},{s*.923f,1.998f,.431f},{s*.891f,2.088f,.578f},
                  {s*.872f,2.132f,.674f},{s*.822f,2.179f,.862f},{x,2.205f,1.071f}},.0091f);
            rod({s*.946f,2.134f,.683f},{s*.871f,2.132f,.68f},.012f);
            for(float z:{.91f,1.74f,2.48f}){
                path({{s*.902f,1.956f,z-.076f},{s*.906f,2.062f,z-.027f},{s*.873f,2.12f,z},
                      {s*.832f,2.17f,z},{s*.805f,2.203f,z},{x,2.205f,z}},.014f);
                box({s*.907f,1.976f,z-.069f},{.045f,.044f,.063f},BAR);
            }
            path({{s*.652f,2.101f,.918f},{s*.673f,2.105f,.867f},{s*.696f,2.162f,.994f},
                  {s*.748f,2.197f,1.083f},{x,2.205f,1.091f}},.0081f);
            path({{s*.431f,2.093f,.926f},{s*.346f,2.111f,.927f},{s*.327f,2.128f,.901f},
                  {s*.318f,2.184f,1.076f},{s*.267f,2.21f,1.17f}},.0107f);
            path({{s*.122f,2.112f,.928f},{s*.153f,2.13f,.95f},{s*.162f,2.191f,1.083f},
                  {s*.21f,2.21f,1.12f}},.009f);
            rod({s*.672f,2.115f,.942f},{s*.152f,2.115f,.942f},.0067f);
            box({s*.306f,2.131f,.95f},{.082f,.019f,.036f},TRIM);
            bolt({s*.177f,2.186f,1.07f},.012f,CHROME);
            // Welded side rail. Top rail bends smoothly into the crosspiece.
            path({{x,2.209f,1.05f},{x,2.24f,1.139f},{x,2.311f,1.224f},{x,2.384f,1.379f},
                  {x,2.423f,1.514f},{x,2.443f,1.753f},{x,2.449f,2.484f},
                  {s*.788f,2.449f,2.568f},{s*.778f,2.449f,2.642f},{s*.751f,2.448f,2.706f},
                  {s*.697f,2.448f,2.742f},{s*.63f,2.449f,2.755f}},.011f,THREAD);
            rod({x,2.208f,1.06f},{x,2.216f,2.746f},.016f);
            rod({x,2.247f,1.112f},{x,2.275f,2.566f},.012f);
            path({{s*.465f,2.232f,1.12f},{s*.468f,2.351f,1.352f},
                  {s*.471f,2.438f,1.795f},{s*.474f,2.449f,2.744f}},.009f);
            for(float z:{1.242f,1.942f,2.69f}){
                float y=z<1.3f?2.328f:2.438f;
                rod({x,2.213f,z},{x,y,z},.009f);
                rod({x,2.231f,z},{s*.477f,2.241f,z},.009f);
            }
            for(float z:{1.395f,1.707f,2.082f,2.434f}){
                float y=z>1.92f?2.445f:z>1.61f?2.428f:2.383f;
                rod({s*.476f,y,z},{x,y,z},.009f,THREAD);
            }
            // Tool pouches, canvas handle and buckle.
            float width=d<0?.216f:.194f;
            panel(s*.584f,2.271f,1.381f,width,.162f,.074f,.014f,d<0?TRIM:CASE);
            panel(s*.592f,2.268f,1.364f,width*.88f,.137f,.061f,.007f,d<0?PLASTIC:CASE);
            box({s*.541f,2.238f,1.596f},{.211f,.11f,.291f},TRIM);
            rod({s*.565f,2.227f,1.401f},{s*.552f,2.358f,1.404f},.005f,BAR);
            box({s*.555f,2.313f,1.397f},{.021f,.014f,.009f},STEEL);
        }
        for(float z:{1.087f,1.321f,1.713f,2.054f,2.429f,2.705f})
            rod({-.784f,2.213f,z},{.784f,2.213f,z},z<1.15f?.019f:.011f);
        rod({-.789f,2.243f,1.141f},{.789f,2.243f,1.141f},.009f,THREAD);
        rod({-.636f,2.449f,2.754f},{.636f,2.449f,2.754f},.012f,THREAD);
        for(float x:{-.461f,-.209f,.02f,.218f,.455f})
            rod({x,2.201f,1.103f},{x,2.222f,2.705f},.005f);
        // The lid is almost flat across the centre. Its shoulders, end
        // panel and rib bend into a rolled seam at different radii.
        struct Section {float z,x,y,lip;};
        constexpr Section sections[]={
            {1.683f,.367f,2.347f,2.316f},{1.706f,.416f,2.392f,2.309f},
            {1.746f,.447f,2.418f,2.308f},{1.83f,.458f,2.426f,2.306f},
            {2.09f,.456f,2.434f,2.304f},{2.42f,.441f,2.439f,2.309f},
            {2.57f,.416f,2.437f,2.312f},{2.682f,.388f,2.426f,2.314f},
            {2.748f,.35f,2.402f,2.321f},{2.772f,.317f,2.358f,2.336f}};
        auto lid=[](Section f,float u){
            float s=sinf(u),c=cosf(u);
            float h=powf(max(0.f,s),.442f);
            float incline=.116f*powf(fabsf(c),9.f)*c;
            float tilt=.074f*step(1.95f,1.816f,f.z)+.86f*step(1.78f,1.665f,f.z);
            float toe=step(2.491f,2.746f,f.z);
            float band=step(.127f,.023f,fabsf(f.z-1.732f));
            V p={c*f.x,mix(f.lip,f.y,h),f.z+.011f*band*sq(c)};
            V n=unit({incline,max(.023f,s),toe*.42f-tilt});
            return Vertex{p,n};
        };
        for(unsigned k=1;k<std::size(sections);k++){
            auto q=sections[k-1],r=sections[k];
            for(int i=0;i<36;i++){
                float u=pi*i/36,v=pi*(i+1)/36;
                auto a=lid(q,u),b=lid(q,v),c=lid(r,v),d=lid(r,u);
                quad(a.p,b.p,c.p,d.p,a.a,b.a,c.a,d.a,CASETOP);
            }
            for(int d:{-1,1}){
                V a{d*q.x,q.lip,q.z},b{d*r.x,r.lip,r.z};
                rod(a,b,.009f,TRIM);
                rod(a+Y*.013f,b+Y*.013f,.0052f,THREAD);
            }
        }
        panel(0,2.308f,1.681f,.82f,.091f,.031f,.008f,CASE);
        box({0,2.259f,2.114f},{.873f,.084f,.727f},CRATE);
        panel(0,2.332f,1.664f,.819f,.033f,.011f,.004f,TRIM);
        panel(.012f,2.282f,1.658f,.965f,.057f,.016f,.007f,SILVERLIP);
        for(float x:{-.224f,.217f})
            panel(x,2.251f,1.647f,.079f,.051f,.008f,.004f,TRIM);
        panel(-.039f,2.237f,1.633f,.251f,.083f,.031f,.006f,GRILLE);
        box({.0f,2.213f,1.706f},{1.332f,.052f,.122f},TRIM);
        // Slatted luggage tray, strap loops, canvas edge and hardware
        // behind the upper rail. Visible through the gaps beside the lid.
        for(int d:{-1,1}){
            float x=d*.638f;
            box({x,2.224f,2.096f},{.314f,.031f,1.24f},GRILLE);
            box({x,2.263f,2.002f},{.253f,.089f,.88f},TRIM);
            for(int i=0;i<6;i++){
                float z=1.516f+.153f*i;
                rod({d*.492f,2.336f,z},{d*.753f,2.251f,z+.039f},.012f,BAR);
                rod({d*.495f,2.336f,z+.129f},{d*.754f,2.254f,z+.007f},.008f,BAR);
            }
            path({{d*.522f,2.391f,1.354f},{d*.525f,2.416f,1.38f},
                  {d*.643f,2.414f,1.38f},{d*.646f,2.365f,1.38f}},.016f,TRIM);
            bolt({d*.637f,2.372f,1.374f},.013f,THREAD);
        }
        panel(.07f,2.252f,1.676f,.184f,.067f,.015f,.008f,TRIM);
        for(float x:{-.314f,.277f,.451f})box({x,2.25f,1.677f},{.012f,.077f,.009f},BAR);
        box({-.006f,2.444f,2.456f},{.251f,.011f,.211f},TRIM);
        box({-.006f,2.453f,2.469f},{.231f,.007f,.163f},CASECATCH);
        for(int d:{-1,1}){
            float x=.391f*d;
            path({{x,2.303f,1.702f},{x,2.378f,1.744f},{x*.992f,2.408f,1.864f},
                  {x*.968f,2.417f,2.187f},{x*.941f,2.418f,2.477f}},.005f,THREAD);
            box({d*.42f,2.372f,1.931f},{.041f,.064f,.138f},d<0?STEEL:CASECATCH);
        }
    }
    void render(){
        chassis();body();
        shell=shade;
        rack();
    }
    V paint(V world,V normal,int mat)const{
        V local=rig.from(world);
        V v=unit(rig.local(sh.cam.origin-world));
        V n=unit(normal);
        if(dot(n,v)<0)n=-n;
        V track=sh.track.from(world);
        V sun=rig.local(sh.track.world(sh.sun));
        float incidence=sat(dot(n,sun)),facing=sat(dot(v,n));
        float cx=track.x-lx*track.y,cs=sh.s+track.z-lz*track.y;
        float ambient=clearing(cx,cs,track.y);
        if(mat==ROOF||mat==CASETOP||mat==SILVERLIP){
            ambient=(ambient*3+clearing(cx+.071f,cs,track.y)+clearing(cx-.071f,cs,track.y)
                     +clearing(cx,cs+.074f,track.y)+clearing(cx,cs-.074f,track.y))/7;
        }
        float sunlight=ambient*visibility(track,.022f+.033f*step(.39f,.035f,incidence));
        if(n.z<-.79f&&mat==PAINT)incidence*=.08f;
        float side=fabsf(n.x);
        float bounce=step(.3f,1.86f,local.y);
        float top=step(.01f,.98f,n.y);
        V reflected=reflect(v,n);
        float horizon=step(-.02f,.18f,reflected.y+.09f*noise(reflected.x*9,reflected.z*14));
        float glint=powf(sat(dot(reflected,sun)),47.f)*sunlight;
        float frame=step(.54f,.22f,facing);
        float sky=step(.0f,.91f,reflected.y);
        V lightEnv=V(96,106,125)*(horizon*sky)+V(71,60,46)*(1-horizon)*sat(-reflected.y*2);
        float cab=step(1.294f,1.33f,local.y);
        V col;
        float shade=.54f+.46f*ambient;
        float open=window(4.75f,6.48f,8.1f,8.99f,sh.t);
        float warm=step(8.8f,13.1f,sh.t);
        float endDark=window(15.73f,18.42f,18.89f,20.66f,sh.t);
        float treeLine=window(1.12f,2.12f,3.64f,4.4f,sh.t);
        float block=window(8.76f,8.92f,11.14f,11.4f,sh.t);
        float bounceShade=1.f+.062f*open-.067f*treeLine-.239f*endDark-.288f*step(18.69f,20.03f,sh.t);
        bounceShade-=.039f*window(16.8f,17.49f,19.9f,20.61f,sh.t);

        switch(mat){
            case PAINT:case ROOF:{
                float inShadow=1.f-ambient;
                V low=mix(V(115,107,94),V(117,101,80),warm);
                V high=mix(V(134,130,128),V(128,123,120),warm);
                V base=mix(low,high,.41f*cab+.32f*bounce);
                base+=V(8,9,11)*(1-side);
                base+=V(12,14,19)*top;
                base*=bounceShade;
                float occl=1.f;
                V indirect=cabin.indirect(local);
                float wt=sq(local.x+.107f)+sq(local.y-1.203f);
                float rearPlane=step(.24f,.011f,local.z)*step(.91f,.41f,side);
                float roadFlux=indirect.y;
                float blueFlux=indirect.x;
                V bounceTerm=V(54,44,31)*(roadFlux-.341f)+V(22,27,37)*(blueFlux-.48f);
                base+=bounceTerm*rearPlane;
                if(local.z<.01f){
                    occl*=.39f+.61f*step(.103f,.322f,wt);
                    occl*=.59f+.41f*indirect.z;
                }
                if(local.z<.011f&&local.y>1.722f&&local.y<1.91f)
                    occl*=.78f+.22f*step(1.939f,1.75f,local.y);
                if(local.z<.02f){
                    float edge=step(.44f,.82f,fabsf(local.x));
                    occl*=1.f-.151f*edge*cab-.147f*sq(step(.089f,.0f,fabsf(local.y-1.314f)));
                    float seal=step(.014f,.001f,fabsf(fabsf(local.x+.041f)-.442f));
                    occl*=1.f-.46f*seal*step(1.891f,1.854f,local.y);
                    float runoff=step(.04f,.39f,noise(local.x*68.f,local.y*5.3f)+.41f*noise(local.x*191.f,local.y*6.f));
                    base-=V(8,9,12)*(runoff*step(1.56f,.58f,local.y));
                    float lamp=sq(local.x-(local.x<0?-.83f:.82f))+sq(local.y-.94f);
                    occl*=.92f+.08f*step(.03f,.12f,lamp);
                }
                if(mat==ROOF){
                    occl*=1-.225f*window(.0f,.13f,.22f,.46f,local.z)*step(.69f,.54f,fabsf(local.x));
                    float seam=step(.010f,.002f,fabsf(fabsf(local.x)-.54f))*step(.14f,.39f,local.z)*step(2.31f,.91f,local.z);
                    occl*=1.f-.17f*seam;
                }
                float dirt=(.091f+.047f*warm)*(.62f+fbm(local.x*10,local.y*7,3))*(1-bounce);
                float drops=step(.37f,.53f,noise(local.x*128,local.y*39)+.31f*noise(local.x*220,local.y*102));
                base*=1.f-dirt-.11f*drops*(1-bounce);
                V blue=V(64,73,84)+V(21,22,25)*bounce+V(14,24,34)*top;
                blue*=.97f+.10f*(1.f-block)-.14f*endDark;
                base=mix(base,blue,inShadow);
                base+=V(9,8,7)*rearPlane*(1.f-inShadow);
                base-=V(12,11,8)*(window(17.31f,18.f,18.89f,19.46f,sh.t)*rearPlane);
                if(mat==PAINT){
                    float dim=window(17.21f,18.21f,19.49f,20.38f,sh.t);
                    float sill=window(.44f,.83f,1.34f,1.82f,local.y);
                    base-=V(7,6,4)*(dim*rearPlane*sill);
                }
                float shoulder=step(.19f,.046f,local.z)*step(1.867f,1.995f,local.y);
                col=(base+V(179,180,180)*(sqrtf(incidence)*sunlight)
                    +lightEnv*(.066f+.33f*frame))*occl;
                if(mat==ROOF)col=mix(col,base*V(.79f,.85f,.95f),shoulder*.51f);
                if(mat==ROOF){
                    float bevel=step(.035f,.214f,local.z)*step(.84f,.961f,fabsf(local.x));
                    col+=V(33,29,21)*(bevel*ambient);
                    float line=step(.013f,.002f,fabsf(fabsf(local.x)-.52f));
                    col*=1.f-.194f*line*window(.12f,.24f,.83f,1.5f,local.z);
                }
                col+=V(105,119,137)*glint;
                break;
            }
            case GLASS:case CENTREGLASS:case SMOKE:
                col=cabin.pane(local,track,n,v,mat==CENTREGLASS,mat==SMOKE);
                break;
            case TRIM:col={10,11,15};break;
            case TYRE:case TREAD:{
                col=V(5.1f,4.6f,11.9f)*shade+V(4,5,8)*sat(n.y);
                float relief=sat(dot(n,sun)*1.15f);
                float factor=mat==TREAD?1.f:.29f;
                if(incidence>0)col+=V(66,69,76)*(sunlight*relief*factor);
                col+=V(72,74,79)*(glint*factor);
                if(mat==TREAD&&local.z<0){
                    V p=local-RearGlass::spare;
                    float azimuth=atan2f(p.y,p.x);
                    float toe=step(-.124f,-.103f,p.z)*step(-.029f,-.067f,p.z);
                    float gleam=step(.194f,.347f,p.y)*(.94f+.23f*noise(94.f*azimuth,p.z*89.f));
                    float lip=step(.326f,.37f,p.y)*step(.031f,-.039f,p.z);
                    float clear=step(10.27f,11.39f,sh.t);
                    float sheen=.14f+.38f*ambient+.39f*clear;
                    float shoulders=step(.072f,.236f,fabsf(p.x));
                    col+=V(251,247,244)*(sky*top*toe+.31f*lip)*gleam*sheen;
                    float edges=step(-.63f,-.36f,cosf(57.f*azimuth+13.f*p.z));
                    float wet=step(.249f,.307f,p.y)*step(-.033f,-.059f,p.z);
                    col+=V(86,91,98)*top*shoulders*gleam*sheen;
                    col+=V(126,132,146)*edges*wet*sheen;
                    col+=V(44,42,41)*(top*step(.61f,.94f,incidence)*ambient);
                    float groove=noise(azimuth*36.2f,57.2f+198.f*p.z);
                    col*=.95f+.36f*groove;
                }
                if(local.z>0)col*=.53f;
                break;
            }
            case CRATE:col=V(12,13,22)*shade;break;
            case CASECATCH:{
                float field=step(.025f,.131f,-sh.ax)+.52f*window(6.23f,7.65f,9.93f,10.3f,sh.t);
                float face=step(.71f,.94f,n.y);
                float exposure=sat(.023f+.93f*field+.91f*(1.f-face));
                col=V(18,21,31)+V(156,169,184)*(.28f+.72f*ambient)*exposure
                    +V(127,141,175)*(glint+incidence*sunlight*.62f*exposure);break;
            }
            case THREAD:{
                float refl=step(-.09f,.16f,reflected.y)*step(-.52f,.34f,reflected.x+.53f);
                col=V(5,7,11)+V(46,49,59)*(top*sunlight+.49f*sky)
                     +V(232,240,255)*((.74f*refl+.26f*sky)*sunlight*.33f+glint);
                break;
            }
            case BAR:col=V(4,6,9)+V(16,19,24)*(top*.8f+sky*.46f)+V(116,123,128)*(glint+.33f*incidence*sunlight);break;
            case FRAME:col=V(106,108,109)*shade+V(91,91,102)*(sunlight*incidence);break;
            case FLANGE:col=V(108,102,105)*shade*bounceShade+V(71,73,86)*glint;break;
            case RECESS:col=V(22,19,21)*shade;break;
            case BRASS:{
                col=V(66,58,46)*shade*bounceShade+V(43,39,29)*(glint+sunlight*incidence);
                if(fabsf(local.x)>.71f&&local.y<1.17f)
                    col=col*V(1.13f,.82f,.47f)*(.87f-.43f*step(.984f,1.078f,local.y));
                break;
            }
            case SEAM:col=V(32,28,31)*shade;break;
            case BADGE:col=V(8,9,15)+V(20,22,26)*(incidence*sunlight+sky*.52f);break;
            case OPAQUE:col=V(21,24,33);break;
            case CHROME:{
                col=V(27,27,30)+lightEnv*1.56f+V(137,145,157)*(glint+incidence*sunlight);
                if(local.y<.41f){
                    float window=step(10.91f,11.39f,sh.t);
                    float dirt=noise(local.x*31.69f,local.z*4.71f);
                    col*=.13f+window*step(.16f,-.02f,dirt)*1.17f*step(.29f,.36f,local.x);
                }
                break;
            }
            case HUB:col=(V(57,45,32)+V(9,9,11)*top+V(12,11,9)*noise(local.x*93.f,local.y*48.f))*shade*bounceShade;break;
            case STEEL:col=(V(74,74,84)+lightEnv*.095f)*(.76f+.24f*ambient)*bounceShade+V(86,89,93)*(incidence*sunlight+glint);break;
            case RIM:col=V(78,77,84)*shade*bounceShade+lightEnv*.14f+V(74,71,78)*(incidence*sunlight+glint);break;
            case ALLOY:col=(V(64,61,60)+V(21,24,31)*top+lightEnv*.54f)*shade*bounceShade+V(73,73,83)*glint;break;
            case PANEL:col=V(87,78,69)*shade+V(110,111,107)*incidence*sunlight;break;
            case PLASTIC:col=V(8,9,15);break;
            case LENS:col=V(12,13,16);break;
            case AMBER:{
                float u=step(-.054f,.043f,local.y-1.034f);
                col=V(61,31,8)*shade*bounceShade+V(22,15,8)*sky;
                col*=1.36f-.69f*u;
                break;
            }
            case RED:col=V(59,6,13)*shade*bounceShade;break;
            case BURGUNDY:col=V(38,11,14)*shade;break;
            case BRIGHT:col=V(205,211,210)*shade;break;
            case SILVERLIP:col=V(153,165,184)+V(99,99,95)*(.27f+.73f*ambient);break;
            case CASE:col=V(24,26,34)+lightEnv*.27f+V(54,60,78)*incidence*sunlight;break;
            case CASETOP:{
                float belt=step(2.03f,2.42f,local.z);
                float crest=step(2.365f,2.448f,local.y);
                float edge=step(.339f,.457f,fabsf(local.x));
                col=V(33,37,43)+lightEnv*(.19f+.31f*crest);
                col+=V(91,94,103)*(crest*.29f+belt*.47f+incidence*sunlight*.73f);
                float facet=step(.15f,.49f,fabsf(local.x+.046f));
                float mat=step(.061f,.014f,fabsf(local.z-2.318f+.14f*local.x));
                col*=1.f-.17f*facet-.15f*mat;
                col+=V(87,91,99)*(glint+edge*sky*sunlight);
                float stripe=step(2.1f,2.43f,local.z);
                col*=.87f+.27f*stripe;
                float crease=step(.032f,.012f,fabsf(local.z-1.782f));
                col+=V(27,31,34)*crease*sunlight;
                col*=.68f+.32f*ambient;
                float catchLight=step(.35f,.45f,local.x)*window(1.71f,1.79f,2.11f,2.27f,local.z);
                col+=V(131,137,151)*catchLight;
                break;
            }
            case PLATE:{
                float fleck=noise(local.x*98,local.y*122);
                col=V(68,57,44)*shade*(.91f+.51f*fleck);break;
            }
            case DIRT:col=V(76,61,40);break;
            case GRILLE:col=V(10,10,16)*shade;break;
            default:col=V(255,0,0);break;
        }
        if(local.y>1.f&&local.z<-.09f&&local.z>-.34f){
            float iron=step(.19f,.171f,len(local-RearGlass::spare+Z*.131f));
            V clay=V(123,100,73)*(.52f+.48f*ambient);
            float warmth=window(11.21f,12.69f,16.76f,17.69f,sh.t);
            if(mat==HUB||mat==BRASS||mat==STEEL||mat==FLANGE||mat==RIM){
                col=mix(col,clay,iron*.19f*warmth);
                col+=V(9,7,4)*(warmth*iron);
            }
        }
        if(mat==PAINT&&local.z<.02f&&local.y<1.764f){
            float light=window(11.31f,12.41f,14.86f,15.04f,sh.t);
            float lip=step(1.531f,.817f,local.y);
            col+=V(5,4,3)*light*lip;
            float late=window(17.37f,18.42f,20.11f,20.42f,sh.t);
            col-=V(9,7,5)*late*(.54f+.46f*lip);
        }
        float shadeIn=window(9.29f,9.84f,11.146f,11.412f,sh.t);
        if(mat==ROOF||mat==PAINT){
            float cabin=step(1.23f,1.91f,local.y);
            float quarter=step(.34f,.11f,local.z)*step(.48f,.74f,fabsf(local.x));
            float left=step(-.84f,-.972f,local.x);
            float lip=step(1.96f,1.76f,local.y);
            col+=V(16,16,17)*quarter*lip*cabin;
            col+=V(21,21,24)*left*step(1.31f,1.75f,local.y);
            float warm=window(13.33f,14.27f,15.18f,15.84f,sh.t);
            col+=V(9,7,6)*warm*lip*step(.12f,.0f,local.z);
            float hood=step(1.88f,2.04f,local.y);
            V blue=V(.89f,.996f,1.071f)*col+V(0,5,13);
            blue=mix(blue,V(129,152,185)+V(12)*cabin,
                 hood*step(.44f,.94f,fabsf(local.x))*.61f);
            col=mix(col,blue,shadeIn);
        }
        if(mat==HUB||mat==RIM||mat==ALLOY||mat==BRASS)
            col=mix(col,col*V(.61f,.91f,1.12f)+V(4,8,13),shadeIn*.83f);
        if(mat==HUB){
            float lock=step(.034f,.054f,len((local-RearGlass::spare)*V(1,1,0)));
            col*=.68f+.36f*lock;
        }
        return col;
    }
};
