#pragma once
#include "math.hpp"

namespace wake {
// One cross section of the second moving crest. A fast fold peels to
// the left. The slower return wave along the far side of the rim rises
// against the little brig. At their intersection a pointed tongue
// pinches off. Each section has a common envelope, with pressure reaching
// the vessel slightly earlier than the crest itself.
struct Crest {
 float z=301,amplitude=0,span=26,satellite=0,cut=0;
 Crest(float x,float t) {
  float f=t*30;
  if(f<194||f>359)return;
  float lull=step(194,223,f)*step(359,316,f);
  float walk=step(238,257,f);
  float returning=step(253,271,f);
  float torn=step(245,257,f)*step(273,258,f);
  float edge=waveNoise(.021f*x+.82f*t,-.42f*t);
  float curl=waveNoise(.043f*x+.63f*t,1.02f*t);
  float stain=waveNoise(.011f*x-.31f*t,1.4f*t);
  float fiber=waveNoise(.132f*x+3.1f*t,-.86f*t);
  float shred=2.36f*edge+2.18f*curl+1.04f*fiber;
  z=299.6f+6.2f*stain+2.4f*edge+13.f*returning+3.f*step(185,497,x);
  span=23.4f+3.1f*edge+2.3f*curl+4.6f*returning;
  // The low part of the face, covered by a film of coffee. Express
  // the height in units of the free surface before the viewing transform.
  float drift=track({{195,10},{210,14},{221,36},{230,58},{239,68},{248,73},
                    {257,62},{264,61},{276,76},{283,63},{295,36},{314,19},{326,0}},f);
  float spread=step(3,147,x+14*stain)*step(592,488,x);
  float surface=drift*spread*(.92f+.11f*stain+.062f*edge)*lull;
  // Narrow central jet. The peak briefly stands clear of the paired
  // lobes and the liquid drains down a slightly darker central strand.
  float center=track({{217,325},{223,306},{227,289},{235,278},{242,278},
                 {250,276},{257,278},{267,283}},f);
  float peak=track({{217,329},{222,269},{227,208},{235,186},{242,173},
                 {249,166},{253,168},{257,193},{262,236},{267,286},{277,352}},f);
  float width=track({{217,26},{227,63},{235,93},{242,83},{246,65},{250,33},
                 {253,13},{258,7},{264,3.4f},{272,1.2f}},f);
  float side=x-center+2.61f*edge+1.27f*stain+1.4f*curl;
  float k=side/max(2.6f,width);
  float close=bell(k);
  float head=.57f*close+.43f*bell(k*(2.08f+1.76f*walk));
  float tip=max(0.f,(z-peak-1.4f+shred)/ce);
  surface+=head*max(0.f,tip-surface);
  cut=torn*close;
  // Port lobe backs away from the jet. The soft thick cap gets pushed
  // towards the lens first, then drains into the dark underside.
  float west=track({{222,245},{231,201},{239,165},{245,132},{250,115},
                {257,84},{265,53},{272,28},{281,-8},{291,-78},{298,-116}},f);
  float brow=track({{222,341},{230,269},{236,213},{242,197},{250,182},
                 {257,175},{265,171},{271,185},{279,211},{292,247},{305,332}},f);
  float run=track({{222,36},{237,79},{250,91},{261,93},{278,86},{296,95}},f);
  float q=(x-west+6*edge+3*curl)/run;
  float hill=.72f*bell(q)+.19f*bell(q*1.62f)+.32f*bell((q+.86f)*1.61f);
  float h=max(0.f,(z-brow+shred)/ce);
  surface+=hill*max(0.f,h-surface);
  // The tall side advances under the stern. The peak breaks into smaller
  // curls which shade one another as they run towards the center.
  float high=track({{194,0},{215,23},{224,61},{232,93},{241,125},{245,139},
                 {253,159},{257,177},{268,177},{277,169},{287,164},{296,152},
                 {305,129},{320,85},{335,63},{350,23},{359,0}},f);
  float reach=track({{194,129},{220,190},{232,158},{246,171},{254,182},
                  {269,201},{284,169},{296,164},{324,163},{350,61}},f);
  float driftX=track({{202,634},{226,581},{237,553},{249,544},{257,551},
                  {265,569},{277,577},{289,591},{311,579},{352,565}},f);
  float r=(x-driftX-4.1f*edge-2.7f*curl)/reach;
  float starboard=high*bell(r)*(1+.049f*stain+.034f*edge+.021f*fiber);
  float shoulder=step(242,252,f)*step(317,296,f);
  float reachX=track({{248,341},{259,389},{271,392},{281,391},{290,382},{306,405},{317,436}},f);
  float swell=bell((x-reachX-2.7f*edge)/(52+12*stain));
  float weight=track({{242,94},{252,103},{263,94},{279,119},{287,117},{296,94},{311,72},{317,46}},f);
  starboard+=max(0.f,weight-starboard)*shoulder*swell;
  float overtaking=step(241,252,f)*step(278,264,f);
  float inside=bell((x-467-28.f*returning+6.1f*curl)/67.f);
  starboard+=9.1f*overtaking*inside;
  starboard+=step(262,281,f)*step(307,288,f)*bell((x-300-1.18f*(f-278))/112)*33;
  float joint=step(-19,14,starboard-surface);
  amplitude=mix(surface,starboard,joint)+2.6f*lull*joint*(1-joint);
  amplitude=max(amplitude,0.f);
  // Shelter on the front of the crest throws up a low separate patch.
  float rise=step(238,254,f)*step(280,265,f);
  satellite=rise*(81.f+4.1f*edge+3.6f*stain)*bell((x-214+17.f*stain+8*curl)/105);
 }
 float pressure(float v)const{
  return amplitude*bell((v-z)/(span*2.36f));
 }
};
} // namespace wake
