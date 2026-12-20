#pragma once
#include "camera.h"
#include "hide.h"
#include "ivory.h"
#include "kinetics.h"

struct Foot {
 V centre;
 float pitch,lift,impact;
 float bank=0,load=0,swing=0,scuff=0,phase=0;
 // Local hoof frame, y=0 is the uncompressed underside of the pad.
 float facing(float side,float turn)const{
   return turn*.185f-side*.087f+(side>0?.206f:.068f)*swing+side*.071f*scuff;
 }
 V orient(V d,float facing)const {
   float spread=1+(.065f*load+.037f*impact)*step(.42f,.015f,d.y);
   d.x*=spread;
   d.z*=1+.32f*(spread-1);
   d.y*=1-.096f*load-.060f*impact;
   V swivel=rotXY(rotYZ(d,pitch),bank);
   return centre+rotXZ(swivel,facing);
 }
};
struct Pose {
 const Camera& cam;
 int animal;
 float f,t,bob,scale,yaw,roll,turn,nod,size;
 V crown,shoulder,proboscis,hip;
 Foot feet[4];
 Support stress;
 float spine,breathing;
 // The crown, step and proboscis curves were blocked against the reference.
 // Project the control points back onto a common ground plane. Feet stay in
 // fixed positions in that space from contact to release.
 struct Print {float land,depart,x,y;};
 static float youngScale(float frame){
   return curve(frame/30,{41,43,45,48,50,53,55,57,58,60,61});
 }
 Foot plant(bool right,bool hind,float q,const Print& a,const Print& b)const {
  auto anchor=[&](Print stamp){
   Camera c(stamp.land);
   float z=focal*eye/(stamp.y-c.horizon)+.19f*size;
   if(animal==2){
      // The upslope under the youngest animal changes apparent contact
      // height by only a few pixels, but a planar inversion can pull its
      // feet several metres past the shoulder. Anchor in the body frame
      // at planting and retain the same world position through support.
      float ground=focal*size/youngScale(stamp.land)-.936f*size;
      z=lerp(z,ground,.907f);
   }
   if(animal==1&&hind){
      // The hind pair tracks around the outside of the bend. Neither
      // hoof shares the projection of a forelimb for the whole approach.
      float time=stamp.land-29;
      Camera rear(time);
      float x=right?path(time,{{-34,1405},{87,1377},{207,1341},{321,1318},{428,1301}}):
                    path(time,{{-96,1367},{30,1337},{142,1298},{271,1252},{396,1218}});
      z+=size*3.74f;
      return V((x-960-rear.shift)*z/focal,0,z);
   }
   V position((stamp.x-960-c.shift)*z/focal,0,z);
   if(hind&&animal==0){
     float angle=path(stamp.land-29,{{0,-.09f},{60,-.034f},{135,.11f},{190,.055f},{250,.16f},{299,.145f}});
     position.z+=4.31f+step(19.f,12.f,position.z)*.84f;
     position.x+=-.048f-.875f*angle-.027f*(right?1.f:-1.f);
   }
   return position;
  };
  float phase=sat((q-a.depart)/(b.land-a.depart)),swing=sin(pi*phase);
  float stride=path(phase,{{0,0},{.14f,.038f},{.32f,.19f},{.52f,.473f},{.713f,.791f},{.88f,.973f},{1,1}});
  float side=right?1.f:-1.f;
  float since=q-a.land;
  // The toes leave on a steep angle. The wrist opens before the knee
  // reaches its apex. The heel then bites into the pack before the broad
  // pad is loaded, so the underside remains visible during rollover.
  float rollover=step(21.f,0.f,since);
  float pitch=path(phase,{{0,-.143f},{.112f,-.531f},{.249f,-.931f},{.323f,-.868f},
              {.407f,-.586f},{.535f,-.274f},{.649f,-.073f},{.721f,.043f},
              {.82f,.201f},{.905f,.241f},{.968f,.209f},{1,.164f}});
  pitch+=.307f*rollover;
  float strength=animal==0?1.f:.871f;
  float clearance=path(phase,{{0,0},{.122f,.006f},{.217f,.021f},{.334f,.079f},
        {.414f,.133f},{.526f,.19f},{.644f,.237f},{.718f,.234f},
        {.797f,.196f},{.864f,.165f},{.937f,.143f},{1,.126f}});
  if(!right)clearance*=.869f;
  if(hind)clearance*=.78f;
  if(animal==0&&b.land<70)clearance*=.869f;
  if(animal==0&&b.land==178){
    clearance+=.048f*gauss((phase-.571f)/.223f)+.026f*gauss((phase-.381f)/.101f);
    pitch-=.111f*gauss((phase-.59f)/.145f);
  }
  if(animal==0&&b.land==298){
    clearance-=.081f*gauss((phase-.454f)/.19f)+.043f*gauss((phase-.691f)/.226f);
    pitch-=.227f*gauss((phase-.43f)/.154f)+.056f*gauss((phase-.641f)/.139f);
    clearance+=.042f*gauss((phase-.789f)/.086f);
  }
  float bank=side*(-.092f*step(18.f,0.f,since)-
          .218f*gauss((phase-.496f)/.177f)-.092f*step(.811f,.989f,phase));
  // The palm spreads to a level bearing angle under load. Transfer the
  // pressure to the front edge just before lift, keeping the anchor fixed.
  pitch+=.126f*step(3.f,15.f,since)*step(a.depart-1.f,a.depart-13.f,q);
  if(animal==0&&right&&!hind){
    // The wrist reaches across the sternum before rotating to expose the
    // sole. Bank the outer nail into the powder on the way through.
    float turn=step(.401f,.621f,phase)*step(.822f,.694f,phase);
    bank-=.157f*turn;
    pitch-=.048f*turn;
  }
  float load=step(0.f,10.f,since)*step(.281f,.0f,phase);
  float impact=gauss((since-3)/5.16f)+gauss((b.land-q+3)/5.16f);
  float scuff=gauss((phase-.286f)/.162f);
  V p=lerp(anchor(a),anchor(b),stride);
  p.x+=size*side*(.053f*swing+.034f*scuff);
  // The loaded center is stationary. The wrist describes a narrow
  // outside arc on lift and folds inward as it takes the weight again.
  float airborne=step(0.f,.135f,phase)*step(1.f,.917f,phase);
  if(animal==0&&right&&b.land==298)
    p.x+=airborne*(.063f*gauss((phase-.427f)/.179f)-.061f*gauss((phase-.761f)/.178f));
  if(animal==0&&right&&b.land==178)
    p.x+=airborne*(.023f*gauss((phase-.465f)/.126f)-.065f*gauss((phase-.673f)/.199f));
  pitch*=strength;
  bank*=strength;
  float set=.104f*rollover*(right?1.f:.869f)*(hind?.78f:1.f);
  clearance-=.022f*step(.917f,1.f,phase);
  float travel=(clearance+set)*strength;
  float c=cosf(pitch),s=sinf(pitch);
  float toe=travel-.516f*s-.028f*c;
  float heel=.313f*s-.071f*step(.701f,.912f,phase)-.071f*rollover;
  float high=.5f*(toe+heel+safeSqrt(sq(toe-heel)+.000451f));
  float depth=.054f*load+.022f*impact+.002f;
  p.y=size*(high-depth);
  float lift=max(0.f,travel-.119f*(step(.781f,.987f,phase)+rollover));
  if(hind){
    if(animal==2){p.z+=3.877f*size;p.x-=3.51f*size*sinf(turn);}
    p.y-=.019f;
  }
  return {p,pitch,lift,impact,bank,load,swing,scuff,phase};
 }
 Foot leadStep(bool right,bool hind){
  float q=f+(hind?29:0);
  const Print L[]={{-110,-32,812,847},{14,60,825,840},{113,188,814,843},{237,317,860,899},{362,421,1015,1050}};
  const Print R[]={{-43,21,898,837},{67,117,917,841},{178,240,972,873},{298,353,1094,965},{405,452,1264,1200}};
  const Print *ks=right?R:L;
  for(int k=0;k<5;k++)stress.strike((hind?2:0)+(right?1:0),right?1.f:-1.f,q,ks[k].land,ks[k].depart,hind?.293f:1.f);
  int k=0;while(k<3&&q>=ks[k+1].land)k++;
  return plant(right,hind,q,ks[k],ks[k+1]);
 }
 Foot trailingStep(bool right,bool hind){
  float q=f+(hind?29:0);
  const Print L[]={{-67,23,1306,786},{59,124,1262,783},{171,240,1192,781},{300,351,1161,790},{425,470,1116,833}};
  const Print R[]={{-5,73,1352,794},{116,180,1333,782},{236,292,1267,787},{350,405,1231,814},{457,505,1190,869}};
  const Print C[]={{-45,8,1079,744},{53,92,936,734},{141,182,827,739},{236,266,680,742},{320,372,617,749},{416,461,518,756}};
  const Print D[]={{-91,-20,1168,742},{1,43,1092,747},{94,135,929,734},{191,229,816,743},{283,329,725,745},{382,424,630,765}};
  auto ks=animal==1?(right?R:L):(right?D:C);
  for(int k=0;k<5;k++)stress.strike((hind?2:0)+(right?1:0),right?1.f:-1.f,q,ks[k].land,ks[k].depart,hind?.329f:.973f);
  int k=0;while(k<(animal==2?4:3)&&q>=ks[k+1].land)k++;
  return plant(right,hind,q,ks[k],ks[k+1]);
 }
 Pose(const Camera& c,int i):cam(c),animal(i),f(c.frame),t(c.seconds){
   float x,y,bx,tx,ty;
   if(i==0){
    x=curve(f/20,{853,858,863,873,882,887,895,901,912,928,951,972,973,984,1000,1029});
    y=curve(f/10,{405,404,401,394,366,334,312,306,303,299,297,295,290,276,249,226,222,225,226,221,194,153,128,122,126,120,92,48,22,22,32});
    // Fit the rigid skull to the visible tips, outer arcs and low points
    // of both tusks. Scale here is the projected size of a metre.
    scale=path(f,{{0,101.8f},{17,106.2f},{50,114.6f},{66,117.7f},{110,129.8f},
                   {140,138.6f},{170,151.4f},{195,162.5f},{215,171.5f},
                   {238,183.4f},{248,188.9f},{269,199.2f},{282,207.f},{299,218.5f}});
    bx=path(f,{{0,876},{65,877},{110,884},{145,870},{190,913},{220,931},{250,924},{275,938},{300,988}});
    tx=curve(f/10,{836,841,845,846,850,855,856,854,846,846,850,850,
           851,856,865,868,877,884,885,886,899,904,917,922,916,912,919,935,950,963,978});
    ty=curve(f/10,{813,820,814,814,797,777,778,792,805,818,829,833,
           829,818,797,793,811,841,860,861,852,838,849,881,900,901,894,883,891,924,957});
    yaw=path(f,{{0,.002f},{17,-.006f},{50,-.008f},{66,-.017f},{110,-.01f},
                 {140,.032f},{170,.052f},{195,.019f},{215,.038f},{238,.071f},{248,.093f},
                 {269,.135f},{282,.168f},{299,.172f}});
    roll=path(f,{{0,.066f},{17,.029f},{50,-.008f},{66,.025f},{110,.073f},
                  {140,.065f},{170,.084f},{195,.077f},{215,.112f},{238,.102f},
                  {248,.078f},{269,.06f},{282,.068f},{299,.064f}});
    turn=path(f,{{0,-.09f},{60,-.034f},{135,.11f},{190,.055f},{250,.16f},{299,.145f}});
    nod=path(f,{{0,-.004f},{17,.012f},{50,.024f},{66,.074f},{110,.066f},
                 {140,.024f},{170,.061f},{195,-.017f},{215,.057f},{238,.088f},
                 {248,.043f},{269,.007f},{282,.039f},{299,.065f}});
   }else if(i==1){
    x=curve(f/30,{1296,1295,1289,1271,1265,1266,1243,1224,1219,1214,1207});
    y=curve(f/30,{499,492,475,458,443,424,409,401,392,383,371});
    scale=curve(f/30,{69,70,72,74,77,80,83,86,90,94,98});
    bx=curve(f/30,{1333,1341,1338,1332,1318,1308,1301,1291,1287,1279,1274});
    tx=curve(f/30,{1304,1294,1291,1262,1262,1257,1239,1216,1213,1207,1202});
    ty=curve(f/30,{769,758,734,742,762,724,746,738,751,759,765});
    yaw=-.124f-.071f*sin(t*1.57f)+.047f*step(5.8f,9.3f,t);roll=-.038f+.057f*cos(t*1.82f);turn=-.324f+.068f*sin(t*.946f);
    nod=.092f+.061f*sin(t*1.496f-.43f);
   }else{
    x=curve(f/30,{1046,1007,954,907,851,810,774,746,717,691,666});
    y=curve(f/30,{603,590,573,555,539,533,520,504,499,490,486});
    scale=youngScale(f);
    bx=x+45-17*step(52.f,0.f,f);
    tx=x-32+12*cos(t)-18*step(213.f,278.f,f)+15*step(274.f,298.f,f);
    ty=733+7.3f*sin(t*2.34f)-13*step(231.f,284.f,f);
    yaw=-.417f+.059f*sin(2.03f*t);roll=.033f+.038f*cos(t*1.7f);turn=-.511f;nod=.042f+.061f*sin(t*1.826f);
   }
   size=i==0?1.f:i==1?.856f:.814f;
   crown=c.unproject(x,y,focal*size/scale);
   bob=crown.y/size-4.22f;
   shoulder=c.unproject(bx,y+.38f*scale,crown.z+size*1.065f);
   shoulder.y=size*(2.605f+.2f*bob);
   for(int j=0;j<4;j++)feet[j]=i==0?leadStep(j%2,j>1):trailingStep(j%2,j>1);
   float supported=feet[0].swing-feet[1].swing;
   float crush=max(feet[0].impact,feet[1].impact);
   float pitchPulse=max(feet[0].swing,feet[1].swing);
   breathing=sinf(2.126f*t+.633f*i-.271f)+.289f*sinf(4.251f*t+1.22f*i);
   spine=.059f*stress.tilt-.052f*stress.bank+.031f*stress.drag+.009f*breathing;

   shoulder.x+=size*(.059f*supported+.072f*stress.tilt+.032f*stress.drag+(i==1?-.093f:i==2?.17f:0));
   shoulder.y+=size*(.137f*pitchPulse-.062f*crush-.054f*stress.pressure-.046f*stress.pulse+.017f*breathing);
   float anchor=.5f*(feet[0].centre.z+feet[1].centre.z)+.31f*size;
   shoulder.z+=.39f*clip(anchor-shoulder.z,-1.24f*size,1.08f*size)-.19f*stress.advance*size;
   turn+=.036f*(feet[0].scuff-feet[1].scuff)+.047f*stress.tilt;
   hip=shoulder+size*rotXZ(V((animal==1?-.022f:0.f)-.121f*supported-.092f*stress.tilt,-.247f-.081f*pitchPulse+.063f*stress.pulse,2.283f),turn);
   // The heavy cranium follows the neck. The ears and fleece have a
   // faster damped response, independent of the motion of the skull.
   crown.y+=size*(-.022f*stress.pressure-.021f*stress.pulse+.007f*breathing);
   crown.x+=size*(.013f*stress.drag+.011f*stress.tilt);
   nod-=.007f*stress.pressure+.009f*stress.pulse;
   yaw+=.009f*stress.drag;
   roll+=.009f*stress.bank;
   if(i) {
     crown.y+=size*(.064f*pitchPulse-.086f*stress.pressure);
     crown.x+=size*.067f*stress.tilt;
     yaw+=.031f*stress.drag;
     roll+=.018f*stress.bank;
   }
   float ztip=min(crown.z-.78f*size,min(feet[0].centre.z,feet[1].centre.z)-.784f*size);
   if(i==0){
     float height=path(f,{{0,.271f},{44,.381f},{80,.294f},{108,.085f},{143,.34f},{170,.109f},
                     {185,.031f},{207,.178f},{229,.074f},{245,.038f},{258,.064f},
                     {272,.221f},{281,.19f},{290,.098f},{299,.016f}});
     float target=focal*(eye-height)/(ty-c.horizon);
     float near=min(feet[0].centre.z,feet[1].centre.z);
     float moved=clip(target,ztip-.18f,min(near-.446f,crown.z+.896f));
     ztip=lerp(ztip,moved,step(101.f,166.f,f));
   }
   proboscis=c.unproject(tx,ty,ztip);
   proboscis.y=max(.01f,proboscis.y);
 }
 V head(V q)const{ // local coordinates from top of skull, y positive downward
   if(animal==1){
     float forehead=step(1.73f,.61f,q.y);
     q.x*=1+.119f*forehead;
     q.z-=.073f*forehead;
     q.y+=.024f*forehead*step(.17f,.65f,q.y);
   }
   V d=rotXZ(rotXY(rotYZ(V(q.x,1.05f-q.y,q.z),nod),-roll),yaw);
   return crown+size*(d+V(0,-1.05f,0));
 }
 V headN(V n)const{return rotXZ(rotXY(rotYZ(n,nod),-roll),yaw);}
};
enum Zone {Back,Shin,Temple,Crest,Brow,Fringe,Fetlock,Whisker,Lashes,Sideburn,Scapula,Tress,Cuff};
#include "inertia.h"
struct HairPlan{
 Batch patch;
 Zone zone;
 int count;
 float side;
 uint32_t seed;
 int leg;
};

struct Beast {
 const Pose &p;
 const int level;
 Stage &stage;
 Mesh m;
 CoatResponse response;
 vector<HairPlan> pelage;
 int n(float count)const{return max(7,(int)(count*(level==0?1:level==1?.72f:.5f)));}
 Beast(const Pose& pose,Stage& stage):p(pose),level(pose.animal),stage(stage),m(stage,pose.shoulder+V(0,-.3f,-.45f),pose.animal==0?1280:768),response(pose){}
 void hair(Batch b,Zone z,int count,float side=0,int leg=0){
    pelage.push_back({b,z,int(count*(level==0?1:level==1?.5f:.26f)),side,1513+uint32_t(pelage.size())*39123u+921u*level,leg});
 }
 template<typename Pt>Batch globe(Surface mat,int a,int b,Pt f){
   return m.add(mat,n(a),n(b),[&](float u,float v){
     float az=tau*(u-.5f),el=pi*(.49995f-v*.9999f);
     V d{cosf(el)*sinf(az),sinf(el),-cosf(el)*cosf(az)};
     return f(d,u,v);
   });
 }
 Batch oval(Surface mat,V c,V r,V albedo,float ao=1,float pitch=0,float turn=0){
   return globe(mat,38,22,[&](V d,float,float){
     return Point{c+rotXZ(rotYZ(d*r,pitch),turn),rotXZ(rotYZ(d,pitch),turn),albedo,ao};
   });
 }
 void body(){
   auto b=globe(Coat,112,60,[&](V d,float u,float v){
    float waist=1-.095f*gauss((d.z-.17f)*4.f);
    V r=V((level==1?.927f:.957f)*waist*(1-.094f*d.z)+.034f*p.breathing,1.112f+.026f*p.breathing,2.33f);
    V c=lerp(p.shoulder,p.hip,.46f)+V(0,-.20f*p.size,0);
    float fluff=.023f*ns(d.x*5,d.z*9)+.008f*ns(d.x*19,d.y*17);
    V o=d*(r+V(fluff));
    o.y+=-.114f*d.z+.291f*gauss((d.z+.399f)*3.19f)*step(.0f,.8f,d.y);
    if(!level)o.y-=.261f*step(.17f,.833f,d.x)*step(.014f,.813f,d.y)*step(86.f,13.f,p.f);
    o.x+=.063f*p.stress.drag*sq(d.z);
    o.z+=.16f*p.stress.advance*d.y;
    float light=1+.22f*ns(15*u,6*v)+.09f*ns(35*u,9*v);
    float bank=.071f*(p.feet[1].swing-p.feet[0].swing)+p.spine*(1-d.z);
    return Point{c+p.size*rotXZ(rotXY(o,bank),p.turn),rotXZ(rotXY(d,bank),p.turn),V(117,86,59)*light,.45f+.5f*sat(d.y+.47f)};
   });hair(b,Back,94300);
   auto neck=globe(Coat,70,38,[&](V d,float,float){
     V mid=lerp(p.crown,p.shoulder,.54f)-V(0,.43f,0);
     return Point{mid+p.size*rotXZ(d*V(.77f,.85f,1.0f),p.turn),d,V(79,56,41),.66f};
   });hair(neck,Temple,18600);
   for(int j=3;j>=0;j--)leg(j);
 }
 void leg(int j){
   float side=j%2?1.f:-1.f;
   bool rear=j>1;
   const auto foot=p.feet[j];
   float facing=foot.facing(side,p.turn);
   auto pad=[&](V d){
     if(!level&&!j){d.x*=.907f;d.z*=.933f;}
     return foot.orient(d*p.size,facing);
   };
   V bottom=foot.centre;
   V top=(rear?p.hip:p.shoulder)+p.size*rotXZ(V(side*.482f,.12f+.105f*foot.swing-.055f*foot.load,-.04f),p.turn);
   V ankle=pad({0,.345f,.006f});
   V elbow=lerp(top,ankle,.327f)+p.size*V(.009f*side-.036f,.022f,(rear?-.146f:.086f)*(1+foot.swing));
   V knee=lerp(top,ankle,.701f)+p.size*V(.012f*side-.049f,.057f*foot.scuff,(rear?.182f:-.094f)-.22f*foot.scuff);
   if(!rear&&!level){
      // Fold the elbow upwards as the foot swings. Keep it behind the
      // ivory arcs when the animal leans forward at the head of the shot.
      elbow.z+=.16f*step(49.f,0.f,p.f);
      knee.z+=.17f*step(49.f,0.f,p.f);
      knee.x+=side*(.042f*foot.swing+.073f*step(-.217f,-.869f,foot.pitch));
      elbow.x+=side*.057f*foot.swing;
   }
   auto b=m.add(Coat,n(76),n(68),[&](float u,float v){
      float a=(u-.5f)*tau;V normal{sinf(a),0,-cosf(a)};
      float radius=curve(v*8,{.239f,.396f,.427f,.408f,.373f,.354f,.317f,.293f,.267f})*(rear?.925f:1.f);
      if(!level&&!j)radius*=1-.109f*step(.42f,.861f,v);
      V c=spline<V>(v*3,{top,elbow,knee,ankle});
      if(rear){
         float cap=step(.261f,0.f,v);
         radius*=1-.97f*cap;
         c.y+=p.size*.428f*cap;
         c.x-=p.size*side*.187f*cap;
      }
      float fold=.012f*ns(41*u+foot.lift*2,7*v)+.013f*ns(26*u,3*v);
      V s=c+normal*V(radius+fold,radius,radius*1.11f+fold)*p.size;
      // The metacarpal bends with the pad. Continue the folded skin over
      // the top of the hind-facing wrist throughout the full curl.
      float wrist=step(.719f,.992f,v);
      V knuckle=pad(V(normal.x*(.307f+fold),.328f+1.73f*(1-v),-.024f+normal.z*(.347f+fold)));
      s=lerp(s,knuckle,wrist);
      float ao=step(-.6f,.85f,normal.x*side)*.47f+.372f;
      float pigment=.89f+.14f*ns(u*18,v*5)+.09f*ns(u*65,v*12);
      return Point{s,normal,lerp(V(114,82,61),V(99,72,51),v)*pigment,ao*(rear?.65f:1.f)};
   });
   hair(b,Shin,rear?12400:31800,side,j);
   auto heel=m.add(Hide,n(154),n(92),[&](float u,float v){
     float a=(u-.5f)*tau;
     V normal{sinf(a),0,-cosf(a)};
     float h=.567f-.507f*v;
     float rad=curve(v*9,{.272f,.297f,.312f,.331f,.36f,.382f,.378f,.356f,.33f,.312f});
     auto plates=HideDetail::cell(u*60+ns(u*19,v*7)*.61f,v*15+ns(u*9,v*4)*.39f,937);
     float crease=.0065f*ns(u*73,v*28)+.0091f*ns(u*21,v*17)-plates.seam*.0082f;
     float fold=gauss((v-.44f-.036f*ns(u*11,2)+.086f*foot.pitch)/.05f);
     float lip=step(.42f,.67f,v)*step(.92f,.67f,v);
     crease+=.0038f*ns(u*102,v*51,9)+.0037f*sinf(103*v+4*ns(u*19,v*6))*lip;
     V d=normal*V(rad+crease-.016f*fold,0,rad*1.118f+crease+.016f*lip-.026f*fold)+V(0,h,-.029f);
     // The front of the wrist buckles just above the nail beds. Fine
     // pleats run out at the lateral margins rather than encircling it.
     float arc=step(-.087f,.54f,-normal.z);
     float lipLine=.242f-.052f*sq(normal.x)+.033f*ns(u*12,7.51f);
     float wrinkle=gauss((h-lipLine)*10.5f)*arc;
     float t=(h-lipLine+.036f*ns(u*11,h*6,52))*(21.17f+3.9f*foot.load);
     float foldLine=sin(t*tau+.49f*ns(u*51,h*18));
     d.z-=wrinkle*(.057f+.008f*foldLine+.012f*ns(u*33,h*41,233));
     float c=.824f+.159f*ns(u*44,v*31)-plates.seam*.22f;
     c*=.93f+.067f*ns(u*125,v*49)+wrinkle*(.342f+.193f*foldLine);
     return Point{pad(d),normal,V(78,64,58)*c,.92f-.31f*fold-.23f*lip};
   });
   hair(heel,Fetlock,7590,side,j);
   // The pad is one continuous, bevelled surface. It extends beneath
   // the nail beds and flows into a flattened, tough underside.
   m.add(Sole,n(162),n(58),[&](float u,float v){
      float a=(u-.5f)*tau;
      float leading=step(-.376f,.712f,cosf(a));
      float split=gauss(sinf((a+.303f)*5.162f)*4.19f);
      float chip=.0021f*ns(u*103,v*3,41)+.0046f*ns(u*47,v*7,21);
      float r=path(v,{{0,.287f},{.165f,.348f},{.29f,.373f},{.447f,.365f},{.563f,.33f},{.81f,.18f},{1,0}});
      float h=path(v,{{0,.19f},{.167f,.116f},{.307f,.041f},{.423f,.016f},{.547f,.006f},{.77f,-.005f},{1,-.009f}});
      float land=step(.088f,.413f,v);
      r+=step(1.f,.447f,v)*(chip-.011f*split+.021f*leading);
      h+=step(.813f,.31f,v)*(.0043f*ns(u*48,v*6)-.021f*split*step(.476f,.14f,v));
      V local={r*sinf(a),h,-.071f-1.129f*r*cosf(a)};
      local.y+=.024f*step(.337f,.927f,abs(sinf(a)))*step(.131f,.009f,h);
      V pigment=lerp(V(69,58,56),V(176,129,82),leading*(.33f+.67f*land));
      pigment*=.921f+.089f*ns(u*62,v*11,182)+.077f*ns(u*107,v*37,11);
      float ao=(.427f+.517f*land)*(1-.311f*step(.442f,.81f,v));
      return Point{pad(local),V(sinf(a),-.21f-v*2.26f,-cosf(a)),pigment,ao,leading*land};
   });
   // The front three nails bear most of the weight, the lateral pair
   // follow the curve of the pad and only touch when the foot rolls.
   for(int claw=-2;claw<=2;claw++){
     float theta=claw*.595f-.121f*side+.025f*ns(j*9.831f,claw*5.733f);
     // On the broad right foot the front row bears slightly to the
     // outside of the ankle. The lateral pad spreads under the last
     // long stride, exposing the sole beyond the outermost nail.
     if(!level&&j==1)theta+=.138f+.031f*step(277.f,296.f,p.f);
     float large=abs(claw)==2?.513f:abs(claw)==1?.804f:1.f;
     float height=(.283f+.024f*ns(j*9.7f,claw*11.1f))*large;
     m.add(Toe,n(64),n(47),[&](float u,float v){
       float a=u*tau;
       float y=height*(1-v)-.012f+.011f*ns(j*3.442f,claw*4.28f);
       float width=path(v,{{0,.061f},{.098f,.39f},{.251f,.694f},{.421f,.863f},{.715f,.996f},{.887f,.932f},{.967f,.719f},{1,.113f}});
       float x=.117f*sinf(a)*width*sqrtf(large);
       float depth=path(v,{{0,.019f},{.158f,.089f},{.51f,.157f},{.77f,.163f},{.958f,.128f},{1,.007f}});
       float chip=.0043f*ns(x*107+claw*5,v*4)+.0025f*ns(x*161,v*12);
       float z=-.389f-(depth+chip)*cosf(a)+.043f*step(.32f,0.f,v)-.018f*sin(v*pi);
       if(abs(claw)==2)z+=.067f;
       V d=rotXZ({x,y+.002f*ns(x*27,v*6)+.012f*sq(sinf(a)),z},theta);
       d.z-=.046f;
       V grain=V(232,223,213)*(.922f+.051f*ns(x*76,v*2)+.022f*ns(x*111,v*21)+.038f*ns(x*29,v*1.7f));
       float abrasion=step(.137f,.247f,v+.053f*ns(x*38,v*9,445));
       grain*=.814f+.131f*abrasion;
       grain*=.742f+.266f*step(.003f,.316f,v+.063f*ns(x*17,v*6));
       if(rear)grain*=.46f;
       if(!level&&j==1)grain*=1-.27f*step(.217f,.683f,foot.swing)*step(.902f,.613f,foot.phase);
       if(!level&&!j)grain*=1-.431f*step(-.146f,-.731f,foot.pitch);
       if(abs(claw)==2)grain*=.6f;
       grain*=1-.621f*step(-.148f,-.571f,foot.pitch);
       float occlusion=(.260f+.74f*step(.061f,.246f,v))*(.307f+.693f*step(-.46f,.572f,cosf(a)));
       return Point{pad(d),rotXZ({sinf(a),.43f-v,-cosf(a)},theta),grain,occlusion,v-.194f*sq(sinf(a))+.022f*ns(35*x,13*v)};
     });
   }
   stage.ambientSpot(bottom,.54f,.71f,.79f/(1+8*foot.lift));
 }
 void face(){
   auto skull=m.add(Hide,n(231),n(157),[&](float u,float v){
     float a=(u-.5f)*tau, h=.043f+2.31f*v;
     float r=path(h,{{0,0},{.045f,.086f},{.1f,.211f},{.22f,.349f},{.42f,.444f},{.61f,.506f},{.86f,.566f},{1.09f,.587f},{1.31f,.55f},{1.56f,.495f},{1.79f,.46f},{2.02f,.398f},{2.24f,.266f},{2.36f,.075f}});
     float depth=r*(1.145f+.065f*gauss((h-.5f)*3.f));
     float x=r*sinf(a),z=-depth*cosf(a);
     float front=step(-.18f,.8f,cosf(a));
     float socket=gauss((abs(x)-.461f)/.103f)*gauss((h-1.079f)/.112f)*front;
     float temple=gauss((h-1.3f)/.21f)*gauss((abs(x)-.416f)/.10f);
     float brow=gauss((h-.866f)/.164f)*gauss((abs(x)-.291f)/.265f)*front;
     float skin=.003f*ns(x*54+h*8,h*61)+.003f*ns(x*106,h*153);
     float rim=step(.23f,.461f,abs(x))*step(1.78f,1.13f,h)*step(.634f,.869f,h);
     float orbit=safeSqrt(sq((abs(x)-.456f)/.134f)+sq((h-1.063f)/.17f));
     float furrow=sinf(orbit*26+ns(x*12,h*27)*1.83f+ns(x*23,h*19)*1.51f);
     skin+=rim*(.0054f*furrow+.0066f*ns(x*39,h*16)+.0034f*ns(x*63,h*44));
     z+=.040f*socket-.067f*brow-.046f*temple+skin;
     V norm(sinf(a),1.0f-h,-cosf(a));
     V c=lerp(V(92,62,40),V(160,143,120),step(.65f,1.02f,h));
     c*=1-.53f*socket-.24f*step(1.36f,1.76f,h)+.075f*ns(116*u,77*v)+.04f*ns(54*u,37*v);
     return Point{p.head({x,h,z}),p.headN(norm),c,.92f-.22f*socket-.176f*rim*furrow};
   });
   hair(skull,Crest,43680);
   for(float side:{-1.f,1.f}){
     // Hairs part at the middle, descending over the bridge of the nose.
     auto brow=m.add(Coat,n(55),n(39),[&](float u,float v){
       bool left=side<0;
       float arc=sin(pi*u),rise=sin(pi*v);
       float x=left?-.457f+.31f*u:-.042f+.432f*u;
       float h=left?.672f-.049f*arc+.161f*v:.598f-.041f*arc+.061f*u+.202f*v;
       h+=.017f*ns(u*9,v*2);
       float z=-.625f+.116f*sat((abs(x)-.18f)/.21f)-.047f*arc-.078f*rise;
       z+=.091f*sq(1-sin(pi*u)*sin(pi*v));
       z+=.009f*ns(u*19,v*27);
       V n=p.headN(normalized({side*.433f,.978f-1.5f*v,-.93f}));
       V c=left?V(193,155,118):V(169,119,84);
       c*=.841f+.28f*ns(u*5,v*3)+.13f*ns(u*26,v*6);
       return Point{p.head({x,h,z}),n,c,.811f};
     },true,false);
     hair(brow,Brow,side<0?5052:5872,side);
     ear(side);eyePatch(side);ivory(side);socket(side);
   }
   forelock();
   trunk();
 }
 void forelock(){
   auto crest=m.add(Coat,n(71),n(33),[&](float u,float v){
      float x=-.271f+.481f*u+.019f*sin(pi*v);
      float y=.691f+.297f*v-.019f*u+.026f*ns(3*u,2*v);
      float d=step(.24f,.0f,abs(x));
      float z=-.581f-.109f*d-.069f*sin(pi*v)+.007f*ns(u*41,v*12);
      V n=p.headN(normalized({x*3,.52f-v*.81f,-.96f}));
      V c=lerp(V(86,56,36),V(159,107,68),step(.356f,.667f,u));
      c*=.75f+.316f*ns(5*u,4*v)+.163f*ns(16*u,3*v);
      return Point{p.head({x,y,z}),n,c,.731f};
   },true,false);
   hair(crest,Whisker,9510);
   mane();
   shoulderBlades();
   if(level)haunches();
 }
 void haunches(){
   // A rounded croup encloses the roots of the femurs, with an offset
   // glide from the two hip muscles as the hind feet exchange support.
   for(int j=2;j<4;j++){
     const Foot& foot=p.feet[j];
     float side=j==3?1.f:-1.f;
     V base=p.hip+p.size*rotXZ({side*.413f,.017f+.116f*foot.swing,-.179f},p.turn);
     auto rump=globe(Coat,58,43,[&](V d,float u,float v){
       float bulge=.039f*p.stress.leg[j]+.051f*foot.swing;
       V b=V(.426f+bulge,.751f,.689f)*d;
       b.x-=side*(.089f*d.y+.064f*d.z);
       b.y-=.113f*d.z;
       b.z+=.208f*d.y;
       b+=d*(.021f*ns(16*u,9*v)+.012f*ns(37*u,19*v));
       return Point{base+p.size*rotXZ(b,p.turn),rotXZ(d,p.turn),V(92,68,49),.738f};
     });
     hair(rump,Back,9648,side,j);
   }
 }
 void shoulderBlades(){
    for(int k=0;k<2;k++){
      float side=k?1.f:-1.f;
      auto &foot=p.feet[k];
      float plate=p.stress.leg[k];
      V c=p.shoulder+p.size*rotXZ(V(side*.531f,.143f+.118f*foot.swing-.079f*plate,.281f-.15f*foot.swing),p.turn);
      auto blade=globe(Coat,71,39,[&](V d,float u,float v){
        float crest=gauss((d.y-.31f)/.64f);
        float def=.051f*crest*foot.scuff+.044f*plate*gauss((d.y+.244f)/.36f)+.045f*p.stress.slap[k];
        float xRadius=.423f+def+(p.animal==1?.083f:.032f);
        V r=V(xRadius,.883f,.978f);
        V q=d*r;
        q.x-=side*.082f*d.y;
        q.z+=.413f*d.y;
        q.y+=.063f*p.breathing*crest;
        if(!level&&k==1)q.y-=.289f*step(.031f,.714f,q.y)*step(94.f,16.f,p.f);
        q+=d*(.017f*ns(21*u,7*v,33)+.006f*ns(51*u,21*v));
        float flex=.218f*foot.swing-.128f*plate;
        auto frame=[&](V q){return rotXZ(rotXY(rotYZ(q,flex),p.spine),p.turn);};
        float light=.87f+.22f*ns(u*11,v*8,197)+.11f*ns(u*21,v*16,234);
        return Point{c+p.size*frame(q),frame(d),V(132,94,64)*light,.493f+.378f*sat(d.x*side+.153f)};
      });
      hair(blade,Scapula,15611,side,k);
    }
 }
 void mane(){
   for(float side:{-1.f,1.f}){
      auto jaw=m.add(Coat,n(54),n(72),[&](float u,float v){
        float a=1.067f+.921f*u;
        float h=.968f+1.395f*v;
        float radius=.531f+.105f*v+.015f*ns(u*27,v*8);
        float x=side*radius*sinf(a),z=-.38f*cosf(a)-.206f+.263f*v;
        V normal=p.headN(normalized({side*sinf(a),.291f-v*.362f,-cosf(a)}));
        V c=V(123,88,57)*(.917f+.17f*ns(21*u,6*v)+.147f*ns(34*u,13*v));
        return Point{p.head({x,h,z}),normal,c,.781f};
      },true,false);
      hair(jaw,Sideburn,9234,side);
   }
 }
 void socket(float side){
   // The upper lip is a short sleeve around the tusk. The sleeve broadens
   // into the cheek and doubles back into the gum at the free edge.
   const float exit=side<0?.149f:.146f;
   V tooth=ivoryPoint(side,exit);
   V dir=normalized(ivoryPoint(side,exit+.004f)-ivoryPoint(side,exit-.004f));
   V U=normalized(cross(dir,V(0,0,-1)));if(U.x<0)U=-U;
   V D=normalized(cross(dir,U));if(D.z>0)D=-D;
   V root={side*.281f,1.041f,-.38f};
   m.add(Sheath,n(146),n(162),[&](float u,float v){
     float a=tau*u;
     float ca=cosf(a),sa=sinf(a);
     float w=v/.895f;
     float lip=step(.704f,.945f,v);
     V center=lerp(root,tooth,min(1.f,w));
     float wrinkle=.021f*ns(ca*4,sa*3,84)+.008f*ns(ca*11,sa*10,65);
     center+=V(side*.065f,-.001f,-.08f)*sin(pi*min(1.f,w));
     center+=dir*((.026f+wrinkle)*gauss((v-.903f)/.074f)-.087f*step(.943f,1.f,v));
     V tang=slerp({1,0,0},U,lip);
     V in=slerp({0,0,-1},D,lip);
     float radius=path(v,{{0,.045f},{.22f,.13f},{.503f,.142f},{.687f,.151f},{.813f,.16f},
                  {.886f,.146f},{.921f,.119f},{.954f,.098f},{1,.079f}});
     radius+=(.018f+.017f*sa)*gauss((v-.837f)/.068f)*sq(ca);
     radius+=.012f*step(.542f,.741f,v)*step(.925f,.871f,v);
     float curl=.0142f*ns(u*37,v*6)+.0048f*ns(u*122,v*23);
     float split=.72f*step(-.47f,-.95f,ns(53*u+ns(u*16,v*13)*.73f,v*6))+.24f*ns(u*93,v*81);
     float rolls=.009f*gauss((v-.757f+.025f*ns(u*15,v*8))/.025f)+.0047f*ns(u*18,v*71);
     float sunken=.0074f*split;
     radius+=(curl*.62f-rolls-sunken)*step(.945f,.866f,v);
     V out=tang*ca+in*sa;
     V local=center+out*radius;
     float tint=.927f+.11f*ns(u*36,v*22)+.067f*ns(u*58,v*64);
     float ao=(.26f+.74f*step(.98f,.861f,v))*(1.06f-.381f*split-.142f*gauss((v-.862f)/.045f));
     return Point{p.head(local),p.headN({out.x,-out.y,out.z}),V(167,142,125)*tint,ao};
   });
 }
 void eyePatch(float side){
   // A radial lid construction keeps both rims in contact with the cornea
   // even at full blink. x points outwards from the bridge of the nose.
   V C{side*.464f-.024f,1.042f+.014f*side,-.439f};
   V U{side*.739f,-.531f,.668f},D{side*.161f,.987f,.132f},N{side*.664f,0,-.742f};
   V orient=p.headN(N);
   auto pos=[&](float x,float y,float z){return p.head(C+U*x+D*y+N*z);};
   float f=p.f+side*.43f;
   float blink=1-.957f*gauss((f-78-34*level)/2.62f)-.691f*gauss((f-214-10*level)/3.232f);
   blink*=.983f+.048f*cosf(p.t*2.114f+3.47f);
   auto edge=[&](float a){
     float cs=cosf(a),sn=sinf(a);
     float x=.058f*cs;
     float h=(side<0?.0219f:.0207f)*blink*sn*(.37f+.63f*abs(sn));
     float y=h+.003f*cs+.022f*(1-blink)*(1-cs*cs)+.006f*cs*cs;
     return V(x,y,.014f);
   };
   auto cornea=[](float x,float y){
     float d=sq(x)+sq(.976f*y);
     return .031f-d/(.093f+safeSqrt(.093f*.093f-d));
   };
   float gaze=-.013f+.006f*sinf(.963f*p.t+.14f)+.005f*side*p.yaw;
   float pitch=.005f+.005f*sinf(1.54f*p.t)+p.nod*.041f;
   m.add(Eye,n(76),n(31),[&](float u,float v){
      V lip=edge(tau*u);
      float x=lip.x*v,y=lip.y*v+.022f*(1-blink)*(1-v);
      float z=cornea(x,y);
      float r=safeSqrt(sq((x-gaze)/.041f)+sq((y-pitch)/.041f));
      float radial=atan2f(y-pitch,x-gaze);
      float scar=.77f+.157f*ns(radial*14,r*3)+.14f*ns(radial*47,r*9);
      float iris=step(.478f,.818f,r)*step(1.09f,.823f,r);
      V base=V(1,1,1)+V(24,13,5)*iris*scar*(.51f+.49f*step(-.032f,.025f,y));
      base+=V(17,10,9)*step(1.13f,1.26f,r);
      float spec=step(-.93f,0.f,sinf(tau*u)*v)*step(1.f,.807f,v);
      return Point{pos(x,y,z),orient,base,.77f,spec};
   });
   auto lid=m.add(Lid,n(121),n(64),[&](float u,float v){
     float a=tau*u,cs=cosf(a),sn=sinf(a);
     V lip=edge(a);
     float top=step(.16f,-.43f,sn),crease=step(-.16f,.6f,sn);
     float x=lip.x+v*.181f*cs;
     float y=lip.y+v*.153f*sn+.019f*cs*v;
     float s=v+.0092f*ns(x*39,y*11)+.028f*ns(x*7,y*9);
     float fold=gauss((s-.124f-.037f*top)/.031f);
     float lid=gauss((s-.057f)/.046f);
     float brow=gauss((s-.271f+.069f*cs)/.158f);
     float hollow=gauss((s-.20f)/.123f);
     float deep=gauss((s-.351f-.089f*cs)/.036f)*(.16f+.873f*crease);
     float ridge=.54f*ns(38*x,61*y,33)+.34f*ns(113*x,87*y,1)+.28f*ns(162*x,183*y,2);
     float folds=.17f*sinf(s*87+2.19f*ns(x*15,y*23))+.28f*sinf(s*48+ns(x*14,y*17)*1.83f)
           +.39f*sinf(s*34+ns(x*24,y*12)*2.41f)+.52f*ridge;
     float radial=.0051f*ns(cs*18+sn*5+v,s*6,2)*step(.16f,.76f,v);
     float z=lerp(cornea(lip.x,lip.y),.021f,step(.06f,.26f,v))+.0016f;
     z+=.0068f*lid-.006f*fold-.001f*hollow+.007f*brow-.008f*deep-.087f*sq(v);
     z+=radial+.0081f*folds*step(0.f,.142f,v)-.139f*step(.417f,.942f,v);
     float shade=.981f-.609f*fold-.486f*deep-.191f*hollow+.217f*folds+.161f*ridge;
     V skin=lerp(V(61,47,38),V(168,159,142),step(.011f,.252f,s));
     skin*=1+.1f*ns(x*82,y*73)+.117f*ns(x*34,y*55);
     float water=.234f*step(.033f,.0f,v)*step(-.19f,.361f,sn);
     return Point{pos(x,y,z),orient,skin,shade,water};
   });
   hair(lid,Lashes,652,side);
 }
 void ear(float side){
   // The auricle is cupped around the ear canal. Move it on the hinge at
   // the temple, with a separate delayed flex at the thin cartilage rim.
   float lag=.043f*sinf(2.47f*p.t+side*2.04f)+.029f*sinf(5.11f*p.t-side*.91f)+.089f*p.stress.flutter;
   float twitch=gauss((p.f-113-side*26-level*9)/7.4f)+gauss((p.f-254+side*17)/5.7f);
   float impact=p.feet[0].impact+p.feet[1].impact;
   auto e=m.add(Pinna,n(99),n(57),[&](float u,float v){
     float a=tau*u,cs=cosf(a),sn=sinf(a),r=.001f+v;
     float fold=.108f*gauss((r-.793f)/.206f);
     float inner=.059f*gauss((r-.365f-.19f*cs)/.139f)*step(.216f,.781f,sn);
     float rib=gauss((v-.953f+.026f*sn)/.048f);
     float grain=.0054f*ns(u*24,v*6)+.004f*ns(u*67,v*44);
     float h=.738f+.226f*r*sn-.061f*r*cs+lag*.49f-(level==1?.041f:0);
     float x=.676f+.184f*r*cs-.047f*r*sn+.03f*sn*sn*r;
     float z=.166f-.147f*r-fold-inner+.057f*cosf(a*2)*r-.017f*rib+grain;
     if(level==1){h-=.073f*r*cs;x-=.064f+.031f*r*cs;}
     float lever=max(0.f,(x-.479f)/.397f);
     z+=lever*(lag*1.68f+.19f*twitch-.039f*impact);
     h+=lever*(twitch*.094f+.034f*impact+.018f*side);
     x-=lever*(.049f*twitch+.027f*impact+.028f*p.stress.bank*side);
     float fiss=.014f*ns(u*13+v*1.7f,v*4);
     V c=lerp(V(96,51,34),V(118,83,61),step(.54f,.92f,v));
     c*=.963f+.079f*ns(21*u,v*11)+.107f*ns(67*u,v*29);
     float rim=step(.642f,.94f,v);
     return Point{p.head({side*x,h,z+fiss-.039f}),p.headN({0,0,-1}),c,.538f+.433f*rim,rim};
   });
   hair(e,Fringe,1676,side);
 }
 V ivoryPoint(float side,float t)const{
   return Dentine::axis(level,side,t);
 }
 void ivory(float side){
   auto centre=[&](float t){return p.head(ivoryPoint(side,t));};
   // Local frame transported by the growth tangent, with an oval section
   // that gradually wears flat along the scraped outer side of each tooth.
   int nu=level==0?124:level==1?72:46;
   int nv=level==0?439:level==1?235:151;
   struct Ring {V center,right,across;float radius;};
   vector<Ring> rings(nv+1);
   for(int row=0;row<=nv;row++){
     float v=.065f+row*(.935f/nv);
     V t=normalized(centre(v+.0008f)-centre(v-.0008f));
     V prev=row?rings[row-1].right:normalized(cross(t,{0,0,1}));
     V b=normalized(prev-dot(prev,t)*t);
     rings[row]={centre(v),b,cross(b,t),Dentine::radius(v,side,level)};
   }
   m.add(Tusk,nu,nv,[&](float u,float v){
     const auto& ring=rings[int(v*nv+.5f)];
     v=.065f+.935f*v;
     float a=tau*u,ca=cosf(a),sa=sinf(a);
     float ridged=ns(ca*3+2*sa,v*12)*.009f;
     float x=u+ridged+.018f*ns(4*u,v*3.5f,19);
     float y=v+.0013f*ns(u*18,v*84,39);
     float wear=step(.36f,.93f,v);
     float stain=fb(x*14,y*29,4,.55f,18);
     float ivory=fb(u*73,v*173,3,.55f,15);
     float lines=.47f*ns(x*102,y*17)+.35f*ns(x*24,y*9)+.16f*ns(x*54,y*121);
     float patina=step(.418f,.84f,ns(x*34,y*68,23))*(.57f+.42f*ns(u*59,v*23,96));
     float cap=step(.846f,.997f,v);
     float root=step(.291f,.097f,v);
     float abrasion=step(.35f,.73f,ns(x*49,y*18,41))*step(.55f,.91f,v);
     V out=ring.right*ca+ring.across*sa;
     float r=ring.radius*(1-.051f*sq(ca)+.021f*ns(u*7,v*18));
     float flake=(.00094f*stain+.00073f*lines-.0026f*patina-.0021f*abrasion)*(.46f+.57f*wear);
     float erosion=.012f*sq(sat(ca-.025f))*cap;
     float ridge=(.00073f*ns(u*31,v*40)+flake-erosion)*step(1.f,.991f,v);
     V grain=V(22,22,23)*(stain*.53f+ivory*.41f+lines*.59f)*(.53f+.59f*wear);
     V base=V(250,240,224)-V(14,15,12)*wear+grain;
     base-=V(49,54,57)*patina*(.61f+wear+root);
     base-=V(27,36,39)*abrasion;
     base-=V(14)*cap+V(18,21,26)*sq(root);
     float occ=.161f+.839f*step(.116f,.281f,v);
     occ*=.93f+.07f*step(.213f,.367f,v)+root*.084f*ns(11*u,v*17,26);
     return Point{ring.center+out*(max(0.f,r+ridge)*p.size),out,base,occ,side*(v+1)};
   });
 }
 void trunk(){
   static HideDetail::Follicles folds[3];
   auto &hide=folds[level];
   int na=level==0?512:level==1?227:146;
   int nv=level==0?944:level==1?452:292;
   hide.lay(na,nv,level);
   const float down=(p.crown.y-p.proboscis.y)/p.size;
   const V end=p.head({0,down,-.91f});
   float curveBias=level==0?path(p.f,{{0,.045f},{65,.061f},{123,.024f},{166,.014f},{226,.07f},{260,.114f},{299,.11f}}):.031f;
   const float sway=.059f*(sin(2.08f*p.t-.47f)+.55f*cos(1.53f*p.t+1.18f));
   auto centre=[&](float v){
     float h=.88f+3.30f*v+(down-4.18f)*step(.24f,1.31f,v)/step(.24f,1.31f,1.f);
     float z=path(h,{{.85f,-.297f},{1.20f,-.509f},{1.44f,-.652f},{1.8f,-.774f},{2.045f,-.79f},
                     {2.41f,-.773f},{3.1f,-.693f},{3.75f,-.748f},{4.18f,-.91f}})-(h-4.18f)*step(3.8f,4.18f,h)*.32f;
     float flex=sin(pi*v);
     z+=.043f*flex*p.stress.advance+.021f*flex*sinf(2.73f*p.t-5.14f*v);
     V c=p.head({(sway+.03f-.396f*max(0.f,p.yaw)+.04f*p.stress.drag*flex+.027f*sinf(2.78f*p.t-5.457f*v))*flex*flex +curveBias*step(.47f,.74f,v)*step(1.f,.728f,v)+.013f*step(.793f,.97f,v),h,z});
     float k=sq(v)*(.51f+.49f*v);
     V delta=(p.proboscis-end);
     c+=V(delta.x*k,delta.y*v,delta.z*k);
     if(level==2){
       // A short prehensile curl turns back toward the left forefoot.
       // The neck continues to track down the valley as the lip bends.
       float curl=step(218.f,292.f,p.f)*(.819f+.162f*sin(p.t*3.02f));
       float reach=step(.316f,.744f,v)*step(1.064f,.869f,v);
       c.x-=p.size*(.496f*curl+.087f)*reach;
       c.y-=p.size*.134f*curl*step(.806f,.933f,v)*step(1.041f,.936f,v);
     }
     // As the knees lift they brush the lower trunk forwards. Put the bend
     // in front of the near foot while retaining the measured tip tangent.
     float front=min(p.feet[0].centre.z,p.feet[1].centre.z)-(.74f-.296f*step(.771f,.993f,v))*p.size;
     float d=front-c.z;
     float dz=.5f*(d-safeSqrt(d*d+.009f))*step(.34f,.807f,v);
     c=V(0,eye,0)+(c-V(0,eye,0))*(1+dz/c.z);
     return c;
   };
   vector<V> centers(nv+1);
   for(int i=0;i<=nv;i++)centers[i]=centre(i/(float)nv);
   m.add(Trunk,na,nv,[&](float u,float v){
     const auto& skin=hide(u,v);
     int i=(int)(v*nv+.5f);
     V c=centers[i];
     float h=.88f+3.30f*v;
     float a=tau*(u-.5f);a-=.566f*sinf(a);
     float ca=cosf(a),sa=sinf(a);
     float rad=path(h,{{.88f,.202f},{1.032f,.262f},{1.22f,.344f},{1.55f,.372f},{1.81f,.369f},{1.96f,.34f},
       {2.16f,.292f},{2.45f,.265f},{2.84f,.238f},{3.34f,.212f},{3.78f,.186f},{4.045f,.166f},{4.18f,.16f}});
     float rim=step(.941f,.988f,v);
     float tip=safeSqrt(1-sq(sat((v-.984f)/.016f)));
     rad*=1-.061f*step(.43f,.694f,v)*step(.916f,.763f,v);
     if(level==1)rad*=1+.061f*step(.441f,.169f,v);
     if(level==2)rad*=1-.173f*step(.232f,.618f,v);
     if(level==0)rad*=1+.065f*step(.77f,.948f,v);
     float cheek=path(h,{{.87f,.0f},{1.12f,.052f},{1.42f,.063f},{1.78f,.117f},{1.883f,.128f},{1.942f,.072f},{2.039f,.021f},{2.16f,0.f},{2.26f,0.f}});
     float bridge=step(.997f,1.232f,h)*step(1.972f,1.51f,h);
     float deep=.032f*skin.tau*gauss(sa*1.43f)*sat(ca);
     deep+=.021f*bridge*(gauss((sa-.098f)/.174f)-.728f*gauss((sa+.267f)/.171f));
     float flank=gauss((abs(sa)-.79f)/.146f)*gauss((h-1.91f)/.221f);
     deep-=.049f*flank;
     rad+=.016f*step(.19f,.41f,v)*step(.831f,.484f,v);
     float auricle=.033f*step(.92f,1.f,v)*step(.25f,.77f,-ca);
     V out=rotXZ(V(sa,0,-ca),p.yaw*(1-v));
     V local=V(sa*(rad+cheek*sq(sa)+skin.depth),-.005f*sa*step(.93f,1.f,v),
         -ca*(rad*1.039f+deep+skin.depth+auricle)+.063f*cheek*sq(sa))*tip;
     float touch=step(.203f,.041f,p.proboscis.y);
     float side=step(-.47f,.476f,sa);
     float cleft=gauss((sa-.042f)/.216f)*rim;
     float dent=gauss((abs(sa)-.512f)/.29f)*step(.926f,.986f,v);
     // Two independently curling lobes around the ventral face. Contact
     // with the pack flattens the lower lip and shunts it to the right.
     float feel=.67f+.33f*sinf(4.181f*p.t+5.167f*sa);
     local.z+=.032f*tip*cleft+.012f*dent;
     local.y+=.033f*rim*ca*(side-.371f)*feel+.028f*tip*cleft;
     local.x+=rim*(.026f*(feel-.38f)+touch*.054f);
     local.x*=1+.072f*touch*rim;
     local.y+=.044f*rim*touch*(.54f+.46f*sa);
     local.y-=.027f*rim*step(.17f,.946f,ca)*feel*(1-touch);
     float strain=norm(centers[min(nv,i+1)]-centers[max(0,i-1)])*nv/(6.6f*p.size);
     float load=step(1.167f,.743f,strain);
     float muscle=(.018f*load+.009f*touch*sinf(27.9f*v+2.14f*p.t))*step(.334f,.687f,v);
     local.x*=1+muscle;
     local.z*=1+muscle;
     float twist=(.107f+.119f*p.stress.advance)*step(.68f,.97f,v)*sin(1.67f*p.t-1.22f);
     local=rotXZ(local,p.yaw*(1-v)+twist);
     V axis=normalized(centers[min(nv,i+1)]-centers[max(0,i-1)]);
     float roll=-.019f*step(.47f,.29f,v)+atan2f(axis.x,-axis.y)*step(.29f,.78f,v)*step(1.015f,.891f,v);
     if(level==2)roll=atan2f(axis.x,-axis.y)*step(.21f,.816f,v);
     local=rotXY(local,roll);
     V color=lerp(V(190,169,153),V(123,115,112),step(.36f,.81f,v));
     color=lerp(color,(level==1?V(144,120,103):V(183,139,106))+V(14,12,10)*skin.dirt,step(.914f,.985f,v));
     color*=skin.age*(.531f+.469f*skin.shade)*(1-.53f*cleft-.291f*dent);
     float ao=(.10f+.9f*skin.shade)*(.96f-.35f*step(1.28f,.88f,h)-.172f*flank);
     return Point{c+local*p.size,out,color,ao,step(.924f,.992f,v)};
   });
   stage.ambientSpot(p.proboscis,.24f,.26f,.53f*step(.25f,.01f,p.proboscis.y));
 }
 struct Strand{
   static constexpr int K=9;
   V xyz[K],n,pigment;
   float width,ao,shininess,melanin,wrap,cast;
   Zone zone;
 };
 void grow(const HairPlan&,FiberShadow&,vector<Strand>&);
 void locks(FiberShadow&,vector<Strand>&);
 void fetlocks(const HairPlan&,FiberShadow&,vector<Strand>&);
 void undercoat(const HairPlan&,FiberShadow&,vector<Strand>&);
 void scatter(const Strand&,const FiberShadow&);
 void draw(bool fur);
};
#include "groom.h"
