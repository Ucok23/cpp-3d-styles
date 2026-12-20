#pragma once
#include "shot.hpp"
#include "fault.hpp"

// Bedding on the east face of the pass. The bed planes travel obliquely
// across the graded cut. Their outcrops therefore enter and leave the
// shoulder at different points along the drive.
namespace Stone {
inline float sway(float d,float s){
    return .31f*noise(s*.088f+d*.052f,87.f)+.19f*noise(s*.327f-d*.066f,41.f);
}
inline float field(float before,float x,float d,float s,float macro,float rough){
    float side=window(192.f,226.f,310.f,342.f,s)*step(1.02f,4.14f,d);
    if(side<=0)return before;
    float bench=sway(d,s);
    // A set of interbedded tilted slabs, cut by a narrow gully and two
    // open spurs. A shallow fold exposes the lower ends above the road.
    float dip=.555f+.066f*noise(s*.035f,d*.039f);
    float edge=window(237.f,255.f,284.f,305.f,s);
    float crown=window(262.f,278.f,310.f,323.f,s)*step(10.4f,21.1f,d);
    float wt=mix(.84f,.61f,edge);
    float fold=dip*d+wt+.34f*macro+.16f*rough;
    float point=s-.166f*d+bench;
    float stepA=step(7.f,21.f,d);
    float stepB=step(1.f,7.6f,d);
    fold+=stepB*(.42f*noise(.16f*d+.031f*s,.21f*s)+.73f*noise(s*.066f,d*.041f));
    fold+=stepA*(.72f+1.44f*noise(s*.054f+d*.011f,94.6f));
    fold+=stepB*window(248.f,251.f,256.f,266.f,point)*.67f;
    fold-=stepB*window(258.f,265.f,274.f,277.f,point)*1.38f;
    fold+=stepB*window(268.f,278.f,286.f,297.f,point)*.62f;
    fold-=stepA*window(284.f,292.f,295.f,303.f,point)*1.21f;
    fold+=stepA*window(298.f,303.f,308.f,317.f,point)*1.53f;
    fold+=crown*(1.15f+.35f*bench+.42f*noise(s*.22f,d*.11f));
    // Planar slip at the long jagged joints.
    float trace=point*.205f+.061f*d;
    float strike=frac(trace+.016f*rough);
    float foot=step(.067f,.121f,strike)-strike;
    float layer=frac(point*.487f-.006f*d+.033f*macro);
    float seam=step(.04f,.108f,layer)-layer;
    fold+=edge*stepB*(.32f*foot+.202f*seam+.09f*noise(.41f*x,s*.87f));
    // The split cedar roots stand on a broad dry ledge. The outer
    // strata end abruptly in dark splinters below the upstanding rock.
    float timber=window(229.7f,237.f,245.7f,252.f,s+.14f*d);
    float rift=window(252.f,258.f,272.f,280.f,s-.07f*d);
    float saddle=window(280.f,283.f,291.f,300.f,s+.18f*d);
    fold-=timber*step(8.7f,18.3f,d)*1.94f;
    fold-=rift*step(7.2f,19.f,d)*1.39f;
    fold+=.71f*saddle*step(3.2f,7.6f,d);
    float line=s+.127f*d+.36f*noise(s*.17f,d*.14f);
    float slot=window(251.4f,251.97f,252.37f,254.6f,line);
    slot+=window(262.8f,263.31f,264.1f,265.8f,line);
    slot+=window(276.6f,277.12f,277.52f,279.11f,line);
    fold-=slot*step(1.98f,7.16f,d)*step(28.5f,18.f,d)*1.13f;
    float crest=26.1f+4.21f*noise(s*.039f,d*.044f)+1.8f*stepA+4.7f*edge;
    fold-=max(0.f,d-crest)*1.24f;
    fold+=step(14.f,27.f,d)*(.57f*rough+1.61f*macro);
    float plate=mix(before,fold,side*step(44.f,34.f,d));
    return Fault::height(plate,d,s,macro,rough);
}
}
