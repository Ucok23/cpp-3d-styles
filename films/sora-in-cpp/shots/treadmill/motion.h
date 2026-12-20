#pragma once
#include "arms.h"
#include "strides.h"
#include "pelvis.h"

// The timing varies by step. Compression height, apex and spine lean are
// independent of the non-periodic shoulder and ankle motions.
struct Kick { float t,low,high,lean; };
constexpr Kick kicks[]={
    {-11,693,722,35},
    {-0.75f,693,723,35},
    {9.44f,697,724,42},
    {19.79f,694,715,37},
    {29.96f,690,709,40},
    {41.34f,684,703,35},
    {52.28f,675,695,30},
    {64.27f,672,695,29},
    {77.35f,667,691,33},
    {89.77f,662,687,37},
    {103,660,689,37},
    {115.09f,659,687,39},
    {127.48f,657,684,37},
    {140.2f,658,686,36},
    {152.32f,664,688,32},
    {164.86f,660,685,35},
    {176.8f,659,686,41},
    {189.34f,667,687,35},
    {200.68f,662,686,38},
    {212.73f,661,686,35},
    {224.79f,666,686,34},
    {236.29f,662,690,25},
    {248.41f,668,687,30},
    {259.7f,659,683,37},
    {271.77f,654,683,36},
    {284.52f,653,678,38},
    {297.45f,649,679,38},
    {310.09f,651,676,32},
    {323.05f,653,676,32},
    {334.6f,649,667,24},
    {346.17f,648,673,25},
    {358.09f,648,669,39},
    {370.21f,643,664,30},
    {382.07f,647,664,27},
    {392.99f,639,664,33},
    {404.57f,642,663,38},
    {417.52f,637,663,24},
    {428.95f,645,667,24},
    {442.21f,641,671,29},
    {455.44f,639,673,26},
    {469.11f,646,667,37},
    {480.74f,643,669,39},
    {493.17f,646,673,41},
    {505.44f,654,668,35},
    {517.59f,643,668,18},
    {529.9f,644,663,33},
    {541.54f,641,674,39},
    {552.27f,653,671,35},
    {563.56f,643,663,33},
    {576.23f,642,665,27},
    {589.32f,640,663,25},
    {601.9f,656,671,30},
    {614.3f,647,668,28},
};

// Compression and flight are timed separately from the leg passes.
// Each pair describes the frame and height of an actual low point and
// apex. The shoulder rocks through both, with zero vertical velocity at
// either end. Most of the acceleration comes from the loaded leg.
struct WeightPoint { float time,level; };
static constexpr WeightPoint supportMotion[]={
    {-10.33f,693.03f},{-5.35f,722.10f},{-0.88f,693.45f},{4.59f,724.14f},
    {10.21f,698.08f},{15.16f,725.06f},{20.49f,694.77f},{25.26f,716.57f},
    {31.15f,689.53f},{37.16f,710.46f},{42.29f,684.68f},{47.32f,704.97f},
    {52.79f,676.60f},{58.94f,695.62f},{65.03f,671.77f},{71.80f,695.67f},
    {77.93f,667.21f},{83.69f,689.71f},{90.74f,661.19f},{97.46f,687.51f},
    {103.53f,661.04f},{109.49f,689.40f},{115.81f,660.84f},{122.17f,688.06f},
    {128.48f,658.56f},{134.25f,685.19f},{140.71f,658.68f},{146.93f,686.78f},
    {153.05f,664.25f},{159.17f,688.42f},{165.16f,659.03f},{171.30f,686.12f},
    {177.11f,658.16f},{183.46f,685.65f},{188.50f,664.94f},{195.44f,687.51f},
    {201.12f,662.78f},{207.36f,687.58f},{213.31f,662.57f},{219.11f,687.77f},
    {225.04f,666.39f},{231.38f,686.82f},{237.36f,662.82f},{243.19f,690.00f},
    {248.81f,667.70f},{254.54f,687.92f},{260.16f,660.19f},{266.26f,684.55f},
    {272.54f,655.45f},{278.77f,682.74f},{285.38f,653.13f},{291.88f,677.73f},
    {298.08f,648.66f},{305.11f,679.33f},{311.50f,651.64f},{317.76f,677.02f},
    {323.67f,653.59f},{329.53f,676.80f},{336.10f,647.30f},{342.01f,668.61f},
    {347.24f,648.30f},{352.77f,673.88f},{359.21f,647.70f},{365.26f,668.42f},
    {371.27f,643.22f},{376.86f,663.95f},{382.06f,645.40f},{387.77f,664.31f},
    {394.14f,638.61f},{400.52f,664.66f},{405.80f,641.70f},{412.11f,664.40f},
    {417.62f,637.36f},{423.23f,664.78f},{429.42f,644.06f},{435.94f,667.54f},
    {442.92f,640.90f},{449.92f,671.78f},{456.13f,639.34f},{462.98f,674.01f},
    {469.43f,646.28f},{475.52f,668.40f},{481.75f,643.28f},{488.14f,669.59f},
    {493.88f,646.88f},{500.14f,673.57f},{506.99f,653.23f},{512.47f,667.61f},
    {518.40f,643.23f},{524.14f,669.06f},{529.98f,643.58f},{536.06f,663.87f},
    {542.12f,640.67f},{547.79f,675.22f},{553.21f,653.29f},{558.57f,672.28f},
    {564.52f,642.96f},{570.45f,663.20f},{576.75f,642.01f},{583.91f,665.92f},
    {590.83f,639.66f},{597.18f,659.64f},{602.91f,655.19f},{609.00f,670.82f},
    {615.16f,646.96f},{621.26f,667.99f},
};

constexpr float FEMUR=138, TIBIA=155;
inline V solveKnee(V hip,V shoe,V pole,float femur,float tibia);
// Width, top of the foam and mesh height across the shoe last.
static constexpr Key<3> runningLast[]={
    {-40,{.4f,-14,-12}},{-39,{9,-14,-6}},{-36,{16,-14,3}},
    {-30,{19.2f,-14,6.2f}},{-23,{20,-14,6.8f}},{-15,{21,-15,3}},
    {-4,{21.5f,-16.8f,-.4f}},{6,{21.3f,-17,3.5f}},
    {14,{20,-18.2f,9.2f}},{23,{20,-18.3f,6.2f}},{33,{21,-20.2f,1.7f}},
    {44,{22.5f,-21,-4}},{55,{23,-21.5f,-6.8f}},
    {66,{22,-21.5f,-9.6f}},{75,{18,-21,-12.5f}},
    {82,{10.6f,-20,-14.3f}},{84,{2,-19.7f,-16.1f}},{84.4f,{.6f,-19.4f,-18}}};

struct Foot {
    V ankle,hip,knee;
    float toeDown,phase,lift,flex;
    int side;
    float yaw,bank,deck,compression;
    Basis shoe()const{
        auto b=Basis{ankle}.sub({},yaw,-toeDown);
        float co=cosf(bank),si=sinf(bank);
        return {ankle,b.u,b.v*co+b.w*si,b.w*co-b.v*si};
    }
    V press(V q,float z)const{
        // The bottom of the compliant sole flattens on contact. The
        // displaced foam expands slightly along its free side wall.
        float d=max(0.f,q.y-deck);
        float load=smooth(12,0,d)*compression;
        q.y=max(q.y,deck);
        q.z+=.018f*load*z;
        return q;
    }
};
struct Performance {
    ShoulderRig shoulders;
    V axis,hip;
    float time,height,scale,arm,step,lean,rise,upperTwist,lowerTwist,nod;
    int stride;
    Foot foot[2];

    V P(V actor)const{return axis+actor*scale;}
    // The metatarsal break bends as the heel lifts. Only the soft front
    // of the last deflects. Measure the actual supporting point on its
    // outsole for both the ankle ik and tread contact.
    static float sole(float x){
        return -33.f+8.4f*smooth(55.f,84.f,x)+3.6f*smooth(-26.f,-40.f,x)
                +1.54f*gauss((x-12)/18);
    }
    static float forefoot(float x,float flex){
        float h=clamp(x-38,0.f,16.f);
        return (h*h/32+max(0.f,x-54))*flex;
    }
    static V tread(float u,float v,int i){
        float x=-36+8.36f*i+5.9f*v+1.41f*sinf(u*pi);
        float y=sole(x)+.51f-1.05f*sinf(v*pi);
        float z=(2*u-1)*at(runningLast,x)[0]*.919f;
        return{x,y,z};
    }
    static float support(float angle,float flex=0,float bank=0){
        // Use the same staggered tread and rocker geometry as the mesh.
        // On a pitched shoe the last toe pad can become the only support.
        float h=0,si=sinf(angle),co=cosf(angle);
        float lateral=co*sinf(bank),up=co*cosf(bank);
        auto reach=[&](V p){
            h=max(h,p.x*si-up*(p.y+forefoot(p.x,flex))+lateral*p.z);
        };
        for(int j=0;j<=76;j++){
            float x=-40+124.4f*(j/76.f);
            reach({x,sole(x),0});
        }
        for(int i=0;i<14;i++)for(int u=0;u<=10;u++)for(int v=0;v<=4;v++)
            reach(tread(u*.1f,v*.25f,i));
        return h;
    }

    Performance(float frame,const Camera& cam):shoulders(frame),time(frame) {
        stride=1;
        while(frame>=kicks[stride+1].t)++stride;
        const auto &a=kicks[stride-1],&b=kicks[stride],&c=kicks[stride+1];
        const float q=step=(frame-b.t)/(c.t-b.t);
        int arc=0;
        while(frame>=supportMotion[arc+1].time)++arc;
        auto lower=supportMotion[arc],upper=supportMotion[arc+1];
        float phase=(frame-lower.time)/(upper.time-lower.time);
        float release=.5f-.5f*cosf(pi*phase);
        height=mix(lower.level,upper.level,release);
        rise=arc%2?1-release:release;
        float resting=mix((b.low+b.high)*.5f,(c.low+c.high)*.5f,smooth(.16f,1.07f,q));
        scale=resting/(664*cam.magnification(0));
        float headX=cam.ref+at(drift,frame)[0];
        axis=cam.unproject(headX,cam.y-height,0);
        lean=mix(a.lean,b.lean,smooth(-.44f,.56f,q));
        lean=mix(lean,c.lean,smooth(.56f,1.56f,q));
        arm=shoulders.reach;
        upperTwist=shoulders.turn;
        lowerTwist=rad(-11.5f*arm);
        nod=rad(.55f*wave(frame*.025f)+1.9f*wave(q-.26f)+1.7f);
        hip={-lean-1.f,-(319.f+6.f*(1-rise)),0};
        // At the repeated leads the shoe coming through the overlap
        // passes in front again. Transfer the two sagittal movements
        // between the physical legs at the instant of closest approach.
        // Each leg stays in its own lateral lane and retains a fixed
        // shin and thigh. These beats follow the unusual original motion.
        // At the anomalous overlaps the foot orientation changes more
        // slowly than the contact point. Give the ankle and the pelvis
        // separate easing windows and roll the sole into the transfer.
        struct Pass { float centre,lane,roll; };
        static constexpr Pass repeated[]={
            {43.51f,.79f,.84f},{179.61f,.92f,.59f},
            {301.44f,.83f,1.31f},{337.50f,.78f,1.16f},
            {459.50f,1.03f,1.21f},{508.52f,.79f,1.17f},
            {554.52f,.85f,.84f}};
        float handed=0,roll=0,crossover=0,exchange=0,split=0;
        for(auto a:repeated){
            float t=frame-a.centre;
            crossover+=gauss(t/1.43f);
            if(a.centre<300){
                exchange+=gauss((t-.45f)/.95f);
                split+=gauss((t-.45f)/.79f)*smooth(-.85f,.36f,t);
            }
            handed=mix(handed,1-handed,smooth(-a.lane,a.lane,t));
            roll=mix(roll,1-roll,smooth(-a.roll,a.roll,t));
        }
        // The short unloading interval is not the same on both sides.
        // At the long steps the last pad at the toe peels off the belt
        // a few millimetres before the other heel takes the load.
        // The first and third exchanges stay low, almost a shuffle.
        struct Float {float high,span,release,swing;};
        static constexpr Float releaseTiming[]={
            {5.7f,1.1f,0,.2f},{15.3f,1.4f,2.43f,-.53f},
            {25.1f,1.2f,.4f,1.36f},{36.2f,1.4f,.73f,-.45f},
            {47.4f,1.54f,2.53f,3.8f},{58.3f,1.21f,.6f,.19f},
            {70.9f,1.39f,1.25f,4.6f},{84.1f,1.17f,.84f,-.45f},
            {96.6f,1.56f,2.2f,4.9f},{109,1.42f,1.07f,1.38f},
            {121.4f,1.62f,1.84f,4.83f},{134,1.29f,.82f,-2.82f},
            {146.7f,1.53f,1.11f,4.4f},{159.3f,1.51f,1.61f,-1.12f},
            {171.5f,1.43f,1.92f,4.23f},{183.2f,1.3f,1.02f,.27f},
            {195.2f,1.6f,2.67f,4.36f},{207.5f,1.48f,2.74f,-.5f},
            {218.8f,1.67f,1.76f,2.67f},{230.8f,1.6f,2.21f,1.94f},
            {242.1f,1.61f,2.35f,3.32f},{254.3f,1.6f,2.72f,4.3f},
            {266.1f,1.51f,2.48f,3.38f},{278.4f,1.34f,.83f,.98f},
            {290.7f,1.52f,2.71f,2.89f}};
        float push=0,advance=0;
        for(auto e:releaseTiming){
            float arc=sq(sat(1-sq((frame-e.high)/e.span)));
            push+=e.release*arc;
            advance+=e.swing*arc;
        }
        auto right=at(rightShoe,frame),left=at(leftShoe,frame);
        for(int index=0;index<2;++index){
            Foot& f=foot[index];
            f.side=index?-1:1;
            float change=index?1-handed:handed;
            float r=q+(stride%2),l=q+1-(stride%2);
            f.phase=mix(r,l,change);
            f.toeDown=rad(mix(right[1],left[1],index?1-roll:roll));
            auto clearance=[](float phase,float amount){
                return max(0.f,amount)*max(smooth(.85f,.75f,phase),smooth(1.68f,1.77f,phase));
            };
            f.lift=mix(clearance(r,right[2]),clearance(l,left[2]),change);
            float grounded=smooth(.5f,.05f,fabsf(.5f-change));
            f.lift*=1-.76f*grounded;
            // With the medial edges alongside one another the load
            // shifts to the flat sole while the other heel clears it.
            float passing=split*(1-index);
            float supportFoot=crossover*smooth(rad(26),rad(8),f.toeDown);
            f.lift+=6.8f*passing*smooth(.1f,1.f,f.lift);
            f.lift*=1-smooth(.08f,.42f,supportFoot);
            f.toeDown-=rad(5.4f)*split*index;
            f.toeDown+=rad(1.3f)*passing;
            f.lift=max(0.f,f.lift+mix(advance,push,smooth(.81f,1.18f,f.phase)));
            f.flex=.155f*smooth(rad(11),rad(53),f.toeDown)*smooth(14,2,f.lift);
            f.flex+=.038f*smooth(rad(31),rad(67),f.toeDown);
            // As the forefoot bends, the upper turns more slowly than
            // the sole. Preserve the angle of the heel counter on release.
            f.toeDown+=f.flex*.112f-rad(2.41f)*smooth(rad(6),rad(38),f.toeDown);
            // The outer heel lands first. The ankle rolls inward with
            // the midfoot load and recovers as the trailing foot leaves.
            float sway=wave(frame*.089f+.25f*f.side);
            float sweep=wave(f.phase*.5f+.19f);
            f.yaw=-f.side*rad(3.6f+2.17f*sweep+1.35f*sway);
            float strike=gauss((f.phase-.773f)/.19f);
            float over=gauss((f.phase-1.28f)/.27f);
            float recovery=.5f+.5f*wave(f.phase*.5f+.13f);
            f.bank=f.side*rad(4.56f*strike-2.72f*over+.76f*sway+1.35f*recovery-.67f);
            f.deck=(10-axis.y)/scale;
            float pressure=smooth(.85f,.016f,f.lift);
            f.compression=pressure*(.57f+.96f*(1-rise)+.36f*strike+.18f*over);
            float y=f.deck+support(f.toeDown,f.flex,f.bank)+f.lift-f.compression;
            float z=mix(27.f+3.7f*wave(r*.5f+.2f),-27.f-3.7f*wave(l*.5f+.2f),change);
            float ball=mix(right[0],left[0],change);
            float planted=exchange*index;
            ball+=15.5f*planted+2.6f*passing;
            ball+=2.78f+1.08f*f.side;
            f.ankle={ball,y,z};
        }
        float alongside=smooth(151,88,fabsf(foot[0].ankle.x-foot[1].ankle.x));
        float offset=24.6f+11*smooth(43,9,frame);
        for(auto& f:foot){
            // Bring the heels toward the centre line as the stride
            // opens up, retaining enough room for the two wide lasts
            // when they pass side by side.
            float width=19.7f+7.3f*alongside+1.62f*wave(.5f*f.phase+.2f);
            float z=offset+f.side*width;
            f.ankle.x-=cam.az*(z-f.ankle.z)/cam.sx;
            f.ankle.z=z;
        }
        // Pelvis rolls toward the supporting side and swivels opposite the
        // chest. Both knees use fixed lengths and an anterior bend pole.
        float separation=tanhf((foot[1].ankle.x-foot[0].ankle.x)/172.f);
        auto balance=at(pelvisMotion,frame);
        balance[2]*=1-2*roll;
        balance[3]*=1-2*roll;
        float reach[2];
        // Let the supporting leg compress before it reaches full
        // extension. The knee must never lock and then jump as the
        // load changes feet, particularly on a repeated lead.
        float cushion=1.43f+8.63f*crossover;
        auto soften=[&](float a,float b){return .5f*(a+b+sqrtf(sq(a-b)+sq(cushion)));};
        for(int i=0;i<2;++i){
            auto& f=foot[i];
            float forward=(i?1:-1)*separation;
            float twist=rad(32)*forward*f.side+rad(balance[3]);
            f.hip=hip+V{-17-1.8f*wave(q-.28f)+balance[0],4.5f-15*forward-balance[1]+balance[2]*f.side,7.8f}
                     +Z.yaw(twist)*(31.f*f.side);
            V d=f.hip-f.ankle;
            float maxRise=sqrtf(max(1.f,sq(FEMUR+TIBIA-.25f-.24f*crossover)-sq(d.x)-sq(d.z)));
            reach[i]=d.y-maxRise;
        }
        float sink=soften(0,soften(reach[0],reach[1]));
        // The waistband rides only part of the pelvic roll.
        hip.x+=.5f*balance[0];hip.y-=.47f*balance[1];
        for(auto& f:foot){
            f.hip.y-=sink;
            f.knee=solveKnee(f.hip,f.ankle,{1,0,.02f*f.side},FEMUR,TIBIA);
        }
    }
};
inline V solveKnee(V hip,V shoe,V pole,float femur,float tibia){
    V span=shoe-hip;
    float d=span.len();
    V axis=span/d;
    V bend=(pole-axis*pole.dot(axis)).unit();
    float x=(sq(femur)-sq(tibia)+d*d)/(2*d);
    return hip+axis*x+bend*sqrtf(max(0.f,sq(femur)-sq(x)));
}
