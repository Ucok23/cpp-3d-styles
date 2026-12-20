#pragma once
// Local shading model for the vertical faces of the two principal rollers.
// Included in Surf. The large-scale surface supplies real normals. Smaller
// folds roll down the face, stretching and carrying foam as they travel.
 V roller(float x,float v,WaterLine e,V n,V r,V dry,float rough,float small,float fire,
          float haze,float spark,float glare,float ridge)const {
  float y=v-ce*e.h;
  float axis=.74f*e.run+.26f*e.lip;
  float u=x+17.f*t-49.f*clamp(t-2.45f,0.f,3.63f)-6*sinf(2.63f*t);
  float z=v-.44f*e.h-13*t-9*clamp(t-2.45f,0.f,3.63f);
  float s=waveNoise(.017f*u+.011f*z,.032f*z-.003f*u+.37f*t);
  float p=waveNoise(.022f*u-.012f*z+.14f*s,.076f*z+.004f*u+.19f*s);
  float twist=waveNoise(.043f*u+.048f*z+.27f*p,.069f*z-.031f*u+.17f*s);
  float crimp=waveNoise(.093f*u+.085f*z+.34f*s,.193f*z-.037f*u+.15f*p);
  float foam=clamp(.55f*s+.43f*p+.31f*twist+.29f*crimp+.36f);
  float wavefront=.84f*r.y+.25f*r.x-.11f*r.z;
  float prong=step(.47f,.78f,1-n.y+.083f*twist);
  float film=step(.38f,.77f,e.lip+.08f*p+.11f*twist+.047f*rough);
  float edge=step(.57f,.88f,e.lip+.09f*p);
  float bright=step(.47f,.92f,axis+.21f*twist+.087f*crimp);
  float murk=step(.21f,.92f,1-e.run+.09f*s+.12f*p);
  float through=step(151,299,y);
  float transmitted=clamp(.07f+.72f*through+.39f*murk+.21f*fire+.16f*s-.22f*prong);
  // The shaded side sees the dark table through the coffee. The path
  // shrinks at the foot of the fold, where amber starts to show.
  V espresso=mix(V(4,2,2),V(32,12,5),step(.08f,.52f,transmitted));
  espresso=mix(espresso,V(107,42,11),step(.43f,1.17f,transmitted));
  espresso*=.86f+.14f*s+.07f*p+.11f*haze;
  espresso+=V(119,52,16)*step(273,337,y)*(.59f+.31f*fire);
  espresso*=1-.54f*step(.27f,.78f,-p*.54f-s*.66f+.22f*twist);
  float tangle=.34f*p+.31f*twist+.17f*crimp+.21f*ridge+.082f*small;
  float mask=step(.01f,.41f,.33f*fire+.38f*s+.29f*haze+.28f*twist+.17f*crimp);
  float frontCard=step(.16f,.61f,wavefront+.26f*s+.11f*p)*step(-.29f,.53f,r.z+.1f*twist);
  float glint=step(.34f,.67f,tangle+.46f*frontCard+.73f*glare+.23f*mask);
  float fracture=step(.21f,.57f,tangle+.48f*mask-.09f*s);
  float reflection=step(-.03f,.22f,.58f*s+.51f*fire+.38f*p+.25f*twist+.23f*crimp+.14f*rough);
  float cleave=step(.29f,.86f,.32f*prong+.51f*foam+.24f*glint);
  // Flecks cling to a narrow belt of crema. In deep liquid they part and
  // leave channels of pure reflection with small amber cavities between.
  float rain=step(.26f,.71f,.31f*rough+.53f*twist+.36f*crimp+.16f*spark+.2f*small+.27f*fire);
  float holes=step(.19f,.61f,-.31f*twist-.37f*crimp-.49f*p-.32f*fire+.22f*small);
  V white=V(251,250,246)+V(9,8,7)*rough;
  V amber=mix(V(66,24,5),V(217,156,79),step(.09f,.79f,.45f+.31f*fire+.36f*s+.23f*p));
  amber+=V(43,61,63)*(foam*.46f+.46f*bright);
  float tide=step(1.66f,2.8f,t)*step(5.03f,4.19f,t);
  float rinse=step(2.08f,2.83f,t)*step(4.96f,4.1f,t);
  float clear=step(4.1f,4.98f,t)*step(5.87f,5.34f,t);
  float lace=clamp(.49f*glint+.53f*cleave+.38f*fracture+.41f*rain);
  float ground=clamp(.19f+.61f*step(287,116,x)+.21f*mask);
  V bubbled=mix(dry,amber,.27f*(1-clamp(.34f*bright+.49f*foam)));
  bubbled=mix(bubbled,V(239,234,219),.19f*bright);
  bubbled=mix(bubbled,espresso,holes*clamp(.47f+.37f*tide+.17f*prong));
  bubbled=mix(bubbled,white,clamp(.36f*rain+.34f*film+.31f*lace+.44f*glint*foam));
  bubbled+=V(32,27,17)*(.4f*twist+.39f*crimp+.36f*p+.21f*small);
  float spill=clamp(.75f*step(243,103,x)+.51f*step(183,262,y)+.19f*mask);
  float oil=clamp(.18f+.79f*rinse+.21f*ground);
  V ripple=mix(espresso,white,clamp(reflection*.69f+.35f*glint+.29f*rain+.35f*step(.57f,.92f,foam)));
  V foamSheet=mix(bubbled,ripple,clamp(oil*step(.73f,.17f,axis)*(.64f+.42f*ground)));
  // At the crossing the roller turns almost edge-on. The overhead
  // reflection narrows to a sharp white thread above a long dark face.
  float crown=step(82,219,x)*step(461,386,x)*step(2.79f,3.68f,t);
  float window=clamp(.027f+.71f*step(251,98,x)+.76f*step(390,489,x)+.49f*spill*rinse);
  window*=1-.91f*crown;
  V face=mix(espresso,white,glint*window*clamp(.13f+.74f*fracture+.21f*prong));
  face=mix(face,white,clamp((film*.61f+edge*.44f)*(.47f+.5f*step(3.15f,4.18f,t))));
  face=mix(face,white,clamp(.48f*rain+.79f*mask)*clamp(.27f+.95f*ground)*step(171,238,y)*rinse*(1-crown));
  float groove=waveNoise((x-31*t)*.038f-.022f*y+.22f*s+.15f*haze,.018f*y-.38f*t+.11f*p);
  float trail=step(.16f,.63f,groove+.087f*p+.29f*twist)*step(.2f,.73f,through);
  face*=1-.39f*crown*trail*(1-film);
  face+=V(29,11,3)*crown*step(189,269,y)*step(.42f,-.31f,groove)*through;
  face*=V(1)-V(.42f,.29f,.22f)*crown*(1-film);
  float facing=step(.26f,.61f,e.lip+.041f*twist+.029f*crimp);
  float sparkle=step(.26f,.61f,groove+.16f*s+.37f*p)*step(.17f,.58f,e.run);
  face=mix(face,white,(.43f+.37f*sparkle)*facing*step(2.6f,4.f,t));
  face*=.91f+.15f*step(.24f,.75f,foam);
  face+=V(87,68,52)*(.13f*crimp+.18f*rough)*mask*(1-clear);
  float shoulder=step(2.48f,3.19f,t)*step(4.88f,3.98f,t);
  float pore=step(-.08f,.31f,.53f*fire+.26f*twist+.22f*p+.29f*rough);
  float icy=step(317,113,x)*(.39f+.12f*haze+.16f*fire)*shoulder;
  V surf=mix(V(114,69,31),V(247,237,212),clamp(.69f+.36f*fire+.18f*twist+.21f*p));
  V plate=mix(white,espresso,step(.09f,.68f,.48f*pore+.28f*mask+.29f*glint+.39f*twist-.08f));
  float parted=step(.36f,.83f,axis+.18f*p+.12f*twist+.10f*rough);
  foamSheet=mix(foamSheet,mix(plate,surf,parted),clamp(icy));
  float wet=step(.17f,.81f,e.breaker+.14f*twist+.07f*p+.19f*crown);
  float spike=step(141,73,x)*shoulder*step(184,253,y);
  float catchLight=step(.22f,.71f,glint+.23f*twist+.21f*crimp);
  face=mix(face,plate,.69f*spike*catchLight);
  float trace=step(311,163,x)*step(2.91f,3.77f,t)*step(5.19f,4.66f,t);
  face=mix(face,white,trace*step(.36f,.58f,e.lip+.04f*s+.04f*twist)*.97f);
  float amberLine=step(193,290,y)*crown*step(3.85f,5,t)*(1-film);
  face+=V(16,6,2)*amberLine;
  V cold=mix(foamSheet,face,wet);
  if(t>2.51f&&t<5.44f){
   // The first shoulder is a wet, dark curl with a bleached band on
   // either side. Its left end turns toward the window before the rest,
   // which opens up a moving pocket of silver, then nearly clear amber.
   float extent=step(2.51f,2.94f,t)*step(5.44f,4.74f,t);
   float retreat=step(3.2f,4.37f,t);
   float port=step(346-51*retreat,153-48*retreat,x);
   float other=step(391,472,x);
   float tip=step(152,222,x)*step(431,366,x);
   float forward=step(.12f,.67f,e.breaker);
   float depth=max(0.f,e.breakDepth);
   float reach=step(2.86f,3.54f,t);
   float rim=step(6.2f,2.f,depth+.53f*rough+.63f*small);
   float middle=step(3.61f,4.42f,t);
   float u1=x-31.3f*(t-3.8f),z1=.73f*y+.27f*v-18.2f*(t-3.83f);
   float low=waveNoise(.012f*u1+.01f*z1,.026f*z1-.003f*u1);
   float ripple=waveNoise(.024f*u1-.017f*z1+.31f*low,.094f*z1+.024f*u1+.21f*twist);
   float v2=waveNoise(.057f*u1+.064f*z1+.26f*ripple,.13f*z1-.023f*u1+.17f*low);
   float milk=step(.23f,.65f,.53f*twist+.39f*s+.31f*p+.21f*crimp+.18f*low);
   float coffee=step(-.23f,.25f,.26f*fire+.54f*ripple+.21f*low+.23f*rough+.17f*v2);
   float chroma=step(.13f,.8f,.57f*low+.47f*s+.21f*ripple+.16f*ridge+.37f);
   V dark=mix(V(4,2,2),V(47,17,5),chroma);
   V copper=mix(dark,V(119,51,13),step(197,305,y)*(.51f+.37f*fire+.23f*low));
   copper=mix(copper,V(7,3,3),step(.11f,.77f,p-.23f*low+.34f*twist)*.81f);
   float line=step(-.09f,.37f,.51f*low+.21f*small+.37f*v2+.39f*ripple+.17f*haze);
   float spot=step(.01f,.31f,.53f*line+.34f*glare+.21f*rough+.41f*coffee+.24f*glint-.47f);
   V silver=mix(copper,white,spot);
   float lens=step(12,45,depth)*(.37f+.63f*step(2.57f,3.08f,t));
   float band=step(13.f+15.f*(1-reach)+5.f*ripple+3.1f*twist,6.f,depth);
   V head=mix(V(128,76,38),V(248,233,193),clamp(.56f+.25f*s+.31f*fire+.29f*v2+.34f*crimp+.31f*p));
   head=mix(head,white,clamp(.26f+.38f*glint+.16f*ripple+.23f*crimp));
   head=mix(head,copper,milk*step(.29f,.87f,-low-.48f*p+.11f*rough));
   float wash=clamp(.33f+.64f*port+.59f*other-.52f*forward);
   V deck=mix(silver,head,band);
   float dusk=step(269,367,x+18*low+15*s-31.f*retreat);
   float high=step(311,94,x+14*low);
   V shadow=mix(copper,dark,.67f*step(289,208,y));
   shadow+=V(39,14,4)*step(156,242,y)*step(337,163,x)*.71f;
   shadow=mix(shadow,silver,lens*step(224,62,x)*.86f);
   float fracture=step(.39f,.84f,.61f*twist+.23f*rough+.27f*small+.31f*glare);
   float crest=step(.21f,.61f,forward+tip*middle);
   shadow=mix(shadow,white,clamp(.61f*rim*(.11f+.94f*reach)+fracture*.64f*(.37f+.41f*lens)));
   float track=step(2.85f,3.76f,t)*step(410,276,x);
   shadow=mix(shadow,white,rim*track*.91f);
   deck=mix(deck,shadow,clamp(crest-.43f*high+.18f*dusk));
   float sugar=step(.23f,.69f,.49f*twist+.38f*v2+.17f*low+.18f*rough);
   V right=mix(mix(V(143,66,17),V(238,199,134),clamp(.53f+.34f*s+.24f*p+.17f*fire)),head,step(313,199,y));
   right=mix(right,white,clamp(.48f+.44f*line+.27f*glare-.49f*sugar));
   right=mix(right,espresso,step(.13f,.83f,sugar-.21f*glare-.41f*low)*.51f);
   deck=mix(deck,right,other*(.97f-.22f*forward));
   float cool=step(123,41,x)*step(198,141,y)*step(2.68f,3.f,t);
   deck=mix(deck,mix(dark,white,fracture),cool);
   cold=mix(cold,deck,extent*clamp(.49f+.23f*wash+.21f*other+.16f*port+.13f*tip));
  }
  // The second swell has a deep rust-coloured foot. Light transmitted
  // through the thin summit is pale honey, lifted by a few cream patches.
  float gold=step(.69f,.94f,e.gold);
  float thickness=clamp(.91f*e.run+.085f*p+.053f*s+.047f*crimp+.032f*twist);
  float dark=step(.46f,.11f,thickness);
  float sunlit=step(.28f,.86f,thickness+.19f*s+.14f*fire);
  V honey=mix(V(31,9,3),V(163,69,14),step(.11f,.52f,thickness));
  honey=mix(honey,V(233,169,92),step(.27f,.78f,thickness));
  honey=mix(honey,V(255,239,187),step(.54f,.94f,thickness+.08f*s));
  honey+=V(29,23,19)*(.52f*p+.48f*twist+.27f*small+.49f*fire)*sunlit;
  honey=mix(honey,bubbled,clamp(.49f*film+.35f*rain+.77f*opening)*(.45f+.55f*sunlit));
  honey=mix(honey,mix(V(6,2,1),espresso,.19f),.92f*dark);
  float width=step(315,124,x);
  honey=mix(honey,white,clamp(.087f+.68f*width+.14f*opening)*step(.21f,.64f,tangle+.33f*glint+.11f*s)*dark);
  float point=step(7.46f,7.85f,t)*step(8.95f,8.53f,t);
  float narrow=step(7.83f,8.46f,t);
  float crest=step(.51f,.93f,axis)*bell((x-278+3.1f*p)/(32-18*narrow));
  float ribbon=step(7.09f,7.67f,t)*step(10.9f,9.7f,t);
  float seam=step(.3f,.89f,e.run)*step(.14f,.93f,axis+.14f*s);
  float mottle=step(.37f,.82f,.49f+.29f*s+.24f*fire+.31f*p+.13f*rough);
  float heel=step(.0f,.83f,e.run);
  V butter=mix(V(151,62,12),V(239,172,85),clamp(.44f+.37f*mottle+.29f*heel));
  butter=mix(butter,V(244,216,162),clamp(.71f*seam+.58f*heel*mottle));
  butter+=V(27,28,23)*(.37f*p+.43f*twist+.26f*crimp+.21f*fire);
  float topping=step(6,43,e.swell);
  float center=bell((x-277+6.1f*s)/(83-31*narrow));
  honey=mix(honey,butter,ribbon*topping*clamp(.53f+.37f*center+.21f*step(102,302,x)));
  honey*=V(1)-V(.62f,.73f,.78f)*dark*ribbon*(1-center*.71f)*step(211,430,x);
  float dipped=point*center*step(232,176,y+11*twist+6*fire);
  honey=mix(honey,mix(espresso,V(96,47,24),.41f),clamp(point*crest*.73f+.81f*dipped));
  float milk=point*.43f*step(.29f,.73f,mottle)*step(.81f,.23f,center);
  honey=mix(honey,V(245,219,169),milk*seam);
  honey=mix(honey,espresso,point*bell((x-277)/(44.f-18*narrow))*step(224,182,y+.71f*twist)*.54f);
  float foundation=step(.57f,.09f,e.run)*ribbon*step(7.64f,8.19f,t);
  V glazeBase=mix(espresso,mix(V(3,2,2),V(52,14,4),.41f+.29f*fire),.73f);
  glazeBase=mix(glazeBase,white,step(.29f,.73f,mask+.29f*twist+.17f*small)*step(278,84,x));
  honey=mix(honey,glazeBase,foundation*clamp(.51f+.47f*step(257,476,x)));
  float sugar=step(.36f,.76f,e.run)*step(.57f,.13f,axis)*ribbon;
  honey+=V(31,21,9)*sugar*step(277,131,x);
  if(t>13.14f){
   float arrival=step(13.14f,13.83f,t);
   float cap=step(.37f,.88f,e.run+.21f*twist+.18f*fire);
   float top=step(.36f,.84f,axis+.14f*s+.04f*p);
   V cream=mix(V(131,77,33),V(239,219,169),clamp(.64f+.21f*fire+.21f*p+.15f*top+.18f*small));
   cream=mix(cream,V(255,243,204),.61f*top);
   cream=mix(cream,V(67,31,13),holes*.57f);
   V vat=mix(espresso,white,clamp(.69f*glare+.27f*glint+.46f*lace));
   vat=mix(vat,V(138,48,8),step(226,325,y)*step(154,276,x)*.56f);
   cold=mix(cold,mix(vat,cream,clamp(.39f*top+.74f*cap)),arrival);
  }
  return capped(mix(cold,honey,gold));
 }
