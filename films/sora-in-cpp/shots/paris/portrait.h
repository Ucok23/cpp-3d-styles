#pragma once
#include "atelier.h"
#include "wrinkles.h"
#include "pores.h"
// The head is a cross-loft in the rest attitude. Adjustable guide curves
// set the cheek plane, brow bones and turn into the far temple.
namespace face {
inline float nearEdge(float y){
 static const float path[][2]={{-160,418},{-45,354},{0,311},{96,243},{172,241},{241,275},{286,300},{330,321},{372,345},{403,374},{432,407},{456,435},{482,464},{501,496},{510,536},{515,561}};
 return curve(path,y);
}
inline float farEdge(float y){
 static const float path[][2]={{-160,551},{-80,646},{-20,686},{27,698},{65,700},{100,706},{123,706},{153,693},{181,691},{213,693},{249,680},{281,669},{309,665},{355,669},{388,664},{420,659},{447,648},{467,634},{484,619},{500,605},{510,579},{515,555}};
 return curve(path,y);
}
inline float skull(float x,float y){
 static const float crossSection[][2]={{210,-274},{245,-230},{280,-181},{320,-139},{355,-102},{395,-67},{441,-45},{479,-39},{520,-43},{551,-48},{581,-63},{611,-82},{644,-114},{665,-137},{686,-156},{706,-169},{730,-221}};
 float z=curve(crossSection,x);
 z+=13*g(x,y,508,119,128,28)+8*g(x,y,573,56,99,95);
 z-=21*g(x,y,511,164,64,32)+16*g(x,y,664,165,34,23);
 z+=14*g(x,y,470,235,91,68)+12*g(x,y,652,228,36,53);
 z-=11*g(x,y,432,325,50,56)+15*g(x,y,352,182,50,51);
 z+=12*g(x,y,586,336,101,78)+8*g(x,y,538,430,98,55);
 z+=29*g(x,y,626,435,78,68)+15*g(x,y,609,472,69,47);
 z-=12*g(x,y,513,371,57,23);
 z-=11*g(x,y,574,390,69,12);
 float w=smooth(364,510,y);
 z-=w*(24+24*sq((x-572)/140));
 z-=22*bell((x-nearEdge(y))/20)+12*bell((x-farEdge(y))/10);
 z-=76*smooth(60,-34,y)*smooth(415,297,x);
 z+=6*g(x,y,492,204,50,20)-4*g(x,y,422,350,36,18);
 z-=14*g(x,y,365,180,19,47);
 z+=9*g(x,y,425,235,64,58)+5*g(x,y,495,219,57,27);
 z-=6*g(x,y,459,277,35,49);
 z+=7*g(x,y,582,123,32,27)+6*g(x,y,638,123,19,31);
 z-=5*g(x,y,602,118,7,36);
 z-=58*smooth(333,292,x)*gate(119,284,31,y);
 // The lit corner of the far orbit comes forward under the glasses.
 z+=29.4f*smooth(661,696,x)*gate(132,219,32,y);
 z+=37.1f*smooth(605,702,x)*smooth(137,106,y);
 z+=10.7f*g(x,y,677,189,14,24);
 z-=6.63f*g(x,y,666,186,13,15);
 // Deeper temporal hollow, malar shelf and the fold formed as the
 // zygomaticus lifts the corner of the mouth.
 z-=7*g(x,y,378,171,33,43);
 z+=7*g(x,y,420,217,59,35)+5*g(x,y,461,246,59,42);
 z-=2.3f*g(x,y,456,302,48,38);
 z+=3.2f*g(x,y,442,262,44,61);
 float d=x-543+1.07f*(y-285)-.003f*sq(y-285);
 z-=4.6f*bell(d/9.5f)*bell((y-308)/43);
 z+=4.6f*bell((d+15)/15)*bell((y-309)/41);
 z+=6.5f*g(x,y,584,112,24,29)-3.4f*g(x,y,615,122,14,26);
 // The receding frontal bone flattens over the bony brow ridge. A
 // rounded ridge breaks the upper plane into a pair of asymmetric lobes.
 z-=8.1f*g(x,y,538,54,96,86);
 z+=6.9f*g(x,y,569,104,59,23)+3.1f*g(x,y,516,119,56,21);
 z+=2.9f*g(x,y,628,95,43,38)-1.2f*g(x,y,616,95,5,29);
 z+=3.7f*g(x,y,666,218,24,33)-2.17f*g(x,y,668,188,21,17);
 z-=6.3f*g(x,y,527,279,24,38);
 z+=4.6f*g(x,y,503,245,37,29);
 z-=4.7f*g(x,y,473,308,31,27);
 return z;
}
inline float skinTooth(float x,float y,float rough){
 float u=x+.32f*noise(.16f*x,.13f*y,7u),v=y+.44f*noise(.2f*x,.2f*y,6u);
 float pore=noise(u*1.3f,v*1.1f,9u);
 float shortScale=noise(u*.59f,v*.55f,4u);
 float grain=noise(u*.172f,v*.223f,2u);
 float wrinkle=noise((v-.53f*u)*.75f,u*.133f,6u);
 float ripple=noise(u*.236f,v*.99f,11u)-noise(u*.222f,v*.79f,16u);
 float cut=bell((pore-.42f)/.14f)-bell((pore-.58f)/.19f);
 return (4.9f*pore+4.6f*shortScale+3.4f*grain+3.7f*wrinkle-13*smooth(.41f,.87f,pore)
       +ripple*1.83f+4*cut)*rough;
}
inline V pigment(float x,float y){
 // Cool light from the café window, then the slit of amber at camera right.
 float warmth=smooth(526,658,x+35*bell((y-30)/76)-30*bell((y-246)/79));
 V skin=mix(V(82,65,66),V(181,137,87),warmth);
 skin+=V(28,32,37)*g(x,y,349,223,85,84);
 skin+=V(12,15,19)*g(x,y,454,109,82,27)+V(2,6,9)*g(x,y,480,129,89,55);
 skin-=V(38,33,35)*g(x,y,412,172,46,44);
 skin+=V(22,7,-3)*g(x,y,497,236,69,59);
 skin+=V(7,-2,-6)*g(x,y,553,99,75,54);
 skin-=V(19,20,21)*g(x,y,412,321,87,49);
 skin+=V(9,13,21)*g(x,y,319,340,50,87);
 skin+=V(16,16,20)*g(x,y,638,29,52,48);
 // Broad shadow under the cap.
 float edge=121-.508f*(x-350)+.00026f*sq(x-510);
 skin*=.155f+.845f*smooth(-7,37,y-edge);
 skin-=V(16,9,7)*g(x,y,542,37,83,46);
 skin-=V(8,9,9)*g(x,y,635,79,18,14);
 skin+=V(3,3,5)*g(x,y,615,92,69,14);
 skin+=V(19,4,-2)*g(x,y,584,95,54,43);
 skin+=V(11,4,1)*g(x,y,612,113,33,29);
 skin-=V(12,15,12)*g(x,y,616,131,31,27);
 skin+=V(6,5,8)*g(x,y,569,71,42,20);
 skin*=1-.17f*g(x,y,606,134,9,16);
 skin*=1-.17f*g(x,y,590,133,21,10);
 // Eye sockets and the shadow of the bridge.
 skin*=1-.71f*g(x,y,530,157,80,36);
 skin*=1-.56f*g(x,y,662,155,45,37);
 skin*=1-.69f*g(x,y,581,178,46,48);
 skin*=1-.43f*g(x,y,554,344,126,119);
 skin*=1-.36f*g(x,y,615,340,42,34);
 skin+=V(17,4,1)*g(x,y,491,237,53,41);
 skin+=V(16,9,10)*g(x,y,505,265,56,43);
 skin+=V(8,9,12)*g(x,y,378,239,44,41);
 skin-=V(22,12,8)*g(x,y,456,180,30,9);
 skin-=V(24,18,15)*g(x,y,432,156,24,14);
 skin+=V(16,14,15)*g(x,y,396,221,28,28);
 skin-=V(23,14,13)*g(x,y,358,179,21,41);
 skin-=V(17,3,-6)*g(x,y,455,210,36,21);
 skin+=V(12,16,18)*g(x,y,420,283,44,19);
 skin+=V(12,2,0)*g(x,y,496,243,24,22);
 skin-=V(19,10,4)*g(x,y,536,194,13,39);
 skin-=V(13,8,7)*g(x,y,505,180,41,15);
 skin-=V(14,7,6)*g(x,y,661,230,21,23);
 skin*=1-.28f*bell((x-653-.25f*(y-179))/7)*bell((y-207)/35);
 skin+=V(18,8,4)*g(x,y,664,182,23,35);
 skin+=V(27,15,8)*g(x,y,655,247,37,54);
 // The orbital ridges and the downward crease leading into the beard.
 skin+=V(20,12,9)*g(x,y,638,131,31,31);
 skin+=V(16,9,5)*g(x,y,608,141,6,23);
 skin-=V(27,18,15)*g(x,y,540,276,28,31);
 float fold=x-534+1.01f*(y-292)-.0019f*sq(y-292);
 skin*=1-.30f*bell(fold/18)*bell((y-313)/39);
 skin+=V(10,9,10)*bell((fold+26)/17)*bell((y-333)/25);
 skin+=V(5,6,7)*bell((fold+8)/7)*bell((y-351)/35);
 skin*=1-.37f*bell((x-344-.27f*(190-y))/13)*bell((y-176)/44);
 float brows= g(x,y,547,129+.008f*sq(x-533),52,18)+g(x,y,674,125+.008f*sq(x-672),36,18);
 skin*=1-.53f*brows;
 // Blood in the glabella, the hollow of the temple, a planar turn beneath
 // the cheekbone and cool skylight on the jowl.
 skin+=V(29,9,7)*g(x,y,585,114,51,32);
 skin-=V(15,19,18)*g(x,y,554,110,39,17);
 skin-=V(17,9,6)*g(x,y,614,88,54,55);
 skin+=V(4,5,7)*g(x,y,623,85,56,50);
 skin+=V(12,6,5)*g(x,y,656,91,36,42);
 skin+=V(18,19,27)*g(x,y,454,119,43,21);
 skin+=V(3,9,13)*g(x,y,479,107,29,19);
 skin+=V(11,3,2)*g(x,y,624,137,17,31);
 skin-=V(12,12,14)*g(x,y,387,229,57,91);
 skin+=V(21,11,6)*g(x,y,408,172,25,18);
 skin-=V(14,15,20)*g(x,y,366,178,18,49);
 skin-=V(17,14,11)*g(x,y,434,186,21,13);
 skin+=V(5,13,16)*g(x,y,411,213,29,21);
 skin+=V(8,6,2)*g(x,y,398,248,15,37);
 skin-=V(25,12,7)*g(x,y,444,266,48,40);
 skin-=V(9,8,6)*g(x,y,465,257,21,16);
 skin+=V(11,3,4)*g(x,y,510,245,29,25);
 skin-=V(11,11,13)*g(x,y,497,257,21,19);
 skin+=V(21,10,9)*g(x,y,537,286,19,38);
 skin+=V(4,10,11)*g(x,y,458,340,36,47);
 skin+=V(13,14,19)*g(x,y,483,308,31,36);
 skin-=V(24,18,17)*g(x,y,546,297,16,26);
 skin+=V(12,8,9)*g(x,y,541,289,15,24);
 skin-=V(12,9,8)*g(x,y,451,236,22,13);
 skin+=V(14,11,11)*g(x,y,488,244,23,9);
 skin+=V(16,13,10)*g(x,y,480,243,23,27);
 skin+=V(12,5,3)*g(x,y,506,264,27,37);
 skin+=V(14,8,4)*g(x,y,516,306,31,18);
 skin-=V(31,18,12)*g(x,y,529,114,27,13);
 skin+=V(11,8,9)*g(x,y,541,108,28,16);
 // Variation in the dermis, sun spots and broken creases. Attached to the surface.
 float v=noise(.051f*x,.052f*y,73u),m=noise(.2f*x,.23f*y,103u);
 skin+=V(7,2,1)*v+V(6,3,2)*noise(x*.027f,y*.038f,11u);
 skin+=V(5,4,4)*noise(x*.094f,y*.188f,151u);
 skin+=V(6,4,4)*noise(x*.149f-y*.04f,y*.048f,67u)*smooth(30,118,skin.x);
 skin-=V(12,10,9)*(smooth(.65f,1,m)*smooth(-.2f,.4f,v));
 skin+=V(20,12,9)*g(x,y,562,63,79,66);
 skin+=V(21,8,3)*g(x,y,490,78,84,68);
 skin+=V(12,6,2)*g(x,y,591,124,25,32);
 skin-=V(14,16,22)*g(x,y,472,119,49,22);
 skin+=V(18,14,13)*g(x,y,440,172,55,22);
 skin+=V(9,1,-2)*g(x,y,465,239,72,73);
 skin+=V(4,2,1)*g(x,y,499,302,32,25);
 skin+=V(19,8,4)*g(x,y,529,282,30,24);
 skin+=V(11,5,4)*g(x,y,446,349,20,33);
 skin+=V(3,1,1)*g(x,y,503,300,27,48);
 skin+=V(7,2,2)*g(x,y,498,288,34,49);
 skin-=V(18,22,18)*g(x,y,532,284,15,18);
 float eyeFold=x-(524-1.19f*(y-282)+.0054f*sq(y-282));
 skin-=V(14,12,10)*bell(eyeFold/5.5f)*bell((y-329)/28);
 skin+=V(9,7,7)*bell((eyeFold+7)/4)*bell((y-328)/26);
 skin+=V(6,8,9)*bell((eyeFold+13)/13)*bell((y-337)/29);
 skin-=V(16,10,9)*bell((eyeFold+25)/7)*bell((y-346)/23);
 skin+=V(7,5,4)*g(x,y,450,175,20,14);
 skin-=V(14,18,23)*g(x,y,464,95,42,32);
 skin-=V(18,21,19)*g(x,y,390,182,32,55);
 skin-=V(9,14,13)*g(x,y,420,281,29,61);
 skin+=V(10,10,16)*g(x,y,369,317,43,59);
 skin+=V(22,15,14)*g(x,y,378,160,32,59);
 skin+=V(9,8,5)*g(x,y,399,221,34,23);
 skin-=V(14,6,2)*g(x,y,409,230,23,25);
 skin-=V(14,16,23)*g(x,y,453,136,34,6);
 skin-=V(23,33,35)*g(x,y,671,199,16,51);
 skin+=V(15,7,1)*g(x,y,681,242,23,36);
 // Capillary blush following the curve of the bone, cool reflected light
 // at the temple and the warm crease where the nose meets the cheek.
 skin+=V(11,12,10)*g(x,y,390,217,52,74);
 skin+=V(6,6,7)*g(x,y,422,245,33,38);
 skin+=V(5,2,1)*g(x,y,366,201,37,66);
 skin-=V(5,3,2)*g(x,y,486,244,36,27);
 skin-=V(6,15,17)*g(x,y,485,309,33,35);
 skin-=V(11,6,9)*g(x,y,519,295,24,32);
 skin+=V(9,3,1)*g(x,y,504,315,22,27);
 skin-=V(22,12,10)*g(x,y,537,290,17,28);
 float crease=x-543+1.09f*(y-285)-.0031f*sq(y-285);
 skin*=1-.22f*bell(crease/11)*bell((y-308)/36);
 skin+=V(10,14,26)*g(x,y,441,126,42,21);
 skin-=V(22,12,6)*g(x,y,547,108,43,25);
 skin-=V(32,18,13)*g(x,y,580,118,30,18);
 skin-=V(29,21,16)*g(x,y,620,133,33,19);
 skin-=V(21,14,10)*g(x,y,608,145,14,8);
 skin-=V(8,9,8)*g(x,y,679,122,31,23);
 skin-=V(23,15,8)*g(x,y,668,222,18,25);
 skin+=V(22,14,11)*g(x,y,610,77,68,47);
 skin+=V(16,15,19)*g(x,y,557,68,73,39);
 skin+=V(7,8,11)*g(x,y,599,237,18,31);
 skin+=V(9,9,7)*g(x,y,586,62,73,39);
 skin-=V(14,11,13)*g(x,y,655,239,18,14);
 skin+=V(11,5,5)*g(x,y,607,147,7,21);
 skin-=V(13,9,7)*g(x,y,607,160,31,5);
 skin+=V(13,6,2)*g(x,y,548,49,76,31);
 skin+=V(5,3,1)*g(x,y,628,79,41,53);
 skin-=V(8,5,4)*g(x,y,467,152,33,61);
 skin-=V(11,12,13)*g(x,y,389,176,31,45);
 skin-=V(18,14,11)*g(x,y,356,165,24,37);
 skin-=V(6,9,9)*g(x,y,654,248,16,43);
 skin+=V(12,13,11)*g(x,y,531,127,37,26);
 skin*=1-.48f*g(x,y,541,288,17,27);
 skin+=V(12,4,1)*g(x,y,513,87,57,38);
 skin+=V(15,9,5)*g(x,y,570,124,32,26);
 skin-=V(21,17,8)*g(x,y,607,82,51,28);
 skin+=V(13,5,1)*g(x,y,679,65,27,43);
 skin+=V(8,12,13)*g(x,y,467,346,31,47);
 skin+=V(9,7,5)*g(x,y,411,295,71,73);
 skin+=V(5,5,8)*g(x,y,390,283,22,58);
 skin-=V(21,12,8)*g(x,y,486,257,29,33);
 skin+=V(21,8,5)*g(x,y,672,233,24,48);
 skin+=V(7,6,4)*g(x,y,399,159,14,25);
 skin-=V(13,11,9)*g(x,y,611,122,5.8f,25);
 skin+=V(14,11,6)*g(x,y,619,112,6.5f,23);
 skin-=V(5,7,7)*g(x,y,574,71,49,47);
 skin-=V(15,7,6)*g(x,y,617,142,6,11);
 skin*=1-.28f*g(x,y,533,298,26,22);
 skin+=V(8,9,11)*g(x,y,452,256,48,49);
 skin+=V(13,7,4)*g(x,y,483,243,29,11);
 skin-=V(9,11,12)*g(x,y,516,244,23,58);
 skin-=V(13,13,17)*g(x,y,396,252,34,37);
 skin-=V(8,6,7)*g(x,y,457,328,39,39);
 skin+=V(4,7,9)*g(x,y,419,327,41,27);
 float detail=forehead(x,y)*1.44f+crows(x,y)*1.26f+skinTooth(x,y,.81f+.44f*warmth);
 skin+=V::all(detail)*(.23f+.77f*smooth(3,80,skin.x));
 return skin;
}
inline float keyGain(float x,float y){
 return 34*g(x,y,493,230,50,45)+19*g(x,y,511,149,42,18)-4*g(x,y,385,204,73,72)
         +18*g(x,y,489,201,28,19)+8*g(x,y,497,260,51,36)-9*g(x,y,470,307,49,56);
}
inline void head(Model&m){
 auto&skin=m.mesh(840,1010,[](float u,float v){
  float y=mix(-106.f,514.f,v),x=mix(nearEdge(y),farEdge(y),u);
  float texture=roughness(x,y);
  float z=skull(x,y)+(.035f+.025f*smooth(72,87,y))*forehead(x,y)+.05f*crows(x,y)+.14f*texture;
  float sun=keyGain(x,y);
  V tone=pigment(x,y);
  tone+=V::all((5.8f+6.3f*smooth(71,171,tone.x))*texture);
  return Sample{{x,y,z},tone,sun};
 });
}
}
