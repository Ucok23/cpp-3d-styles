#pragma once
#include "shot.hpp"

// The loose bench before the road drops away. A cross-drain cuts through
// the lower shoulder and comes out near the foot of the first large pine.
// The depression, shallow branching channels and winnowed fan share one
// station-space flow coordinate. Each is independent of the camera.
namespace Bench {
inline float swale(float d,float s){
    return s-22.81f-.317f*d+.49f*noise(d*.22f+s*.061f,5.5f)
        +.22f*noise(d*.65f+s*.18f,91.2f);
}
inline float depth(float d,float s){
    return step(5.17f,.31f,fabsf(swale(d,s)));
}
inline float weather(float d,float s){
    float u=d+.18f*noise(d*.58f,s*.22f);
    float v=s+.3f*d+.79f*noise(.055f*d+.086f*s,113.9f)
             +.23f*noise(d*.41f+s*.12f,s*.24f)
             +.117f*noise(d*.6f,s*1.08f);
    float a=fbm(.327f*u,.871f*v,4,.49f);
    float b=fbm(.877f*u,2.03f*v+.41f*d,3,.55f);
    return .97f*a+.68f*b;
}
inline float field(float rise,float d,float s,float macro,float broad){
    if(s>76.f)return rise;
    float x=max(0.f,d);
    float r=weather(x,s),water=depth(x,s);
    float gully=window(5.f,16.f,27.f,35.f,s);
    float clay=window(13.f,25.f,31.f,39.1f,s);
    float footing=step(.02f,.78f,x);
    float top=step(.72f,6.56f,x);
    float slope=.225f+.061f*noise(s*.19f,x*.041f);
    float upland=step(26.f,12.f,s);
    float rim=step(26.8f,31.f,s)*step(71.6f,61.f,s);
    float bed=(min(x,7.39f)*slope+step(.73f,2.42f,x)*.49f)*upland;
    bed+=step(3.5f,15.7f,x)*(.52f-.83f*step(17.f,32.f,s));
    bed+=min(.46f,x*.059f)*clay*water;
    bed-=.24f*water*top*gully;
    bed+=.48f*step(1.21f,3.81f,x)*window(21.6f,28.2f,37.1f,45.f,s);
    bed+=.211f*step(.69f,1.58f,x)*window(24.f,26.21f,30.66f,34.3f,s);
    bed-=step(3.68f,6.85f,x)*rim*(.59f+.12f*max(0.f,x-6.85f));
    bed+=top*(.34f*macro+.75f*broad+.21f*noise(s*.25f+x*.15f,x*.071f));
    bed+=footing*.28f*r;
    float till=step(.37f,1.37f,d)*step(14.7f,8.7f,d);
    float gouge=step(.19f,.031f,fabsf(r+.17f*noise(d*2.1f,s*1.3f)));
    bed-=.052f*gouge*till+.138f*window(.012f,.32f,.7f,1.97f,d);
    // Out at the standing timber the road falls into a wooded ravine.
    float q=step(20.f,11.6f,d)*step(38.f,29.f,s);
    float knoll=window(24.f,29.6f,34.4f,39.36f,s)*step(12.4f,4.9f,x);
    q=max(q,knoll);
    float apron=step(5.17f,2.65f,d)*window(28.5f,33.2f,62.9f,74.f,s);
    return mix(rise,bed,sat(q+apron));
}
// Pale sandy tailings, lichen, interleaved mats of dried stems and small
// stone fragments. Pigment changes with the runoff path and inclination.
inline V pigment(float d,float s,float n,float nn,float n3,float fine,float broad){
    float fan=depth(d,s);
    float cross=weather(d,s),stone=n3+.52f*fine+.32f*nn;
    float broadleaf=fbm(d*.47f,s*.39f,4,.59f);
    float straw=fbm(d*2.1f+s*.92f,s*2.17f-d*.36f,3,.62f);
    float drift=fbm(d*.74f,s*.179f,4,.57f);
    float channel=step(.20f,.034f,fabsf(cross+.21f*broadleaf));
    float scab=step(.27f,.026f,fabsf(.58f*broad+.52f*broadleaf+.39f*cross+.19f*nn));
    float dull=step(.11f,.38f,drift+.33f*broadleaf-.21f*cross+.18f*stone);
    float lichen=step(-.198f,-.47f,broadleaf+.48f*nn+.38f*cross-.11f*stone+.21f*n);
    float shoots=step(.136f,.38f,straw+stone*.59f+drift*.68f+.22f*cross+.18f*nn);
    float chips=step(.293f,.42f,n3+.47f*nn+.62f*fine);
    float sand=step(2.9f,.11f,d+.54f*drift+.36f*stone);
    float wash=step(.51f,.13f,d+.19f*nn+.113f*n3+.17f*fine);
    float bloom=window(-8.f,1.4f,13.f,20.f,s)*sand;
    float grit=25.f*cross+15.f*drift+18.f*nn+21.f*n3+29.f*fine+12.f*n;
    grit+=18.f*straw+12.f*scab-9.f*channel-17.f*dull-9.f*chips;
    V clay=mix(V(174,151,124),V(184,164,135),sat(.49f+drift+.41f*broadleaf));
    clay=mix(clay,V(127,123,99),dull*.68f);
    clay=mix(clay,V(170,161,133),.74f*sand);
    clay=mix(clay,V(110,110,71),lichen*.68f);
    clay=mix(clay,V(127,124,91),.37f*shoots);
    clay=mix(clay,V(145,141,81),bloom*(.65f+.33f*shoots));
    clay=mix(clay,V(136,137,62),wash*(.62f+.21f*drift)*step(19.f,8.f,s));
    clay+=V(1,.97f,.93f)*grit;
    V clean=V(217,185,145)+V(1,.98f,.93f)*(17.f*cross+14.f*broadleaf+11.f*stone+7.f*straw);
    return mix(clay,clean,fan*(.75f+.13f*nn+.11f*stone)*step(-.6f,2.9f,d));
}
}
