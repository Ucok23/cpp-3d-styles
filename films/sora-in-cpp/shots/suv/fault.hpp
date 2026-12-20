#pragma once
#include "core.hpp"

// Four long fractures in a tilted sedimentary face. The same contours
// drive the displaced slope, the weathered edges and the exposed stone.
namespace Fault {
inline float reach(float s,float d){
    return window(208.f,229.f,302.f,326.f,s)*step(.89f,3.91f,d);
}
inline float wash(float d,float s){
    return .56f*noise(s*.083f,d*.11f)+.23f*noise(s*.25f,d*.36f)
        +.071f*noise(s*1.27f,d*.61f);
}
struct Cross {
    float bed=0,wear=0,face=0,rise=0;
    void fault(float z,float half,float span,float offset,float scale){
        float t=(z-offset)/half;
        float lower=step(-1.14f,-.57f,t),edge=step(.93f,.79f,t);
        float inside=lower*edge*span;
        float lip=step(-.77f,1.07f,t);
        inside*=1.f-.29f*(1.f-lip)*step(-.18f,.46f,wear);
        rise+=scale*inside*(.28f+.71f*t+.12f*wear);
        face+=span*window(.46f,.779f,.917f,1.05f,t);
        bed=max(bed,inside);
    }
    Cross(float d,float s){
        float w=wash(d,s)+.74f*noise(s*.126f,d*.09f);
        float r=s+w+d*.187f;
        float thin=step(1.01f,4.21f,d+w);
        wear=.73f*noise(.063f*d,r*1.91f)+.23f*noise(.43f*d,r*4.91f);
        float back=r+.066f*d+.14f*wear;
        fault(back,3.03f,window(1.17f,3.14f,8.3f,13.41f,d),250.7f,.58f);
        fault(back,4.11f,thin*step(21.f,11.61f,d),264.47f,.91f);
        fault(r-.011f*d,1.53f,thin*window(2.11f,3.72f,11.68f,16.4f,d),271.48f,.43f);
        float inside=window(5.11f,10.8f,20.43f,27.57f,d+1.31f*w);
        fault(r-.271f*d,4.81f,inside,288.03f,.87f);
        float crest=window(12.73f,16.4f,26.77f,34.86f,d);
        fault(r-.245f*d,2.24f,crest,301.33f,.51f);
        float gully=window(229.f,239.f,246.f,256.f,s+.07f*d);
        rise+=step(8.1f,17.f,d)*(.79f+.48f*w)*gully;
        float mantle=window(268.f,284.f,294.f,314.f,s);
        rise+=step(19.f,30.5f,d)*mantle*(3.09f+1.1f*noise(s*.123f,d*.096f));
        rise+=wear*.14f;
    }
};
inline float height(float original,float d,float s,float broad,float rough){
    float openness=reach(s,d);
    if(openness<.0001f)return original;
    Cross f(d,s);
    // A broad sloping apron rises from the bank, then falls away on
    // the far side. Smaller layers dip towards the lens in the ravine.
    float dip=.562f+.011f*noise(.041f*d,.028f*s);
    float slab=.78f+dip*d+.48f*broad+.131f*rough;
    float lip=window(221.f,226.f,230.f,237.f,s+.087f*d);
    slab+=lip*step(9.4f,15.2f,d)*2.63f;
    float hollow=window(275.f,282.f,291.f,298.f,s);
    slab-=step(4.6f,13.5f,d)*hollow*.56f;
    slab+=.16f*noise(s*.19f,d*.167f)+.42f*noise(s*.067f,d*.092f);
    float crown=30.34f+2.61f*noise(s*.064f,127.f);
    slab-=max(0.f,d-crown)*1.28f;
    float face=mix(original,slab+f.rise,openness*step(41.41f,32.61f,d));
    // A high fin rises behind the main exposure. The crest is older,
    // weathered back on the down-valley side and split by dry rills.
    float crack=wash(d,s);
    float crestS=s+.061f*d+1.04f*crack;
    float fin=window(237.f,273.f,299.f,325.f,crestS);
    float nose=window(272.f,282.f,294.f,306.f,crestS);
    float high=step(11.f,31.9f,d+.91f*crack);
    float gully=window(258.f,262.8f,264.4f,270.3f,crestS+.23f*d);
    float crownLip=step(38.7f,31.2f,d+1.31f*crack);
    float granite=4.91f+3.19f*nose+1.34f*noise(d*.21f,s*.096f)-2.19f*gully;
    face+=fin*granite*high*crownLip;
    float brash=window(261.f,278.f,298.f,315.f,s)*step(8.f,18.f,d);
    face+=brash*(.45f*crack+.161f*f.wear+.29f*rough);
    return face;
}
}
