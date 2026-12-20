#pragma once
#include "occlusion.h"
// Every lock has an attached follicle region, three or four daughter locks,
// then fine shafts. The wind field, pressure and footfalls bend the guides.
// The loose guard hairs also respond to the higher frequencies.
inline void Beast::grow(const HairPlan &plan,FiberShadow &sm,vector<Strand>& hair){
 if(getenv("MASK")&&(atoi(getenv("MASK"))&(1<<plan.zone)))return;
 const auto zone=plan.zone;
 float side=plan.side;
 // Ribbon width includes the spaces between fibres in an unresolved tuft.
 // The shadowing cross-section is the sum of the actual keratin widths.
 float fill=zone==Brow?(side>0?.067f:.028f):zone==Whisker?.043f:zone==Crest?.253f:
            zone==Fringe?.31f:zone==Shin?.253f:.331f;
 if(level)fill*=level==1?1.74f:2.65f;
 const Foot& ft=p.feet[plan.leg];
 int pack=zone==Scapula?9:zone==Fringe?5:zone==Lashes?5:zone==Fetlock?17:zone==Shin||zone==Back?47:zone==Whisker?99:zone==Brow?88:42;
 float wave=p.t,sweep=p.feet[0].swing-p.feet[1].swing;
 float jolts=p.feet[1].impact+p.feet[0].impact;
 for(int g=0;g<plan.count/pack;g++){
   Rng rng(mixbits(plan.seed+g*29719u));
   float u0=rng.get(),v0=rng.get();
   float lean=rng.signed1(),twirl=rng.signed1(),crimp=rng.signed1(),alpha=rng.get();
   float mass=.81f+.33f*alpha+.264f*ns(u0*14,v0*11,int(plan.seed));
   float ju=.012f,jv=.026f,len=.25f,bulk=.137f,curl=.088f,thick=.0049f;
   float dir0=.127f*ns(31*u0,6*v0,47)+lean*.1f;
   float shade=.79f+.23f*ns(17*u0,7*v0,141)+.27f*ns(41*u0,8*v0,12)+rng.signed1()*.25f;
   shade=max(.21f,shade);
   float wind=.101f*sinf(3.29f*wave+u0*15-v0*4)
             +.062f*cosf(5.23f*wave+u0*23+v0*2)
             +.038f*sinf(8.17f*wave+v0*17+u0*11);
   float sweepZ=.084f+.049f*cosf(2.34f*wave+u0*29+v0*4);
   V guide={dir0,-1,sweepZ};
   float fork=0;
   switch(zone){
    case Cuff:return; // Generated from the moving Shin patch in fetlocks().
    case Back:
     ju=.0069f;jv=.017f;len=.387f+.069f*sin(pi*v0);
     guide.x+=.069f;guide.z+=.13f+.092f*jolts;
     wind+=.073f*sweep;bulk=.121f;thick=.00573f;break;
    case Temple:
     ju=.013f;jv=.018f;len=.224f;guide.x+=.085f;thick=.00545f;
     wind-=.13f*sweep;break;
    case Shin:
     v0*=.99f;ju=.0171f;jv=.029f;
     len=(.379f-.094f*v0)*(.56f+.44f*step(1.f,.89f,v0));thick=.00525f;
     guide.x+=side*(.046f+.087f*ft.scuff+.163f*step(.34f,.88f,v0));
     guide.z+=.163f*ft.scuff+.177f*ft.swing;
     guide.z-=.34f*ft.impact;
     wind+=.066f*sweep+side*-.094f*ft.impact;
     wind+=side*.082f*ft.swing;
     shade*=.967f;curl=.118f;
     bulk=.124f+.053f*ft.scuff;break;
    case Fetlock:
     v0*=.671f;ju=.018f;jv=.061f;len=.151f+.043f*ft.scuff;bulk=.148f;
     guide={side*(.327f+.163f*ft.scuff)+dir0,-.68f,.108f+ft.pitch*.49f};
     thick=.00339f;shade*=1.11f;break;
    case Crest:{
     v0=.003f+v0*.694f;
     ju=.013f;jv=.019f;curl=.131f;
     float temple=step(.12f,.245f,v0);
     len=.092f+.178f*temple;bulk=.197f-.1f*temple;
     float part=sinf((u0-.49f)*tau);
     guide={.29f*part+.034f+dir0,-.96f,.059f-.19f*(1-temple)};
     wind*=.54f;shade*=1.17f;thick=.00426f;break;
    }
    case Tress:
    case Brow:
     ju=.067f;jv=.101f;curl=.206f;
     if(side<0){
       len=.151f-.046f*step(.66f,1.f,u0);
       guide=V(.97f,-.126f-.25f*u0,-.246f);
       fork=-.061f;shade*=1.263f;
     }else{
       len=.212f+.082f*step(.08f,.48f,u0)*step(.948f,.641f,u0);
       guide=V(.194f+.213f*sin(tau*u0),-.848f,-.392f);
       fork=.033f;shade*=1.061f;
     }
     bulk=.129f;wind*=.426f;thick=.00407f;break;
    case Whisker:
     ju=.025f;jv=.056f;curl=.161f;len=.367f-.029f*v0;bulk=.126f;
     guide=V(-.023f+.133f*step(.43f,.69f,u0)+.239f*dir0,-1,-.353f);
     wind*=.58f;thick=.00501f;break;
    case Scapula:
      ju=.011f;jv=.023f;curl=.112f;bulk=.129f;len=level==1?.327f:.42f;
      guide=V(side*.031f+dir0,-1,.274f+ft.swing*.241f);
      thick=.00502f;shade*=1.074f;break;
    case Sideburn:
     ju=.061f;jv=.031f;curl=.113f;len=.14f+.194f*step(.07f,.41f,v0);bulk=.19f;
     guide=V(side*(.13f+.116f*twirl),-1,.061f+dir0);
     thick=.0049f;shade*=1.09f;break;
    case Lashes:
     u0=.48f+.527f*u0;v0=.017f+.076f*v0;ju=.026f;jv=.028f;len=.023f;
     guide=V(side*(.53f+.31f*cosf(u0*tau)),.27f-.61f*sinf(u0*tau),-.23f);
     thick=.00198f;shade*=.48f;wind*=.09f;bulk=.11f;break;
    case Fringe:
     v0=rng.between(.479f,.994f);len=.09f+.026f*rng.get();ju=.014f;jv=.053f;curl=.091f;bulk=.063f;
     guide={side*(.45f+cosf(u0*tau)-.26f*sinf(u0*tau)),-sinf(u0*tau)+cosf(u0*tau)*.35f-.18f,-.021f};
     thick=.00117f;shade*=1.19f;wind*=.51f;break;
   }
   auto mid=m.root(plan.patch,u0,v0);
   if(mid.n.z>.79f&&zone!=Fringe&&dot(mid.n,herdKey)<-.2f)continue;
   float spin=6.16f+rng.signed1()*1.61f;
   float randphase=twirl*pi;
   V direction=normalized(guide);
   V hat=normalized(cross(direction,mid.n));
   V perpendicular=normalized(cross(hat,direction));
   float lowWind=.048f*cosf(7.4f*wave+crimp*4.73f+u0*14+v0*12);
   float lit=1+.14f*ns(u0*61,v0*12,119);
   uint32_t s=rng.gen();
   for(int branch=0;branch<pack;branch+=6){
     Rng lock(mixbits(s+branch*161u));
     float su=lock.signed1(),sv=lock.signed1();
     float lu=frac(u0+su*ju),lv=sat(v0+sv*jv);
     auto stem=m.root(plan.patch,lu,lv);
     float branchShade=lock.between(.84f,1.18f);
     float stemAngle=lock.signed1()*.036f;
     float stemLength=lock.between(.876f,1.11f);
     float stemCurl=lock.signed1()*.313f;
     for(int k=0;k<6&&k+branch<pack;k++){
       Rng r(mixbits(s+(branch+k)*11629u));
       bool guard=k+branch==0||(k==5&&r.get()<.23f);
       bool under=!guard&&k<=1&&zone!=Fringe;
       float u=frac(lu+ju*.455f*r.signed1()),v=sat(lv+jv*r.signed1()*.59f);
       if((zone==Brow||zone==Whisker)&&abs(u-u0)>.5f)continue;
       auto b=m.root(plan.patch,u,v);
       if(b.n.z>.66f&&zone!=Fringe&&dot(b.n,herdKey)<.02f)continue;
       float length=mass*stemLength*r.between(.916f,1.084f)*len;
       if(level==1&&zone==Whisker)length*=1.327f;
       if(level==1&&zone==Brow)length*=1.278f;
       float outward=bulk;
       V dir=direction;
       float density=1;
       if(zone==Crest){
         float nose=step(.212f,.357f,u)*step(.788f,.643f,u);
         float temple=1-nose*step(.168f,.321f,v);
         float bare=step(.713f,.451f,v);
         density=temple*bare;
         if(density<.062f)continue;
         length*=.22f+.78f*density;
         if(v<.107f){
            float root=step(.107f,.017f,v);
            dir+=V(-.14f,.37f,-.26f)*root;
            outward+=root*.51f;
            if(v<.015f&&guard&&r.get()<.72f){
              dir+=V(.038f,2.68f,.537f);
              length*=1.34f;
            }
         }
       }else if(zone==Brow||zone==Whisker){
         if(zone==Brow){
           if(side<0){
             dir.y+=.124f*(1-v);
             length*=.873f+.193f*sin(v*pi);
           }else{
             dir.x+=.159f*ns(12*u,3*v);
             length*=1-.33f*step(.57f,.92f,u);
           }
         }else{
           length*=.38f+.62f*step(.34f,.09f,abs(u-.61f));
           dir.x+=.139f*ns(u*7,v*11,62);
         }
       }else if(zone==Shin||zone==Fetlock){
         V h=rotYZ(rotXY(rotXZ((b.p-ft.centre)/p.size,-ft.facing(side,p.turn)),-ft.bank),-ft.pitch);
         float front=step(-.041f,-.26f,h.z);
         float height=sat((h.y-.078f-.077f*front)/.264f+.534f*ft.scuff);
         float pale=step(.49f,.862f,v);
         if(zone==Fetlock)pale=1;
         length*=lerp(1.f,height,pale*.827f);
         density=1-pale*(1-step(.071f+.093f*front,.189f+.123f*front,h.y))*(1-.822f*ft.scuff);
         if(density<.1f)continue;
         float swing=step(-.041f,-.617f,ft.pitch);
         dir.x+=pale*side*(.197f-.488f*swing);
         dir.z+=pale*(.067f-.559f*swing-.173f*front);
         length*=1+pale*(.08f+.271f*swing);
       }
       if(guard){outward+=.089f;length*=r.between(1.124f,1.39f);}
       if(under){length*=.79f;outward*=.76f;}
       float waveAngle=randphase+stemCurl+r.signed1()*.197f;
       float frizz=r.between(.003f,.014f)*(guard?1.6f:1.f);
       dir+=hat*(stemAngle+frizz*r.signed1())+V(r.signed1()*.044f,0,r.signed1()*.041f);
       dir-=b.n*min(0.f,dot(dir,b.n))*(zone==Brow||zone==Whisker?.24f:.968f);
       dir=normalized(dir+b.n*.058f);
       V mixture=lerp(mid.p,stem.p,.225f)-b.p;
       float spread=guard?.366f:(zone==Scapula?.782f:1.017f);
       float amount=shade*branchShade*lit*r.between(.80f,1.23f);
       float bleach=step(.797f,.98f,r.get());
       if(zone==Lashes)bleach=0;
       else if(guard)bleach=.69f+.31f*bleach;
       V pigment=lerp(b.c,V(198,161,124),bleach*.66f)*amount;
       if(under)pigment*=.77f;
       V center=b.p-b.n*(zone==Fringe?.0004f:.0039f);
       float bright=r.between(.67f,1.247f)*(guard?1.58f:1.f);
       float width=thick*p.size*r.between(.78f,1.18f)*(.38f+.62f*density);
       if(guard)width*=.41f;
       if(under)width*=1.97f;
       if(zone==Crest&&v<.03f)width*=.62f;
       if(level)width*=level==1?1.172f:1.314f;
       bool visible=b.n.z<.61f||zone==Fringe;
       Strand strand;
       strand.n=b.n;strand.width=width;strand.pigment=pigment;
       strand.ao=b.ao;strand.shininess=bright;strand.melanin=bleach;strand.zone=zone;
       strand.wrap=su*.63f*crimp+sv*.47f;strand.cast=alpha;
       float reaction=zone==Shin||zone==Fetlock||zone==Scapula?p.stress.slap[plan.leg]:p.stress.flutter;
       float delay=mass*.62f+stemLength*.38f;
       V drift{wind+lowWind+.104f*p.stress.drag*delay,.046f*jolts+.119f*reaction*delay,.048f*crimp+.083f*p.stress.advance};
       float phase=r.get()*tau;
       float fWind=guard?.043f*cosf(8.34f*wave+phase):0;
       float dl=p.size*length;
       float softness=step(.057f,.511f,length)*(guard?2.19f:under?1.174f:1.772f);
       V inertia=response.impulse(zone,plan.leg,v0,side,softness);
       float amplitude=guard?1.241f:under?.513f:1.019f;
       inertia*=amplitude*step(.03f,.241f,length);
       if(zone==Shin){
          float ankle=step(.451f,.921f,v0);
          float brush=ankle*(.127f+.432f*ft.scuff+.227f*ft.swing)*side;
          dir.x+=brush;
          dir.z+=.179f*ankle*ft.scuff;
          dir=normalized(dir);
          inertia+=hat*(.017f*ankle*(ft.scuff+.42f*ft.impact));
       }
       V prev;
       for(int j=0;j<Strand::K;j++){
         float t=float(j)/(Strand::K-1),q=t*t;
         float turn=waveAngle+spin*t;
         float fall=outward*(1-.63f*t)+.071f*sq(1-t);
         V root=center+(dir+b.n*fall)*(dl*t);
         root+=mixture*(spread*step(.021f,.813f,t));
         V shape=hat*(sinf(turn)*curl+frizz*sinf(phase+9.53f*t)+fWind*t)
               +perpendicular*(cosf(turn)*curl*.637f);
         root+=dl*t*(shape*(1.067f+.337f*t)+drift*t);
         root+=dl*q*(.061f*reaction+.041f*p.stress.exertion)*sin(4.41f*t+phase*.11f)*hat;
         root.y-=q*dl*(.164f+fork*.6f);
         root.x+=q*dl*fork;
         if(zone==Shin||zone==Back||zone==Scapula){
           float align=step(.49f,.94f,abs(b.n.x));
           root.x=lerp(root.x,center.x+dl*t*(wind*.56f+.101f*lean+.131f*crimp)+.041f*b.n.x*sin(pi*t),align*.602f);
           root.y-=dl*q*.053f;
         }
         root+=inertia*(q*(1.141f-.141f*t));
         if(zone==Shin||zone==Fetlock){
           float h=step(.831f,.178f,center.y-ft.centre.y);
           float bend=step(-.039f,-.518f,ft.pitch)*h;
           root.x-=side*dl*q*bend*.196f;
           root.z-=dl*q*(.136f+.417f*bend)*h;
           if(h>0){
             // Moving keratin lifts the fringe in an arc. Resolve the
             // contact in the local pad frame before its tilt and bank.
             float facing=ft.facing(side,p.turn);
             V hoof=rotYZ(rotXY(rotXZ((root-ft.centre)/p.size,-facing),-ft.bank),-ft.pitch);
             float frontal=step(-.066f,-.351f,hoof.z);
             float nail=(.123f+.219f*frontal+.046f*crimp-.081f*guard)*(.984f+.087f*ft.swing);
             float d=hoof.y-nail;
             float press=.442f*(safeSqrt(d*d+.000613f)-d)*h;
             if(press>.001f){
               V correction={-side*press*(.417f+.716f*bend),press,.293f*press};
               root+=p.size*rotXZ(rotXY(rotYZ(correction,ft.pitch),ft.bank),facing);
             }
           }
           float lift=step(.079f,-.061f,root.y);
           root.x+=side*dl*q*.352f*lift;
           root.y=max(.002f,root.y);
         }
         strand.xyz[j]=root;
         V projected=sm.project(root);
         if(j)sm.add(prev,projected,width*fill*(1-.813f*q));
         prev=projected;
       }
       if(visible)hair.push_back(strand);
     }
   }
 }
}
// A close, diffuse crimp lies under the long separated locks. Spread
// follicles over the surface independently of guard-hair cluster centres.
// The direction bends from the spine over the shoulder, down to the elbow.
inline void Beast::undercoat(const HairPlan &plan,FiberShadow &sm,vector<Strand>& hair){
  if(getenv("MASK")&&(atoi(getenv("MASK"))&(1<<plan.zone)))return;
  bool back=plan.zone==Back;
  bool plate=plan.zone==Scapula;
  bool neck=plan.zone==Temple;
  if(!back&&!plate&&!neck)return;
  int count=level==1?(back?38351:plate?22817:10009):level==0?(back?42781:plate?17813:7079):(back?10241:5281);
  if(back&&plan.leg>=2)count=level==1?6573:2217;
  float offset=unit(mixbits(plan.seed+159213u));
  for(int i=0;i<count;i++){
    // Visibility changes must leave the neighboring follicles untouched.
    Rng rng(mixbits(plan.seed^0x6428daau^(uint32_t(i)*40799u)));
    float u=frac(i*.61803399f+offset);
    float v=acosf(1-2*((i+.5f)/count))/pi;
    auto root=m.root(plan.patch,u,v);
    if(root.n.z>.49f)continue;
    if(root.n.x*plan.side<-.24f&&plate)continue;
    float phase=tau*rng.get();
    float lock=ns(u*16,v*8,73),sway=ns(u*19,v*14,53);
    float wave=sinf(2.79f*p.t+u*12.77f+v*14.43f);
    float wind=.127f+.147f*lock+.184f*wave;
    V direction=V(wind-.29f*root.n.x,-1,.173f+.13f*sway);
    direction=normalized(direction-root.n*min(0.f,dot(direction,root.n))*.89f);
    V hat=normalized(cross(direction,root.n));
    V lag=response.impulse(plan.zone,plan.leg,v,plan.side,.493f);
    float length=p.size*(back?.218f:plate?.192f:.133f)*rng.between(.713f,1.217f)*(1+.17f*lock);
    float curl=rng.between(.03f,.136f);
    float density=level==1?.0051f:.00461f;
    Strand strand;
    strand.n=root.n;
    strand.ao=root.ao;
    strand.zone=plan.zone;
    strand.shininess=rng.between(.417f,.916f);
    strand.width=p.size*density*rng.between(.579f,1.421f);
    strand.wrap=lock;strand.cast=sway;
    strand.melanin=.227f;
    strand.pigment=root.c*rng.between(.779f,1.121f)*(.916f+.201f*lock+.22f*sway);
    V prev;
    for(int k=0;k<Strand::K;k++){
       float t=float(k)/(Strand::K-1);
       float flick=sin(6.71f*t+phase)*curl;
       V flow=direction+hat*(flick+.066f*wind*t)+root.n*(.124f+.111f*sq(1-t));
       V q=root.p+flow*(length*t)+lag*(.47f*t*t)-root.n*.003f;
       strand.xyz[k]=q;
       V pt=sm.project(q);
       if(k)sm.add(prev,pt,strand.width*(1-.753f*t*t)*(level?.216f:.111f));
       prev=pt;
    }
    hair.push_back(strand);
  }
}

inline void Beast::scatter(const Strand& r,const FiberShadow& sm){
 V pp,pc;
 float old=0;
 float scale=r.width*stage.aa*focal;
 V view=normalized(V(0,eye,0)-r.xyz[0]);
 V H=normalized(herdKey+view);
 float edge=step(-.61f,.04f,r.n.z);
 float broad=dot(r.n,herdKey);
 bool cord=r.zone==Tress;
 bool brow=r.zone==Brow||cord,lock=r.zone==Whisker;
 bool fleece=r.zone==Shin||r.zone==Back||r.zone==Scapula;
 bool crest=r.zone==Crest;
 // Snow bounce enters the shaded outer edge but is cut off under the
 // belly and on the insides of the legs.
 float bounce=step(-.14f,-.81f,r.n.x)*(.79f+.21f*r.n.y);
 float lightSide=step(.07f,.69f,r.n.x);
 float extent=abs(r.xyz[0].x-p.shoulder.x)/p.size;
 float exposed=step(.34f,.82f,extent);
 float lateral=step(-.101f,.062f,rotXZ((r.xyz[0]-p.crown)/p.size,-p.yaw).x);
 float cover=sat(.24f+.85f*broad);
 float facing=step(-.47f,.92f,broad);
 float sky=step(-.57f,.83f,r.n.y);
 bool reflected=m.indirect.active();
 V ambientRoot=m.indirect.at(r.xyz[0]+r.n*(.83f*m.indirect.pitch)).incident(r.n);
 V ambientTip=m.indirect.at(r.xyz[7]+r.n*(.32f*m.indirect.pitch)).incident(r.n);
 float soft=.077f+.083f*sky+.101f*edge;
 if(fleece){
   soft*=1.066f;
   soft+=bounce*exposed*.779f;
   soft+=lightSide*exposed*.13f;
   cover=.21f+.81f*step(-.27f,.81f,broad);
 }
 if(brow)cover=lerp(.667f+.383f*cover,.087f+.854f*cover,lateral);
 if(lock)cover=.059f+.676f*lateral;
 if(crest)soft*=.446f;
 if(brow)soft+=.126f*(1-lateral);
 if(r.zone==Sideburn)soft+=bounce*.227f;
 for(int j=0;j<Strand::K;j++){
    float t=float(j)/(Strand::K-1);
    V loc=r.xyz[j],q=stage.project(loc);
    V sample=sm.project(loc);
    sample.z+=.013f*sm.dz;
    float absorb=sm.sample(sample);
    float trans=expf(-.701f*absorb);
    sample.z+=.091f*sm.dz;
    float local=max(0.f,absorb-sm.sample(sample));
    float ambient=.47f+.53f*expf(-.64f*local);
    V tangent=normalized(r.xyz[min(Strand::K-1,j+1)]-r.xyz[max(0,j-1)]);
    float visibility=m.shadowAt(m.lightProject(loc),.013f);
    float TdotL=dot(tangent,herdKey);
    float TdotH=dot(tangent,H);
    float diffuse=safeSqrt(1-sq(TdotL));
    float highlight=powf(sat(1-sq(TdotH+.087f)),21.f);
    float glint=powf(sat(1-sq(TdotH-.16f)),49.f);
    float bundle=sat(.517f+.396f*sin(4.517f*t+r.cast*5.22f+r.wrap*2.39f)+.21f*r.wrap);
    float crossSection=.263f+.927f*step(.274f,.835f,bundle);
    float sunlight=visibility*trans;
    if(brow)sunlight=lerp(.642f+.358f*visibility,.283f+.717f*visibility,lateral)*trans;
    if(lock)sunlight=(.278f+.722f*visibility)*trans;
    float gloss=r.shininess*(.74f*highlight+.26f*glint);
    // Outer scales pick up a narrow longitudinal glint, with the
    // secondary internal reflection offset by the tilt of the cuticle.
    float primary=powf(sat(1-sq(TdotH+.051f+.044f*r.wrap)),134.f);
    float secondary=powf(sat(1-sq(TdotH-.196f)),57.f);
    float spark=r.shininess*step(.734f,1.42f,r.shininess)*sunlight;
    float reflection=spark*(.71f*primary+.43f*secondary)*(.184f+.816f*cover);
    float keratin=(.86f+.34f*t)*r.shininess;
    float key=sunlight*(.146f+1.263f*cover)*(.19f+.81f*diffuse);
    if(fleece)key*=1.164f;
    if(brow)key*=lerp(1.282f,1.026f,lateral);
    if(lock)key*=1.029f;
    if(crest)key*=1.263f;
    float rim=edge*sunlight*sq(sat(.39f+cover));
    float spec=sunlight*(.133f+.867f*cover)*gloss;
    if(fleece||crest)spec*=1.896f;
    if(brow||lock)spec*=.977f;
    if(lock)spec*=1.37f;
    V amb=V(1,1.048f,1.219f)*(soft*r.ao*ambient*(.73f+.59f*t));
    V indirect=lerp(ambientRoot,ambientTip,t);
    float response=step(.026f,.408f,lum(indirect));
    if(reflected)amb*=.51f+.811f*response;
    V warm=V(1,.983f,.955f);
    V c=r.pigment*(amb+warm*((.52f+.48f*keratin)*key));
    c+=V(103,96,87)*spec+V(58,52,45)*rim*keratin;
    c+=V(4,3,3)*ambient+V(12,10,8)*(facing*trans*t);
    if(fleece)c+=V(76,57,41)*bounce*exposed*gloss*ambient;
    if(reflected){
      c+=indirect*V(24,20,15)*(.36f+.97f*gloss)*(.37f+.63f*ambient);
      c*=.831f+.204f*response+.036f*trans;
    }
    if(brow||lock||crest){
      float k=.317f+.913f*step(.06f,.61f,t);
      c*=k*(.289f+.897f*crossSection);
      c+=V(58,48,39)*sunlight*step(.399f,.83f,t)*crossSection;
      c+=V(153,135,105)*reflection*step(.09f,.469f,t);
    }
    if(fleece){c*=.531f+.636f*crossSection;c+=V(76,66,53)*reflection*ambient;}
    if(crest){
       float tuft=step(.579f,1.441f,r.shininess)*(.129f+.871f*step(.209f,.91f,crossSection));
       c*=.339f+.522f*lightSide+.221f*tuft;
       c+=V(158,148,127)*tuft*(.241f+.976f*reflection)*sunlight;
    }
    if(brow&&!cord)c*=.795f+.161f*step(.365f,.962f,crossSection);
    if(cord){
       // The visible part of a lock can be sunlit even when its root
       // lies in shadow. Use a rotating section and a second glint from
       // the scales of the fibres facing away from the camera.
       float twist=sin(t*tau*1.37f+tau*r.cast);
       float raised=step(-.524f,.791f,r.wrap+.407f*twist+.513f*tangent.x);
       float shingle=step(.22f,.83f,twist+.341f*cosf(13.472f*t+tau*r.cast)+.33f*r.wrap);
       float wrapLight=trans*(.326f+.674f*visibility)*(.41f+.71f*raised+.356f*shingle);
       float lustre=.274f+.744f*step(.217f,1.331f,r.shininess);
       V fibre=r.pigment*(.181f+.719f*wrapLight)*(.591f+.687f*raised);
       fibre+=V(138,101,74)*wrapLight*(.589f*gloss+.251f*shingle)*lustre;
       fibre+=V(101,89,71)*reflection*lustre;
       c=lerp(c,fibre,.792f);
       c*=.661f+.436f*step(.04f,.473f,t);
       c*=1-.173f*lateral+.081f*(1-lateral);
       float rake=step(-.331f,.823f,tangent.x-.092f*tangent.y);
       float tip=step(.151f,.689f,t)*(.227f+.82f*shingle);
       float strands=step(.291f,1.529f,r.shininess)*(.224f+.797f*rake);
       c+=V(137,103,76)*tip*strands*(.436f+.561f*trans);
       c+=V(76,68,54)*tip*raised*(1-lateral)*(.237f+.584f*ambient);
       c=c*V(1,.972f,.943f);
    }
    if(r.zone==Shin||r.zone==Fetlock){
       float tip=step(1.219f,.16f,loc.y)*step(-.11f,.719f,r.n.x);
       float glint=step(.541f,.998f,r.shininess)*(.357f+.643f*gloss);
       c+=V(63,48,37)*tip*glint*ambient*(.41f+.773f*t);
       V local=rotXZ((loc-p.shoulder)/p.size,-p.turn);
       float outer=step(.612f,1.097f,local.x);
       float cover=step(.457f,-.383f,local.x);
       float selfShadow=step(.19f,.691f,r.n.x);
       float atHeel=step(.089f,.511f,loc.y);
       float turn=step(.159f,.541f,dot(tangent,normalized(V(-.52f,-.863f,-.057f))));
       c*=1-.681f*cover*selfShadow*(.57f+.43f*atHeel);
       float streak=glint*step(.37f,.991f,crossSection)*step(.174f,.931f,turn);
       float falloff=step(.19f,.743f,local.x);
       c*=.777f+.211f*outer+.098f*crossSection;
       c*=1-.861f*falloff*(1-.83f*outer);
       c+=V(192,179,152)*streak*falloff*(.546f+.454f*trans)*step(.169f,.734f,t);
       c+=V(81,69,52)*step(.086f,.473f,loc.y)*outer*step(.291f,1.199f,r.shininess)*crossSection*gloss;
       if(level==0)c=c*V(1.029f,.891f,.826f);
       if(level==0)c*=1-.229f*step(.39f,.741f,local.x)*step(.84f,.279f,loc.y);
    }
    if(r.zone==Cuff){
       float t0=step(.114f,.559f,t);
       float leak=sat(.37f+.477f*trans+.197f*ambient);
       float bright=step(.598f,1.79f,r.shininess);
       float angle=step(-.212f,.971f,tangent.x-.39f*tangent.y);
       float glint=step(.49f,1.079f,crossSection)*(.21f+.79f*angle);
       float wrap=.119f+glint*(.241f+.583f*bright);
       c*=.311f+.326f*wrap;
       c+=r.pigment*((.171f+.971f*wrap)*t0*leak);
       c+=V(194,173,149)*glint*bright*t0*leak*(.43f+.81f*gloss);
       c*=.431f+.692f*step(.21f,.616f,loc.y);
    }
    if(level==1&&fleece){
      V lat=rotXZ((loc-p.shoulder)/p.size,-p.turn);
      float drift=step(-.131f,.619f,lat.x+.092f*r.n.x)*step(.91f,2.277f,loc.y);
      c+=V(104,95,84)*drift*(.747f+.291f*crossSection)*(.881f+.197f*response);
      c=lerp(c,V(lum(c)+7,lum(c)+2,lum(c)-5),.214f*lightSide);
    }
    if(level==1&&(brow||lock))c=c*V(1.096f,.994f,.897f);
    if(level==2&&fleece){
       float front=step(.217f,.61f,r.n.x)*step(.223f,1.52f,loc.y);
       c+=V(38,31,24)*front*step(.17f,.847f,crossSection);
    }
    auto knee=[](float x){return x<161?x:161+137*(1-expf(-(x-161)/123));};
    V color=V(knee(c.x),knee(c.y),knee(c.z));
    float width=scale*(1-.902f*t*t)/q.z;
    if(j)stage.fiber(pp,q,pc,color,old,width);
    old=width;pp=q;pc=color;
 }
}
inline void Beast::draw(bool fur){
 m.juvenile=level==1;body();face();
 if(!fur){m.draw();return;}
 Timer timer;
 vector<Strand> shafts;
 shafts.reserve(level==0?399000:level==1?257000:121000);
 FiberShadow volume(m.origin,m.lx,m.ly,herdKey,level);
 for(auto& plan:pelage){undercoat(plan,volume,shafts);grow(plan,volume,shafts);fetlocks(plan,volume,shafts);}
 if(!getenv("MASK")||!(atoi(getenv("MASK"))&2048))locks(volume,shafts);
 volume.integrate();
 double t1=timer.elapsed();
 m.fuzz=&volume;
 if(!std::getenv("NO_BOUNCE")){
   m.indirect.reset(m.origin,p.size,level,p.f);
   for(const auto &r:shafts){
     float crossSection=r.zone==Fetlock?.263f:r.zone==Brow?.098f:.311f;
     float mul=(level==0?1.f:level==1?1.84f:3.11f)*crossSection;
     for(int j=2;j<Strand::K;j+=2){
       float t=(j-1)*.125f;
       float vis=expf(-.64f*volume.depth(r.xyz[j-1]+herdKey*.037f));
       m.indirect.fiber(r.xyz[j-2],r.xyz[j],r.width*mul*(1-.866f*t*t),r.pigment,vis);
     }
   }
 }
 m.draw();
 double t2=timer.elapsed();
 struct Layer {float z;uint32_t id;};
 vector<Layer> order(shafts.size());
 for(unsigned i=0;i<shafts.size();i++)order[i]={shafts[i].xyz[4].z,i};
 std::sort(order.begin(),order.end(),[](Layer a,Layer b){return a.z>b.z;});
 Occlusion visibility(stage);
 bool all=std::getenv("ALL_STRANDS");
 size_t kept=0;
 for(auto layer:order){
    uint32_t k=layer.id;
    const auto& strand=shafts[k];
    if((k%5)==0 && (strand.zone==Shin||strand.zone==Back||strand.zone==Scapula||strand.zone==Crest)){
      float weight=clip(2.48f*focal*strand.width/strand.xyz[0].z,.104f,2.f);
      V a=stage.onGround(strand.xyz[0]);
      for(int j=2;j<Strand::K;j+=2){
        V b=stage.onGround(strand.xyz[j]);
        stage.softShadow(a,b,weight*(1-.68f*sq(j/8.f)));a=b;
      }
    }
    if(all||visibility.seen(strand)){scatter(strand,volume);kept++;}
   }
 if(getenv("COST"))fprintf(stderr,"Exposed %zu/%zu\n",kept,shafts.size());
 m.fuzz=nullptr;
 if(getenv("COST"))fprintf(stderr,"Wool %zu/%zu prep %.4f, body %.4f, fiber %.4f seconds\n",shafts.size(),shafts.capacity(),t1,t2-t1,timer.elapsed()-t2);
}

// Longer sun-bleached locks on the brow and the crown gather in cords. A
// curled guide with a tapering elliptical section carries the individual
// fibres through the same shadow volume as the dense underwool.
inline void Beast::locks(FiberShadow &sm,vector<Strand> &hair){
 struct Guide {V root,hump,tip;float radius,shade;};
 const Guide left[]={
   {{-.409f,.662f,-.49f},{-.319f,.509f,-.689f},{-.186f,.654f,-.758f},.035f,.81f},
   {{-.379f,.653f,-.56f},{-.268f,.549f,-.774f},{-.148f,.682f,-.792f},.029f,1.21f},
   {{-.408f,.728f,-.54f},{-.338f,.638f,-.798f},{-.173f,.699f,-.797f},.032f,.93f},
   {{-.347f,.651f,-.68f},{-.234f,.671f,-.842f},{-.092f,.721f,-.818f},.029f,1.14f},
   {{-.336f,.679f,-.654f},{-.193f,.798f,-.86f},{-.119f,.711f,-.827f},.022f,.81f},
   {{-.297f,.737f,-.611f},{-.214f,.842f,-.811f},{-.129f,.703f,-.851f},.026f,.72f},
   {{-.392f,.687f,-.588f},{-.261f,.796f,-.802f},{-.219f,.779f,-.732f},.017f,.57f},
   {{-.302f,.597f,-.637f},{-.249f,.612f,-.768f},{-.121f,.703f,-.817f},.024f,1.01f}
 };
 const Guide right[]={
   {{.081f,.589f,-.467f},{.247f,.535f,-.669f},{.393f,.767f,-.608f},.042f,.89f},
   {{.109f,.682f,-.689f},{.265f,.622f,-.796f},{.423f,.893f,-.708f},.039f,.61f},
   {{.134f,.641f,-.592f},{.247f,.583f,-.753f},{.381f,.774f,-.803f},.032f,1.36f},
   {{.014f,.663f,-.68f},{.224f,.602f,-.861f},{.333f,.786f,-.823f},.045f,1.19f},
   {{.174f,.751f,-.682f},{.347f,.735f,-.75f},{.347f,.973f,-.69f},.048f,.91f},
   {{.252f,.653f,-.608f},{.277f,.843f,-.844f},{.352f,1.01f,-.708f},.029f,.48f},
   {{.156f,.688f,-.658f},{.313f,.829f,-.799f},{.259f,1.044f,-.738f},.049f,.37f},
   {{.179f,.729f,-.739f},{.178f,.819f,-.813f},{.264f,.977f,-.775f},.027f,1.29f},
   {{.141f,.741f,-.709f},{.328f,.801f,-.802f},{.201f,1.078f,-.872f},.031f,.67f},
   {{.028f,.702f,-.644f},{.116f,.759f,-.94f},{.185f,.962f,-.912f},.045f,.96f},
   {{.014f,.637f,-.665f},{.104f,.695f,-.898f},{.183f,.834f,-.857f},.028f,1.18f},
   {{.064f,.677f,-.746f},{.125f,.807f,-.931f},{.127f,1.144f,-.955f},.035f,1.03f},
   {{.017f,.872f,-.663f},{.059f,.931f,-.879f},{.179f,1.198f,-.902f},.032f,.91f},
   {{.009f,.911f,-.728f},{.065f,1.072f,-.986f},{.106f,1.208f,-.879f},.031f,1.21f},
   {{-.091f,.777f,-.71f},{.059f,.851f,-.984f},{.038f,1.167f,-.901f},.041f,.37f},
   {{-.044f,.811f,-.712f},{-.051f,.897f,-.939f},{-.032f,1.146f,-.898f},.024f,.22f},
   {{-.078f,.774f,-.675f},{-.102f,.934f,-.921f},{-.089f,1.182f,-.868f},.041f,.27f},
   {{-.132f,.864f,-.633f},{-.173f,.911f,-.859f},{-.242f,1.198f,-.812f},.039f,.31f},
   {{-.139f,.718f,-.668f},{-.186f,.844f,-.828f},{-.273f,1.023f,-.715f},.027f,.45f},
   {{-.119f,.769f,-.67f},{-.223f,.817f,-.82f},{-.298f,.883f,-.734f},.022f,.46f}
 };
 Rng rng(31741+p.animal*2493);
 auto add=[&](Guide guide,bool leftLock,bool crownLock,bool frontal=false,bool guardLock=false){
   const auto &a=guide.root,&b=guide.hump,&c=guide.tip;
   float width=guide.radius;
   float phase=rng.get()*tau;
   float twirl=rng.signed1()*.76f;
   float sway=.012f*sinf(2.71f*p.t+2.8f*guide.root.x)+.007f*sinf(p.t*5.911f+phase);
   float period=rng.between(4.41f,7.72f);
   V tang=c-a;
   V right=normalized(V(tang.y,-tang.x,0));
   V front={0,0,-1};
   float length=norm(c-a);
   int count=level==0?(crownLock?28:frontal?73:106):level==1?(crownLock?19:68):(crownLock?12:35);
   if(guardLock)count=level?23:44;
   for(int h=0;h<count;h++){
     float bend=sqrtf(rng.get()),angle=rng.get()*tau;
     float x=bend*cosf(angle),z=bend*sinf(angle);
     float wave=phase+rng.signed1()*.844f+x*.93f;
     float tip=frontal?rng.between(.771f,1.093f):rng.between(.706f,1.107f);
     if(h<3)tip*=1.16f;
     float radius=p.size*rng.between(.00181f,.00572f);
     float mix=guide.shade*rng.between(.361f,1.22f)*(leftLock?.751f:1.f);
     float twist=rng.signed1()*.31f;
     Strand strand;
     V n=right*x+front*z;
     V smooth=normalized(V(.127f,-.39f,-.72f)+n*.69f);
     strand.n=p.headN({smooth.x,-smooth.y,smooth.z});
     strand.width=radius;
     strand.ao=guardLock?.654f+.329f*sat(.38f+.619f*z):.937f;
     strand.pigment=(leftLock?V(197,156,117):V(161,111,72))*mix;
     if(frontal)strand.pigment=V(144,86,41)*mix;
     if(guardLock)strand.pigment=(leftLock?V(177,151,117):V(185,132,87))*(1.117f*mix+.274f*guide.shade);
     if(level==1&&leftLock)strand.pigment=strand.pigment*V(.7f,.614f,.571f);
     strand.melanin=.88f;strand.shininess=(1.077f+.524f*x)*(frontal?.473f+.736f*guide.shade:1.f);
     strand.wrap=x;strand.cast=phase/tau;
     if(guardLock){ strand.shininess*=.55f+.521f*guide.shade;strand.width*=1.091f; }
     strand.zone=guardLock?Tress:crownLock?Crest:Brow;
     V prev;
     for(int j=0;j<Strand::K;j++){
       float v=float(j)/(Strand::K-1),t=v*tip;
       V ctr=lerp(lerp(a,b,t),lerp(b,c,t),t);
       float radius=width*(.991f-.897f*sq(v)+.096f*sinf(v*pi));
       float spin=twirl*t+twist*v+sin(5.3f*t+wave)*.33f;
       float ax=x*cosf(spin)-z*sinf(spin),az=x*sinf(spin)+z*cosf(spin);
       float curl=.073f*length*sinf(wave+period*t)*sin(pi*v)+.039f*length*sinf(angle+12.47f*t);
       if(guardLock){
          float wisp=sin(phase+.421f*x+period*t);
          float feather=.33f+.62f*step(.667f,.973f,bend);
          curl=curl*feather+.048f*length*wisp;
       }
       ctr+=right*(ax*radius+curl)+front*(az*radius+curl*.84f);
       ctr.x+=sway*t*t*(crownLock?.39f:1.f);
       if(frontal){
         ctr.x+=.009f*sinf(9.9f*t+phase+1.94f*p.t)*sinf(pi*v);
         ctr.z-=.019f*sq(v)*sinf(6.14f*t+phase);
       }
       ctr.y+=.009f*t*t*cosf(4.39f*p.t+phase)+.009f*sin(pi*v)*sin(11.37f*v+angle);
       if(leftLock){ctr.y+=.078f+.015f*sin(v*tau+wave)*v;ctr.x-=.008f+(.037f-.061f*v);}
       if(guardLock){
          ctr.x+=.0093f*sinf(phase+9.171f*v+.881f*p.t)*sin(pi*v);
          ctr.y+=.0118f*sinf(phase+8.724f*v+1.157f*p.t)*sin(pi*v);
          ctr.z-=.012f*sinf(phase+14.61f*v+.743f*p.t)*v;
          if(!leftLock){
             float out=step(.069f,.391f,ctr.x);
             float fold=step(.787f,.958f,ctr.y);
             ctr.x-=out*(.042f+.129f*fold);
             ctr.y+=.068f*out*step(1.073f,.617f,ctr.y);
          }
          ctr.z-=(leftLock?.141f:.178f)*sinf(2.585f*v)*(.863f+.261f*twirl);
          ctr.y+=.016f+.016f*twirl+.016f*sinf(phase+8.718f*v);
          ctr.x-=.039f*step(.18f,.871f,v)*twirl;
       }
       V drag=response.weighted(CoatResponse::BrowLine,.64f+.43f*t);
       strand.xyz[j]=p.head(ctr)+drag*(sq(t)*(crownLock?.337f:frontal?1.038f:.647f));
       V q=sm.project(strand.xyz[j]);
       if(j)sm.add(prev,q,strand.width*(1-.77f*v*v)*(guardLock?.152f:.056f));
       prev=q;
     }
     hair.push_back(strand);
   }
 };
 for(auto guide:left)add(guide,true,false);
 for(auto guide:right)add(guide,false,false);
 if(level==1){
   // A thick russet brow and weathered downward forelock distinguish the
   // second adult from the dominant woollier animal in front of it.
   for(int i=0;i<42;i++){
     float x=rng.between(-.371f,.327f);
     float side=x<0?-1.f:1.f;
     float across=step(.387f,.046f,abs(x));
     float len=rng.between(.221f,.398f)+.211f*across;
     V root={x,.561f+rng.between(-.012f,.181f),-.509f-.166f*across};
     V tip=root+V(rng.between(-.122f,.071f)+.037f*side,len,-.313f-.096f*across);
     V hump=lerp(root,tip,.423f)+V(-.054f,-.083f,-.209f);
     add({root,hump,tip,rng.between(.022f,.061f),rng.between(.177f,.821f)},false,false);
   }
 }

 if(level==0){
   // A broken part at the brow turns into overlapping cords. The lower
   // ends stand clear of the bridge, so each casts a small moving shadow.
   for(int i=0;i<34;i++){
     float mix=rng.get();
     float x=lerp(-.244f,.314f,mix);
     float center=step(.266f,.034f,abs(x-.024f));
     float arc=step(.264f,.018f,abs(x));
     float hook=rng.between(-.083f,.047f);
     float height=.58f+rng.between(-.036f,.164f);
     V root={x,height,-.637f-.076f*center};
     V tip={x+.063f+hook,.921f+.201f*center+rng.between(-.094f,.127f),-.721f-.379f*arc};
     V hump=lerp(root,tip,.48f)+V(rng.between(-.121f,.026f),-.074f,-.198f);
     float sheen=(.067f+.934f*step(-.067f,.091f,x))*rng.between(.104f,1.341f);
     if(i%7==0&&x>-.063f)sheen*=1.571f;
     add({root,hump,tip,rng.between(.013f,.034f),sheen},false,false,true);
   }
   for(int i=0;i<17;i++){
     float x=rng.between(-.41f,-.309f),dy=rng.between(-.084f,.059f);
     V root{x,.671f+dy,-.55f},tip{x+.223f,.704f+dy,-.792f};
     V hump=lerp(root,tip,.46f)+V(.046f,-.149f,-.129f);
     add({root,hump,tip,rng.between(.012f,.026f),rng.between(.317f,1.341f)},true,false);
   }
 }
 // The longest sun-bleached locks sit clear of the dense felt beneath.
 // Their kink and shared motion read as cords at the scale of the shot.
 if(level<=1){
   for(int j=0;j<36;j++){
     float a=(j+rng.signed1()*.357f)/35.f;
     float x=lerp(-.197f,.349f,a);
     float tail=step(.362f,.06f,x);
     float angle=rng.between(-.031f,.117f);
     V root={x,.643f+rng.between(-.053f,.111f),-.623f-.079f*tail};
     V tip={x+angle,.868f+.23f*tail+rng.between(-.043f,.095f),-.731f-.296f*tail};
     V hump=lerp(root,tip,.419f)+V(-.014f+.083f*a,-.108f,-.241f);
     float shade=(j%4==1?.086f:j%4==0?.341f:j%3?.928f:1.588f)*rng.between(.694f,1.211f);
     if(x<.062f)shade*=.123f+.881f*step(-.074f,.062f,x);
     add({root,hump,tip,rng.between(.014f,.031f),shade},false,false,true,true);
   }
   // An arc of compressed wool follows each brow. Crowded outer
   // follicles spill out past the eye. The central cords curl back
   // towards the trunk and break up the soft underwool beneath.
   for(int j=0;j<(level?16:24);j++){
     float x=rng.between(-.112f,.128f);
     float a=rng.between(.649f,2.287f);
     float r=rng.between(.186f,.361f);
     float shade=rng.between(.139f,1.443f);
     float out=sin(a)*r;
     V root={x,.664f-.036f*cosf(a),-.543f-.097f*sinf(a)};
     V hump={x+out*.593f,.506f+.044f*sinf(1.738f*j),-.908f+.047f*cosf(a)};
     V tip={x+out,.737f+.136f*sinf(a)+.091f*cosf(a),-.991f+.516f*abs(out)};
     if(j%5<2){tip.x-=.131f;hump.x-=.057f;tip.y+=.157f;tip.z-=.087f;}
     if(j%6==1)shade*=.293f;
     add({root,hump,tip,rng.between(.011f,.034f),shade},false,false,true,true);
   }
   for(int j=0;j<23;j++){
     float x=rng.between(-.413f,-.297f),dy=rng.between(-.056f,.091f);
     V root{x,.673f+dy,-.496f},tip{x+.251f,.679f+dy,-.774f};
     V hump=lerp(root,tip,.46f)+V(.032f,rng.between(-.152f,.127f),-.216f);
     add({root,hump,tip,rng.between(.013f,.029f),rng.between(.297f,1.493f)},true,false,false,true);
   }
 }
 if(!level){
   // The raised hair is worn unevenly where the wind has separated it
   // into thumb-sized cords. Long central strands lie over much shorter,
   // curling strands near the temporal ridge.
   const Guide fore[]={
     {{-.13f,.64f,-.57f},{-.08f,.62f,-.91f},{-.17f,1.04f,-.82f},.026f,.19f},
     {{-.16f,.62f,-.52f},{-.19f,.58f,-.89f},{-.28f,.94f,-.73f},.024f,.27f},
     {{-.08f,.64f,-.63f},{-.05f,.72f,-1.05f},{.01f,1.16f,-1.02f},.032f,.137f},
     {{-.03f,.61f,-.67f},{.012f,.77f,-1.067f},{.063f,1.157f,-.994f},.025f,.344f},
     {{.013f,.616f,-.63f},{.068f,.696f,-1.106f},{.108f,1.141f,-1.016f},.027f,1.23f},
     {{.041f,.622f,-.641f},{.124f,.74f,-1.073f},{.177f,1.19f,-1.074f},.027f,1.83f},
     {{.063f,.637f,-.606f},{.139f,.707f,-1.051f},{.201f,1.156f,-1.02f},.018f,.308f},
     {{.107f,.667f,-.601f},{.118f,.648f,-1.124f},{.236f,1.112f,-1.009f},.031f,1.376f},
     {{.154f,.676f,-.59f},{.177f,.76f,-1.051f},{.203f,1.075f,-1.031f},.019f,.172f},
     {{.143f,.69f,-.611f},{.221f,.726f,-1.14f},{.286f,1.173f,-1.067f},.026f,.783f},
     {{.186f,.701f,-.572f},{.251f,.692f,-1.063f},{.327f,1.009f,-.899f},.026f,.463f},
     {{.232f,.637f,-.548f},{.302f,.697f,-.998f},{.321f,.977f,-.876f},.022f,1.243f},
     {{.262f,.661f,-.576f},{.359f,.733f,-.943f},{.371f,.998f,-.779f},.024f,.578f},
     {{.197f,.61f,-.568f},{.347f,.626f,-.945f},{.364f,.836f,-.769f},.03f,.792f},
     {{.137f,.691f,-.596f},{.263f,.547f,-.992f},{.414f,.863f,-.759f},.024f,1.526f},
     {{.118f,.634f,-.558f},{.237f,.541f,-.945f},{.379f,.793f,-.818f},.021f,.875f},
     {{.073f,.636f,-.599f},{.228f,.523f,-.952f},{.311f,.767f,-.777f},.018f,1.19f},
     {{.046f,.646f,-.639f},{.181f,.536f,-1.003f},{.238f,.731f,-.923f},.027f,1.487f},
     {{.057f,.663f,-.651f},{.097f,.555f,-.978f},{.163f,.776f,-.942f},.02f,.638f}
   };
   for(auto g:fore)add(g,false,false,true,true);
   // The short, compact left brow has two opposed comb directions.
   // A line of tipped tufts rides over the whorl, revealing the dark
   // ellipse of the socket as the skull turns.
   for(int j=0;j<41;j++){
     float t=(j+rng.get())/41.f;
     float a=t*4.616f-1.339f;
     float x=-.266f+.119f*sinf(a);
     float y=.671f-.079f*cosf(a)+rng.signed1()*.037f;
     float loft=.078f+.097f*rng.get();
     V root={x,y,-.634f};
     V tip={x+.132f+.022f*sinf(a),y+.078f+.062f*cosf(a),-.876f+.098f*sinf(a)};
     V hump=lerp(root,tip,.52f)+V(-.062f*cosf(a),-.059f+.105f*sinf(a),-loft);
     if(j%5==2){tip.x-=.052f;tip.y+=.061f;tip.z-=.018f;}
     float tone=rng.between(.461f,1.211f)*(1+.136f*cosf(a));
     if(j%6==4)tone*=.41f;
     add({root,hump,tip,rng.between(.016f,.041f),tone},true,false,false,true);
   }
   for(int j=0;j<33;j++){
     float a=(j+rng.get())/33.f;
     float x=.034f+.235f*a;
     V base={x,.679f+rng.signed1()*.091f,-.673f};
     V end={x+.214f-.041f*a,.932f+rng.get()*.217f,-1.139f+.234f*a};
     V middle=lerp(base,end,.39f)+V(-.077f+.057f*rng.signed1(),-.119f,-.251f);
     float shine=(j%5==1?1.81f:j%3==2?1.131f:.431f)*rng.between(.591f,1.209f);
     add({base,middle,end,rng.between(.011f,.023f),shine},false,false,true,true);
   }
 }
 for(int i=0;i<126;i++){
   float a=rng.between(-1.177f,1.396f);
   float h=rng.between(.076f,.54f);
   float r=.385f*step(-.091f,.297f,h);
   V origin={sinf(a)*r,h,-cosf(a)*(r+.014f)};
   V tip=origin+V(rng.between(-.042f,.061f),rng.between(.089f,.176f),-.099f*cosf(a));
   V hump=lerp(origin,tip,.51f)+V(.022f*sinf(a),-.04f,-.086f*cosf(a));
   add({origin,hump,tip,rng.between(.008f,.021f),rng.between(.31f,.897f)},false,true);
 }
}

// Diagonal cords begin high on the shank and end on the moving wrist.
// The wrist rotates away from the leg during the stride. Keeping a
// sliding contact along the coat lets the tips spill over the knuckle,
// then sweep sideways as the ankle folds and the sole leaves the ground.
inline void Beast::fetlocks(const HairPlan &plan,FiberShadow &sm,vector<Strand>& hair){
  if(level==2||plan.zone!=Shin||plan.leg>=2)return;
  if(getenv("MASK")&&(atoi(getenv("MASK"))&(1<<Cuff)))return;
  const Foot &ft=p.feet[plan.leg];
  float side=plan.side,face=ft.facing(side,p.turn);
  auto local=[&](V world){
    return rotYZ(rotXY(rotXZ((world-ft.centre)/p.size,-face),-ft.bank),-ft.pitch);
  };
  int groups=level?37:87;
  for(int i=0;i<groups;i++){
    Rng r(mixbits(plan.seed+48353u+i*12287u));
    float u0=.49f+side*r.between(-.097f,.177f);
    float v0=r.between(.601f,.969f);
    float cross=r.between(.023f,.079f);
    float down=r.between(.151f,.247f);
    float height=r.between(.015f,.067f);
    float phase=r.get()*tau,turn=r.between(4.67f,9.17f);
    float tint=r.between(.126f,.972f);
    if(i%5==2)tint*=1.47f;
    if(i%7==3)tint*=.351f;
    float angle=r.between(-.022f,.041f);
    float over=step(.693f,.862f,v0);
    float fold=step(-.041f,-.673f,ft.pitch);
    float weight=.794f+.32f*sinf(p.t*3.42f+phase);
    float shine=r.between(.527f,1.117f)*tint*(side>0?1.57f:.883f);
    float stepL=r.between(-.113f,.163f);
    V lag=response.impulse(Shin,plan.leg,v0,side,1.16f+down);
    for(int h=0;h<(level?17:34);h++){
      bool guard=h<3;
      float phi=tau*r.get();
      float radial=sqrtf(r.get());
      float a=radial*cosf(phi),b=radial*sinf(phi);
      float span=r.between(.821f,1.091f)*(guard?1.31f:1.f);
      float wave=phase+.377f*a+.194f*b;
      float strays=r.between(.0029f,.0127f)*(guard?1.76f:1.f);
      float u=u0+.018f*a,v=v0+.021f*b;
      auto follicle=m.root(plan.patch,u,v);
      Strand fiber;
      fiber.n=follicle.n;
      fiber.zone=Cuff;fiber.ao=follicle.ao;
      fiber.pigment=V(177,134,97)*r.between(.741f,1.17f)*tint*(side>0?1.f:.773f);
      fiber.width=p.size*r.between(.0021f,.0051f)*(guard?.492f:1.f);
      fiber.shininess=shine*r.between(.661f,1.367f)*(guard?1.491f:1.f);
      fiber.wrap=a+angle;fiber.cast=phase/tau;fiber.melanin=.741f;
      V prev;
      for(int j=0;j<Strand::K;j++){
         float f=j/float(Strand::K-1),t=f*span;
         float curl=sinf(wave+t*turn);
         float angular=side*t*(cross+.018f*curl+.009f*weight*t-.087f*fold)*step(1.29f,.901f,v+t*down);
         float h=v+t*down*(1-.061f*curl);
         auto guide=m.root(plan.patch,frac(u+angular),min(1.f,h));
         float lift=t*(height+.021f*curl+.013f*b)+.017f*sin(pi*f);
         V pos=guide.p+guide.n*(lift*p.size);
         pos.x+=p.size*t*((.047f-.086f*fold)*side*t*over+angle*curl+strays*sinf(12.81f*t+phi));
         pos.z-=p.size*t*(.061f+.082f*t*over+.072f*fold);
         V ankle=local(pos);
         float endStep=step(.902f,.993f,h);
         ankle.y-=1.173f*max(0.f,h-1.f);
         float clear=.103f+.163f*step(-.17f,-.556f,ankle.z)+stepL*.521f-.034f*f;
         float delta=ankle.y-clear;
         float press=.5f*(safeSqrt(delta*delta+.000673f)-delta);
         ankle.y+=press;
         ankle.x+=side*press*(-.311f+.261f*ft.scuff-.779f*fold);
         ankle.z-=.033f*t*endStep;
         V plane=ft.orient(ankle*p.size,face);
         pos=lerp(pos,plane,endStep);
         pos+=lag*(t*t*(guard?1.067f:.711f));
         pos.x+=side*.049f*t*t*(ft.scuff+.743f*ft.swing)*curl;
         pos.x-=side*t*t*endStep*(.041f+.041f*ft.swing);
         pos.y+=t*strays*sinf(phi+turn*t)*p.size;
         pos.y=max(.003f,pos.y);
         fiber.xyz[j]=pos;
         V q=sm.project(pos);
         if(j)sm.add(prev,q,fiber.width*(1-.837f*sq(f))*.167f);
         prev=q;
      }
      hair.push_back(fiber);
    }
  }
}
