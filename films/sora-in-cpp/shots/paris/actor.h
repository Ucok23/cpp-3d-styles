#pragma once
// Time is the actual 30 Hz performance clock. Gaze is expressed in corneal
// displacement, lid clearances in stage units. The eyebrows lead some turns.
struct Acting{
 float blink=0,tear=0,eyeX=0,eyeY=0,lift=0,lower=0,smile=0,focus=0,cheek=0,wrinkle=0;
 float brow=0,browPinch=0,part=0,breath=0,lipLift=0,lipPush=0;
 explicit Acting(float f){
  // Rise, contact, release, decay and amount of each blink. The one at
  // frame 335 is a flutter. Reopening overlaps the subsequent eye movement.
  static const float lids[][5]={
   {9.95f,11.95f,12.18f,16.9f,.93f},{90.46f,91.96f,93.65f,101.6f,1},
   {153.25f,155.21f,156.84f,163.28f,1},{212.43f,214.62f,216.06f,223.57f,.93f},
   {295.42f,297.53f,299.63f,308.27f,1},{333.16f,335.24f,335.8f,345.4f,.54f},
   {367.27f,370.83f,372.54f,380.7f,1},{434.32f,436.55f,437.11f,441.67f,.94f},
   {455.49f,457.59f,458.78f,465.37f,1}
  };
  for(auto&t:lids){
   float closing=ss((f-t[0])/(t[1]-t[0]));
   float release=sat((f-t[2])/(t[3]-t[2]));
   float reopen=sq(1-release)*(.98f+.02f*cosf(pi*release));
   blink+=closing*t[4]*reopen;
   // The meniscus briefly thickens as the lid retracts. The excess
   // travels inward before draining at the corner of the eye.
   float delay=f-t[2];
   if(delay>0)tear+=t[4]*smooth(0,3,delay)*expf(-delay/13.f);
  }
  // The direction shifts under the closed lid. The turn from profile
  // to the audience is a small saccade followed by an extended fixation.
  static constexpr float sightX[][2]={{0,506.6f},{9,506.4f},{13,506.7f},{31,506.1f},
    {45,507.5f},{60,507.7f},{75,508.2f},{91,507.8f},{96,510.5f},{109,510.4f},
    {119,505.3f},{129,501.4f},{136,500.8f},{149,504.3f},{153,505.2f},{157,508.3f},
    {168,509.3f},{188,510.2f},{195,510.5f},{203,509.4f},{213,508.4f},{217,505.8f},{225,503.2f},
    {233,500.5f},{239,500.8f},{246,501.7f},{254,505.2f},{270,507.1f},{280,507.2f},{290,508},
    {299,507.3f},{316,507.4f},{334,508.5f},{357,508.2f},{369,507.8f},{375,508.4f},
    {391,508.1f},{402,507.3f},{422,508.1f},{436,507.9f},{441,509.5f},{455,508.9f},
    {467,508.8f},{483,507.4f},{499,504.2f},{514,503.1f},{526,503.9f},{536,505.2f},
    {552,507.4f},{573,506.7f},{586,506.9f},{599,507.2f}};
  static constexpr float sightY[][2]={{0,160},{29,160},{59,158.9f},{71,159.4f},{89,159.9f},
    {99,160.2f},{124,159.5f},{153,159.4f},{158,161.1f},{186,163.83f},{197,163.26f},
    {210,161.7f},{233,160.4f},{253,160.6f},{297,160.9f},{316,160.9f},{350,161.6f},
    {368,161},{376,166.8f},{383,165.97f},{391,163.18f},{406,161.8f},{431,162.4f},
    {439,164.6f},{453,163.5f},{459,165.9f},{469,163.8f},{481,161.7f},{506,160.2f},
    {518,160.1f},{543,161.7f},{553,161.3f},{571,160.6f},{599,160.8f}};
  static constexpr float upper[][2]={{0,3},{20,3.7f},{48,4.5f},{66,5.9f},{88,4.6f},{96,2.5f},
    {109,2.4f},{127,1.9f},{148,1.55f},{166,.5f},{187,-1.3f},{208,1},{218,-.6f},
    {237,1},{260,1.2f},{281,.52f},{314,.32f},{336,.14f},{346,-.5f},{367,.41f},
    {376,-6.74f},{383,-5.19f},{391,-2.51f},{409,0},{432,-.3f},{439,-3.96f},{454,-3.4f},
    {462,-6.8f},{475,-3.2f},{493,-1.4f},{525,-.67f},{549,1.f},{570,2.6f},{599,1.8f}};
  static constexpr float lowerPath[][2]={{0,-.5f},{30,-1.f},{59,-2.4f},{97,-.6f},
    {122,-2.5f},{154,-2.85f},{183,-1.75f},{208,-2.5f},{224,-2.5f},{258,-1.44f},
    {288,-1.31f},{320,-.88f},{355,-.65f},{389,.28f},{425,.02f},{454,.84f},{478,-.77f},
    {501,-2.53f},{522,-2.31f},{543,-1.f},{564,.1f},{599,-.4f}};
  eyeX=curve(sightX,f)-506.7f;
  eyeY=curve(sightY,f)-161.7f;
  lift=curve(upper,f);
  lower=curve(lowerPath,f);
  focus=.71f*bell((f-147)/39)+.61f*bell((f-232)/21)+.58f*bell((f-508)/26);
  brow=.34f*lift+.5f*blink+1.37f*bell((f-125)/25)-.8f*bell((f-393)/15);
  browPinch=.17f+.5f*bell((f-45)/42)+.48f*bell((f-251)/75)+.66f*bell((f-432)/38);
  browPinch+=.44f*bell((f-391)/17)+.28f*bell((f-309)/15);
  // A small smile emerges only after the second turn. Two brief
  // movements of the lower lip show its wet rim before the lips seal.
  static constexpr float mouth[][2]={
   {0,.17f},{17,.1f},{49,.02f},{76,.025f},{102,.02f},{133,.01f},{155,.03f},{180,.11f},
   {189,.26f},{205,.65f},{216,.71f},{226,.83f},{235,.67f},{255,.79f},{289,.89f},
   {315,.96f},{350,.88f},{373,.85f},{393,.94f},{422,.92f},{446,.96f},{460,1.f},
   {470,.89f},{477,.53f},{482,.28f},{489,.08f},{513,.01f},{541,0},{566,.03f},{599,.04f}};
  static constexpr float gape[][2]={{0,0},{214,0},{220,.14f},{224,.9f},{226,.91f},{231,0},
   {441,0},{448,.12f},{453,.47f},{458,.93f},{461,1},{465,.73f},{469,.23f},{474,0},{599,0}};
  static constexpr float draw[][2]={{0,-.2f},{38,.22f},{78,.6f},{107,-.45f},
   {133,-.17f},{152,-.39f},{156,.1f},{180,-.32f},{194,-.98f},{219,-1.6f},{239,-1.41f},
   {277,-.62f},{322,-.38f},{355,.13f},{390,.68f},{423,.33f},{451,.49f},{465,.02f},
   {482,1.27f},{491,.32f},{516,-.38f},{559,.4f},{599,.38f}};
  smile=sat(curve(mouth,f));
  part=sat(curve(gape,f));
  lipLift=curve(draw,f);
  lipPush=.45f*smile+.54f*part+.3f*bell((f-307)/82);
  breath=.73f*sinf(.056f*f+.27f)+.4f*sinf(.079f*f-1.73f);
  cheek=.57f*smile+.57f*focus+.18f*blink+.08f*lipLift;
  wrinkle=cheek+.42f*browPinch;
 }
};
