#pragma once
#include "radiance.hpp"
#include "shot.hpp"
// A grader has pushed the darker crushed rock to the outside and left two
// windrows. The rain gutter and the inner windrow do not run parallel.
// The offsets are in metres relative to the rear axle's line of travel.
struct CrossSection {
    float bank,grit,channel,flute,water;
    CrossSection(float s,float t){
        constexpr float bankX[]={-3.f,-3.86f,-4.98f,-5.83f,-5.71f,-6.24f,-5.64f,-5.15f,-4.97f,-4.4f,-4.55f,-4.21f,-4.15f,-4.13f,-4.1f,-3.91f,-3.98f,-4.05f,-4.13f,-4.1f,-4.02f,-3.62f,-3.58f};
        constexpr float gritX[]={-2.86f,-3.25f,-3.74f,-4.12f,-4.75f,-5.06f,-3.59f,-3.16f,-3.f,-3.19f,-3.59f,-3.81f,-4.f,-4.18f,-3.53f,-3.32f,-3.43f,-3.31f,-3.16f,-2.91f,-2.56f,-2.16f,-2.34f};
        constexpr float rutX[]={-2.07f,-2.14f,-2.79f,-3.25f,-3.46f,-3.77f,-3.23f,-3.06f,-2.86f,-2.87f,-2.86f,-2.96f,-2.96f,-2.89f,-2.62f,-2.54f,-2.64f,-2.58f,-2.43f,-2.39f,-2.38f,-2.08f,-1.99f};
        constexpr float groove[]={-1.46f,-1.72f,-1.82f,-2.15f,-2.12f,-2.21f,-2.17f,-2.f,-1.88f,-1.74f,-1.56f,-1.63f,-1.64f,-1.72f,-1.61f,-1.58f,-1.74f,-1.81f,-1.77f,-1.59f,-1.62f,-1.65f,-1.49f};
        float slalom=.13f*noise(s*.103f,78)+.059f*noise(s*.31f,45);
        bank=sample(bankX,t)+.21f*noise(s*.071f,56.f)+.019f*noise(s*1.18f,0);
        grit=sample(gritX,t)+.14f*noise(s*.103f,614)+.055f*noise(s*.69f,28)+.027f*noise(s*2.f,89);
        channel=sample(rutX,t)+slalom;
        flute=sample(groove,t)+slalom*.43f+.081f*noise(s*.115f,687)+.019f*noise(s*.8f,699);
        water=bank+.12f*noise(.29f*s,63)+.048f*noise(.72f*s,14);
    }
    float relief(float x,float s,float t)const{
        float level=noise(x*4.69f,s*.53f)+.51f*noise(x*10.31f,s*1.78f);
        float runoff=window(.34f,1.15f,2.86f,4.26f,t);
        float erosion=step(.34f,.11f,fabsf(x-water)+.096f*level);
        float ridge=step(.61f,.0f,fabsf(x-grit));
        float crack=step(.161f,.012f,fabsf(x-channel));
        float gravel=step(.142f,-.021f,fabsf(x-flute));
        float path=step(.59f,.14f,fabsf(x-(grit+channel)*.5f));
        float wash=step(.38f,.05f,fabsf(fabsf(x+.14f*noise(.14f*s,45))-.84f));
        float ripples=.011f*noise(x*7.72f,s*2.93f)+.0089f*noise(x*19.7f,s*9.7f);
        float loose=step(grit+.37f,grit-.17f,x);
        float later=window(11.31f,12.51f,20.93f,22.71f,t);
        float runnel=step(.28f,.047f,fabsf(x-channel+.037f*level));
        float outside=step(.39f,.04f,fabsf(x-grit+.61f+.067f*level));
        float ridgelet=step(.27f,.041f,fabsf(x-channel+.34f+.06f*level));
        float cross=step(.46f,.22f,fabsf(x-flute+.05f*level));
        float pathDepth=later*(-.031f*runnel-.023f*outside+.017f*ridgelet-.013f*cross);
        pathDepth+=.011f*noise(x*5.9f,s*.64f)*loose*later;
        return -.086f*runoff*erosion+ridge*.012f-crack*.015f+gravel*.008f-path*.013f
               +pathDepth+.011f*level*loose-.005f*wash+ripples*(.19f+.81f*loose);
    }
};
// An angular exposed pebble and its dark recess. Two populations are used
// in the windrows, at irregular scales, and a finer fraction in the wheel lines.
inline float roadStone(float x,float s,float amp){
    float i=floorf(x),j=floorf(s);x=x-i-.5f;s=s-j-.5f;
    float r=noise.fetch(int(i),int(j));
    float aspect=noise.fetch(int(i)+1,int(j));
    x+=r*.59f; s+=.58f*noise.fetch(int(i),int(j)+1);
    float d=max(fabsf(x-.51f*aspect*s),max(fabsf(.51f*x+s),fabsf(s*.88f-x*.56f)));
    float edge=.161f+.22f*r;
    float face=step(edge,edge-.043f,d);
    float shade=step(edge+.11f,edge,d-.043f*x);
    return amp*((2.1f*r-.54f+1.52f*x-1.24f*s+aspect*.68f)*face-.41f*(shade-face));
}
struct Aggregate {
    V color;
    float gritAmount;
    Aggregate(float x,float s,float t,float u,float v,float n,float nn,float n3,float grain,float texture){
        CrossSection a(s,t);
        float early=step(3.86f,2.72f,t);
        float wide=window(2.34f,3.71f,5.28f,6.13f,t);
        float shale=window(5.1f,5.92f,8.57f,10.49f,t);
        float ford=window(.34f,1.18f,2.54f,3.57f,t);
        float sand=step(9.47f,11.79f,t);
        float turn=window(11.43f,12.94f,15.6f,17.38f,t);
        float apron=step(15.88f,19.26f,t);
        float exposed=window(11.35f,12.49f,13.46f,14.52f,t);
        float f=fbm(.93f*x,.067f*s,3,.48f);
        float draw=noise(2.33f*x,.217f*s)+.56f*noise(x*6.18f,s*.692f)+.28f*noise(x*17.7f,s*1.87f);
        float fragments=grain+n3*.66f+nn*.46f;
        float wobble=n*.041f+nn*.036f+n3*.026f;
        float cut=step(a.grit+.23f,a.grit-.13f,x+.146f*draw+.089f*n+.05f*nn+.042f*fragments);
        float outer=step(a.bank+.18f,a.bank-.08f,x+.014f*draw+.039f*fragments);
        float dry=step(.3f,-.23f,f+n*.39f+draw*.61f);
        float line=x-a.channel;
        float secondary=x-a.flute;
        float drift=step(.49f,.19f,fabsf(line)+.12f*draw+.069f*nn+.063f*fragments);
        float trench=step(.115f+.054f*wide,.018f,fabsf(line+.018f*n+.018f*nn)+.059f*fragments);
        float worn=step(.063f,.007f,fabsf(line-.184f+.098f*draw+.009f*nn)+.04f*fragments);
        float split=step(.288f,.006f,fabsf(line+.117f*draw+.54f)+.068f*nn+.083f*fragments);
        float runnel=step(.234f,.01f,fabsf(secondary)+.088f*draw+.068f*nn+.089f*fragments);
        float seam=step(.075f,.004f,fabsf(secondary+wobble*.68f)+.063f*fragments);
        float braid=step(.11f,.01f,fabsf(secondary-.328f+.117f*draw)+.054f*fragments);
        float rut=step(.152f,-.019f,fabsf(x-a.grit+.151f*draw)+.062f*nn+.048f*fragments);
        float doubleRut=step(.226f,.025f,fabsf(x-a.grit+.802f+.113f*draw)+.126f*fragments);
        float wear=step(.085f,.007f,fabsf(frac(2.31f*x+.33f*draw+.081f*noise(x,s))-.5f)+.14f*fragments);
        float pair=step(.406f,.102f,fabsf(fabsf(x+.105f*draw)-.819f)+.178f*fragments);
        float pale=window(a.grit-.07f,a.grit+.34f,a.channel-.3f,a.channel+.014f,x+.083f*draw+.063f*fragments);
        // Granitic soil changes to darker crushed rock and a clay apron.
        V base=mix(V(207,193,169),V(238,212,180),sand);
        base+=V(9,15,16)*(shale+wide*.61f);
        base=mix(base,V(222,193,154),.94f*apron);
        V chip=mix(V(198,188,171),V(171,166,161),shale*.94f);
        chip=mix(chip,V(171,146,123),sand);
        chip=mix(chip,V(171,149,123),apron);
        chip+=V(1,.97f,.92f)*(13.f*draw+13.f*dry);
        float paleRoad=shale+wide;
        float outcrop=step(.49f,-.019f,u+.092f*n+.1f*nn+.131f*fragments);
        V crush=mix(V(157,148,134),V(132,128,130),shale);
        crush=mix(crush,chip+V(9,9,4),sand);
        chip=mix(chip,crush,outer);
        base=mix(base,chip,cut);
        base=mix(base,V(154,148,135),outcrop*(.63f-.48f*sand));
        if(shale>.01f){
            float central=step(-2.32f,-3.29f,x+.42f*draw+.09f*fragments);
            base=mix(base,V(162,157,152),central*shale*.67f);
        }
        float pebble=1.f-.75f*apron;
        float windrow=drift*(.13f+.22f*dry+.18f*wide)+trench*(.33f+.53f*turn+.19f*wide)
                 +worn*.29f+split*(.53f*wide+.41f*shale+.31f*turn)
                 +doubleRut*(.58f*wide+.27f*shale)+rut*(.31f+.32f*paleRoad);
        windrow*=pebble;
        float fines=(runnel*(.106f+.33f*wide+.224f*shale)+seam*(.47f+.55f*shale)+braid*(.31f+.21f*shale))*pebble;
        float ruts=windrow+fines+.116f*pair+.092f*wear;
        float white=window(13.6f,14.49f,14.92f,15.74f,t);
        float scoured=window(11.6f,13.5f,16.73f,17.93f,t);
        float churn=step(-.22f,.33f,n+.68f*nn+.31f*dry);
        ruts*=1.f-.44f*scoured+.31f*scoured*churn;
        base+=V(1,.97f,.86f)*(-49.f*ruts);
        float parch=window(10.91f,11.41f,11.83f,12.71f,t);
        base+=V(31,22,17)*parch*step(.18f,1.43f,u);
        base+=V(13,15,13)*pale*(1.f+.47f*wide+1.24f*white);
        base+=V(12,13,11)*step(a.channel-.38f,a.channel+.081f,x)*sand;
        // Intermittent run-off and a seam of grass below the early bank.
        float gulch=step(.367f,.143f,fabsf(x-a.water)+.129f*n+.127f*nn+.113f*fragments);
        float moss=step(-.18f,.12f,noise(1.98f*x,s*.93f)+.66f*noise(7.48f*x,s*1.82f)+.67f*fragments);
        base=mix(base,mix(V(134,124,94),V(99,108,51),moss),ford*gulch*(.58f+.42f*moss));
        float straw=early*step(.58f,.014f,u+.071f*nn+.119f*fragments);
        base=mix(base,V(151,141,84),straw*(.59f+.27f*moss));
        // Rain exposes pale pieces of bedrock on the outer lip, interleaved
        // with looser gravel. The seam grows cleaner at the bend.
        float mature=step(13.91f,16.39f,t);
        float lipOffset=.163f+.164f*apron+.019f*noise(s*.89f,21);
        float lip=step(.272f-.05f*mature,.102f-.023f*mature,fabsf(u-lipOffset+.064f*n)+wobble+.081f*fragments);
        float wash=step(.44f,-.01f,u+(.516f*draw+.233f*nn+.17f*fragments));
        float drains=step(.17f,-.098f,f+.61f*nn+.5f*fragments);
        float streaks=step(.062f,.005f,fabsf(u-.329f+.13f*n+.073f*nn)+.069f*grain);
        float light=sat(lip*(.89f+.077f*drains)+wash*(.71f*exposed)+streaks*(.31f+.39f*apron));
        base=mix(base,mix(V(251,218,174),V(243,211,162),apron),light*step(9.64f,11.71f,t));
        base+=V(28,24,18)*(wash+.32f*lip)*exposed;
        base+=V(24,23,19)*lip*mature;
        float darkEdge=step(.37f,.051f,fabsf(x-a.grit+.117f*draw)+.032f*fragments);
        base-=V(24,21,16)*(darkEdge*(.82f+.31f*drains)*mature);
        float slit=step(.023f,.003f,fabsf(x-a.channel-.074f+.024f*draw)+.021f*fragments);
        slit*=.31f+.51f*step(.047f,.28f,draw+.36f*nn);
        base-=V(57,53,48)*(slit*step(.64f,.22f,f)*mature);
        float flecks=step(.01f,.32f,n3+.59f*nn+.71f*grain+.51f*draw);
        base+=V(41,37,32)*(flecks*(wash+.61f*cut)*exposed);
        // The dry inner gutter cuts through exposed gray shale.
        float ditch=step(1.42f,.071f,v+.156f*n+.104f*nn+.149f*fragments);
        float channel=step(.352f,.109f,fabsf(v-.326f+.106f*draw)+.173f*nn+.194f*fragments);
        V hard=mix(V(134,113,91),V(117,109,103),shale);
        hard=mix(hard,V(227,182,127),channel*shale);
        base=mix(base,hard,sat(ditch*.92f+.121f*early*ditch+.46f*shale*ditch));
        // Coarse shale bands are raked to either side. A finer,
        // pale ribbon of dust is retained against the raised outer lip.
        float scrape=window(13.3f,14.6f,20.3f,21.97f,t);
        float lane=step(a.grit+.37f,a.grit-.13f,x+.13f*draw+.048f*fragments);
        float scatter=step(-.037f,.32f,n3+.42f*draw+.68f*nn+.47f*grain);
        float spill=step(.31f,-.05f,fabsf(x-a.grit-.169f+.25f*draw)+.28f*nn+.09f*n3);
        base=mix(base,(V(151,134,121)+V(1,.96f,.89f)*(26.f*f+27.f*draw+36.f*scatter)),lane*scrape*.51f);
        base+=V(13,12,11)*spill*scrape;
        float cloud=step(-.31f,.09f,nn+.53f*n+.67f*f+.39f*draw);
        float edgeScuff=step(.56f,.07f,u+.086f*nn+.26f*draw+.15f*fragments);
        base-=V(17,12,6)*edgeScuff*scrape*cloud;
        float roughness=.143f+.32f*cut+.19f*outer+.47f*ditch+.42f*early*straw+.56f*ruts;
        roughness+=scrape*(.056f*spill+.061f*lane-.104f*apron);
        roughness+=.28f*light+.32f*doubleRut+.15f*flecks*cut+.29f*outcrop;
        float grit=grain*51+n3*37+nn*15;
        if(texture>.01f){
            grit+=roadStone(16.26f*x+1.06f*s,12.16f*s-1.7f*x,67.f)*texture;
            grit+=roadStone(32.3f*x+1.1f*s,34.71f*s-5.6f*x,66.f)*texture;
            grit+=roadStone(8.03f*x-1.47f*s,7.1f*s+1.72f*x,52.f)*texture*exposed;
        }
        base+=V(1,.976f,.94f)*(roughness*grit+10*f+12*draw+8*n);
        if(t>9.76f){
            float late=step(13.42f,15.91f,t);
            float apron=step(16.03f,18.63f,t);
            float margin=.14f*noise(s*.26f,93)+.024f*noise(s*2.8f,20);
            float seam=step(.41f,.1f,u+.089f*grain+.146f*nn+margin)*step(13.1f,14.53f,t);
            float spill=step(.39f,-.08f,u+.29f*draw+.18f*n+.06f*grain);
            float cap=window(13.09f,13.83f,16.84f,18.41f,t);
            float white=step(.39f,.06f,fabsf(x-(a.grit+.46f))+.088f*draw+.042f*n);
            float pale=step(.49f,.18f,fabsf(x-a.channel-.072f)+.054f*n);
            float windrow=step(.72f,.19f,fabsf(x-a.grit+.47f)+.316f*draw+.066f*nn);
            base+=V(23,24,21)*cap*(white+.52f*pale);
            base-=V(11,13,14)*(late*windrow);
            float fleck=step(.1f,.46f,draw+.67f*fragments+.19f*n3);
            float ribbon=step(.18f,.045f,fabsf(u-.118f+.062f*draw+.05f*n+.023f*nn+margin*.53f));
            V flour=V(247,220,179)+V(12,16,14)*(draw+1.21f*cap)+V(7,8,11)*(fleck+apron);
            float wear=step(-.24f,.24f,draw+.41f*nn+.61f*fragments+.23f*n);
            float looseRock=step(.056f,.39f,n3+.37f*nn+.41f*draw+.76f*grain);
            base=mix(base,flour,sat(.82f*seam+.58f*ribbon+.34f*spill)*(.78f+.23f*wear));
            float scar=step(.137f,.01f,abs(x-a.channel+.13f*draw+.022f*grain));
            float rut=step(.327f,.09f,abs(x-a.flute+.12f*draw+.046f*grain));
            base-=V(18,14,12)*step(10.51f,11.31f,t)*(scar+.53f*rut)*(.51f+.71f*wear);
            float strip=step(a.grit+.03f,a.grit-.41f,x);
            float streak=step(.17f,.014f,abs(x-a.grit+.244f+.18f*draw+.096f*n+.06f*nn));
            base+=V(17,16,13)*(strip*looseRock-.68f*streak)*late;
            base+=V(14,12,9)*apron*step(a.grit+.036f,a.grit-.7f,x)*step(.14f,.71f,u);
            float washed=window(11.88f,12.51f,16.74f,17.91f,t);
            float bed=step(.51f,1.47f,u)*step(.31f,1.37f,v);
            float tail=step(-.31f,.14f,noise(x*.82f,s*.449f)+.61f*nn);
            base=mix(base,V(231,211,182),washed*bed*(.138f+.16f*tail));
            if(texture>.014f){
                float cuts=step(.19f,.431f,.51f*draw+.84f*n+.71f*fragments);
                float scattered=step(.29f,.43f,grain+.58f*nn+.17f*draw);
                float white=step(.16f,.33f,n3+.4f*grain+.27f*nn);
                float sand=step(.89f,.02f,u+.33f*nn);
                float grove=window(11.81f,12.34f,13.64f,13.91f,t);
                float rocks=roadStone(17.3f*x+.62f*s,19.17f*s-1.47f*x,97.f);
                float coarse=(.27f+.51f*cut+.81f*sand+.49f*grove)*texture;
                base+=V(1.f,.926f,.82f)*coarse*(rocks*(.83f+.57f*cuts)+.64f*grit);
                base+=V(31,28,23)*coarse*(white-.49f)*(1.f-.36f*churn);
                base-=V(68,61,54)*coarse*scattered*cuts;
            }
        }
        if(s>208.f&&s<241.f&&x>.76f){
            // Grit and gray quartz fragments are exposed where the runoff
            // has washed away the deep red fine material under the bank.
            float canopy=window(208.f,212.46f,235.43f,241.f,s)*step(.76f,1.17f,x);
            float cleft=step(.46f,.016f,v+.27f*n+.23f*nn+.087f*fragments);
            float ridge=step(.12f,.47f,n+.49f*nn+.46f*draw+.28f*grain);
            float lane=step(.88f,1.54f,x+.15f*draw+.21f*nn+.049f*fragments);
            float ribbon=step(.051f,.004f,abs(v-.62f+.071f*draw+.094f*n+.096f*nn));
            float warm=window(208.9f,211.99f,216.71f,220.43f,s);
            V gravel=mix(V(192,187,178),V(218,191,146),warm);
            float rock=texture*roadStone(x*13.38f+s*2.3f,s*9.72f-2.71f*x,94.f);
            float chip=texture*roadStone(x*6.57f+s*.91f,s*7.59f-1.5f*x,87.f);
            float eroded=23.f*draw+21.f*n+16.f*f+21.f*ridge-67.f*cleft;
            float scuff=grit+rock+chip+29.f*grain+18.f*nn+38.f*n3;
            gravel+=V(1,.97f,.93f)*(eroded+scuff*(.81f+.45f*ridge)-47.f*ribbon);
            base=mix(base,gravel,canopy*lane);
        }
        float upper=window(11.61f,12.19f,14.19f,14.72f,t);
        float scratch=step(.17f,.024f,abs(x-a.grit-.51f+.16f*draw+.061f*n));
        float tarmac=step(1.59f,.51f,u+.17f*draw);
        base+=V(32,29,24)*upper*tarmac;
        base-=V(28,24,22)*upper*scratch*(.68f+.41f*noise(s*.5f,11));
        color=base;
        gritAmount=roughness;
    }
};
