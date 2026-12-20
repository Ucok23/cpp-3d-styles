#pragma once
// The small brig. As she comes about, the sails edge into the eye line.
// The exposed linen almost disappears before the wind fills it again.
// Yards and loose feet have separate controls in world units. A spar
// and its moving sheet blocks share the same attachment points.
 struct Brace {
  V yard,center,haul,foot,wind,up;
  float cloth,arching,puff;
  V peak(float u)const{return center+yard*u;}
  V clew(float u)const{return center+haul+foot*u;}
 };
 Brace setBrace(int sailID)const{
  // Frame, lateral reach, hoist, depth, arm length and cant, half foot
  // and its cant, drop, sheet travel and yard sweep in degrees.
  constexpr float course[][11]={
   {0,-18,94,-17,14,3,10,-7,56,-1,22},
   {15,-19,91,-25,16,0,10,-6,49,1,19},
   {30,-24,89,-33,19,0,14,-7,51,-4,17},
   {45,-31,83,-41,26,0,20,-8,53,-1,14},
   {60,-37,74,-45,29,1,20,-5,53,1,12},
   {75,-40,66,-41,34,7,22,-4,53,1,12},
   {90,-48,54,-37,31,11,20,-1,51,4,17},
   {105,-39,49,-33,32,14,15,-3,48,1,22},
   {120,-32,48,-26,30,12,14,-1,47,-1,42},
   {132,-24,57,-18,25,10,14,1,47,-2,52},
   {144,-19,57,-12,21,9,13,2,45,-4,61},
   {159,-17,55,-8,19,8,13,1,41,-4,65},
   {173,-17,55,-6,18,9,13,0,38,1,63},
   {190,-17,63,0,17,9,14,-1,34,2,57},
   {205,-11,73,9,16,7,13,2,36,-1,48},
   {220,-7,79,21,15,8,13,2,40,-5,39},
   {236,-5,78,24,22,9,20,4,44,-2,33},
   {245,-6,77,25,24,10,24,6,44,0,30},
   {260,-6,78,26,28,11,28,2,44,0,27},
   {275,-4,80,26,33,14,31,1,47,1,23},
   {292,-1,80,25,36,14,33,0,48,0,20},
   {308,4,79,25,39,13,34,0,48,-3,19},
   {320,5,81,25,39,10,34,0,49,-4,19},
   {335,6,84,24,39,7,33,-3,49,-3,19},
   {350,11,85,24,41,5,33,-6,50,-7,19},
   {365,16,85,23,42,2,33,-5,48,-10,18},
   {378,20,84,23,40,0,31,-6,48,-13,18},
   {390,25,84,22,40,-2,30,-5,50,-15,17},
   {405,30,79,21,38,-3,30,-2,49,-16,18},
   {418,34,76,20,36,-4,30,0,50,-14,19},
   {430,36,72,19,33,-6,29,-3,52,-14,20},
   {449,40,65,16,32,-6,28,-3,53,-18,22}
  };
  constexpr float topsail[][11]={
   {0,-15,137,-20,32,1,22,-4,49,2,21},
   {45,-29,133,-30,32,2,20,0,48,0,16},
   {75,-30,130,-23,32,6,21,0,48,-3,15},
   {105,-23,119,-16,32,8,18,1,58,-2,29},
   {132,-18,113,-6,25,11,15,3,58,0,53},
   {159,-9,111,-3,22,13,13,4,60,-3,68},
   {173,-9,115,-1,21,13,12,4,61,-2,68},
   {190,-11,121,4,22,17,12,4,57,0,64},
   {205,-13,129,8,22,19,12,6,56,3,55},
   {220,-9,130,14,23,24,13,6,56,4,46},
   {236,-3,137,16,21,16,14,5,63,0,41},
   {260,-2,137,18,27,18,16,7,61,-1,32},
   {275,0,139,18,30,20,20,8,61,-2,29},
   {292,1,139,17,30,20,20,8,60,-1,25},
   {308,7,138,17,30,18,22,8,57,0,23},
   {320,10,139,17,31,18,21,6,57,-2,21},
   {335,17,142,18,33,15,23,3,57,-5,20},
   {350,24,145,18,34,13,22,3,58,-9,19},
   {365,28,145,17,36,10,23,3,58,-10,19},
   {378,34,145,16,36,7,24,3,58,-12,18},
   {390,40,145,16,38,3,26,1,58,-14,18},
   {405,42,143,15,38,0,25,-1,61,-14,19},
   {418,47,139,14,40,-4,28,-1,61,-14,20},
   {430,55,134,12,41,-6,28,-2,62,-18,21},
   {441,60,127,11,42,-7,28,-2,60,-21,21},
   {449,65,123,10,42,-7,26,-1,59,-22,22}
  };
  constexpr float mizzen[][11]={
   {0,18,107,34,35,5,16,-6,63,-10,21},
   {15,14,100,31,35,1,16,-6,63,1,19},
   {30,22,96,27,35,0,17,-4,62,2,18},
   {45,29,96,23,34,2,21,-4,64,-3,16},
   {60,31,93,20,33,6,24,0,59,-6,14},
   {75,23,94,18,34,12,26,1,60,-1,16},
   {90,19,90,16,30,14,28,5,61,-2,24},
   {105,11,89,15,27,14,23,6,61,-1,34},
   {120,7,90,14,25,12,18,7,59,-2,48},
   {132,7,92,12,22,11,15,5,59,0,59},
   {144,8,95,11,21,12,15,4,62,-1,66},
   {159,12,99,10,19,12,17,4,64,3,69},
   {173,14,105,9,19,13,17,5,64,2,66},
   {190,17,114,6,21,14,15,6,65,2,59},
   {205,20,119,1,23,18,16,7,66,3,51},
   {220,19,119,-6,25,19,16,9,68,4,45},
   {236,26,113,-12,27,17,18,6,76,3,38},
   {245,30,110,-15,29,17,21,7,78,3,35},
   {260,34,111,-17,32,15,25,8,78,4,30},
   {275,41,111,-18,33,16,24,7,78,5,26},
   {292,43,111,-19,32,13,26,8,76,3,21},
   {308,47,108,-18,32,12,28,7,77,0,19},
   {320,47,109,-16,36,9,29,4,77,1,18},
   {335,54,109,-14,37,8,29,1,76,-4,18},
   {350,60,110,-12,35,7,27,1,76,-6,17},
   {365,67,110,-11,33,4,22,-3,76,-9,17},
   {378,71,110,-11,33,3,21,-5,72,-12,16},
   {390,75,110,-10,30,2,18,-6,71,-17,16},
   {405,80,112,-9,30,1,17,-5,72,-19,17},
   {418,83,112,-9,26,0,19,-5,71,-19,18},
   {430,90,107,-8,28,-1,15,-6,69,-19,19},
   {441,97,100,-8,28,-3,14,-6,67,-20,19},
   {449,96,97,-8,28,-3,12,-7,64,-19,20}
  };
  float f=30*t;
  auto k=sailID==0?interpolate(course,f):sailID==1?interpolate(topsail,f):interpolate(mizzen,f);
  auto local=[&](V d){return boat.toLocal(boat.origin+d);};
  float gust=.47f*sinf(2.3f*t+sailID)+.36f*sinf(3.4f*t+1.68f*sailID);
  float yaw=(k[9]+.86f*gust)*rad;
  float high=step(5,8,t);
  V lateral=V(cosf(yaw),0,sinf(yaw));
  V up(0,1,0);
  float loose=step(5.7f,8.5f,t);
  float coverage=sailID==2?mix(.87f,.79f,loose):sailID==1?.77f:.87f;
  float arch=sailID==2?12.8f:sailID==1?9:11.9f;
  float lift=sailID==2?12:sailID==1?13:12.7f;
  float fall=1-.43f*comingAbout()-.31f*launchRig();
  V pressure=unit(V(-sinf(yaw)-.19f,.36f,cosf(yaw)));
  float boom=sailID==2?(37.f+22.f*comingAbout())*step(3.3f,5.49f,t):0;
  return {local(lateral*k[3]+up*(k[4]+gust)),local(V(k[0],k[1],k[2])+eye*boom),
   local(V(k[8]+gust,-k[7]+.78f*gust,0)),local(lateral*k[5]+up*(k[6]-gust)),
   local(pressure),local(up),coverage,arch*(.57f+.43f*high),lift*fall*(1+.078f*gust)};
 }

 void liftLines(const Mast& mast,const Brace& b,int i){
  float latch=.02f;
  float k=dot(P(b.center)-P(mast.p),boat.vec(mast.axis))/dot(boat.vec(mast.axis),boat.vec(mast.axis));
  V shoulder=mast(k);
  spar(shoulder,b.center,1.17f,Paint(oak,.78f),7,.69f);
  V above=mast(min(k+(i==0?34.f:48.f),mast.H));
  for(float side:{-1.f,1.f}){
   V corner=b.peak(side);
   spar(b.center,corner,i==1?1.25f:1.14f,Paint(rail,1.36f),10,.43f);
   spar(b.center+b.up*.74f,corner+b.up*.35f,.29f,Paint(filigree,.87f),7,.48f);
   for(int s=0;s<6;s++){
    float u=(s+1)*.157f;
    spar(b.peak(side*u),b.peak(side*(u+latch)),1.44f-.76f*u,Paint(oak,1.03f),6,.89f);
   }
   wire(corner,above,.26f,.63f,cord,7);
   wire(corner,b.peak(side*.68f),.19f,2.1f,cord,6);
   bead(corner,V(.87f),brass,6);
  }
 }
 void latine(const Mast& m,const Brace& b,int i,float lifted){
  liftLines(m,b,i);
  float release=step(3.96f,5.47f,t);
  float sway=t*3.49f+i*2.06f+.81f*sinf(t*2.76f);
  float pressure=.99f+.37f*sinf(t*3.17f+i);
  float blast=.54f*sinf(t*4.03f+i*1.2f)+.39f*sinf(t*1.73f-i*1.6f);
  float sideOn=comingAbout();
  auto point=[&](float u,float v){
   float s=2*u-1;
   float arc=1-s*s;
   float bevel=1-(.075f+.041f*i+.039f*blast)*sinf(pi*v);
   V top=b.peak(s*b.cloth*bevel);
   float slim=step(3.02f,4.58f,t)*step(7.94f,6.61f,t);
   float tension=slim*(1+.27f*blast)*sinf(pi*v);
   top+=b.wind*(2.81f*slim*s+.83f*blast)*v;
   V foot=b.clew(s*bevel);
   float tie=fract(u*8);
   float sag=1.1f*sqrt(4*tie*(1-tie))*fourth(1-v);
   float hem=sq(v)*(arc-.15f*sin(pi*u))*b.arching;
   float billow=sinf(pi*v)*b.puff*(1+.26f*arc+.19f*blast);
   float gust=pressure*sin(8*u+3.1f*v+sway)+.38f*sin(17*u+7.4f*v-sway*.73f);
   float gather=sin(2*pi*(u*12+.163f*v*sin(5*u+sway)));
   float furrow=sin(17.6f*u+9.1f*v-.82f*sway+.57f*gather);
   float crease=.32f*gather+.17f*sin(117*u-1.5f*v+sway)+.74f*furrow*sinf(pi*v);
   float pulse=billow+crease*(.34f+.7f*v)+gust*(.35f+2.65f*v)+2.91f*arc*v;
   float drag=1.57f*gust*v+.39f*sin(37*u+sway)*v+1.07f*furrow*v;
   V sweep=b.wind*(2.27f*tension+1.47f*sinf(pi*v)*arc*blast);
   return mix(top,foot,v)+b.wind*pulse+sweep+b.up*(hem-sag+drag+1.56f*tension*s);
  };
  Kind cloth=(i==1)?tarnished:standard;
  float tone=i==0?1.f:i==1?1.19f:mix(1.17f,.8f,lifted);
  patch(72,31,Paint(cloth,tone,release),[&](float u,float v,float&,float&){return point(u,v);});
  for(float u:{0.f,1.f}){
   V old=point(u,0);
   for(int k=1;k<=22;k++){
    V p=point(u,k/22.f);spar(old,p,.29f,Paint(cord,.77f),5);old=p;
   }
   float side=2*u-1;
   V ring=point(u,1);
   bead(ring,V(.68f),iron,6);
   if(i==0)wire(ring,hull(.33f*side,-3,side),.28f,3.2f,cord,8);
   if(i==2&&u>0)wire(ring,V(-87,30,2),.36f,2,cord,7);
  }
  for(int j=0;j<=8;j++){
   float u=j*.125f;
   V p=point(u,.02f),q=b.peak((2*u-1)*b.cloth);
   wire(p,q+b.up*.89f,.36f,.42f,cord);
  }
  if(i==0&&sideOn>.05f)wire(b.clew(-1),m(63),.22f,.83f,cord);
 }
 void ratlines(const Mast& m,bool main,float raised,float rig){
  V top=m(raised);
  for(float side:{-1.f,1.f}){
   float s=main?0.f:-.59f;
   float w=main?.191f:.128f;
   V a=hull(s-w,-.31f,side),b=hull(s+w,-.21f,side);
   V c=top+V(-3.3f,0,5.7f*side),d=top+V(3.1f,0,5.7f*side);
   if(main){
    float p=step(6,9,t);
    a=mix(a,V(-16,0,24*side),p);b=mix(b,V(21,0,24*side),p);
   }
   for(int j=0;j<=5;j++){
    float q=j*.2f;
    V p=mix(a,b,q);
    wire(p,mix(c,d,q),.54f*rig,.21f,Paint(cord,.71f),3);
    bead(p,V(1.02f),iron,6);
   }
   for(int k=1;k<=17;k++){
    float u=k/18.f;
    wire(mix(a,c,u),mix(b,d,u),.39f*rig,.18f,Paint(cord,.74f),3);
   }
  }
 }
 void frigate(){
  float f=t*30,turn=comingAbout(),g=step(3.51f,5.68f,t),course=step(6.43f,9.34f,t);
  constexpr float yardarms[][3]={
   {0,180,-12},{15,180,-8},{45,194,-1},{75,199,10},{90,187,14},
   {105,184,5},{120,191,-11},{144,196,-21},{173,194,-14},{190,197,-4},
   {205,203,5},{220,205,2},{236,210,1},{245,207,2},{260,207,7},{275,207,12},
   {292,205,9},{308,206,10},{320,209,12},{335,214,14},{350,219,20},
   {365,224,27},{378,228,31},{390,231,35},{405,237,32},
   {418,242,30},{430,241,26},{441,237,23},{449,235,18}
  };
  auto rake=interpolate(yardarms,f);
  auto local=[&](V v){return boat.toLocal(boat.origin+v);};
  float lean=rake[1]/rake[0];
  Mast fore{{mix(28.f,-1.f,g),0,0},V(0,1,0)+local(V(lean,0,0)),rake[0]};
  Mast aft{{mix(-31.f,-43.f,g),0,0},V(0,1,0)+local(V(lean*.61f,0,0)),mix(174.f,127.f,g)};
  Brace low=setBrace(0),high=setBrace(1),rear=setBrace(2);
  auto makeMast=[&](Mast m,bool main){
   float r=main?2.22f:1.87f;
   float tall=main?m.H-69:m.H-31;
   V a=m(main?-2.f:11.f);
   spar(a,m(m.H),r,Paint(oak,.91f),12,.34f);
   for(float z:{3.f,7.f,m.H-12,m.H-28,tall,tall+4,74.f}){
    float w=2.4f-.87f*z/m.H;
    spar(m(z),m(z+1.53f),w,rail,9);
    spar(m(z+1.11f),m(z+1.61f),w+.1f,filigree,9);
   }
   for(float z:{tall,tall-67}){
    if(z<25)continue;
    V below=m(z),above=m(z+6);
    spar(below-m.axis*1.12f,below,8.72f,Paint(rail,.76f),12);
    for(int j=0;j<7;j++){
     V a=rotY({8.18f,0,0},j*pi*2/7),b=rotY({8.18f,0,0},(j+1)*pi*2/7);
     spar(below+a*.87f,above+a,.91f,Paint(iron,.68f),6);
     spar(above+a,above+b,.92f,rail,6);
    }
   }
   bead(m(m.H),V(main?3.27f:1.88f),Paint(brass,1.14f),10);
   ratlines(m,main,tall,.91f+.39f*course);
  };
  makeMast(fore,true);makeMast(aft,false);
  latine(fore,low,0,g);latine(fore,high,1,g);latine(aft,rear,2,g);
  // Exposed upper courses on the opening rig. Their robes furl toward
  // the centerline while the main sails turn edge-on.
  if(g<.997f){
   float furl=1-g;
   sail(aft,145,51*furl+1,44*furl+1,7,-.031f,8*furl,Paint(tarnished,.93f,g));
   sail(fore,163,27*furl+1,39*furl+1,-7,.035f,5*furl,Paint(tarnished,1.02f,g));
  }
  V boom=boomEnd();
  wire(boom,high.peak(-.87f),.16f,3.9f,cord,10);
  wire(boom,hull(.73f,-6,1),.23f,5.6f,cord,10);
  wire(fore(fore.H),aft(aft.H),.42f,.86f,cord);
  wire(fore(fore.H),hull(-.93f,0,1),.42f,1.37f,cord);
  wire(high.peak(1),rear.peak(-1),.31f,1.27f,cord);
  V pole(-length,25+13*turn,19*turn),end(-91,50+18*turn,23*turn);
  spar(hull(-1,4,0),pole,1.2f,rail);
  spar(pole,end,1.31f,rail,7,.63f);
  wire(end,aft(106),.36f,3.17f,cord);
  wire(end,pole-V(14,7,0),.37f,3.15f,cord);
  flag(end,34-11*turn,16+5*turn,true,false,1.4f,1,unit(end-pole));
  if(g>.005f){
   float reveal=step(5.93f,7.62f,t);
   float hoist=track({{0,43},{8.39f,44},{9.48f,42},{10.2f,46},{11.3f,48},{12.7f,51},{15,60}},t);
   flag(fore(fore.H-7),36*g,17*g,true,false,1.8f,-1,fore.axis);
   flag(fore(fore.H-hoist),40*g,14*g,false,false,2.2f,-1,fore.axis);
   // The fine crescent of a staysail above the bowsprit.
   V upper=high.peak(-.85f)-high.up*(3.1f+3*course);
   V lower=mix(V(53,34,-2),V(40,22,-4),course);
   V tack=mix(V(70,36,0),V(88,38,0),course);
   auto triangle=[&](float a,float v){
    V p=mix(upper,mix(tack,lower,a),v),d=mix(tack,lower,a)-upper;
    float arch=sinf(pi*v);
    float breath=.81f*sinf(9*a+t*3.67f-4.31f*v)+.38f*sinf(17*a-v*6+t*4.51f);
    float ridge=.39f*sinf(46*a+v*1.7f)+.21f*sinf(68*a-1.04f*v);
    V drift=local(V((8.1f-13*a)*arch+breath*v,3.9f*sq(v)*sinf(pi*a)+.76f*breath*v,
                    (13.71f+4.7f*breath)*arch+ridge*v));
    return lower+((p+drift)-lower)*(g*(.38f+.62f*reveal))+d*.002f;
   };
   patch(55,39,Paint(jib,.93f,1),[&](float u,float v,float&,float&){return triangle(u,v);});
   wire(triangle(0,0),tack,.47f,2.4f,cord);
   wire(tack,lower,.36f,3.8f,cord);
   V selvedge=triangle(0,0);
   for(int k=1;k<=17;++k){
    V p=triangle(0,k/17.f);
    spar(selvedge,p,.31f,Paint(cord,.81f),4);
    selvedge=p;
   }
   wire(tack,boom,.34f,4.3f,cord,8);
   wire(tack,hull(.89f,-7,1),.37f,2.13f,cord,8);
   wire(upper,fore(fore.H-45),.38f,.66f,cord);
   V spike=rear.center+local(V(-9,35,0));
   patch(16,15,Paint(jib,.36f),[&](float u,float v,float&,float&){
    V p=mix(spike,mix(rear.peak(-.51f),rear.peak(.8f),u),v);
    return rear.center+g*(p-rear.center)+rear.wind*(3.8f*sinf(pi*u)*v);
   });
   wire(spike,rear.peak(.85f),.46f,.78f,cord);
   wire(spike,fore(fore.H-14),.42f,.77f,cord);
   wire(rear.clew(1),pole,.39f,4.5f,cord);
  }
 }
