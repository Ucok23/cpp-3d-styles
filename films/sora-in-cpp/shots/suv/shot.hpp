#pragma once
#include "core.hpp"
#include "drive.hpp"

template<class T,int N> inline float splineChannel(const T (&p)[N],float t,float T::*field){
    t=clamp(t,0.f,float(N-1));
    int i=min(N-2,int(t));
    return cubic(p[max(0,i-1)].*field,p[i].*field,p[i+1].*field,p[min(N-1,i+2)].*field,t-i);
}
inline Drive pose(float t){
    float u=t<=19.9f?t*10.f:199.f+(t-19.9f)*15.f;
    auto at=[&](float Drive::*m){return splineChannel(controls,u,m);};
    return {at(&Drive::x),at(&Drive::y),at(&Drive::k),at(&Drive::bank)*.001f,
            at(&Drive::bearing)*.001f,at(&Drive::elevation)*.001f,at(&Drive::yaw)*.001f,
            at(&Drive::pitch)*.001f,at(&Drive::camber)*.001f,at(&Drive::heave)*.001f};
}
struct RoadCurve {
    static constexpr int offset=500, count=5000;
    static constexpr float ds=.1f;
    V p[count];
    float time[count];
    static float velocity(float t){return splineChannel(survey,t*5,&Survey::speed);}
    float elapsed(float s)const{
        float u=clamp(s/ds+offset,0.f,float(count-1));int i=min(count-2,int(u));
        return mix(time[i],time[i+1],u-i);
    }
    float distance(float t)const{
        int i=clamp(int(std::lower_bound(time,time+count,t)-time),1,count-1);
        return (float(i-offset-1)+(t-time[i-1])/(time[i]-time[i-1]))*ds;
    }
    float station(float s)const{
        float t=elapsed(s-.785f);return t*5;
    }
    float angle(float s)const{
        float heading=.001f*splineChannel(survey,station(s),&Survey::heading);
        if(s<277.9f)return heading;
        // Beyond the vehicle's last station the road follows a second
        // fold, visible as a short sunny stretch below the two broken pines.
        constexpr float extra[]={0.f,-.041f,-.093f,-.114f,-.029f,.057f,
            .014f,-.107f,-.268f,-.35f,-.336f,-.231f,-.109f,.041f,.178f,.22f,
            .179f,.122f,.037f,0.f};
        return heading+sample(extra,(s-277.9f)/6.f);
    }
    float grade(float s)const{
        float grade=.001f*splineChannel(survey,station(s),&Survey::grade);
        if(s<277.9f)return grade;
        constexpr float fall[]={0.f,-.021f,-.041f,-.057f,-.053f,-.023f,.01f,.032f,
            .039f,.042f,.031f,.022f,.019f,.003f,-.028f,-.039f,-.016f,0.f};
        return grade+sample(fall,(s-277.9f)/6.f)+.011f*window(286.f,297.f,334.f,351.f,s);
    }
    float bank(float s)const{return -.001f*splineChannel(survey,station(s),&Survey::bank);}
    V slope(float s)const{
        float a=angle(s),g=grade(s);
        return {sinf(a)*cosf(g),sinf(g),cosf(a)*cosf(g)};
    }
    RoadCurve(){
        p[offset]={};time[offset]=0;
        auto advance=[](float t,float delta){float m=t+.5f*delta/velocity(t);return t+delta/velocity(m);};
        for(int i=offset+1;i<count;++i)time[i]=advance(time[i-1],ds);
        for(int i=offset-1;i>=0;--i)time[i]=advance(time[i+1],-ds);
        for(int i=offset+1;i<count;++i)p[i]=p[i-1]+slope(ds*(i-offset-.5f))*ds;
        for(int i=offset-1;i>=0;--i)p[i]=p[i+1]-slope(ds*(i-offset+.5f))*ds;
    }
    V center(float s)const{
        float u=clamp(s/ds+offset,0.f,float(count-1));int i=min(count-2,int(u));
        return mix(p[i],p[i+1],u-i);
    }
    V right(float s)const{
        float a=angle(s);return {cosf(a),0,-sinf(a)};
    }
    V point(float x,float s,float h)const{
        return center(s)+right(s)*x+Y*h;
    }
    Basis basis(float s)const{
        V tangent=slope(s),r=right(s);
        return Basis{r,cross(tangent,r),tangent}.rolled(bank(s));
    }
} road;
inline V sunlight(float s){
    constexpr float lateral[]={.644f,.58f,.49f,.43f,.36f,.29f,.21f,.20f,.21f,.29f,.4f,.5f,.55f,.566f,.59f,.59f,.59f,.63f,.667f,.696f,.734f};
    constexpr float fore[]={.199f,.26f,.33f,.357f,.34f,.246f,.307f,.323f,.32f,.31f,.29f,.26f,.209f,.207f,.189f,.177f,.16f,.10f,.035f,-.037f,-.169f};
    float t=road.elapsed(s);
    float ridge=window(10.61f,11.49f,17.19f,18.96f,t);
    V ray{sample(lateral,t)+.026f*ridge,1.f,sample(fore,t)+.032f*ridge};
    // Effective sun at the road surface, surveyed using the upper rear
    // corner of the box and the corresponding end of its shadow.
    // Half-second knots follow changes in road grade and direction.
    if(t>9.47f){
        constexpr float across[]={.543f,.582f,.617f,.634f,.636f,.618f,.602f,.599f,.598f,.597f,
            .607f,.616f,.612f,.627f,.648f,.658f,.668f,.688f,.703f,.719f,.738f};
        constexpr float along[]={.709f,.667f,.601f,.361f,.262f,.231f,.201f,.189f,.176f,.164f,
            .144f,.127f,.137f,.109f,.083f,.058f,.003f,-.055f,-.114f,-.169f,-.244f};
        float k=(t-10.f)*2.f;
        float f=step(9.47f,9.996f,t);
        ray.x=mix(ray.x,sample(across,k),f);
        ray.z=mix(ray.z,sample(along,k),f);
    }
    return unit(ray);
}
// A world-space road and measured yaw orbit fix the translation and
// attitude of the chase camera relative to the chassis.
struct Shot {
    Camera cam;
    Space track,body;
    V sun;
    float t,s,ax,ay,roll;
    Drive key;
    float JH=1.32f;
    Shot(float time,int width,int height):cam(width,height),t(time),s(road.distance(time)){
        key=pose(t);
        ax=key.bearing;ay=key.elevation;
        const float axle=s+.785f;
        Basis path=road.basis(axle);
        track=Space(path,road.center(axle)-path.z*.785f);
        sun=sunlight(s);
        // Restore the attitude of the sprung chassis at the axle.
        constexpr float rake[]={.032f,.034f,.033f,.032f,.031f,.033f,.034f,.033f,.031f,.032f,.03f,.029f,.028f,.033f,.036f,.036f,.029f,.018f,.006f,.001f,0.f};
        Basis chassis=Basis{}.yaw(key.yaw).pitch(-key.pitch-sample(rake,t)).rolled(-key.camber);
        body=Space(chassis,road.center(axle)+chassis.y*(JH+key.heave)-chassis.z*.785f);
        // Solve roll against the projected horizontal trim. Perspective at
        // these distances changes the slope by several degrees in corners.
        float sa=sinf(ax),ca=cosf(ax),se=sinf(ay),ce=cosf(ay);
        float tangent=tanf(key.bank);
        float dx=(key.x-640)/790.f,dy=(360-key.y)/790.f;
        roll=atan2f(sa*se-ca*tangent-sa*ce*(dy+dx*tangent),ce+se*(dy+dx*tangent));
        Basis relative=Basis{}.pitch(-ay).yaw(ax).rolled(roll);
        cam.x=body.world(relative.local(X));
        cam.y=body.world(relative.local(Y));
        cam.z=body.world(relative.local(Z));
        cam.origin=body.origin-cam.world({(key.x-640)/key.k,(360-key.y)/key.k,790.f/key.k});
    }
};
