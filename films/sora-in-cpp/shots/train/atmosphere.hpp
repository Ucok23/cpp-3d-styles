#pragma once
// The distant luminous field is evaluated once from the common sky camera.
// Angular volumes are small enough that the train has no visible translation
// relative to them. Each layer has its own density, wind and source of light.
struct Atmosphere {
    static float vapour(V p){
        int i=std::floor(p.x),j=std::floor(p.y),k=std::floor(p.z);
        float x=fade(p.x-i),y=fade(p.y-j),z=fade(p.z-k);
        U seed=U(i)*19391u+U(j)*719u+U(k)*230353u;
        auto row=[&](U u){return mix(rnd(u),rnd(u+19391),x);};
        return mix(mix(row(seed),row(seed+719),y),mix(row(seed+230353),row(seed+231072),y),z);
    }
    static float billows(V p,int levels=4){
        float a=.52f,n=0;
        for(int i=0;i<levels;i++){
            n+=a*(vapour(p)-.5f);
            p=V(1.66f*p.x+.95f*p.y-.64f*p.z+21,-.85f*p.x+1.82f*p.y+.73f*p.z+70,
                .92f*p.x-.19f*p.y+1.84f*p.z+113);
            a*=.58f;
        }
        return n;
    }
    struct Roll {
        float x,y,z,rx,ry,rz;
    };
    // Water-carrying air rises above the turbulent cloud base. Trace several
    // differently sized cells, with correlated displacement across adjacent
    // cells. A short probe towards the sun gives the bright silver edge.
    template<size_t K> static V trace(V sky,float u,float v,const Roll(&rolls)[K],
                          float extinction,V core,V rim,float sunX,float roughness) {
        struct Cell{float d,c,rz;};
        Cell cells[K];int hits=0;
        float lo=1e3f,hi=-1e3f;
        for(auto& r:rolls){
            float dx=(u-r.x)/r.rx,dy=(v-r.y)/r.ry;
            float d=1-dx*dx-dy*dy;
            if(d<-.37f)continue;
            float w=r.rz*sqrtf(d+.37f);
            lo=min(lo,r.z-w);hi=max(hi,r.z+w);
            cells[hits++]={d,r.z,1/r.rz};
        }
        if(!hits)return sky;
        auto edge=[&](float z){
            float e=-1.3f;
            for(int i=0;i<hits;i++)e=max(e,cells[i].d-sq((z-cells[i].c)*cells[i].rz));
            return e;
        };
        float step=(hi-lo)/26;
        float trans=1;
        V sum;
        for(int i=0;i<26;i++){
            float z=lo+(i+.5f)*step;
            float e=edge(z);
            if(e<-.33f)continue;
            V p((u+.21f*z)*.043f,(v-.1f*z)*.069f,z*.049f);
            float n=billows(p);
            float d=e+roughness*n;
            if(d<0)continue;
            float density=smooth(.0f,.39f,d);
            float phase=.15f+.83f*ga((u-sunX)/197);
            float rimSun=ga((e-.01f)/.31f);
            float above=billows(p+V(.084f,-.56f,.41f),3);
            float direct=sat(.11f+(n-above)*1.33f+.46f*rimSun-.28f*d);
            float ice=smooth(161,202,core.x);
            float ambient=.918f+.071f*smooth(208,118,v)+.091f*(.71f+n);
            ambient=mix(ambient,1.034f+.041f*n,ice);
            V light=mix(core*ambient,rim,(.29f+.71f*phase)*direct);
            float alpha=1-std::exp(-density*step*extinction);
            sum+=light*light*(alpha*trans);
            trans*=1-alpha;
            if(trans<.003f)break;
        }
        V a=sum+sky*sky*trans;
        return {sqrtf(a.x),sqrtf(a.y),sqrtf(a.z)};
    }
    static V sample(float x,float y){
        float f=fbm(x*.0037f+13,y*.011f+7,5)-.513f;
        float b=fbm(x*.012f+.83f*f,y*.027f+1.21f*f,6)-.524f;
        float q=fbm(x*.032f+1.04f*b,y*.074f+2.74f*f,5)-.53f;
        float t=fbm(x*.026f+.39f*b,y*.19f+.63f*q,5)-.55f;
        float u=x+17*f+11*b+5*q;
        float v=y+9*f+8*b+4*q+2*t;
        float h=300-v;
        // Molecular sky, a high layer of broken cirrostratus and warm
        // scattered light along the horizon. Values are camera primaries.
        V c=mix(V(123,164,207),V(181,211,238),smooth(-16,151,y));
        c=mix(c,V(157,191,222),smooth(222,327,y));
        float west=ga((u-196)/652);
        float high=ga((v-75)/120);
        float shafts=ga((u-380)/358,(v-205)/87);
        c+=V(22,16,9)*f+V(19,16,12)*b+V(12,11,8)*q;
        c=c-V(17,12,9)*ga((u-133)/323,(v-83)/24);
        c=c-V(21,15,10)*ga((u-377)/278,(v-106-24*f)/29);
        c=c-V(13,11,7)*ga((u-573)/246,(v-145-21*b)/46);
        c+=V(16,12,9)*ga((u-755)/373,(v-76)/91);
        c+=V(8,9,8)*ga((u-1052)/335,(v-113)/117);
        float stream=fbm((u-1.41f*v)*.0064f,(v+.21f*u)*.027f+f,6)-.47f;
        c+=V(49,38,28)*(stream*high);
        float shear=fbm(u*.0071f,v*.038f-1.8f*f,5)-.49f;
        c+=V(14,11,9)*ga((v-115+17*shear)/15)*ga((u-184)/139);
        c=c-V(21,14,8)*ga((v-125-32*b)/23)*ga((u-357)/162);
        c+=V(42,35,31)*ga((v-66-.51f*(u-433)+27*f)/19)*ga((u-452)/91);
        c+=V(24,21,15)*(high*west*ga((v-54-.079f*(u-481))/16))*ga((u-502)/291);
        float under=sat(.16f+.78f*west+.46f*shafts+1.47f*f+.81f*b+.4f*q);
        float spot=ga((u-277)/419,(v-198)/43);
        c=mix(c,V(246,251,235),spot*(.25f+.65f*under));
        c+=V(31,23,11)*ga((v-216-.043f*(u-762)-11*f)/23)*ga((u-883)/439);
        c=c-V(22,15,11)*ga((v-239-14*b)/14)*ga((u-710)/116);
        c+=V(18,12,6)*ga((v-164-29*f)/25)*ga((u-349)/345);
        c+=V(20,16,10)*ga((v-86+41*f)/15)*ga((u-98)/204);
        c+=V(39,31,25)*ga((v-256-21*b)/27)*ga((u-522)/276);
        // Weather over the left opening. A ragged cap at camera left trails
        // into an almost vertical veil of rain. Below it the horizon stays warm.
        if(v>61&&v<291&&u<328){
            constexpr Roll westBank[]={
                {-14,139,-7,89,29,39},{56,145,-11,81,37,33},{88,147,-11,66,35,36},
                {134,163,-2,49,32,31},{167,182,2,42,44,36},{191,181,-7,35,40,43},
                {205,187,4,23,34,31},{143,207,-11,25,36,32},{183,207,5,43,30,28},
                {22,161,-8,104,23,37},{126,229,-17,81,17,31}
            };
            V bank=trace(c,u+8*t+5*b,v+11*q,westBank,.027f,{121,155,193},{201,224,235},357,1.02f);
            float ash=ga((u-23)/116,(v-163)/21);
            c=mix(bank,c,.41f*ash+.12f*ga((v-126)/22)+.71f*ga((v-219)/11)*ga((u-84)/98));
            c+=V(8,7,5)*ga((v-111-15*q)/17)*ga((u-33)/153);
            c+=V(13,11,8)*ga((v-121-.23f*(u-92)-9*b)/8)*ga((u-81)/63);
            c+=V(7,6,2)*ga((u-142)/128,(v-141-17*b)/7);
            float side=ga((u-143)/81,(v-111-.32f*(u-102)-11*b)/12);
            c+=V(24,18,12)*side;
            float sunlit=ga((u-249)/66,(v-167-13*q)/52);
            c+=V(23,16,8)*sunlit;
        }
        // The broad bright break is made of many thin wisps. A second bank
        // sits in front of the gap, partially obscuring the sunlit edge.
        if(v>75&&v<303&&u>122&&u<801){
            constexpr Roll wisps[]={
                {295,153,20,84,16,13},{367,158,25,52,16,15},{387,170,5,82,27,16},
                {423,186,-4,66,33,27},{393,197,-14,72,28,27},{338,205,-11,107,22,19},
                {448,217,3,49,27,24},{371,226,8,124,26,24},{452,252,-10,91,18,14}
            };
            c=trace(c,u+15*q,v+17*t,wisps,.063f,{227,241,232},{253,255,248},383,1.79f);
            constexpr Roll grey[]={
                {491,158,0,33,18,20},{534,181,-12,61,39,27},{583,187,2,53,44,35},
                {515,209,-19,39,19,27},{574,229,6,47,29,23},{614,168,11,28,32,30}
            };
            V bank=trace(c,u+19*q+6*b,v+17*t+15*b,grey,.045f,{134,171,209},{185,215,237},397,1.43f);
            c=mix(c,bank,sat(.86f-.56f*ga((v-162+13*b)/24)));
            c=c-V(14,9,4)*ga((v-232+14*(.7f*b+.3f*t))/29)*ga((u-548)/88);
            c=c-V(16,8,1)*ga((u-587)/79,(v-177-11*f)/28);
            c+=V(9,7,2)*ga((v-183+12*q)/7)*ga((u-445)/69);
            float breaks=ga((u-384)/123,(v-194)/33);
            float mist=fbm(u*.036f+q*1.73f,v*.137f+f*2,5)-.497f;
            float spark=smooth(.013f,.244f,.62f*t+.59f*b+.88f*q+.34f*f+mist);
            c=c-V(25,19,11)*(breaks*spark);
            c+=V(18,14,8)*(breaks*mist);
            c+=V(22,16,8)*ga((v-182-7*mist)/9)*ga((u-478)/87);
            c=c-V(23,19,13)*ga((v-247-14*mist)/15)*ga((u-381)/164);
            c+=V(15,11,6)*ga((v-264+9*mist)/6)*ga((u-539)/101);
            c+=V(6,5,5)*(breaks*t);
            float film=ga((u-378)/148,(v-171)/62);
            float vapour=fbm(.014f*u+1.8f*q,.081f*v-1.66f*b,7)-.47f;
            c+=V(41,29,16)*(vapour*film);
            c+=V(12,11,9)*ga((v-171-.25f*(u-411)+11*vapour)/7)*ga((u-411)/133);
            c=c-V(9,7,5)*ga((v-156-.41f*(u-358)+15*mist)/11.4f)*ga((u-344)/94);
            // A thin high cloud casts a dappled shadow on the sunlit break.
            // Forward scatter is strongest on the fringes of the shadow.
            float opening=ga((u-364)/139,(v-181)/46);
            V p(.043f*(u-.41f*v),.119f*v+2.17f*b,.03f*u+.01f*v);
            float cloud=billows(p,6)+.44f*billows(p+V(6.1f,.52f,.68f),4);
            float far=billows(p+V(.15f,-.19f,.029f),4);
            float shade=smooth(-.082f,.182f,cloud+.62f*far);
            float edge=ga((far-.021f)/.14f);
            c+=V(8,6,4)*(opening*edge);
            c-=V(31,21,11)*(opening*shade*sat(.65f+mist));
            c+=V(12,9,5)*(opening*(b+mist+1.18f*t));
            c+=V(19,12,7)*ga((u-447)/81,(v-213+29*mist)/21);
        }
        // Flat low cloud has much greater horizontal extent than vertical
        // thickness. Let its edge shear with the wind and the rising warm air.
        float low=fbm(u*.006f+2.63f*f,v*.059f+.73f*b,6)-.51f;
        float dark=ga((v-247.f-.018f*(u-236)+13*low)/19)*ga((u-244)/161);
        float band=ga((v-276-.134f*(u-79)+13*low)/21)*ga((u-47)/193);
        float copper=ga((v-327-.026f*u-8*low)/41)*ga((u-23)/194);
        c=mix(c,V(227,209,185),.85f*copper);
        c=mix(c,V(123,159,189),sat(.77f*dark+.81f*band));
        c+=V(16,13,8)*ga((u-49)/111,(v-238-8*low)/27);
        c=c-V(18,11,8)*ga((u-143)/134,(v-305-14*low)/23);
        c+=V(9,8,4)*ga((u-133)/113,(v-293-4*t-.11f*(u-99))/4.f);
        float lowSun=ga((u-382)/96,(v-286+11*b)/39);
        float breakSun=ga((u-705)/94,(v-300-8*low)/41);
        c+=V(35,24,9)*(lowSun+.93f*breakSun);
        c+=V(12,12,9)*(dark+band)*(t+.3f*b);
        c+=V(27,21,12)*ga((v-276+11*low)/5)*ga((u-242)/156);
        c+=V(23,20,12)*ga((v-261+16*low)/4)*ga((u-347)/241);
        c+=V(19,14,8)*ga((v-279+10*low)/3.1f)*ga((u-560)/131);
        c+=V(18,11,4)*ga((v-265-11*low+3*q)/5)*ga((u-467)/187);
        c+=V(15,8,2)*ga((v-292-7*b-5*t)/5)*ga((u-504)/155);
        c+=V(51,41,26)*ga((v-267+6*low)/5)*ga((u-302)/62);
        c+=V(8,12,9)*ga((v-242+14*low)/7)*ga((u-191)/116);
        c=c-V(27,19,14)*ga((v-301+8*low)/17)*ga((u-572)/95);
        c=c-V(16,11,9)*ga((v-293+11*low)/7)*ga((u-612)/68);
        c+=V(49,32,21)*ga((v-287-12*low)/8)*ga((u-454)/63);
        c+=V(31,23,5)*ga((v-316-.084f*(u-52)+8*b)/13)*ga((u-45)/136);
        c=c-V(18,12,4)*ga((v-271-14*low)/5.6f)*ga((u-499)/93);
        c+=V(9,7,6)*ga((v-299+.11f*(u-243)-11*low)/3.3f)*ga((u-225)/171);
        c=c-V(11,9,6)*ga((v-271+.021f*(u-297)-4*t)/7.8f)*ga((u-417)/193);
        c+=V(11,11,10)*(fbm(x*.0063f,y*.024f,6)-.51f);
        c=c-V(15,10,6)*ga((v-225+8*low)/11)*ga((u-193)/249);
        c+=V(9,7,5)*(q+low+.7f*t);
        c=c-V(21,17,14)*ga((v-197+.065f*(u-935)-5*low)/5)*ga((u-933)/42);
        c=c-V(9,7,8)*ga((v-224+5*t)/4)*ga((u-899)/58);
        c+=V(7,7,4)*ga((v-216-5*low)/13)*ga((u-948)/308);
        c+=V(10,8,5)*ga((u-116)/291,(v-293+17*low)/31);
        c+=V(13,7,1)*ga((u-119)/171,(v-296+7*t)/13);
        c+=V(11,7,3)*ga((u-391)/114,(v-276+7*t)/35);
        c+=V(18,12,9)*ga((u-419)/89,(v-259-27*b)/9.1f);
        c+=V(36,32,19)*ga((u-172)/60,(v-114-.34f*(u-139)+11*q)/11);
        c+=V(24,18,15)*ga((u-64)/142,(v-117+.077f*(u-47)+4*b)/7);
        c+=V(33,26,17)*ga((u-492)/88,(v-52-.106f*(u-475)+19*q)/8);
        if(h<0)c=mix(c,V(125,150,161),smooth(13,77,-h));
        return vmin(c,V(253,255,254));
    }
};
