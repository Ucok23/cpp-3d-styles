#pragma once
#include "ground.hpp"
#include "visibility.hpp"

// Main woody axes, tapered branchlets and terminal shoots are retained as
// actual 3D structures. Opposite pairs of leaves spiral about a shoot.
// Dry stems and the exposed heart of an old plant remain visible in gaps.
struct Understory {
    enum Species {Sage, Buckbrush, Chamise, Manzanita, Fern, Dry, SpeciesCount};
    struct Stem {V a,b;float r,tone;};
    struct Leaf {V a,b,c;float tone;};
    struct Shoot {
        V a,b,normal;
        float pigment,width,seed;
        int start,end;
    };
    struct Crown {
        vector<Stem> stems;
        vector<Leaf> leaves;
        vector<Shoot> tips;
        void grow(Species sp,int variety){
            RNG rnd(4823+variety*29737+sp*440132);
            bool spiky=sp==Chamise||sp==Dry;
            bool waxy=sp==Manzanita||sp==Buckbrush;
            float width=spiky?.011f:(waxy?.024f:.017f);
            float leafLength=sp==Fern?.13f:(waxy?.068f:.074f);
            float brittleness=sp==Dry?.51f:rnd(.018f,.14f);
            float spread=spiky?.68f:(sp==Fern?1.08f:.92f);
            float slant=rnd(-.31f,.22f);
            float turn=rnd(0,tau);
            auto shoot=[&](V root,V growth,float age){
                int begin=int(leaves.size());
                V a=unit(growth),u=perp(a),v=cross(a,u);
                V end=root+growth;
                float L=len(growth);
                float angle=rnd(0,tau);
                float color=rnd(.8f,1.13f)*(.88f+.15f*age);
                int pairs=5+rnd.i(4);
                for(int j=0;j<pairs;++j){
                    float k=(j+rnd(.13f,.91f))/pairs;
                    angle+=(sp==Fern?.14f:1.67f)+rnd(-.14f,.14f);
                    V out=u*cosf(angle)+v*sinf(angle);
                    V p=root+growth*k;
                    for(int d:{-1,1}){
                        V direction=unit(out*d+a*(.47f+.71f*k)+Y*rnd(-.12f,.91f));
                        V side=unit(cross(direction,a)+Y*rnd(-.16f,.16f));
                        float stretch=rnd(.65f,1.21f)*(1.18f-.43f*k);
                        V tip=p+direction*(leafLength*stretch*(.65f+L*1.53f));
                        V wing=side*(width*stretch);
                        float stamp=(.71f+.58f*rnd.f())*(.74f+.32f*k+.22f*direction.y);
                        leaves.push_back({p-wing,p+wing,tip,stamp});
                    }
                }
                V norm=unit(end+Y*.31f+a*.16f);
                tips.push_back({root,end,norm,color,width,rnd.f(),begin,int(leaves.size())});
            };
            int arms=(sp==Dry?12:15)+rnd.i(8);
            for(int i=0;i<arms;i++){
                float angle=turn+i*2.399963f+rnd(-.29f,.26f);
                V out(cosf(angle),0,sinf(angle)),side(-out.z,0,out.x);
                float distance=spread*rnd(.18f,.93f);
                float span=distance*rnd(.86f,1.12f);
                float reach=(.51f+.55f*(1.f-distance))*rnd(.73f,1.21f);
                if(sp==Fern)reach*=.66f;
                bool dead=rnd.f()<brittleness;
                V root=out*rnd(.012f,.105f)-Y*.028f;
                float curve=rnd(-.16f,.16f);
                auto axis=[&](float t){
                    float x=span*(.52f*t+.48f*t*t)+slant*reach*t*.34f;
                    float y=reach*(1.23f*t-.23f*t*t);
                    if(sp==Fern)y=reach*sinf(2.13f*t);
                    return root+out*x+Y*y+side*(curve*t*(1.f-t)*4.f+.015f*sinf(8*t+angle));
                };
                float bark=rnd(.45f,1.28f)*(dead?1.4f:.93f);
                for(int j=0;j<7;j++){
                    float f=j/7.f,u=(j+1)/7.f;
                    V p=axis(f),q=axis(u);
                    stems.push_back({p,q,(.021f-.017f*f)*(waxy?1.f:.65f),bark});
                    if(!j)continue;
                    int d=((j+i)&1)?1:-1;
                    V limb=side*(d*rnd(.16f,.36f))+out*rnd(.07f,.25f)+Y*rnd(.05f,.27f);
                    limb*=1.f-.52f*f;
                    V mid=p+limb*.49f+Y*.051f;
                    V tip=p+limb;
                    stems.push_back({p,mid,.0075f,bark*(.9f+.36f*f)});
                    stems.push_back({mid,tip,.0046f,bark*.91f});
                    int count=sp==Dry?2:3+rnd.i(4);
                    for(int k=0;k<count;k++){
                        float phi=angle+(k+rnd(-.32f,.32f))*2.399963f;
                        float len=rnd(.087f,.254f)*(1.21f-.33f*f);
                        V a=mix(mid,tip,rnd(.04f,1.f));
                        V b=unit(V(cosf(phi),rnd(.49f,1.89f),sinf(phi))+out*.73f)*len;
                        if(dead||rnd.f()<brittleness){
                            stems.push_back({a,a+b,.0019f,bark*1.27f});
                            continue;
                        }
                        shoot(a,b,f);
                    }
                }
            }
            std::sort(tips.begin(),tips.end(),[](const Shoot&a,const Shoot&b){return a.seed<b.seed;});
        }
    };
    struct Stand {
        V pos,color;
        float x,s,height,width,angle,exposure;
        int kind;
    };
    static constexpr int variants=5;
    std::array<Crown,SpeciesCount*variants> growth;
    vector<Stand> bushes;
    bool initial=true;
    void put(float x,float s,float h,float w,V color,Species sp,RNG &r,float sunlight=1.f){
        float angle=r(0,tau);
        int kind=int(sp)*variants+r.i(variants);
        if(initial&&x<0&&((s<26.2f&&x>-13.02f)||(s<28.8f&&x<-13.02f&&s>17.8f)))return;
        float distance=x<0?roadLeft(s)-x:x-roadRight(s);
        if(x<0){
            if(s>156.f){
                float lip=window(166.f,189.f,249.f,264.f,s);
                float pocket=noise(.148f*s,13.f)+.61f*noise(.84f*s+.26f*x,57.f);
                float gaps=step(.032f,.38f,pocket-.23f*noise(s*1.13f,x*.61f));
                float group=step(.126f,-.357f,pocket+.16f*noise(s*.93f,x*.64f));
                float edge=step(4.1f,.78f,distance);
                float light=step(.12f,.36f,noise(.53f*s,x*.31f)+.29f*noise(1.13f*s,x*.71f));
                // Growth above the rim breaks at each drainage cut. Older
                // stems in the shade below carry scattered silver tips.
                if(initial&&edge*lip*gaps>.78f)return;
                h*=1.f+lip*(.13f*group-.49f*gaps)*(.32f+.68f*edge);
                w*=1.f+lip*(.07f*group-.26f*gaps);
                color=mix(color,V(175,165,143),.53f*lip*light);
                color=mix(color,V(116,123,91),.47f*lip*group);
                sunlight*=1.f+lip*(.071f*group+.034f*edge+.136f*light-.27f*gaps);
                sunlight*=1.f-lip*(.127f+.19f*step(2.71f,4.58f,distance));
                float voids=window(186.f,195.f,203.f,207.86f,s);
                float base=step(.38f,1.31f,distance);
                if(initial&&voids>.75f&&distance<1.22f)return;
                h*=1.f-.61f*voids*base*(initial?1.f:.21f);
                w*=1.f-.39f*voids*base;
                sunlight*=1.f-.95f*voids*step(8.91f,2.9f,distance)*(initial?1.f:.19f);
                float trench=window(171.f,187.f,202.f,209.f,s)*step(3.17f,7.18f,distance);
                sunlight*=1.f+1.13f*trench;
                sunlight*=1.f+.29f*window(149.f,163.f,189.f,197.f,s)*edge;
                float shelf=window(201.f,208.f,243.f,258.f,s);
                float point=noise(x*.413f,s*.72f)+.31f*noise(s*.32f,x*1.061f);
                float shade=step(.041f,-.24f,point);
                float warm=step(.083f,.36f,point+.28f*noise(x*.59f,s*.13f));
                sunlight*=1.f-shelf*shade*.53f;
                // Dry channels divide the taller silver shrubs at the rim
                // from younger shoots growing along the scuffed shoulder.
                float creek=window(197.f,210.f,225.f,247.f,s);
                float sparse=window(206.3f,209.8f,211.3f,214.7f,s)
                    +window(221.4f,224.1f,225.8f,229.6f,s);
                float lee=step(.92f,3.39f,distance);
                float shelfFace=window(158.f,168.f,195.f,199.f,s);
                float ravine=window(155.f,167.f,232.f,247.f,s);
                float pit=step(-.13f,.27f,noise(.17f*s,.26f*x)+.51f*noise(s*.51f,x*.66f));
                h*=1.f-creek*(.51f*sparse+.36f*pit)*(.81f+.19f*edge);
                w*=1.f-.31f*sparse-.17f*pit*creek;
                color=mix(color,V(121,146,101),creek*(.27f+.31f*shade));
                color=mix(color,V(152,167,83),shelfFace*edge*.58f);
                sunlight*=1.f+.083f*creek+.53f*ravine*lee+.129f*shelfFace*edge;
                sunlight*=1.f-.73f*window(194.f,198.f,203.f,207.f,s)*step(4.7f,1.36f,distance);
                float crest=window(242.f,251.f,303.f,323.f,s);
                sunlight*=1.f-.27f*crest;
                h*=1.f-.156f*crest;
                w*=1.f-.086f*crest;
                h*=1.f-.43f*shelf*step(-.069f,-.37f,point);
                color=mix(color,V(155,114,87),shelf*warm*.47f);
                color=mix(color,V(137,161,96),shelf*shade*.64f);
                if(s>254.f)color=mix(color,V(144,140,114),.29f);
                float crown=window(270.f,286.31f,315.18f,331.f,s);
                h*=1.f-.37f*crown;
                w*=1.f-.27f*crown;
            }
        }
        if(x>0){
            float rim=step(3.36f,1.31f,distance);
            float late=window(205.f,217.f,286.f,312.f,s);
            float turn=window(246.f,253.f,272.f,284.f,s);
            sunlight*=1.f-.31f*late-.28f*turn-.17f*rim*late;
            float sage=step(.047f,.19f,noise(s*.47f,x*.41f));
            color=mix(color,V(124,135,106),late*rim*sage*.84f);
            float bands=window(204.f,211.f,222.f,228.f,s)
                      +window(229.f,234.f,237.1f,244.f,s);
            float sky=window(1.14f,2.6f,4.37f,7.61f,distance);
            sunlight*=1.f+.83f*bands*sky;
            color=mix(color,V(173,177,105),.61f*bands*sky);
        }
        V pos=surface(x,s)-Y*(.064f+.048f*h);
        bushes.push_back({pos,color,x,s,h,w,angle,sunlight,kind});
        shadeMap.stamp(x,s,w*.91f,.74f);
        if(s>350.f||s< -6.f)return;
        SunSpace::Stem proj(s);
        Basis b=Basis{}.yaw(angle);
        V A=b.x*w,B=b.y*h,C=b.z*w;
        const auto& form=growth[kind];
        for(auto const& shoot:form.tips){
            if(shoot.seed>.49f)break;
            V m=mix(shoot.a,shoot.b,.63f);
            V pt=pos+A*m.x+B*m.y+C*m.z;
            sunSpace.spray(proj.point(pt),(.047f+2.34f*shoot.width)*max(w,h));
        }
    }
    Understory(){
        RNG r(5766611);
        for(int k=0;k<SpeciesCount*variants;k++)growth[k].grow(Species(k/variants),k%variants);
        // Plants establish on pockets of soil. Each patch has a mature
        // mother plant, younger suckers and an irregular margin of seedlings.
        auto colony=[&](float x,float s,float scale,Species kind,V tint,int n,float light=1.f){
            float length=r(.67f,1.92f)*scale;
            for(int j=0;j<n;j++){
                float size=scale*(j==0?1.f:r(.38f,1.f));
                float u=x+(j?r.tri()*length*.78f:0),z=s+(j?r.tri()*length:0);
                if(u>roadLeft(z)-.161f&&u<roadRight(z)+.338f)continue;
                float w=size*r(.71f,1.29f);
                if(u<0&&u>roadLeft(z)-1.f)w=min(w,roadLeft(z)-u+.21f);
                V color=tint*r(.77f,1.17f);
                Species sp=kind;
                if(r.f()<.097f)sp=Dry;
                put(u,z,size,w,color,sp,r,light);
            }
        };
        // The initial gravel bench is deliberately open. The opposing
        // sage bushes are separated by eroded runnels and fallen branches.
        colony(-10.72f,6.86f,1.18f,Buckbrush,{79,94,45},6);




        colony(-9.6f,14.82f,1.07f,Sage,{129,141,121},5);
        colony(-7.98f,19.65f,.73f,Sage,{142,143,121},5);
        colony(-7.83f,24.68f,.69f,Sage,{123,132,103},4);
        colony(-8.02f,26.94f,.94f,Buckbrush,{97,108,68},4);
        colony(-10.63f,125.6f,1.66f,Dry,{151,68,37},3);
        for(float s=-7.f;s<377.f;s+=r(.22f,.86f)){
            for(int j=0;j<13;++j){
                float z=s+r(-.41f,.41f);
                float q=.32f+j*.95f+r(.0f,.98f);
                float x=roadLeft(z)-q;
                if(x< -27.f||z<16.4f||(z<27.f&&q<3.46f))continue;
                float exposed=noise(z*.185f+41,q*.33f)+.47f*noise(z*.44f,q*1.21f);
                float seam=noise(z*.073f+q*.16f,57);
                float colonyMask=.42f+.54f*exposed+.34f*seam;
                if(q<1.93f)colonyMask+=.19f;
                if(z>66.f&&z<94.f&&q<4.6f)colonyMask+=.24f;
                if(z>210.f&&z<270.f&&q<4.6f)colonyMask+=.19f;
                if(z<47&&q<1.73f)colonyMask*=.23f;
                if(z>88&&z<142&&q<2.36f)colonyMask*=.08f;
                if(z>83&&z<120&&q>3.9f)colonyMask*=.57f;
                if(z>146&&z<201&&q<2.54f)colonyMask*=.12f;
                if(z>181&&z<206&&q>3.7f)colonyMask*=.37f;
                if(z>215&&z<265&&q>3.67f)colonyMask*=.62f;
                if(z>270&&z<329&&q>4.f)colonyMask*=.47f;
                if(r.f()>colonyMask)continue;
                float strength=step(.52f,4.62f,q);
                float maturity=r(.5f,1.04f)+.23f*exposed;
                float fullness=mix(.65f,1.29f,strength);
                if(z>89&&z<135)fullness*=.56f;
                if(z>148&&z<212)fullness*=1.f+.5f*strength;
                if(z>261&&z<338)fullness*=.93f;
                if(z>72&&z<86&&q>1.6f)fullness*=1.19f;
                if(z>203&&z<266&&q<3.31f)fullness*=1.34f;
                float size=clamp(fullness*maturity,.21f,1.77f);
                float mixSeed=r.f()+.29f*seam;
                Species sp=mixSeed>.71f?Manzanita:mixSeed>.32f?Sage:Buckbrush;
                if(q>4.f)sp=mixSeed>.55f?Chamise:Buckbrush;
                V hue=mix(V(91,112,59),V(146,148,121),sat(mixSeed));
                if(z<65)hue=mix(hue,V(133,144,122),.68f);
                if(z>69&&z<105){hue=mix(hue,V(138,152,52),.81f);sp=mixSeed>.5f?Fern:Buckbrush;}
                if(z>121&&z<179)hue=mix(hue,V(130,146,61),.48f);
                if(z>180&&z<238)hue=mix(hue,V(129,135,115),.57f);
                if(z>238)hue=mix(hue,V(136,133,75),.57f);
                float light=mix(.97f,.63f,strength);
                if(z>176&&z<245)light*=1.12f;
                if(z>182&&z<230)light*=1.f-.85f*window(201.1f,202.7f,206.71f,209.1f,z+.29f*x+noise(z,x));
                colony(x,z,size,sp,hue,r.i(3)+1,light);
            }
        }
        // The sunny lip above the dark drop at the second hairpin.
        for(float z:{206.92f,208.2f,209.4f,211.07f,213.3f,217.4f,221.1f,225.9f,229.4f,236.14f})
            colony(roadLeft(z)-r(.77f,1.29f),z,r(.59f,1.13f),Sage,{131,145,118},r.i(3)+3);
        for(float z:{213.1f,219.29f,222.4f,226.87f,233.4f})
            colony(roadLeft(z)-r(3.1f,6.86f),z,r(.94f,1.59f),Manzanita,{129,132,94},5,.73f);
        for(float s=-7;s<373;s+=r(.37f,.95f)){
            for(int j=0;j<11;j++){
                float z=s+r(-.61f,.61f);
                float q=r(.26f,1.37f)+j*1.22f;
                float x=roadRight(z)+q;
                float cover=fbm(z*.218f+q*.16f,q*.43f,3,.49f);
                float chance=.062f+.31f*step(55.f,13.f,z)+.082f*step(191.f,248.f,z);
                if(q>3.6f&&z>185&&z<299)chance*=.37f;
                if(q<1.25f)chance*=.47f;
                if(z>76&&z<106&&q<2.73f)chance*=.06f;
                float rim=step(.7f,1.72f,q)*step(3.66f,2.13f,q);
                if(z>201&&z<264)chance+=.29f*rim;
                if(r.f()>chance*step(-.48f,.14f,cover)*1.28f)continue;
                float size=r(.38f,1.07f)*(.73f+.32f*step(.86f,2.51f,q));
                if(z>194&&z<277&&q>3.71f)size*=.59f;
                V hue=mix(V(89,100,48),V(143,139,97),r(.14f,.86f));
                Species sp=r.f()>.55f?Chamise:r.f()>.37f?Sage:Buckbrush;
                float illumination=.83f-.74f*window(82,106,154,179,z);
                illumination*=1.f-.71f*window(187,197,205,214,z);
                illumination*=1.f-.63f*window(257,268,277,287,z)*step(6.f,2.26f,q);
                colony(x,z,size,sp,hue,r.i(4)+1,illumination);
            }
        }
        // Sage occupies the bank where the last rain left a shelf of
        // silt. The approach is bare below the trees. Above the cut the
        // stems thin to yellow sprigs and an occasional bare branch.
        initial=false;
        colony(-15.23f,10.51f,1.17f,Buckbrush,{83,88,37},7,.84f);
        colony(-15.62f,13.11f,1.36f,Buckbrush,{97,113,54},4,.86f);
        colony(-13.94f,13.95f,1.24f,Sage,{97,119,74},5,.8f);
        colony(-14.71f,16.16f,1.15f,Manzanita,{109,116,64},5,.96f);
        colony(-16.72f,20.94f,1.21f,Buckbrush,{124,131,53},4,.81f);
        colony(-10.31f,27.51f,1.13f,Sage,{157,157,129},4,1.27f);
        colony(-8.29f,26.43f,.97f,Sage,{145,151,117},6,1.16f);
        colony(-7.61f,30.24f,1.28f,Sage,{128,142,82},5,1.06f);
        for(float s=30.1f;s<76.3f;s+=r(.41f,1.7f)){
            float d=r(.46f,2.06f);
            if(s<43.f)d+=.76f;
            float size=r(.51f,1.53f);
            V hue=mix(V(136,152,116),V(144,161,88),step(65.f,77.f,s));
            if(r.f()<.14f)hue={137,106,73};
            auto sp=r.f()<.63f?Sage:(r.f()<.17f?Dry:Buckbrush);
            colony(roadLeft(s)-d,s,size,sp,hue,r.i(5)+2,1.12f);
        }
        for(float s=-4.71f;s<74.1f;s+=r(.2f,.63f)){
            float d=r(.52f,2.06f);
            if(s>19.f&&s<34.f)d*=.65f;
            float size=r(.27f,.83f);
            float fresh=window(9.f,14.f,29.f,33.f,s)+window(54.f,59.f,64.f,69.f,s);
            V hue=mix(V(132,114,83),V(114,124,59),fresh);
            auto sp=r.f()<.44f?Chamise:(r.f()<.41f?Dry:Sage);
            if(s<12.f&&s>5.f)sp=Sage;
            if(fresh>.54f&&r.f()>.58f)sp=Buckbrush;
            float light=.93f-.63f*window(51.f,59.f,62.f,69.f,s);
            colony(roadRight(s)+d,s,size,sp,hue,r.i(5)+1,light);
        }
        colony(-11.2f,120.86f,1.62f,Manzanita,{181,94,45},4,1.29f);
        colony(-11.64f,120.31f,1.91f,Chamise,{164,81,35},4,1.34f);
        colony(-11.92f,120.14f,1.75f,Dry,{151,63,31},3,1.25f);
        // Small, differently exposed groups on the ledges of the gully.
        for(float s=181.f;s<224.f;s+=r(2.3f,5.61f)){
            float d=r(3.9f,7.83f);
            auto sp=r.f()<.41f?Sage:Buckbrush;
            V color=sp==Sage?V(142,137,111):V(101,126,53);
            colony(roadLeft(s)-d,s,r(1.14f,2.31f),sp,color,4,.68f);
        }
        colony(-7.11f,212.5f,1.17f,Sage,{139,139,114},7,.81f);
        colony(-8.18f,216.8f,1.42f,Buckbrush,{114,128,74},7,.91f);
        colony(-9.83f,220.7f,1.93f,Manzanita,{89,107,76},5,.87f);
        colony(-6.35f,228.8f,1.37f,Sage,{136,139,119},8,.91f);
        colony(-7.71f,231.9f,1.81f,Chamise,{126,106,85},4,.96f);
        colony(-6.54f,242.3f,1.31f,Sage,{123,141,121},6,.94f);
        colony(-6.19f,245.1f,1.29f,Manzanita,{116,73,44},4,.8f);
        // Distinct age classes grow on the deeper gully, with clumps
        // of desiccated stems among the silver younger leaves.
        for(float z:{142.19f,148.71f,151.43f,158.72f,169.44f,173.4f,177.14f,181.22f,186.15f,188.2f}){
            colony(roadLeft(z)-r(.52f,1.27f),z,r(.31f,.84f),Buckbrush,{142,152,68},6,1.29f);
        }
        for(float z:{174.71f,181.12f,193.5f,197.6f,207.6f,226.3f}){
            colony(roadLeft(z)-r(6.3f,9.7f),z,r(.8f,1.62f),Chamise,{121,144,74},7,.9f);
        }
        for(float z:{208.6f,219.6f,229.2f,240.1f,249.13f,261.5f,266.4f,278.75f}){
            colony(roadLeft(z)-r(.58f,1.17f),z,.71f,Manzanita,{152,83,57},4,.89f);
            colony(roadLeft(z)-r(1.21f,2.86f),z,.64f,Dry,{166,142,109},4,.91f);
        }
        for(float z:{210.6f,228.76f,232.13f,247.51f,251.69f,254.18f,256.9f,267.18f,272.84f}){
            colony(roadLeft(z)-r(.43f,.93f),z,.81f+noise(z*.13f,71),Sage,{146,154,137},6,1.17f);
        }
        for(float z:{252.64f,258.5f,267.11f,272.61f,276.44f,282.11f,289.81f}){
            colony(roadLeft(z)-r(.69f,1.86f),z,r(.72f,1.31f),Chamise,{139,152,74},5,1.31f);
        }
        // Pockets of soil retained in the fractures. A dark cushion on
        // its lip breaks the edge of each long exposed bed.
        for(float z=211.f;z<317.f;z+=r(.57f,2.14f)){
            float d=r(1.17f,23.78f);
            float len=r(.86f,2.39f);
            int children=2+r.i(7);
            for(int k=0;k<children;k++){
                float x=roadRight(z)+d+r.tri()*len;
                float station=z+r.tri()*len*.77f;
                float sunlight=r(.39f,1.29f);
                float shape=r(.42f,1.16f);
                V tone=mix(V(81,96,47),V(164,157,101),r.f());
                if(x<roadRight(station)+.79f)continue;
                colony(x,station,shape,r.f()<.72f?Buckbrush:Sage,tone,2,sunlight);
            }
        }
        for(float z:{208.9f,214.23f,219.71f,220.08f,229.47f,232.71f}){
            float ledge=roadLeft(z)-r(.63f,1.18f);
            colony(ledge,z,r(.56f,1.11f),Sage,{156,171,143},3,1.13f);
            colony(ledge-r(.3f,.76f),z+.37f,r(.39f,.78f),Manzanita,{143,73,43},3,.83f);
        }
        for(float z:{210.74f,214.13f,216.37f,221.41f,223.8f,238.7f,241.2f}){
            colony(roadRight(z)+r(1.72f,3.61f),z,r(.41f,.83f),Buckbrush,{151,169,92},3,1.36f);
        }
        for(float z:{213.f,217.61f,219.87f,222.31f,228.72f,246.33f,251.34f,259.27f,263.83f,272.76f,276.76f,282.19f,285.6f,291.4f,294.4f,299.21f,301.4f}){
            colony(roadRight(z)+r(.92f,1.7f),z,r(.72f,1.21f),Buckbrush,{118,139,61},9,r(.67f,1.34f));
            colony(roadRight(z)+r(1.12f,2.78f),z+.38f,r(.48f,1.38f),Chamise,{144,131,96},5,r(.41f,1.12f));
        }
        // Low brush below the older washout. Its opening into the gorge
        // passes directly under the left edge of the chase camera.
        for(float s:{193.14f,194.91f,195.48f,197.65f,198.82f,201.4f}){
            colony(roadLeft(s)-r(1.76f,2.91f),s,r(.79f,1.36f),Buckbrush,{144,166,76},7,2.81f);
        }
    }
    void draw(Shot const& sh,Buffer& g)const{
        auto const& cam=sh.cam;
        Visibility visible(g);
        struct Chosen {float depth;const Stand *plant;};
        vector<Chosen> queue;
        queue.reserve(bushes.size()/5);
        for(auto const& bush:bushes){
            if(bush.s<sh.s-12.f||bush.s>sh.s+153.f)continue;
            float extent=max(bush.height,bush.width)*1.69f;
            V p=cam.from(bush.pos),q=cam.local(Y)*bush.height;
            if(p.z+extent<.5f||fabsf(p.x)>.812f*p.z+1.22f*extent||
               p.y>.47f*p.z+1.15f*extent||p.y+q.y<-.47f*p.z-1.32f*extent)continue;
            if(visible.hidden(cam,p,p+q,extent))continue;
            queue.push_back({p.z,&bush});
        }
        std::sort(queue.begin(),queue.end(),[](Chosen a,Chosen b){return a.depth<b.depth;});
        int n=0;
        V wind=road.right(sh.s);
        for(auto entry:queue){
            auto const& b=*entry.plant;
            V origin=cam.from(b.pos);
            float dim=max(b.height,b.width)*cam.f/max(.71f,origin.z)/cam.scale;
            if(dim<.95f)continue;
            if(++n==100||n==311)visible.update(g);
            if(n>=100&&visible.hidden(cam,origin,origin+cam.local(Y)*b.height,max(b.height,b.width)*1.69f))continue;
            const auto& plant=growth[b.kind];
            Basis base=Basis{}.yaw(b.angle);
            float gust=noise(.81f*sh.t+b.s*.19f,b.x*.62f)+.43f*noise(b.s*.51f,sh.t*1.22f-b.x*.4f);
            V A=base.x*b.width,B=(Y+wind*(.023f*gust))*b.height,C=base.z*b.width;
            V ax=cam.local(A),ay=cam.local(B),az=cam.local(C);
            auto toEye=[&](V p){return origin+ax*p.x+ay*p.y+az*p.z;};
            auto toWorld=[&](V p){return b.pos+A*p.x+B*p.y+C*p.z;};
            float kx=.51f*cam.w/cam.f,ky=.51f*cam.h/cam.f;
            auto frame=[&](V p){return p.z>.49f&&fabsf(p.x)<kx*p.z+.39f&&fabsf(p.y)<ky*p.z+.39f;};
            if(dim>14.f)for(auto const& limb:plant.stems){
                V a=toEye(limb.a),q=toEye(limb.b);
                if(!frame(a)||q.z<.48f)continue;
                V p=cam.projectCam(a);
                float r=limb.r*b.height*cam.f*p.z;
                if(r<.29f)continue;
                V stemColor=V(7,6,8)+V(64,42,27)*(b.exposure*(.41f+.53f*limb.a.y)*limb.tone);
                g.line(p,cam.projectCam(q),max(.34f,r),max(.27f,.61f*r),stemColor);
            }
            SunSpace::Stem proj(b.s);
            V sun=base.local(road.basis(b.s).world(sunlight(b.s)));
            float avgSun=sunSpace.transmittance(proj.point(toWorld({0,.68f,0})),.13f,.76f);
            float nearShade=step(7.f,36.f,dim);
            float tips=clamp(.086f+dim*.020f,.087f,1.f);
            float individual=step(13.f,42.f,dim);
            float quality=step(32.f,85.f,dim);
            float dry=b.kind/variants==Dry;
            float pocket=step(.57f,3.14f,roadLeft(b.s)-b.x);
            float slope=window(151.f,166.f,235.f,260.f,b.s);
            float rim=step(.44f,2.89f,b.x-roadRight(b.s));
            float lightGain=slope*(.27f+.38f*pocket+.164f*rim);
            for(auto const& shoot:plant.tips){
                if(shoot.seed>tips)break;
                V a=toEye(shoot.a),q=toEye(shoot.b);
                if(!frame(q)||a.z<.43f)continue;
                float angular=sat(.44f+.59f*dot(sun,shoot.normal));
                float sunlit=avgSun;
                if(nearShade>.002f){
                    V point=proj.point(toWorld(mix(shoot.a,shoot.b,.92f)));
                    sunlit=mix(sunlit,sunSpace.transmittance(point,.089f,.93f),nearShade);
                }
                float light=b.exposure*shoot.pigment*(.32f+.68f*sat(shoot.b.y));
                float gain=(.169f+.174f*shoot.b.y+sunlit*(.178f+.782f*angular))*light;
                gain+=lightGain*light*(.77f*sunlit*(.31f+.88f*angular)-.22f);
                if(gain>1.16f)gain=1.16f+.21f*(gain-1.16f);
                V color=V(3,4,6)+b.color*gain;
                if(dry)color=mix(color,V(125,98,66)*gain,.56f);
                V u=cam.projectCam(a),v=cam.projectCam(q);
                if(shoot.seed>individual){
                    float size=max(.39f,shoot.width*dim*cam.scale*(1.32f-.48f*individual));
                    g.line(u,v,size,max(.29f,.53f*size),color*(.798f+.34f*shoot.seed));
                    continue;
                }
                g.line(u,v,.41f,.28f,color*.52f);
                int stepCount=shoot.seed<quality?1:2;
                for(int k=shoot.start;k<shoot.end;k+=stepCount){
                    const auto& l=plant.leaves[k];
                    V tip=toEye(l.c);
                    if(tip.z<.51f)continue;
                    V col=color*l.tone;
                    V L=toEye(l.a),R=toEye(l.b);
                    if(min(L.z,R.z)<.46f)continue;
                    g.projected({cam.projectCam(L),col*.74f},{cam.projectCam(R),col*.91f},{cam.projectCam(tip),col*1.14f},BRUSH);
                }
            }
        }
    }
};
