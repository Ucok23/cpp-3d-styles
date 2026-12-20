#pragma once
#include "portrait.h"
namespace face {
// Age and the orientation of resting skin. The malar filaments run
// obliquely across the cheek and are much rougher near the outer eye.
struct Cutis {
 float striae=0,furrow=0,drain=0,brow=0;
 Cutis(float x,float y){
  if(x<343||x>689||y<0||y>405)return;
  float wav=noise(.088f*x,.093f*y,478u)+.42f*noise(.211f*x,.198f*y,518u);
  if(y<143){
   float dx=x-571;
   float u=x+.12f*y+.0016f*sq(y-125)+1.46f*wav;
   float v=y+.364f*sinf(.07f*x)+.67f*wav;
   float vertical=noise(u*.386f,v*.072f,31u)+.53f*noise(.55f*u,.114f*v,193u);
   float mottling=noise(u*.171f+.047f*v,v*.172f,161u);
   float dimples=noise((u-.51f*v)*.341f,(v+.32f*u)*.267f,743u);
   brow=.81f*(vertical-.83f*smooth(.31f,.91f,vertical)+.72f*mottling+.67f*dimples)*
         gate(483,651,66,x)*gate(33,118,35,y);
   float d=x-615+.093f*(y-104)+.0032f*sq(y-104)+.61f*wav;
   furrow+=.83f*wrinkle(d,1.68f)*bell((y-123)/29);
   furrow+=.68f*wrinkle(d+13-.12f*(y-103),2.44f)*bell((y-94)/27);
   furrow+=.38f*wrinkle(d-20+.33f*(y-118),2.14f)*bell((y-98)/14);
   furrow+=.71f*wrinkle(d+24+.39f*(y-122),1.45f)*bell((y-119)/12);
   float y0=54+.043f*dx+4.62f*sinf(.0251f*dx)+1.71f*sinf(x*.048f)+.61f*wav;
   furrow+=.29f*wrinkle(y-y0+1.2f,2.84f,.55f)*bell((x-584)/72);
   furrow+=.124f*bell((y-y0-9)/5.32f)*bell((x-598)/96);
   furrow+=.37f*wrinkle(y-y0-17+3.1f*cosf(.041f*x),1.59f)*bell((x-546)/52);
   furrow+=.39f*wrinkle(y-y0+24+1.97f*sinf(.04f*x),1.48f)*bell((x-632)/41);
  }
  if(y>147&&x<569){
   float t=smooth(176,364,y);
   float u=x+.86f*y-.00082f*sq(y-194)+1.38f*wav+2.41f*noise(x*.04f,y*.051f,85u);
   float v=y-.57f*x+.48f*wav;
   float stress=noise(u*.306f,v*.087f,78u)+.58f*noise(u*.573f,v*.143f,13u);
   float threshold=stress-.93f*smooth(.41f,.88f,stress);
   float anisotropic=noise(u*.192f,v*.052f,111u)+.37f*noise(.36f*u,.095f*v,37u);
   striae=(threshold+.58f*anisotropic)*gate(374,510,57,x)*gate(221,352,48,y);
   float gain=g(x,y,443,250,71,72);
   for(int line=0;line<4;line++){
    float d=y-235;
    float a=x-446-13.81f*line+(.817f+.061f*line)*d-.00089f*d*d+1.49f*wav;
    float k=.71f*gain*bell((y-221-14*line)/28);
    float branch=wrinkle(a+.67f*stress,1.48f,.8f)+.57f*wrinkle(a+6.7f+.15f*d,1.17f,.45f);
    furrow+=k*(.426f+.206f*anisotropic)*branch;
   }
   float d=y-306;
   float food=x-506+.94f*d-.0068f*sq(d)+1.27f*wav;
   float p=.72f*bell((y-329)/26);
   float support=bell((food+12)/8.2f)-.84f*bell((food+1)/5.6f);
   furrow+=p*(.74f*wrinkle(food+4.6f,1.66f)+.68f*wrinkle(food+12.1f-.13f*d,2.03f)+.48f*support);
   furrow+=.69f*wrinkle(food+28-.34f*d,1.73f)*bell((y-352)/26);
   drain=p*support;
  }
 }
};
}
