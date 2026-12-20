#pragma once
#include "portrait.hpp"
#include "free-hair.hpp"
// A groom is swept from a parted crown to the nape and over the shoulders.
// Five guide groups control the part, halo, volume, back and central fall.
// Interpolate guide curves to place progressively finer locks and strands.
struct Hair : Portrait {
    // Three freely moving guides with progressively greater inertia. Solving a
    // short pre-roll makes any absolute frame independently reproducible.
    array<float,3> drag{};
    FreeHair breeze;
    Hair(Draw& d,const Performance& s):Portrait(d,s){
        if(!s.close)return;
        array<float,3> a{},v{};
        constexpr int steps=128;
        for(int i=0;i<=steps;i++){
            auto p=Performance(s.frame-(steps-i)*.25f);
            breeze.advance(p,i==0);
            float origin=p.headTurn;
            if(!i)a.fill(origin);
            for(int j=0;j<3;j++){
                float omega=21.f-5.f*j;
                float target=j?mix(origin,a[j-1],.18f+.11f*j):origin;
                float acceleration=sq(omega)*(target-a[j])-1.36f*omega*v[j];
                v[j]+=acceleration/120.f;
                a[j]+=v[j]/120.f;
            }
        }
        for(int j=0;j<3;j++)drag[j]=clamp(s.headTurn-a[j],-38.f,38.f);
    }
    using Guide=array<V,15>;
    // Cross sections measured in the local sagittal plane. The occipital
    // mass narrows into the hollow of the neck before it fans out over the
    // collar. This is the tensioned core. Loose fibres can leave its boundary.
    float bustle(float y)const{
        float late=smooth(52.1f,54.71f,time);
        float seat=g((y+69)/49.5f);
        float lower=smooth(-75,-158,y);
        float gust=.084f*s.turnRate+3.17f*sinf(4.2f*time-.037f*y);
        float pressure=g((time-48.65f)/.94f);
        return 110.3f+6.74f*g((y-64)/32.1f)-20.9f*seat+54*lower
                +late*(15.7f+13.4f*seat+26.1f*lower)
                +gust*(.39f*seat+lower)-pressure*(4.04f*seat+16.8f*lower);
    }
    V groom(V q)const{
        if(!s.close)return q;
        if(q.z<-17.f&&q.y>-180){
            float arc=.00376f*sq(q.x);
            float pressure=-q.z+arc-bustle(q.y);
            if(pressure>-11.f){
                float crease=smooth(-14,-37,q.z)*smooth(-179,-132,q.y);
                const float nudge=pressure>11?pressure:sq(pressure+11)/44;
                q.z+=nudge*crease;
            }
        }
        float part=smooth(-54,-13,s.headTurn)*smooth(52.87f,51.85f,time);
        float taut=smooth(15,62,-q.x)*smooth(-202,-43,q.y);
        if(q.x<0) {
            float amount=pos(-q.x-69.8f);
            q.x+=taut*part*amount*.744f;
            float pitch=smooth(-14,27,s.headTurn);
            q.x+=pitch*taut*amount*.38f;
            q.x+=pitch*smooth(-100,-27,q.y)*smooth(-12,73,q.y)*smooth(4,44,-q.x)*5.8f;
            q.x+=.72f*sinf(q.y*.079f+time*3.12f)*part*taut;
            float seated=smooth(-4,-51,q.z)*smooth(-142,-54,q.y);
            q.x+=seated*taut*(17.f*pitch+9.f*part);
        }
        return q;
    }
    V tuck(V p) const {
        V q=H.local(p);
        if(q.x<-55){
            float uncover=smooth(1548,1553,s.frame);
            float veil=smooth(-51,-28,q.y)*smooth(14,1,q.y)*smooth(-36,-18,q.z)*smooth(42,9,q.z);
            q.x+=pos(-q.x-61.3f)*veil*uncover*smooth(-91,-74,q.x);
            q.z-=11.6f*uncover*smooth(26,6,q.y)*smooth(-31,-19,q.z)*smooth(48,6,q.z)*smooth(-92,-71,q.x);
            return H(q);
        }
        if(q.x<58||q.y>8||q.y<-47||q.z<-28||q.z>21)return p;
        float ear=smooth(8,-2,q.y)*smooth(-47,-29,q.y)*smooth(-28,-17,q.z)*smooth(21,6,q.z);
        q.x-=pos(q.x-62.1f)*ear;
        return H(q);
    }
    Guide guide(float side,float u)const{
        // Local root-to-tip paths. The two temples are deliberately different.
        static constexpr V temples[2][11]={
            {{-6,80,68},{-28,77,69},{-46,66,71},{-59,50,70},{-68,34,64},
             {-74,19,54},{-76,8,41},{-77,2,20},{-77,-2,3},{-78,-27,-16},{-77,-64,-18}},
            {{-6,80,68},{17,74,65},{33,54,69},{48,33,62},{61,21,51},
             {71,12,31},{75,5,16},{76,2,4},{78,-4,-14},{79,-27,-23},{76,-64,-25}}
        };
        static constexpr V falls[4][11]={
            {{-7,84,65},{21,87,71},{37,70,76},{54,48,67},{66,33,56},
             {77,23,42},{82,13,22},{83,2,3},{86,-12,-19},{85,-44,-30},{82,-72,-31}},
            {{-8,101,52},{19,105,56},{44,89,61},{61,67,53},{76,51,38},
             {85,37,19},{89,21,1},{91,9,-14},{93,-15,-31},{90,-47,-40},{87,-77,-39}},
            {{-6,120,6},{23,122,9},{52,110,8},{73,87,1},{85,64,-12},
             {92,42,-28},{96,21,-39},{95,-5,-59},{94,-29,-63},{88,-56,-59},{84,-83,-54}},
            {{-7,112,-57},{17,113,-57},{44,104,-65},{64,87,-66},{74,66,-68},
             {77,42,-78},{76,19,-87},{71,-8,-97},{69,-35,-99},{65,-57,-95},{61,-89,-91}}};
        static constexpr V back[11]={{-7,95,-85},{-4,87,-90},{-2,68,-103},{0,56,-114},
            {0,39,-123},{0,18,-130},{0,1,-134},{0,-21,-133},{0,-39,-130},{0,-61,-126},{0,-91,-123}};
        float sweep=smooth(.18f,.77f,u);
        float left=side<0?smooth(27,2,s.headTurn)*smooth(-71,-47,s.headTurn):0;
        float angle=min(1.f,abs(s.headTurn)/85);
        float wind=(s.close?5.6f:12.8f)*sinf(time*3.1f-3.4f*u+side)
                 +4.24f*sinf(time*4.47f-3.3f*u)+.17f*s.turnRate+.58f*drag[2];

        Guide out;
        float part=mix(0.f,5.f,u);
        for(int i=0;i<11;i++){
            V controls[6];
            controls[0]=temples[side>0][i];
            for(int j=0;j<4;j++){
                V a=falls[j][i];
                if(i!=0){
                    a.x*=side;
                    if(side<0){
                        a.x-=smooth(5,1,i)*7.3f;
                        a.z+=smooth(8,3,i)*2.3f;
                    }
                }
                controls[j+1]=a;
            }
            controls[5]=back[i];
            V q=path(part*.2f,controls,6);
            float root=smooth(0,3,i);
            float roll=TAU*(u*3.81f-.066f*i+side*.32f);
            float tilt=cosf(.72f*i+u*11+side);
            // The part emerges from below the mass, with alternating tufts on both sides.
            q.x+=side*(.82f*sinf(i*.7f+13.4f*u)+3.5f*root*sinf(roll));
            q.y+=((3.45f+1.31f*sinf(u*31))*sinf(roll+1.14f)+.94f*tilt)*smooth(9,1,i);
            q.z+=2.31f*root*tilt+2.8f*root*sinf(roll*.71f);
            q.x+=side*(2.51f*sinf(53*u+i*.28f)+.42f*sinf(127*u-i*.72f))*root;
            q.z+=1.82f*cosf(63*u+i*.33f);
            q.y+=1.24f*sinf(77*u+i*.44f+side);
            if(i>=5){
                float tail=smooth(4,10,i)*smooth(.94f,.46f,u)*smooth(.04f,.32f,u);
                q.z+=6*sinf(1.12f*i+11*u)*tail;
                q.x+=side*4.6f*sinf(.71f*i+15*u)*tail;
                q.z+=left*12*smooth(5,9,i)*smooth(.42f,.04f,u)-left*29*smooth(8,10,i);
                q.x+=side*left*6.4f*smooth(5,9,i)*smooth(.45f,.04f,u);
            }
            if(side>0 && i>=5){
                float lift=smooth(.25f,.026f,u);
                q.y+=lift*(4.8f*g((i-6.63f)/1.3f));
                q.z-=11.6f*smooth(6.f,8.f,i)*lift;
            }
            if(i==0&&s.close){
                q.y+=4.4f*smooth(.27f,0,u);
                q.z-=3.5f*smooth(.22f,0,u);
            }
            out[i]=tuck(H(groom(q)));
        }

        float movement=20*smooth(10,71,-s.headTurn);
        // Curves pass behind the shoulders, with a travelling lag from the skull.
        for(int j=0;j<4;j++){
            float f=j/3.f;
            float reach=91+93*f+7*sinf(8*u+4*f+side);
            float x=side*(reach*(1-.87f*powf(u,2.3f))+5.4f*sinf(5*f-3*u+side));
            x+=movement+wind*(.37f+f)+9*sinf(8*u+3*f+time*2.9f);
            float y=-111-f*(201+84*u+24*sinf(31*u))+8*sinf(u*9+f*2);
            float z=-24-102*sweep-62*f+13*sinf(u*9+side+f*6)+52*left*(1-sweep);
            V p=s.torso(x,y,z);
            V start=out[10]+V(side*4,-42,-4.1f);
            float flow=smooth(.16f,1.f,f);
            out[11+j]=mix(start,p,.58f+.42f*flow);
            if(j==0)out[11]=mix(out[11],start,.17f+.42f*angle);
            if(s.close&&j==0)out[11]=H(groom(H.local(out[11])));
            if(s.close){
                float toss=smooth(1545,1561,s.frame)*smooth(1601,1584,s.frame);
                float phase=TAU*(3.27f*u+.64f*f)+3.11f*time;
                out[11+j]+=breeze.offset(side,u,.56f+.44f*f);
                out[11+j].x+=side*toss*(6.f+6.97f*cosf(phase))*(1-.67f*u);
                out[11+j].z+=4.27f*toss*sinf(phase);
            }
        }
        return out;
    }
    static V along(const Guide& line,float v){return path(v,line.data(),15);}
    V color(V p,V tangent,float u,float v,float side,float noiseLevel=1)const{
        V t=unit(tangent),eye=d.cam.view(p);
        float key=dot(t,unit(V(-.31f,.73f,.57f)+eye));
        float sky=dot(t,unit(V(.29f,.86f,.24f)+eye));
        float strip=dot(t,unit(V(.72f,.49f,-.22f)+eye));
        float ribbon=.053f*sinf(124*u+v*9)+.065f*sinf(u*54-14*v)+.11f*cosf(v*6+side);
        float streak=g((key-.033f+ribbon)*7.51f)+.54f*g((sky+.015f-ribbon)*5.8f)+.31f*g((strip-.21f+ribbon)*7.8f);
        float angle=smooth(-.82f,-.14f,t.y);
        float height=smooth(-59,116,p.y);
        float left=smooth(-52,-95,p.x)*smooth(114,-49,p.y);
        float amber=smooth(-54,-103,p.x)*(.5f+.5f*smooth(27,-140,p.y));
        amber*=.47f+.53f*smooth(-61,-12,s.headTurn);
        float backLight=g((p.x+84)/16)*smooth(103,4,p.y);
        float clump=.77f+.224f*sinf(93*u+v*3)+.112f*sinf(u*235+v*9)+.1f*sinf(u*597-v*13);
        clump*=.93f+.27f*sn(37*u-3*v,v*9,12)+.24f*sn(16*u-1.28f*v,v*6,42);
        float blue=smooth(.05f,.42f,u)+.3f;
        V base=V(2.1f,3.1f,8.3f)+V(1.5f,4.4f,7.4f)*height;
        V shaft=V(8,14,23)*(height*.71f+.45f*streak+.22f*blue)*.72f;
        shaft+=V(17,28,41)*(streak+.19f*angle)*(.42f+.67f*height);
        // Two very different apparent sizes of area light across the hair cylinder.
        float cool=dot(t,unit(V(-.44f,.43f,-.49f)+eye));
        float pole=dot(t,unit(V(.88f,.23f,.31f)+eye));
        float sheen=g(9.6f*(ribbon+cool-.09f))+.47f*g(8.4f*(pole-.16f+.47f*ribbon));
        shaft+=V(54,71,99)*(sheen*(.4f+.6f*height));
        float rim=smooth(49,116,p.x)*smooth(55,-18,p.y);
        float wind=1.64f+.37f*sn(u*57,v*3);
        shaft+=V(20,32,46)*(rim*(.15f+1.27f*sq(smooth(-.94f,-.28f,t.y))+wind*sheen));
        shaft+=V(42,43,49)*left+V(91,71,67)*amber*(.75f+.43f*angle)+V(42,28,23)*backLight;
        if(!s.close)shaft+=V(94,17,5)*smooth(36,112,p.y)*smooth(38,-8,time)*(.73f+.27f*sinf(time*.4f));
        float scalp=smooth(-122,-63,p.y);
        if(side<0)shaft*=1-.17f*smooth(-67,-147,p.y);
        if(!s.close)shaft*=.81f;
        float lamp=smooth(-83,-149,p.x)*smooth(51.19f,52.37f,time);
        shaft+=V(71,56,47)*lamp*smooth(-273,-48,p.y);
        float redViolet=smooth(-51,-96,p.x)*smooth(82,8,p.y)*smooth(48,51,time);
        shaft+=V(58,42,34)*redViolet;
        float shade=.78f+.22f*smooth(-.49f,.21f,side);
        float grain=.92f+.091f*sn(u*231,v*29,318);
        V lit=base+shaft*(clump*noiseLevel*grain*shade)+V(2.17f,3.53f,6.13f)*scalp;
        if(s.close&&p.x<0&&time>48.3f){
            V q=H.local(p);
            float turn=smooth(2,34,s.headTurn);
            float door=smooth(48.3f,50.2f,time)*smooth(54.06f,53.02f,time);
            float release=smooth(1542,1558,s.frame)*smooth(1602,1590,s.frame);
            float height=clamp(-q.y,-55.f,127.f);
            float extent=72+.163f*height+.001f*sq(height)+6*release+23*turn;
            float edge=smooth(-19,9,-q.x-extent);
            edge*=smooth(-127,-12,q.z)*smooth(-204,-125,q.y)*smooth(101,45,q.y);
            float scattering=1-.61f*sq(dot(t,unit(V(-.61f,.41f,-.63f))));
            float iris=door*edge*scattering*(.74f+.37f*clamp01(clump*noiseLevel));
            float glance=smooth(1543,1557,s.frame)*smooth(1597,1583,s.frame);
            float high=smooth(-71,24,q.y);
            float limit=glance*high;
            lit*=1-.31f*limit;
            lit+=(V(119,84,76)*iris+V(67,78,99)*iris*smooth(4,64,q.y))*(1-.71f*limit);
        }
        if(s.close&&p.x>0&&side>0){
            V q=H.local(p);
            float rim=smooth(6,-37,q.z)*smooth(42,-16,q.y);
            float glimmer=.88f+.36f*sn(39*u,v*9)+.11f*sn(196*u,v*21);
            float line=smooth(.93f,.3f,abs(t.y));
            lit+=V(23,31,39)*rim*line*glimmer*noiseLevel*smooth(.073f,.61f,u);
            float nape=smooth(57,88,p.x)*smooth(11,-63,q.y);
            lit+=V(16,18,23)*nape*glimmer*noiseLevel*(.34f+.66f*line);
        }
        return lit;
    }
    // Thousands of fine hairs change visibility at a fast head turn. Evaluate
    // a fibre's scattering only when its segment touches a live sensor sample.
    struct Knot {
        V p,dir;
        float u,v,side,gain;
        V extra{},c{};
        bool ready=false;
        V light(const Hair& hair){
            if(!ready){c=hair.color(p,dir,u,v,side,gain)+extra;ready=true;}
            return c;
        }
    };
    void strand(Knot& a,Knot& b,float width,float opacity,float bias)const{
        d.fibre(a.p,b.p,width,opacity,bias,[&](){
            return pair{a.light(*this),b.light(*this)};
        });
    }
    void fill(){
        auto cap=[&](float u,float v){
            float a=u*TAU;
            float limit=79-133*powf(.5f-.5f*cosf(a+.09f),1.56f);
            float t=mix(asinf(limit/114),PI*.5f,v);
            return H(groom({79*sinf(a)*cosf(t),114*sinf(t),-9+112*cosf(a)*cosf(t)}));
        };
        d.patch(count(52,86,131),count(24,46,75),cap,[&](V p,V n,float u,float v){
            return color(p,H.y,u,v,1,.36f+.14f*sn(u*86,v*6));},Gouraud{},true);
        // The untied back volume carries through the transition to the collar.
        d.patch(105,69,[&](float u,float v){
            float a=u*TAU;
            float opening=smooth(.011f,.24f,v);
            float r=(54+18*opening+41*v)*smooth(1.15f,.75f,v);
            V p((r+2.1f*sinf(a*13-6*v))*sinf(a)+12*v*sn(u*3,v*4),
                54-369*v+7.2f*sinf(a*3+4*v),-65-7*opening+(32+29*opening+16*v)*cosf(a));
            p.z+=(3.6f*sin(13*a+4*v)+2.3f*sinf(27*a+6*v))*opening;
            p.x+=6.1f*sinf(7*a-8*v)*v;
            p=groom(p);
            return mix(H(p),s.torso(p),smooth(.24f,.82f,v));
        },[&](V p,V n,float u,float v){
            V dir=unit(mix(H.dir(V(.14f*cosf(u*TAU),-1.f,-.32f)), -s.torso.y,smooth(.25f,.74f,v)));
            return color(p,dir,u,v,1,.22f+.12f*sn(u*89,v*4))*(.57f+.29f*smooth(.16f,.37f,v));},Gouraud{},true);
        if(s.throwBack>.05f){
            float k=s.throwBack;
            Mat knot=H*roll(21).at(V(-7,103,-78));
            auto twist=[&](float u,float v,float extra=0.f){
                float a=TAU*u+1.63f*(v-.46f);
                float r=sinf(v*PI);
                float scuff=2.4f*sinf(9*a+2*v)+1.11f*sinf(27*a-5.6f*v)+1.17f*sinf(82*u);
                V q((36+scuff+extra)*sinf(a)*r,(31+.71f*scuff+extra)*cosf(a)*r,54*cosf(v*PI));
                q.y-=.23f*q.z+4.7f*sin(PI*v)*sinf(2*a+.41f*v);
                q.z+=3.61f*sn(31*u,3*v);
                return knot(q*k);
            };
            d.patch(115,59,[&](float u,float v){return twist(u,v);},
                [&](V p,V n,float u,float v){
                    V t=twist(u,v+.001f)-p;
                    return color(p,t,u,v,1,.45f+.11f*sn(u*119,v*3));
                },Gouraud{},true);
            Dice r{8821};
            for(int j=0;j<417;j++){
                float u=r(),start=r()*.39f,end=.66f+.34f*r();
                float drift=TAU*r(),height=2.4f+4*sq(r());
                float gain=.54f+1.06f*r();
                V old;
                for(int i=0;i<=26;i++){
                    float t=i/26.f,v=mix(start,end,t);
                    V p=twist(u+.014f*sinf(8*v+drift),v,height*sinf(t*PI));
                    if(i){
                        V c=color(p,p-old,u,v,1,gain);
                        d.line(old,p,c,c,.14f,.67f);
                    }
                    old=p;
                }
            }
        }
    }
    void wisps(float side)const{
        Dice rng{side>0?31182U:27432U};
        // Fine baby hairs curl from temple to cheek in front of the earlobe.
        int n=count(28,124,330);
        for(int i=0;i<n;i++){
            float k=rng(),angle=rng()-.5f,taper=rng();
            float y=14+16*rng();
            V a(side*(65+7*k),y,40-16*k),b(side*(67+6*k),9,34-9*k);
            V c(side*(65+7*k),-9-7*rng(),31-12*k);
            V e(side*(60+7*k),-23-23*sq(taper),40-20*k+12*angle);
            V last;float w=.068f+.11f*rng();
            V C=mix(V(19,16,24),V(57,49,68),rng());
            int N=count(10,18,23);
            for(int j=0;j<=N;j++){
                float t=j/float(N);
                V p=bez(a,b,c,e,t);
                p.z+=1.32f*sinf(k*3+7*t+time*2)*t;
                p.x+=.66f*sinf(t*7+12*k+side)*t;
                p=H(p);
                if(j)d.line(last,p,C,C,w*(1-.51f*t),mix(.84f,.13f,t),.000012f);
                last=p;
            }
        }
        // Loose forelock: individual fibres peel away and rejoin the smooth mass.
        for(int i=0;i<count(40,152,382);i++){
            float u=.072f*sq(rng());
            auto l=guide(side,u);
            float drop=.31f+4.48f*sq(rng())+(i%25==0?6.f:0);
            float hole=rng();
            float start=.02f*rng(),end=.39f+.29f*rng();
            float shift=3.3f*rng();
            float d0=.066f+.12f*rng();
            float ph=TAU*rng();
            V a;
            V dark=mix(V(9,11,21),V(48,38,52),rng());
            int N=count(19,39,61);
            for(int j=0;j<=N;j++){
                float t=j/float(N),v=mix(start,end,t);
                V b=along(l,v);
                float w=sinf(t*PI);
                float sway=.69f*sinf(10*t+ph+time*2);
                b+=H.dir(V(side*(shift+sway),-drop+2.4f*sinf(t*8+ph),drop*.76f+1.2f*sway))*w;
                b=tuck(b);
                if(j)d.line(a,b,dark,dark,d0*(1-.32f*t),.51f+.34f*hole,.00003f);
                a=b;
            }
        }
    }
    void crownAndNape(float side){
        Dice rand{side>0?301918U:91930U};
        // Loose strands at the part break up the silhouette, especially in backlight.
        for(int i=0;i<count(56,233,588);i++){
            auto line=guide(side,rand());
            float a=rand()*.3f,b=min(1.f,a+.36f+.57f*rand());
            float height=1.36f+7.f*sq(rand())+((i%29==0)?7.1f:0.f);
            float phase=TAU*rand(),wind=.76f+rand();
            float tint=.72f+1.6f*rand();
            V p;
            int N=count(16,46,72);
            for(int j=0;j<=N;j++){
                float w=j/float(N),t=mix(a,b,w);
                V q=along(line,t);
                float h=height*sinf(w*PI)*(1+.22f*sinf(11*w+phase));
                V normal=unit(V(side*smooth(.08f,.42f,t),smooth(.63f,.02f,t),.4f));
                q+=H.dir(normal)*h;
                q+=V(wind*sinf(w*10+time*3.22f+phase),.97f*sinf(w*8+phase),0);
                q=tuck(q);
                if(j){
                    V light=color(q,q-p,.41f,t,side,tint);
                    d.line(p,q,light,light,.095f,.72f-.34f*w,.00006f);
                }
                p=q;
            }
        }
        // The hair behind each ear descends on a different curve from the outer fall.
        auto nape=[&](float u,float v){
            float wind=6*sinf(time*3.3f-7*v+u*6)+s.turnRate*.23f;
            float detail=1.29f*sinf(47*u+3*v)+.88f*sinf(86*u-4*v);
            float x=66.4f+21*u+8.81f*smooth(.21f,.52f,v)+detail;
            float y=13-246*v-49*v*v*u+4*sinf(13*u)*v;
            x+=51*smooth(.37f,.99f,v)+4*sinf(10*v+u*5)*smooth(.23f,.51f,v);
            float z=1.f-61*u-(side<0?14.f:0.f)*smooth(.18f,.36f,v)+19*g((v-.039f)/.066f)-4.8f*g((v-.18f)/.072f);
            z-=69*smooth(.41f,.97f,v);
            if(side>0){
                float show=smooth(-24,-81,s.headTurn)*smooth(.27f,.66f,v);
                x+=17*show;
                z-=9*show;
            }
            V local=groom(V(side*x,y,z));
            V p=mix(H(local),s.torso(local),smooth(.31f,.96f,v));
            p.x+=wind*smooth(.31f,.86f,v);
            return tuck(p);
        };
        d.patch(count(25,55,99),count(33,58,97),nape,
        [&](V p,V n,float u,float v){return color(p,nape(u,v+.0008f)-p,u,v,side,.43f+.08f*sinf(u*133+v*3));});
        for(int i=0;i<count(72,278,525);i++){
            float u=rand(),start=.24f*rand(),end=.5f+.5f*rand(),phase=rand()*TAU;
            float spread=.71f+1.87f*rand();
            float value=.54f+1.4f*sq(rand())+(i%31==0?.87f:0);
            V a;
            for(int j=0;j<=35;j++){
                float t=j/35.f,w=mix(start,end,t);
                V p=nape(u+.044f*sinf(w*9+phase),w);
                p+=H.dir(V(side*spread,0,.38f*spread))*sinf(t*PI);
                V b=p;
                p=tuck(p);
                if(j)d.fibre(a,p,.17f,.84f,.000007f,[&](){
                    V c=color(b,b-a,u,w,side,value);
                    return pair{c,c};
                });
                a=p;
            }
        }
        if(side>0)return;
        // Loose camera-left lock, warm transmission at the rim of the street lamp.
        float front=smooth(-67,-4,s.headTurn)*smooth(38,7,s.headTurn);
        auto loose=[&](float u,float v){
            float drift=sinf(5*time-v*8+u*4)*4+s.turnRate*.116f;
            V a(-52-15*u,59+24*u,68-38*u);
            V b(-75-31*u,3,54-21*u+6*front);
            V c(-77-14*u,-55,7-31*u-52*front);
            V e(-84-27*u,-130,-16-16*u-15*front);
            V f(-114-25*u,-200,-68+24*u+83*front);
            V h(-159-42*u,-349-68*u+55*sinf(15*u),-154+18*u+66*front);
            if(!s.close){
                e.x=-82-12*u;
                f=V(-121-17*u,-191,-104-37*u);
                h=V(-133-27*u,-259-38*u+15*sinf(13*u),-141-41*u);
            }
            V q=v<.61f?bez(a,b,c,e,v/.61f):bez(e,f,h,(v-.61f)/.39f);
            q.x+=2.85f*sinf(23*u+v*6)+1.2f*sinf(66*u-v*11);
            q.z+=2.32f*sinf(49*u+v*7);
            q.x+=sinf(10*u+8*v)*3.84f+sinf(6*u-10*v)*4.41f;
            q.z+=sinf(9*u-7*v)*6.77f;
            float veil=smooth(-26,-4,s.headTurn)*smooth(22,4,s.headTurn)*smooth(.13f,.32f,v)*smooth(.89f,.51f,v);
            veil*=smooth(1553,1548,s.frame);
            q.x+=veil*(14+4*sinf(15*u));
            q.z+=veil*(119+7*sinf(13*u));
            float sweep=smooth(1549,1555,s.frame)*smooth(.149f,.39f,v);
            q.z-=29*sweep;
            q.x-=6*sweep;
            q.z-=44*smooth(.48f,.77f,v)*smooth(1547,1558,s.frame);
            float behind=smooth(2,33,s.headTurn)*smooth(.42f,.68f,v);
            q.z-=23*behind;
            q.x+=12*behind;
            q=groom(q);
            V p=mix(H(q),s.torso(q),smooth(.41f,.97f,v));
            p.x+=drift*smooth(.24f,.78f,v);
            return tuck(p);
        };
        d.patch(count(31,66,136),count(29,53,110),loose,
        [&](V p,V n,float u,float v){return color(p,loose(u,v+.0009f)-p,u,v,side,.51f+.14f*sn(u*98,v*5));});
        for(int i=0;i<count(108,459,1106);i++){
            float u=rand(),start=.26f*rand(),end=.57f+.43f*rand(),phase=rand()*TAU;
            float w=.75f+4.7f*sq(rand())+(i%19==0?4.f:0);
            float value=.24f+1.73f*sq(rand());
            V a;
            for(int j=0;j<=51;j++){
                float t=j/51.f,v=mix(start,end,t);
                V q=loose(u+.034f*sinf(v*11+phase),v);
                q+=H.dir(V(-w*sinf(t*7+phase),0,w))*sinf(t*PI);
                if(j)d.fibre(a,q,.18f,.81f,.000004f,[&](){
                    V c=color(q,q-a,u,v,side,value);
                    return pair{c,c};
                });
                a=q;
            }
        }
    }

    // A second groom follows the direction field of the first, but re-parts
    // at the crown, drifts across tuft boundaries and curls free at the rear.
    void locks(float side) const {
        Dice gen{side>0?817226u:199571u};
        const int L=count(11,22,33),N=count(23,42,70);
        for(int i=0;i<L;i++){
            float home=.031f+.924f*(i+gen())/L;
            float drift=(i%3==0?-1.f:1.f)*gen.between(.054f,.19f);
            auto a=guide(side,home);
            auto b=guide(side,clamp(home+drift,.019f,.983f));
            float start=gen.between(.04f,.28f),end=min(.99f,start+gen.between(.51f,.94f));
            if(i%4==2)start=0;
            float phase=TAU*gen(),lean=gen.between(-.7f,.7f);
            float amp=gen.between(1.87f,4.17f),f0=gen.between(5.6f,13.8f);
            float lift=gen.between(1.91f,6.14f),radius=gen.between(1.64f,7.54f);
            float hue=.36f+1.08f*sq(gen());
            float sway=time*gen.between(1.72f,2.44f);
            array<V,71> mid,tops,across;
            for(int j=0;j<=N;j++){
                float f=j/float(N),v=mix(start,end,f);
                float seal=sinf(PI*f);
                float wind=.39f*sinf(sway-7*f+phase)*smooth(.12f,.78f,v);
                float q=f*f0+phase+wind+.1f*sinf(41*f);
                float share=seal*(.54f+.38f*sinf(phase+5.22f*f));
                V axis=mix(along(a,v),along(b,v),share);
                float lane=home+drift*share;
                V radial=unit(H.dir(V(side*smooth(.02f,.37f,v)*(1.04f-.66f*lane),
                            smooth(.54f,.02f,v),.87f-1.92f*lane)));
                V transverse=unit(H.dir(V(-side*(.14f+lane),-.5f*smooth(.63f,.11f,v),-1+lane)));
                V e=unit(cross(radial,cross(transverse,radial)));
                float bend=amp*(1+.35f*wind)*sinf(q);
                float hump=lift*(.65f+.39f*sinf(q*.84f+1.23f)+.24f*cosf(23*f+phase));
                float seat=1.6f+2.1f*seal;
                float fan=.48f+.46f*sq(cosf(q*.41f+lean));
                float roll=lean+.43f*sinf(q+1.17f);
                mid[j]=axis+radial*(seal*(hump+seat)-1.22f)+e*(bend*seal);
                tops[j]=radial*(.82f+.17f*sinf(phase+q));
                across[j]=unit(e+radial*roll)*(radius*fan*seal);
            }
            // Softly lift the centre of the lock, then separate it into filaments.
            int strands=count(12,35,73)+(i%4==2?8:0);
            for(int m=0;m<strands;m++){
                float sideFlow=gen.between(-1,1),weave=gen.between(-.52f,.52f);
                float offset=gen.between(-.49f,.92f)+(m%17==0?gen.between(1,3.29f):0);
                float seed=TAU*gen();
                float shine=hue*gen.between(.47f,1.92f)+(m%19==0?gen.between(.5f,1.2f):0);
                float width=gen.between(.077f,.236f);
                V p;
                Knot prev{};
                for(int j=0;j<=N;j++){
                    float f=j/float(N),v=mix(start,end,f);
                    float u=sideFlow+weave*sinf(seed+7.16f*f)+.073f*sinf(seed-20*f);
                    float depth=(1.54f*(1-.91f*u*u)+offset+.58f*sinf(seed+f*15.18f))*sinf(f*PI);
                    V q=tuck(mid[j]+across[j]*u+tops[j]*depth);
                    if(j){
                        Knot next{q,q-p,home+u*.036f,v,side,shine};
                        if(j==1){
                            d.fibre(p,q,width*(1-.42f*f),.83f,.000012f,[&](){
                                V c=next.light(*this);return pair{c,c};
                            });
                        }else strand(prev,next,width*(1-.42f*f),.83f,.000012f);
                        prev=next;
                    }
                    p=q;
                }
            }
        }
    }
    void cascades(float side)const {
        Dice gen{side>0?51287u:888232u};
        float turn=side>0?smooth(-26,-78,s.headTurn):smooth(8,49,s.headTurn);
        float push=smooth(11,39,-side*s.headTurn);
        float light=side>0?1:.37f;
        // Just behind the ear, loose arcs follow the nape, then release to either
        // side where the hair meets the raised collar. The lower ends lag the turn.
        auto trail=[&](float u,float v,float extra){
            float drag=smooth(.19f,.95f,v);
            float lag=5.6f*sinf(3.59f*time+11*u-6*v)-.23f*s.turnRate;
            float freq=v*7.2f+4*u+side+drag*.4f*sinf(time*2.1f);
            float u0=u+.028f*sinf(freq*1.6f)+extra*.006f;
            float x=side*(83+12*sinf(u0*PI)-26*sq(u0)+4.21f*sinf(freq)+
                4.91f*sinf(9*v+8*u0)+91*smooth(.43f,1.14f,v));
            float y=71-357*v+24*sin(9.31f*u0)*v*v;
            float z=6-85*u0-29*smooth(-.04f,.22f,v)
                 +28*smooth(.24f,.49f,v)-48*smooth(.51f,.78f,v)
                 +9*sin(freq*1.21f)+4.1f*sinf(41*u0-6*v);
            x+=side*(extra+2.28f*sinf(57*u+11*v));
            x+=side*(7.62f*smooth(.09f,.42f,v)*smooth(.69f,.51f,v))*smooth(.15f,.48f,u0);
            x*=.855f+.145f*smooth(.02f,.26f,v);
            z-=21*smooth(.14f,.45f,v)*smooth(.29f,.026f,u0);
            V p=H(groom(V(x,y,z)));
            V tail=s.torso(x,y,z);
            tail.x+=side*(push*(15+16*cosf(8*u))+turn*(8+9*u))+lag;
            tail.z+=turn*(31-29*u0);
            return tuck(mix(p,tail,smooth(.41f,.94f,v)));
        };
        for(int i=0;i<count(161,635,1660);i++){
            float u=gen(),start=.23f*gen(),end=.71f+.29f*gen();
            float w=gen.between(.08f,.27f);
            float op=gen.between(.6f,.96f);
            float val=gen.between(.48f,1.76f);
            float extra=gen.between(-1.37f,6.23f)+(i%37==0?8.f:0);
            float ph=TAU*gen();
            V p;
            Knot prev{};
            int N=count(24,49,76);
            for(int j=0;j<=N;j++){
                float f=j/float(N),v=mix(start,end,f);
                V q=trail(u+.018f*sin(7*v+ph),v,extra*sinf(PI*f));
                if(j){
                    V dV=q-p;
                    float striation=.4f+.46f*sn(87*u,v*3)+.21f*sinf(28*u+8*v);
                    float cool=g((v-.688f-.07f*cosf(7*u))/.18f)*(.41f+.72f*turn)*light;
                    Knot next{q,dV,u,v,side,val*(side>0?.77f:.32f),V(59,73,103)*(cool*val*striation)};
                    if(j==1){
                        d.fibre(p,q,w*(1-.39f*f),op,.00001f,[&](){
                            V c=next.light(*this);return pair{c,c};
                        });
                    }else strand(prev,next,w*(1-.39f*f),op,.00001f);
                    prev=next;
                }
                p=q;
            }
        }
    }
    void halo(float side)const{
        Dice gen{side<0?3883u:88327u};
        // Short curling hairs emerge at the part, where the scalp is brightest.
        for(int k=0;k<count(21,104,353);k++){
            float u=gen()*.53f;
            auto l=guide(side,u);
            float width=gen.between(.074f,.19f);
            float end=gen.between(.09f,.31f);
            float root=gen.between(-1.82f,2.74f);
            float drop=gen.between(-3.62f,1.41f);
            float arc=gen.between(-.7f,6.37f);
            float phase=TAU*gen();
            V a;V c=mix(V(4,5,9),V(44,51,69),sq(gen()));
            for(int i=0;i<=24;i++){
                float f=i/24.f;
                V b=along(l,end*f);
                float free=sinf(PI*f);
                b+=H.dir(V(root+.21f*sinf(f*17+phase),drop*(1-f)+arc*free,
                    5.1f*(1-f)+3.47f*free*cosf(phase+f*5)));
                if(i)d.line(a,b,c,c,width*(1-.62f*f),.78f,.000023f);
                a=b;
            }
        }
        if(side<0)return;
        // Fine loose hairs go over the arm and then behind the upper ear.
        for(int k=0;k<count(24,85,229);k++){
            float r=gen(),drift=gen.between(-1.2f,2.7f);
            V a(67+3.47f*gen(),18+9*gen(),28+11*gen());
            V b(70+5.72f*r,9+3.7f*r,19+2*drift);
            V c(77+2.49f*gen(),-1.8f+4*drift,6-7*r);
            V e(72+2.7f*gen(),-.3f+drift,-19-5*r);
            V last;
            V tint=mix(V(6,5,12),V(24,24,31),gen());
            for(int i=0;i<=24;i++){
                float f=i/24.f;
                V q=tuck(H(bez(a,b,c,e,f)));
                if(i)d.line(last,q,tint,tint,.19f-.06f*f,.47f,.000025f);
                last=q;
            }
        }
    }
    void postauricular(){
        // Behind the cartilage the fine temporal hairs twist down toward
        // the mastoid. The leading lock is just behind the helix in profile.
        auto sweep=[&](float u,float v){
            float depth=1.71f*sinf(u*16+v*4)+.54f*sinf(u*61-3*v);
            float drift=.58f*sinf(time*3.17f+u*6)*smooth(.51f,.95f,v);
            V a(69+3*u,14+9*u,5-19*u);
            V b(69+6*u,-8.51f,-14.6f-19*u);
            V c(68+9*u,-25.3f,-13.8f-19*u);
            V e(66+13*u,-49.8f-12*u,-5.1f-18*u);
            V q=bez(a,b,c,e,v);
            q.x+=.67f*depth;
            q.z+=depth*.79f+drift-3*g((v-.42f)/.19f);
            return H(q);
        };
        d.patch(count(11,27,46),count(17,41,73),sweep,[&](V p,V n,float u,float v){
            V c=color(p,sweep(u,v+.002f)-p,u,v,1,.48f);
            return c*(.63f+.22f*sinf(72*u+11*v));
        });
        Dice curl{891721u};
        for(int i=0;i<count(36,145,341);i++){
            float u=curl(),length=curl(),arc=curl(),phase=curl()*TAU;
            float tint=curl();
            V last;
            for(int k=0;k<=33;k++){
                float v=k/33.f;
                V p=sweep(u+.067f*sinf(phase+v*6.71f),v*(.74f+.26f*length));
                p+=H.dir(V(2.11f+1.63f*arc,1.24f*sinf(phase+v*6),2.3f+2.61f*arc))*sinf(v*PI);
                if(k){
                    V c=mix(V(11,13,24),V(44,53,76),sq(tint));
                    d.line(last,p,c,c,.17f,.49f+.21f*arc,.000017f);
                }
                last=p;
            }
        }
    }
    // Loose sections descend across the back of the head, where the short
    // hairs at the nape catch the cool reflection from the shop fronts.
    void underfall()const{
        if(!s.close)return;
        float profile=smooth(31.f,69.f,-s.headTurn);
        float reverse=smooth(-9.f,32.f,s.headTurn);
        float late=smooth(53.11f,54.73f,time);
        float throwOut=smooth(1549,1563,s.frame)*smooth(1611,1589,s.frame);
        auto guide=[&](float u,float v,float seed,float loosen){
            float w=smooth(.312f,.914f,v);
            float phase=seed+.91f*sinf(seed+3.17f*time-7.91f*v);
            float swell=4.71f*sinf(14*u+6.1f*v)+.91f*cosf(23*u-21.7f*v);
            float curl=sinf(12.27f*v+phase)+.76f*cosf(25.3f*v-.79f*phase);
            float wind=.21f*mix(drag[0],drag[2],v)+2.6f*sinf(4.7f*time+seed*.97f);
            float lift=reverse*smooth(.58f,.94f,v);
            float x=95.f-9*u+2.36f*curl+4.21f*sinf(11*v+u*4.1f);
            float y=46.f-v*(201.f+22.f*u)+w*(wind+.37f*swell)+12.8f*lift;
            float z=-18.f-89*u+.73f*swell+1.4f*curl;
            float edge=1-smooth(.53f,.89f,u);
            x+=sin(PI*v)*(loosen+2.31f*curl)+4.6f*cosf(22*u+phase)*w;
            x+=w*(9+18.41f*edge)+7.1f*g((v-.54f)/.161f);
            z+=8.3f*g((v-.51f)/.17f)-39.f*smooth(.56f,.91f,v);
            z+=16*reverse*smooth(.29f,.47f,v);
            V p=H(groom(V(x,y,z)));
            float arc=1.42f+u*5.4f+seed+2.1f*time;
            float a=107+28*u+12*profile+wind+17.71f*late+10.1f*cosf(arc);
            float gravity=-171+2.2f*u+8.1f*late+12.7f*cosf(arc);
            V q=s.torso(V(a,gravity,-4+21*late-27*u+7*sinf(arc)));
            float f=smooth(.49f,.988f,v);
            p=mix(p,q,f);
            p.x+=1.4f*throwOut*f+2.2f*curl*w;
            p.y-=pos(v-.79f)*95.f+6.7f*sinf(phase)*w;
            p.z+=21*reverse*f+loosen*edge*w;
            V windDrag=breeze.offset(1,u,(v-.11f)*1.12f);
            p+=windDrag*(.73f+.32f*loosen)*w;
            float arcWind=g((v-.693f)*4.73f);
            float wave=.61f*sinf(phase+v*10)+.39f*cosf(arc-7.1f*v);
            p.x+=throwOut*(16.71f*arcWind+12.11f*w*wave);
            p.y+=throwOut*(11.51f*w+8.61f*arcWind*wave);
            p.z+=throwOut*arcWind*loosen;
            return tuck(p);
        };
        auto hue=[&](V p,V t,float u,float v,float gain,float seed){
            V tangent=unit(t),eye=d.cam.view(p);
            float cool=g((dot(tangent,unit(eye+V(.71f,.44f,-.27f)))-.31f)*5.83f);
            float through=smooth(.043f,.32f,u)*smooth(.96f,.71f,u);
            float sky=.5f+.4f*cosf(21*u+7*v+seed)+.16f*cosf(77*u-5*v);
            float grey=smooth(.46f,.82f,v)*(.67f+.43f*smooth(-1.f,.3f,tangent.y));
            V c=V(5,6,11)+V(10,17,27)*sky+V(17,22,27)*grey+V(39,46,61)*cool*through;
            float occ=.49f+.54f*through+.36f*grey;
            float glow=smooth(.42f,.89f,v)*throwOut;
            return c*V(1.f+.11f*glow,.97f,.92f-.11f*glow)*(gain*occ);
        };
        Dice r{9517881};
        int families=count(12,23,57),steps=count(21,37,57);
        for(int j=0;j<families;j++){
            float lane=(j+.57f*r())/families;
            float seed=TAU*r();
            float loosen=r.between(-1.7f,5.7f);
            float gloss=r.between(.42f,1.29f);
            float tail=r.between(.78f,1.13f);
            float twist=r.between(-1.f,1.f);
            int hairs=count(6,19,33);
            V center[58],adjacent[58];
            for(int k=0;k<=steps;k++){
                float v=tail*k/steps;
                center[k]=guide(lane,v,seed,loosen);
                adjacent[k]=guide(lane+.051f,v,seed+.91f,loosen+.4f);
            }
            for(int i=0;i<hairs;i++){
                float spread=r(),amplitude=r.between(.61f,2.7f);
                float phase=r()*TAU;
                float width=r.between(.079f,.34f);
                float gain=gloss*(.59f+1.12f*r()+1.24f*pow8(r()));
                V p;
                for(int k=0;k<=steps;k++){
                    float w=k/float(steps),v=w*tail;
                    float arc=spread+.18f*cosf(13.7f*v+phase)+.08f*sinf(25.2f*v-phase);
                    V q=mix(center[k],adjacent[k],arc);
                    q.x+=amplitude*sinf(phase+9.3f*v)+twist*w;
                    q.z+=amplitude*cosf(phase+8.9f*v);
                    q.y+=w*phase;
                    if(k)d.fibre(p,q,width*(1-.61f*w),.76f,.000013f,[&](){
                        V c=hue(q,q-p,lane,v,gain,seed);
                        return pair{c,c};
                    });
                    p=q;
                }
            }
        }
    }
    // As she turns, the side lock slips over the upper helix. Its lower half
    // swings with a delay, so the lobe and hoop emerge first.
    void templeSweep()const{
        if(!s.close||s.frame<1490)return;
        float released=smooth(1490,1521,s.frame);
        float lift=smooth(1547,1562,s.frame);
        float turn=smooth(7,34,s.headTurn);
        float amount=lift*(.44f+.56f*turn);
        float nose=.37f*s.turnRate;
        auto shape=[&](float u,float v){
            float sag=sinf(2.71f*time-u*3.73f-v*6.71f);
            float bow=sin(7.61f*u+v*6.48f);
            float front=-29+amount*55;
            V q[7]={
                {-58-8*u,64+11*u,56-31*u},
                {-71-17*u,28+11*u,48-27*u},
                {-76-22*u,2+9*u,front+12-7*u},
                {-82-21*u,-22+6*u,front+1-7*u},
                {-92-19*u,-49+10*u,front-12-19*u},
                {-95-18*u,-86+8*u,front-18-31*u},
                {-116-15*u,-145+7*u,front-34-24*u}};
            V p=spline(v,q);
            float drape=smooth(.19f,.83f,v);
            float ripple=1.17f*sin(21.1f*u+11*v)+.64f*sinf(57*u-5.27f*v);
            p.x-=.83f*bow+ripple+(sag*2.4f+nose*.087f)*drape;
            p.y+=.61f*bow+1.3f*sinf(41*u+3.1f*v);
            p.z+=ripple*.93f+1.33f*cosf(35*u+5.1f*v)+3.2f*bow;
            float wind=smooth(1550,1559,s.frame)*smooth(1598,1585,s.frame);
            p.x+=18*(1-wind)*smooth(.09f,.44f,v);
            p.z-=18*(1-wind)*smooth(.11f,.41f,v);
            p.z+=14.f*(1-amount)*wind;
            float lay=smooth(.31f,.43f,v)*smooth(.79f,.58f,v);
            p.x-=lay*amount*(1.1f+2.8f*u);
            p.z+=lay*amount*(2.7f-1.17f*u);
            // This lock rides over the upper ear. Its leading edge brushes
            // past the helix as the hoop swings free below the earlobe.
            V strandPoint=H(mix(groom(p),p,wind*smooth(.08f,.33f,v)));
            strandPoint+=breeze.offset(-1,u,(v-.279f)*1.3f)*.39f;
            float corner=smooth(.61f,.98f,v);
            V tail=s.torso(-91.f-41.f*u+1.4f*ripple,-191.f-23.f*sinf(14*u)-54.f*u,-79.f-15.f*u);
            tail.x+=4.47f*sinf(time*3.6f+12*u);
            V section=mix(strandPoint,tail,corner);
            return mix(H(-29,-71,0),section,released);
        };
        auto strand=[&](V p,V dir,float u,float v,float gain){
            V body=color(p,dir,.61f+.26f*u,v,-1,(.21f+.19f*u)*gain);
            float light=smooth(.51f,.99f,u)*smooth(.17f,.52f,v);
            return body+V(52,31,27)*light*gain;
        };
        d.patch(62,111,shape,[&](V p,V n,float u,float v){
            V t=shape(u,v+.001f)-p;
            float gain=.54f+.23f*sn(u*31,v*4)+.14f*sn(u*91,v*2);
            return strand(p,t,u,v,gain);
        });
        Dice r{32217};
        for(int i=0;i<377;i++){
            float a=r(),start=.29f*r(),end=.64f+.36f*r();
            float phase=TAU*r(),gain=.63f+1.93f*sq(r());
            float spread=1.73f+3.63f*sq(r())+(i%31==1?2.7f:0);
            V old,c0;
            for(int j=0;j<=47;j++){
                float w=j/47.f,v=mix(start,end,w);
                float u=a+.044f*sinf(v*8.91f+phase);
                V q=shape(u,v);
                q+=H.dir(V(-1,.61f*sinf(v*8.1f+phase),.41f+.77f*cosf(v*10+phase)))
                    *(sinf(PI*w)*spread);
                V c=strand(q,j?q-old:Y,a,v,gain);
                if(j)d.line(old,q,c0,c,.14f,.69f,.000009f);
                old=q;c0=c;
            }
        }
    }
    // Soft parallel families descend from behind the part. Each has its own
    // taper, roughness and small transverse waves. The large bend is constrained
    // by the ear, nape and shoulder and varies with the inertia of the free end.
    void veil(float side)const{
        if(!s.close)return;
        float reverse=smooth(48.9f,51.05f,time);
        float right=side>0?1.f:0.f;
        if(!right&&time<48.4f)return;
        int families=count(12,24,46);
        int samples=count(22,39,69);
        Dice rand{side>0?419210u:19691u};
        float flare=smooth(50.1f,53.51f,time)*smooth(53.9f,53.22f,time);
        float late=smooth(53.51f,54.85f,time);
        float sweep=smooth(11,55,-s.headTurn);
        for(int k=0;k<families;k++){
            float spread=(k+rand())/families;
            float u=spread;
            float fall=rand.between(-9,12);
            float h=rand.between(68,104);
            float start=rand.between(.0f,.11f);
            float end=rand.between(.76f,1.f);
            float root=rand.between(39,62);
            float hue=rand.between(0,1);
            float phase=TAU*rand(),curl=rand.between(.39f,1.11f);
            float tongue=(k%4==1?1.0f:0.f);
            float rate=rand.between(1.4f,3.7f);
            float breeze=4.6f*sinf(rate*time+phase);
            float r=rand.between(1.8f,6.1f);
            float ripple=rand.between(.37f,2.4f);
            float dt=rand.between(.3f,1.1f);
            V points[8];
            if(right){
                points[0]=V(37+26*u,h,root-103*u);
                points[1]=V(79+4*sinf(7*u),54+fall,52-125*u);
                points[2]=V(84-10*u,28+fall,28-116*u);
                points[3]=V(79-11*u,4+fall,-9-76*u);
                points[4]=V(79-16*u,-26+fall,-18-64*u);
                points[5]=V(79-16*u,-73+fall,-6-79*u);
                points[6]=V(89+8*u+11*late,-109+fall+5*late,-28-62*u-18*late);
                points[7]=V(124+17*u+7*late,-151+fall+13*late,-64-63*u-11*late);
            }else{
                points[0]=V(-37-26*u,h,root-78*u);
                points[1]=V(-67-6*u,55+fall,49-63*u);
                points[2]=V(-73-13*u,22+fall,44-44*u);
                points[3]=V(-79-21*u,-2+fall,23-33*u);
                points[4]=V(-86-19*u,-37+fall,-8-47*u);
                points[5]=V(-91-17*u,-75+fall,-21-54*u);
                points[6]=V(-111-18*u,-118+fall,-35-53*u);
                points[7]=V(-137-21*u,-166+fall,-48-63*u);
            }
            V centers[70],axes[70],outs[70];
            for(int j=0;j<=samples;j++){
                float w=j/float(samples);
                float v=mix(start,end,w);
                float angular=smooth(.19f,.87f,v);
                float drift=smooth(.61f,1.f,v);
                float wave=phase+v*9.83f+dt*angular*sinf(rate*time-3*v);
                V q=spline(v,points);
                q.x+=side*(2.3f+2.9f*curl*cosf(wave)+ripple*cosf(17*v+phase));
                q.z+=3.81f*curl*sinf(wave)+1.1f*sinf(23*v+phase);
                if(!right){
                    float trail=smooth(1549,1557,s.frame)*smooth(.28f,.62f,v);
                    q.z-=20*trail;
                    q.x-=.42f*drag[1]*angular;
                    q.z+=26*smooth(1548,1541,s.frame)*smooth(.22f,.33f,v)*smooth(.83f,.47f,v);
                }
                V p=H(groom(q));
                float impulse=mix(drag[0],drag[2],v);
                V radial=H.dir(unit(V(side*(1-.53f*u),.39f*(1-v),.51f*(1-v)-u)));
                V transverse=H.dir(unit(V(-side*u,0,-1)));
                float loose=smooth(.32f,.82f,v);
                V tail=s.torso(V(side*(113+23*v+11*right*flare+22*late),-166.f+fall+13*late,11-57*u));
                if(!right)tail.x+=32*reverse;
                tail.x+=.27f*drag[2]+3*sinf(time*rate+phase);
                float force=smooth(.38f,.84f,v);
                p.x+=(.63f*breeze+.37f*impulse+side*(23*late+7*flare))*force;
                p.z-=side*(.39f*impulse)*force;
                p.z+=right*(24*sweep*late)*force;
                p=mix(p,tail,drift*(.47f+.43f*(1-sweep)));
                if(right){
                    float wave=smooth(.51f,.91f,v);
                    float gust=wave*(.32f+.68f*late);
                    p.x+=gust*(13+5.31f*cosf(v*13.6f+phase+.17f*rate*time));
                    p.y+=gust*(10.21f*sinf(16.1f*v+phase)-13*curl);
                    p.z+=gust*(9*curl+7*sinf(v*21.3f+phase));
                }
                p+=this->breeze.offset(side,u,(v-.31f)*1.41f)*(.61f+.39f*curl);
                centers[j]=tuck(p+radial*(2.17f*(1+curl)+3*tongue));
                axes[j]=transverse*(r*(.51f+.41f*sinf(8*v+phase)+.31f*loose));
                outs[j]=radial;
            }
            int filaments=count(8,24,43);
            for(int m=0;m<filaments;m++){
                float bend=rand.between(-1,1),seed=rand()*TAU;
                float curl=rand.between(.18f,1.23f);
                float height=rand.between(-.91f,3.f)+(m%10==2?3.37f+rand()*7:0);
                    float width=rand.between(.083f,.268f);
                float reflectance=.43f+.56f*hue+1.14f*sq(rand());
                float level=rand.between(.56f,1.f);
                float light=rand();
                V a;
                for(int j=0;j<=samples;j++){
                    float f=j/float(samples),v=mix(start,end,f);
                    float free=sinf(PI*f);
                    float arc=bend+curl*.49f*cosf(seed+8.31f*v)+.11f*sinf(seed-17.7f*v);
                    V b=centers[j]+axes[j]*arc+outs[j]*(free*(height+curl*sinf(16*v+seed)));
                    if(j){
                        d.fibre(a,b,width*(1-.61f*f),level,.000018f,[&](){
                            V tangent=unit(b-a);
                            float glint=g((v-.813f-.067f*cosf(5.1f*u+phase*.34f))*8.9f);
                            glint+=.63f*g((v-.32f-.091f*sinf(phase*.41f+u*4))*9.f);
                            glint*=.31f+.26f*arc+.61f*light;
                            float shadow=smooth(-1,-.34f,tangent.y);
                            V tint=right?V(29,43,63):V(64,46,36);
                            V c=color(b,tangent,.27f+.61f*u+.023f*arc,v,side,.66f*reflectance);
                            c+=tint*(glint*(.52f+.57f*shadow)*reflectance);
                            c+=tint*(.21f*light*smooth(1,.5f,abs(arc)));
                            return pair{c,c};
                        });
                    }
                    a=b;
                }
            }
        }
    }
    // The bundle on camera left fans in front of the temple, then slips
    // behind the hoop. The travelling bend is affected first by root rotation
    // and later by the slower motion of the loose ends near the collar.
    void wing()const{
        if(!s.close||time<48.23f||time>54.4f)return;
        float active=smooth(48.24f,50.28f,time)*smooth(54.38f,53.36f,time);
        float away=smooth(1541,1559,s.frame)*smooth(1617,1592,s.frame);
        float roll=smooth(6,37,s.headTurn);
        float angle=clamp01(.27f*away+.83f*roll);
        float drop=smooth(1544,1557,s.frame)*smooth(1609,1595,s.frame);
        struct Clump {V p[8];};
        auto describe=[&](float u,float phase,float wave,float lift){
            Clump c{{
                {-49+u*17-11*angle,87+12*u,33+12*u-7*angle},
                {-67+u*16-27*angle,44+11*u,53+8*u-12*angle},
                {-75+u*21-34*angle,9+12*u,47+6*u-11*angle},
                {-78+u*22-38*angle,-27+11*u,35+16*u-13*angle},
                {-84+u*26-39*angle,-62+10*u,24+14*u-14*angle},
                {-98+u*33-36*angle,-102+15*u,6+26*u-15*angle},
                {-113+u*39-37*angle,-141+15*u,-11+14*u-9*angle},
                {-136+u*54-23*angle,-211+4*u,-16-7*u-21*angle}
            }};
            for(int j=0;j<8;j++){
                float v=j/7.f,dragLevel=mix(drag[0],drag[2],v);
                float curve=smooth(.02f,.62f,v);
                float gust=2.5f*curve*sinf(4.71f*time+phase-6.11f*v);
                float arc=wave*sinf(phase+5.4f*v+.37f*gust);
                arc+=.84f*wave*cosf(phase*1.33f+14.4f*v+.21f*gust);
                V q=c.p[j];
                float ear=smooth(.17f,.41f,v)*smooth(.86f,.58f,v);
                q.x+=7.6f*drop*curve+.034f*dragLevel*curve;
                q.x-=arc+gust+lift;
                q.x+=33*(1-active);
                q.x-=drop*ear*4.9f*smooth(.43f,.88f,u);
                q.x+=6.6f*curve*angle;
                float release=smooth(1547,1554,s.frame)*smooth(1577,1561,s.frame);
                float length=smooth(.237f,.417f,v)*smooth(.806f,.64f,v);
                q.z-=ear*drop*(16+5*u);
                q.z-=length*release*(27.f+17.f*u);
                q.x-=length*release*(.91f+3.71f*u);
                q.z+=.91f*arc+1.12f*lift;
                float liftOff=g((s.frame-1576.f)/6.f);
                float lead=smooth(1502,1524,s.frame)*smooth(1557,1547,s.frame);
                float face=g((s.frame-1506.9f)/14.3f);
                q.x+=face*(13.61f+7.f*curve)*g((v-.57f)*2.63f);
                q.x+=liftOff*12.11f*g((v-.326f)*6.87f);
                q.x+=liftOff*4.61f*g((v-.536f)*8.31f);
                q.x+=lead*(21.41f*g((v-.397f)*3.43f)-6.23f*g((v-.73f)*4.1f));
                q.x-=7.4f*drop*g((v-.62f)*4.1f)*(.38f+.62f*curve);
                q.z-=62*(1-active);
                q.y+=1.67f*arc+.32f*gust;
                V world=H(q);
                V tail=s.torso(q);
                tail.x-=9*angle+3.41f*curve*cosf(time*3.11f-v*5);
                tail.z-=66*curve;
                V full=mix(world,tail,smooth(.53f,1.24f,v)*(.64f+.24f*angle));
                float w=smooth(.31f,.91f,v);
                float beat=smooth(1548,1559,s.frame)*smooth(1594,1585,s.frame);
                float wave=sin(3.47f*time+phase-7.13f*v);
                full+=breeze.offset(-1,u,(v-.21f)*1.46f)*(.76f+.37f*lift);
                full.x+=w*beat*(1.34f-6.21f*wave-lift);
                full.y+=w*beat*(8.23f+9.41f*wave);
                full.z+=beat*ear*(23.31f+4.11f*wave);
                full.z-=smooth(1594,1604,s.frame)*smooth(.31f,.89f,v)*121.f;
                // As the face returns toward the opposite window the free
                // ends are caught behind the nearer shoulder.
                full.x+=smooth(1592,1608,s.frame)*smooth(.39f,.87f,v)*46.f;
                c.p[j]=mix(H(-34,-47,-40),full,smooth(.0f,.28f,active));
            }
            return c;
        };
        auto light=[&](V p,V tangent,float u,float v,float gain,float frizz){
            V h=unit(d.cam.view(p)+V(-.91f,.46f,-.61f));
            float lobe=g((dot(unit(tangent),h)+.1f)*4.3f);
            float transmission=.36f+.71f*smooth(.82f,.03f,u);
            float band=.67f+.19f*cosf(36*u+7*v)+.16f*sinf(93*u-6*v)+.26f*sn(41*u,8*v);
            float amber=g((v-.54f)/.326f);
            float sky=smooth(.453f,.073f,v);
            float strength=(.97f+.19f*angle)*(.41f+.59f*active);
            V tint=V(215,161,139)*(.43f+.71f*amber+.17f*lobe)+V(93,107,139)*sky;
            V base=V(5,6,11)+V(29,26,31)*smooth(.87f,.03f,u);
            base+=V(18,28,43)*sky*lobe;
            V through=tint*(.53f+.43f*frizz+.25f*lobe)+V(64,67,72)*sky*frizz;
            float height=smooth(.17f,.43f,v);
            float broken=.83f+.14f*sinf(21.7f*v+31*u+1.13f*time)+.23f*sn(23*u,14*v);
            float pulse=1+.23f*cosf((s.frame-1568)*.23f+3*u-4*v)*angle;
            float scatter=g((v-.563f+.043f*cosf(11*u+5*v))/.241f);
            float edge=smooth(.61f,.04f,u);
            float warmth=.79f+.31f*cosf(23*u+3.31f*time)+.13f*cosf(37*u+11.7f*v);
            V amberLamp=V(83,56,44)*scatter*edge*warmth;
            base+=amberLamp*(.51f+.49f*gain)*(.16f+.84f*active);
            return base+through*(band*transmission*gain*strength*(.36f+.73f*height)*broken*pulse*smooth(.061f,.31f,v));
        };
        int M=count(21,56,108),N=count(35,64,117);
        vector<Clump> guides(M+1);
        for(int i=0;i<=M;i++){
            float u=i/float(M);
            guides[i]=describe(u,1.2f+15.3f*u,.97f+.81f*cosf(16*u),-.91f);
        }
        auto skin=[&](float u,float v){return spline(v,guides[clamp(int(u*M+.5f),0,M)].p);};
        auto body=[&](V p,V n,float u,float v){
            float trough=.71f+.26f*sn(71*u,v*6);
            return light(p,skin(u,v+.003f)-p,u,v,trough,.5f);
        };
        d.patch(M,N,skin,body);
        Dice r{915131};
        int bundles=count(9,27,41);
        for(int i=0;i<bundles;i++){
            float lane=(i+r())/bundles;
            float phase=TAU*r(),tilt=r.between(-.164f,.219f);
            float lift=r.between(.41f,4.23f),wave=r.between(.89f,5.91f);
            float hue=r.between(.43f,1.34f);
            Clump a=describe(lane,phase,wave,lift);
            Clump b=describe(lane+tilt,phase+1.37f,wave,lift*.67f);
            int count=52;
            for(int j=0;j<count;j++){
                float walk=r(),curl=r.between(.113f,.76f),seed=r()*TAU;
                float frizz=r(),value=hue*(.69f+1.71f*sq(r()));
                float width=r.between(.104f,.329f);
                float height=1.1f+3.83f*sq(r())+(j%7==3?14.f*r():0.f);
                float lead=r.between(.0f,.24f),end=r.between(.63f,.99f);
                float out=r.between(-1.21f,1.79f);
                V p;
                for(int k=0;k<=46;k++){
                    float f=k/46.f,v=mix(lead,end,f),root=sinf(PI*f);
                    float u=walk+.31f*curl*sinf(seed+9.63f*v);
                    V q=mix(spline(v,a.p),spline(v,b.p),u);
                    q.x+=root*(1.47f*sinf(seed+18*v)-height*out);
                    q.z+=height*root+2.67f*curl*cosf(phase+v*16.7f);
                    if(k)d.fibre(p,q,width*(1-.47f*f),.72f*active,.000017f,[&](){
                        V c=light(q,q-p,clamp01(lane+tilt*u),v,value,frizz);
                        return pair{c,c};
                    });
                    p=q;
                }
            }
        }
    }
    void render(){
        fill();
        postauricular();
        underfall();
        templeSweep();
        wing();
        for(float side:{-1.f,1.f}){
            int n=count(83,143,251),m=count(79,132,189);
            vector<Guide> clumps(n+1);
            for(int i=0;i<=n;i++)clumps[i]=guide(side,i/float(n));
            d.patch(n,m,[&](float u,float v){return along(clumps[int(u*n+.5f)],v);},
                [&](V p,V nrm,float u,float v){
                 V t=along(clumps[int(u*n+.5f)],v+.00068f)-p;
                 float val=.68f+.19f*sn(211*u,v*4.1f);
                 val*=.67f+.33f*smooth(.01f,.33f,u);
                 return color(p,t,u,v,side,val);
            });
        }
        for(float side:{-1.f,1.f}){
            Dice rng{side>0?50113u:40614u};
            for(int k=0;k<count(190,823,2460);k++){
                float u=rng();if(k%3==0)u*=.49f;
                Guide l=guide(side,u);
                float start=(k%4==0)?0:rng()*.37f;
                float end=.56f+.44f*rng();
                if(k%5==1)end=.79f+.21f*rng();
                float lift=.23f+3.26f*rng()+((k%13==0)?1.2f+4*rng():0);
                float width=.074f+.25f*sq(rng());
                float value=.36f+1.63f*sq(rng())+(k%11==0?1.29f:0);
                float wav=TAU*rng();
                int steps=count(32,59,88);
                Knot prev{};
                for(int j=0;j<=steps;j++){
                    float w=j/float(steps),v=mix(start,end,w);
                    V b=along(l,v);
                    float bulge=lift*sinf(PI*w);
                    float breeze=.61f*sinf(v*13+wav+time*2.1f)*w;
                    V outward=unit(V(side*smooth(.01f,.29f,v),smooth(.57f,.03f,v),.89f-1.6f*u));
                    b+=H.dir(outward)*(bulge+.48f*sinf(w*7+wav));
                    b+=H.dir(V(.71f*sinf(21*v+wav),.44f*sinf(16*v+wav),breeze));
                    b=tuck(b);
                    Knot next{b,j?b-prev.p:Y,u,v,side,value};
                    if(j)strand(prev,next,width*(1-.55f*w),.81f,.000025f);
                    prev=next;
                }
            }
            crownAndNape(side);
            locks(side);cascades(side);veil(side);
            wisps(side);halo(side);
        }
    }
};
