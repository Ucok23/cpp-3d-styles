#pragma once
// Inside class Ship. Longitudinal station -1 is the stern, +1 the stem.
// At a deck station, drop is the distance down the side in timber units.
 float blackSheer(float s) const {
  return -10.42f+11.4f*s*s+5.7f*fourth(s)+7.8f*step(.29f,.76f,-s)
       +4.53f*bell((s-.57f)/.24f)-1.14f*bell((s+.82f)/.13f)
       -7.07f*bell((s-.046f)/.52f)-2.82f*bell((s+.53f)/.31f)
       +1.26f*bell((s-.59f)/.28f);
 }
 float blackWidth(float s) const{
  // Finer run to the transom, deep tumblehome at the waist and a full
  // entrance which rolls in toward the cutwater over the last few frames.
  static constexpr float stations[][2]={
   {-1,.344f},{-.895f,.433f},{-.736f,.59f},{-.514f,.743f},
   {-.29f,.742f},{-.10f,.843f},{.061f,.902f},{.29f,.905f},
   {.453f,.888f},{.618f,.814f},{.749f,.728f},{.846f,.609f},
   {.913f,.485f},{.97f,.32f},{.995f,.167f},{1,.031f}};
  return .47f+beam*track(stations,clamp(s,-1,1));
 }
 V blackHull(float s,float drop,float side) const {
  float f=clamp(drop/84.f),run=step(.45f,1,s),aft=step(.58f,1,-s);
  float stem=run*(22*step(7,49,drop)+20*step(47,84,drop));
  float t=step(6,59,drop);
  float x=s*length-stem+aft*16*step(5,57,drop);
  float y=blackSheer(s)-drop-run*t*4.1f;
  float flared=1+(.092f-.034f*aft)*sinf(5.62f*f);
  float bilge=step(91,23-3*sq(s),drop);
  float w=blackWidth(s)*(.064f+.936f*bilge)*flared;
  w*=1-.095f*step(13.f,39.f,drop)*run;
  return {x,y,w*side};
 }
 V blackOutboard(float s,float drop,float side,float out) const{
  V p=blackHull(s,drop,side);
  V along=unit(blackHull(min(1.f,s+.007f),drop,side)-blackHull(max(-1.f,s-.007f),drop,side));
  return p+V(-along.z,0,along.x)*(side*out);
 }
 // A stack of turned sections. The diameter of each bead is independent
 // of the height of its shoulder. Smooth around the grain, crisp at a seat.
 template<size_t N>void blackLathe(V a,V b,float scale,const float (&curve)[N][2],Paint m,int sides=9){
  V axis=b-a;
  float len=mag(axis);if(len<.001f)return;
  V n=axis/len,q=unit(cross(n,fabs(n.z)<.88f?V(0,0,1):V(0,1,0))),r=cross(n,q);
  for(int j=1;j<int(N);++j){
   V x=a+axis*curve[j-1][0],y=a+axis*curve[j][0];
   float bot=curve[j-1][1]*scale,top=curve[j][1]*scale;
   if(bot+top<.0002f)continue;
   float fall=(bot-top)/(len*max(.0001f,curve[j][0]-curve[j-1][0]));
   Vertex prev,last;
   for(int i=0;i<=sides;++i){
    float t=i/float(sides);
    V d=q*cosf(2*pi*t)+r*sinf(2*pi*t);
    V normal=this->N(d+n*fall);
    Vertex lo{P(x+d*bot),normal,t,len*curve[j-1][0]+a.x},
        hi{P(y+d*top),normal,t,len*curve[j][0]+a.x};
    if(i)buf.quad(prev,lo,hi,last,m);
    prev=lo;last=hi;
   }
  }
 }
 void blackWroughtRail(V p,V q,float scale){
  constexpr float turned[][2]={{0,1.21f},{.077f,1.64f},{.156f,1.46f},{.184f,1.11f},
    {.245f,1.24f},{.365f,1.05f},{.543f,.76f},{.67f,.71f},{.728f,.96f},
    {.812f,.77f},{.93f,1.32f},{1,1.4f}};
  blackLathe(p,q,scale,turned,Paint(rail,.96f,newel),8);
 }
 void blackStrakes(float side){
  // Taper the strakes at the bow. Each tongue has a rounded wet shoulder,
  // a darker recess below the next board and staggered scarf joints.
  constexpr float lines[]={.1f,4.87f,10.83f,16.43f,21.8f,28.97f,34.8f,42.2f,49.f,57.1f,66.53f,77.f};
  for(int j=0;j<11;j++){
   float lo=lines[j],hi=lines[j+1];
   int n=6+int(uniform(41+j)*2.f);
   float from=-1;
   for(int span=1;span<=n;span++) {
    int seed=(side<0?478:83)+span*9+103*j;
    float to=span==n?1.f:-1.f+2.f*(span+.49f*(uniform(seed)-.5f))/n;
    float thickness=.46f+.11f*uniform(seed+3),wear=.87f+.17f*uniform(seed+1);
    float bend=uniform(seed+2)*6.28f;
    int pieces=step(.62f,.84f,fabs(from))>.22f||to>.71f?22:13;
    patch(pieces,5,Paint(planking,wear,strakeWood),[&](float u,float v,float&tx,float&ty){
     float s=mix(from,to-.00105f,u),d=mix(lo+.042f,hi-.086f,v);
     float crown=thickness*(.22f+.86f*step(0,.31f,v)*step(1,.73f,v));
     crown+=.069f*sinf(75*s+bend+1.35f*v)+.052f*sinf(133*s+bend+.74f*v);
     crown*=.81f+.19f*(step(0,.15f,u)*step(1,.87f,u));
     tx=s*length+.31f*j;ty=-d;
     return blackOutboard(s,d,side,crown);
    });
    if(from>-.94f&&from<.81f&&j<6){
     V a=blackOutboard(from,lo+.31f,side,.41f),b=blackOutboard(from,hi-.52f,side,.43f);
     spar(a,b,.15f,Paint(oak,.32f,shadowBox),4);
     for(float off:{-1.f,1.f}){
      V p=mix(a,b,off<0?.38f:.73f)+V(off*1.21f,0,side*.13f);
      bead(p,{.29f,.29f,.24f},Paint(iron,.8f,littleStud),4);
     }
    }
    from=to;
   }
  }
 }
 void blackRubbing(float side,float drop,float width,float radius,float outset,Paint coat,float start=-1.f,float end=1.f){
  // A broad flattened moulding follows the actual changing slope of the shell.
  patch(125,10,coat,[&](float u,float v,float&tx,float&ty){
   float s=mix(start,end,u),a=2*pi*v;
   float f=cosf(a),g=sinf(a);
   float h=drop+copysignf(powf(fabs(g),.61f),g)*width;
   float p=outset+radius*copysignf(powf(fabs(f),.58f),f);
   p+=.033f*noise(58*s,v*1.7f);
   tx=s*length;ty=-h;
   return blackOutboard(s,h,side,p);
  });
 }
 void blackPorts(float side){
  // These are the paired dark hinged lids in the film. A few stand off
  // the side on their iron straps. The rest are closed over the gun deck.
  static constexpr float ports[][4]={
   {-.533f,14.13f,5.53f,.31f},{-.361f,14.26f,5.73f,.31f},
   {-.201f,14.24f,5.04f,.38f},{-.139f,14.11f,4.81f,.26f},
   {.059f,14.2f,5.69f,.34f},{.229f,13.56f,5.86f,.37f},
   {-.84f,9.82f,5.3f,.38f}};
  for(int i=0;i<7;i++){
   float s=ports[i][0],mid=ports[i][1],r=ports[i][2]*.5f;
   float lift=ports[i][3]*(side>0?1.f:.67f);
   auto pt=[&](float x,float y,float z){return blackOutboard(s+x/length,mid-y,side,z);};
   float h=2.88f;
   V a=pt(-r,h,.79f),b=pt(r,h,.79f),c=pt(r,-h,.79f),d=pt(-r,-h,.79f);
   quad(a,b,c,d,Paint(iron,.52f,shadowBox));
   V e=pt(-r,h,1.67f),f=pt(r,h,1.67f),g=pt(r,-h,1.06f+lift*3.27f),l=pt(-r,-h,1.06f+lift*3.27f);
   Paint strip(rail,1.09f,oldRail),tar(iron,.63f,darkWood);
   quad(a,e,l,d,tar);quad(b,f,g,c,tar);quad(e,f,g,l,Paint(cabin,.62f,shadowBox));quad(d,c,g,l,tar);
   spar(e,f,.49f,strip,7);spar(l,g,.39f,tar,5);
   spar(e,l,.35f,strip);spar(f,g,.35f,strip);
   V hinge=mix(e,f,.33f);
   V clip=hinge+V(-1.49f,-2.14f,side*2.04f);
   spar(hinge,clip,.36f,strip,5);
   spar(clip,mix(e,l,.49f),.39f,strip,5);
   bead(clip,V(.66f,.67f,.52f),Paint(iron,.73f,oldIron),6);
   wire(hinge+V(0,1.29f,0),pt(-1.77f,-.47f,4.39f),.21f,0,Paint(rope,1.f,oldRail));
   for(float j:{.19f,.81f}){
    V top=mix(e,f,j),base=mix(l,g,j);
    spar(top,mix(top,base,.73f),.36f,Paint(iron,1.18f,oldIron),5,.52f);
    V lip=top+V(0,.41f,side*.15f);
    spar(lip-V(.81f,0,0),lip+V(.81f,0,0),.49f,Paint(iron,1.f,oldIron));
    bead(mix(top,base,.51f)+V(0,0,side*.36f),V(.34f),Paint(brass,.84f,littleStud),5);
   }
   V p=mix(l,g,.5f)+V(0,.63f,side*.21f);
   if(i%3!=0){
    V q=pt(.16f,-.29f,1.84f+lift*4.13f);
    spar(p,q,.79f,Paint(iron,.53f,oldIron),7,.71f);
    bead(q,V(.66f),Paint(iron,.79f,oldIron),6);
   }
  }
 }
 // The stem tapers to a blade below the paired cheeks. Its fixed knife
 // edge is visible in the trough as the ship faces the camera.
 void stem(){
  float tip=length;
  for(float side:{-1.f,1.f}){
   auto blade=[&](float a,float b){
    float d=b*88;
    float reach=13*step(0,12,d)*step(34,11,d)-19*step(15,71,d)*step(105,68,boat.heading/rad);
    float inner=blackHull(.97f,d,0).x-3;
    float outer=tip+2.2f+reach;
    return V(mix(inner,outer,a),blackSheer(1)-d,side*(3.7f-1.35f*a)*(1-.28f*b));
   };
   patch(5,28,Paint(cabin,.59f),[&](float u,float v,float&x,float&y){
    V p=blade(u,v);x=p.x;y=p.y;return p;
   });
   for(int j=1;j<=28;j++){
    V a=blade(1,(j-1)/28.f),b=blade(1,j/28.f);
    spar(a,b,.5f,rail,5);
    if(side>0)quad(a,b,b*V(1,1,-1),a*V(1,1,-1),Paint(oak,.63f));
   }
   V c=blade(.91f,.14f)+V(0,0,side*1.6f);
   bead(c,V(5.2f,3.7f,2.7f),iron,8);
   spar(c,c+V(5.8f,.6f,side*1.5f),1.37f,brass,6,.15f);
   wire(c,blackHull(.75f,-4,side),.55f,8,cord,9);
  }
 }
 // The two walking surfaces are made of individual boards. Curvature
 // comes from both the crown of the deck and the fore-and-aft sheer.
 float deckHeight(float s,float z,bool high)const{
  float crown=1.29f*(1.f-sq(z/41.f));
  if(high)return 5.76f+sq(s)*5.21f+crown;
  return blackSheer(s)-.85f+crown+.81f*step(.28f,.71f,s);
 }
 void blackDeckFloor(float start,float end,int boards,bool high){
  auto deckPoint=[&](float s,float k){
   float z=blackWidth(s)*k;
   return V(s*length,deckHeight(s,z,high),z);
  };
  // Caulking below the joint, visible in the deep bevels.
  patch(54,6,Paint(cabin,.26f,darkWood),[&](float u,float v,float&,float&){
   return deckPoint(mix(start,end,u),v*2-1)-V(0,.43f,0);
  });
  float x0=start;
  for(int i=0;i<boards;i++){
   unsigned seed=137*i+(high?1088:3);
   float gain=.93f+.14f*uniform(seed+3);
   float x1=mix(start,end,(i+1+.14f*(uniform(seed+1)-.5f))/boards);
   if(i+1==boards)x1=end;
   float roll=.043f*(uniform(seed+4)-.5f),bend=.081f*uniform(seed+5);
   patch(13,19,Paint(decking,gain,greyPine),[&](float u,float v,float&ax,float&az){
    float s=mix(x0+.0021f,x1-.00174f,u);
    float k=(2*v-1)*(high?.968f:.997f);
    V p=deckPoint(s,k);
    ax=p.x;az=p.z;
    p.y+=.136f*(1-sq(2*u-1))+.06f*uniform(seed);
    p.y-=.286f*(1-step(0,.085f,u)*step(1,.894f,u));
    p.y+=roll*p.z*.21f+bend*sinf(k*6.87f+seed);
    return p;
   });
   for(float e:{-1.f,1.f}){
    V p=deckPoint(mix(x0,x1,.82f),.876f*e);
    p.y+=.19f;
    bead(p,V(.37f,.17f,.37f),Paint(brass,.84f,oldIron),5);
   }
   x0=x1;
  }
 }
 void companionway(){
  blackDeckFloor(-.993f,-.147f,9,true);
  // An oak edge and three broad treads from the dark quarterdeck into
  // the pale open waist. Tread shadows are cast by the nosing above.
  float s=-.147f,half=blackWidth(s)*.969f;
  for(float side:{-1.f,1.f}){
   V last;
   for(int i=0;i<=29;i++){
    float st=mix(-.981f,s,i/29.f);
    float z=side*blackWidth(st)*.969f;
    V p(st*length,deckHeight(st,z,true),z);
    V lower=blackHull(st,2.1f,.944f*side);
    if(i){
     V low=V(last.x,lower.y,last.z*.955f);
     quad(p,last,low,lower,Paint(cabin,.91f,darkWood));
     spar(p,last,.82f,Paint(rail,1.f,oldRail),6);
     spar(p-V(0,5,0),last-V(0,5,0),.46f,Paint(oak,.66f,wetRub));
    }
    if(i%3==2)spar(lower,p,.66f,Paint(oak,.8f,carvedWood),5);
    last=p;
   }
   // Rope tackle and the shoulder beside the foot of the after shrouds.
   V knee=blackOutboard(-.38f,-.9f,side,1.42f);
   V high=knee+V(-6,10.81f,side*.71f);
   V head=high+V(1.74f,2.68f,side*.57f);
   spar(knee,high,1.21f,Paint(oak,1,carvedWood),8,.62f);
   bead(high,V(1.42f,1.18f,1.45f),Paint(iron,1,oldIron),8);
   bead(head,V(1.23f,1.78f,1.19f),Paint(brass,.8f,oldRail),7);
   for(float x:{-.54f,.54f})wire(high+V(x,0,0),knee+V(x*4,0,side*1.2f),.29f,.83f,Paint(rope,1,gripCord));
   wire(head,blackHull(-.18f,0,side)+V(0,8.4f,0),.23f,2.43f,Paint(cord,.82f,gripCord),10);
   V cap(s*length,5.8f,.98f*half*side);
   block(cap-V(1.54f,10.01f,0),V(3.07f,19.84f,2.81f),Paint(oak,.62f,shadowBox));
   spar(cap,cap+V(6.33f,-9.1f,0),.79f,Paint(rail,.69f,oldRail));
   spar(cap+V(6.33f,-9.1f,0),cap+V(6.33f,-17.59f,0),.82f,Paint(rail,.68f,oldRail));
  }
  block({s*length-.9f,-3.6f,0},{1.94f,21.38f,2*half},Paint(cabin,.61f,shadowBox));
  for(int i=0;i<4;i++){
   V center(s*length+i*2.64f,5.67f-5.11f*i,0);
   float extent=half-.61f*i;
   block(center,{3.1f,.8f,2*extent},Paint(oak,.19f,darkWood));
   block(center+V(.87f,-2.39f,0),{.61f,4.67f,2*extent},Paint(oak,.43f,shadowBox));
   spar(center+V(1.6f,.04f,-extent),center+V(1.6f,.04f,extent), .28f,Paint(oak,.33f,darkWood),6);
  }
 }
 void blackKnees(float side) {
  // The turned rail is taller amidships. Its pace and thickness change
  // from the quarterdeck to the waist, meeting a solid bulwark at the bow.
  static constexpr float marks[]={
    -.991f,-.913f,-.836f,-.764f,-.69f,-.611f,-.527f,-.447f,-.367f,-.284f,-.187f,
    -.069f,.044f,.132f,.216f,.308f,.389f,.468f,.526f};
  auto foot=[&](float s){return blackOutboard(s,-.62f,side,.18f);};
  auto top=[&](float s){
   float dip=1.26f*bell((s-.025f)/.218f)+.64f*bell((s-.314f)/.091f);
    float sat=.21f*sinf(32*s)+.19f*sinf(50*s+1.1f);
    return foot(s)+V(.94f*s,10.51f+1.65f*bell((s-.22f)/.27f)-2.14f*step(-.41f,-.54f,s)-dip+sat,-.49f*side);
  };
  for(int j=1;j<int(std::size(marks));++j){
   float st=marks[j];
   V begin=foot(st),end=top(st);
   V last=top(marks[j-1]);
   if(st<-.20f){
    V a=foot(marks[j-1]),b=begin;
    if(st>-.51f||st<-.75f)quad(a,b,end,last,Paint(cabin,.63f,darkWood));
    else spar(begin,end,.71f,Paint(iron,.68f,oldIron));
    spar(foot(marks[j-1])+V(0,2.1f,0),begin+V(0,2.1f,0),.71f,Paint(rail,.64f,oldRail));
   }
   float size=(st<-.28f?.66f:1.f)*(.93f+.1f*uniform(103+j));
   if(j==10||j==18||j==2){
    V middle=(begin+end)*.5f;
    block(middle,V(3.92f,end.y-begin.y,3.76f),Paint(oak,.84f,darkWood));
    bead(end+V(0,.61f,0),V(2.16f,1.62f,2.09f),Paint(iron,.86f,oldRail),9);
   }else blackWroughtRail(begin,end,1.33f*size);
   for(int h=1;h<=4;h++){
    V p=top(mix(marks[j-1],st,h*.25f));
    spar(last,p,1.49f,Paint(rail,st<-.25f?1.08f:1.31f,oldRail),9);
    if(h==4&&j%4==0){
      V d=unit(p-last)*.91f;
      spar(p-d,p+d,1.71f,Paint(oak,.73f,wornLacquer),10);
      bead(p+V(0,1.53f,0),V(.52f,.32f,.47f),Paint(brass,.78f,littleStud),6);
    }
    spar(last+V(0,-.95f,side*.23f),p+V(0,-.95f,side*.23f),1.16f,Paint(rail,.78f,darkWood),6);
    last=p;
   }
  }
 }
 void blackPinrail(float side){
  // A low, opaque headrail under three small rigging pins, with curved
  // metal rings, futtock hooks and the rack just aft of the bowsprit.
  auto bulwark=[&](float s,float u){
   V p=blackHull(s,0,side);
   p.z*=1.f-.031f*u;
   p.y+=(11.07f-2.41f*step(.81f,1.f,s))*u;
   return p;
  };
  patch(47,7,Paint(cabin,.71f,sternTar),[&](float u,float v,float&x,float&y){
   V p=bulwark(mix(.511f,1.f,u),v);
   x=p.x;y=p.y;return p;
  });
  V prev,l;
  for(int i=0;i<=28;i++){
   float s=mix(.521f,1.f,i/28.f);
   V a=bulwark(s,1.f),b=bulwark(s,.16f);
   if(i)spar(prev,a,.88f,Paint(rail,.88f,oldRail),7);
   if(i)spar(l,b, .58f,Paint(rail,.84f,wetRub),6);
   if(i>=11&&i%2==1)spar(b,a,.48f,Paint(rail,.67f,darkWood),5);
   prev=a;l=b;
  }
  for(int j=0;j<4;++j){
   V a=blackOutboard(.572f+.115f*j,8.65f,side,.94f);
   V b=blackOutboard(.572f+.115f*j,8.65f,side,1.41f);
   for(int i=0;i<10;++i){
    float u=i*.62831853f,v=u+.62831853f;
    spar(b+V(2.16f*cosf(u),1.78f*sinf(u),0),b+V(2.16f*cosf(v),1.78f*sinf(v),0),.35f,Paint(iron,.9f,oldRail),5);
   }
   bead(a,{1.52f,1.08f,1.03f},Paint(iron,.54f,oldIron),6);
  }
  for(int j=0;j<7;j++){
   V a=bulwark(.73f+j*.031f,.24f)+V(0,0,.77f*side);
   V b=a+V(3,0,-side);
   wire(a,b,.41f,-1,Paint(rail,.87f,gripCord),4);
   bead(a+V(0,1.25f,0),V(.79f,1.17f,.62f),Paint(brass,.46f,littleStud),7);
  }
  V drum=bulwark(.538f,1)+V(0,.32f,side*.7f);
  constexpr float turning[][2]={{0,2.71f},{.15f,4.28f},{.29f,4.67f},{.75f,4.27f},{.81f,5.f},{.88f,5.03f},{.98f,5.67f},{1,0}};
  blackLathe(drum-V(0,13.4f,0),drum,1.09f,turning,Paint(iron,.95f,oldRail),17);
  for(int j=-1;j<=1;j++){
   V pin=drum+V(3.86f*j,.32f,.7f*j);
   V p=pin+V(0,4.57f+.89f*j,0);
   spar(pin,p,.59f,Paint(iron,1.04f,oldIron),6);
    bead(pin,V(.94f,.9f,.82f),Paint(iron,.97f,oldRail),6);
   bead(p,V(.79f),Paint(brass,.91f,burnished),8);
   V q=drum+V(3.37f,13.42f,.53f);
   wire(p,q,.28f,1.4f,Paint(cord,.91f,gripCord),5);
   wire(q,blackHull(.325f,-10,side),.28f,1.17f,Paint(cord,.9f,gripCord),7);
   wire(q,V(31+j*4,0,side*18),.34f,1.1f+.45f*j,Paint(cord,.8f,gripCord),5);
   if(!j)bead(q,V(.89f,1.42f,1.35f),Paint(brass,.87f,burnished),8);
  }
  wire(drum+V(0,4,0),V(length+26,30,0),.42f,4,Paint(cord,1,gripCord));
 }
 void blackTackle(float side){
   // A gun tackle, sheave and lashing at each staysail. The smaller
   // blocks ride the rope and stay aligned with the run of the fall.
   auto blockEye=[&](V a,V b,V center,float scale){
      V axis=unit(b-a),perp=unit(cross({0,0,1},axis));
      constexpr float turned[][2]={{0,.23f},{.12f,.74f},{.31f,1.16f},{.63f,1.14f},
      {.8f,.8f},{.91f,.62f},{1,.25f}};
      blackLathe(center-axis*(1.77f*scale),center+axis*(1.77f*scale),scale,turned,
                 Paint(oak,.9f,carvedWood),9);
      chainEye(center,axis*(1.73f*scale),perp*(1.32f*scale),.26f*scale,Paint(iron,.91f,oldIron),9);
      V stud=center+V(0,0,.93f*scale*side);
      bead(stud,V(.59f,.59f,.43f)*scale,Paint(iron,.92f,burnished),7);
   };
   V base=blackHull(-.412f,-8,side),tail=blackHull(-.674f,-8,side);
   V lead=base+V(-3.12f,6.7f,2.39f*side),tailHigh=tail+V(0,6.75f,0);
   spar(base,lead,1.06f,Paint(rail,.74f,oldRail),7);
   spar(lead,tailHigh,1.17f,Paint(rail,1.08f,oldRail),7);
   V jack=base+V(4.71f,2.59f,3.27f*side);
   V sheave=jack+V(-.94f,9.63f,-2.17f*side);
   V pulley=jack+V(8.17f,4.41f,.22f*side);
   for(float q:{-.61f,.59f}){
    V first=jack+V(q,0,0);
    V crown=sheave+V(q,0,0);
    V second=pulley+V(q,0,0);
    wire(first,crown,.34f,.29f,Paint(rope,.92f,gripCord),5);
    wire(crown,second,.27f,.58f,Paint(rope,.87f,gripCord),5);
    wire(second,base,.33f,.79f,Paint(rope,.96f,gripCord),5);
   }
   for(int i=0;i<4;i++){
    V a=blackOutboard(-.512f+i*.047f,-3.76f,side,2.22f);
    V b=lead+V(1.28f*i,1,side*1.14f);
    spar(a,b,.53f,Paint(rope,.81f,gripCord),5);
    blockEye(a,b,mix(a,b,.44f),1.29f-.11f*i);
    V c=a+V(-1.54f,-3.61f,-.27f*side);
    wire(a,c,.51f,.41f,Paint(iron,.92f,oldIron),5);
    bead(c,V(1.28f,.71f,1.26f),Paint(iron,.78f,oldIron),8);
   }
   blockEye(jack,sheave,jack,1.24f);
   blockEye(jack,sheave,sheave,.97f);
   blockEye(sheave,pulley,pulley,.83f);
   wire(lead,sheave,.36f,1.62f,Paint(rope,.88f,gripCord),9);
   V stay(-50,66,5.67f*side);
   wire(sheave,stay,.42f,1.02f,Paint(rope,.82f,gripCord),9);
   // A pair of chainplates at the joint between low rail and forecastle.
   V pt=blackOutboard(.505f,1.34f,side,2.18f);
   V upper=pt+V(0,8.3f,.71f*side);
   V lower=blackOutboard(.442f,13.21f,side,1.85f);
   for(float q:{-.41f,.62f}){
     V delta(2.67f*q,0,0);
     spar(pt+delta,lower+delta,1.02f,Paint(rail,.71f,wetRub),7,.68f);
     spar(pt+delta,upper+delta,.81f,Paint(rail,.8f,oldIron),6);
     bead(lower+delta,V(1.27f,.95f,.71f),Paint(oak,.65f,darkWood),7);
     wire(lower+delta,blackOutboard(.409f,10.31f,side,1.9f)+delta,.36f,.71f,Paint(rail,.71f,gripCord),4);
     chainEye(upper+delta,{1.17f,0,0},{0,1.74f,0},.48f,Paint(iron,.76f,oldIron),11);
   }
   V plate=blackOutboard(.441f,1.67f,side,1.93f);
   wire(upper,plate,.72f,1.35f,Paint(oak,.87f,gripCord),6);
   // Horizontal headsail stay parts are tied off at a ring on the deck.
   for(int j=0;j<3;j++){
    float x=41.8f+j*5.27f,z=side*(21.1f+j*5.03f);
    V eye(x,deckHeight(x/length,z,false)-.28f,z);
    V b=eye+V(0,7.8f+.63f*j,0);
    V c=V(21.1f+1.04f*j,46.7f-4.2f*j,side*1.67f);
    spar(eye,b,.47f,Paint(iron,.98f,oldIron),6);
    wire(b,c,.36f,1.16f+.31f*j,Paint(rope,.84f,gripCord),5);
    wire(b,upper,.37f,2.31f,Paint(rope,.95f,gripCord),6);
    blockEye(eye,b,b,1.02f);
    blockEye(b,c,mix(b,c,.29f),.81f);
   }
 }
 void blackCastle() {
  for(float side:{-1.f,1.f}){
   patch(98,25,Paint(planking,.48f,sternTar),[&](float u,float v,float&x,float&y){
    V p=blackHull(u*2-1,87*v,side);x=p.x;y=-87*v;return p;
   });
   blackStrakes(side);
   blackRubbing(side,-.14f,.6f,1.37f,.18f,Paint(rail,.82f,oldRail));
   blackRubbing(side,1.08f,.48f,1.04f,.79f,Paint(brass,.74f,plankLip));
   blackRubbing(side,10.86f,.86f,.76f,.73f,Paint(rail,.89f,oldRail));
   blackRubbing(side,20.39f,.42f,.89f,.94f,Paint(rail,.64f,wetRub));
   blackRubbing(side,29.19f,.91f,1.05f,.88f,Paint(oak,.52f,wetRub));
   blackRubbing(side,43.28f,.31f,.56f,.62f,Paint(rail,.47f,plankLip));
   blackPorts(side);
   blackKnees(side);
   blackPinrail(side);
   blackTackle(side);
  }
  blackDeckFloor(-.337f,.999f,15,false);
  companionway();
  for(float s:{-1.f,1.f}){
   patch(7,22,Paint(cabin,.82f,sternTar),[&](float u,float v,float&x,float&y){
    V p=blackHull(s,86*v,2*u-1);x=p.z;y=p.y;return p;
   });
   V a=blackHull(s,0,0);
   for(int i=1;i<=15;i++){
    V b=blackHull(s,5.53f*i,0);
    spar(a,b,s>0?2.65f:2,Paint(oak,.71f,darkWood),7);a=b;
   }
  }
  for(float d:{.1f,2.f,8.f,18.f,26.f,36.f})spar(blackHull(-1,d,-1),blackHull(-1,d,1),.88f,Paint(oak,.68f,oldRail));
  for(int i=-3;i<=3;i++){
   V a=blackHull(-1,0,i/3.f);
   spar(a,a+V(0,8,0),.73f,Paint(iron,.89f,oldIron));
  }
  spar(blackHull(-1,0,1)+V(0,8,0),blackHull(-1,0,-1)+V(0,8,0),1,Paint(oak,.73f,oldRail));
  stem();
  // Coaming and scuttle with the curved iron lid visible over the bow.
  V hatch(81,deckHeight(.736f,0,false),0);
  for(int i=0;i<2;i++){
   patch(14,5,Paint(decking,.83f,greyPine),[&](float u,float v,float&x,float&y){
    V p=hatch+V(11*(u*2-1),.74f+2.81f*sinf(u*pi),18*(v-1+i));
    x=p.x;y=p.z;return p;
   });
  }
  for(float z:{-18.f,0.f,18.f}){
   V last=hatch+V(-11,.7f,z);
   for(int k=1;k<=14;k++){
    float u=k/14.f;
    V a=hatch+V((2*u-1)*11,.79f+2.81f*sinf(pi*u),z);
    spar(last,a,.5f,Paint(iron,.74f,oldIron),6);last=a;
   }
  }
  for(float x:{-11.f,11.f})spar(hatch+V(x,.84f,-18),hatch+V(x,.84f,18),.65f,Paint(rail,.61f,wetRub));
  // Deep mast collars and stays binding the pins to the edge of the well.
  for(float x:{30.f,-50.f}){
   int aft=x<0;
   V heel(x,deckHeight(x/length,0,aft),0);
   constexpr float collar[][2]={{0,6.34f},{.12f,6.79f},{.22f,6.18f},{.31f,4.28f},{.89f,4.14f},{.97f,4.61f},{1,3.22f}};
   blackLathe(heel-V(0,.72f,0),heel+V(0,5,0),1.f,collar,Paint(rail,.66f,oldRail),17);
   if(!aft)for(int i=0;i<4;i++){
    V low=heel+V(5+i*1.31f,.11f,9+3.f*i),high=low+V(0,5.89f,0);
    spar(low,high,.37f,Paint(iron,.81f,oldIron));
    wire(high,heel+V(0,16.f+3*i,0),.21f,1.04f,Paint(cord,.84f,gripCord),5);
    wire(high,heel+V(27.5f,15,28.3f),.24f,5.2f-.25f*i,Paint(cord,.84f,gripCord),9);
   }
  }
   // Raised aft companionway.
   V hut(-71,18.1f,0);
   block(hut,{35.1f,17.5f,43},Paint(cabin,1.2f,carvedWood));
   block(hut-V(0,10,0),{43,3.5f,46},rail);
   block(hut+V(0,8.7f,0),{43,1.8f,47},Paint(rail,.74f,oldRail));
   block(hut+V(0,10,0),{38,1.5f,41},Paint(iron,.58f,sternTar));
   for(float e:{-1.f,1.f}){
    spar(hut+V(-19,11,e*20),hut+V(19,11,e*20),1.13f,rail);
    spar(hut+V(19*e,11,-20),hut+V(19*e,11,20),1.13f,rail);
    spar(hut+V(19*e,10,-20),hut+V(19*e,10,20),.37f,brass);
   }
   for(float side:{-1.f,1.f}){
    for(int j=0;j<4;j++){
     V p=hut+V(-14+9.f*j,1,side*21.67f);
     block(p,{5.4f,7.3f,.93f},Paint(iron,.66f,shadowBox));
     V trim=p+V(0,0,side*.69f);
     V last;
     for(int k=0;k<=7;k++){
      float a=k*pi/7;
      V l=trim+V(3.1f*cosf(a),3.1f+1.95f*sinf(a),0);
      if(k)spar(last,l,.52f,Paint(oak,1.13f,carvedWood),5);
      last=l;
     }
     spar(trim-V(0,4,0),trim+V(0,3.4f,0),.22f,Paint(brass,.51f,burnished),4);
     spar(trim-V(2.6f,4,0),trim+V(2.6f,-4,0),.63f,rail,6);
     for(float edge:{-1.f,1.f})spar(p+V(edge*3,-4.5f,0),p+V(edge*3,4.5f,0),.50f,brass,5);
    }
    spar(hut+V(-19,6,22*side),hut+V(19,6,22*side),.55f,brass);
    spar(hut+V(-19,-4,22*side),hut+V(19,-4,22*side),.41f,brass);
   }
 }
 V blackBoom()const{return V(length+55,44,0);}
 // A weighted articulated stay at the end of the boom. Integrate at
 // fixed steps from before the start of the take, independent of when
 // or in what order the shutter samples reach the renderer. The top
 // hinge can swing further in the longitudinal direction than across.
 V loweringArm() const {
  static const auto motion=[](){
   constexpr int rate=120;
   std::array<V,16*rate+1> dir;
   float a=.413f,b=0,wa=0,wb=0,h=1.f/rate;
   Pose start(false,0);
   V last=start.vec({156,39,0}),velocity{};
   for(int i=-rate;i<=16*rate;i++){
    float now=max(i,0)*h;
    Pose pose(false,now);
    // Local non-inertial correction from roll and yaw, limited by the
    // travel of the two joints. Omit the camera's motion down the cup.
    V offset=pose.vec({156,39,0});
    offset.y+=.47f*(pose.deck-start.deck);
    V v=(offset-last)/h;
    V accel=(v-velocity)/h;
    last=offset;velocity=v;
    float gravX=dot(pose.X,V(0,-1,0)),gravZ=dot(pose.Z,V(0,-1,0));
    float ax=clamp(-dot(accel,pose.X)/990,-.18f,.18f);
    float az=clamp(-dot(accel,pose.Z)/900,-.19f,.19f);
    float forward=.421f+clamp(gravX*.47f,-.075f,.12f)+ax;
    float thwart=.36f*gravZ+az;
    wa+=h*(43*(forward-a)-4.91f*wa);
    wb+=h*(67*(thwart-b)-5.44f*wb);
    a+=wa*h;b+=wb*h;
    if(i>=0)dir[i]=unit({sinf(a),-cosf(a),sinf(b)});
   }
   return dir;
  }();
  float f=clamp(120*t,0,float(motion.size()-2));
  int i=int(f);
  return unit(mix(motion[i],motion[i+1],f-i));
 }
 void hookCurve(V a,V b,V c,V d,float r0,float r1,Paint finish,int count=9){
   V old=a;
   for(int i=1;i<=count;i++){
    float u=i/float(count),v=1-u;
    V p=a*(v*v*v)+b*(3*u*v*v)+c*(3*u*u*v)+d*(u*u*u);
    float before=mix(r0,r1,(i-1)/float(count)),after=mix(r0,r1,u);
    spar(old,p,before,finish,8,after/before);
    if(i<count)bead(p,V(after),finish,6);
    old=p;
   }
 }
 void chainEye(V p,V a,V b,float r,Paint m,int n=13) {
   V last=p+a;
   for(int i=1;i<=n;i++){
    float angle=2*pi*i/n;
    V next=p+a*cosf(angle)+b*sinf(angle);
    spar(last,next,r,m,6);
    last=next;
   }
 }
 void blackBowsprit(){
   V bow(length-8,blackSheer(1)-2,0),end=blackBoom(),rod=end-bow,axis=unit(rod);
   V perp=V(-axis.y,axis.x,0);
   Paint ironwork(rail,.89f,gunMetal),lead(iron,.74f,oldIron),dark(oak,.77f,darkWood);
   Paint tarred(rope,.83f,gripCord),finish(rail,.74f,wornLacquer);
   static constexpr float boom[][2]={{0,4.51f},{.11f,3.84f},{.28f,3.37f},{.62f,2.79f},{.91f,2.96f},{.98f,3.07f},{1,2.74f},{1,0}};
   blackLathe(bow,end,1,boom,Paint(oak,.87f,carvedWood),17);
   for(float u:{.097f,.238f,.446f,.637f,.867f,.964f}){
    V p=bow+rod*u;
    float radius=5.12f-1.77f*sqrtf(u);
    spar(p-axis*.59f,p+axis*.96f,radius,finish,14);
    spar(p-axis*.61f,p-axis*.38f,radius+.14f,finish,14);
    bead(p+V(0,0,radius),V(.47f,.67f,.33f),Paint(brass,.88f,burnished));
   }
   // The rail bows under the pull of the lower stays. Several turns
   // of thin cord make an eye splice around the dark lacquer.
   auto railPoint=[&](float u){return bow+rod*u+V(0,9.91f-3.06f*sinf(pi*u)+.71f*u,0);};
   V prev=railPoint(-.24f);
   for(int i=1;i<=24;++i){
    float u=-.24f+i*.048f;V p=railPoint(u);
    spar(prev,p,.67f,finish,6);
    prev=p;
   }
   for(float u:{.014f,.121f,.213f,.339f,.498f,.681f,.807f}){
    V a=bow+rod*u,b=railPoint(u);
    float q=sin(u*4);
    spar(a,b,.62f,lead,7,.83f);
    bead(b,V(.94f,.76f,.87f),ironwork);
    bead(a+V(.12f,3.57f,0),V(.97f,1.29f,.85f),finish);
    for(int i=0;i<4;i++){
     V p=b+axis*(.62f*i-.91f);
     spar(p,p+axis*.54f,.93f+.06f*q,tarred,9);
    }
   }
   wire(railPoint(-.24f),blackHull(.575f,-11,1),.54f,1.84f,tarred,9);
   wire(railPoint(-.24f),blackHull(.731f,-10,-1),.44f,1.61f,tarred,9);
   V fulcrum=bow+rod*.878f,dir=loweringArm();
   V ball=fulcrum+dir*28.14f;
   constexpr float neck[][2]={
     {0,1.58f},{.16f,1.36f},{.26f,1.34f},{.28f,1.75f},
     {.31f,2.07f},{.35f,2.17f},{.45f,1.29f},{.57f,1.38f},
     {.65f,1.87f},{.68f,2.48f},{.73f,2.51f},{.81f,2.29f},
     {.89f,3.57f},{.91f,4.45f},{.95f,4.56f},{.97f,3.76f},{1.f,3.57f}};
   blackLathe(fulcrum,fulcrum+dir*21.14f,1,neck,ironwork,14);
   for(float s:{6.12f,13.74f,19.51f})spar(fulcrum+dir*s,fulcrum+dir*(s+.39f),s<19?1.98f:4.68f,finish,14);
   bead(ball,{8.64f,8.13f,8.14f},Paint(anchor,1.01f,ballast),37);
   // The lower cutwater. A pair of curved knees fit into forged shoes
   // on the stem. A shackle and two spurs stand proud of the planking.
   V root=blackHull(1,7,0),knee=root+V(17,-8,0);
   V jaw=V(length+32,3.14f,0);
   V fob=bow+rod*.287f;
   bead(root+V(2.7f,4,0),V(6.7f,8,4.51f),dark,12);
   hookCurve(fob,fob+V(-7,-14,0),root+V(19,4,0),jaw,3.37f,1.34f,Paint(oak,1.f,carvedWood));
   hookCurve(jaw,jaw+V(-3,-.33f,0),knee+V(8,6,0),knee,1.22f,2.44f,dark);
   V toe=knee+V(22,-.31f,0);
   spar(root,knee,5.6f,lead,10,.73f);
   bead(knee,V(5.52f,3.67f,5.11f),dark,11);
   hookCurve(knee,knee+V(10,1,0),toe-V(5,1,0),toe,3.4f,.09f,finish,7);
   for(float side:{-1.f,1.f}){
     V off(0,0,side*3.11f);
     V p=root+V(6,-1,0)+off;
     V q=knee+off;
     spar(p,q,3.72f,dark,11,.76f);
     V axis=unit(q-p);
     spar(q-3*axis,q,3.16f,finish,9,.93f);
     chainEye(p+V(0,1.17f,1.47f*side),axis*4.34f,{1.06f,2.89f,0},.49f,ironwork);
     wire(p,blackHull(.926f,4.f,side),.73f,2.62f,tarred,6);
     wire(fob+off,root+V(14,3,0)+off,.57f,1.44f,lead,7);
   }
   V linkDir=unit(ball-jaw),linkSide=unit(cross(V(0,0,1),linkDir));
   V join=ball-linkDir*8.19f;
   // The leading chain spans the moving distance to the counterweight.
   // The last two links swivel the other way, for a self-aligning join.
   auto chain=[&](float u){
     return mix(jaw,join,u)+V(0,-4*u*(1-u)*(.59f+.69f*dot(dir,V(-1,0,0))),0);
   };
   for(int i=0;i<7;i++){
    float f=(i+.5f)/7;
    float angle=i*1.112f+.54f*dir.z;
    V transverse=linkSide*cosf(angle)+V(0,0,1)*sinf(angle);
    V p=chain(f);
    V d=chain(f+.5f/7)-chain(f-.5f/7);
    chainEye(p,d*.66f,transverse*1.09f,.384f,ironwork,9);
   }
   spar(jaw,chain(.19f),1.17f,ironwork,9,.72f);
   spar(chain(.82f),join,1.17f,ironwork,9,1.18f);
   for(float side:{-1.f,1.f}){
    V start=bow+rod*.64f+V(0,-2.21f,side*1.16f);
    V q=chain(.33f)+V(0,0,side*1.01f);
    V swing=V(1.19f+7*(dir.x-.4f)+side*1.77f,0,dir.z*7);
    hookCurve(start,start+swing+V(0,-8,0),q+swing*1.67f+V(0,8,0),q,.43f,.37f,tarred,8);
    if(side>0)spar(q,q+dir*5.8f,.31f,lead,5,.47f);
   }
   swivel();
 }
 void swivel(){
   // The swivel and its bed sit above a projecting quarter gallery.
   // A cross-key rests on two oak cheeks. The ridged rope breeching
   // braces each cheek, leads down through the slot and ends in a knot.
   V gun(-length-1.2f,33.1f,0),tip(-length-39,58,0),ax=unit(tip-gun);
   Paint polished(rail,1.13f,oldRail),edge(rail,.8f,wetRub);
   Paint stained(oak,1.29f,carvedWood),bronze(brass,.83f,gunMetal);
   auto bed=[&](float s,float side){return V(-123.7f+42.67f*s,20.22f-4.84f*s,side*(12.54f+5.91f*s));};
   for(float side:{-1.f,1.f}){
     for(int i=0;i<=4;i++){
      V last=bed(i*.25f,side);
      if(i)spar(last,bed((i-1)*.25f,side),1.37f,polished,8);
      spar(last,last-V(0,3.3f,0),.84f,edge,7);
     }
     spar(bed(.89f,side),blackHull(-.75f,1,side),1.52f,stained);
     spar(bed(.2f,side),blackHull(-.964f,7.8f,side),1.92f,edge);
     V beam1=bed(0,side),beam2=bed(1,side);
     quad(beam1,beam2,beam2-V(0,3,0),beam1-V(0,3,0),stained);
     V pump=bed(.215f,side)+V(0,-6.6f,0);
     bead(pump,V(2.39f,4.68f,2.66f),edge,10);
     spar(bed(.215f,side),pump,1.13f,stained);
     chainEye(pump,{3.31f,0,0},{0,4.39f,0},.46f,bronze);
   }
   for(int j=0;j<6;j++)patch(6,9,Paint(decking,1.11f,greyPine),[&](float u,float v,float&x,float&y){
      V p=bed((j+.03f+.94f*u)/6,2*v-1);
      x=p.x;y=p.z;p.y+=.17f*sinf(u*pi)-.13f*sq(2*v-1);
      return p;
   });
   for(float s:{0.f,.74f,1.f})spar(bed(s,-1),bed(s,1),s==0?1.1f:.74f,polished,8);
   V base=gun-V(0,12,0);
   spar(base-V(0,1.87f,0),base+V(0,2.99f,0),12.81f,edge,24);
   // Longitudinal sections of the cast gun, from the breech button
   // through the reinforcing rings to the bore at the muzzle.
   constexpr float section[][2]={
    {0,0},{.006f,3.1f},{.021f,3.51f},{.05f,3.32f},{.06f,5.93f},
    {.078f,6.92f},{.102f,7.31f},{.113f,7.83f},{.125f,7.91f},
    {.131f,7.49f},{.206f,7.65f},{.257f,7.1f},{.29f,6.31f},
    {.309f,5.97f},{.347f,5.52f},{.371f,4.21f},{.379f,4.47f},
    {.392f,4.41f},{.399f,3.84f},{.752f,3.28f},{.769f,3.52f},{.802f,3.46f},
    {.817f,3.14f},{.94f,2.72f},{.964f,3.07f},{.991f,3.11f},{1,2.79f},{1,0}};
   blackLathe(gun-ax*12,tip,1,section,Paint(iron,1.04f,gunMetal),21);
   spar(tip,tip+ax*.28f,2.11f,Paint(iron,.64f,shadowBox),15);
   bead(tip+ax*.31f,{1.73f,1.77f,1.77f},Paint(iron,.68f,shadowBox),9);
   for(float f:{.097f,.161f,.32f,.45f,.61f,.78f,.94f}){
     float r= f<.25f?7.94f:f<.4f?5.97f:5.57f-2.71f*f;
     V p=mix(gun-ax*12,tip,f);
     spar(p,p+ax*1.07f,r,bronze,14);
   }
   for(float side:{-1.f,1.f}){
    V axle=gun+V(1,-.53f,8.7f*side);
    V plinth=axle-V(0,11,0);
    V bight=axle+V(-7,-7,4*side);
    block(plinth+V(0,2,0),{17.87f,4,4.3f},stained);
    block(plinth+V(.27f,7.32f,0),{13.26f,9.1f,3.08f},stained);
    V last;
    for(int j=0;j<=17;j++){
      float angle=j*pi/17;
      V p=axle+V(6.69f*cosf(angle),5.43f*sinf(angle)+.76f,0);
      if(j){
        V low=V(p.x,plinth.y+10,p.z);
        V floor=V(last.x,low.y,low.z);
        quad(last,p,low,floor,stained);
        spar(last,p,1.72f,stained,7);
        spar(last+V(0,0,side*1.42f),p+V(0,0,side*1.42f),.51f,bronze,6);
      }
      last=p;
    }
    for(float x:{-7.04f,6.99f}){
      V low=plinth+V(x,0,side*.64f);
      spar(low,low+V(0,12.49f,0),1.05f,bronze,7);
      bead(low+V(0,12.4f,0),V(1.04f,1.23f,1.07f),polished,7);
    }
    spar(gun,axle+V(0,0,side*2.65f),1.82f,bronze,11);
    bead(axle+V(0,0,side*1.9f),V(2.39f,2.18f,1.67f),Paint(oak,.81f,carvedWood),10);
    wire(bight,bed(.92f,side),.54f,4.76f,edge,8);
    wire(bight,bight-V(0,2,0),.81f,0,stained);
    chainEye(bight,{1.73f,0,0},{0,2.19f,0},.47f,bronze);
    bead(bight+V(0,-1,0),V(1.43f,1.78f,1.32f),stained,7);
   }
 }
