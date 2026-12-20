#pragma once
// Positions of the camera operator and the actor are separate. The lamp
// near the jamb, the edge of the awning and both ends of the sill all move
// through the same few degrees of hand tilt. The sitter takes a breath and
// lifts his head once the operator is already raising the camera.
struct Carriage {
 float weight,rise,pan,shake,head,roll,swing;
 explicit Carriage(float f){
  // Pivot about a lens 1660 stage units away. The near sill intercepts
  // the level camera at y=385. These marks set the vertical swing.
  static constexpr float tilt[][2]={
   {170,11},{179,13},{184,0},{187,2},{191,-4},{196,2},{200,3.5f},{206,7.6f},{210,5.5f},
   {216,18.7f},{220,18.7f},{222,19},{228,9},{231,12},{235,8},{240,9},{244,15},{249,5},
   {253,12},{257,6},{263,5},{270,13},{274,12},{278,17},{285,15},{288,14},
   {292,23},{296,22},{300,31},{304,33},{315,49},{320,49},{324,52},
   {329,43},{332,42},{337,29},{340,30},{345,22},{349,23},{353,19},{357,19},
   {364,14},{368,6},{372,4},{378,-7},{384,2},{391,-7},{396,2},{403,-1},
   {407,9},{412,8},{419,22},{424,25},{428.4f,29.6f},{433,19},{438,20},
   {443,11},{448,12},{453,3},{458,8},{463,2},{467,9},{472,15},
   {476,12},{480,17},{489,19}};
  // Projected pan of the narrow brass jamb relative to the hero view.
  static constexpr float sweep[][2]={
   {170,-66},{181,-77},{190,-73},{196,-63},{204,-41},{211,-17},{218,-6},
   {224,-6},{230,-9},{236,-8},{240,-11},{244,-8},{250,-17},{257,-19},
   {270,-17},{283,-12},{287,-6},{294,15},{311,50},{328,68},{338,60},
   {359,18},{366,8},{377,-16},{381,-14},{388,-3},{408,45},{420,54},
   {434,46},{452,8},{457,-5},{463,-15},{473,-26},{479,-22},{490,-18}};
  // Neck motion relative to the room. The small double movement on the
  // return happens during the blink, a few frames before the eyes settle.
  static constexpr float pose[][2]={
   {170,25},{180,12.6f},{185,6.5f},{193,3},{200,7.8f},{206,14.3f},{214,15.5f},{220,20.4f},
   {225,26},{244,31.3f},{249,35.1f},{257,33},{267,34},{285,23.7f},{290,17},
   {295,12.3f},{306,-7.5f},{310,-12},{316,-8},{322,-8},{333,1},{339,1.3f},
   {349,11},{352,10.3f},{357,13},{366,8.5f},{373,12.5f},{378,8.3f},{385,7},
   {394,-.3f},{400,-.6f},{412,-10},{425,-17},{430,-15.4f},{438,-17},{444,-20},{449,-18.3f},
   {455,-20},{465,-17},{474,1},{479,4.7f},{489,16}};
  weight=gate(180,479,10,f);
  rise=curve(tilt,f);
  swing=atanf(rise/1660.f);
  pan=curve(sweep,f);
  head=curve(pose,f);
  // A lateral correction through the operator's two hand changes, shared
  // by all planes. Camera movement must not add inertia to the hair.
  shake=-2.13f*bell((f-366)/3.8f)-2.47f*bell((f-376.4f)/2.31f);
  shake-=1.34f*bell((f-387)/1.78f)-1.53f*bell((f-468)/1.4f);
  shake-=1.06f*bell((f-258)/1.71f)+1.71f*bell((f-353)/2.14f);
  roll=atanf((rise-.5f*(curve(tilt,f-4)+curve(tilt,f+4)))*.12f/520.f);
 }
 void view(Cue&q)const{
  q.x+=weight*shake;
  q.y=mix(q.y,rise+head,weight);
 }
 void local(Cue&q)const{
  q.x-=weight*pan;
  q.y=mix(q.y,head,weight);
 }
};
