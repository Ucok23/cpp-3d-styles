#pragma once
// Included in Ship. A merchant brig with a round transom, two short
// raised galleries and a low open waist. X runs from the stern to stem.
 float comingAbout()const{return step(3.15f,4.74f,t)*step(8.26f,6.51f,t);}
 float launchRig()const{return step(4.61f,2.71f,t);}
 float collar(float s)const{return step(.22f,.32f,s)+step(.238f,.404f,-s);}
 float sill(float s)const{return 1.06f+4.8f*s*s-1.3f*s;}
 float silverSheer(float s)const{
  float pass=step(7.02f,8.64f,t)*step(13.22f,12.17f,t);
   float q=step(.215f+.051f*pass,.324f+.039f*pass,s);
  float r=step(.241f+.038f*pass,.397f+.044f*pass,-s);
  float high=q*(10.5f+11.f*s*s)+r*(12.3f+1.11f*s*s-3.17f*pass);
  float turned=-comingAbout()*step(.48f,.95f,-s)*1.43f;
  float low=launchRig()*(3.4f*step(.34f,.65f,-s)+3.7f*step(1,.49f,fabs(s)));
  return sill(s)+high+turned-low;
 }
 float silverWidth(float s)const{
  // Moulded width, measured to the outer skin of the planks.
  constexpr float beamAt[][2]={
   {-1,20.5f},{-.94f,22.8f},{-.75f,26.7f},{-.56f,28.5f},{-.36f,30.1f},
   {-.18f,31.1f},{0,31.3f},{.2f,30.8f},{.4f,29.3f},{.59f,25.15f},
   {.73f,20.5f},{.85f,13.3f},{.92f,8.3f},{.97f,3.5f},{1,.92f}
  };
  return track(beamAt,s);
 }
 float floorTimber(float s)const{
  float ends=step(.66f,1,fabs(s));
  return -32.5f+ends*(s>0?5.9f:4.2f)-12.7f*comingAbout()*step(.28f,.76f,-s);
 }
 V brigTimber(float s,float y,float side,float extra=0)const{
  float q=sill(s),low=floorTimber(s);
  float d=clamp((q-y)/(q-low));
  float cap=step(2,27,y-q);
  float foot=step(6,-24,y);
  float aft=step(.57f,1,-s),fore=step(.53f,1,s);
  float half=silverWidth(s);
  float x=s*length;
  x+=aft*(.82f-2.4f*(1-side*side)+2.7f*foot+6.21f*sq(d));
  x-=fore*(1.4f+5.33f*foot-3.1f*cap+.67f*sq(d));
  float bulge=(1+.046f*sin(pi*d)-.092f*cap);
  float tuck=sqrt(max(0.f,1-powf(d,2.35f)));
  float pass=step(7.07f,8.31f,t)*step(13.12f,11.74f,t);
   float w=half*bulge*(.13f+.87f*tuck);
   x+=pass*(7.31f*aft-3.6f*fore);
   w*=1-pass*.061f;
  float water=.15f*sinf(5*s+.21f*y)+.073f*sinf(24*s-.156f*y);
  return {x,y,side*(w+extra+water*.38f)};
 }
 V silverHull(float s,float drop,float side)const{return brigTimber(s,silverSheer(s)-drop,side);}
 V quarterdeck(float s,float side)const{
  float high=step(.20f,.35f,s)+step(.24f,.46f,-s);
  V p=brigTimber(s,silverSheer(s)-1.2f,side*.942f);
  p.y-=1.f+2.f*high;
  return p;
 }
 void brigPort(float s,float y,float side,bool tall,bool deep){
  float w=tall?.027f:.032f;
  float h=tall?3.57f:2.31f;
  auto loc=[&](float u,float v,float out){return brigTimber(u,sill(u)+v,side,out);};
  V a=loc(s-w,y+h,.71f),b=loc(s+w,y+h,.71f),c=loc(s+w,y-h,.71f),d=loc(s-w,y-h,.71f);
  quad(a,b,c,d,Paint(iron,.096f));
  auto gasket=[&](V p,V q,float scale){
   spar(p,q,scale,Paint(rail,.57f),6);
   V trim=V(.07f,.17f,.51f*side);
   spar(p+trim,q+trim,scale*.51f,Paint(filigree,deep?1.15f:.64f),6);
  };
  gasket(a,b,.48f);gasket(b,c,.62f);gasket(c,d,.69f);gasket(d,a,.58f);
  if(tall){
   spar(loc(s,y-h,.92f),loc(s,y+h,.92f),.33f,Paint(brass,.43f),5);
   spar(loc(s-w,y,.94f),loc(s+w,y,.94f),.25f,Paint(brass,.76f),4);
   float k=side*.99f;
   quad(a+V(0,0,k),b+V(0,0,k),mix(b,c,.41f)+V(0,0,k),mix(a,d,.47f)+V(0,0,k),Paint(iron,.38f));
  }else{
   V base=loc(s,y,1),top=loc(s,y,2.59f);
   spar(base,top,1.26f,Paint(iron,.68f),8,.76f);
   bead(top,V(1.04f,.95f,.28f),Paint(iron,.22f),6);
  }
 }
 void brightwork(float side){
  // The main wales pass continuously under both elevated decks.
  for(float v:{-18.4f,-14.1f,-8.85f,-6.95f,-.38f}){
   V last;
   for(int i=0;i<=74;i++){
    float s=-1+2.f*i/74.f;
    V p=brigTimber(s,sill(s)+v,side,.45f);
    bool gold=v>-1.f||fabs(v+8.85f)<.1f;
    if(i){
     spar(last,p,gold?.61f:.39f,Paint(rail,gold?.96f:.55f),7);
     V lip=V(0,gold?.37f:.23f,side*.27f);
     spar(last+lip,p+lip,gold?.24f:.15f,Paint(filigree,gold?.92f:.52f),5);
    }
    if(i%3==0)bead(p+V(0,0,side*.42f),V(.33f),Paint(brass,.59f),5);
    last=p;
   }
  }
  // Pinrail on the high stern, open timber on the forecastle.
  for(int end:{-1,1}){
   int count=end<0?14:19;
   float bottom=end<0?.402f:.326f;
   V prev,prev2,prev3;
   for(int j=0;j<=count;j++){
    float phase=float(j)/count;
    float s=end*mix(bottom,1.f,phase);
    float high=end<0?6.7f:2.5f*launchRig();
    V base=silverHull(s,.11f,side);
    V cap=base+V(0,high+1.15f,side*.23f);
    V lip=brigTimber(s,base.y-1.06f,side,.52f);
    if(j){
     spar(prev,cap,.78f,Paint(rail,1.12f),7);
     spar(prev+V(0,.31f,0),cap+V(0,.31f,0),.32f,Paint(filigree,.91f),7);
     spar(prev2,lip,.57f,Paint(brass,.87f),6);
     spar(prev3,base,1.29f,Paint(rail,.76f),7);
    }
    if(end<0||launchRig()>.035f){
     spar(base,cap,.77f,Paint(oak,.83f),7,.68f);
     bead(base+V(0,.71f*high,0),V(.96f,1.25f,.94f),Paint(iron,.93f),6);
     if(j%3==0)bead(cap,V(.91f),Paint(filigree,.79f),6);
    }
    if(j==0){
     spar(base,cap+V(0,1.8f,0),1.14f,Paint(rail,.92f),7,.79f);
     bead(cap+V(0,2.09f,0),V(1.42f),Paint(iron,.91f),8);
    }
    if(j%3==1){
     V low=brigTimber(s,sill(s)+.4f,side,.68f);
     spar(low,lip,.38f,Paint(oak,.74f),5);
    }
    prev=cap;prev2=lip;prev3=base;
   }
  }
  // Curved edge at the step down into the waist.
  V previous;
  for(int i=0;i<=52;i++){
   float s=mix(-.417f,.361f,i/52.f);
   V p=silverHull(s,-.41f,side);
   if(i)spar(previous,p,1.03f,Paint(rail,.94f),7);
   previous=p;
  }
  for(float s:{-.79f,-.512f,.438f,.711f})brigPort(s,s<0?5.96f:5.33f,side,s<0||s<.5f,s<-.68f||s>.65f);
  for(float s:{-.59f,.42f,.636f,.79f})brigPort(s,-3.93f,side,false,true);
  // A few ribs lean across the plating, worn polish on each top edge.
  for(float s:{-.92f,-.67f,-.38f,.31f,.554f,.906f}){
   V prev;
   float high=silverSheer(s)-1.6f;
   for(int j=0;j<=8;j++){
    float y=mix(-18.f,high,j/8.f);V p=brigTimber(s+(.0011f*y),y,side,.42f);
    if(j)spar(prev,p,.48f,Paint(rail,.66f),6);
    prev=p;
   }
  }
 }
 void roundTransom(){
  // A separate stern gallery rides above the rudder. The slats narrow
  // toward the keel and follow the curved run of the transom proper.
  float facing=comingAbout();
  auto gallery=[&](float v,float d){
   float crest=silverSheer(-1)+3.3f*sq(v)+5.46f*facing*step(-.35f,.66f,v);
   V p=brigTimber(-1,crest-d,v);p.x-=.9f;
   return p;
  };
  patch(23,27,Paint(mahogany,.67f),[&](float u,float v,float&x,float&y){
   V p=gallery(2*u-1,v*69);x=p.z;y=p.y;return p;
  });
  for(float d:{-.13f,1.6f,7.3f,10.2f,16.7f,22.8f,30.7f,36.2f}){
   V last;
   for(int i=0;i<=17;i++){
    float t=mix(-1.f,1.f,i/17.f);V p=gallery(t,d);
    if(i)spar(last,p,d<.1f?1.07f:.65f,Paint(rail,.84f),7);
    if(d<.1f){
     V high=p+V(-.21f,5.47f+.31f*sq(t),0);
     spar(p,high,.86f,Paint(rail,1.28f),6,.68f);
     if(i%2)bead(high,V(.98f),Paint(filigree,1.39f),7);
     if(i)spar(last+V(-.21f,5.6f,0),high,.84f,Paint(rail,1.1f),6);
    }
    last=p;
   }
  }
  for(int i=-3;i<=3;i++){
   float v=.25f*i;V p=gallery(v,5.19f);
   block(p-V(.5f,0,0),V(.84f,3.75f,3.1f),Paint(warmGlass,.51f,i+3));
   spar(p+V(-.82f,1.9f,-1.7f),p+V(-.82f,1.9f,1.7f),.26f,brass,5);
  }
  // Sloping stern cabin over the rudder head. During the crossing
  // the amber sky travels across the panes one light at a time.
  float show=step(2.21f,4.16f,t)*step(8.76f,7.11f,t);
  V house=gallery(.21f,-6.4f)+V(8.41f,2.67f,0);
  float lift=-9.1f+show*7.4f;
  house.y+=lift;
  V roof=house+V(0,7.8f,0);
  block(house,V(14.7f,14.8f,23.9f),Paint(iron,.34f));
  block(roof,V(17.5f,1.05f,26.8f),Paint(rail,.73f));
  block(roof+V(0,1.1f,0),V(14.43f,.91f,24.7f),Paint(oak,1.18f));
  for(float side:{-1.f,1.f}){
   V j=roof+V(0,.4f,side*13.4f);
   spar(j-V(8.7f,0,0),j+V(8.7f,0,0),.68f,Paint(filigree,1.13f),7);
   for(int k=0;k<2;k++){
    V glass=house+V(-3.3f+k*6.1f,.48f,side*12.15f);
    block(glass,V(5.19f,8.79f,.38f),Paint(warmGlass,1.32f,k+4));
    spar(glass+V(-2.9f,-4.8f,side*.19f),glass+V(-2.9f,5.1f,side*.19f),.53f,rail,6);
    spar(glass+V(-2.57f,-.3f,side*.42f),glass+V(2.57f,-.3f,side*.42f),.33f,brass,6);
   }
  }
  for(int k=0;k<4;k++){
   V loc=house+V(-7.51f,.48f,-8.58f+5.72f*k);
   block(loc,V(.43f,9.65f,5.22f),Paint(warmGlass,1.86f,k));
   for(float side:{-1.f,1.f}){
    V edge=loc+V(-.28f,0,2.72f*side);
    spar(edge-V(0,5.4f,0),edge+V(0,5.4f,0),.39f,Paint(oak,1.28f),6);
   }
   for(float z:{-4.96f,-.77f,4.86f}){
    V edge=loc+V(-.36f,z,0);
    spar(edge-V(0,0,2.7f),edge+V(0,0,2.7f),.35f,Paint(brass,.63f),5);
   }
  }
  for(float side:{-1.f,1.f}){
   V lantern=gallery(side*.82f,-6.21f);
   V stem=lantern+V(-.52f,3.16f,0);
   spar(lantern,stem,.47f,rail,6);
   bead(stem,V(1.37f,2.36f,1.37f),Paint(warmGlass,.93f,6+side),7);
   spar(stem+V(0,1.27f,0),stem+V(0,2.38f,0),1.56f,brass,8,.1f);
  }
  V foot=gallery(0,5.2f);
  V tip=foot+V(1.7f,-39.8f-31.4f*facing,-11.4f*facing);
  for(float z:{-1.f,1.f}){
   V offset=V(0,0,z*1.56f);
   V stern=brigTimber(-1,-16.f,z*.13f);
   quad(foot+offset,stern+V(11,-4,0),stern+V(5,-18,0),tip+offset,Paint(iron,.41f));
   V gusset=V(.51f,-29,9.4f*z);
   quad(foot+offset,foot+gusset,stern+V(8,-17,z*6),tip+offset,Paint(mahogany,.37f));
  }
  spar(foot,tip,2.74f,Paint(rail,.67f),9,.67f);
  spar(foot+V(-2,0,0),tip+V(-2,0,0),.57f,Paint(oak,1.4f),6,.67f);
  for(float s:{-1.f,1.f}){
   V base=gallery(s*.85f,18.1f);
   block(base+V(-1.74f,0,0),V(7,1.14f,7.4f),iron);
   for(int k=-2;k<=2;k++){
    V p=base+V(-4.9f,0,1.72f*k);
    spar(p,p+V(-1.21f,4.51f,0),.43f,rail,5);
    if(k<2)spar(p+V(-1.21f,4.51f,0),p+V(-1.21f,4.51f,1.72f),.46f,rail,5);
   }
  }
  // The counterweight emerges at the side during the turn.
  V blockPoint=gallery(-1,0)+V(0,1,-2.8f);
  float bloom=step(3.27f,4.41f,t)*step(7.71f,6.87f,t);
  if(bloom>.02f){
   V sphere=blockPoint+V(-6.1f,-2.4f-.89f*sin(t*5.2f),-11.19f+1.53f*sin(t*4.3f))*bloom;
   spar(gallery(-.62f,-6),sphere,.69f,cord,6);
   spar(gallery(-1,-9),sphere,.46f,cord,6);
   bead(sphere,V(7.12f,7.41f,7.27f)*bloom,Paint(anchor,.91f),14);
   spar(sphere+V(0,6,0),sphere+V(0,7,0),4.58f*bloom,Paint(rail,1.21f),9);
  }
 }
 void silverCastle(){
  for(float side:{-1.f,1.f}){
   patch(106,61,mahogany,[&](float u,float v,float&x,float&y){
    float s=2*u-1;
    float low=floorTimber(s)-32.f,top=silverSheer(s);
    float height=mix(top,low,v);
    x=s*length;y=height-sill(s);
    float grain=.12f*cosf(y*1.45f)+.056f*noise(x*.17f,y*.17f);
    return brigTimber(s,height,side,grain);
   });
   brightwork(side);
  }
  for(float s:{1.f,-1.f}){
   patch(14,28,Paint(mahogany,.63f),[&](float u,float v,float&x,float&y){
    V p=brigTimber(s,mix(silverSheer(s),floorTimber(s)-32,v),2*u-1);
    x=p.z;y=p.y;return p;
   });
  }
  patch(90,11,Paint(decking,.8f),[&](float u,float v,float&x,float&y){
   V p=quarterdeck(2*u-1,2*v-1);x=p.x;y=p.z;return p;
  });
  // The hatch, paired doors, brass companion rail and working winch.
  V hatch(2,-2.8f,0);
  block(hatch,{32,1.9f,26},Paint(iron,.61f));
  for(int i=-4;i<=4;i++){
   V p=hatch+V(3.23f*i,1.6f,0);
   spar(p+V(0,0,-12),p+V(0,0,12),.42f,Paint(rail,1.22f),5);
  }
  for(float s:{-1.f,1.f}){
   V capstan(38,11,s*18);
   spar(capstan,capstan+V(0,8,0),2.6f,Paint(oak,1.67f),10);
   spar(capstan+V(0,6.2f,0),capstan+V(0,7.9f,0),3.33f,Paint(filigree,1.13f),12);
   spar(capstan+V(-4,7.1f,0),capstan+V(4,7.1f,0),.51f,oak,6);
   for(float d:{1.f,-1.f}){
    V p=quarterdeck(.47f*d,.79f*s);
    spar(p,p+V(0,5,0),.62f,rail,5);
    V railEnd=p+V(0,5,0);
    spar(railEnd,railEnd+V(0,0,-24*s),.68f,rail,6);
   }
  }
  V stem=brigTimber(1,silverSheer(1)+1.4f,0);
  V below=brigTimber(1,floorTimber(1),0);
  spar(stem,below,1.92f,Paint(rail,1.04f),8,.88f);
  roundTransom();
 }
 V silverBoom()const{return V(length+51,boat.sprit,0);}
 void silverBowsprit(){
  V bow(length-7,silverSheer(1)-6,0),end=silverBoom();
  spar(bow,end,2.13f,Paint(oak,1.35f),12,.51f);
  for(float u:{.07f,.23f,.41f,.74f,.84f,.93f}){
   V a=mix(bow,end,u);spar(a,a+(end-bow)*.024f,2.91f-1.32f*u,Paint(rail,1.1f),9);
   spar(a,a+(end-bow)*.007f,3.02f-1.34f*u,Paint(filigree,.99f),8);
  }
  V a=mix(bow,end,.68f),b=silverHull(.96f,9,-.46f);
  V crossbeam=boat.toLocal(boat.origin+V(18,0,4));
  spar(a-crossbeam,a+crossbeam,1.04f,Paint(rail,1.1f),8);
  auto hanging=[&](float u,float v){
   V tip=mix(bow,end,.22f+.22f*u);
   V q=mix(tip,b+V(-4+4*u,0,4*u),v);
   float sag=(24+6*u)*4*v*(1-v);
   return q+V(sag*.37f+1.11f*sinf(4*u+t*2)*v,-sag,1.8f*sinf(3.6f*t+u)*v*(1-v));
  };
  for(float u:{0.f,.53f,1.f}){
   V last=hanging(u,0);
   for(int i=1;i<=24;i++){
    V p=hanging(u,i/24.f);
    spar(last,p,.43f,cord,5);last=p;
   }
  }
  for(int i=0;i<6;i++){
   float v=(i+1)/7.f;
   wire(hanging(0,v),hanging(1,v),.28f,1.9f,cord);
  }
  V top=mix(bow,end,.88f)+V(-3,5,0);
  wire(top,a+crossbeam,.48f,.8f,cord);
  wire(top,a-crossbeam,.46f,.8f,cord);
  spar(top,mix(bow,end,.82f),.81f,rail);
  for(float side:{-1.f,1.f}){
   wire(a+side*crossbeam,b+V(-3,21,side*7),.41f,7,cord);
   wire(a+side*crossbeam,end,.38f,2,cord);
   wire(a+side*crossbeam,a+side*crossbeam*.51f,.38f,4,cord);
   bead(a+side*crossbeam,V(1.28f),iron);
   for(int i=0;i<6;i++){
    float s=i*.105f;
    spar(a+crossbeam*(side*s),a+crossbeam*(side*(s+.049f)),1.46f,Paint(rope,.93f),7);
   }
  }
  bead(end,V(2.67f),Paint(brass,1.18f),10);
 }
