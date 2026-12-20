#pragma once
#include "wake.hpp"
#include "shear.hpp"

// The pressure deficit directly behind the squared door retains a fine
// fraction of the dust. The large particles are advanced by WheelWake.
// This fraction follows the two accelerating shear layers. Estimate its
// continuous density along a curve of constant release time.
struct Recirculation {
    struct Swirl {
        float x,y,invX,invY;
        float lean,load,fold;
        float density(float px,float py,float u,float v,float w)const{
            float h=(py-y)*invY;
            float r=(px-x)*invX-lean*h;
            float d=r*r+h*h;
            if(d>10.f)return 0;
            float swirl=1.f+fold*(v+.46f*w);
            r+=u*fold+.17f*h*(swirl-1.f);
            h+=(v-.46f*w)*fold-.14f*r*(swirl-1.f);
            float falloff=1.f-.12f*(r*r+h*h);
            falloff=max(0.f,falloff);
            return load*sq(sq(falloff))*sat((10.f-d)*.5f);
        }
    };
    Swirl a,b,wisp,riser;
    FineSheet jet;
    float limitX0,limitX1,limitY;
    float flux,transfer,backflow;
    Recirculation(Shot const& sh,float z):jet(sh,max(0.f,.60f-z)){
        float d=max(0.f,.60f-z);
        float t=sh.t;
        // Transport speed relative to the vehicle. Newly dislodged powder
        // accelerates before the wake mixes back into the ambient air.
        float velocity=road.velocity(t);
        float travel=d/(.235f*velocity+1.26f+.47f*d);
        float release=t-travel;
        float v=road.velocity(release);
        float bend=road.angle(sh.s+1)-road.angle(sh.s-1);
        float phase=release*4.13f;
        float gust=window(18.549f,19.021f,19.229f,19.797f,t-.123f*travel);
        float blow=window(16.57f,17.48f,18.57f,18.93f,t-.23f*travel);
        float trough=window(19.42f,19.71f,19.97f,20.32f,t);
        float churn=window(8.95f,9.36f,11.26f,11.83f,t);
        float stone=window(5.41f,5.9f,6.31f,6.7f,t);
        float plateau=window(7.27f,7.71f,8.34f,8.95f,t);
        float crest=window(11.24f,11.88f,14.88f,15.63f,t);
        float dip=window(16.98f,17.44f,18.52f,18.91f,t);
        float dusk=step(19.4f,19.95f,t);
        float crosswash=window(10.86f,11.64f,12.48f,13.77f,t)
                       +window(13.41f,14.16f,20.14f,20.98f,t);
        float eddy=sin(3.1f*phase+.57f*d);
        float loose=step(1.11f,2.61f,t);
        float root=step(.11f,1.05f,d);
        float sep=step(.31f,.08f,d);
        float curve=1.f-expf(-d*.63f);
        float lift=.036f+.645f*curve+.069f*d;
        float thicket=window(4.51f,4.91f,7.35f,7.81f,t);
        float close=window(11.7f,12.53f,15.18f,15.87f,t);
        float chalk=window(11.28f,11.84f,14.21f,14.79f,t-.14f*travel);
        float dryRun=window(12.39f,12.56f,12.72f,12.86f,t-.24f*travel);
        float leeGust=window(13.92f,14.61f,14.93f,15.21f,t);
        float sidePocket=window(11.29f,11.59f,12.04f,12.38f,t-.26f*travel);
        float split=window(15.54f,16.13f,18.22f,18.81f,t);
        float crossing=window(14.94f,15.33f,15.91f,16.53f,t-.12f*travel);
        float surge=window(10.03f,10.18f,10.76f,11.f,t-.08f*travel);
        float burst=window(14.07f,14.38f,14.97f,15.29f,t-.11f*travel);
        float inlet=step(5.f,1.f,t);
        float start=step(2.94f,1.14f,t);
        float rut=window(5.15f,5.64f,6.36f,7.27f,t);
        float marble=window(7.69f,7.98f,8.45f,9.16f,t);
        float low=step(7.81f,5.78f,t);
        // Across the two turns, loose powder is swept across the track
        // before it rises. Wind speeds in metres per second differ beneath
        // the chassis and in the open air.
        constexpr float leeWind[]={-.19f,-.33f,-.13f,-.11f,-.42f,-.21f,-.34f,-.41f,-.91f,-1.09f,
            -.78f,-.66f,-.74f,-1.47f,-1.36f,-1.21f,-.47f,-.48f,-.39f,-.07f,-.49f};
        float lee=sample(leeWind,t-.23f*travel);
        lee*=1.f-.59f*window(7.1f,7.87f,8.28f,9.13f,t)-.38f*close-.27f*split;
        float windTime=travel*root;
        float drift=(v*.037f-.46f)*travel-1.33f*bend*travel+windTime*lee;
        float core=window(.64f,1.45f,3.74f,5.37f,d);
        auto lane=[&](float side){
            // The independent wheel loads are sampled from successive
            // stretches of loose and hard-packed dirt.
            auto m=WheelWake::state(release);
            auto n=WheelWake::state(release-.064f);
            auto p=WheelWake::state(release+.076f);
            float supply=side<0?(m.massL*.57f+n.massL*.21f+p.massL*.22f)
                                 :(m.massR*.57f+n.massR*.21f+p.massR*.22f);
            float fuel=max(.074f,supply);
            // The chalk decomposes into particularly fine material in
            // the centre of the wash. Silt loading builds gradually in
            // the shallow tread grooves at the start of the drive.
            fuel=mix(fuel,1.36f+.21f*noise(phase*.49f,74.f),.61f*start);
            if(side<0)fuel*=1.f+.31f*rut+.32f*marble;
            if(side>0)fuel*=1.f+.13f*marble+.74f*churn;
            float liftGust=side<0?gust*.198f:blow*.092f;
            liftGust+=side<0?.079f*crossing+.063f*burst+.117f*surge:.036f*surge;
            float lateral=side<0?gust*.181f:blow*.108f;
            float omega=side*24.3f+phase;
            float cloud=noise(omega,42);
            float wave=noise(omega*.63f,57);
            float x=side*(.829f-.202f*curve)+drift+root*(lateral+.079f*wave)
                  +curve*(cloud*.146f+noise(omega*.56f,38)*.241f)+.026f*d*eddy*side;
            float h=lift+liftGust*core+root*(.208f*cloud+.112f*wave+.209f*noise(omega*.93f,7));
            h+=curve*((side<0?.079f:.021f)*inlet-.13f*thicket+.141f*split);
            if(side>0)h+=root*(.081f*close+.01f*churn+.110f*split+.035f*blow);
            float sand=window(10.57f,11.37f,13.57f,14.12f,t);
            if(side>0)x+=root*(.051f*close+.069f*sand);
            h+=root*(.068f*start+.046f*rut);
            if(side<0)h-=.067f*root*close;
            h+=root*(.081f*churn+.138f*start+.038f*stone+.102f*plateau);
            if(side<0)h+=root*(.016f*marble+.041f*close+.072f*thicket-.091f*sand+.057f*gust);
            else h-=root*(.076f*split+.08f*dusk);
            x+=root*(side*.049f*start+.077f*marble);
            h*=.91f+.092f*loose+(side<0?.061f:.019f);
            if(side<0)x+=.155f*curve*crosswash+.026f*curve*close+.113f*curve*split;
            if(side<0)x+=root*(.129f*crossing+.049f*burst+.073f*surge);
            if(side>0)x+=curve*(.056f*burst-.079f*crossing+.057f*surge);
            if(side<0)x+=.094f*curve*inlet;
            else x+=.019f*d*crosswash-.059f*inlet*curve;
            if(side<0)x+=root*(.049f*start+.044f*crest-.082f*stone);
            else x+=root*(.082f*plateau+.049f*crest-.116f*split-.067f*start);
            // The veiled side follows the mud flap. Its upper edge stays
            // narrow where the road hardens, then spreads in the crosswind.
            if(side>0){
                float windline=.789f+.043f*wave+.059f*cloud;
                x=mix(x,windline,root*(.22f*stone+.36f*plateau+.613f*crest));
            }
            float r=.095f+.057f*d+.007f*inlet;
            float sx=r*(.93f+.39f*cloud+.26f*wave)-sep*.025f;
            float sy=r*(.91f+.28f*noise(omega+.19f,18))+.03f;
            sx*=1.f-.197f*core*crosswash+.018f*split-.109f*thicket-.14f*inlet;
            if(side<0)sx*=1.f-.269f*close+.059f*start;
            if(side>0)sx*=1.f-.24f*close+.041f*start;
            sx*=1.f-.137f*marble;
            if(side>0)sx*=1.f+.12f*split-.149f*plateau-.141f*crest-.123f*stone+.027f*blow;
            sx*=1.f+.094f*burst+.086f*crossing-.053f*surge;
            sy*=1.f+.16f*burst+.095f*surge;
            sx*=1.f+.105f*start-.19f*churn;
            if(side<0)sx*=1.f+.14f*stone+.071f*plateau;
            sx*=1.f-.26f*step(2.51f,4.36f,d);
            sy*=1.f+.117f*inlet+.143f*split+.013f*close;
            sy*=.87f+.29f*core*crosswash;
            if(side<0){
                // A low vortex leaving the inner mud flap breaks up in
                // the coarse rut. Larger fragments settle first.
                float belly=window(.31f,.83f,1.89f,3.66f,d);
                float down=step(11.39f,12.97f,t);
                h-=(.119f+.056f*down)*chalk*belly;
                h-=churn*belly*(.108f+.047f*curve);
                x-=sidePocket*.235f*step(1.72f,3.47f,d);
                x+=churn*(.23f*root+.09f*curve);
                sx*=1.f-.31f*churn+.10f*chalk*step(1.5f,2.9f,d);
                sy*=1.f-.22f*chalk*belly-.31f*churn;
            }else{
                float ring=jet.curtain*window(.15f,.59f,3.38f,4.71f,d);
                x=mix(x,jet.lip-(.052f+.057f*d),ring);
                h=mix(h,jet.y-.081f+.138f*wave+.147f*cloud,ring);
                sx*=1.f+.34f*ring*curve-.27f*churn;
                sy*=1.f-.31f*ring-.17f*churn;
                h-=.139f*churn*root;
                x-=.151f*churn*curve;
            }
            float summit=window(15.18f,15.61f,17.21f,17.72f,t);
            float rolling=window(11.41f,11.91f,14.48f,14.96f,t);
            float wall=window(14.22f,14.66f,15.28f,15.73f,t);
            float leeWave=step(.61f,1.51f,d);
            float fold=step(1.17f,2.56f,d);
            if(side<0){
                x+=.064f*rolling*root+.123f*leeWave*wall+.045f*fold*summit;
                h-=root*(.113f*summit+.139f*wall);
                sx*=1.f+.19f*rolling*leeWave-.19f*summit;
                sy*=1.f+.15f*rolling-.18f*summit-.19f*wall;
            }else{
                x+=summit*root*(.122f+.083f*fold);
                h-=root*(.117f*summit+.092f*wall);
                h+=rolling*fold*.073f*wave;
                sx*=1.f-.19f*summit+.13f*rolling;
                sy*=1.f-.21f*summit-.16f*wall;
            }
            float width=1.f/max(sx,.047f),height=1.f/max(sy,.049f);
            float strength=(.69f+.31f*root)*(.22f+.78f*curve)*step(.26f,1.11f,d);
            strength*=1.f-.92f*step(2.91f,5.7f,d);
            strength*=1.f+.19f*churn+.17f*stone+.21f*start;
            if(side<0)strength*=1.f-.21f*gust-.38f*trough;
            float depth=strength*3.67f*powf(fuel,.81f)/(.54f+.34f*d);
            depth*=1.f-.34f*thicket+.21f*split+.04f*close+.11f*inlet;
            if(side>0)depth*=1.f+.21f*crosswash+.167f*low-.29f*plateau+.17f*crest+.23f*split-.28f*churn;
            if(side<0)depth*=1.f-.31f*churn-.28f*close-.12f*sand;
            depth*=1.f+.14f*start+.13f*close+.22f*crossing+.27f*burst;
            if(side<0)depth*=1.f-.18f*gust+.21f*surge;
            if(side>0)depth*=1.f+.13f*split-.11f*blow;
            if(side<0)depth*=1.f-.86f*dryRun-.29f*churn;
            else depth*=1.f-.32f*dryRun+.471f*jet.curtain-.11f*churn;
            if(side<0)depth*=1.f+1.19f*rolling*(.39f+.61f*leeWave)+.28f*wall-.16f*summit;
            else depth*=1.f-.29f*wall+.18f*summit+.19f*rolling;
            float incline=.19f*side+.29f*noise(omega*.71f,13)+.23f*gust;
            return Swirl{x,h,width,height,incline*.84f,depth,.36f+.64f*loose+.33f*close};
        };
        a=lane(-1.f);b=lane(1.f);
        // A fan of older fines is entrained in the cross-flow on the
        // passenger side. It catches skylight even beside the shaded cut.
        float outside=noise(phase*.86f,47);
        float wind=(.307f+.79f*blow+.39f*gust+.58f*trough)*crosswash;
        float width=.097f+.11f*d*(1.f+.59f*outside+.53f*dusk+.31f*gust);
        float sideways=b.x+wind*(.142f+.27f*d)+.173f*dusk;
        float high=b.y+root*(.038f+.49f*outside+.031f*d*wind+.087f*dusk+.053f*dip);
        float fog=(.015f+.109f*wind+.49f*blow+.45f*gust+.368f*trough+.091f*dusk+.048f*marble+.035f*close+.026f*churn+.172f*crossing+.119f*burst+.093f*window(11.31f,11.84f,12.63f,13.21f,t))*step(.53f,1.96f,d)*step(5.49f,2.21f,d);
        float calm=window(12.11f,12.48f,14.28f,14.68f,t-.16f*travel);
        float nearFan=jet.curtain*(1.f-.71f*sidePocket);
        fog*=1.f-.63f*calm+.82f*sidePocket-.24f*churn;
        high-=nearFan*.072f*root;
        sideways+=sidePocket*root*(.18f+.12f*d)+.24f*leeGust;
        float spill=window(11.38f,11.95f,12.67f,13.31f,t);
        float exit=window(15.08f,15.49f,17.33f,17.84f,t);
        float fan=window(13.51f,14.43f,15.09f,15.37f,t);
        float puff=step(1.04f,2.51f,d);
        high-=.141f*exit*root;
        sideways+=puff*(.19f*spill+.137f*fan+.077f*exit);
        fog+=window(.61f,1.94f,3.33f,4.27f,d)*(.28f*spill+.19f*exit+.26f*fan+.088f*calm);
        wisp={sideways,high,1.f/(width*1.26f),1.f/width,.42f+.54f*outside,fog*(.61f+.25f*outside),1.09f};
        // A light fraction is drawn up the steep pressure gradient behind
        // the spare. It separates from the left tire vortex as it rises.
        float late=window(18.43f,18.88f,19.42f,20.13f,t-.16f*travel);
        float phaseLift=window(18.44f,19.051f,19.16f,19.97f,t-.147f*travel);
        float tower=.162f+.842f*curve+.061f*d+(.582f*gust+.115f*phaseLift+.119f*dusk)*core;
        tower+=.038f*noise(release*3.36f,67)+.021f*eddy-.069f*step(2.67f,4.1f,d);
        float vane=-.713f+root*(.19f+.318f*phaseLift+.143f*dusk)+.082f*outside+.042f*d*noise(phase*.31f,639);
        float flowWidth=.066f+.034f*d+.041f*late+.056f*dusk;
        float charge=((.124f+.572f*phaseLift)*late+.141f*dusk)*window(.64f,1.31f,3.16f,4.59f,d);
        // The upper edge of the wake rolls under the rear door momentarily
        // where the gravel switches to clay on the far side of the bridge.
        float gustL=window(15.043f,15.478f,15.738f,16.121f,t-.087f*travel);
        float plume=window(.69f,1.16f,2.73f,3.98f,d);
        float reach=.311f+.69f*curve+.081f*d+.17f*core+.063f*eddy;
        vane=mix(vane,-.771f+.517f*curve+.069f*outside+.076f*gustL,crossing);
        tower=mix(tower,reach,crossing);
        flowWidth+=.038f*crossing;
        float flash=window(15.21f,15.38f,15.69f,15.94f,t-.069f*travel);
        charge+=.75f*flash*plume;
        vane-=.102f*crossing;
        flowWidth*=1.f-.096f*crossing;
        charge*=1.f-.074f*late;
        riser={vane,tower,1.f/flowWidth,1.f/(.121f+.033f*d),.137f+.149f*outside+.29f*gustL,charge,.643f};
        limitX0=min(a.x-2.85f/a.invX,b.x-2.85f/b.invX);
        limitX1=max(b.x+2.85f/b.invX,wisp.x+2.96f/wisp.invX);
        limitY=max(a.y+2.89f/a.invY,wisp.y+2.76f/wisp.invY);
        if(jet.charge>.0001f){
            limitX1=max(limitX1,jet.x+3.24f/jet.sx);
            limitY=max(limitY,jet.y+3.24f/jet.sy);
        }
        if(riser.load>.0001f){
            limitX0=min(limitX0,riser.x-3.13f/riser.invX);
            limitX1=max(limitX1,riser.x+3.13f/riser.invX);
            limitY=max(limitY,riser.y+3.13f/riser.invY);
        }
        flux=step(.02f,.29f,d)*step(6.47f,4.72f,d);
        transfer=1.f-.42f*gust-.29f*inlet+.49f*close+.23f*split;
        backflow=.108f+.224f*thicket+.089f*close+.084f*blow+.086f*gust+.033f*start-.042f*churn;
        backflow*=1.f-.48f*chalk-.34f*churn+.13f*leeGust;
        backflow*=1.f-.47f*exit-.19f*fan;
    }
    // The air coming around the rear bumper pulls a rib of clean air
    // between the pressure vortices, keeping them separated to about 3 m.
    float escape(float px,float py,float pz,float cap)const{
        float center=.5f*(a.x+b.x);
        float gap=.5f*(b.x-a.x);
        float side=px<center?-1.f:1.f;
        float altitude=side<0?a.y:b.y;
        float edge=fabsf(px-center);
        float separation=step(.17f,.76f,pz+4.6f);
        float tunnel=step(.63f,.17f,edge/max(.31f,gap)+.15f*cap);
        float clear=1.f-.93f*tunnel*separation;
        float tail=step(4.67f,2.84f,-pz);
        float height=step(altitude+.96f,altitude+.12f,py);
        float shed=step(gap+1.19f,gap+.51f,edge+.13f*cap);
        float alpha=clear*tail*(.21f+.79f*height)*(.17f+.83f*shed);
        return backflow*alpha*(1.f-.23f*step(.87f,2.68f,edge));
    }
    float density(V p,float u,float v,float w)const{
        float live=a.density(p.x,p.y,u,v,w);
        float east=b.density(p.x,p.y,u,v,w);
        if(jet.curtain>.001f){
            float edge=step(.019f,-.097f,p.x-jet.lip+.032f*w+.063f*u);
            east*=mix(1.f,.041f+.959f*edge,jet.curtain);
        }
        float coherent=live+east;
        float veil=wisp.density(p.x,p.y,u,v,w);
        float high=riser.load>.0001f?riser.density(p.x,p.y,u,v,w):.0f;
        coherent*=1.f-.45f*step(.74f,1.29f,p.y)*step(.46f,-1.84f,p.z);
        float curls=1.77f*w+1.13f*u+.91f*v;
        float decay=step(.32f,1.74f,-p.z);
        return flux*(coherent*max(.016f,1.f+transfer*curls)
             +veil*max(0.f,1.f+decay*(2.59f*w+1.21f*u+1.7f*v))
             +high*max(.17f,1.f+.91f*w+.37f*v));
    }
};
