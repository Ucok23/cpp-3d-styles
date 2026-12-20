#pragma once

// The coats of the limbs and the head respond to different impulses. Sample
// the articulated anchors in the recent past and integrate the impulse
// response of a damped pendulum. Three lengths per anchor represent the
// tightly curled undercoat, long winter wool and free guard hairs. Retaining
// a finite history makes an arbitrary frame range reproducible.
struct CoatResponse {
 enum Anchor {Shoulder,Hip,Chin,BrowLine,EarL,EarR,ElbowL,ElbowR,
              WristL,WristR,HockL,HockR,HeelL,HeelR,Count};
 using Points=array<V,Count>;
 array<Points,3> drag{};
 Points previous{};
 static Points anchors(const Pose &p){
   Points a{};
   a[Shoulder]=p.shoulder;
   a[Hip]=p.hip;
   a[Chin]=p.head({0,1.49f,-.562f});
   a[BrowLine]=p.head({0,.711f,-.643f});
   a[EarL]=p.head({-.774f,.656f,.101f});
   a[EarR]=p.head({ .774f,.656f,.101f});
   for(int j=0;j<4;j++){
     float side=j%2?1:-1;
     V top=j<2?p.shoulder:p.hip;
     auto &ft=p.feet[j];
     V ankle=ft.orient(V(0,.345f,-.163f)*p.size,ft.facing(side,p.turn));
     V elbow=lerp(top,ankle,.463f)+p.size*V(.42f*side,.062f*ft.scuff,-.063f-.219f*ft.scuff);
     a[(j<2?ElbowL:HockL)+j%2]=elbow;
     a[(j<2?WristL:HeelL)+j%2]=ankle;
   }
   return a;
 }
 CoatResponse(const Pose& p){
   // Integrate acceleration, not absolute velocity. Uniform travel should not
   // make a patch of hair lean backwards when the surrounding air travels too.
   Points next=anchors(p);
   Camera a(p.f-1);Pose q(a,p.animal);
   Points now=anchors(q);
   for(int j=1;j<=33;j++){
      Camera c(p.f-(j+1));Pose past(c,p.animal);
      Points before=anchors(past);
      float age=j/30.f;
      float taper=step(1.12f,.71f,age);
      for(int k=0;k<3;k++){
        float frequency=(k==0?14.47f:k==1?9.24f:6.72f);
        float damping=k==0?8.36f:k==1?5.83f:4.33f;
        float w=30.f*taper*expf(-damping*age)*sinf(age*frequency)/frequency;
        for(int i=0;i<Count;i++)
           drag[k][i]-=(next[i]+before[i]-now[i]*2.f)*w;
      }
      if(j==3)for(int i=0;i<Count;i++)
         previous[i]=(next[i]-before[i])*15.f;
      next=now;now=before;
   }
   for(int k=0;k<3;k++)for(int i=0;i<Count;i++){
     float g=(k==0?.057f:k==1?.108f:.16f)*p.size;
     V lag=drag[k][i];
     lag.z*=.631f;
     lag.x*=1.181f;
     lag.y*=.871f;
     drag[k][i]=lag*(g/safeSqrt(norm2(lag)+g*g));
   }
 }
 V weighted(int joint,float mass)const{
   float q=clip(mass,0.f,1.999f);int k=int(q);
   return lerp(drag[k][joint],drag[k+1][joint],q-k);
 }
 V impulse(Zone zone,int leg,float along,float side,float mass)const{
   auto at=[&](int i){return weighted(i,mass);};
   switch(zone){
     case Shin:
     case Fetlock:{
       float k=zone==Fetlock?1.f:step(.34f,.99f,along);
       return lerp(at((leg<2?ElbowL:HockL)+leg%2),at((leg<2?WristL:HeelL)+leg%2),k);
     }
     case Back:return lerp(at(Shoulder),at(Hip),step(.23f,.91f,along));
     case Scapula:return lerp(at(Shoulder),at(ElbowL+leg),.367f);
     case Sideburn:return at(Chin);
     case Fringe:return at(side<0?EarL:EarR);
     case Temple:return lerp(at(Shoulder),at(Chin),.61f);
     case Lashes:return V(0);
     default:return at(BrowLine);
   }
 }
};
