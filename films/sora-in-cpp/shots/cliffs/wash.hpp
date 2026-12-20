#pragma once
// Reflected light at glancing incidence and capillary highlights within
// the footprint of the current sensor pixel. Leave the windward face dark.
inline V anglingLight(V p,V normal,V ray,V ambient,float t,float m,float swell,float gradient,float ripple){
 float x=.869f*p.x+.493f*p.y;
 float y=-.493f*p.x+.869f*p.y;
 float thermal=fb(.027f*x+.11f*t,.087f*y-.25f*t,3);
 float bend=.23f*thermal+.13f*swell;
 float q=fb(.38f*x+.19f*t,.81f*y-.78f*t+bend,3);
 float h1=fb(.73f*x-.24f*t,1.71f*y-1.21f*t+.14f*q,3);
 float h2=N(.94f*x+.41f*t,3.48f*y-1.44f*t+.18f*q);
 float h3=N(1.17f*x+.37f*t,7.1f*y-2.29f*t+.51f*h2);
 float detail=1-S(.17f,.73f,m);
 float ripples=.61f*q+.52f*h1+.47f*h2+.37f*h3*detail;
 float lee=S(130,278,p.y)*S(515,346,p.y);
 float close=S(272,187,p.y);
 float open=S(-29,49,p.x);
 float reflection=sat(-dot(ray,normal));
 float shine=powf(1-reflection,5.f);
 float lobe=sat(.18f-.121f*thermal+.33f*ripples-4.19f*gradient);
 float sparkle=sq(lobe)*(.37f+.83f*shine);
 float patch=gate(y,14,218,71)*S(160,311,p.y)*S(517,386,p.y);
 V light=ambient;
 light+=V(11,12,15)*(lee+.26f*close)*(ripples-.34f*ripple);
 light+=V(8,9,11)*lee*sat(.36f+thermal+.17f*ripples);
 light+=V(28,27,23)*(patch+.31f*lee)*sparkle;
 light+=V(21,27,34)*close*open*(.14f+sparkle)*S(.33f,.87f,ripples+.34f*thermal+.29f*q);
 light+=V(5,8,7)*close*thermal;
 light+=V(4,6,8)*close*open*sat(.28f-2.61f*gradient+.31f*h1+.23f*thermal);
 light-=V(3,3,4)*close*open;
 float streak=S(.43f,.89f,ripples+.41f*thermal-.79f*gradient);
 light+=V(11,12,14)*(close*.31f+lee*.37f)*streak;
 return light;
}
// Old whitewater is channelled between the stacks and the eastern wall.
// The incoming crest is partly shadowed by the outcrops at high tide.
inline V easternFan(V p,float t,V color,V material,const Foam& foam,float distance,float wall,float broad){
 float x=p.x,y=p.y;
 if(x<6||x>165||y<179||y>345)return color;
 float collar=gate(y,226,286,38)*gate(x,34,116,29);
 float toe=spot(p,32,216,37,36);
 float cove=spot(p,43,247,36,49);
 float bank=spot(p,93,267,47,56);
 float point=spot(p,29,251,19,39);
 float drain=spot(p,84,241,25,54);
 float offshore=spot(p,123,277,41,53);
 float eddy=fb(material.x*.093f+.071f*t,material.y*.067f-.079f*t,4);
 float fine=fb(.47f*material.x+.13f*t,.61f*material.y+.21f*t,3);
 float diagonal=dot(p,normalWave)-phaseAt(dot(p,spanWave),t);
 float rising=S(-4,9,diagonal);
 float current=.26f+.31f*sin(.31f*x+.17f*y-.86f*t);
 float crest=S(7.1f,1.3f,diagonal);
 float delay=S(1.14f,4.9f,t);
 float broadening=.31f*collar+.33f*cove+.17f*toe+.21f*bank;
 broadening+=.29f*point+.19f*offshore*(.49f+.47f*delay);
 broadening-=.21f*drain*delay;
 broadening+=.19f*collar*rising;
 broadening+=.17f*spot(p,45,222,36,44)+.11f*bank;
 float edge=S(0,6.9f,distance+1.14f*broad);
 float dark=S(1,13,wall+1.7f*eddy);
 float under=sat(.39f+.43f*edge+.39f*dark);
 float shadow=1-.64f*spot(p,29,283,20,36);
 float clear=sat(broadening)*under*shadow*(1-.66f*crest)*(.83f+.14f*eddy+.17f*fine);
 float energy=sat(.57f+.39f*foam.white+.28f*eddy+.34f*foam.net+.16f*fine+.13f*current);
 V haze=mix(V(115,153,185),V(224,238,245),energy);
 haze+=V(19,18,13)*fine+V(14,13,11)*foam.fine;
 haze+=V(21,16,12)*cove;
 haze+=V(18,16,13)*sinf(.17f*y-.096f*x+.54f*t)*foam.lace;
 V light=mix(color,haze,clear);
 float edgeline=S(.05f,.64f,foam.white+.41f*foam.fine+.63f*foam.net+.37f*fine);
 float basin=gate(x,27,103,31)*gate(y,211,284,41)*S(-.31f,9,diagonal);
 light+=V(29,31,33)*basin*(.39f+.46f*edgeline+.39f*dark)*S(-2,3,distance);
 float surf=sat(.52f-.13f*broad+.23f*foam.net+.29f*foam.lace+.41f*fine);
 float opaque=clear*surf*sat(1.19f*cove+.53f*collar+.39f*bank);
 light=mix(light,V(228,235,248)+V(11,9,7)*foam.fine,opaque);
 light+=V(14,12,8)*clear*sat(.31f+foam.white+.19f*fine);
 float broken=foam.lace*.36f*clear;
 light+=V(19,21,27)*broken;
 return light;
}
// Oblique light penetrates older bubbles. Gaps open first where the
// individual sheets separate. The clearest water remains under the gap
// for part of a second before sediment slides back down the rock.
inline V thinningSheets(const Raft& raft,V p,V material,V color,V water,const Foam& foam,float t,float rough,float wall,float stone,float phase){
 float x=p.x,y=p.y;
 if(x<-136||x>131||y<136||y>316)return color;
 float channel=spot(p,-73,196,64,32)+spot(p,-21,191,57,24);
 float slope=gate(x,-109,8,28)*S(158,177,y+.061f*x+7.1f*rough)*S(244,218,y);
 float draining=spot(p,21,182,51,36)+spot(p,-7,161,31,23);
 float bay=gate(x,29,97,23)*gate(y,224,278,32);
 float mask=max(slope,.69f*channel);
 float apron=max(mask,.93f*draining);
 float exposure=sat(.66f*apron+.35f*bay);
 exposure*=S(.41f,6.17f,wall+1.74f*rough)*S(-1.2f,3.1f,stone);
 exposure*=S(-1.4f,9.3f,phase)*gate(x,-117,112,17)*gate(y,152,299,14);
 if(exposure<.0001f)return color;
 float u=material.x,v=material.y;
 float salt=fb(.69f*u-.21f*v,.58f*v+.47f*u+.24f*t,3);
 float filigree=fb(.91f*u+.29f*v,1.49f*v-.71f*u+.31f*t,3);
 float bubbles=fb(2.31f*u+.14f*salt,2.77f*v+.63f*filigree,3);
 float sheets=raft.sample(x+.116f*salt+.069f*filigree,y+.151f*rough+.11f*filigree);
 float edge=raft.sample(x-.49f,y+.17f*salt)-raft.sample(x+.39f,y-.29f*rough);
 float air=sheets+.091f*salt+.096f*filigree+.083f*bubbles+.043f*foam.mist;
 air+=.159f*bay+.091f*channel-.052f*draining;
 float cream=S(.37f,.61f,air);
 float foamline=S(.19f,.54f,air)*sat(.13f+1.11f*foam.lace+.41f*foam.net+.69f*bubbles);
 float strands=bell((salt+.47f*filigree+.31f*rough)/.11f);
 float lace=S(.058f,.41f,sheets)*strands*sat(.39f+.71f*bubbles+.37f*foam.fine);
 float opacity=sat(max(cream,.84f*foamline)+.37f*lace);
 float age=S(-.23f,5.11f,t);
 float warmth=S(17,-26,x);
 float recess=spot(p,26,254,27,48)+spot(p,3,222,26,21);
 float minerals=gate(x,-115,-39,16)*S(190,218,y+4.1f*rough);
 V floor=mix(V(19,60,76),V(31,53,49),warmth);
 floor=mix(floor,V(67,58,39),minerals);
 floor+=V(19,21,27)*bay;
 floor+=V(21,16,9)*rough+V(12,16,19)*filigree+V(11,11,13)*salt;
 floor+=V(32,17,7)*channel*(1-age);
 floor=mix(floor,water,.26f);
 V scattering=mix(V(174,201,218),V(160,166,173),warmth);
 scattering=mix(scattering,V(230,237,241),bay);
 scattering+=V(23,22,21)*filigree+V(19,17,14)*bubbles+V(13,13,12)*foam.fine;
 scattering+=V(22,21,17)*sat(edge*3.7f)*(.54f+.46f*cream);
 scattering+=V(21,19,24)*channel*(1-age)+V(14,13,9)*channel;
 scattering-=V(14,11,6)*S(.29f,.71f,bay)*S(3.81f,1.03f,t);
 V reflected=mix(floor,scattering,opacity);
 reflected*=1-.42f*recess;
 V base=mix(color,reflected,exposure);
 base+=V(14,12,9)*mask*sat(.29f+1.16f*foam.net+.53f*filigree+.23f*salt);
 return base;
}
// A thin film of small bubbles leaks over the windward side before
// the wave folds over. Short, bright leaks stretch along the falling water.
inline V spillingEdge(V p,float a,float phase,float t,V color){
 if(t>3.19f||a<89||a>264||phase>4||phase<-14||p.z<-.37f)return color;
 float toe=gate(a,117,213,26);
 float run=gate(t,1.27f,2.03f,1.08f)*toe;
 float out=gate(a,194,229,25)*S(1.89f,.31f,t);
 float energy=max(run,out*.41f)*S(-.31f,1.69f,p.z);
 if(energy<.001f)return color;
 float shape=fb(.17f*a-.24f*t,.13f*phase-.57f*t,3);
 float lip=fb(.79f*a+.26f*shape,.23f*phase-1.63f*t,3);
 float drops=N(2.17f*a+.81f*lip,.91f*phase-t*2.7f);
 float advance=S(142,109,a);
 float ledge=phase-.26f-.71f*advance+.37f*shape+.241f*lip+.071f*drops;
 float spill=S(.81f,2.27f,t+.34f*advance);
 float width=.39f+.71f*spill+.24f*advance+.23f*lip;
 float peak=bell(ledge/width)*(.71f+.23f*lip+.26f*shape+.17f*drops);
 float hollow=bell((ledge+3.24f)/3.09f);
 float drip=1-S(.04f,.16f,fabsf(lip+.063f*drops));
 float salt=gate(ledge,-7.31f,-.73f,2.71f)*drip*spill;
 V light=V(231,238,241)+V(11,7,3)*drops;
 V flint=mix(V(8,29,47),V(29,136,142),sat(.43f+.47f*shape+.24f*lip+.46f*advance));
 color=mix(color,flint,.46f*energy*hollow);
 return mix(color,light,sat(energy*(peak+.47f*salt)));
}
// Water pouring back from a toppling front carries small, bright threads
// down its rear face. Integrate their width over the projected footprint.
struct Drawdown {float clear,line,edge;};
inline Drawdown drawdown(float a,float d,float t,float age,float footprint,const Foam& b){
 float falling=pulse(t,4.07f,2.13f)*gate(a,128,181,27);
 float back=gate(d,-21,-5.7f,8.4f)*falling;
 if(back<.0001f)return {};
 float run=max(0.f,-d);
 float eddy=fb(.153f*a+.071f*d,.081f*run-.11f*t,3);
 float jog=fb(a*.23f+.079f*d,.137f*d+.11f*t,3);
 float form=fb(a*.037f,.023f*d+.069f*t,3);
 float travel=run-3.42f*t;
 float span=a+.087f*d+.28f*sin(.43f*d+.23f*a)+.83f*form;
 span+=.67f*eddy+.34f*jog+.23f*b.white-.27f*t;
 float grain=fb(span*.43f,travel*.087f,3);
 float spray=fb(span*.89f+.097f*grain,travel*.171f,3);
 float g=N(.81f*span+.074f*spray+.16f*eddy,.043f*travel);
 float h=N(1.46f*span+.11f*grain-.13f*eddy,.054f*travel+96);
 float mu=.067f+footprint*.26f;
 float thread=(1-S(.014f,mu*1.61f,fabsf(g+.039f*b.fine)));
 float branch=(1-S(.009f,mu*1.83f,fabsf(h-.021f*spray)));
 float channel=S(.03f,.77f,sat(.46f+.74f*eddy+.39f*grain+.47f*form));
 float air=sat(max(thread,.73f*branch)*(.46f+.67f*channel+.39f*spray));
 float variation=.64f+.43f*S(-.17f,.61f,form+.61f*jog+.57f*spray);
 float mantle=gate(d,-19.7f,-4.7f,7.43f);
 float coverage=falling*mantle*sat(.79f+form*.47f+.41f*grain);
 float clear=sat(back*variation*S(.64f,2.07f,age))*(1-.51f*S(143,181,a));
 return {clear,air*coverage,coverage*S(.23f,.84f,spray+.61f*b.net+.37f*form)};
}
// The eastern wing loses height quickly as it climbs onto the shoal.
// Downstream of the stack a small cap remains just above the damped bore.
inline V shoalBreaker(V p,V color,const Foam& f,V parcel,float t,float a,float d,float r){
 if(a<198||a>360||p.y>363||p.x>168)return color;
 float left=S(199,234,a);
 float reach=gate(a,257,317,28)*gate(p.y,216,326,23)*S(153,119,p.x);
 float span=S(306,226,a);
 float charge=S(.87f,3.76f,t)*S(7.81f,4.98f,t);
 float exposure=reach*(.33f+.67f*charge)*S(.21f,3.62f,r+.73f*f.white);
 if(exposure<.0001f)return color;
 float along=dot(parcel,spanWave),normal=dot(parcel,normalWave);
 float roll=fb(.103f*a+.21f*t,.13f*d-.59f*t,4);
 float eddy=fb(.23f*along,.31f*normal+.11f*t,4);
 float curls=fb(.61f*along+.27f*eddy,.49f*normal+.49f*roll,4);
 float fringe=fb(.41f*a+.37f*roll,.14f*d+.11f*t,3);
 float upwash=d-.051f*max(0.f,a-246)-3.2f*roll-1.61f*eddy-.61f*curls;
 float blade=bell((upwash-1.39f)/(2.46f+1.13f*span));
 float body=S(2.51f,-2.7f,upwash)*S(-17,-6,upwash);
 float lee=S(-34,-9,upwash)*S(-3.26f,-14,upwash);
 float lip=sat(blade+.81f*body+.13f*roll+.14f*curls+.23f*eddy);
 float aeration=S(.26f,.87f,lip+.24f*f.white+.26f*curls+.23f*fringe+.18f*f.net);
 float hue=S(.24f,.91f,lip+.31f*blade+.46f*curls);
 V water=mix(V(37,89,115),V(153,189,212),S(-.39f,.74f,roll+.31f*fringe+.47f*f.net));
 V white=mix(V(165,204,224),V(237,242,246),hue);
 white+=V(21,13,8)*curls+V(12,9,6)*f.mist+V(13,14,9)*fringe;
 float froth=sat(max(aeration,body*(.23f+.67f*f.lace+.49f*f.net))+.21f*blade);
 float across=S(4.13f,-2.23f,upwash)*S(-24,-8,upwash);
 float lace=sat(.31f+.63f*f.lace+.57f*eddy+.71f*curls);
 color=mix(color,water,exposure*.36f*lee*left*(1-lace));
 color=mix(color,white,sat(exposure*(.74f*max(froth,blade)*sat(.77f+left)+.29f*across*lace)));
 return color;
}
inline V shelfHaze(V p,float t,V color,V material,const Foam& foam,float along,float wave,float broad,float growth,float age){
 float center=122.4f-4.f*S(3.97f,7.39f,t);
 float wind=fb(material.x*.173f+t*.11f,material.y*.17f-.13f*t,3);
 float variation=fb(along*.37f+t*.28f,wave*.37f-.57f*t,3);
 float reach=shelfBreadth(t)+2.3f*wind;
 float side=(along-center)/reach;
 float flat=bell(side);
 float crest=wave+1.17f*wind+.44f*variation;
 float section=fb(along*.33f+.21f*t,wave*.21f-.41f*t,3);
 float tip=bell((crest+.11f)/(1.19f+.76f*section));
 float rising=bell((crest+2.41f)/3.07f);
 float body=S(1.1f,-1.1f,crest)*S(-26,-6,crest);
 float trail=bell((crest+11+4.76f*wind+1.61f*section)/12.6f);
 float turbulence=sat(.27f+.44f*wind+.61f*variation+.37f*foam.net+.47f*foam.lace+.21f*section);
 float patch=sat(.43f+.76f*section+.51f*variation+.81f*foam.white+.23f*broad);
 float opening=1-.61f*age*S(.31f,.79f,patch);
 float swell=tip*growth*sat(.61f+.64f*patch);
 float veil=(.63f*rising*patch+.41f*trail*turbulence+.41f*body*patch);
 float lift=sat((swell+veil*opening)*flat*1.39f)*S(1.77f,3.07f,t)*(1-.43f*age);
 V under=mix(V(48,113,131),V(183,209,219),sat(.41f+.31f*patch+.47f*foam.lace));
 V white=V(237,243,244)+V(21,19,15)*section;
 V shade=mix(under,white,sat(.13f+.71f*rising+.83f*swell+.39f*foam.lace+.21f*turbulence));
 color=mix(color,shade,lift);
 color+=V(21,24,29)*foam.lace*trail*flat*sat(.83f+.47f*wind);
 return color;
}
