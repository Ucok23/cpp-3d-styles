#pragma once
#include "canopy.hpp"
#include "sunspace.hpp"

// Light seen along the solar ray through a strip of tall conifers.
// Coordinates are the ray's intersection with the road, so the sunlight
// and penumbras move over the roof, box, wheels and plume at different times.
inline float clearing(float x,float s,float height=0){
    // The crown above the entrance is anchored at the new solar bearing.
    // Coordinates are transported at the canopy datum for all receivers.
    float ingress=window(9.57f,9.83f,11.17f,11.64f,road.elapsed(s));
    x+=.262f*ingress;
    s+=.713f*ingress;
    // The large fork throws a broad diagonal shadow. Its far end
    // reaches up the hillside while a thinner spur crosses the bonnet.
    float initial=road.elapsed(s);
    float forkSpan=window(14.23f,14.76f,15.39f,15.94f,initial);
    float spread=step(-.61f,-3.89f,x);
    float divergence=.16f+1.41f*spread+.24f*noise(x*1.4f,s*.52f);
    s-=divergence*forkSpan;
    float clock=road.elapsed(s);
    constexpr float edge[]={2.7f,2.1f,1.59f,1.47f,1.39f,1.37f,2.84f,2.76f,1.46f,
        .21f,-.52f,-.15f,.8f,.93f,.97f,1.03f,1.57f,1.39f,1.5f,1.58f,1.34f,1.66f,2.67f};
    float wav=.18f*noise(x*1.46f,s*.56f)+.079f*noise(x*4.3f,s*3.6f);
    float border=sample(edge,clock)+wav;
    if(x>.68f&&s>209.07f&&s<241.f){
        // A gap in the overhanging trunks exposes the disturbed
        // shoulder. Most of the fines leave the shadow a moment later.
        float crack=.042f*noise(6.17f*x,s*4.81f);
        float breakage=.269f*noise(.87f*x,s*.61f)+.182f*noise(x*2.62f+s*.61f,s*2.49f);
        float basin=window(209.07f,212.93f,235.23f,241.f,s+.41f*breakage)*step(.68f,1.27f,x);
        float projection=window(210.68f,213.47f,215.3f,221.12f,s)*.352f;
        float foot=2.381f+projection+.59f*wav+breakage+crack;
        border=mix(border,foot,basin);
    }
    float direct=step(border+.071f,border-.126f,x);
    float t=clock+.007f*x+.024f*noise(x*.66f,clock*1.86f)+.008f*noise(x*2.3f,clock*4.63f);
    float first=window(4.07f,4.243f,4.513f,4.691f,t)*step(-2.97f,-1.13f,x+.26f*wav);
    float gorge=window(8.57f,8.83f,11.14f,11.27f,t);
    float branch=window(12.33f,12.42f,12.56f,12.73f,t)*step(-2.63f,.34f,x);
    float twigs=.047f*noise(x*1.47f+s*.38f,s*.84f)+.014f*noise(x*4.47f,s*3.52f);
    float cut=window(14.758f,14.951f,15.049f,15.217f,t+twigs+.031f*min(x+1.2f,0.f));
    float span=t-.062f*(x+1.26f)+.019f*noise(x*.38f,s*.97f)+twigs;
    float last=window(18.027f,18.139f,18.268f,18.401f,span);
    float limb=step(.045f,.009f,fabsf(span-18.212f));
    float fingers=.09f*window(19.64f,19.73f,19.82f,19.88f,t+.012f*x+twigs);
    fingers*=step(-4.86f,-1.74f,x+.55f*noise(x,s));
    if(first+gorge+branch+cut+last+fingers>.001f){
        float w=step(-1.27f,-3.72f,x);
        float v=.62f*noise(x*.98f+s*.11f,s*.92f)+.31f*noise(x*2.17f,s*2.21f)+.21f*noise(x*4.64f,s*4.17f);
        float line=.51f*noise(x*.38f,s*.59f);
        float trunk=window(9.1f,9.72f,10.35f,11.31f,t);
        float canopy=first*.637f+cut*.84f+gorge*(1.04f-w*(.43f+.12f*trunk))
                    +last*(.502f-.089f*w)+.255f*fingers+.31f*branch;
        canopy+=limb*.116f;
        // Two clearings above the vehicle. The lower boughs still interrupt
        // the light near the far-side shoulder of the hairpin.
        if(gorge>0){
            float hole=window(9.34f,9.46f,9.52f,9.64f,t)+window(10.51f,10.59f,10.64f,10.78f,t);
            canopy-=hole*step(2.28f,.33f,fabsf(x+.64f))*.93f;
            float penumbra=step(.5f,-1.74f,x)*step(-5.5f,-2.7f,x);
            canopy-=.13f*penumbra;
            direct=max(direct,.95f*hole);
        }
        float irregular=v*(.37f+.71f*w)+line*w;
        irregular*=1.f-.37f*cut;
        irregular+=cut*(.32f*noise(x*1.4f,s*.82f)+.18f*noise(x*4.f,s*3.44f));
        irregular+=last*(.53f*noise(x*1.47f+s*.62f,s*1.15f)+.35f*noise(x*3.94f,s*2.89f));
        float value=canopy+irregular;
        if(fingers>0)value-=.29f*step(-3.56f,-1.37f,x);
        float dapple=step(.665f,.314f,value);
        float shade=step(.041f,.52f,first+gorge+branch+cut+last+fingers);
        if(cut>0)dapple=mix(dapple,step(.88f,.07f,value),.69f);
        direct*=mix(1.f,dapple,shade);
    }
    float shade=boughs(x,s);
    if(clock<6.f)shade*=step(-3.31f,-2.04f,x);
    float open=step(.44f,1.78f,height);
    shade*=1.f-window(19.39f,19.57f,20.32f,20.49f,clock)*(.021f+.957f*open);
    float spur=window(17.97f,18.26f,18.45f,18.69f,clock);
    shade*=1.f-.411f*spur*step(.39f,1.94f,height)*step(18.33f,18.46f,clock);
    shade*=1.f-.47f*window(19.48f,19.66f,20.14f,20.28f,clock)*step(-1.79f,-2.91f,x);
    float world=sunSpace.atDatum(x,s,height);
    // The tall upper stand is thinned at each of the two clearings.
    float local=step(-2.39f,1.19f,x);
    float canopy=1.f-.973f*shade;
    float gap=window(8.38f,8.97f,11.13f,11.46f,clock);
    float tolerance=.086f+.37f*gap+.116f*local;
    tolerance+=step(51.f,36.f,s)*step(.55f,2.61f,x)*.66f;
    float answer=direct*canopy*mix(1.f,world,tolerance);
    if(clock>9.63f&&clock<11.41f){
        // The gaps between needle sprays project onto the common solar
        // plane. The flashes reach the rack, rear door and dust in turn.
        float low=step(1.81f,.091f,height);
        float brokenLight=.47f*noise(x*1.44f,s*1.78f)+.39f*noise(x*4.04f,s*3.79f);
        float slit=x+.17f*noise(s*1.51f,x*1.19f)+.071f*noise(x*4.68f,s*2.83f)+low*brokenLight;
        float u=s+.096f*noise(s*1.34f,x*1.83f)+.057f*noise(s*3.15f,x*3.76f)+low*.26f*brokenLight;
        auto aperture=[&](float a,float timing,float width,float depth,float rake){
            float d=slit-a;
            float along=u-road.distance(timing)+rake*d;
            float radial=sq(d/width)+sq(along/depth);
            return step(1.35f,.319f,radial);
        };
        float beam=aperture(-1.49f,9.978f,.74f,.411f,.151f)*.75f;
        beam=max(beam,aperture(-.71f,9.973f,.591f,.29f,-.219f)*.84f);
        beam=max(beam,aperture(-.91f,10.108f,1.31f,.49f,.21f)*.92f);
        beam=max(beam,aperture(-1.74f,10.326f,.91f,.508f,-.27f)*.78f);
        beam=max(beam,aperture(-.89f,10.33f,.51f,.611f,-.49f)*.72f);
        beam=max(beam,aperture(-1.391f,10.642f,1.36f,1.59f,.236f));
        beam=max(beam,aperture(-.52f,10.735f,.53f,.427f,.16f)*.87f);
        beam=max(beam,aperture(-1.12f,10.777f,.62f,.43f,-.24f)*.83f);
        beam=max(beam,aperture(-1.24f,10.382f,.29f,.41f,-.38f)*.49f);
        float edge=window(9.73f,9.93f,10.81f,11.167f,clock);
        float shelter=step(-.92f,-2.09f,x);
        float fork=noise(x*1.57f-s*.71f,s*1.371f)+.49f*noise(x*3.11f,s*3.74f);
        float broken=step(-.37f,.47f,fork+.27f*noise(x*6.15f,s*5.18f));
        float outer=edge*step(-1.57f,-3.24f,x);
        answer=mix(answer,sat(.14f+.73f*broken+.24f*answer),outer*.84f);
        beam*=1.f-low*(.39f+.39f*step(-.22f,.37f,brokenLight));
        answer=max(answer,beam*(.82f+.19f*shelter)*(.877f+.123f*world));
        answer=max(answer,window(11.138f,11.183f,11.319f,11.396f,clock+.018f*fork)*step(1.57f,.1f,x)*(.89f+.11f*world));
    }
    // The last two crowns narrow to crossing twigs. The silhouette is
    // wide out on the shoulder and narrow between the two lower limbs.
    if(clock>14.56f&&clock<15.54f){
        float span=clock+.028f*min(x+1.56f,0.f)+.009f*noise(x*2.26f,s*1.59f);
        float gaps=window(15.163f,15.229f,15.378f,15.525f,span);
        answer=mix(answer,1.f,gaps*step(1.17f,.6f,x));
        float fork=window(14.805f,14.888f,14.964f,15.137f,span);
        answer*=1.f-.79f*fork*step(-.71f,-1.32f,x);
        float crown=window(14.65f,14.79f,14.913f,14.99f,span);
        float tip=step(-.73f,-.31f,x)*step(.36f,-.11f,x);
        float glimmer=step(-.19f,.217f,noise(s*1.14f,x*1.49f)+.39f*noise(x*3.17f,s*3.74f));
        answer=max(answer,(.17f+.74f*glimmer)*tip*crown);
        float overhead=window(14.887f,14.967f,15.162f,15.271f,span)*step(-1.16f,-1.94f,x);
        float needles=step(.16f,.57f,noise(x*.74f,s*.56f)+.42f*noise(x*2.9f,s*2.76f));
        answer*=1.f-overhead*(.94f-.39f*needles);
    }
    if(clock>17.66f&&clock<18.63f){
        float span=clock-.072f*(x+1.51f);
        float ripple=.011f*noise(x*2.04f,s*1.77f)+.019f*noise(x*1.18f,s*.66f);
        float decay=step(-.67f,-1.26f,x);
        float edge=.041f*step(-2.18f,-3.1f,x);
        float shoulder=window(18.067f-edge,18.178f-edge,18.248f+edge,18.301f+edge,span+ripple);
        float lace=step(-1.89f,-3.03f,x);
        float breakage=step(-.023f,.36f,noise(x*1.21f,s*.87f)+.517f*noise(x*3.26f,s*1.94f));
        shoulder*=1.f-.73f*lace*breakage;
        float halo=window(17.66f,17.87f,18.43f,18.63f,clock);
        answer=mix(answer,1.f,(1.f-shoulder)*decay*halo);
    }
    if(clock>10.72f&&clock<11.38f){
        float width=step(-1.81f,-4.13f,x);
        float core=window(10.72f,10.93f,11.16f,11.35f,clock);
        float wind=noise(s*1.14f,x*1.62f)+.41f*noise(s*2.57f,x*2.11f);
        float patch=step(-.34f,.23f,wind+.41f*noise(s*.47f,x*.68f));
        float open=step(10.84f,11.23f,clock-.067f*wind);
        answer=mix(answer,.16f+.67f*patch+.12f*open,core*width*.71f);
        float right=step(-2.89f,-1.5f,x);
        float fringe=step(11.063f,11.231f,clock+.08f*wind-.086f*(x+2.19f));
        answer*=1.f-right*step(1.8f,.12f,height)*(1.f-fringe)*.86f*step(10.72f,10.79f,clock);
    }
    if(clock>11.11f&&clock<11.93f){
        float blaze=window(11.11f,11.246f,11.62f,11.93f,clock+.039f*wav);
        answer=max(answer,blaze*step(1.09f,.38f,x)*(.789f+.211f*world));
    }
    if(initial>12.18f&&initial<12.93f){
        float gap=window(12.18f,12.32f,12.73f,12.93f,initial);
        answer=mix(answer,1.f,gap*step(-2.14f,-1.36f,x)*step(.62f,1.41f,height));
    }
    if(initial>14.34f&&initial<15.72f){
        float shadow=window(14.34f,14.65f,15.12f,15.49f,initial);
        float twigs=.45f*noise(x*.94f,s*1.15f)+.29f*noise(x*2.47f,s*2.51f);
        float edge=step(-2.21f,-3.03f,x+.39f*twigs);
        float stripe=window(14.61f,14.82f,15.224f,15.32f,initial+.059f*twigs);
        answer*=1.f-.91f*shadow*edge*stripe;
        float low=step(1.53f,.34f,height);
        float rise=window(15.11f,15.21f,15.31f,15.47f,initial+.034f*twigs);
        answer*=1.f-.82f*rise*low*step(-1.91f,-.21f,x);
    }
    return answer;
}
