#pragma once
#include "storm.h"

// Surge of powder carried down the valley. Larger lobes follow the surge,
// smaller ones roll out of their edges. The backlight illuminates all of
// them together. Positions of large features were timed in projection.
struct Powder {
 const Camera& c;
 float f,t;
 Powder(const Camera& camera):c(camera),f(camera.frame),t(camera.seconds){}
 void apply(Image& canvas,const Grid& depth,Stage& stage,const Pose& lead,const Pose& second,const Pose& third){
   Timer start;
   float q=t*.1f;
   {
     Storm rear(c,968,230,1919,825,3,third.crown.z+1.1f,third.crown.z+9.1f,46);
     rear.lobe(1359-38*q,563-48*q,131+43*q,113+37*q,1.31f,13,.63f,.88f,1.13f,1.46f);
     rear.lobe(1338-51*q,573-55*q,102+51*q,92+39*q,1.12f,19,.41f,1.31f,1.38f,1.1f);
     rear.lobe(1417-23*q,513-48*q,61+31*q,64+34*q,.84f,21,.36f,1.13f,1.49f,1.22f);
     rear.lobe(1335-37*q,487-34*q,63+36*q,47+41*q,.94f,26,.67f,1.21f,1.16f,1.15f);
     rear.lobe(1433+48*q,653-52*q,108+93*q,97+99*q,2.37f,135,.71f,1.3f,1.41f,1.17f);
     rear.lobe(1518+51*q,705-51*q,123+74*q,51+53*q,1.57f,162,.31f,1.6f,1.89f,1.51f);
     rear.lobe(1672+123*q,711-46*q,92+79*q,36+10*q,.839f,128,.37f,2.26f,1.46f,1.52f);
     rear.lobe(1743+49*q,691-29*q,78+81*q,18+8*q,.398f,72,.46f,1.93f,.89f,1.12f);
     rear.boils(1368-53*q,546-54*q,116+37*q,89+27*q,8,.51f,t);
     rear.boils(1589+92*q,709-49*q,125+51*q,57+11*q,17,.78f,t*1.37f);
     rear.composite(canvas,depth,stage,1.112f);
   }
   double rearTime=start.elapsed();
   {

     float z0=second.crown.z+1.62f,z1=min(third.crown.z-.32f,z0+8.4f);
     Storm wall(c,181,-21,1920,849,3,z0,z1,63);
     // North cap and windward flank of the main column.
     float tip=path(f,{{0,309},{30,261},{60,191},{91,115},{121,16},{161,-83},{200,-198},{299,-447}});
     float x=curve(t,{834,839,875,899,921,951,990,1040,1069,1104,1134});
     float a=path(f,{{0,139},{62,181},{131,237},{216,263},{299,291}});
     float y=tip+a+9;
     wall.lobe(x,y,a*.957f,a*.94f,2.519f,47,.529f,1.04f,1.071f,.918f);
     wall.lobe(x+.059f*a,y-.081f*a,a*.774f,a*.864f,1.44f,23,.351f,1.23f,.98f,1.18f);
     wall.lobe(x-.308f*a,y+.16f*a,a*.83f,a*.741f,1.56f,18,.669f,1.21f,.86f,1.177f);
     wall.lobe(x+.306f*a,y-.235f*a,a*.427f,a*.688f,1.3f,119,.431f,1.31f,1.018f,1.21f);
     wall.boils(x,y,a*.933f,a*.923f,23,1.727f,t*.862f);
     wall.lobe(x-.085f*a,y-.738f*a,a*.486f,a*.316f,1.65f,13,.716f,1.13f,.944f,.928f);
     // The long left billow breaks over the ridge, then blows out of shot.
     float west=curve(t,{674,677,668,658,644,613,577,554,531,519,503});
     float low=curve(t,{479,431,358,298,236,151,46,-89,-249,-379,-509});
     float r=path(f,{{0,67},{85,91},{180,142},{296,177}});
     float core=step(-25,77,f);
     wall.boils(west,low,r*1.042f,r*.85f,51,.972f,t*.98f);
     wall.lobe(west+41,low+20,r*1.41f,r*1.26f,.78f+.87f*core,61,.46f,.92f,1.03f,1.24f);
     wall.lobe(west,low,r*1.089f,r*.901f,1.63f,78,.342f,1.11f,1.172f,1.03f);
     wall.lobe(west+19,low-r*.283f,r*.677f,r*.729f,1.22f,149,.49f,1.26f,1.176f,1.254f);
     wall.lobe(west+79,low+r*.339f,r*1.076f,r*1.127f,1.24f,103,.54f,1.476f,1.28f,1.072f);
     // Successive rolls rise towards screen right.
     float eastA=curve(t,{955,989,1003,1034,1065,1091,1118,1151,1189,1222,1259});
     float yA=curve(t,{408,372,332,289,226,169,92,18,-62,-142,-222});
     float radA=49+q*118;
     wall.boils(eastA,yA,radA,radA*.91f,73,1.716f,t*1.13f);
     wall.lobe(eastA,yA,radA,radA*.94f,1.673f,84,.315f,1.3f,1.213f,.921f);
     wall.lobe(eastA-.416f*radA,yA+radA*.49f,radA*1.12f,radA,1.632f,31,.45f,1.071f,1.311f,1.231f);
     float eastB=curve(t,{1068,1067,1063,1094,1129,1173,1223,1263,1312,1360,1407});
     float yB=curve(t,{555,511,462,413,356,303,238,182,111,39,-33});
     float radB=62+q*171;
     wall.boils(eastB,yB,radB,radB,92,1.845f,t*1.077f);
     wall.lobe(eastB,yB,radB*1.011f,radB*1.086f,1.94f,51,.363f,1.461f,1.231f,1.108f);
     wall.lobe(eastB-.73f*radB,yB+radB*.337f,radB*1.43f,radB*1.13f,1.96f,153,.623f,1.211f,.897f,.86f);
     wall.lobe(eastB+radB*.517f,yB+radB*.034f,radB*.617f,radB*.573f,1.344f,62,.297f,.783f,.986f,1.33f);
     float eastC=curve(t,{1104,1137,1178,1219,1270,1311,1356,1406,1447,1483,1514});
     float yC=curve(t,{548,529,509,499,471,425,381,338,307,282,257});
     float radC=54+123*q;
     wall.boils(eastC,yC,radC,radC*.836f,118,1.509f,t*.943f);
     wall.lobe(eastC,yC,radC*1.03f,radC*.821f,1.812f,63,.49f,1.214f,.87f,1.33f);
     wall.lobe(eastC-.341f*radC,yC+.27f*radC,radC*1.209f,radC*1.19f,1.442f,9,.643f,.922f,1.116f,1.244f);
     wall.lobe(eastC+radC*.603f,yC-.332f*radC,radC*.512f,radC*.471f,1.067f,14,.491f,1.48f,1.161f,1.342f);
     // Entrainment from the base up through the growing trunk of the plume.
     float base=866+337*q;
     wall.lobe(base,610-101*q,144+191*q,167+163*q,2.671f,81,.537f,.91f,1.089f,.997f);
     wall.lobe(base+41,554-347*q,152+184*q,114+177*q,2.24f,173,.664f,1.281f,1.388f,1.22f);
     wall.lobe(871+174*q,495-518*q,164+163*q,156+116*q,1.67f,267,.493f,.97f,.938f,1.421f);
     wall.lobe(881+172*q,473-142*q,161+91*q,119+135*q,1.63f,338,.336f,1.417f,1.126f,1.32f);
     wall.lobe(809+195*q,414-173*q,117+107*q,92+219*q,1.043f,38,.482f,1.133f,.834f,1.27f);
     wall.lobe(1351+41*q,697-149*q,106+139*q,103+103*q,1.864f,403,.341f,1.13f,1.247f,1.113f);
     wall.lobe(1437+25*q,711-84*q,106+32*q,64+65*q,1.457f,421,.743f,1.476f,1.021f,1.627f);
     wall.lobe(1447+91*q,752-64*q,122+36*q,38+63*q,1.04f,433,.32f,1.183f,.928f,1.237f);
     // A lower, trailing roll is fed by air entrained in the right flank.
     float small=step(3.13f,7.41f,t);
     float shoulderX=1267+171*q,shoulderY=577-166*q;
     wall.lobe(shoulderX,shoulderY,85+69*q,53+88*q,1.392f*small,617,.536f,1.274f,1.463f,1.198f);
     wall.boils(shoulderX,shoulderY,94+65*q,66+41*q,629,1.326f*small,t*.781f);
     // Air drawn into the left shoulder of the column.
     float cavityX=781+q*144,cavityY=416-506*q;
     for(float z:{.21f,.50f,.78f}){
       wall.lobe(cavityX,cavityY,62+123*q,62+153*q,-.762f,417,z);
       wall.lobe(cavityX+52,cavityY+46,51+46*q,42+47*q,-.836f,414,z);
       wall.lobe(cavityX-68,cavityY-18,41+68*q,37+34*q,-.646f,415,z);
     }
     wall.lobe(716+118*q,531-366*q,97+117*q,112+176*q,1.271f,474,.289f,1.28f,1.6f,1.17f);
     wall.lobe(898+158*q,431-461*q,82+78*q,59+81*q,1.14f,471,.359f,.871f,1.45f,1.19f);
     wall.lobe(1024+69*q,681-29*q,97+41*q,109+25*q,.977f*step(103,26,f),461,.45f,1.44f,1.26f,1.29f);
     wall.lobe(1127+78*q,739-44*q,123,79,.971f*step(112,32,f),489,.29f,1.51f,1.72f,1.36f);
     wall.lobe(1142+132*q,688-65*q,107+77*q,84+58*q,.932f*step(22,95,f),538,.271f);
     // Clear air curls up from each side of the front. The moving
     // intersections of these ragged cavities open and close irregularly.
     float opening=step(8.2f,4.9f,t);
     for(float d:{.18f,.395f,.64f,.836f}){
       wall.lobe(1148-85*q+d*22,584-143*q+d*26,83+61*q,52+40*q,-.694f*opening,348,d,1.46f,1.31f);
       wall.lobe(1086-43*q+d*43,607-113*q+d*16,54+35*q,35+32*q,-.53f*opening,366,d,1.39f,1.16f);
       wall.lobe(1118+118*q+d*49,543-197*q+d*39,77+51*q,39+23*q,-.476f*opening,396,d,1.61f,1.27f);
       wall.lobe(807+62*q+d*17,436-517*q+d*31,49+114*q,66+166*q,-.35f,427,d,1.37f,1.23f);
     }
     float sleeve=step(.491f,.813f,q);
     wall.lobe(711+29*q,497-482*q,73+66*q,81+129*q,1.216f*sleeve,908,.483f,1.047f,1.362f,1.143f);
     wall.composite(canvas,depth,stage,1.203f);
   }
   double wallTime=start.elapsed();
   {
     Storm wake(c,538,355,1542,949,3,lead.crown.z+2.84f,min(lead.crown.z+7.772f,second.crown.z-1.427f),51);
     float x=863+155*q;
     float clear=step(.634f,.92f,q);
     wake.lobe(x,704-17*q,118+38*q,121+89*q,2.43f,481,.418f,.971f,1.37f,1.247f);
     wake.lobe(x+83-44*clear,695-47*q+51*clear,106+43*q-39*clear,135+51*q-34*clear,1.919f,511,.613f,1.077f,1.27f,1.341f);
     wake.lobe(x+124-24*clear,718-11*q,59+16*q,81+41*q,.748f*(1-.79f*clear),523,.57f,1.547f,1.07f,1.392f);
     wake.lobe(x+89,763+31*q,96+33*q,77+47*q,1.469f,529,.32f,1.221f,1.274f,1.167f);
     wake.lobe(x-77,763+56*q,78+41*q,77+49*q,1.537f,576,.59f,.912f,.917f,1.027f);
     wake.lobe(x+31,788+54*q,129+70*q,43+78*q,1.213f,519,.272f,1.894f,1.78f,1.237f);
     wake.lobe(x+173,744,83+31*q,121+34*q,1.121f*step(95,3,f),596,.427f,1.12f,1.17f,1.34f);
     wake.composite(canvas,depth,stage,1.116f);
   }
   if(getenv("COST"))fprintf(stderr,"Rear %.2f Wall %.2f Wake %.2f\n",rearTime,wallTime-rearTime,start.elapsed()-wallTime);
 }
};
