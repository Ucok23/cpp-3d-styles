#pragma once
// The return crest is very dark below a thin skin of aerated caramel.
// Measure the distance a particle has drained down the advancing face
// in the cross section, so the cap keeps its thickness as the lip folds.
 V returningCrest(float x,float v,WaterLine e,V n,V r,V dry,float rough,float small,float fire,
                 float haze,float spark,float glare,float ridge)const{
  float y=v-ce*e.h;
  float f=t*30;
  float lift=e.breakHeight;
  float depth=max(0.f,e.breakDepth);
  float k=clamp(depth/(lift*ce+7));
  float left=step(336,113,x);
  float right=step(309,505,x);
  float bend=step(236,251,f);
  float back=step(264,286,f);
  float final=step(275,300,f);
  float hook=step(246,256,f)*step(269,256,f);
  float slip=step(124,256,x)*step(204,263,y);
  float run=mix(13.93f+28.1f*left,-17.f,slip);
  run=mix(run,-33.9f,step(382,493,x));
  float u=x+(t-8.47f)*run-6.41f*sinf(t*2.21f+x*.036f)+9.4f*k;
  float z=.87f*y+.13f*v-(t-8.47f)*(19.f-11.f*right);
  float roll=waveNoise(.021f*u-.011f*z,.023f*z+.0081f*u+.29f*t);
  float fold=waveNoise(.029f*u+.013f*z+.21f*roll,.078f*z-.017f*u+.13f*fire);
  float crease=waveNoise(.043f*u+.068f*z+.47f*fold,.096f*z-.039f*u+.39f*roll);
  float beads=waveNoise(.099f*u-.067f*z+.22f*crease,.187f*z+.041f*u-.13f*fold);
  float drag=.31f*crease+.35f*fold+.22f*beads+.21f*rough;
  float bubbles=.41f*crease+.27f*fold+.47f*beads+.31f*small;
  // The bright window is almost tangent to the left side of this fold.
  // Broken filaments cross the normal, stretching its reflection along
  // the pressure ridge. Opposite that, the black flag fills the view.
  float lamp=.47f*glare+.17f*haze+.14f*spark+.43f*r.y-.18f*r.x+.063f*small;
  float curtain=.31f*fire+.43f*roll+.21f*drag+.24f*haze;
  float band=step(.13f,.42f,drag+.16f*roll+.24f*lamp);
  float spill=step(.22f,.63f,curtain+.54f*band+.14f*crease);
  float fill=step(287,112,x)*(.87f+.14f*left);
  float edge=step(.36f,.91f,lamp+.57f*spill+.19f*bubbles);
  float mirror=step(.21f,.73f,spill*.61f+.49f*edge+.29f*glare+.13f*small+.11f*rough);
  float wet=step(4,22,depth);
  float plate=clamp(.036f+.76f*fill+.15f*back+.28f*final-.11f*right);
  float runnels=step(.15f,.63f,roll+.38f*fold+.31f*beads)*step(.08f,.63f,k);
  float flare=step(.39f,.91f,drag+.29f*spill+.31f*glare+.19f*roll);
  float reflect=clamp(plate*(.86f*mirror+.33f*edge+.29f*band+.61f*flare));
  reflect*=1-.81f*right*(1-final);
  reflect*=.57f+.43f*step(.27f,.81f,edge+.23f*roll);
  // Amber is visible only through the thinner pockets at the base.
  float through=clamp(.14f+.18f*fire+.13f*crease+.12f*fold+.18f*roll+.24f*k+.21f*left-.17f*right);
  float trough=step(217,302,y)*step(512,264,x);
  through+=.21f*trough-.17f*runnels;
  V liquid=mix(V(4,2,2),V(56,18,5),step(.06f,.39f,through));
  liquid=mix(liquid,V(92,37,9),step(.43f,.98f,through));
  liquid*=V(1)-V(.27f,.36f,.39f)*right*(.81f-.31f*k);
  liquid+=V(53,26,9)*step(.91f,.38f,k)*right*step(.1f,.57f,roll+.17f*ridge);
  liquid+=V(28,14,7)*trough*step(.53f,.86f,through);
  V silver=V(251,249,246)+V(12,12,11)*rough;
  V face=mix(liquid,silver,reflect);
  // The central jet strands a narrow black thread. Larger caps hang
  // over the left lobe and remain attached to the returning right edge.
  float axis=x-277+2.1f*roll+2.38f*crease;
  float point=bell(axis/(24-14*hook))*step(222,236,f)*step(263,249,f);
  float tongue=bell(axis/(14-9*hook))*hook*step(259,194,y);
  float floatOn=step(212,226,f);
  float growth=step(221,235,f);
  float split=step(234,245,f);
  float fragile=step(221,237,f)*step(258,246,f);
  float center=bell(axis/(83-49*hook));
  float width=11.f+6.f*left+4.3f*roll+4.1f*drag;
  width+=center*(18.f+26.f*split)*fragile;
  width+=left*30.f*bend+19.f*right*step(244,256,f);
  width-=right*6.8f*step(226,247,f)*step(261,247,f);
  width=clamp(width,3.7f,77.f);
  width*=1-.16f*final;
  width+=step(273,281,f)*step(307,292,f)*bell((x-384)/57)*19.f;
  float distance=depth-3.15f*drag-1.8f*bubbles-3.23f*roll;
  float bubbleLine=step(1.27f*width+3,.59f*width,distance);
  float pressure=step(19,69,lift);
  float cling=step(.21f,.81f,.51f+.27f*fold+.47f*crease+.19f*small+.23f*beads+.36f*left);
  float cap=step(238,178,y+8*roll);
  float stroke=step(.03f,.63f,drag+.32f*roll+.53f*lift/146.f);
  float active=clamp(.22f+.31f*cling+.61f*growth*center+.53f*bend*left+.51f*bend*right+.61f*cap+.073f*beads);
  active*=1-.91f*step(436,512,x)*step(164,229,y)*step(255,245,f);
  active=max(active,step(233,245,f)*step(.91f,.37f,k)*step(153,250,x)*step(494,257,x));
  active=max(active,.88f*step(273,284,f)*step(251,369,x));
  float foam=clamp(bubbleLine*active*(.22f+.78f*pressure)*floatOn);
  float creamHold=step(222,231,f)*step(266,253,f)*step(245,143,y)*step(166,237,x)*step(434,336,x);
  foam=max(foam,step(.86f,.42f,k)*creamHold);
  float scraps=step(.33f,.73f,bubbles+.37f*fold+.11f*roll)*step(.46f,.22f,k);
  foam=clamp(foam+scraps*.28f*stroke);
  float light=clamp(.79f+.12f*fire+.14f*roll+.072f*fold+.091f*crease+.065f*beads-.43f*step(0,width+7,depth));
  light+=.13f*left-.12f*right*(1-final);
  V tan=mix(V(83,29,6),V(194,100,27),step(.03f,.53f,light));
  tan=mix(tan,V(246,184,95),step(.3f,.75f,light));
  tan=mix(tan,V(255,231,187),step(.64f,1.f,light));
  tan+=V(29,27,24)*(.28f*crease+.17f*bubbles+.31f*rough);
  float pock=step(.13f,.62f,-.69f*drag-.24f*fire-.31f*small+.16f*beads);
  float margin=step(.39f,.86f,distance/width)*step(1.41f,.86f,distance/width);
  tan=mix(tan,liquid,clamp(pock*(.046f+.38f*margin+.17f*right)));
  tan=mix(tan,dry,clamp(.10f*stroke+.09f*edge+.35f*final+.24f*left*cap));
  float hold=step(5.6f,39.f,lift)*step(1.13f,.29f,distance/width);
  float foldOver=step(446,523,x)*step(231,251,f)*step(277,264,f);
  tan=mix(tan,V(253,230,181),foldOver*step(.72f,.23f,distance/width)*(.46f+.31f*roll));
  foam=max(foam,hold*clamp(.27f+.31f*left+.27f*bend+.36f*center));
  float sheet=step(492,307,x)*step(104,147,x)*step(212,233,f)*step(266,249,f);
  float thin=step(224,267,y+11*roll+4*fire);
  foam*=1-.91f*sheet*thin;
  V color=mix(face,tan,foam);
  float polish=step(.31f,.91f,roll+.63f*crease+.17f*beads+.34f*glare);
  color=mix(color,silver,clamp(.33f*left*polish*step(18,54,depth)+.26f*final*edge));
  float streak=waveNoise(.012f*(x-22*t)+.37f*roll,.079f*(y-11*t)-.012f*x+.29f*fold);
  float ice=step(.07f,.4f,streak+.22f*crease+.14f*beads)*step(11,43,depth);
  color=mix(color,silver,ice*step(388,187,x)*.77f*step(215,265,y));
  float tip=step(197,167,y+4*roll+4*beads)*point;
  tip=max(tip,step(193,171,y)*step(225,241,f)*step(258,247,f)*bell(axis/12));
  color=mix(color,mix(V(13,6,6),V(87,43,18),.61f+.21f*crease),clamp(.93f*tip+.86f*tongue));
  float line=step(.02f,.31f,.17f*roll+.31f*crease+.46f*glare);
  float rim=step(5.18f,.11f,depth+.73f*drag);
  color=mix(color,silver,clamp(rim*line*(.63f+.29f*edge)*(.26f+.71f*hook+.61f*wet+.48f*right+.53f*final)));
  float bead=step(.15f,.7f,roll+.29f*fire+.36f*rough+.07f*small);
  color=mix(color,silver,step(10,0,depth)*step(333,477,x)*bead*.77f);
  float lower=step(326,340,v)*step(237,254,f)*step(274,259,f)*step(331,252,x)*step(239,280,y);
  color=mix(color,mix(V(213,143,67),V(252,223,167),light),lower*.89f);
  return capped(color,289);
 }
