#pragma once
#include "math.hpp"
#include "swell.hpp"

namespace wake {
// An unevenly timed parade of hand-blocked helm poses. The first three
// columns use the exposure number, centerline and deck sightline in the
// orthographic finder. Angles are heading, heel and trim, followed by the
// projected scales along length, beam, mast and the waterline draft.
constexpr float blackHelm[][10]={
 {  0,221.8,155.5, 49.2, .50, -3.7,.982,.942,.893,37},
 { 20,232.4,179.4, 44.8,1.4, -.6,1.040,.966,.932,42},
 { 45,242.8,199.3, 39.3,1.1,1.5,1.084,.991,.952,49},
 { 67,245.0,201.8, 35.3, .3, .7,1.103,1.01,.989,50},
 { 90,243.8,196.2, 30.8,-1.9,-1,1.105,1.018,1.006,49},
 {119,233.3,184.4, 28.1,-4.1,-1.2,1.105,1.030,1.011,47},
 {145,208.2,181.0, 30.5,-2,1,1.098,1.038,1.010,48},
 {169,190.5,178.3, 32.6,-.8,.8,1.076,1.044,1.002,49},
 {190,177.3,174.4, 35.6,-1.4,-1.9,1.045,1.049,.999,50},
 {210,162.7,168.2, 41.2,-1.5,-5.5,1.009,1.054,.997,46},
 {230,151.3,164.6, 47.8,-1.3,-9,.978,1.05,.987,42},
 {250,141.5,168.6, 56.3,-.2,-11.3,.957,1.037,.973,39},
 {270,128.5,182.3, 66.4,-.4,-11.6,.949,1.023,.959,34},
 {290,117.1,188.9, 76,-1.4,-2.9,.964,1.013,.962,49},
 {308,109.2,195.3, 78.9,-3.5,2.9,.984,1.006,.977,64},
 {330,105.1,190.7, 86.3,-1.6,-.3,.987,.999,.985,53},
 {350,99.3,176.8, 99.6,2.3,-4.7,.982,.996,.985,48},
 {370,87.4,158.1,112.1,6.9,-5.3,.978,.994,.973,46},
 {390,90.1,135.4,120.8,10.4,-2.8,.976,.991,.968,44},
 {410,110.5,110.6,128,13,-.8,.968,.984,.967,43},
 {430,152.6,92.6,132.9,15.7,-.8,.947,.975,.968,39},
 {449,207.1,86,134.6,16.6,-.5,.92,.965,.968,37}
};
template<size_t N,size_t M> inline std::array<float,M-1> interpolate(const float (&p)[N][M],float t){
 int i=0;while(i+2<int(N)&&p[i+1][0]<t)++i;
 auto a=p[max(i-1,0)],b=p[i],c=p[i+1],d=p[min(i+2,int(N)-1)];
 float h=c[0]-b[0],f=clamp((t-b[0])/h);
 std::array<float,M-1> out;
 for(int j=1;j<int(M);j++){
  float m=(c[j]-a[j])/(c[0]-a[0]),n=(d[j]-b[j])/(d[0]-b[0]);
  out[j-1]=mix(b[j],c[j],smooth(f))+f*(1-f)*h*(m*(1-f)-n*f);
 }
 return out;
}
// The brig first swings across the far side of the cup and then pivots
// towards the camera. The final parameter is its bowsprit elevation.
constexpr float silverHelm[][10]={
 {  0,508.0,189.4,-107.7,3.8,-3.3,1.130,1.005,0.992,54.4},
 { 15,490.2,172.6,-115.0,2.1,0.4,1.134,1.011,0.986,55.4},
 { 30,470.3,157.8,-124.8,-0.0,2.1,1.132,1.018,0.973,56.7},
 { 45,444.0,141.2,-135.5,-2.0,2.9,1.119,1.017,0.950,52.3},
 { 60,411.2,124.5,-144.2,-3.3,1.9,1.092,1.012,0.922,42.9},
 { 75,376.8,107.2,-150.7,-4.7,-2.9,1.039,0.986,0.906,38.5},
 { 90,346.5,90.5,-143.4,-4.3,-7.6,0.971,0.940,0.903,37.0},
 {105,324.9,78.7,-126.3,-3.1,-12.2,0.919,0.900,0.910,37.0},
 {120,316.3,77.2,-107.7,0.2,-13.7,0.898,0.879,0.907,37.9},
 {132,315.8,79.8,-96.1,2.8,-14.1,0.892,0.878,0.901,39.4},
 {144,325.9,84.5,-91.1,4.1,-14.4,0.889,0.873,0.894,41.9},
 {159,342.0,92.6,-87.8,3.9,-15.4,0.887,0.849,0.888,45.8},
 {173,356.3,103.8,-87.6,2.4,-17.5,0.885,0.826,0.887,50.6},
 {190,370.2,120.9,-92.8,-0.3,-21.5,0.887,0.813,0.890,59.4},
 {205,378.4,138.2,-104.8,-2.4,-21.5,0.894,0.838,0.903,71.5},
 {220,395.3,147.5,-113.3,-1.6,-21.5,0.905,0.902,0.933,84.3},
 {236,414.6,159.9,-130.6,-1.8,-20.3,0.927,0.991,0.956,88.7},
 {245,424.8,166.4,-138.9,-2.1,-19.8,0.942,1.029,0.964,89.3},
 {260,440.8,176.3,-151.6,-2.7,-19.3,0.978,1.062,0.972,89.2},
 {275,449.8,182.1,-161.3,-3.3,-19.3,1.010,1.061,0.981,90.3},
 {292,451.8,186.3,-169.2,-2.0,-18.8,1.035,1.034,0.986,91.9},
 {308,447.0,191.7,-173.4,0.3,-18.3,1.054,1.003,0.981,92.7},
 {320,442.9,198.1,-174.8,2.6,-18.3,1.066,0.984,0.981,94.7},
 {335,436.1,206.4,-175.0,5.0,-18.6,1.066,0.968,0.985,97.7},
 {350,428.2,214.2,-174.3,6.0,-18.4,1.053,0.958,0.989,100.1},
 {365,416.2,220.7,-174.0,6.7,-17.1,1.027,0.949,0.989,99.8},
 {378,401.3,227.1,-175.4,7.3,-14.7,0.979,0.942,0.988,99.1},
 {390,386.0,233.3,-179.5,8.1,-11.4,0.916,0.934,0.988,98.1},
 {405,367.9,240.0,-187.7,10.4,-6.4,0.857,0.923,0.988,97.8},
 {418,348.3,246.5,-194.5,13.9,-2.7,0.826,0.913,0.984,96.7},
 {430,327.9,249.5,-197.8,17.6,-1.1,0.836,0.908,0.986,96.5},
 {441,307.0,251.4,-199.2,20.7,-0.3,0.872,0.906,0.992,94.8},
 {449,290.9,252.9,-198.7,23.0,-0.4,0.906,0.905,0.997,94.4},
};
struct Pose {
 bool silver;
 float t,x,y,heading,heel,trim,scale,length,tall,blur,deck,sprit;
 V origin,X,Y,Z; // ship's basis in global space (X points forward)
 Pose(bool second,float time):silver(second),t(time){
  auto k=second?interpolate(silverHelm,t*30):interpolate(blackHelm,t*30);
  x=k[0]; y=k[1]; heading=k[2]*rad; heel=k[3]*rad; trim=k[4]*rad;
  scale=k[6];length=k[5]/scale;tall=k[7]/scale;
  // Follow the original crossing. The bow rises over each wave before
  // the stern follows. A little counter-roll keeps the masts in motion.
  if(silver){
   // The turn starts at the transom. The stern swings to starboard
   // behind the red course before the rig comes end-on to the lens.
   float rounding=step(2.91f,4.11f,t)*step(5.31f,4.46f,t);
   float glide=step(4.16f,5.56f,t)*step(7.43f,6.64f,t);
   float broadside=step(7.3f,8.46f,t)*step(13.92f,12.25f,t);
   float sternDrop=step(9.18f,11.86f,t)*step(13.82f,12.91f,t);
   heading+=rad*(-10.76f*rounding+1.96f*glide);
   heel+=rad*(2.54f*broadside+4.16f*sternDrop);
   trim+=rad*(-1.94f*broadside+.96f*sternDrop);
   y+=3.36f*sternDrop;
   x-=9.6f*rounding+4.4f*glide;
   y-=3.1f*rounding+2.05f*glide;
   sprit=k[8];
   deck=track({{0,33},{.78f,29},{1.68f,25},{2.32f,22},{3.2f,25},{3.9f,32},
     {4.86f,31},{5.79f,32},{6.28f,32},{6.95f,26},{7.63f,24},{8.1f,23},
     {8.8f,15},{9.62f,15},{10.43f,15},{11.56f,21},{12.34f,20},
     {13.12f,17},{13.63f,16},{14.26f,22},{15,23}},t);
   // Lower the afterbody into its foam. The stem and lower galleries
   // skim the white water as she crosses the trailing outwash.
   deck-=5.68f*rounding+3.66f*glide+7.1f*broadside;
   blur=track({{0,.29f},{1.1f,.34f},{2.1f,.57f},{2.9f,.55f},{3.76f,.38f},
     {4.5f,.43f},{5.4f,.36f},{6.31f,.22f},{7.1f,.14f},{8.28f,.093f},
     {9.44f,.076f},{11.63f,.061f},{15,.068f}},t);
   heel+=rad*(.19f*sinf(4.1f*t+.17f)+.47f*bell((t-6.52f)/.31f));
   y+=.27f*sinf(t*3.9f+.91f);
  }else{
   // The leading crest lifts the bow, followed by a smaller opposing roll.
   heel+=rad*(.27f*sinf(t*4.1f)-1.17f*bell((t-2.56f)/.31f)+.91f*bell((t-3.36f)/.41f));
   trim+=rad*(.23f*sinf(t*3.16f)+.35f*bell((t-1.94f)/.47f));
   y+=.41f*sinf(t*3.62f);
   float headOn=step(8.43f,9.57f,t)*step(13.31f,11.81f,t);
   float righting=step(10.64f,11.92f,t)*step(13.18f,12.61f,t);
   heading-=rad*2.6f*righting;
   heel+=rad*(.56f*headOn+2.16f*righting);
   sprit=44;deck=k[8]-5.17f*headOn-4.16f*righting;
   deck+=6.7f*step(5.4f,7.1f,t)*step(9.1f,7.6f,t)+4.2f*bell((t-5.57f)/.77f);
   blur=track({{0,.18f},{2,.13f},{4,.12f},{6,.14f},{8,.12f},{11,.12f},{12.9f,.23f},{13.5f,.4f},{14.4f,.84f},{15,1.21f}},t);
  }
  if(t>6.43f&&t<12.34f){
   // Leading and trailing pressure under the keel from the same
   // folding surface used to shade and occlude it. Sample a lagged
   // section for the stern and a second, slower component for settling.
   float along=scale*length*(silver?59.f:83.f);
   float dx=cosf(heading)*along,dz=sinf(heading)*along*se;
   float d=y+ce*deck;
   auto under=[&](float k,float delay){
    return Crest(x+k*dx,t-delay).pressure(d+k*dz);
   };
   float bow=under(1,.034f),stern=under(-1,.087f);
   float after=under(1,.273f)+under(-1,.318f);
   float rise=(bow+stern)*.057f-.031f*after;
   float balance=clamp((stern-bow)*.0181f,-2.31f,2.31f);
   deck+=rise;
   y-=ce*rise;
   heel+=rad*balance*cosf(heading);
   trim+=rad*balance*sinf(heading);
  }
  origin={x,deck,(y+ce*deck)/se};
  auto basis=[&](V p){return rotX(rotZ(rotY(p,heading),-heel),trim);};
  X=basis({1,0,0});Y=basis({0,1,0});Z=basis({0,0,1});
 }
 V vec(V p) const{return (X*(p.x*length)+Y*(p.y*tall)+Z*p.z)*scale;}
 V toWorld(V p) const{return origin+vec(p);}
 V toLocal(V p) const{
  V d=(p-origin)/scale;return {dot(d,X)/length,dot(d,Y)/tall,dot(d,Z)};
 }
};
struct Stage {
 float t;
 Pose A,B;
 float zoom;
 Stage(float time,int width):t(time),A(false,t),B(true,t),zoom(width/sw){}
};
} // wake
