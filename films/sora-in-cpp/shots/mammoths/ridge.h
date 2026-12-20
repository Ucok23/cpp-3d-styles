#pragma once
#include "alpine.h"

// Relief from interlocking spurs in a hanging valley. Axes are in the
// camera's local frame at 2.55 km, where a metre projects to about one
// pixel. Positive relief comes towards us. Each buttress has a watershed,
// a steeper sun-facing escarpment and a broader shadowed back slope.
namespace Ridge {
 struct Spur {
   float high,low,crest,foot,reach,shoulder,relief,front;
 };
 // Narrow gullies cut into the fractured rock, catching deep windblown
 // snow where the material lies below the exposed ribs.
 struct Channel {float x0,y0,x1,y1,w0,w1,bend,depth;};
 struct Chute {float depth,fill;};
 inline Chute gully(float x,float y){
   constexpr Channel lines[]={
     {51,106,87,248,31,13,-29,32}, {109,166,89,235,5,26,5,12},
     {185,116,113,265,14,26,26,36}, {249,129,179,178,5,10,-12,19},
     {237,165,179,232,17,6,-19,18}, {311,148,266,283,4,17,19,41},
     {388,171,322,248,13,8,11,21}, {411,217,355,299,6,19,-4,31},
     {509,246,457,335,13,9,6,19}, {581,284,536,348,7,19,-17,15},
     {644,298,606,393,17,24,13,33},{695,326,659,398,5,9,-2,13}
   };
   if(x>706||y>432)return {};
   float chip=2.72f*ns(x*.074f,y*.036f,47)+1.04f*ns(x*.19f,y*.171f,78);
   float depth=0,snow=0;
   for(auto& c:lines){
     if(x<min(c.x0,c.x1)-68||x>max(c.x0,c.x1)+68)continue;
     if(y<c.y0-11||y>c.y1+7)continue;
     float t=sat((y-c.y0)/(c.y1-c.y0));
     float axis=lerp(c.x0,c.x1,t)+4*t*(1-t)*c.bend;
     float radius=lerp(c.w0,c.w1,t);
     float dx=(x-axis+chip)/radius;
     float base=step(c.y0-11,c.y0+17,y)*step(c.y1+7,c.y1-12,y);
     float carve=gauss(dx)*base;
     depth=max(depth,c.depth*carve);
     snow=max(snow,carve);
   }
   return {depth,snow};
 }
 // Intersecting joints divide the larger beds into angular rock blocks.
 // Populate a local cell and its neighbours with tilted prisms, then take
 // the exposed face closest to the observer. Each prism fractures on its
 // own bedding plane and sheds a tapering skirt of smaller blocks below.
 inline float outcrops(float x,float y,int seed){
   int u=(int)floorf(x),v=(int)floorf(y);
   float height=-.27f;
   for(int j=v-1;j<=v+1;j++)for(int i=u-1;i<=u+1;i++){
      float x0=x-(i+.11f+.781f*rand2(i,j,seed));
      float y0=y-(j+.141f+.712f*rand2(i,j,seed+51));
      if(abs(x0)>1.17f||abs(y0)>.98f)continue;
      float a=rand2(i,j,seed+893),b=rand2(i,j,seed+342);
      float slope=.91f-.52f*a;
      float h=y0-x0*(.471f*b-.135f);
      float t=x0-h*(.724f*a-.186f);
      float top=.776f+1.271f*h-.49f*t;
      float lower=.748f-2.43f*h-.139f*t;
      float sides=.756f-abs(t)*(.837f+.413f*b)+.237f*t-.17f*h;
      float notch=.376f+.63f*(a-.41f)+.813f*t-1.015f*h;
      height=max(height,slope*min(min(top,lower),min(sides,notch)));
   }
   return height;
 }
 inline float altitude(float x,float y,float roof,float line){
   constexpr Spur spurs[]={
    {39,226,-94,31,84,61,102,.597f}, {102,264,-17,61,27,51,79,.46f},
    {82,208,110,159,79,81,109,.491f}, {91,136,121,145,21,25,31,.51f},
    {136,231,93,120,21,49,60,.92f}, {104,183,213,248,72,63,86,.71f},
    {134,299,224,271,27,74,101,.643f}, {144,318,232,245,7,123,151,.257f},
    {212,281,162,185,15,78,61,.76f}, {102,223,245,312,47,96,106,.726f},
    {112,258,286,364,41,93,77,.84f}, {156,319,307,381,37,65,111,.55f},
    {164,359,338,462,10,123,142,.394f}, {162,236,387,435,44,65,65,.71f},
    {192,288,418,459,22,49,91,.62f}, {186,353,450,516,47,69,78,.56f},
    {222,397,491,602,6,112,116,.406f}, {246,353,525,598,31,87,69,.69f},
    {271,424,636,687,51,58,105,.65f}, {285,457,699,802,52,91,87,.39f},
    {330,490,796,914,127,103,89,.78f}, {340,511,944,1056,87,114,102,.62f},
    {395,537,1097,1194,98,82,99,.712f}, {416,620,1139,1369,29,196,108,.39f}
   };
   float warp=9.1f*fb(x*.0291f,y*.0217f,5,.523f,148)+1.27f*ns(x*.193f,y*.18f,53);
   float cut=5.23f*fb(x*.021f,y*.019f,4,.56f,41)+.71f*ns(x*.23f,y*.24f,95);
   float ax=x+warp+8.4f*ns(x/48.f,y/22.f,91),ay=y+cut;
   float bulk=0,support=0;
   for(const auto &r:spurs){
     if(ay<r.high-16||ay>r.low+35||ax<min(r.crest,r.foot)-174||ax>max(r.crest,r.foot)+142)continue;
     float t=sat((ay-r.high)/(r.low-r.high));
     float middle=lerp(r.crest,r.foot,t)+.019f*sin(t*5.87f)*(r.low-r.high);
     float width=lerp(r.reach,r.shoulder,powf(t,.678f));
     float u=(ax-middle)/(width*(ax>middle?r.front:1.f));
     if(abs(u)>1.27f)continue;
     float mass=sat(1-.86f*abs(u));
     float lip=step(r.high-16,r.high+.12f*(r.low-r.high),ay);
     float base=step(r.low+38,r.low-19,ay);
     float relief=r.relief*(.48f+.52f*t)*mass*lip*base;
     support+=relief;
     bulk=max(relief,bulk);
   }
   float relief=.384f*bulk+.063f*support;
   // Smaller block faces break off the main watersheds. Slabs have a
   // steep front, a gentler lee face and a chipped, tilted upper shelf.
   struct Shelf {float x,y,width,rise,depth,tilt,taper,down;};
   constexpr Shelf shelves[]={
     {12,159,39,72,24,-.27f,1.24f,.36f},{91,157,64,51,23,.18f,.93f,.63f},
     {133,106,28,63,29,.196f,.93f,.85f},{126,137,51,35,21,.32f,1.13f,.46f},
     {156,167,38,28,15,.26f,1.51f,.41f},{107,188,63,33,14,.17f,1.27f,.19f},
     {153,211,54,58,26,-.227f,.84f,.44f},{193,243,61,54,25,-.13f,1.26f,.44f},
     {244,133,36,54,19,.34f,1.13f,.65f},{249,170,68,38,31,.279f,.741f,.39f},
     {270,193,62,36,23,.29f,1.31f,.53f},{281,261,56,58,19,-.11f,1.46f,.46f},
     {310,197,39,93,29,.46f,.97f,.19f},{339,227,44,54,27,.46f,.83f,.63f},
     {382,264,29,73,28,.364f,1.23f,.15f},{401,317,53,43,36,.153f,.97f,.29f},
     {439,231,39,54,19,.17f,1.14f,.73f},{455,263,46,41,16,.53f,.77f,.39f},
     {503,282,54,51,24,.42f,1.29f,.48f},{565,328,52,44,32,.23f,1.41f,.49f}
   };
   float rock=0;
   if(x<708)for(auto s:shelves){
      float dx=ax-s.x;
      if(abs(dx)>2*s.width)continue;
      float dy=ay-s.y-s.tilt*dx;
      float t=dy/s.rise;
      if(t<-.089f||t>1.16f)continue;
      float u=(dx-s.down*dy)/(s.width*lerp(1.f,s.taper,t));
      float ramp=sat(min(1.f-.86f*abs(u),min((t+.06f)*4.283f,(1.126f-t)*1.691f)));
      rock=max(rock,ramp*s.depth);
   }
   relief+=rock*.924f;
   // Tilted sedimentary beds. The wind erodes soft seams between harder
   // horizontal shelves, leaving space to accumulate disconnected snow bands.
   float dip=.171f+.142f*ns(x*.006f,1);
   float seam=y-dip*x-.163f*relief+cut*.87f;
   float blocks=fb(ax*.063f,seam*.039f,4,.503f,28);
   float fracture=fb((ax+ay*.47f)*.078f,(ay-.51f*ax)*.019f,4,.54f,71);
   float strata=fb(x*.034f,seam*.139f,4,.499f,7)+.32f*ns(x*.14f,seam*.418f);
   float scar=ns(x*.013f,seam*.084f,52);
   float valleys=fb(ax*.026f,ay*.031f,3,.627f,12);
   float angular=.691f*blocks-.533f*abs(fracture)-.813f*strata+.569f*scar+.836f*valleys;
   float rind=step(.079f,.59f,(y-roof)/max(22.f,line-roof));
   float rough=.846f+.32f*ns(ax*.011f,ay*.009f,82);
   float talus=step(line-7,line+82,y);
   Chute channel=gully(x,y);
   float strataY=y-.147f*x+.413f*cut+.186f*relief-.096f*x*ns(x*.004f,y*.003f);
   float jointX=x-.273f*strataY+.438f*warp;
   float fractured=outcrops(jointX/34.f,strataY/24.f,331)*21.8f+
                   outcrops((jointX+.71f*strataY)/13.9f,(strataY-.13f*jointX)/8.4f,211)*6.14f;
   float erosion=(1-.649f*talus)*(1-.739f*channel.fill);
   relief+=fractured*erosion*(.732f+.39f*step(0.f,36.f,y-roof));
   return 2550.f-(y-103)*.598f-relief+.821f*channel.depth-(angular*(4.39f+2.83f*rind)*rough+.611f*cut)*erosion;
 }
 struct Debris {
    float a,b,c,d,width,depth;
 };
 inline V talus(float x,float y,float edge){
   constexpr Debris channels[]={
    {-13,254,45,389,18,.94f},{1,259,26,342,6,.96f},{17,261,98,401,6,.38f},
    {48,265,67,391,5,.26f},{56,273,111,394,9,.93f},{79,279,143,406,8,1.11f},
    {95,286,137,361,5,.46f},{112,289,169,368,17,.36f},{141,295,191,396,5,.46f},
    {157,292,268,413,13,.45f},{181,301,311,397,21,.41f},{201,304,324,389,27,.44f},
    {225,305,295,427,11,.34f},{240,304,324,421,8,.38f},{255,306,395,427,18,.61f},
    {261,306,437,457,14,1.39f},{312,324,482,459,5,.6f},{355,351,471,399,6,.34f},
    {396,349,511,453,19,.39f},{441,361,594,470,23,.53f},{458,340,624,439,10,1.66f},
    {541,374,591,446,8,.544f},{625,399,872,501,17,.682f},{761,428,899,524,7,.85f},
    {899,443,1138,471,18,.914f},{1085,451,1279,555,5,1.32f},{1198,487,1387,588,22,.81f}
   };
   float channelsDark=0,snow=0,ridges=0;
   float warped=x+1.44f*fb(x*.041f,y*.046f,4,.49f,27);
   float ravine=ns(x/24,y/27,535);
   float coarse=fb(x*.28f,y*.32f,4,.537f,482);
   for(auto&r:channels){
      if(x<r.a-49||x>r.c+45||y<r.b-19||y>r.d+22)continue;
      float t=(y-r.b)/(r.d-r.b);
      float travel=lerp(r.a,r.c,t)+.074f*(r.c-r.a)*sin(3.61f*t)*ns(r.a*.52f,1.f,57);
      float edge=r.width*(.726f+.382f*t+.29f*ravine);
      float d=(warped-travel)/edge;
      float strength=step(-.13f,.07f,t)*step(1.102f,.896f,t);
      float channel=strength*(gauss(d)+.239f*gauss(.512f*d));
      float q=channel*r.depth*(.83f+.16f*step(.53f,.92f,r.depth));
      float streaks=ns(d*3.14f,t*6.4f)+.47f*ns(d*8.731f,t*19.2f,13);
      float rubble=.537f+.091f*coarse+.167f*streaks;
      channelsDark+=q*step(.27f,.79f,rubble);
      snow+=channel*step(.12f,.016f,abs(d-.961f));
      ridges+=strength*(gauss((d+.6f)*1.41f)-gauss((d-.73f)*1.31f))*.463f;
   }
   float s=x-(.56f+.001f*x)*y;
   float path=fb((x-y*.616f)*.021f,y*.0087f,4,.46f,92);
   float exposed=expf(-max(0.f,y-edge)*.016f);
   float gravel=fb(x*.298f,s*.561f,3,.575f,223);
   float shade=step(.31f,.86f,channelsDark+.117f*gravel+.169f*coarse)*exposed;
   float fine=.68f*coarse+.31f*gravel;
   V snowLit=V(229,234,241)+V(11,11,9)*(path+.82f*ravine)+V(9)*snow-V(41,34,24)*ridges;
   V scree=V(66,68,73)+V(21)*fine;
   float erosion=sat(channelsDark*.541f+.44f*shade);
   return lerp(snowLit,scree,erosion)+V(6)*fine;
 }
 inline V surface(const Grid& depth,int i,int j,int aa,float x,float y,float roof,float toe){
   float z=depth(i,j);
   Chute channel=gully(x,y);
   auto normal=[&](int r) {
     float zx=depth.bound(i+r,j)-depth.bound(i-r,j);
     float zy=depth.bound(i,j-r)-depth.bound(i,j+r);
     return normalized(V(zx,zy,-(2.f*r)/aa));
   };
   V n=normal(2),m=normal(8),b=normal(21),h=normal(51);
   float ao=0,shade=0,cold=0;
   for(int r=5;r<357;r+=r/2){
      float dz=(z-depth.bound(i+r,j-int(.53f*r)))/(r/(float)aa);
      shade=max(shade,step(.14f,1.55f,dz));
      if(r<34){
        float edge=min(19.f,float(r));
        float occ=z-.25f*(depth.bound(i+r,j)+depth.bound(i-r,j)+depth.bound(i,j+r)+depth.bound(i,j-r));
        ao+=step(.1f,.59f,occ/edge);
      }
   }
   float direct=sat(.631f*dot(n,sun)+.253f*dot(m,sun)+.116f*dot(b,sun));
   float large=step(-.04f,.37f,dot(h,sun));
   float light=step(.203f,.613f,direct)*(1-.936f*shade)*(.491f+.509f*large);
   light*=1-.739f*channel.fill;
   light*=1-.27f*gauss((x-216.f)/57.f)-.167f*gauss((x-548.f)/104.f);
   float upper=step(0.f,16.f,y-roof);
   float exposure=step(.227f,.681f,.353f*n.y+.323f*m.y+.199f*b.y+.125f*h.y);
   float drift=fb(x*.049f,y*.054f,4,.5f,752);
   float ice=sat(.513f*n.y+.284f*m.y+.123f*b.y+.079f*h.y+
              .219f*drift+.095f*ns(x*.37f,y*.49f,71)+.122f*(1-upper));
   float accumulation=step(.157f,.471f,ice);
   accumulation=lerp(accumulation,1.f,.91f*step(.116f,.707f,channel.fill));
   float crevice=sat(ao*.189f);
   float scattering=.51f*exposure+.37f*step(-.67f,.76f,m.y)+.12f*step(-.67f,.41f,n.y);
   V snowShade=lerp(V(29,52,79),V(101,132,164),scattering);
   V snowLit=lerp(V(193,208,221),V(252,263,273),step(.11f,.738f,direct));
   V cliff=lerp(V(14,23,35),V(106,103,101),light*.97f+.217f*scattering);
   float soil=fb(x*.289f,(y-.18f*x)*.471f,3,.53f,94);
   cliff+=V(14,12,10)*soil;
   V mixed=lerp(cliff,lerp(snowShade,snowLit,light),accumulation);
   mixed*=1-.366f*crevice*(1-.53f*channel.fill);
   float mist=.021f+step(526.f,1420.f,x)*.416f;
   return lerp(mixed,V(141,172,211),mist);
 }
}
