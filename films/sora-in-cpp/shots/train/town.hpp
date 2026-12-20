#pragma once
#include "optics.hpp"
#include "sky_occlusion.hpp"
// The district is built in metres, one lot at a time. A receding row of apartments,
// the narrow cross streets and the tiled roofs in front of them all have real depth.
// No photographs, textures, map data or mesh files are read.
namespace district {
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
constexpr V glass{31,42,45},iron{39,43,42},zinc{94,107,110},soot{15,20,21};
constexpr V plaster[]={{83,83,74},{76,79,76},{102,102,94},{77,77,67},{84,80,68},{122,123,116},{91,82,76},{82,85,82},{106,102,91},{104,109,109},{99,92,81},{103,100,85}};
constexpr V roofing[]={{38,47,53},{42,54,57},{55,55,58},{42,47,56},{33,44,48},{51,48,48},{56,49,50},{48,46,47},{44,55,56},{51,52,56}};
struct Lot {
    Mesh m;
    float x,z,r;
    int detail;
    V lo{1e8f,1e8f,1e8f},hi{-1e8f,-1e8f,-1e8f};
    RNG rng;
    Lot(float x,float z,float r,U k):x(x),z(z),r(r),detail(z<34?3:z<54?2:z<80?1:0),rng(k){}
    // Re-site a property by a surveyed reference corner. Street azimuth,
    // front setback, storey height and depth are independently adjustable.
    void move(V a,V b,V scale={1,1,1},float yaw=0){
        for(auto& n:m.vertices){
            V q=(n.p-a)*scale;
            n.p=b+V(q.x*cosf(yaw)-q.z*sinf(yaw),q.y,q.x*sinf(yaw)+q.z*cosf(yaw));
        }
        x+=b.x-a.x;z+=b.z-a.z;
    }
    // Broad walls are subdivided for diffuse visibility. This preserves contact
    // under the overhangs, downpipes and narrow open balconies after projection.
    void panel(V a,V b,V c,V d,V ca,V cb,V cc,V cd){
        float w=len(b-a),h=len(d-a);
        if(detail<1||w<.6f||h<.55f||w*h<2.5f){m.shade(a,b,c,d,ca,cb,cc,cd);return;}
        float pitch=detail==3?.235f:detail==2?.39f:.68f;
        int nx=min(48,2+int(w/pitch)),ny=min(45,2+int(h/pitch));
        m.grid(nx,ny,[&](float u,float v){
            V pos=mix(mix(a,b,u),mix(d,c,u),v);
            V base=mix(mix(ca,cb,u),mix(cd,cc,u),v);
            return Node{pos,base};
        });
    }
    void cube(V o,V size,V paint,float k=.86f){
        // Opposed faces differ in skylight because of the grey bank to camera left.
        V i=X*size.x,j=Y*size.y,q=Z*size.z;
        panel(o,o+i,o+i+j,o+j,paint*k,paint*(k+.03f),paint*1.05f,paint);
        panel(o,o+q,o+q+j,o+j,paint*(k*.78f),paint*(k*.7f),paint*.88f,paint*.77f);
        panel(o+i,o+i+q,o+i+q+j,o+i+j,paint*(k*.84f),paint*(k*.69f),paint*.77f,paint*.87f);
        m.quad(o+j,o+j+i,o+j+i+q,o+j+q,paint*1.06f);
        if(size.y<.8f)m.quad(o,o+i,o+i+q,o+q,paint*.53f);
    }
    void beam(V a,V b,float w,V col){
        V axis=norm(b-a);
        V i=norm(cross(axis,fabs(axis.x)>.8f?Z:X))*(w*.5f),j=cross(i,axis);
        m.quad(a-i-j,b-i-j,b+i-j,a+i-j,col);
        m.quad(a+i-j,b+i-j,b+i+j,a+i+j,col*.75f);
        m.quad(a+i+j,b+i+j,b-i+j,a-i+j,col*.83f);
        m.quad(a-i+j,b-i+j,b-i-j,a-i-j,col*.69f);
    }
    void pole(V a,V b,float w,V c){
        beam(a,b,w,c);
        if(detail>=2)beam(a-X*(w*.42f)-Z*(w*.16f),b-X*(w*.42f)-Z*(w*.16f),w*.24f,c*1.25f);
    }
    void pipe(V p,float h,V tint){
        pole(p,p+Y*h,.084,tint);pole(p+Y*h,p+Y*(h+.14)+Z*.18f,.084,tint);
        if(detail==3)for(float y=.8;y<h;y+=1.6f)cube(p+Y*y-V(.065f,0,.065f),{.13,.032,.13},tint*.64f);
    }
    void window(V p,float w,float h,bool flank=false,int panes=2,int material=-1){
        V dir=flank?Z:X,out=flank?X:-Z;
        if(flank&&panes<0){panes=abs(panes);out=-X;}
        float val=rng(.69,1.26);
        int type=material<0?rng.pick(7):material;
        V back;
        switch(type){
            case 0: back={13,18,21};break;
            case 1: back={60,71,75};break;
            case 2: back={67,76,73};break;
            case 3: back={56,55,53};break;
            case 4: back={94,101,99};break;
            case 5: back={28,35,36};break;
            default:back={28,45,42};break;
        }
        back*=val;
        V border=rng.chance(.7f)?V(28,32,32):V(59,62,60);
        auto plane=[&](float a,float b,float c,float d,float depth,V color,V top){
            V o=p+dir*a+Y*b+out*depth,dx=dir*c,dy=Y*d;
            m.shade(o,o+dx,o+dx+dy,o+dy,color,color,top,top);
            if(depth>=.026f&&depth<.039f)for(int k=1;k<=4;k++)m.vertices[m.vertices.size()-k].finish=flank?-2.f:-1.f;
        };
        int l=detail;
        plane(-.04,-.05,w+.08,h+.10,.012,border,border*.77f);
        plane(.02,.015,w-.04,h-.03,.026,back*.83f,back);
        if(l<1)return;
        plane(.012,h-.09,w-.024,.09,.032,back*.81f,back*.47f);
        plane(-.075,-.08,w+.15,.043,.046,border*1.39f,border*1.78f);
        if(l>=2){
            plane(-.08,-.116,w+.16,.035,.048,border*.71f,border*.68f);
            plane(-.038,-.01,.025,h,.047,border*1.5f,border*1.3f);
            plane(w-.008,-.01,.028,h,.047,border*.71f,border);
            if(type>=1&&type<=4){
                // Narrow vertical values imply the slats of a curtain in the shade.
                int n=int(w*8);
                for(int i=0;i<n;++i){
                    float g=rng(.78f,1.16f);
                    float xx=.03f+i*(w-.06f)/n;
                    plane(xx,.04,.049,h-.18,.036,back*g*.83f,back*g*.93f);
                }
                if(rng.chance(.25f))plane(w*.39,.04,w*.16f,h-.16,.037,back*.56f,back*.59f);
            }else{
                plane(.034,h*.54f,w-.07f,.055f,.034,back*1.08f,back*1.21f);
            }
            if(rng.chance(.41)){
                plane(-.11,h+.04,w+.22,.12,.10,border*1.6f,border*1.8f);
                plane(-.10,h+.035,w+.20,.033,.11,border*.75f,border*.5f);
            }
        }
        for(int j=1;j<panes;++j)plane(w*j/panes-.019f,0,.036f,h,.047,border*.86f,border);
        if(l>=3&&rng.chance(.21f)){
            float b=rng(.21f,.91f)*h;
            plane(.008,h-b,w-.016,b,.072,V(72,72,66),V(82,82,76));
            for(float j=.025f;j<b;j+=.066f)plane(0,h-b+j,w,.014,.079,V(44,45,42),V(53,53,49));
        }
    }
    void aircon(V p){
        V pale=V(119,121,114)*rng(.74,1.08);
        cube(p,{.76,.51,.33},pale);
        cube(p+V(.52,.05,-.023),{.16,.37,.042},pale*.79f);
        if(detail<2)return;
        for(int j=0;j<15;++j){
            float y=.024f*(j-7);
            float w=sqrtf(max(.0001f,sq(.18f)-y*y));
            m.quad(p+V(.237f-w,.23f+y,-.029),p+V(.237f+w,.23f+y,-.029),p+V(.237f+w,.246f+y,-.029),p+V(.237f-w,.246f+y,-.029),V(42,45,41));
        }
        beam(p+V(.75,.07,.14),p+V(.84,.07,.30),.038,pale*.9f);
    }
    void balcony(V p,float w,float d,V wall,int style=0){
        cube(p+V(-.08,-.19,-d),{w+.16f,.19f,d+.04f},wall*.88f);
        int n=max(2,int(w/1.1f));
        V metal=V(100,103,101)*rng(.66,1.05);
        for(int j=0;j<=n;++j)pole(p+V(w*j/n,0,-d),p+V(w*j/n,1,-d),.05f,metal);
        beam(p+V(0,1,-d),p+V(w,1,-d),.078,metal);
        beam(p+V(0,1,0),p+V(0,1,-d),.066,metal);
        beam(p+V(w,1,0),p+V(w,1,-d),.066,metal);
        beam(p+V(0,.12,-d),p+V(w,.12,-d),.05,metal*.67f);
        if(style==0)cube(p-Z*d,{w,.85f,.11f},wall*.91f);
        if(style==1){
            for(float i=.13;i<w;i+=.14f)beam(p+V(i,.08,-d),p+V(i,.97,-d),.028f,metal*.7f);
        }
        if(style==2)for(int j=0;j<n;++j){
            V a=p+V((w*j)/n+.012f,.13,-d+.036),b=a+X*(w/n-.024f),up=Y*.758f;
            m.shade(a,b,b+up,a+up,metal*.53f,metal*.57f,metal*.86f,metal*.83f);
        }
        if(detail>1&&rng.chance(.5))aircon(p+V(.12,.01,-.44));
    }
    // Roof faces receive raised tile courses, ridges, verge flashing and gutters.
    void tiles(V a,V b,V c,V d,V paint,float count,float phase=0,bool glazed=false){
        // One texture coordinate follows the tile course, the second the
        // actual length in metres along each row, even at cut hips. Raise
        // each lip on the near roofs so it can hide the tile below it.
        int n=max(2,min(36,int(len(b-a)*3)));
        V across=norm(b-a),normal=norm(cross(b-a,d-a));
        if(normal.y<0)normal=-normal;
        float span=.194f+.067f*rnd(U(abs(paint.x)*37+abs(paint.y)*51));
        if(z<12)span=.269f;
        float pitch=len((d+c-a-b)*.5f)/max(count,1.f);
        auto node=[&](float u,float v,float amount,float factor){
            V p=mix(mix(a,b,u),mix(d,c,u),v);
            V surface=p+normal*amount;
            float row=dot(p,across)/span;
            float rain=noise(row*.29f,phase*.42f+v*count*.42f)-.5f;
            V tint=paint*((.91f+.081f*u+.11f*v+.134f*rain)*factor);
            return Node{surface,tint,(glazed?258.f:2.f)+phase+v*count,row};
        };
        if(z<18.1f&&count<87.f&&count>=6){
            float lip=min(.0066f,.073f*pitch);
            int first=int(phase),last=int(ceilf(phase+count));
            n=max(4,n/2);
            for(int k=first;k<last;++k){
                float lo=max(0.f,(k-phase)/count),hi=min(1.f,(k+1-phase)/count);
                if(hi-lo<.0001f)continue;
                for(int j=0;j<3;++j){
                    float h=(j==1?lip:j==0?-lip*.47f:-lip*.26f);
                    float v=j<2?lo:hi;
                    float gain=j==1?1.043f:j==0?.71f:.951f;
                    for(int i=0;i<=n;i++){
                        float u=float(i)/n;
                        auto data=node(u,v,h,gain);
                        U ix=m.vertices.size();
                        m.vertices.push_back(data);
                        if(i&&j)m.quad(ix-n-2,ix-n-1,ix,ix-1);
                    }
                }
            }
        }else{
            int steps=max(1,min(23,int(len(d-a)*4)));
            m.grid(n,steps,[&](float u,float v){return node(u,v,0,1);});
        }
    }
    void slope(V a,V b,V c,V d,V paint,bool courses=true){
        float width=len(b-a);
        if(detail>=1&&courses){
            V axis=norm(d+c-a-b);
            float pitch=.139f+.053f*(1-sat(axis.y*1.93f));
            pitch*=.91f+.24f*rnd(U(abs(paint.y)*12.73f+abs(paint.z)*1.47f));
            if(z>34)pitch*=1.24f;
            if(z<22)pitch*=.65f+.094f*smooth(9,21,z);
            if(z<13)pitch*=.88f;
            float count=max(4.f,len((d+c-a-b)*.5f)/pitch);
            tiles(a,b,c,d,paint,count);
            V toward=norm(cross(b-a,d-a));
            if(toward.y<0)toward=-toward;
            if(detail>=2){
                int mcols=int(width/.27);
                for(int j=1;j<mcols;++j){
                    float u=float(j)/mcols;
                    V from=mix(a,b,u)+toward*.004f,to=mix(d,c,u)+toward*.004f;
                    V delta=norm(b-a)*rng(.007,.016);
                    m.quad(from,to,to+delta,from+delta,paint*rng(.68f,1.24f));
                }
            }
        }else panel(a,b,c,d,paint*.88f,paint*.94f,paint*1.07f,paint*1.12f);
        beam(a,b,.092f,paint*.75f);
        beam(d,c,.13f,paint*1.19f);
        if(detail>=1){beam(a,d,.097f,paint*1.25f);beam(b,c,.097f,paint*1.25f);}
    }
    void roof(V p,float w,float d,float rise,V paint,int shape){
        // p is the front-left eave at the wall.
        V a=p+V(-.32,0,-.36),b=a+X*(w+.64f),c=b+Z*(d+.72f),e=a+Z*(d+.72f);
        V fascia=paint*.78f;
        if(shape==0){
            V l=(a+b)*.5f+Y*rise,r=(c+e)*.5f+Y*rise;
            m.tri(a+Z*.28f,b+Z*.28f,l+Z*.28f,mix(paint,V(83,84,81),.62f));
            slope(a,e,r,l,paint*.90f);slope(b,c,r,l,paint);
            beam(a,l,.18f,fascia);beam(l,b,.18f,fascia);
            if(detail>1){beam(a+Y*.04f-Z*.037f,l+Y*.04f-Z*.037f,.064f,paint*1.32f);beam(l+Y*.04f-Z*.037f,b+Y*.04f-Z*.037f,.064f,paint*1.32f);}
        } else if(shape==1){
            V l=(a+e)*.5f+Y*rise,r=(b+c)*.5f+Y*rise;
            m.tri(a,e,l,fascia);m.tri(b,c,r,fascia);
            slope(a,b,r,l,paint);slope(e,c,r,l,paint*.93f);
        } else if(shape==2){
            float inset=min((w+.61f)*.44f,d*.4f);
            V l=(a+e)*.5f+Y*rise+X*inset,r=(b+c)*.5f+Y*rise-X*inset;
            slope(a,b,r,l,paint);slope(e,c,r,l,paint*.93f);
            m.tri(a,e,l,paint*1.1f);m.tri(b,c,r,paint*.8f);
        } else {
            cube(a-Y*.04f,{w+.64f,.16f,d+.72f},paint);
            if(detail>1&&rng.chance(.46f))aircon(p+V(.52,.13,.52));
        }
        if(shape!=0)beam(a-Y*.067f,b-Y*.067f,.123f,fascia*.76f);
        if(detail>1)beam(a-Y*.01f,b-Y*.01f,.062f,paint*1.21f);
    }
    void wall(V p,float w,float d,float h,V paint){
        cube(p,{w,h,d},paint,.58f);
        V tint=paint*.66f;
        // Deep shadow underneath the eave using a thin vertex-painted plane.
        V q=p+V(0,h-.48f,-.006f),x=X*w,y=Y*.47f;
        m.shade(q,q+x,q+x+y,q+y,paint*.96f,paint,tint,tint*.87f);
        if(detail<2)return;
        for(float height=2.72f;height<h-.4f;height+=2.71f){
            cube(p+V(-.026f,height,-.088f),{w+.052f,.058f,.09f},paint*.87f);
        }
        if(detail>=3){
            for(float h0=.07f;h0<h-.4f;h0+=.15f){
                V a=p+V(.03f,h0,-.006f),b=a+X*(w-.06f);
                m.quad(a,b,b+Y*.011f,a+Y*.011f,paint*(.52f+.31f*h0/h));
            }
        }
    }
    void antenna(V p,float h,bool aerial=true){
        V metal=V(38,46,49);
        pole(p,p+Y*h,.041f,metal);
        if(aerial){
            V a=p+Y*(h-.22f)-X*.86f;
            beam(a,a+X*1.64f,.026,metal);
            for(int i=0;i<7;++i){
                V o=a+X*(.224f*i);
                beam(o-Y*.084f-Z*.4f,o+Y*.084f+Z*.4f,.027,metal);
            }
            beam(a+Y*.46f+X*.8f,a+Y*.15f+X*1.23f,.032f,metal);
        }
    }
    // Add the little cast shadows, gutters, split panels and roof furniture that
    // accumulate along this railway. The ornamentation has its own random sequence.
    void fittings(V p,float w,float d,float high,int shape,V wall,V deck){
        RNG r(U(73171+std::abs(p.x*7371+p.z*517)));
        V pipeCol=mix(wall,V(105,107,101),.44f);
        float f=r(.62f,1.f);
        V edge=mix(deck,V(127,135,134),r(.1f,.7f))*f;
        V end=p+Y*high;
        if(shape==3){
            // Parapet, masonry cap and rooftop tanks.
            cube(end+V(-.08f,.12f,-.21f),{w+.16f,.18f,.19f},wall*1.12f);
            cube(end+V(-.11f,.29f,-.24f),{w+.22f,.057f,.28f},pipeCol*1.34f);
            if(r.chance(.6f))cube(end+V(w*.66f,.17f,d*.51f),{.98f,.47f,1.4f},wall*.8f);
        }else{
            if(shape==0){
                // Gable shutters and a shadowed vent on the exposed masonry.
                V g=end+V(w*.5f-.22f,.13f,-.16f);
                cube(g,{.44f,.23f,.1f},deck*.68f);
                for(int j=0;j<3;++j)cube(g+V(.03f,.04f+.064f*j,-.024f),{.38f,.023f,.03f},edge);
                beam(end+V(-.19f,-.08f,-.13f),end+V(w+.19f,-.08f,-.13f),.09f,edge);
                beam(end+V(-.21f,-.16f,-.15f),end+V(w+.21f,-.16f,-.15f),.055f,deck*.61f);
            }else{
                beam(end+V(-.30f,-.11f,-.39f),end+V(w+.30f,-.11f,-.39f),.075f,edge*1.19f);
                beam(end+V(-.30f,-.18f,-.365f),end+V(w+.30f,-.18f,-.365f),.065f,deck*.54f);
                for(float k=.22f;k<w;k+=.72f){
                    V a=end+V(k,-.22f,-.34f);
                    beam(a,a+V(0,.19f,-.075f),.045f,deck*.68f);
                }
            }
            if(r.chance(.29f))cube(end+V(w*.73f,.25f,d*.36f),{.27f,.71f,.24f},wall*1.23f);
        }
        if(detail>1){
            V x0=p+V(w-.14f,0,-.13f);
            pipe(x0,high-.17f,pipeCol*.73f);
            beam(x0+Y*(high-.25f),x0+Y*high-Z*.18f,.08f,pipeCol*.78f);
            if(r.chance(.54f)){
                V a=p+V(.29f,high-1.62f,-.3f);
                cube(a,{.64,.46,.34},V(124,128,125));
                cube(a+V(.05,.095,-.02),{.35,.28,.03},V(67,75,75));
                cube(a+V(-.06,-.05,-.04),{.78,.057,.42},V(59,61,61));
                beam(a+V(.61,.32,.12),a+V(.91,.32,.19),.044f,V(93,94,93));
                beam(a+V(.91,.32,.19),a+V(.91,-.47,.19),.043f,V(114,119,116));
            }
            for(int i=1;i<=int(high/2.7f);i++){
                float ht=2.72f*i-.28f;
                if(ht+1.f>high)break;
                V s=p+V(.19f,ht,.04f);
                if(r.chance(.65f)){
                    // A narrow awning over the lower row of windows.
                    V a=s+V(-.23f,0,-.14f);
                    float width=w*r(.5f,1.f);
                    cube(a+V(0,0,-.52f),{width,.095f,.64f},deck*1.19f);
                    beam(a+V(0,.09f,-.56f),a+V(width,.09f,-.56f),.037f,pipeCol);
                    beam(a+V(0,-.057f,-.54f),a+V(width,-.057f,-.54f),.045f,deck*.45f);
                    for(int j=0;j<3;++j){
                        V b=a+X*(width*(.09f+.4f*j));
                        beam(b-Y*.34f,b-Z*.5f,.04f,deck*.85f);
                    }
                }
                // Service runs on the visible flank.
                for(int side:{-1,1}){
                    V q=p+V(side<0?-.085f:w+.085f,ht,.17f);
                    beam(q,q+Z*(d-.32f),.041f,deck);
                    beam(q+Y*.058f,q+Z*(d-.32f)+Y*.058f,.028f,pipeCol);
                }
            }
            if(r.chance(.8f)){
                for(int side:{-1,1}){
                    V q=p+V(side<0?-.064f:w+.064f,high-.1f,d*r(.14f,.64f));
                    beam(q,q-Y*high,.072f,wall*.7f);
                    beam(q,q+Z*.27f-Y*.22f,.08f,wall*1.18f);
                    beam(q+Z*.26f-Y*.22f,q+Z*.26f-Y*high,.075f,wall*1.18f);
                }
            }
        }
        if(detail>=1){
            if(r.chance(.34f)){
                float high0=high-2.43f;
                V a=p+V(w*.28f,high0,-.81f);
                float span=w*.61f;
                beam(a+Y*1.51f,a+X*span+Y*1.51f,.037f,pipeCol*1.3f);
                beam(a,a+Y*1.55f,.043f,pipeCol);
                beam(a+X*span,a+Y*1.55f+X*span,.042f,pipeCol);
                if(r.chance(.6f)){
                    for(float k=.26f;k<span-.3f;k+=r(.31f,.75f)){
                        V o=a+V(k,1.48f,-.044f);
                        float ht=r(.42f,.89f);
                        V tint=mix(wall,V(160,170,173),r(.1,.7));
                        m.shade(o,o+X*.26f,o+X*.27f-Y*ht,o+X*.014f-Y*(ht-.056f),tint,tint*.83f,tint*.77f,tint*.89f);
                    }
                }
            }
            V bottom=p+V(.3f,.1f,-.93f);
            cube(bottom,{w*.63f,.19f,.93f},wall*.48f);
            if(r.chance(.58f))cube(bottom+V(.09f,.19f,0),{.13f,2.16f,.13f},pipeCol*.73f);
        }
    }
    void van(V p,float angle,V paint){
        size_t first=m.vertices.size();
        cube(p+V(-.79,.16,-1.61),{1.58,.71,3.22},paint);
        cube(p+V(-.75,.77,-1.29),{1.50,.86,2.65},paint);
        cube(p+V(-.71,.99,-1.32),{1.42,.54,.046},glass);
        for(int s:{-1,1}){
            cube(p+V(s*.761f,1.02,-1.16),{.028,.51,1.19},glass);
            cube(p+V(s*.64f-.101f,.51,-1.64),{.21,.17,.071},V(151,150,127));
            cube(p+V(s*.79f-.06f,1.07,-1.31),{.12,.13,.14},paint*.83f);
        }
        cube(p+V(-.37,.38,-1.63),{.74,.23,.056},V(51,55,55));
        cube(p+V(-.17,.24,-1.64),{.34,.145,.048},V(163,162,132));
        for(size_t k=first;k<m.vertices.size();++k){
            V q=m.vertices[k].p-p;
            m.vertices[k].p=p+V(q.x*cosf(angle)-q.z*sinf(angle),q.y,q.x*sinf(angle)+q.z*cosf(angle));
        }
    }
#include "parcel.hpp"
    void gablePorch(V p,float w,float height,V paint,V tile){
        wall(p,w,1.65f,height,paint);
        roof(p+Y*height,w,1.65f,.83f,tile,0);
        window(p+V(.58,height-1.49f,.0),w*.54f,1.04f,false,2,4);
        beam(p+V(.11,height-1.62f,-.19),p+V(w-.11f,height-1.62f,-.19),.067f,iron);
        pipe(p+V(w-.22f,0,-.11),height,paint*.86f);
        cube(p+V(.13,height-1.74f,-.21),{w-.26f,.125f,.26f},paint*.76f);
    }
    void house(float w,float depth,float floors,int shape,int style,V paint,V roofcolor,float feet=0){
        V p=V(x-w/2,feet,z);
        float height=floors*2.72f+.16f;
        wall(p,w,depth,height,paint);
        for(int i=0;i<(int)floors;++i){
            V a=p+Y*(2.72f*i);
            bool open=style==1&&i!=0;
            int slots=w>7?3:2;
            for(int j=0;j<slots;++j){
                float wx=w/slots*rng(.46f,.77f),wy=rng(.91f,1.37f)+(open?.68f:0);
                if(rng.chance(.22f)&&slots>2)continue;
                window(a+V(w/slots*(j+.5f)-wx/2,open?.22f:.83f,0),wx,wy,false,wx>1.2f?2:1);
            }
            if((style==2||open)&&i>0)balcony(a+V(.16f,.01f,0),w-.32f,.73f,paint,rng.pick(3));
            if(detail>0){
                for(int side=0;side<2;++side){
                    V b=a+V(w*side,1.02,.38f);
                    window(b,1.25f,.92f,true,side?2:-2);
                    if(rng.chance(.59f))window(b+Z*(depth*.53f),1.3f,1.08f,true,side?2:-2);
                }
            }
        }
        if(detail>1){
            pipe(p+V(.15f,0,-.13f),height,paint*.89f);
            if(rng.chance(.6f))aircon(p+V(w-.91f,.16f,-.42f));
        }
        roof(p+Y*height,w,depth,shape==3?.1f:rng(.76f,1.54f),roofcolor,shape);
        if(detail>=1||rng.chance(.35f))fittings(p,w,depth,height,shape,paint,roofcolor);
        if(rng.chance(.22f))antenna(p+V(w*.26f,height+.45f,depth*.26f),rng(1.34f,2.63f));
    }
    void bush(V center,V extent,V tint,int clusters){
        int ring=detail>1?9:6;
        for(int n=0;n<clusters;++n){
            float th=2.399963f*n;
            float vh=rng(-.93f,1.f),vr=sqrtf(1-vh*vh);
            V p=center+V(cosf(th)*vr,vh,sinf(th)*vr)*extent*rng(.51f,1.11f);
            V sz=V(rng(.31f,.56f),rng(.21f,.48f),rng(.3f,.6f))*extent;
            float bright=rng(.51f,1.01f)*(.66f+vh*.37f);
            m.grid(ring,5,[&](float i,float j){
                float el=(j-.5f)*PI,a=i*PI*2;
                V q=V(cosf(a)*cosf(el),sinf(el),sinf(a)*cosf(el));
                return Node{p+sz*q*rng(.87f,1.19f),tint*(bright*(.83f+.53f*q.y)*rng(.76f,1.16f))};
            });
            if(detail>=2){
                for(int i=0;i<55;++i){
                    V n=norm(V(rng(-1,1),rng(-.33,1),rng(-1,.2f)));
                    V a=p+sz*n*rng(.88,1.21),b=a+V(rng(.03,.14),rng(-.04,.08),rng(-.08,.09));
                    V c=a+V(rng(-.041f,.07f),rng(.03,.13),rng(-.04,.06));
                    m.tri(a,b,c,tint*(bright*rng(.77,1.92)*(1+n.y*.34f)));
                }
            }
        }
    }
    void hedge(float w,float h){
        V color=V(rng(27,46),rng(44,69),rng(13,33));
        cube({x-w*.5f,0,z},{w,h*.62f,1},color*.44f);
        for(int i=0;i<int(w)+2;++i)bush({x-w*.5f+.97f*i,h*.73f,z+.15f},{1,h*.34f,.75},color,6);
    }
    void hydrantPole(V p,float h){
        pole(p,p+Y*h,.16f,V(76,78,72));
        for(int i=0;i<4;++i){
            V a=p+Y*(h-1.23f*i)-X*.68f;
            beam(a,a+X*1.36f,.075f,V(44,48,46));
            for(int j=0;j<3;++j){
                cube(a+X*(.13f+.51f*j),{.066,.19,.075},V(80,90,90));
            }
        }
        cube(p+V(-.45,h-2.04f,-.19),{.37,.73,.38},V(77,80,78));
    }
};
struct Town{
    vector<Lot> lots;
    RNG plan{0xbab4a};
    Lot& lot(float x,float z,float r=10){
        return lots.emplace_back(x,z,r,plan.n++*53141u);
    }
    void hill(){
        // A foothill blanketed with small two-storey lots and intermittent taller walk-ups.
        for(int row=0;row<12;++row){
            float z=34.f+row*8.3f;
            float x=-z*.98f;
            while(x<76+z*1.02f){
                float w=plan(2.68f,4.81f);
                x+=w*.5f;
                float crossSt=std::abs(std::remainder(x-27.f,22.f));
                if(row<2&&crossSt<2.9f){x+=w*.5f+1;continue;}
                float front=z+plan(-.91f,1.42f);
                auto& block=lot(x,front);
                float slope=0;
                float floors=plan.chance(.52f)?3:2;
                if(row>=5&&plan.chance(.14f))floors=3;
                if(row==0&&x>-2&&x<42)floors=2;
                if(row==0&&x>44&&x<51)floors=3;
                if(row==1&&x>43&&x<52)floors=3;
                int shape=plan.chance(.19f)?3:plan.pick(3);
                block.house(w,plan(3.24f,5.54f),floors,shape,plan.pick(3),plaster[plan.pick(12)]*plan(1.01f,1.32f),roofing[plan.pick(10)]*plan(.76f,1.39f),slope);
                float ang=plan(-.38f,.36f);
                float cornice=4.61f+1.27f*smooth(34,104,z)+.53f*sinf(x*.105f+z*.063f)+plan(-.72f,.67f);
                if(x>36&&x<55&&z>44)cornice+=.22f;
                if(z>92&&plan.chance(.12))cornice+=.54f;
                float channel=smooth(17,-4,x)+.58f*smooth(64,89,x);
                channel*=smooth(35,58,z);
                cornice-=.58f*channel;
                float scale=plan(.48f,.66f);
                cornice-=.034f*max(0.f,z-43)+.18f;
                cornice+=.24f*sinf(x*.27f)+.35f*smooth(33,57,z)*smooth(106,66,z);
                float base=cornice-(.15f+floors*2.72f)*scale;
                for(auto& a:block.m.vertices){
                    float dx=a.p.x-x,dz=a.p.z-z-2;
                    a.p.x=x+dx*cosf(ang)-dz*sinf(ang);
                    a.p.z=z+2+dz*cosf(ang)+dx*sinf(ang);
                    a.p.y=base+a.p.y*scale;
                }
                if(row<4&&plan.chance(.31f))block.bush({x-w*.42f,slope+2.2f,front-1.22f},{1.6f,1.35f,1.25f},V(27,45,26),11);
                x+=w*.5f+plan(.25f,1.19f);
            }
        }
        for(float x=-30;x<125;x+=plan(13,31)){
            float z=plan(36,77);
            auto& l=lot(x,z);
            l.hydrantPole({x,0,z},plan(5.86,7.46));
        }
        for(float xx:{5.f,25.7f,38.9f,67.f,85.f}){
            auto& street=lot(xx,15,31);
            street.cube({xx-1.8f,-.3f,14},{3.6f,.306f,76},V(36,39,41));
            for(int wing:{-1,1}){
                street.beam({xx+wing*1.61f,.03f,14},{xx+wing*1.61f,.03f,56},.063f,V(113,110,100));
                for(int h=0;h<3;h++){
                    float level=5.3f+h*.31f;
                    V a(xx+wing*1.4f,level,24),b(xx+wing*1.4f,level-1.7f,32),c(xx+wing*1.4f,level+.56f,49);
                    if(h==0)street.pole(a,a-Y*6.34f,.077,V(56,61,61));
                    V last=a;
                    for(int j=1;j<=14;++j){
                        auto next=bez(a,b,c,j/14.f);street.beam(last,next,.022f,V(25,30,31));last=next;
                    }
                }
            }
        }
        // Two steel lattice towers and their longer transmission lines.
        for(V p:{V(85.6f,-1.0f,30.9f),V(17.3f,-2.43f,89)}){
            auto& t=lot(p.x,p.z);
            for(int j=0;j<9;j++){
                float a=1.1f-.088f*j,b=a-.088f,h=1.19f*j;
                for(int i:{-1,1})for(int k:{-1,1}){
                    V v=p+V(i*a,h,k*a),w=p+V(i*b,h+1.19f,k*b);
                    t.beam(v,w,.079f,iron);t.beam(v,w-X*(2*i*b),.043f,iron);
                    if(j%2==0)t.beam(v,v-X*(2*i*a),.065f,iron);
                    if(j==6||j==8)t.beam(v,v+X*(.29f*i),.061f,iron);
                }
            }
        }
    }
#include "frontage.hpp"
#include "first_street.hpp"
#include "neighborhood.hpp"
#include "dormer.hpp"
#include "northstreet.hpp"
#include "hillside.hpp"
#include "facing.hpp"
#include "crest.hpp"
#include "last_yard.hpp"
    void houses(){
        auto house=[&](float x,float z,float w,float d,float h,int type,V wall,V roof,int balcony=0){
            auto& a=lot(x,z);
            if((x>14&&x<23)||(x>41&&x<54)||(x>69&&x<75)||abs(x+4.5f)<.01f||abs(x-8.1f)<.01f)return;
            a.house(w,d,h,type,balcony,wall,roof);
            float shift=x<12.f?-.34f:-.66f;
            float yaw=x<20.f?-.23f+.34f*std::sin(x*1.85f):.21f*std::sin(x*2.3f);
            a.move({x,0,z},{x,shift,z},{1,1,1},yaw);};
        house(-14,19,7,6,2,2,{89,84,73},roofing[1]);
        house(-9.1,26.6,7,7,2,1,{108,111,108},roofing[5],2);
        house(-4.5,16.7,5.3,4,2,0,{73,78,77},roofing[0]);
        house(-1.7,24.7,6.5,5.8,2,1,{90,86,81},roofing[6]);
        house(6.4,27,8.5,4,2,2,{95,96,89},roofing[8]);
        house(8.1,19,4.4,6,2,0,{103,99,96},roofing[0]);
        house(11,26.4,4.4,6,2,1,{74,83,75},roofing[3]);
        house(17,22,6.9,6,2,0,{91,83,72},roofing[6]);
        house(22.84,20,4.82,5.4,2,0,{90,88,78},roofing[7]);
        house(22.75,26.5,5,4.3,2,0,{99,93,90},roofing[6]);
        house(30.1,28.2,5.4,5,2,0,{119,102,93},roofing[9]);
        house(38,29,4.54,4.3,2,2,{87,86,80},roofing[1]);
        house(43.2,26,4.52,6.4,1.84,2,{98,100,94},roofing[0],1);
        house(33.4,29,4.31,3.42,1.76,2,{94,102,102},roofing[2]);
        house(50.4,25.4,5.3,6.5,2,1,{99,92,84},roofing[4]);
        house(46.5,22.94,5.55,5.8,2.11,2,{132,126,115},roofing[2],1);
        house(53.8,27.5,5.75,6,2,2,{127,125,118},roofing[6],1);
        house(61.3,26,6,4.8,2,2,{100,109,112},roofing[0]);
        house(72,22,6.54,6.3,1.5,1,{75,78,70},roofing[4]);
        house(73.25,29.2,6.43,4.5,2,1,{99,101,94},roofing[7],1);
        house(86.1,24.4,5.3,5.3,2,2,{105,116,116},roofing[2]);
        house(91.2,29,6,4,2,0,{96,103,110},roofing[9],1);
        house(81.5,30.7,6.54,6.7,2,2,{92,87,81},roofing[9]);
        // A first house with a tiny high louver, air conditioner and green tiles.
        gableHouse();
        blueAnnex();
        peachHouse();
        nearSlate();
        dormer();northStreet();boilerHouse();
        apartment();
        {
            auto& l=lot(79,25);
            V p(76.31f,0,24.6f),h(143,145,119);
            l.cube(p,{5.65,6.61,5.53},h,.79f);
            l.roof(p+Y*6.61f,5.65,5.53,.76f,V(53,53,54),2);
            for(int i=0;i<3;++i){
                V win=p+V(.92,.75f+2.06f*i,-.038);
                l.cube(win,{1.99,.95,.07},V(29,33,29));
                l.cube(win+V(.09,.08,-.03),{1.8,.77,.06},V(117,124,113));
                l.beam(win+V(.97,0,-.06),win+V(.97,.95,-.06),.061,V(36,41,39));
                l.cube(win+V(2.41,.01,-.02),{.87,.82,.08},V(33,34,30));
                l.cube(win+V(2.51,.09,-.042),{.67,.66,.04},V(112,113,99));
                if(i==1)l.cube(win+V(2,.0,-.04),{.46,.81,.04},V(63,57,50));
                l.window(p+V(0,.53f+2.22f*i,.91),1.36,.76,true,-2,2);
            }
            l.pipe(p+V(.05,0,-.11),6.24,h*.85f);
            l.cube(p+V(.87f,.19f,-.18f),{2.41f,.18f,.26f},V(34,36,29));
            l.beam(p+V(.04f,4.41f,-.073f),p+V(5.62f,4.41f,-.073f),.024f,V(86,85,69));
            l.beam(p+V(.16f,2.41f,-.069f),p+V(5.36f,2.41f,-.069f),.015f,V(81,81,65));
            l.move(p+V(1.92,5.39,0),{77.12,5.53,18.83},{.87f,.87f,.85f},.022f);
            for(auto& n:l.m.vertices){n.p.x+=.047f*(n.p.y-5.46f);n.c*=V(1.086f,1.071f,1.013f);}
            l.bush({80.8,2.1,15.3},{.89f,.71f,.84f},V(34,43,22),14);
            l.bush({77.1,2.11,16.7},{.68,.69,.84},V(41,51,17),17);
            l.hydrantPole({73.32,0,23},7.3);
        }
    }
    void districtFittings(){
        // Construction at the end of the alleys and the shopfronts beside them.
        {
            auto& a=lot(38.9,23,13);
            V wall(57,59,57);
            for(float xx:{37.4f,40.51f}){
                a.cube({xx,0,15},{.16,1.01,22},wall);
                a.cube({xx-.04f,1.01,15},{.23,.093,22},V(98,99,91));
                for(int i=0;i<5;++i)a.cube({xx-.05f,0,16.6f+i*4.29f},{.25,1.32,.29},wall);
                if(xx<39){
                    a.cube({xx-.63f,1.02f,17.8f},{.63,1.53,11.47},V(23,39,12));
                    for(int k=0;k<9;++k)a.bush({xx-.27f,2.27f,18.1f+k*1.34f},{.59,.45,1},V(37,52,16),6);
                }
            }
            for(float h:{19.7f,24.13f,32.1f,36.9f,40.f})a.cube({37.43,.08,h},{3.24,.042,.045},V(82,91,90));
            a.van({38.99,.02,37.81},-.08,V(83,88,90));
            a.van({40.98,.06,27.1},-.1,V(110,122,125));
            a.cube({40.68,0,14.4},{2.24,.66,7.17},V(42,43,40));
            a.hydrantPole({40.43,0,29.83},7.36f);
            a.hydrantPole({37.44,0,35.22},7.78f);
        }
        for(float x:{10.15f,25.3f,38.93f,50.1f,66.f,73.f}){
            auto& a=lot(x,28,37);
            for(int j=0;j<6;++j){
                float rise=5.4f+.28f*j;
                V p(x-6-j*.22f,rise+.4f,24+j*2.07f),q(x+3,rise-1.71f,31+j*1.7f),r(x+15,rise+1.16f,36+j*2.9f);
                V prior=p;
                for(int k=1;k<=15;++k){
                    V here=bez(p,q,r,k/15.f);
                    a.beam(prior,here,.018f,iron*.54f);
                    prior=here;
                }
            }
            for(float h:{27.1f,35.7f,42.2f}){
                a.cube({x+.45f,0,h},{.17f,2.63f,.23f},V(76,79,76));
                a.cube({x+.19f,2.18f,h-.09f},{.56f,.59f,.09f},V(118,121,111));
                a.cube({x+.24f,2.24f,h-.16f},{.46f,.23f,.04f},V(73,95,103));
            }
        }
        // Overlapping gates and hedges close to the lower sill. They cross the glass
        // faster than the houses and catch glints from each pale patch in the clouds.
        for(float x:{-4.f,3.2f,18.6f,24.7f,29.4f,40.5f,55.6f,79.f}){
            auto& l=lot(x,10.23,7);
            for(int k=0;k<11;++k){
                float z=l.rng(9.8,12.4);
                V p(x+l.rng(-2.8,2.8),0,z);
                float h=l.rng(2.46,3.29);
                if(x>17&&x<50){h-=.74f;}
                l.beam(p,p+Y*(h-.37f),.11,V(43,35,24));
                l.bush(p+Y*h,{.84f,.91f,.77f},V(l.rng(17,38),l.rng(24,54),l.rng(12,31)),6);
            }
        }
    }
#include "city.hpp"
#include "apartment.hpp"
    Town(){
        lots.reserve(842);
        hill();houses();districtFittings();highside();backLanes();localLines();
        firstStreet();gableLane();ridgeLine();endYard();skyline();crestLine();
        // Thin trackside aerials below eye height. Their sweep is independent of the roofline.
        for(float h:{5.12f,5.24f,5.41f,5.59f,5.9f,6.05f,6.078f,6.13f}){
            auto& l=lot(35,9,100);
            float z=6.68f+.34f*h;
            V last(-28,h,z);
            for(int i=1;i<=135;++i){
                V next(-28.f+i,h-.23f*std::abs(sinf(i*.081f+h*.1f)),z);
                float w=.0057f+.0013f*sinf(19.83f*h);
                V jacket=V(39,44,43)*(.86f+.18f*sinf(.42f*i+h));
                l.beam(last,next,w,jacket);
                if(h>6&&i%7==3){
                    V q=mix(last,next,.13f);
                    l.beam(q,q+X*.14f,.013f,V(65,71,70));
                }
                last=next;
            }
        }
        Visibility lighting;
        lighting.light(lots);
        // Direct diffuse light is static in the town. Resolve it here once.
        // Specular light, skylight reflected in glass, and contact shadows
        // are evaluated per visible hit for every subsequent shutter sample.
        for(auto& lot:lots){
            for(auto& n:lot.m.vertices){
                lot.lo=vmin(lot.lo,n.p);lot.hi=vmax(lot.hi,n.p);
                float a=smooth(17,111,n.p.z);
                float scatter=.036f+.17f*a+.071f*smooth(17,49,n.p.z);
                V haze=mix(V(67,79,87),V(126,146,159),sat((n.p.z-15)*.015f));
                float b=sat((n.p.y-2.2f)*.17f);
                float adj=(.65f+.36f*b)*(1+.23f*a);
                float mid=smooth(18.f,35.f,n.p.z);
                V lit=(n.c-V(48))*(1.295f+.13f*a+.334f*mid)+V(46);
                lit+=V(7.6f,6.7f,5.8f)*smooth(17,35,n.p.z)*smooth(3.5f,7.1f,n.p.y);
                lit-=V(3.68f,4.36f,4.33f)*smooth(25,11,n.p.z)*smooth(6.6f,3.f,n.p.y);
                lit*=V(.928f,1,1.071f)*adj;
                V col=mix(lit,haze,scatter);
                col+=V(23,29,35)*smooth(16,43,n.p.z);
                col+=V(4,5,7)*smooth(8,32,n.p.z)*b;
                col+=V(6,8,9)*smooth(4,8,n.p.y)*smooth(25,66,n.p.z);
                col*=1-.13f*smooth(5.4f,2.2f,n.p.y)*smooth(37,11,n.p.z);
                col+=V(6,5,3)*smooth(12,27,n.p.z)*smooth(36,24,n.p.z)*b;
                n.c=col;
            }
        }
        size_t nv=0,nf=0;
        for(auto& l:lots){nv+=l.m.vertices.size();nf+=l.m.faces.size();}
        fprintf(stderr,"Town: %zu lots, %zu vertices, %zu triangles\n",lots.size(),nv,nf);
    }
    void draw(Raster& frame,const Shot&s){
        frame.invZ.fill(-1);
        frame.rgb.fill(V(32,35,34));
        for(auto& l:lots){
            if(l.m.faces.empty())continue;
            float visible=l.hi.z*(874.f/(850*s.field))+.31f;
            if(l.lo.x>s.eyeX+visible||l.hi.x<s.eyeX-visible)continue;
            if((s.eyeY-l.hi.y)*850*s.field>l.hi.z*574.f)continue;
            frame.draw(l.m,[&](Node n){
                V p=s.project(n.p);
                return Node{p,n.c,n.finish*p.z,n.crossfall*p.z};
            });
        }
    }
};
} // namespace district
