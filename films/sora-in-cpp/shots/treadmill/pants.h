#pragma once
#include "shirt.h"

// A single cut from the waistband round both thighs, with a closed gusset.
// The seat tucks under the actual moving split hem. Both legs then follow
// the same hips, knee axes, ankles and foot rolls as the shoe construction.
static void tailorPants(Garment& g,const Performance& p,const Waistband& hem){
    int seam[16];
    float weight=1-p.rise;
    V pivot=p.hip+V{-1+.82f*at(lumbar,p.time)[0],0,0};
    for(int row=0;row<5;++row){
        constexpr float drop[]={-15,-2,2.5f,9,23};
        constexpr float width[]={.79f,.913f,.947f,.975f,.995f};
        constexpr float place[]={-.06f,-.03f,-.017f,.006f,.044f};
        int path[16];
        for(int i=0;i<16;++i){
            float a=2*pi*i/16;float co=cosf(a),si=sinf(a);
            V v=hem[i],mid=pivot;mid.y=v.y;
            V x=mid+(v-mid)*width[row]-Y*drop[row];
            x.x-=smooth(1,4,row)*3.5f;
            x.y=mix(x.y,p.hip.y-28.f,smooth(2,4,row)*.51f);
            float side=si>0?1:-1;
            path[i]=g.stitch({x,{co,place[row],si},{co,si,side},row==0?-.36f:0});
        }
        if(row>0)for(int i=0;i<16;++i){
            int j=(i+1)&15;
            g.panel(seam[i],seam[j],path[j],path[i]);
        }
        for(int i=0;i<16;++i)seam[i]=path[i];
    }
    int gusset[9];gusset[0]=seam[8];gusset[8]=seam[0];
    for(int i=1;i<8;++i){
        float u=i/8.f;
        V x=mix(g.control[seam[8]].p,g.control[seam[0]].p,u);
        x.y-=(30+5*weight)*sinf(pi*u);
        x.x-=9*sinf(pi*u);
        x.z*=.44f;
        gusset[i]=g.stitch({x,{2*u-1,.145f,0},{2*u-1,-sinf(pi*u),0},-.18f});
    }
    // Cross sections of medial thigh, quadriceps, patella, calf and hem.
    struct Band {float t,depth,radius;};
    static constexpr Band widths[]={
        {.131f,55,40},{.19f,54,40},{.24f,52,38.5f},
        {.30f,49,37.5f},{.37f,46,35},{.43f,41,33},
        {.47f,38,30},{.495f,35,30},{.52f,33,29},
        {.56f,31.5f,28},{.60f,30,27.5f},{.65f,29.4f,27.5f},
        {.70f,27.8f,25.7f},{.74f,25.7f,24},{.779f,23.9f,22.2f},
        {.798f,22.9f,21.9f},{.811f,22.1f,21.5f},
        {.819f,21.2f,21},{.829f,21.6f,20.8f},{.833f,21.7f,20.5f},
        {.835f,19.6f,19.4f},{.826f,18.5f,18.5f}};
    for(float side:{1.f,-1.f}){
        const Foot& f=p.foot[p.foot[0].side==int(side)?0:1];
        V thigh=(f.knee-f.hip).unit(),tibia=(f.ankle-f.knee).unit();
        int arc[16];
        for(int i=0;i<16;i++)arc[i]=i<=8?seam[(int(side)*i+16)%16]:gusset[i-8];
        for(auto w:widths){
            float a=w.t-.5f,sqrtpart=sqrtf(a*a+.00215f);
            float bend=smooth(.355f,.616f,w.t);
            V d=mix(thigh,tibia,bend).unit();
            V o=f.knee+thigh*(FEMUR*(a-sqrtpart))+tibia*(TIBIA*(a+sqrtpart));
            // The elastic cuff covers a little more of the loaded sock
            // and rides upward on the recovering ankle.
            float settle=2.85f+.64f*f.compression-.71f*wave(f.phase*.5f+.17f);
            o=o+tibia*(settle*smooth(.68f,.818f,w.t));
            V normal=Z.cross(d).unit(),bin=d.cross(normal).unit()*side;
            int ring[16];
            for(int i=0;i<16;i++){
                float phi=2*pi*i/16,co=cosf(phi),si=sinf(phi);
                float patella=gauss((w.t-.479f)/.081f)*sat(co);
                float quad=gauss((w.t-.301f)/.107f)*sat(co)*smooth(-.36f,.7f,thigh.x);
                float back=gauss((w.t-.272f)/.14f)*sat(-co);
                float muscle=gauss((w.t-.667f)/.092f)*sat(-co);
                float carry=smooth(.21f,.63f,thigh.x);
                float up=gauss((w.t-.276f)/.165f);
                float pull=(9.1f-4.86f*carry)*quad+5.13f*patella+1.5f*back+2.f*muscle;
                // A filled-out front pleat rides the top of the kneecap.
                pull+=3.15f*sat(co)*gauss((w.t-.38f)/.13f)*sat(thigh.x);
                pull-=4.26f*carry*up*sat(co);
                pull-=1.9f*sat(-co)*gauss((w.t-.524f)/.041f);
                float r=w.depth+pull;
                float z=w.radius*(si>0?1.f:mix(.73f,1.f,smooth(.15f,.47f,w.t)));
                V pt=o+normal*(co*r)+bin*(si*z);
                // The thigh pulls obliquely under the pocket. Retain a
                // rounded seat where the upper legs part under extension.
                if(w.t<.29f){
                    V a=g.control[arc[i]].p;
                    float delta=(1-smooth(.10f,.29f,w.t));
                    pt.y=min(pt.y,a.y-6*delta);
                    pt.z=mix(pt.z,a.z,.40f*delta);
                    pt.x=mix(pt.x,a.x,.51f*delta);
                }
                // Ease the posterior thigh over the seat. The stretch
                // follows the line from the waistband to the popliteal
                // fold, so a long backward reach cannot pop through it.
                V origin=hem[8];
                float pullback=sat((origin.y-pt.y)/max(36.f,origin.y-f.knee.y));
                float outer=mix(origin.x+3,f.knee.x-31,smooth(0,1,pullback));
                outer-=3.7f*sinf(pi*pullback);
                float lift=smooth(.03f,.32f,-thigh.x);
                float limit=max(0.f,outer-pt.x);
                pt.x+=limit*smooth(.54f,.39f,w.t)*mix(.76f,1.f,lift);
                float brim=hem[0].x;
                float front=mix(brim-4,f.knee.x+42,pullback);
                front+=21.3f*sinf(pi*pullback);
                float excess=max(0.f,pt.x-front);
                pt.x-=excess*smooth(.47f,.20f,w.t)*.81f;
                float frontLean=sat((co-.19f)/.73f)*smooth(.57f,.24f,w.t);
                float kneeRise=smooth(.25f,.58f,thigh.x);
                float edge=mix(hem[0].x-2,f.knee.x+38,smooth(.022f,.427f,w.t));
                pt.x=mix(pt.x,edge,.39f*kneeRise*frontLean);
                float y=mix(hem[0].y-4,f.knee.y,smooth(.082f,.487f,w.t));
                pt.y=mix(pt.y,y,.63f*kneeRise*frontLean);
                // A shaped waistband on the front of the advancing leg
                // preserves the curve from the hip to the top of the thigh.
                // Its middle section lifts as the knee turns upward.
                float limitFront=smooth(.25f,.94f,co)*smooth(.48f,.38f,w.t);
                float t=sat((w.t-.041f)/.425f);
                float s0=hem[0].x-3.5f;
                float s1=f.knee.x+33;
                float delta=s1-s0;
                float liftQuad=smooth(.02f,.61f,thigh.x);
                float frontX=mix(s0,s1,t)+sin(pi*t)*(.105f*delta+3.55f*liftQuad)+2.4f;
                float frontY=mix(hem[0].y-27.f,f.knee.y+5.f,t);
                frontY+=5*sinf(pi*t)*liftQuad;
                float fit=limitFront*(.45f+.43f*liftQuad);
                pt.x=mix(pt.x,frontX-(1-co)*31,fit);
                pt.y=mix(pt.y,frontY,fit*.92f);
                float easing=carry*up*smooth(-.45f,.76f,co);
                pt.x-=6.8f*easing;
                pt.y-=4.7f*easing;
                ring[i]=g.stitch({pt,{co,w.t,side*si},{co,si,side},0});
            }
            for(int i=0;i<16;i++){
                int j=(i+1)%16;
                g.panel(arc[i],arc[j],ring[j],ring[i],side<0);
            }
            for(int i=0;i<16;i++)arc[i]=ring[i];
        }
    }
}

// Drive the pattern from the undraped shirt so the compression solver
// is independent of which shutter samples have just been evaluated. The
// final waistband is fitted separately to the moving hem of the cotton.
static void guideTwill(Garment& g,const Performance& p){
    Garment tee;
    tailorShirt(tee,p);
    Waistband hem;
    for(int i=0;i<16;i++)hem[i]=tee.control[16*(shirtBands-1)+i].p;
    tailorPants(g,p,hem);
}

static void pants(Scene& s,const Performance& p,const Waistband& hem){
    static PanelDynamics motion(PanelDynamics::TRACK_PANTS);
    const auto& drape=motion.sample(p.time,guideTwill);
    static Garment g;
    g.reset();
    tailorPants(g,p,hem);
    g.cut(s,TWILL,[&](Thread& pt,V n){
        float co=pt.warp.x,v=pt.warp.y,si=pt.panel.y;
        float side=pt.p.z>0?1.f:-1.f;
        const Foot& f=p.foot[p.foot[0].side==int(side)?0:1];
        V thigh=(f.knee-f.hip).unit(),tibia=(f.ankle-f.knee).unit();
        float bend=sat(1-thigh.dot(tibia)),near=sat(si);
        float swing=thigh.x;
        float phase=wave(f.phase*.5f-.02f);
        float strength=smooth(-.46f,.42f,swing);
        float rear=smooth(.31f,-.16f,swing);
        float load=smooth(.72f,.96f,f.phase)*smooth(1.82f,1.44f,f.phase);
        float rise=.76f*phase+.24f*wave(p.time*.054f);
        float lag=.33f*wave(f.phase+.22f)+.53f*phase;
        // Side-pocket piping. Oblique darts swing with the pelvic roll.
        float pocket=co-.26f+(.96f-.57f*rear)*v+.091f*lag+.026f*sinf(26*v+3*lag);
        float seat=near*gauss((v-.069f)/.134f);
        seat*=.39f+.61f*rear;
        float pull=seat*(.29f+.67f*rear+.18f*load);
        float cut=gauss(pocket/.049f)*pull;
        float welt=gauss((pocket+.082f)/.068f)*pull;
        float fold2=co-.006f+.25f*v-.16f*rise+.051f*sinf(19*v+.83f*lag);
        float valley=gauss(fold2/.043f)*seat;
        float ridge=gauss((fold2-.105f)/.073f)*seat;
        float backFold=v+.28f*co-.091f+.019f*rise;
        float gather=gauss(backFold/.014f)*seat*rear;
        // The pocket bags pull taut over the lifted thigh. Broken ridges
        // behind the bent knee flatten into a longer shin crease at stance.
        float cap=v-.346f-.084f*co+.012f*rise;
        float band=gauss(cap/.013f)*near*strength;
        float fold=gauss((cap+.021f)/.012f)*near*strength;
        float lock=gauss((v-.491f)/.09f)*smooth(.03f,.94f,bend);
        float fan=v+.043f*co+.019f*lag+.008f*sinf(6*co)-.52f;
        float crimp=gauss(fan/.017f)-.6f*gauss((fan-.027f)/.016f);
        crimp+=.63f*gauss((fan-.06f)/.013f)-.56f*gauss((fan+.05f)/.014f);
        float ankle=gauss((v-.805f)/.052f);
        float dart=v-.794f+.027f*co-.012f*lag;
        float tuck=gauss(dart/.008f)-.77f*gauss((dart-.015f)/.009f);
        float seam=gauss((co+.41f+.21f*v)/.043f)*near*smooth(.12f,.42f,v);
        float calf=gauss((v-.72f)/.17f);
        float tendon=gauss((co-.66f+.57f*(v-.64f)+.05f*rise)/.059f)*calf*near;
        float foldLine=gauss((v-.66f+.079f*co-.024f*rise)/.012f)*near*rear;
        float stretch=gauss((co-.43f+1.71f*(v-.6f)+.086f*rise)/.087f)*calf*near;
        float triple=gauss((v-.386f-.072f*co+.025f*phase)/.031f)*strength;
        V yarn={co*12.3f,v*41.1f,si*10.2f};
        float chalk=fiber(yarn*.48f),grain=fiber(yarn*1.39f);
        float sheen=fiber(yarn*3.7f);
        float pleat=-2.7f*cut+1.34f*welt-1.64f*valley+.86f*ridge-2.5f*gather;
        pleat-=2.8f*band-1.3f*fold+4.7f*lock*crimp+2.2f*ankle*tuck;
        pleat-=.69f*seam+.75f*tendon+.57f*stretch+1.52f*foldLine;
        pleat+=.84f*chalk+.47f*grain+.24f*sheen;
        pt.p=pt.p+n*(pleat*smooth(-.017f,.036f,v));
        // A length of the rear seam lies flat below the shirt.
        // Let the stretched twill pull away from it gradually, even
        // when the heel extends well behind the centre of the hips.
        float depth=hem[8].y-pt.p.y;
        float down=smooth(7,max(65.f,hem[8].y-f.knee.y),depth);
        float limit=mix(hem[8].x+1.f,f.knee.x-34.f,down);
        limit-=4.7f*sinf(pi*down);
        float excess=limit-pt.p.x;
        float ease=smooth(.48f,.32f,v)*smooth(2,11,depth);
        pt.p.x+=.47f*(excess+sqrtf(excess*excess+2))*ease;
        float dye=95.f-54*cut+14*welt-39*valley+11*ridge-36*gather;
        dye+=4.3f*triple-13*band+5.3f*fold-19*lock*crimp;
        dye-=5*seam+7*tendon+6*stretch+16*foldLine;
        dye+=8*chalk+5.3f*grain+5.8f*sheen;
        dye-=7*ankle+5*tuck;
        dye+=12*gauss((v-.829f)/.003f)-10*gauss((v-.819f)/.005f);
        dye*=.61f+.39f*smooth(-.026f,.013f,v);
        // Grazing kick and calf roll-off, strongest during extension.
        dye-=calf*(11+13*rear)*smooth(.3f,.92f,co);
        dye+=4.9f*near*gauss((v-.64f)/.12f);
        float scuff=gauss((v-.79f)/.047f);
        dye+=3.9f*scuff*near-4.72f*gauss((v-.32f)/.18f)*strength;
        float inner=smooth(.18f,-.67f,si)*smooth(.11f,.53f,v);
        dye-=15*inner;
        dye*=1-.12f*smooth(-.014f,.12f,v)*smooth(.62f,.39f,v)*smooth(15,-36,pt.p.z);
        dye+=6.5f*gauss((v-.05f)/.058f);
        float exposed=smooth(0,.045f,v)*smooth(.40f,.19f,v);
        float falloff=.5f+.5f*wave(p.time*.007f+.24f);
        float far=smooth(.31f,.82f,co)*smooth(.19f,.03f,v);
        dye-=exposed*((11+18*falloff)*far+2.8f*strength);
        dye-=6*calf*gauss((co+.55f)/.31f);
        dye+=4*gauss((v-.64f)/.14f)*smooth(13,-10,pt.p.z);
        dye-=29*sat(pt.drape)-8.f*sat(-pt.drape);
        return dye;
    },3,&drape);
}
