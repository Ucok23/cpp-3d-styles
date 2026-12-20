#pragma once
// Shading for the turned, fastened and tarred pieces in blackdeck.hpp.
// The deck and strakes have local axes in timber units. Metals have lathe
// coordinates in turns and units along the shaft. No detail is screen bound.
enum Blackwork {
 sternTar=11, strakeWood, plankLip, oldIron, burnished, wornLacquer,
 gripCord, greyPine, wetRub, shadowBox, carvedWood, darkWood, littleStud,
 oldRail, newel, gunMetal, ballast
};
inline V blackFinish(V c,V n,float u,float v,Paint m,float visible,float time){
 if(m.aux<10.99f)return c;
 int medium=int(m.aux+.5f);
 float along=dot(n,eye),rim=1-clamp(along),sky=clamp(.47f+.57f*n.y);
 float nl=max(0.f,dot(n,key)),illum=.094f+.36f*sky+.69f*nl*visible;
 V r=reflected(n);
 // The key is a long window at the back of the table. On worn black
 // edges the window reflection narrows to a broken line of pinpricks.
 float mod=noise(.29f*u,.65f*v)+.44f*noise(.957f*u,1.911f*v);
 float rough=noise(2.95f*u,3.37f*v)+.39f*noise(7.78f*u,6.62f*v);
 float fresh=clamp(.716f+.24f*mod+.173f*rough);
 float strip=bell((r.y-.47f+.028f*mod)*6.17f)*step(-.95f,.08f,-r.x);
 float frame=bell((r.y-.89f+.035f*mod)*11.45f)*step(-.71f,.3f,-r.z);
 float crown=highPower(dot(n,halfKey))*visible+.57f*highPower(dot(n,halfRim));
 float thin=step(.55f,.91f,n.y)*step(.57f,-.79f,n.x);
 float metal=(.52f*strip+.36f*frame+1.27f*crown+fourth(rim)*.46f+.15f*thin)*
              (.29f+.71f*visible)*fresh;
 float frost=.46f*rim*sky*(.72f+.28f*visible)+.15f*step(0,.72f,-n.x);
 V shine=V(236,237,245)*metal+V(57,65,77)*frost;
 V ironBlue=V(20,23,30)*illum;
 if(medium==shadowBox)return V(3,2.1f,3.1f)+V(5.1f,4.2f,5.f)*illum;
 if(medium==strakeWood||medium==sternTar) {
  // Oiled oak over the turn of the bilge. Pumice and sun leave lighter
  // centres to the boards. Streaks of tar collect beneath every wale.
  float longitudinal=v+.21f*noise(.027f*u,.18f*v)+.046f*mod;
  float fibre=noise(.089f*u,2.83f*longitudinal)+.4f*noise(.3f*u,7.61f*longitudinal);
  float bleached=noise(.065f*u,.24f*v),dent=.46f*mod+.33f*fibre+.21f*rough;
  float worn=clamp(.52f+.45f*bleached+.38f*dent);
  float wet=step(-8,-26,v),tar=step(.28f,.92f,noise(.133f*u,.67f*v)-.31f*rough);
  float lift=step(.07f,-.78f,n.x-.06f*mod)*(.83f+.17f*visible)*(.26f+.74f*sky);
  float aged=.28f+.86f*worn+.23f*fibre+.12f*rough;
  float bilge=step(-3,-49,v),fore=step(8,53,u);
  float skylight=sky*clamp(.74f+.66f*dot(n,key));
  // Two kickers. On the low side a small amount of reflected daylight
  // falls into the trough of the water at the turn of the bilge.
  float rebate=bell((v+7)*.42f)+.61f*bell((v+15.55f)*.46f)+.46f*bell((v+23.67f)*.24f);
  float reflectedFill=step(-.23f,-.91f,n.x)*step(-.52f,-.02f,n.y);
  V oak=V(69,46,35)*(.58f*illum+.15f*sky+.11f*nl);
  oak+=V(14,14,18)*lift+V(9,8,7)*skylight;
  V timber=oak*aged*(.94f-.41f*tar)*(1-.52f*wet)+V(2.4f,2.8f,3.6f);
  timber+=V(76,68,69)*lift*(.17f+1.18f*rebate)*(.59f+.61f*worn);
  timber+=V(36,32,25)*reflectedFill*bilge*(.83f+.27f*dent);
  timber*=1-.72f*fore;
  timber+=shine*(.06f+.25f*wet)*(.29f+.84f*worn);
  timber*=1-.41f*step(-24,-58,v);
  if(medium==sternTar)timber*=.43f;
  // A broken card travels down the wet, curving wale as the ship
  // heels to port. The sky disappears under the lower gunports.
  float shadow=step(4.54f,5.84f,time)*step(8.61f,7.49f,time);
  float falloff=step(33,-24,u)*step(-1,-18,v);
  float sweep=bell((r.y+.20f+.13f*mod+.14f*bleached+.058f*fibre)*6.7f);
  float flow=step(.11f,.82f,.51f*bleached+.19f*fibre+.37f*mod+.17f*rough+.31f);
  float sheen=falloff*sweep*(.37f+.63f*flow)*(.17f+.62f*lift);
  timber*=1-.44f*shadow*falloff;
  timber+=V(87,78,79)*sheen*shadow;
   float pitched=step(8.83f,9.56f,time)*step(13.66f,11.92f,time);
   float curve=step(-.1f,-.76f,n.x+.13f*mod)*step(-43,-14,v);
   timber+=V(48,32,26)*pitched*(fore*curve*aged)*(.76f+.51f*flow);
  return timber*.94f+c*.049f;
 }
 if(medium==greyPine) {
  // Weathered cross-planks split along their long grain. High points
  // and shallow dents reflect the same window as the metalwork.
  float annual=noise(.89f*u+.21f*noise(.13f*u,.077f*v),.055f*v);
  float split=noise(3.31f*u+.41f*annual,.12f*v)+.6f*noise(5.28f*u,.24f*v);
  float scratch=fourth(step(.28f,.96f,-split))*step(-.29f,.91f,noise(u*.69f,v*.04f));
  float well=step(-11.f,16.f,u)*step(110.f,74.f,u);
  float side=step(39,15,fabs(v));
  float beam=step(89,66,u)*step(-5,37,u)*(.48f+.52f*side);
  float between=step(-14,-28,u)*step(-64,-53,u);
  float after=step(-88.f,-102.f,u);
  float mask=clamp(.091f+.87f*well+.24f*beam+.86f*between+.98f*after);
  float cloud=.91f+.09f*noise(.039f*u,.057f*v)+.049f*annual+.031f*split+.035f*rough;
  float wax=step(.49f,.93f,n.y);
  // The white form overhead is a wide diffuse strip over the seating
  // area. The foot of each yard breaks up the cool indirect return.
  float glint=clamp(.52f+.44f*nl+.13f*strip+.14f*frame+.17f*rim);
  float diffuse=cloud*glint*mask*wax*(.79f+.21f*visible);
  V wood=V(17,16,19)*illum+V(16,13,17)*(.28f+.72f*visible);
  wood+=V(121,136,143)*diffuse;
  wood+=V(25,24,22)*beam*cloud*visible+V(97,85,79)*after*diffuse;
  wood+=V(11,13,15)*(annual*.55f+rough*.21f+.33f*split)*sky;
  wood+=V(22,21,16)*scratch*visible;
  float black=step(4.71f,5.96f,time)*step(8.5f,7.46f,time);
  float davit=step(-18,24,u)*step(38,17,fabs(v));
  float shade=clamp(.51f+.39f*between+.16f*step(0,26,u)-.28f*davit);
  float stripWindow=step(.18f,.77f,visible)*step(.71f,.19f,fabs(n.x-.16f*annual));
  float paint=.46f+.41f*annual+.21f*split;
  float glitter=fourth(step(.26f,.93f,paint))*stripWindow;
  wood*=1-black*(.29f*shade+.29f*(1-visible)+.14f*between);
  wood+=V(62,70,79)*(glitter*(.61f+.32f*black)*cloud);
  // During the turn the fore hatch faces the bright wall. A strip
   // travels from the hinge to the beveled edge and runs down the deck.
   float turn=step(8.76f,9.72f,time)*step(13.76f,12.f,time);
   float hood=step(19,61,u)*step(97,77,u)*step(39,23,abs(v));
   float sweep=step(-1,.49f,sinf(.069f*u-1.89f*time+.046f*v)+.32f*annual);
   float polish=(.77f+.28f*sweep+.06f*annual+.047f*rough)*mask*cloud;
   wood+=V(102,113,121)*polish*turn*hood*(.5f+.5f*wax);
   wood+=V(28,36,39)*turn*beam*(.51f+.49f*glint);
   return wood+shine*.067f;
 }
 if(medium==ballast){
  float oxide=.78f+.39f*noise(u*13,v*15)+.27f*noise(u*33,v*41)+.22f*noise(76*u,68*v);
  float wall=step(-.51f,.63f,-n.x+.15f*mod)*step(.13f,.73f,n.y);
  float coat=step(.51f,.63f,n.y+.15f*noise(u*12,v*17)+.043f*noise(u*53,v*61))*step(-.34f,.23f,-n.x);
  V core=V(72,44,32)*(.044f+.63f*illum+.11f*sky)+V(5,3,4);
  return core+oxide*(V(79,71,61)*wall+V(112,107,95)*coat+shine*.69f);
 }
 // The spars and painted strips retain their own directional radiance
 // and ambient occlusion from the main light pass.
 float patina=clamp(.63f+.21f*noise(8*u,.23f*v)+.13f*noise(36*u,2*v));
 float flat=.37f+.63f*visible;
 V base=ironBlue+V(3,2,3);
 if(medium==wornLacquer||medium==oldRail){
   V worn=V(19,13,12)*illum+V(6,6,8)+shine*.41f;
   float polished=step(.132f,.761f,n.y)*step(.89f,-.079f,n.x);
   worn+=V(108,104,101)*(polished*(.74f+.26f*flat)*(.37f+.72f*patina));
   worn+=V(38,36,35)*highPower(dot(n,halfRim));
   return c*(medium==oldRail?.14f:.21f)+worn*(.94f+.25f*mod);
 }
 if(medium==burnished)return V(86,60,37)*illum*(.48f+.61f*patina)+V(5,3,1)+shine*.84f+c*.17f;
 if(medium==plankLip)return V(19,11,9)*illum+V(6,6,8)+shine*.24f+c*.09f;
 if(medium==newel)return V(14,11,9)*illum+V(4,4,6)+shine*.42f+c*.12f;
 if(medium==carvedWood)return V(56,32,24)*illum*(.56f+.64f*patina)+shine*.51f+c*.14f;
 if(medium==darkWood)return V(28,15,11)*illum*(.58f+.74f*patina)+shine*.19f+c*.11f+V(4,3,5);
 if(medium==gunMetal)return base*.74f+V(34,22,15)*illum+shine*1.01f+c*.2f;
 if(medium==littleStud)return base+V(51,34,19)*illum+shine*.94f+c*.15f;
 if(medium==wetRub)return V(15,11,11)*illum+V(2,2,4)+shine*.56f+c*.098f;
 if(medium==gripCord)return V(36,25,22)*illum*(.71f+.42f*patina)+V(4,3,4)+shine*.21f+c*.27f;
 return base+shine*.76f+c*.23f;
}
