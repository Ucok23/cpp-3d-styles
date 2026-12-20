#pragma once
#include "motion.h"

// The thumb side of the wrist is initially in the plane of the elbow.
// Forearm pronation rotates the radius across the ulna. The wrist changes
// direction a fraction later than the elbow, softening the snap at each
// reversal. The two hands have separate grips and different excursions.
struct Grasp {
    Basis palm;
    V lateral,radial;
    float side,swing,lag,curl,opening,pressure,time;
    Grasp(const Performance& p,int index) {
        const Arm& a=p.shoulders.arms[index];
        side=index?-1:1;swing=p.arm*side;time=p.time;
        float impulse=(at(shoulderKeys,time-1.23f)[6+4*index]-
                       at(shoulderKeys,time)[6+4*index])*.038f;
        lag=clamp(impulse*.28f,-.29f,.26f);
        float psi=wave((p.stride+p.step)*.5f-.12f)*side;
        pressure=.51f+.24f*wave(.052f*time+.08f*side)+.17f*psi;
        curl=sat(.5f+.19f*swing+.29f*pressure+.14f*impulse);
        // The thumb tucks under on the first recovery. It extends
        // diagonally across the second upswing and slips back into the
        // bent fingers at different points on subsequent reaches.
        static constexpr Key<1> lift[]={
            {0,{.37f}},{4,{.08f}},{7,{.01f}},{10,{.29f}},{13,{.73f}},
            {18,{.78f}},{22,{.83f}},{27,{.74f}},{30,{.36f}},{34,{.69f}},
            {39,{.68f}},{42,{.76f}},{46,{.65f}},{50,{.81f}},{59,{.84f}},
            {64,{.55f}},{69,{.74f}},{76,{.85f}},{84,{.82f}},{90,{.51f}},
            {95,{.74f}},{98,{.79f}},{104,{.93f}},{109,{.82f}},{114,{.45f}},
            {118,{.69f}},{123,{.74f}},{128,{.82f}},{134,{.71f}},{138,{.46f}},
            {142,{.59f}},{147,{.74f}},{155,{.89f}},{159,{.75f}},{162,{.39f}},
            {167,{.69f}},{174,{.74f}},{177,{.81f}},{180,{.36f}},{184,{.58f}},
            {190,{.82f}},{195,{.62f}},{201,{.32f}},{206,{.71f}},{212,{.83f}},
            {218,{.73f}},{225,{.49f}},{228,{.67f}},{237,{.75f}},{241,{.83f}},
            {245,{.82f}},{251,{.74f}},{258,{.48f}},{263,{.72f}},{268,{.73f}},
            {273,{.58f}},{281,{.81f}},{286,{.82f}},{293,{.74f}},{298,{.45f}},
            {315,{.36f}},{337,{.37f}},{359,{.32f}},{389,{.82f}},
            {417,{.19f}},{443,{.43f}},{503,{.48f}},{551,{.61f}},
            {585,{.56f}},{598,{.86f}}};
        opening=index?.31f+.23f*wave(.068f*time+.05f):
            sat(at(lift,time)[0]+.031f*wave(.043f*time+.41f)+.044f*impulse);
        V fore=a.fore;
        V direction=V{fore.x,fore.y*(1-.44f*smooth(0,.53f,fabsf(fore.y)))+
                    lag+.024f*wave(time*.016f),fore.z*(index?1.29f:1.042f)}.unit();
        if(index){
            float leading=smooth(-.04f,.74f,swing);
            float tucked=.53f*smooth(.63f,-.81f,swing)+.47f*smooth(.097f,-.53f,fore.y);
            // A retracted hand drops along the flank. The palm turns
            // outward a fraction so the knuckles clear the shirt.
            direction=(direction+Y*(.31f*leading-.26f*tucked)+Z*(.102f-.216f*leading-.54f*tucked)).unit();
        }
        V pole=a.upper.cross(a.fore).unit();
        V plane=Z.cross(direction).unit();
        V up=mix(plane,pole.cross(direction).unit(),.27f).unit();
        V out=direction.cross(up).unit();
        float twist=side*(.16f+.17f*swing+.15f*impulse+.10f*psi);
        if(index)twist+=.23f+.16f*wave(.046f*time+.018f);
        palm={a.wrist,direction,up*cosf(twist)+out*sinf(twist),
              (out*cosf(twist)-up*sinf(twist))*side};
        lateral=(palm.w-fore*fore.dot(palm.w)).unit();
        radial=(lateral.cross(fore)*side).unit();
    }
};

// A continuous pad covering the three phalanges. Longitudinal creases
// contract as each joint rotates. The nail follows the last segment.
static void digit(Scene& s,const Grasp& g,int index) {
    bool thumb=index==4;
    float i=float(index);
    float x=26.93f-1.31f*sq(i-1),y=12.27f-8.21f*i;
    float z=3.65f-.62f*sq(i-1.22f);
    float f=g.curl+.087f*wave(g.time*(.043f+.0051f*i)+.29f*i+.19f*g.side);
    float r=4.08f-.19f*i+.29f*(index==1),k=1.f-.095f*sat(i-1);
    V joint[6];
    if(thumb){
        float u=g.opening;
        float wrap=1-smooth(.06f,.51f,u);
        auto step=[&](float pitch,float turn){return X.pitch(rad(pitch)).yaw(rad(turn));};
        r=4.61f;
        joint[0]={1.8f,6.7f,-2.9f};
        joint[1]=joint[0]+step(52+5*u-16*wrap,12+4*u+5*wrap)*11.3f;
        joint[2]=joint[1]+step(22+23*u-8*wrap,29-25*u+3*wrap)*10.35f;
        joint[3]=joint[2]+step(-14+61*u+1.2f*wrap,22-22*u+1*wrap)*7.6f;
        joint[4]=joint[3]+step(-51+93*u,11-8*u)*5.92f;
        joint[5]=joint[4]+(joint[4]-joint[3]).unit()*2.26f;
    }else{
        float yaw=24+19*f+4.4f*i;
        float spread=2.5f-1.6f*i;
        auto step=[&](float a,float b){return X.yaw(rad(a)).pitch(rad(b));};
        joint[0]={x-9.4f,y*.91f,z+1.47f};
        joint[1]={x,y,z};
        joint[2]=joint[1]+step(yaw,spread)*((12.7f-.39f*i)*k);
        joint[3]=joint[2]+step(yaw+50+21*f,-4-spread)*(8.81f*k);
        joint[4]=joint[3]+step(yaw+83+26*f,-5)*(6.35f*k);
        joint[5]=joint[4]+(joint[4]-joint[3]).unit()*1.64f;
    }
    auto curve=[&](float t){
        t=clamp(t,0.f,4.9999f);int j=int(t);float w=t-j;
        V a=joint[max(j-1,0)],b=joint[j],c=joint[j+1],d=joint[min(j+2,5)];
        return mix(b,c,w*w*(3-2*w))+(c-a)*(.50f*w*sq(1-w))+(d-b)*(.50f*w*w*(w-1));
    };
    auto frame=[&](float t){
        V tangent=(curve(t+.025f)-curve(t-.025f)).unit();
        V normal=tangent.cross(thumb?Z:Y).unit();
        V bin=normal.cross(tangent).unit();
        return Basis{curve(t),tangent,bin,normal};
    };
    s.grid(15,39,SKIN,[&](float u,float v)->Surface{
        float co=cosf(2*pi*u),si=sinf(2*pi*u);
        float h=5*v;
        Basis d=frame(h);
        float crease=gauss((h-2.17f)*13)+.86f*gauss((h-3.08f)*14);
        float joint=gauss((h-.97f)*4.2f)+.76f*gauss((h-2)*5)+.62f*gauss((h-3)*6);
        float tip=sqrtf(sat(1-sq(smooth(3.94f,5.f,h))))+.025f;
        float rr=r*(1.04f-.22f*v+.087f*joint-.19f*crease*sat(-si))*tip;
        V delta=(d.v*(co*rr)+d.w*(si*rr*(1.04f+.075f*sat(-si))));
        float albedo=(thumb?192.f:183.f-2.25f*i)+8.6f*si+5*joint-21*crease-9*sat(-si);
        albedo+=3.9f*fiber({h*4.1f,co*3.8f,si*1.71f});
        return {g.palm(d.o+delta),g.palm.vec(delta),albedo};
    });
    s.grid(10,11,SKIN,[&](float u,float v)->Surface{
        float h=3.18f+.99f*v;
        Basis d=frame(h);
        float w=(2*u-1)*.61f*sqrtf(sat(1-sq(2*v-1)))+.001f;
        V delta=(d.w*(.935f-.42f*w*w)+d.v*w)*r;
        return {g.palm(d.o+delta),g.palm.vec(d.w),197+13*v};
    },false);
}

static void hand(Scene& s,const Grasp& g) {
    // Transverse palmar arch, thenar pad, hypothenar pad and a ridge
    // following each extensor tendon over the back of the hand.
    static constexpr Key<4> shape[]={
        {-8,{10.3f,11,10.2f,.2f}},{-2,{11.6f,11.1f,10.9f,0}},
        {4,{13.4f,13.2f,10.2f,.18f}},{11,{15.9f,16.3f,10.4f,.44f}},
        {17,{17.4f,17.7f,10.9f,.78f}},{22,{17.1f,16.3f,9.57f,.77f}},
        {25,{15.1f,15.2f,7.72f,.37f}},{27.5f,{12,12.7f,4.84f,-.4f}},
        {28.6f,{7.45f,9.1f,3.1f,-.5f}},{29.2f,{.11f,.11f,.09f,-1}}};
    s.grid(48,33,SKIN,[&](float u,float v)->Surface{
        float x=-8+37.2f*v;
        auto q=at(shape,x);
        float co=cosf(2*pi*u),si=sinf(2*pi*u);
        auto round=[](float x,float power){return copysignf(powf(fabsf(x),power),x);};
        float y=(co>0?q[0]:q[1])*round(co,mix(.94f,.75f,smooth(0,21,x)));
        float z=q[2]*round(si,mix(.94f,.64f,smooth(6,24,x)))+q[3];
        float thenar=gauss((y-8.4f)/6)*gauss((x-9.9f)/5.8f)*sat(-si);
        float hypo=gauss((y+9)/7)*gauss((x-11.6f)/6.3f)*sat(-si);
        float drive=0;
        for(int i=0;i<4;i++){
            float yi=(12.27f-8.21f*i)*mix(.49f,1.f,smooth(-3,22,x));
            float xr=26.93f-1.31f*sq(i-1.f);
            float tendon=gauss((y-yi)/1.18f)*gauss((x-13)/8.4f);
            float base=gauss((y-yi)/2.97f)*gauss((x-xr)/3.92f);
            drive+=.45f*tendon+1.04f*base;
        }
        float wrist=gauss((x-1.84f)/1.19f);
        z+=drive*sat(si)-2.9f*thenar-1.7f*hypo;
        z-=.72f*wrist*si;
        float shade=185.7f+6.4f*drive*sat(si)-29.f*wrist-7*thenar-6*hypo;
        shade+=5.3f*fiber({x*.31f,y*.33f,z*.29f});
        V delta=g.palm.vec({0,co,si});
        return {g.palm(x+2.47f*smooth(1,24,x),y,z),delta,shade};
    });
    for(int i=0;i<5;i++)digit(s,g,i);
}

static void armSkin(Scene& s,const Performance& p,int index) {
    const Arm& a=p.shoulders.arms[index];
    Grasp grip(p,index);
    float side=grip.side;
    V hinge=a.upper.cross(a.fore).unit();
    V outside=hinge*side;
    V biceps=hinge.cross(a.upper);
    V fore=a.wrist-a.elbow;
    float length=fore.len();
    float turn=clamp(a.upper.dot(a.fore),-.91f,.74f);
    float arc=acosf(turn),angle=arc*.5f;
    float bend=sat(.5f+turn*.69f);
    // Local impulse of the swinging elbow pulls skin and muscle in
    // opposite directions for the first instant after a reversal.
    ShoulderRig before(p.time-1.12f),after(p.time+1.12f);
    V load=a.elbow*2-before.arms[index].elbow-after.arms[index].elbow;
    // Longitudinal sections about the humerus and ulna. Interior rows
    // converge to a crease at the elbow while the olecranon remains
    // almost square. Outside the joint the radius crosses the ulna.
    static constexpr Key<4> contour[]={
        {-108.5f,{15,15,14,0}},{-88,{21.2f,23,21,0}},{-73,{21.8f,22.9f,21.6f,.2f}},
        {-60,{22.f,23.6f,21.3f,.1f}},{-46,{21.7f,23.f,20.7f,.8f}},
        {-30,{19.8f,21.8f,19.6f,1.4f}},{-21,{18.2f,19.82f,18.7f,1.1f}},
        {-13,{15.5f,18.7f,17.7f,-.1f}},{-6,{14.6f,17.9f,17.1f,-.4f}},
        {0,{14,17.03f,16.74f,-.27f}},{6,{14.9f,17.45f,17.37f,.13f}},
        {12,{16.7f,17.82f,17.83f,.57f}},{23,{18.3f,17.8f,18.35f,.69f}},
        {35,{17,15.3f,16.9f,1.35f}},{47,{15.9f,14.3f,16.3f,1.24f}},
        {62,{14.2f,13.3f,14.8f,.74f}},{75,{12.9f,12.1f,13.5f,.31f}},
        {86,{11.7f,11.8f,12.6f,-.22f}},{93,{12,11.9f,12.7f,-.2f}},
        {99,{11.7f,11.1f,11.8f,.35f}},{103,{11.3f,11.2f,10.8f,.28f}}};
    s.grid(64,145,SKIN,[&](float u,float v)->Surface{
        float phi=2*pi*u,co=cosf(phi),si=sinf(phi);
        float t=-108.5f+(108.5f+length+1.6f)*v;
        auto shape=at(contour,t);
        float rotation=smooth(8,101,t);
        V lateral=mix(outside,grip.lateral,rotation).unit();
        V front=(lateral.cross(a.fore)*side).unit();
        float bicep=gauss((t+43)/13)*gauss((co-.88f)/.26f);
        float tricep=gauss((t+38)/14)*gauss((co+.72f)/.36f);
        float brachialis=gauss((t+23)/9.7f)*gauss((co-.23f)/.41f)*sat(si);
        float condyle=gauss((t+6.2f)/4.2f)*gauss((co+.21f)/.22f)*sat(si);
        float olecranon=gauss((t-1.26f)/5.11f)*sq(sat(-co));
        float hollow=gauss((t+10.1f)/4.3f)*gauss((co+.56f)/.21f);
        float forearm=gauss((t-23)/15.6f);
        float radius=gauss((co-.26f+.28f*rotation)/.36f)*sat(si)*forearm;
        float ulna=gauss((co+.79f)/.19f)*sat(si)*gauss((t-44)/23);
        float styloid=gauss((t-91.f)/3.1f)*gauss((co+.51f)/.31f)*sat(si);
        float tendon=gauss((t-76.f)/15.1f)*gauss((co-.29f)/.19f)*sat(si);
        float vein=gauss((co-.47f+.17f*sinf(t*.097f))/.071f)*gauss((t-57)/24)*sat(si);
        float relief=(1.72f+1.38f*bend)*bicep+2.32f*tricep+1.83f*brachialis;
        float tension=smooth(.43f,-.57f,p.arm);
        float shoulder=index?.64f:1.f+.33f*tension;
        relief+=1.65f*shoulder*gauss((t+29)/15);
        relief+=1.18f*shoulder*gauss((t-27)/18)*sat(.51f-.48f*co);
        relief+=1.05f*condyle+1.24f*olecranon-.63f*hollow;
        relief+=1.56f*radius+.74f*ulna+1.22f*styloid+.58f*tendon+.29f*vein;
        float crease=gauss((t+.52f-2.8f*si)/1.64f)*sat(co);
        float reach=(co>0?shape[0]:shape[1])+relief+shape[3]*co;
        float contact=sat(co)*min(35.f,14.33f*tanf(angle))*smooth(73,5,fabsf(t));
        float g=smooth(-8.38f,8.38f,t);
        float inner=smooth(-.21f,.22f,co);
        V nearAxis=mix(biceps,front,g).unit();
        V tangent=mix(a.upper,a.fore,g).unit();
        // The joint turns about the olecranon. Follow the tangent
        // of each long bone up to the curved prominence, then roll
        // over a circular arc with a shorter radius than the arm.
        float thickness=sat(-co)*reach;
        float prominence=thickness*(.56f+.2f*sq(si));
        float travel=prominence*angle;
        float leave=(thickness-prominence)*tanf(angle);
        float ease=smooth(84,26,fabsf(t));
        float tangentOffset=(travel+leave)*ease;
        V outsidePath;
        if(t < -travel)outsidePath=a.upper*(t+tangentOffset)-biceps*thickness;
        else if(t > travel)outsidePath=a.fore*(t-tangentOffset)-front*thickness;
        else {
            float u=angle+t/max(.0001f,prominence);
            V n=biceps*cosf(u)-a.upper*sinf(u);
            outsidePath=a.upper*leave-biceps*(thickness-prominence)-n*prominence;
        }
        V upper=a.upper*(t-contact)+biceps*(co*reach);
        V lower=a.fore*(t+contact)+front*(co*reach);
        V insidePath=mix(upper,lower,g);
        float cap=smooth(-105,-65,t);
        V radial=mix(nearAxis*(co*reach),mix(biceps,front,g)*(co*reach),inner);
        V transverse=lateral*(si*(shape[2]+relief));
        V local=mix(outsidePath,insidePath,inner)+transverse;
        // Preserve the axial ordering of the compressed skin where
        // the flexors meet at the antecubital crease.
        V joint=(a.upper+a.fore).unit();
        float span=smooth(0,78,fabsf(t));
        float projection=t*cosf(angle)-copysignf(span*15.52f*sinf(angle)*sat(co),t);
        float align=smooth(-.04f,.51f,co)*smooth(90,48,fabsf(t));
        local=local+joint*((projection-local.dot(joint))*align);
        V delta=radial+transverse;
        local=local-delta*(1-cap)-nearAxis*(1.96f*crease);
        // A faint crease above the wrist follows the tendons.
        float fold=gauss((t-98.15f+1.44f*si)/.87f);
        local=local-delta*(.064f*fold);
        V impulse=(load-tangent*load.dot(tangent));
        local=local-impulse*((.089f*bicep+.066f*tricep+.076f*radius)*cap);
        // The upper sleeve presses on the soft tissue. Use the same
        // circular contact surface on the inside of the garment.
        float axial=local.dot(a.upper);
        V offset=local-a.upper*axial;
        float broad=offset.len();
        float excess=broad-22.55f;
        float compression=.5f*(excess+sqrtf(excess*excess+3.7f));
        local=local-offset*(smooth(-29,-43,axial)*compression/max(.001f,broad)*smooth(-18,-38,t));
        V skin=a.elbow+local;
        if(index)skin=scapula(skin,grip.swing,2.9f*smooth(-49,-79,t));
        float shade=181+2.66f*co+1.86f*si;
        float pit=smooth(-25,-39,t)*smooth(-72,-51,t);
        shade-=18*tension*pit*smooth(-.1f,.62f,co);
        shade-=6.1f*gauss((t+1.73f)/8.22f)*smooth(.4f,-.33f,co);
        shade+=3.35f*brachialis+2.8f*condyle-8*hollow-7*olecranon;
        shade+=4.5f*radius-3.7f*ulna+2.7f*tendon-4.1f*vein;
        shade-=41*crease+34*fold+5.5f*gauss((t-53)/25);
        shade-=28*smooth(-.15f,-.82f,co)*smooth(4,33,t);
        shade-=8.5f*gauss((t-6)/14)*sat(-co);
        shade+=5.6f*gauss((t+29)/19)*sat(si);
        V tex={t,24*co,24*si};
        shade+=8.1f*fiber(tex*.14f)+6.2f*fiber(tex*.52f);
        return {skin,delta,shade};
    });
    hand(s,grip);
}
