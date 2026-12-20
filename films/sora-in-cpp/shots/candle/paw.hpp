#pragma once
#include "fur.hpp"
// The articulated palm is a smooth union of tapered phalanges, a palm heel
// and the thumb mound. An orthographic ray solves the same surface from any
// orientation. Dorsal fibres are planted behind the palmar tissue.
struct Paw {
 Plate& eye;
 const Pose& a;
 Rig H;
 // The tangent along the phalanx is continuous across the joint.
 // Project onto the chord first, then remove the bending component.
 struct Segment{
  V base,axis;
  float inv,radius,dr;
  V left{},right{};
  V correction(float t)const{return mix(left,right,t)*(t*(1.f-t));}
  V at(float t)const{return base+axis*t+correction(t);}
  float distance(V p)const{
   V r=p-base;
   float t=sat(dot(r,axis)*inv);
   V c=correction(t),delta=r-axis*t-c;
   V slope=axis+mix(left,right,t)*(1.f-2.f*t)+(right-left)*(t*(1.f-t));
   float u=sat(t+dot(delta,slope)*inv);
   return len(r-axis*u-correction(u))-radius-dr*u;
  }
 };
 std::array<Segment,17> parts{};
 struct Group { V center;float radius; };
 std::array<Group,6> groups;
 struct Band{
   float left=1e6f,right=-1.e6f,back=1.e6f,front=-1.e6f;
   void add(V a,V b,float radius,float y){
    if(y<min(a.y,b.y)-radius||y>max(a.y,b.y)+radius)return;
    left=min(left,min(a.x,b.x)-radius);
    right=max(right,max(a.x,b.x)+radius);
    back=min(back,min(a.z,b.z)-radius);
    front=max(front,max(a.z,b.z)+radius);
   }
 };
 Band bounds(float y)const{
  Band band;
  band.add(H.o,H.o,36.8f,y);
  V base=H*V(0,-9,-1);
  band.add(base,base,31.2f,y);
  for(int i=0;i<count;++i){
   const Segment& d=parts[i];
   band.add(H*d.base,H*(d.base+d.axis),d.radius+max(0.f,d.dr)+5.4f,y);
  }
  return band;
 }
 int count=0;
 float warm=0;
 void bone(V start,V stop,float r0,float r1){
  V d=stop-start;parts[count++]={start,d,1.f/len2(d),r0,r1-r0};
 }
 Paw(Plate& e):eye(e),a(e.pose){
  float t=a.t;
  // Wrist pronation, palm pitch and opposition have different timing.
  // The index stays tucked in the second reach, while the little finger
  // curls last as the light leaves the palm.
  // Rotation of the carpus and flexion through the four rays of
  // the hand. Each ray bends successively at the root, middle joint
  // and terminal joint. The tendons of the last two are coupled.
  V rot=key(t,{
   {0,{35,6,-15}},{3,{40,8,-20}},{6,{49,15,-25}},{11,{59,18,-31}},
   {15,{64,24,-27}},{19,{62,26,-21}},{25,{53,23,-20}},{30,{45,19,-16}},
   {34,{35,12,-13}},{40,{28,7,-8}},{43,{27,6,-4}},{46,{26,3,-2}},
   {50,{24,-4,-2}},{53,{22,-9,-3}},{56,{21,-6,-5}},{60,{18,-7,0}},
   {65,{14,-4,-2}},{71,{16,-7,4}},{79,{17,-6,-1}},{92,{13,-6,-3}},
   {108,{16,-8,-7}},{132,{14,-8,-10}},{143,{16,-7,-6}},
   {148,{15,-9,-23}},{151,{18,-4,-37}},{154,{45,5,-40}},
   {157,{53,16,-35}},{161,{44,17,-20}},{164,{36,8,-16}},
   {168,{33,8,-22}},{176,{40,3,-13}},{181,{42,1,-17}},{187,{32,1,-25}},
   {192,{40,3,-17}},{195,{68,34,-32}},{198,{85,57,-12}}});
  V grip=key(t,{
   {0,{72,23,21}},{3,{75,38,42}},{6,{82,59,63}},{11,{88,66,76}},
   {18,{86,61,66}},{25,{92,46,37}},{30,{97,64,45}},{34,{91,64,48}},
   {38,{91,59,49}},{40,{89,58,47}},{43,{78,59,44}},{46,{65,56,45}},
   {50,{52,55,41}},{52,{38,48,37}},{54,{16,31,25}},{56,{1,16,20}},
   {58,{1,9,7}},{60,{4,7,2}},{65,{1,16,1}},{71,{6,9,7}},
   {79,{6,9,-1}},{92,{-2,6,-3}},{107,{1,4,2}},{132,{-2,9,8}},
   {143,{0,7,-5}},{148,{27,19,10}},{151,{69,37,27}},{154,{61,70,69}},
   {157,{71,69,69}},{161,{79,58,41}},{164,{93,25,20}},{168,{67,15,9}},
   {176,{61,1,-4}},{181,{65,-4,22}},{187,{78,29,23}},{192,{40,39,39}},
   {195,{83,73,67}},{199,{12,7,9}}});
  V fan=key(t,{
   {0,{-9,-2,15}},{6,{-17,0,10}},{11,{-17,-4,12}},{18,{-17,-6,14}},
   {25,{-17,0,12}},{30,{-20,-1,17}},{34,{-20,-5,21}},{40,{-15,-7,19}},
   {43,{-10,-6,19}},{46,{-8,-6,18}},{50,{-10,-6,18}},{52,{-11,-4,17}},
   {54,{-16,-2,17}},{56,{-19,-3,14}},{60,{-22,-3,15}},{65,{-20,0,15}},
   {71,{-20,0,15}},{79,{-20,-2,17}},{92,{-20,-3,16}},{107,{-22,-2,17}},
   {132,{-23,-3,16}},{143,{-22,-1,16}},{148,{-22,0,17}},{151,{-17,0,12}},
   {154,{-17,-5,14}},{157,{-17,-3,12}},{161,{-17,2,12}},{164,{-17,-1,16}},
   {168,{-9,-4,14}},{176,{-16,0,18}},{181,{-15,2,14}},{187,{-17,-2,14}},
   {192,{-17,-2,14}},{198,{-10,-3,7}}});
  // Distal phalanges flex a few degrees further when the little finger
  // comes within one diameter of the luminous edge, then relax again.
  V little=key(t,{
   {0,{44,37,11}},{6,{58,47,10}},{11,{55,48,10}},{18,{45,44,10}},
   {25,{33,40,8}},{30,{54,45,8}},{34,{65,48,7}},{40,{60,44,8}},
   {46,{52,38,9}},{50,{49,41,8}},{52,{40,40,8}},{54,{31,45,11}},
   {56,{26,46,11}},{58,{28,45,11}},{60,{20,42,11}},{65,{19,35,11}},
   {71,{20,34,11}},{79,{21,42,11}},{92,{9,41,11}},{107,{16,45,11}},
   {132,{24,46,11}},{143,{15,41,11}},{148,{33,37,11}},{151,{40,36,11}},
   {154,{60,41,10}},{157,{44,40,11}},{161,{37,33,11}},{164,{30,33,11}},
   {168,{20,34,11}},{176,{32,36,11}},{181,{47,36,11}},{187,{43,36,11}},
   {192,{36,34,11}},{198,{17,21,11}}});
  float opposition=key(t,{{0,.19f},{4,.18f},{6,.35f},{10,.89f},{14,.66f},{25,.55f},{36,.07f},{50,.01f},{60,.05f},{65,.01f},{72,.06f},{90,0},{134,.015f},{148,.11f},{151,.11f},{154,.59f},{157,.63f},{161,.51f},{164,.11f},{171,.16f},{187,.1f},{192,.4f},{198,.82f}});
  float clutch=s(16,34,t)*s(56,50,t);
  float reset=s(149,153,t)*s(163,158,t);
  float follow=s(160,168,t)*s(197,192,t);
  float foreshorten=s(19,37,rot.x);
  rot.x-=1.81f*clutch;
  rot.y+=4.72f*clutch;
  rot.z+=1.83f*clutch;
  H={a.hand+V(-3,4,-24)*a.plant,rz(rot.x)*ry(rot.y)*rx(rot.z)};
  float hot=s(171,49,len(a.hand-a.flame));
  warm=hot*key(t,{{0,0},{35,.11f},{45,.35f},{51,.58f},{59,1.13f},{67,1.05f},{73,1.01f},{84,1.04f},{124,1.f},{134,.95f},{142,.61f},{148,.16f},{151,.03f},{159,0},{168,.14f},{183,.17f},{195,0}});
  float spread=s(17,34,t)*s(60,50,t);
  float bends[]={grip.x,grip.y,grip.z,little.x};
  float angles[]={fan.x,fan.y,fan.z,little.y};
  float curves[]={31.f-6.f*spread,29.f-11.f*spread,21.f-7.f*spread,little.z};
  float span[]={-16,-5,7,18},length[]={38.1f,43.9f,40.8f,31.5f},radius[]={6.21f,6.22f,6.08f,5.97f};
  for(int j=0;j<4;++j){
   V root{span[j],j==3?-11.7f:(j==0?-12.f:-17.f),1};
   float direction=angles[j]*(1-.71f*a.plant)+(j==0?4.25f*spread:0);
   float curl=bends[j],curve=curves[j];
   float b=radius[j];
   float directions[]={direction-.43f*curve,direction+.02f*curve,direction+.57f*curve};
   float flex[]={-7+.34f*curl,4+.76f*curl,11+1.23f*curl};
   float lengths[]={.41f,.34f,.25f};
   float sizes[]={1.177f,1.037f,.951f,.846f};
   float last=s(6,41,t)*s(58,49,t);
   float tuck=s(0,6,t)*s(37,23,t)+s(148,156,t)*s(171,161,t);
   if(j==0){
    flex[1]+=1.01f*last+6.21f*reset+11.91f*follow;
    flex[2]+=4.12f*last+9.46f*follow;
    directions[1]-=7.76f*follow;
    directions[2]-=9.41f*follow;
   }
   if(j==3){
    flex[1]+=2.31f*last;
    flex[2]+=6.31f*last;
    directions[2]+=9.f*last+9.62f*tuck;
   }
   if(j==2){directions[0]-=3.f*last;directions[2]+=9.f*last;}
   for(int k=0;k<3;++k){
    V distal=root+rz(directions[k])*rx(-flex[k])*V(0,-length[j]*lengths[k],0);
    bone(root,distal,b*sizes[k],b*sizes[k+1]);
    root=distal;
   }
  }
  V A(-19.38f,8,6.17f);
  V B=mix(V(-25.3f,-7.2f,12.33f),V(-23,0,13),opposition);
  V C=mix(V(-22,-17,15.4f),V(-20,1,18),opposition);
  V D=mix(V(-13.2f,-22.7f,19.8f),V(-14,7,24),opposition);
  float fold=max(foreshorten,spread*.97f)*(1-.69f*opposition);
  B+=V(-.5f,-2,-1)*fold;
  C+=V(-4.f,-3.9f,-3.f)*fold;
  D+=V(-10.4f,-1.63f,-3.2f)*fold;
  float arc=s(30,40,t)*s(56,50,t);
  float again=s(161,169,t)*s(193,184,t);
  C+=V(-.71f,3.38f,.37f)*arc;
  D+=V(-1.31f,7.42f,.63f)*arc;
  D+=V(-.66f,2.14f,.27f)*s(49,58,t)*s(157,151,t);
  D+=V(3.06f,3.17f,.56f)*again;
  B+=V(-1.32f,2.1f,1.93f)*again;
  C+=V(1.11f,-1.27f,2.41f)*again;
  D+=V(2.71f,-4.21f,1.14f)*bell((t-161)/2.2f);
  bone(A,B,9.43f,7.97f);bone(B,C,7.97f,6.84f);bone(C,D,6.84f,6.11f);
  V base=H.local(a.hand+V(-17.42f,18.71f-11.18f*(1-a.palm),-15.1f));
  bone(V(-6.74f,13.39f,-4.67f),base,16.63f,14.76f);
  for(int j=0;j<15;++j){
   Segment& d=parts[j];
   V center=norm(d.axis);
   V before=(j%3)==0?center:norm(parts[j-1].axis);
   V after=(j%3)==2?center:norm(parts[j+1].axis);
   float L=len(d.axis);
   d.left=(norm(before+center)-center)*L;
   d.right=(center-norm(center+after))*L;
   if(j%3==0)d.left=d.right*.65f;
   if(j%3==2)d.right=d.left*.64f;
  }
  // One conservative sphere per digit. Even a folded finger can be
  // skipped when its nearest point is beyond the smooth union radius.
  for(int i=0;i<count;i+=3){
   Group& g=groups[i/3];int last=min(i+2,count-1);
   g.center=(parts[i].base+parts[last].base+parts[last].axis)*.5f;
   g.radius=0;
   for(int j=i;j<=last;++j){
    const Segment& d=parts[j];
    float a=len(d.base-g.center)+d.radius;
    float b=len(d.base+d.axis-g.center)+d.radius+d.dr;
    g.radius=max(g.radius,max(a,b));
   }
  }
 }
 static float join(float a,float b,float width){
  float d=max(0.f,width-abs(a-b));
  return min(a,b)-.25f/width*d*d;
 }
 float surface(V p)const {
  float s0=(len(p*V(.609f,.509f,1))-15.f);
  float base=(len((p-V(0,-9,-1))*V(.57f,.80f,1))-14.16f);
  float d=join(s0,base,3.8f);
  float arch=rad((p.x+1.f)*.975f,p.y*.86f);
  float cup=spot((p.x-.5f)/14.1f,(p.y+1)/15.f)*4.27f;
  float ridge=bell((arch-18.7f)/2.31f)*1.39f*s(-21,-9,p.y);
  d+=(cup-ridge)*s(4,12,p.z);
  for(int block=0;block<count;block+=3){
   const Group& g=groups[block/3];
   if(len2(p-g.center)>sq(max(0.f,d+g.radius+4.83f)))continue;
   float digit=1e5f;
   for(int i=block;i<min(block+3,count);++i){
    float q=parts[i].distance(p);
    digit=join(digit,q,block==12?1.61f:1.02f);
   }
   d=join(d,digit,block==12?3.12f:4.31f);
  }
  if(p.z>7&&abs(p.x)<12&&p.y>-18&&p.y<15){
   float cx=1.1f-.121f*p.y+.91f*cosf((p.y+3)*.39f);
   float thread=bell((p.x-cx)/1.16f)*s(3,-3,p.y)*s(-16,-10,p.y);
   float flesh=spot((p.x-2.7f)/4.1f,(p.y-.64f)/2.61f);
   float line=bell((rad((p.x-3)*.78f,p.y-5.3f-(p.x-1)*.34f)-4.53f)/.95f);
   d+=.39f*thread-.63f*flesh+.29f*line;
  }
  return d*.92f;
 }
 V normal(V p)const{
  float e=.24f;
  return norm(V(surface(p+X*e)-surface(p-X*e),surface(p+Y*e)-surface(p-Y*e),surface(p+Z*e)-surface(p-Z*e)));
 }
 struct Tissue {
  V transmission;
  float direct;
 };
 // Integrate optical thickness through the current fingers, including
 // fingers that overlap the palm as it folds. Three positions along the
 // hot mantle give the small area source a soft penumbra. Blood-rich
 // tissue preferentially carries the red wavelengths through the skin.
 Tissue through(V q,V n)const{
  V p=H*q,transmitted;float direct=0;
  for(int j=-1;j<=1;++j){
   V to=a.emission(float(j))-p;
   V light=H.b.inv(norm(to));
   float distances[]={1.6f,4.1f,7.1f,10.9f,15.6f,21.f,28.f,37.f};
   float width[]={2.3f,2.8f,3.4f,4.3f,5.1f,6.f,7.55f,9.52f};
   float chord=0;
   for(int k=0;k<8;++k){
    V sample=q+light*distances[k];
    chord+=width[k]*s(1.9f,-1.86f,surface(sample));
   }
   float ambient=10740.f/(6550.f+len2(to));
   float flux=(j==0?.48f:.26f)*ambient*a.intensity;
   float facing=dot(n,light);
   float penumbra=.25f+.75f*s(-.84f,.86f,facing);
   V absorption(expf(-.037f*chord),expf(-.105f*chord),expf(-.182f*chord));
   transmitted+=absorption*(flux*penumbra);
   direct+=flux*expf(-.187f*chord)*sat(facing);
  }
  return {transmitted,direct};
 }
 V skin(V q,V n)const{
  V p=H*q;
  V N=H.b*n;
  Tissue lamp=through(q,n);
  float finger=s(-11,-29,q.y);
  float end=1.e5f;
  for(int k=2;k<12;k+=3)end=min(end,len2(q-(parts[k].base+parts[k].axis)));
  float cap=s(234.f,37.f,end);
  float tip=.47f*s(-38,-54,q.y)+.53f*cap;
  float heel=s(6.3f,25.8f,q.y);
  float face=s(.01f,.72f,n.z);
  float palm=face*s(-25,-11,q.y);
  float thumb=s(13.6f,19.f,q.z)*s(-5,-13,q.x)*s(1,-9,q.y);
  float axis=s(-.37f,.86f,N.x-.36f*N.y);
  float upper=s(.21f,-.78f,N.y);
  float rim=s(.61f,-.07f,N.z);
  float direct=s(-.38f,.89f,dot(N,norm(V(.85f,-.58f,.21f))));
  float shine=powf(sat(dot(N,norm(V(.66f,-.27f,.69f)))),18.f);
  float bounce=s(-.21f,.54f,N.z);
  float moist=powf(sat(dot(N,norm(V(.04f,-.39f,.91f)))),31.f);
  float recoil=s(145,152,a.t)*s(165,156,a.t);
  float fall=s(183,157,a.t)*s(144,153,a.t);
  float shade=1.f-.36f*s(5.f,-1.2f,surface(q+n*8.1f));
  shade*=1.f-.23f*s(8.f,-1.2f,surface(q+n*14));
  shade*=1.f-.31f*s(1.f,-2.6f,surface(q+H.b.inv(V(7,-11,8))));
  float glow=sat(warm*1.47f);
  float up=s(.16f,.41f,a.palm)*s(.51f,.02f,a.plant);
  float near=s(182,76,len(p-a.emission(-.45f)));
  float pad=s(.47f,.87f,a.palm);
  float bank=s(.31f,.67f,H.b.x.y);
  float sink=s(187,193,a.t);
  float shadeKnuckle=s(-.94f,.46f,dot(N,norm(V(.51f,-.79f,.79f))));
  V c=V(66,17,20)+V(71,19,13)*direct;
  c+=V(18,8,4)*upper+V(39,5,1)*bounce;
  c+=V(45,16,9)*shine+V(17,8,4)*moist;
  c*=.63f+.38f*a.palm;
  c*=shade;
  c+=V(59,21,13)*tip*(.38f+.57f*axis);
  c+=V(35,18,11)*rim*axis;
  c+=V(46,13,11)*warm*(.44f+.56f*axis);
  c+=lamp.transmission*V(81,81,62)*(.34f+.51f*glow)*(.46f+.54f*axis);
  c+=V(56,94,56)*(lamp.direct*glow*axis);
  c+=V(35,39,29)*sq(axis)*glow;
  float glaze=powf(sat(dot(N,norm(V(.68f,-.43f,.63f)))),16.4f);
  c+=V(65,41,29)*glaze*up;
  c+=V(26,16,11)*up*finger*axis*shade;
  c+=V(73,67,41)*up*tip*rim*axis*(.38f+.62f*near);
  c+=V(21,26,14)*s(.62f,.94f,axis)*tip*glow;
  c+=V(42,56,27)*glow*s(.64f,.91f,N.x)*finger*(1-.49f*cap);
  c*=1-.23f*s(14,23,q.x)*s(-31,-13,q.y)*s(2,-13,q.y)*s(.29f,-.31f,N.y)*(1-.47f*glow);
  c+=V(29,36,23)*s(.74f,.91f,axis)*tip;
  float roll=s(23,34,a.t)*s(57,51,a.t);
  float bend=roll+.48f*s(143,152,a.t)*s(163,158,a.t);
  c+=V(57,32,22)*cap*up*s(.2f,.84f,dot(N,norm(V(.75f,-.23f,.46f))));
  c+=V(52,45,32)*bend*cap*shine;
  c*=1-.31f*bend*s(6,13,q.x)*s(.31f,-.39f,-N.y)*s(-7,-16,q.y);
  c+=V(18,21,17)*finger*s(.54f,.89f,N.x)*pad;
  c*=1-.23f*glow*cap;
  c*=1-.19f*bank*s(-13,-29,q.y)*(1-shadeKnuckle);
  c+=V(32,21,14)*s(.41f,.87f,N.x)*bank*up*cap;
  c+=V(12,15,11)*s(.67f,.96f,axis)*finger*glow;
  c*=1-.31f*finger*(1-axis)*(1-.14f*glow);
  c*=1-.18f*glow*s(2,-17,q.y)*s(-35,-21,q.y)*(1-axis);
  c+=V(21,11,6)*glow*finger*tip;
  c*=1-.35f*s(6,23,q.y);
  c*=1-.16f*fall;
  c+=V(58,21,11)*fall*bounce*axis;
  c+=V(44,11,12)*fall*upper;
  c+=V(12,6,7)*fall*finger;
  c+=V(36,17,7)*glow*s(-.01f,.73f,N.x)*tip;
  float line=rad((q.x+1.f)*.975f,q.y*.86f);
  float bowl=s(23.f,15.3f,line);
  float receive=s(-.18f,.26f,n.z)*s(-29,-12,q.y)*(1-thumb);
  float lift=s(14,-17,q.x-.39f*q.y);
  float shell=bell((line-19.1f)/1.88f);
  float edge=s(13.f,19.f,line);
  // The fleshy pads form a paler cup inside the curled palm. The outer
  // crescent catches caustic light reflected through the hollow.
  float fade=s(6.41f,22.1f,q.y);
  float beyond=s(79,44,len(a.emission()-p));
  float scatter=glow*(1-.96f*fade+.26f*beyond);
  float notch=spot((q.x+11.f)/5,(q.y+9)/8);
  V pulp=mix(V(87,13,12),V(205,47,29),s(.12f,.66f,a.palm));
  pulp+=V(24,9,13)*bowl;
  pulp+=V(27,12,9)*lift;
  pulp+=V(26,24,21)*shell*lift*(1-.81f*fade);
  pulp+=V(29,49,27)*(bowl*scatter);
  pulp+=V(29,43,21)*(lift*bowl*scatter);
  pulp+=V(39,42,27)*spot((q.x+5)/13.6f,(q.y+6)/10.3f)*scatter;
  pulp+=V(27,37,18)*scatter*s(-.37f,.68f,N.x);
  pulp+=V(19,29,19)*shell*(.24f+lift)*glow*(1-.73f*fade);
  pulp+=V(21,29,13)*s(24,20,line)*s(17,20,line)*lift*(1-.96f*fade);
  pulp+=lamp.transmission*V(8,13,8)*(.16f+.36f*glow);
  pulp+=V(15,5,6)*glow*heel;
  pulp*=.75f+.25f*shade;
  pulp*=1-.26f*edge*fade;
  pulp+=V(26,22,18)*spot((q.x+8)/7.5f,(q.y-5)/9)*glow;
  pulp*=1-.22f*s(.48f,.03f,a.palm);
  pulp*=1-.58f*recoil*(1-edge);
  pulp*=1-.39f*s(181,193,a.t)*(1-s(-5,-16,q.x));
  pulp+=V(42,8,6)*s(181,193,a.t)*s(8,-9,q.x);
  pulp+=V(18,21,17)*glow*beyond*bowl;
  pulp+=V(28,19,11)*bowl*s(-21,-8,q.y)*s(21,9,q.y)*up*(.44f+.56f*glow);
  pulp+=V(27,9,6)*s(-3,12,q.y)*(1-edge)*up;
  float heelShadow=bank*s(-3,19,q.x-.67f*q.y)*s(.47f,.03f,glow);
  pulp*=1-.51f*heelShadow;
  pulp+=V(41,6,4)*lift*bank*s(.03f,.4f,a.palm);
  pulp+=V(17,18,9)*up*near*lift*bowl;
  pulp*=1-.11f*(1-glow)*edge;
  c=mix(c,pulp,receive);
  V thumbColor=V(89,18,16)+V(19,10,9)*axis;
  thumbColor+=V(59,37,19)*direct;
  thumbColor+=lamp.transmission*V(76,72,43);
  thumbColor*=1-.18f*s(-16,-5,q.y);
  float back=s(-12,-23,q.y)*thumb*s(-.94f,.33f,N.y);
  thumbColor+=V(39,18,15)*up;
  thumbColor+=V(32,22,13)*s(-11,-21,q.y)*pad;
  thumbColor+=V(58,66,44)*glow*s(.54f,.95f,axis);
  thumbColor+=V(36,39,21)*rim*pad;
  thumbColor*=1-.33f*back*s(-17,-26,q.x);
  c=mix(c,thumbColor,thumb);
  // The palmar pad has an elevated rim and a concavity opening toward
  // the lamp. Light scattered under the pad re-emerges on its thin side.
  float arc=rad((q.x-1.21f-.036f*q.y),(.88f*q.y+.44f));
  float facing=s(5.f,11.f,q.z)*s(-22,-10,q.y)*s(-.2f,.47f,n.z);
  float caustic=bell((arc-18.74f)/.961f);
  float diffuse=bell((arc-17.39f)/2.16f);
  float warmEdge=up*facing*(.47f+.71f*lift+.17f*s(.61f,-.21f,N.z))*(1-.52f*s(18,23,q.y));
  c+=V(118,159,97)*(caustic+.071f*diffuse)*warmEdge*(.38f+.47f*glow);
  c+=V(35,41,22)*s(-7,-16,q.x)*s(-14,-1,q.y)*s(25,14,q.y)*bank*up*s(7,16,q.z);
  c+=V(46,43,25)*s(13,19,q.x)*bell((arc-19.1f)/1.48f)*glow*facing;
  c+=V(44,27,18)*up*facing*s(-9,-19,q.x)*s(-9,6,q.y)*(1-glow);
  c+=V(47,39,21)*s(2,14,q.y)*s(23,16,q.y)*up*glow*s(4,11,q.z);
  c+=V(28,26,18)*diffuse*warmEdge*(.31f+.61f*glow);
  float underThumb=bell((q.x+17.05f+.31f*q.y+.027f*sq(q.y))/1.77f);
  underThumb*=s(-19.f,-11.f,q.y)*s(12.f,1.f,q.y)*s(6,13,q.z)*s(24,16,q.z);
  c+=V(25,31,17)*underThumb*up*(.49f+.71f*glow);
  c+=V(6,13,5)*up*glow*spot((q.x+14)/7.f,(q.y-1.f)/13.6f)*s(6,14,q.z)*s(22,16,q.z);
  float traceThumb=spot((q.x+12.7f)/3.6f,(q.y+7.1f)/9.4f);
  c=mix(c,V(147,22,17)+V(55,19,4)*glow,sat(traceThumb*1.83f+.18f*notch)*palm);
  c*=.988f+.017f*noise(q*.71f)+.013f*noise(q*1.31f);
  c+=V(31,18,9)*thumb*s(.11f,-.83f,N.y)*up;
  c*=1-.22f*thumb*(1-arc*.019f)*s(.73f,.22f,N.x);
  c*=1-.24f*bank*(1-glow)*s(24.f,32.f,q.z);
  c*=1-.37f*fall*thumb*(1-s(.12f,.95f,N.x));
  c*=1-.22f*up*s(6,12,q.x)*s(-32,-19,q.y)*s(8,-1,q.y);
  c*=1-.24f*finger*(1-glow)*s(-38,-21,q.y);
  c+=V(16,19,10)*pad*s(.37f,.96f,N.x)*finger;
  c*=1-.12f*recoil;
  if(q.z>6&&q.y>-17&&abs(q.x)<12&&q.y<14){
   float drift=1.84f*pad-.72f*bank;
   q.x-=drift;
   float center=1.05f-.12f*q.y+.93f*cosf((q.y+3)*.39f)+.53f*n.y+.63f*sinf(a.t*.073f);
   float coil=rad((q.x-3)*.72f,q.y-5.6f-(q.x-1)*.33f)+.26f*noise(q*.39f);
   float thread=bell((q.x-center)/.969f)*s(5,-4,q.y)*s(-17,-11,q.y);
   thread+=.85f*bell((q.x-center-1.07f)/.67f)*s(1,-3,q.y)*s(-14,-8,q.y);
   float fold=bell((coil-4.41f)/1.03f)*s(10,1,q.x);
   float ridge=spot((q.x-2)/3.7f,(q.y-.87f)/3.1f)*1.3f;
   ridge+=spot((q.x-5.1f)/2.14f,(q.y+1.3f)/4.1f)*.96f;
   float trace=sat(thread+1.18f*fold+ridge);
   float bulge=spot((q.x-3.41f)/3.47f,(q.y-2.51f)/3.67f);
   trace=sat(trace+.87f*bulge);
   trace+=.62f*spot((q.x-6.46f)/2.06f,(q.y-1.11f)/1.97f);
   c=mix(c,V(106,15,12)+V(33,3,6)*glow,sat(trace));
   c+=V(271,211,158)*spot((q.x-4.52f)/1.27f,(q.y+.67f)/1.83f)*(.67f+.31f*glow);
   c+=V(143,118,86)*spot((q.x-.7f)/2.11f,(q.y+10.3f)/4.6f)*(.37f+.74f*glow);
   c+=V(151,121,101)*spot((q.x-1.17f)/1.23f,(q.y+6.7f)/1.56f)*up;
   c+=V(123,96,73)*bell((coil-5.67f)/.97f)*s(2,6,q.x)*s(4,9,q.y)*up*glow;
   c+=V(77,72,43)*spot((q.x-7.3f)/1.31f,(q.y-5.35f)/1.41f)*glow;
  }
  c+=V(29,4,1)*s(9,22,q.y)*up*glow*s(-2,9,q.z);
  float wrist=s(17,31,q.y)*s(-3,9,q.z);
  c=mix(c,V(98,26,24)+V(86,1,0)*glow*s(33,23,q.y),wrist*up*.67f);
  c*=1-.21f*s(185,194,a.t);
  c*=1-.27f*sink*s(8,-17,q.y);
  c*=1-.49f*recoil*s(23,5,-q.y)*s(-.49f,.53f,N.z);
  c*=1-.24f*recoil;
  c+=V(27,12,8)*bank*s(.61f,.98f,N.x)*up*cap;
  // A broad subsurface rim softens the knuckle term along a digit.
  V shaft=V(136,47,34)+V(91,38,27)*s(-.78f,.31f,N.x);
  shaft+=V(65,116,69)*s(.34f,.79f,N.x-.13f*N.y);
  shaft+=V(71,71,46)*s(.65f,1.f,N.x)*tip;
  shaft+=V(38,31,13)*s(-.38f,-.91f,N.y)*tip;
  c=mix(c,shaft,(.18f+.46f*glow)*s(-14,-39,q.y)*up);
  c*=1-.15f*s(138,149,a.t)*s(165,150,a.t);
  return mix(c,V(87,45,31)*(.63f+.57f*direct),a.plant);
 }
 void draw(){
  if(a.plant>.996f)return;
  if(eye.shadowOnly){
    eye.ball(H.o,V(26,27,15),H.b,[](V,V,float,float){return Coat{};},18);
    for(int i=0;i<count;++i) {
      const Segment& d=parts[i];
      eye.sweep([&](float u){return H*d.at(u);},H.b.z,[&](float,float u){return V(d.radius+u*d.dr);},
                [](V,V,float,float){return Coat{};},5,12);
    }
    return;
  }
  const V ray=H.b.inv(-Z);
  int r=int(87*eye.r),y0=int(H.o.y*eye.r);
  for(int y=max(0,y0-r);y<min(y0+r,eye.h);++y){
   float scan=(y+.5f)/eye.r; Band band=bounds(scan);
   int startX=max(0,int(band.left*eye.r)),endX=min(eye.w,int(band.right*eye.r)+1);
   for(int x=startX;x<endX;++x){
   V screen=V((x+.5f)/eye.r,scan,band.front);
   Sample &tap=eye.film[y*eye.w+x];if(tap.z>screen.z)continue;
   V start=H.local(screen);
   float t=0;
   for(int k=0;k<70;++k){
    V q=start+ray*t;
    float d=surface(q)+a.plant*10.8f;
    if(d<.075f){
     float depth=screen.z-t;
     if(depth>tap.z&&screen.y<469+.095f*depth){
      tap.c=power(skin(q,normal(q)));tap.z=depth;tap.tag=Palm;
     }
     break;
    }
    t+=d;if(screen.z-t<band.back||screen.z-t<=tap.z)break;
   }
   }
  }
  // Short translucent fibres follow the actual capsule surfaces. They
  // catch the flame at the margins and darken on the shadowed palm.
  eye.current=Palm;
  float plant=1-a.plant;
  auto fibre=[&](V q,V guide,float length,unsigned id,float width){
    float distance=surface(q)+a.plant*10.8f;
    if(distance< -3.f||distance>3.f)return;
    V localN=normal(q);
    V p=H*(q-localN*distance);
    V n=H.b*localN;
    if(n.z<-.49f)return;
    if(q.z>5&&localN.z>.35f&&q.y>-23.f&&q.y<21.7f)return;
    V dir=norm(onPlane(H.b*guide,n)+n*.56f);
    float hit=dot(n,norm(a.flame-p));
    float rim=s(.54f,-.15f,n.z);
    V c=mix(V(122,34,21),V(198,68,49),s(-.36f,.61f,hit));
    c+=V(29,8,6)*warm;
    c+=V(129,136,106)*warm*rim*s(-.36f,.53f,hit);
    c+=V(71,34,14)*warm*rim;
    c+=V(73,61,38)*a.palm*rim*s(-.14f,.81f,hit);
    c+=V(46,44,32)*a.palm*warm*s(.27f,.81f,n.x);
    c*=1-.41f*s(.5f,.04f,n.x)*s(-.53f,.51f,-n.y);
    c+=V(59,47,26)*warm*s(-.04f,.82f,n.x)*s(-.51f,1.f,hit);
    c*=.68f+.32f*a.palm;
    if(q.y>7)c*=.61f;
    float cuff=s(12.7f,19.3f,q.y);
    c=mix(c,V(82,24,23)+V(93,9,7)*a.palm+V(66,19,11)*s(.11f,.84f,hit),cuff);
    dir=norm(mix(dir,norm(V(-.71f,.92f,.31f)+n*.42f),cuff*.83f));
    c*=1-.36f*s(9,21,q.y)*a.palm;
    c+=V(51,31,16)*a.palm*rim*s(-.03f,-.71f,n.y);
    Knot root{};root.p=p;root.d=dir;root.n=n;root.length=length;
    float tuft=s(-.4f,.23f,hit)*rim;
    length*=.94f+.69f*tuft;
    eye.fibre(p,n,dir,V(),c,V(.27f,.44f,.56f),root,id+12,length*plant,.16f,width,.21f,id);
  };
  for(unsigned i=0;i<7839;++i){
    unsigned id=hashU(i*8171u);
    float y=rnd(id),theta=tau*uni(id+3);
    V p(sinf(theta)*cap(y)*25,26.f*y,cosf(theta)*cap(y)*15);
    if(y<-.54f)continue;
    fibre(p,norm(V(.032f*p.x,-1.f,.043f*p.z)),3.8f+5.2f*s(-8,26,p.y),id,.28f);
  }
  // Longer, swept-down hairs make a continuous cuff from the heel
  // to the furred wrist. The fingers retain their much shorter nap.
  const Segment& heel=parts[count-1];
  eye.current=BackArm;
  for(unsigned i=0;i<4207;++i){
   unsigned seed=hashU(i*131017u+917361u);
   float t=uni(seed),r=heel.radius+t*heel.dr;
   float a=tau*uni(seed+1);
   V lateral=perpendicular(norm(heel.axis)),up=cross(lateral,norm(heel.axis));
   V q=heel.at(t)+r*(lateral*sinf(a)+up*cosf(a));
   if(q.y<13.f)continue;
   V dir=norm(heel.axis);
   fibre(q,dir,3.41f+3.82f*uni(seed+2),seed,.21f);
  }
  eye.current=Palm;
  for(int k=0;k<count;++k){
   auto& b=parts[k];
   V tangent=norm(b.axis),side=perpendicular(tangent),along=cross(tangent,side);
   for(unsigned j=0;j<893;++j){
    unsigned id=hashU(k*998127u+j*587u+326u);
    float angle=uni(id)*tau,t=uni(id+1);
    V p=b.at(t)+(side*sinf(angle)+along*cosf(angle))*(b.radius+t*b.dr);
    if(k%3==2&&j%3==1){
     float z=t;
     p=b.base+b.axis+(tangent*z+(side*sinf(angle)+along*cosf(angle))*cap(z))*(b.radius+b.dr);
    }
    fibre(p,tangent,1.32f+.73f*rnd(id+27),id,.106f);
   }
  }
 }
};
