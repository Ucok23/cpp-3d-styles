#pragma once
#include "forest.hpp"

// A Lagrangian tire wake. Time is global and release events sit on an
// absolute 120 Hz clock. Replaying the short parcel histories permits
// random access without freezing a cloud to the camera.
struct WheelWake {
    static constexpr int rate=120, horizon=104;
    static constexpr float dt=1.f/rate;
    struct Stage {
        Space frame;
        float t,s,v,massL,massR,liftL,liftR,wind;
    };
    struct Parcel {
        V pos,velocity;
        float mass,radius,drag,buoyancy,twist;
    };
    Stage history[horizon+1];
    const Shot &sh;
    int stop;
    float tail;
    static Stage state(float t){
        float s=road.distance(t)+.785f;
        Basis R=road.basis(s);
        // Powder depth at the left and right tracks, followed by the
        // strength of the prevailing crosswind. The hard patches strip
        // the left wake away through the second and the fifth seconds.
        constexpr float left[]={
            1.4f,1.26f,1.19f,1.28f,.56f,.32f,.64f,.85f,1.3f,1.24f,.53f,.37f,
            .7f,.36f,.23f,.69f,1.f,.69f,.22f,.29f,.65f,.98f,.57f,.71f,
            1.21f,.88f,.94f,.71f,.84f,.92f,.46f,1.14f,.76f,.8f,.74f,.91f,
            .98f,1.23f,1.64f,1.42f,1.19f};
        constexpr float right[]={
            1.11f,1.12f,1.22f,1.45f,1.60f,1.53f,1.20f,1.49f,1.20f,1.12f,.86f,.55f,
            .95f,.70f,.67f,.92f,1.12f,.80f,.61f,.72f,.88f,.68f,.52f,.74f,
            .82f,.61f,.70f,.66f,.82f,.97f,1.15f,1.29f,1.05f,1.34f,1.40f,1.33f,
            1.41f,1.3f,1.16f,1.22f,1.24f};
        constexpr float wind[]={
            .08f,.13f,.52f,.11f,.07f,.48f,.23f,.16f,.38f,1.01f,1.37f,1.04f,
            1.17f,.16f,.33f,.94f,1.25f,1.61f,1.98f,1.36f,1.16f};
        float angle=road.angle(s+2)-road.angle(s-2);
        float w=sample(wind,t)+.63f*noise(.62f*s,32)-angle*4.f;
        float gust=window(17.30f,18.17f,18.72f,19.28f,t)+window(19.11f,19.20f,19.37f,19.62f,t)
                  +.66f*window(19.71f,19.86f,20.08f,20.27f,t);
        float shock=window(2.03f,2.10f,2.38f,2.57f,t)+window(4.54f,4.72f,5.05f,5.53f,t);
        float l=sample(left,t*2),r=sample(right,t*2);
        auto patch=[&](float p){return max(.1f,1.f+noise(.41f*s,p)*1.49f+noise(1.61f*s,2*p)*.79f);};
        l*=patch(81);r*=patch(33);
        l*=1.f-.36f*window(15.85f,16.49f,18.42f,18.76f,t);
        r*=1.f-.37f*window(15.87f,16.35f,17.24f,17.88f,t);
        float h1=.91f+.33f*noise(.43f*s,6)+.54f*gust-.20f*shock;
        float h2=.93f+.33f*noise(.39f*s,5)+.12f*gust+.10f*shock;
        return {Space(R,road.center(s)),t,s,road.velocity(t),l,r,h1,h2,w};
    }
    WheelWake(const Shot &shot):sh(shot){
        stop=int(floorf(sh.t*rate));
        tail=sh.t-stop*dt;
        for(int i=0;i<=horizon;++i)history[i]=state((stop-horizon+i)*dt);
    }
    static V acceleration(Stage const& m,Parcel const& p,float age,float side){
        V q=m.frame.from(p.pos),v=m.frame.local(p.velocity);
        float d=max(0.f,-q.z);
        // Counter-rotating tubes in the low pressure flow behind the back
        // corners pull the dust in near the ground and out over the top.
        float s=m.s+q.z,phase=s*.71f+1.41f*side;
        float shed=sinf(phase+.6f*q.x);
        float a=q.x*side-(.94f+.111f*shed+.081f*d);
        float b=q.y-(.84f+.093f*d+.081f*cosf(phase));
        float spin=(1.05f+.51f*noise(s*.51f,39+side))*(1-.71f*step(1.f,5.f,d))/(.29f+a*a+b*b);
        // Smooth, world-advected vorticity from the curl of a scalar stream
        // function. A smaller quadrature wave breaks up each lobe.
        V w(q.x*1.83f+.8f*m.t,q.y*2.24f-.64f*m.t,(s-1.92f*m.t)*1.04f);
        float N=noise(w),N2=noise(w*2.17f+V(49,38,97)),N3=noise(w*3.2f+V(13,72,55));
        float curlX=noise(w+Y*.27f)-noise(w-Y*.27f);
        float curlY=noise(w-X*.27f)-noise(w+X*.27f);
        float strength=.73f+.89f*step(.08f,.29f,age);
        float vLateral=m.wind*(.26f+.74f*step(.12f,.49f,age));
        float rise=side<0?m.liftL:m.liftR;
        float impulse=(.95f+.31f*shed)*step(.41f,.01f,age)*rise;
        V advect(side*(b*spin-1.009f*step(3.54f,.46f,d))+vLateral+strength*(4.21f*curlX+1.79f*N2),
                 -a*spin+1.14f*impulse+.13f+p.buoyancy+strength*(3.08f*curlY+1.89f*N3),
                 m.v*(.10f+.39f*step(5.9f,0.f,d))+.84f*shed+2.18f*N+1.59f*N3);
        V force=(advect-v)*V(p.drag,p.drag*.69f,p.drag*.62f);
        force.y-=1.57f;
        return m.frame.world(force);
    }
    template<class Deposit>
    void advect(Deposit&& deposit)const{
        for(int tick=0;tick<=horizon;tick++){
            int id=stop-horizon+tick;
            const auto& m=history[tick];
            RNG r(hash32(u32(id)*279619u+7031u));
            float age=(horizon-tick)*dt+tail;
            if(age>.84f||age<=.0f)continue;
            for(float side:{-1.f,1.f}){
                float loading=side<0?m.massL:m.massR;
                float lift=side<0?m.liftL:m.liftR;
                float pulse=.88f+.34f*noise(m.s*2.29f,side*35.31f);
                float air=window(10.9f,11.83f,12.51f,13.45f,m.t)
                         +.37f*window(13.f,13.51f,14.76f,15.81f,m.t)
                         +window(14.21f,15.1f,20.f,20.8f,m.t);
                float wake=step(1.1f,2.8f,m.t);
                float cross=side>0?air:.0f;
                for(int j=0;j<5;++j){
                    bool veil=j==3,grit=j==4;
                    float power=veil?(.69f+.44f*cross):(grit?.39f:1.f);
                    float x=side*.852f+r.tri()*.115f;
                    float y=.063f+r(.0f,.068f),z=r(-.24f,-.083f);
                    V pos=m.frame.at({x,y,z});
                    float rateImpulse=(.321f*m.v+.88f)*r(.86f,1.16f);
                    V velocity(r.tri()*.97f+side*(veil?.45f+.51f*wake:-1.61f)+cross*(veil?3.19f:.2f),
                               rateImpulse*lift*power*pulse,
                               r(.11f,.42f)*m.v);
                    float scale=veil?.086f+.142f*cross:(grit?.094f:.177f-.092f*wake);
                    float amount=loading*scale*dt*(.398f*m.v)*r(.53f,1.42f);
                    Parcel p{pos,m.frame.world(velocity),amount,r(.087f,.131f),r(5.6f,8.2f),r(-.41f,.34f),r(-1.f,1.f)};
                    if(grit)p.drag*=1.64f;
                    if(veil&&side>0){p.drag*=1.f-.41f*sat(cross);p.buoyancy+=.45f*cross;}
                    // Two stages of midpoint integration keep the curl stable
                    // for fast parcel crossings. Each history can be replayed.
                    bool gone=false;
                    for(int k=tick;k<horizon;k+=2){
                        int stepCount=min(2,horizon-k);
                        float delta=dt*stepCount;
                        V a0=acceleration(history[k],p,(k-tick)*dt,side);
                        Parcel half=p;
                        half.pos+=p.velocity*(.5f*delta);half.velocity+=a0*(.5f*delta);
                        V acc=acceleration(history[k+stepCount/2],half,(k-tick)*dt+.5f*delta,side);
                        p.pos+=half.velocity*delta;p.velocity+=acc*delta;
                        V ground=history[k+stepCount].frame.from(p.pos);
                        if(ground.z< -8.9f){gone=true;break;}
                        if(ground.y<.032f){p.pos+=history[k+stepCount].frame.y*(.032f-ground.y);p.velocity.y+=max(0.f,-p.velocity.y)*1.17f;}
                    }
                    if(gone)continue;
                    if(tail>0){
                        V a0=acceleration(history[horizon],p,age-tail,side);
                        p.pos+=(p.velocity+a0*(.5f*tail))*tail;
                    }
                    V local=sh.track.from(p.pos);
                    float spread=(veil?1.96f:(grit?.96f:1.07f));
                    float size=p.radius+spread*age*(.66f+.31f*age);
                    float fade=step(.84f,.49f,age);
                    V radius(size*(1.07f+.15f*p.twist),size*(.96f-.11f*p.twist),size*1.09f+.085f);
                    // The oldest fine fraction remains across bends. Large
                    // particles settle and disappear much sooner.
                    if(grit)fade*=step(.39f,.11f,age);
                    float separation=step(.58f,2.3f,-local.z);
                    float swept=step(.01f,.15f,age);
                    float sustain=side>0?.52f:.39f;
                    if(m.t<4.f)sustain=.64f;
                    deposit(local,radius,p.mass*fade*(sustain+(1.27f-sustain)*separation)*swept);
                    // Vortices shed from the lower edges of the fenders.
                    // Packets carry about half the airborne mass on loose
                    // ground. Each has an independent spin and decaying curl.
                    int period=side<0?13:11;
                    int phase=side<0?7:4;
                    if(j==0&&((id+phase)%period==0)){
                        RNG localRand(hash32(id*98127u+2197u));
                        V forward=sh.track.local(m.frame.z);
                        V up=sh.track.local(m.frame.y);
                        V out=sh.track.local(m.frame.x)*side;
                        float turn=localRand(8.f,18.f);
                        float drift=age*localRand(.65f,1.35f);
                        float waveRadius=(.018f+.57f*age)*step(0,.08f,age);
                        V c=local+out*(drift*.21f*localRand.tri())+up*(drift*localRand(.01f,.24f));
                        float burst=loading*(.169f+.183f*wake)*m.v*period*dt*fade*localRand(.67f,1.43f)*swept;
                        float envelope=localRand(.086f,.151f)+.76f*age;
                        deposit(c,V(envelope*1.18f),.175f*burst);
                        constexpr int knots=13;
                        for(int k=0;k<knots;k++){
                            float phi=tau*(k+localRand.tri()*.28f)/knots;
                            float theta=age*turn+1.15f*sinf(phi*2+localRand.tri());
                            V n=up*cosf(phi)+out*sinf(phi);
                            V roll=n*cosf(theta)+forward*sinf(theta);
                            V puff=c+(n+roll*.68f)*waveRadius*localRand(.82f,1.23f);
                            float rad=envelope*localRand(.39f,.84f);
                            V radii={rad,rad*.94f,rad*1.12f+.047f};
                            deposit(puff,radii,burst*(.825f/knots));
                        }
                    }
                }
            }
        }
    }
};
