#pragma once
// Choose the layer on either side of a real pair of planes. The two sides
// of each split therefore meet at the same chipped edge. Once split, a
// fragment has its own plane orientation and amount of vertical slip.
namespace Bedding {
 struct Interval {
  float t,width,d,tag;
  int id;
 };
 inline Interval find(float q,float spacing,u32 salt,float rough=.71f){
  int i=int(floorf(q/spacing));
  auto plane=[&](int n){return spacing*(n+rough*(randf(salt+u32(n)*37471u)-.5f));};
  float left=plane(i),right=plane(i+1);
  if(q<left){--i;right=left;left=plane(i);}
  else if(q>right){++i;left=right;right=plane(i+1);}
  float w=right-left;
  float t=(q-left)/w;
  return {t,w,min(q-left,right-q),randf(salt+u32(i)*6161),i};
 }
 struct Cut {
  float relief,shade,rim,age,fragments;
  V cast;
 };
 inline Cut measure(V p,float quartz){
  float x=p.x,y=p.y,h=p.z;
  float q=quartz>.51f?1.f:0.f;
  float north=S(21,30,x)*S(268,303,y);
  float weather=fb(V(x*.059f,y*.037f,h*.076f),4);
  float rain=fb(V(.23f*x,.077f*y,.167f*h),3);
  float micro=fb(V(.71f*x,.61f*y,.76f*h),3);
  float oil=fb(V(.27f*x,.07f*y,.061f*h),3);
  float warping=(1.71f-.93f*q)*weather+.61f*rain+.16f*micro;
  float tilt=bell((x+79)/12.f);
  // Upright beds break off in short segments below the western bluff. The
  // eastern white veins dip away into the inlet, offset by cross joints.
  float turn=S(-63,-88,x);
  float a0=x+(.39f-.21f*turn)*(h-13)+.14f*(y-226)+1.27f*warping;
  float b0=x-(.71f+.41f*turn)*(h-13)+.093f*(y-226)-.81f*warping+.94f*oil;
  float a1=x-.53f*(h-14)-.096f*(y-231)+.63f*warping;
  float b1=x+1.08f*(h-14)+.17f*(y-231)+.27f*rain+.18f*micro;
  float cross=mix(b0,b1,q);
  cross+=north*(.81f*rain+.91f*weather)+.17f*tilt;
  Interval b=find(cross,5.83f,8139u);
  float bias=(b.tag-.43f)*1.51f;
  float axis=mix(a0,a1,q)+bias;
  Interval a=find(axis,4.13f,45728u,.79f);
  u32 piece=u32(a.id)*18781u+u32(b.id)*89743u;
  float grain=randf(piece+61),wear=randf(piece+9851);
  // Cleavage is strongest at the base. A small number of younger
  // fracture planes terminate in a face of the larger wedge.
  float scale=1.86f+.89f*grain;
  Interval chip=find(axis+.27f*cross+.43f*oil,scale,1927u+u32(b.id)*19831u);
  float tip=gate(h,5,18,6);
  float rough=(.37f+.47f*wear+.39f*oil+.21f*rain);
  float fade=sat(.67f-.71f*weather-.29f*oil+.23f*rain);
  float vein=sat(.71f+.37f*rain+.23f*weather+.31f*grain);
  float openA=bell(a.d/(.24f+.17f*wear+.19f*q))*(.47f+.53f*fade);
  float openB=bell(b.d/(.23f+.14f*grain+.07f*q))*(.41f+.59f*vein);
  float openC=bell(chip.d/(.16f+.13f*chip.tag))*sat(rough+.11f*tip+.19f*q);
  float rimA=bell((a.t*a.width-.39f)/.43f)*fade;
  float rimB=bell(((1-b.t)*b.width-.36f)/.36f)*vein;
  float rimC=bell((chip.t*chip.width-.24f)/.22f)*sat(rough);
  float rim=.69f*rimA+.43f*rimB+.39f*rimC;
  float crack=.89f*openA+.71f*openB+.49f*openC;
  float edge=sat(.97f*openA+.84f*openB+.69f*openC);
  float slip=(randf(piece+38u)-.5f)*(1.07f+.46f*tip);
  float dx=(a.t-.5f)*a.width,dy=(b.t-.5f)*b.width;
  float slope=(.17f+.26f*grain)*dx-(.12f+.19f*wear)*dy;
  float flake=.43f*(chip.t-.5f)*sat(.49f+.31f*rain+.37f*oil);
  float roughness=.37f*rain+.17f*micro+.27f*weather;
  float relief=slip+slope+flake+roughness-.81f*edge+.21f*rim;
  float shade=sat(.93f*crack+.13f*sq(1-grain));
  float age=sat(.37f*grain+.48f*wear+.29f*weather+.16f*rain+.12f*chip.tag);
  V cast=mix(V(14,7,-1),V(-17,-9,7),age);
  cast+=V(19,9,2)*(rim-.26f*shade);
  return {relief,shade,rim,age,grain,cast};
 }
 // A pocket of corrosion at a broken shelf is deeper than the narrow cut.
 // Colour is attenuated in both, with a sliver of exposed quartz on the lip.
 inline V shade(V p,V light,float quartz){
  auto piece=measure(p,quartz);
  float x=p.x,y=p.y,z=p.z;
  float iron=S(-116,-93,x)*S(-21,-55,x)*S(23,17,z);
  float jointed=gate(x,-18,8,11)*gate(z,6,23,6);
  float toe=S(2.1f,7.8f,z);
  float shelf=gate(x,-94,-49,8)*gate(z,5,15,4);
  float stain=fb(V(.67f*x,.23f*y,.117f*z),3);
  float d=fb(p*1.51f,3);
  float fissure=piece.shade;
  float edge=piece.rim;
  float damage=.53f+.29f*jointed+.14f*shelf;
  float deep=1-sat((.49f+.26f*toe+.19f*jointed)*fissure);
  V shadow=mix(V(53,34,22),V(24,37,46),quartz);
  float value=dot(light,V(.23f,.67f,.1f));
  float open=S(17,106,value);
  float baked=sat(.69f-.47f*fissure+.81f*edge+.52f*d);
  V c=light;
  c+=piece.cast*(.87f+.41f*jointed)*open*toe;
  c+=V(13,12,14)*(baked-.31f)*toe*open;
  c+=V(19,19,21)*jointed*open*edge;
  c*=.94f+.16f*piece.fragments+.059f*d+.071f*stain;
  c=mix(c,c*deep+shadow*(1-deep)*.36f,damage*toe);
  c+=V(3,5,11)*iron*toe;
  return c;
 }
}
