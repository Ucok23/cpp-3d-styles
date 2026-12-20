#pragma once
#include "alpine.h"
#include "ridge.h"

// The camera tilts only slightly. Build the entire valley once, with an
// overscan around the view, then reproject over the course of the shot.
struct Landscape {
 static constexpr int pad=64, B=W+pad*2, R=H+pad*2;
 static constexpr int AA=2;
 Image view;
 Grid snowZ;
 Image screen;
 Bitmap<float> terrain;
 Rng dice{1093487};
 Landscape(bool blank=false){
  if(blank)return;
  view.resize(B,R);snowZ.resize(B,R);snowZ.fill(10000);
  screen.resize(B*AA,R*AA);
  Timer clock;
  mountains();
  fprintf(stderr,"Range %.2f s\n",clock.elapsed());
  forest();
  fprintf(stderr,"Spruce %.2f s\n",clock.elapsed());
  snowpack();
  fprintf(stderr,"Snow %.2f s\n",clock.elapsed());
  fineDetail();
  resolve();screen.free();
  fprintf(stderr,"Landscape %.2f s\n",clock.elapsed());
 }
 V sky(float x,float y)const{
   float u=x/W,v=y/700;
   V west=lerp(V(2,11,27),V(7,43,81),step(-.02f,.688f,u));
   west=lerp(west,V(66,102,136),step(.57f,1.04f,u));
   V east=lerp(V(6,39,76),V(177,214,244),step(.372f,1.0f,u));
   float dawn=step(.06f,.97f,u);
   V c=lerp(west,east,sat(.62f*v+.79f*v*v));
   c+=V(11,24,34)*(dawn*step(.02f,.98f,v));
   return c;
 }
 // Projected crest survey and eroded depth. The heightfield is represented
 // along the camera rays. Its gradients govern rock and snow exposure.
 float crest(float x) const{
  return lin(x,{{-70,71},{0,102},{26,119},{87,106},{120,94},{151,108},{168,120},{199,111},{224,116},
   {287,121},{301,126},{331,149},{344,166},{390,171},{421,179},{463,197},{482,206},
   {514,235},{548,257},{598,274},{624,292},{642,285},{707,311},{759,358},
   {880,387},{1000,414},{1049,419},{1067,427},{1115,411},{1149,423},
   {1189,487},{1286,541},{1380,604},{1580,582},{2020,500}})
    +2.1f*fb(x*.041f,31.4f,5,.53f)+.58f*ns(x*.31f,20);
 }
 float ledge(float x) const{
  return path(x,{{-120,198},{17,268},{104,292},{165,299},{243,316},{248,287},{322,318},{412,348},{454,356},{466,341},{505,362},
   {615,391},{672,409},{701,401},{858,449},{1098,442},{1190,500},{1268,531},{1984,772}})
    +3.1f*fb(x/28.f,8.9f,4,.54f);
 }
 void mountains(){
    int w=screen.w,h=(780+pad)*AA;
    Grid depth(w,h);
    vector<float> tops(w),base(w);
    for(int i=0;i<w;i++){
      float x=(i+.25f)/AA-pad;
      tops[i]=crest(x);base[i]=ledge(x);
    }
    for(int j=0;j<h;j++){
      float y=(j+.25f)/AA-pad;
      for(int i=0;i<w;i++){
        float x=(i+.25f)/AA-pad;
        if(y>tops[i]-3&&y<base[i]+32&&x<1490.f)
          depth(i,j)=Ridge::altitude(x,y,tops[i],base[i]);
        else depth(i,j)=y<tops[i]?3000.f:2274.f;
      }
    }
    for(int j=0;j<h;j++){
      float y=(j+.25f)/AA-pad;
      for(int i=0;i<w;i++){
        float x=(i+.25f)/AA-pad;
        if(y<tops[i]||x>=1490){screen(i,j)=sky(x,y);continue;}
        if(y>base[i]+192){screen(i,j)=V(87,105,127);continue;}
        float seam=y-base[i]+3.91f*ns(x*.064f,y*.087f,517)+2.1f*ns(x*.316f,y*.235f,132);
        float apron=step(-5.f,4.f,seam);
        V c=0;
        if(apron<1)c=Ridge::surface(depth,i,j,AA,x,y,tops[i],base[i]);
        if(apron>0)c=lerp(c,Ridge::talus(x,y,base[i]),apron);
        screen(i,j)=c;
      }
    }
 }
 // The following splats are simply a raster primitive for very fine needles
 // and grasses. Each star of snow-laden branches grows about a real 3D axis.
 inline void speck(float x,float y,float radius,V color,float alpha=1) {
   float px=(x+pad)*AA,py=(y+pad)*AA,r=radius*AA;
   int ax=max(0,(int)floorf(px-r-.5f)),bx=min(screen.w-1,(int)(px+r+.5f));
   int ay=max(0,(int)floorf(py-r-.5f)),by=min(screen.h-1,(int)(py+r+.5f));
   for(int j=ay;j<=by;j++)for(int i=ax;i<=bx;i++) {
     float f=sat(r+.5f-sqrtf(sq(i-px)+sq(j-py)))*alpha;
     screen(i,j)=lerp(screen(i,j),color,f);
   }
 }
 void stalk(float x0,float y0,float x1,float y1,float r,V c,float a=1) {
   int k=max(1,(int)(max(abs(x1-x0),abs(y1-y0))*AA));
   for(int j=0;j<=k;j++){
    float t=(float)j/k;speck(lerp(x0,x1,t),lerp(y0,y1,t),r*(1-.49f*t),c,a);
   }
 }
 // Snow loads the major boughs but leaves the underside of the sprays
 // dark. Individual secondary tips turn up towards the sky. Whorls grow
 // around the tree in 3D, and are sorted into front and back groups.
 struct Fir {
   float x,y,height,sunlit,mist,width;
   uint32_t seed;
   V base;
   float length;
   array<float,8> through{};
 };
 void lightGrove(vector<Fir>& trees){
   // Transmittance from the sun through the crowns uphill. Work in
   // metres in the plane of the slope. Several heights per trunk retain
   // the dark underside and sunny crown of the same tree.
   vector<int> ordered(trees.size());
   for(unsigned i=0;i<trees.size();i++)ordered[i]=int(i);
   std::sort(ordered.begin(),ordered.end(),[&](int a,int b){return trees[a].base.z<trees[b].base.z;});
   int low=0,high=0;
   for(int i:ordered){
     Fir& target=trees[i];target.through.fill(1.f);
     float distance=target.base.z;
     while(low<int(ordered.size())&&trees[ordered[low]].base.z<distance-9)low++;
     while(high<int(ordered.size())&&trees[ordered[high]].base.z<=distance+22)high++;
     for(int j=low;j<high;j++){
       auto& blocker=trees[ordered[j]];
       V v=blocker.base-target.base;
       float range=(v.x+.15f*v.z)/1.0225f;
       if(range<=.17f||range>61)continue;
       float lateral=abs(v.z-.15f*v.x)*.989f;
       if(lateral>blocker.width*blocker.length*1.53f)continue;
       for(int m=0;m<8;m++){
         float elevation=target.length*(1-m/7.f)+.53f*range-v.y;
         float along=1-elevation/blocker.length;
         if(along<=0||along>1.1f)continue;
         float radius=blocker.length*blocker.width*(.021f+.843f*powf(along,.62f));
         float coverage=step(1.51f,.406f,lateral/(radius+.021f));
         float density=.423f+.368f*step(.0f,.44f,along);
         target.through[m]*=1-coverage*density*step(1.101f,.86f,along);
       }
     }
   }
 }
 void spruce(const Fir& tree){
   float x=tree.x,y=tree.y,height=tree.height,sunlit=tree.sunlit,mist=tree.mist,width=tree.width;
   Rng rng{tree.seed};
   float tilt=rng.signed1()*.113f;
   float branchTilt=rng.signed1()*.217f;
   float lean=rng.between(-.19f,.21f),snowline=rng.between(.041f,.273f);
   float unit=height*.00579f;
   V base=lerp(V(1,5,13),V(36,37,38),sunlit);
   float cold=step(1410.f,1610.f,x);
   base=lerp(base,V(1,6,16),cold);
   V snow=lerp(V(109,144,178),V(258,264,269),sunlit);
   V haze=lerp(V(66,92,122),V(186,195,208),sunlit);
   V bark=lerp(V(39,31,26),V(68,61,55),sunlit);
   V trunk=lerp(bark,haze,mist);
   int levels=int(18+height*.092f+rng.signed1()*7);
   float phi=rng.get()*tau;
   V origin=tree.base;
   float drift=ns(x*.037f,y*.048f,612);
   auto project=[&](V q){V a=origin+q*(tree.length/height);return V(960+focal*a.x/a.z,669-focal*a.y/a.z,a.z);};
   float lengthFactor=rng.between(.693f,1.334f);
   float heightFactor=rng.between(.472f,1.326f);
   float gap=rng.between(.042f,.257f);
   float angleBias=rng.between(.61f,1.446f);
   bool snag=rng.get()<.086f;
   if(snag)lengthFactor*=.582f;
   for(int face:{0,1}){
     if(face)stalk(x,y,x+height*tilt,y-height,max(.25f,.0077f*height),trunk);
     for(int j=0;j<levels;j++){
       float t=(j+rng.get()*.748f)/levels;
       float a0=sat(t)*6.999f;
       float open=lerp(tree.through[int(a0)],tree.through[int(a0)+1],frac(a0));
       float whorl=height*(1-.916f*t+.019f*ns(t*13,x*.39f,961));
       int count=3+int(2*sat(t*3.5f));
       phi+=2.4f;
       float bush=.852f+.257f*ns(13*t,phi*.17f,27);
       for(int k=0;k<count;k++){
         if(rng.get()<gap)continue;
         float a=pi*(float(k)+.49f+rng.signed1()*.47f)/count+(!face?0:pi);
         float side=cosf(a),front=sinf(a);
         float length=height*width*(.039f+.883f*powf(t,.606f))*rng.between(.391f,1.197f)*bush;
         length*=lengthFactor*(1+side*lean);
         float weight=rng.between(.439f,1.387f)*heightFactor*(1+.316f*drift);
         float lateral=rng.signed1()*.17f;
         float snowLoad=.089f+.412f*sunlit+.419f*side+.569f*rng.get()+.187f*(1-t);
         snowLoad+=.195f*ns(t*9,x)+.291f*ns(t*17,k*2.61f);
         if(!face)snowLoad*=.689f;
         if(snag)snowLoad*=.56f;
         snowLoad=sat(snowLoad*step(.86f,.27f,t)*.43f+.57f*snowLoad);
         float lower=step(snowline,.951f,t)*(.661f+.271f*ns(x*.134f,t*4,15));
         float foot=step(.736f,.99f,t);
         float exposure=sat(open+.292f*side+.204f*ns(x*.058f,t*4.427f,617));
         snowLoad*=1-lower*(.153f+.371f*cold);
         snowLoad*=1-foot*(.036f+.241f*cold);
         float depthFog=mist*(1-.582f*lower);
         V needleHue=base*(.827f+.217f*exposure);
         V frost=lerp(snow,V(89,112,141),(.674f-.214f*cold)*(1-exposure));
         frost+=V(18,19,20)*(sunlit*.81f+.19f)*exposure*step(.81f,.22f,t);
         V dark=lerp(needleHue,haze,depthFog);
         dark+=V(8,13,17)*cold*(1-.91f*lower);
         V light=lerp(lerp(needleHue,frost,snowLoad),haze,depthFog);
         V root(tilt*whorl,whorl,0);
         V b=project(root);
         int parts=3+int(length*.32f);
         float curvature=angleBias*rng.between(.691f,1.17f);
         float mass=max(.19f,unit*rng.between(.69f,1.286f))*(.347f+.653f*step(0.f,.326f,t));
         for(int i=1;i<=parts;i++){
           float v=float(i)/parts;
           float sag=weight*v*(1.461f-.613f*v)+branchTilt*side*v-.086f*v*v*v*v;
           V branch=root+length*V(side*v+lateral*v*v,-sag,front*v);
           V tip=project(branch);
           float bundle=.79f+.58f*step(-.373f,.416f,ns(t*32+side*.82f,x*.41f+v,535));
           float r=mass*(1-.427f*v)*rng.between(.717f,1.16f)*bundle;
           stalk(b.x,b.y,tip.x,tip.y,r*.76f,dark,.91f);
           float needle=height*.0246f*rng.between(.312f,.77f)*curvature;
           V flake=branch+V(side*needle*.716f,-needle,needle*front*.4f);
           V point=project(flake);
           stalk(tip.x,tip.y,point.x,point.y,r*.614f,dark,.791f);
           speck(tip.x,tip.y+r,r*1.161f,dark,.761f);
           float spread=rng.signed1()*r*1.791f;
           speck(tip.x+spread,tip.y+r*2.097f,r*1.15f,dark,.722f);
           if(rng.get()>.139f){
             float coverage=rng.between(.684f,1.348f);
             V value=lerp(dark,light,coverage);
             speck(tip.x,tip.y-.139f*r,r*1.439f,value,.943f);
             if(snowLoad>.73f&&bundle>1.122f)stalk(b.x,b.y-r*.287f,tip.x,tip.y-r*.334f,r*1.063f,value,.869f);
             speck(tip.x+spread,tip.y-r*.451f,r*1.063f,light,.934f);
             if(length>4.4f){
               float lift=rng.between(.135f,.761f);
               V spray=project(branch+V(needle*side*.347f+rng.signed1()*r,needle*lift,-r));
               stalk(tip.x,tip.y,spray.x,spray.y,r*.805f,value,.89f);
               speck(spray.x,spray.y,r*.63f,light,.91f);
             }
           }
           b=tip;
         }
       }
     }
   }
 }
 float timber(float x) const{
    return path(x,{{-65,399},{0,414},{184,426},{319,439},{498,468},{682,497},{831,532},
       {990,521},{1150,527},{1260,579},{1402,554},{1510,539},{1566,506},{1634,486},{1740,470},{1837,451},{1935,443},{2006,420}})
       +6.8f*ns(x/49,12)+4.9f*ns(x/13,21);
 }
 void forest(){
   // Dense, younger trees occupy the distant slope. It is visible
   // between the taller trunks that stand in the basin below.
   vector<Fir> trees;trees.reserve(8400);
   for(int j=0;j<23;j++){
     float layer=max(0.f,(j-5)/17.f);
     for(float x=-71;x<W+74;){
       float right=step(723.f,1240.f,x);
       float z=timber(x);
       float first=lerp(57.f+.007f*x,(719-z)*.692f,right);
       float last=lerp(137.f+17*gauss((x-91)/247),(719-z)*.83f,right);
       float rise=step(0.f,.93f,layer);
       float front=step(.51f,1.f,layer);
       float ht=lerp(first,last,rise)*dice.between(.436f,1.443f);
       float base=lerp(z+first,744.f,layer)+dice.signed1()*(6+19*layer);
       float border=(11+22*right)*dice.signed1()+ns(x*.026f,4)*8+4.f*(1-right);
       if(j<8)ht+=11;
       ht=min(ht,base-z+border);
       if(x>980&&x<1160&&j<8)ht+=67*gauss((x-1078)/22)+49*gauss((x-1132)/12);
       float grove=.52f*ns(x*.031f,layer*5.f)+.61f*ns(x*.0096f,layer*2.6f,48);
       float shade=step(.14f,.87f,front)*(.41f+.43f*grove);
       float mist=lerp(.504f,.027f,rise)*(.813f+.271f*grove);
       mist+=step(89.f,353.f,x)*(1-right)*(.043f+.184f*step(1.f,.29f,layer));
       float sunlight=clip((1-right)*(1.17f+.368f*grove+dice.signed1()*.221f)+.161f*right,.012f,1.f);
       sunlight*=1-.146f*shade-.143f*front*gauss((x-94)/112);
       float gapShade=step(.573f,.92f,layer)*step(-.41f,.36f,ns(x*.0143f,17.1f,52));
       sunlight*=1-.289f*gapShade;
       float canopyGap=step(.41f,.89f,layer)*(.46f+.411f*grove)*step(234.f,30.f,x);
       sunlight*=1-.317f*canopyGap;
       mist*=1-.21f*step(-.17f,.41f,grove);
       if(j==0){
         V ramp=lerp(V(41,65,88),V(103,113,121),sunlight);
         for(int y=int((z+52+9*ns(x*.17f,13)+pad)*AA);y<(764+pad)*AA;y++)
          for(int i=max(0,int((x-10+pad)*AA));i<min(screen.w,int((x+10+pad)*AA));i++)screen(i,y)=ramp;
       }
       float thickness=lerp(.201f,.249f,right)*dice.between(.628f,1.449f);
       if(j<5){
          ht*=.536f; base=z+ht+dice.between(-7.f,15.f)+j*3.4f;
          thickness*=1.32f; mist*=.65f;sunlight*=.842f;
       }
       if(ht>8){
         uint32_t seed=dice.gen();
         float range=lerp(1005.f,288.f,(j+.45f)/23.f)+19.f*(unit(mixbits(seed))-.5f);
         V root((x-960)*range/focal,(669-base)*range/focal,range);
         trees.push_back({x,base,ht,sunlight,sat(mist),thickness,seed,root,ht*range/focal});
       }
       x+=max(2.1f,ht*dice.between(.078f,.186f));
     }
   }
   // Older spires stand apart from the tight distant growth. A few
   // favour the sunward slope. A sheltered pocket holds its first snow.
   struct Group {float x,top,height,width,exposure,lean;};
   constexpr Group groups[]={
      {2,477,256,.143f,.73f,1.f},{96,516,239,.149f,.29f,.67f},
      {173,488,261,.135f,.982f,.23f},{215,537,211,.149f,.976f,.47f},
      {296,517,223,.141f,.411f,.44f},{318,579,161,.169f,.866f,.38f},
      {347,537,216,.135f,.947f,.93f},{397,543,206,.119f,.882f,.69f},
      {517,563,188,.137f,.176f,.91f},{579,557,197,.139f,.191f,.49f},
      {638,574,179,.131f,.259f,.51f},{1652,496,239,.209f,.09f,.33f}
   };
   for(auto& g:groups){
      float y=g.top+g.height,range=237.f+49.f*g.lean;
      V base((g.x-960)*range/focal,(669-y)*range/focal,range);
      trees.push_back({g.x,y,g.height,g.exposure,.029f,g.width,mixbits(1423+uint32_t(g.x)),base,g.height*range/focal});
   }
   lightGrove(trees);
   for(auto& tree:trees)spruce(tree);
 }
 float snowClumps(float x,float z,float s)const{
   // Rounded volumes deposited onto the underlying wind-carved packed layer.
   x=x/s;z=z/s;
   int i=int(floorf(x)),j=int(floorf(z));
   float elevation=0;
   for(int b=j-1;b<=j+1;b++)for(int a=i-1;a<=i+1;a++){
     float dx=x-(a+.5f+.82f*(rand2(a,b,960)-.5f));
     float dz=z-(b+.5f+.72f*(rand2(a,b,312)-.5f));
     float h=rand2(a,b,73)-.493f;
     float r2=sq(.394f+.393f*rand2(a,b,501));
     float d=dx*dx+dz*dz;
     if(d<r2)elevation=max(elevation,(.583f*h+.461f*sqrtf(r2-d))*step(0,.632f,1-d/r2));
   }
   return (elevation-.128f)*s;
 }
 float snowHeight(float x,float z)const{
   // A drift builds along the east bank. Higher particles clump and form
   // small overhangs, whereas the open snow is densely packed and rippled.
   float rise=step(2.177f,7.247f,x-.118f*(z-13)+.132f*ns(x*.73f,z*.47f));
   float low=ns(x*1.67f,z*1.13f,113);
   float eddy=ns(x*4.69f,z*4.43f,24);
   float f=ns(x*22.6f,z*18.4f);
   float powder=ns(x*52,z*49,3);
   float drift=(1.312f*rise+.206f*step(4.91f,7.63f,x))*step(51.f,19.f,z)+.027f*ns(x*.76f,z*.56f);
   float shelf=.034f*ns(x*.327f,z*.276f,147)+.047f*rise*ns(x*1.61f,z*1.44f,331);
   float front=step(69.f,16.f,z);
   float bank=step(1.73f,4.12f,x+.113f*low);
   float crosswind=.019f*ns(x*2.71f,z*3.46f,27)+.017f*ns(x*8.16f,z*7.97f,43);
   float crystals=.0072f*f+.0037f*powder+.0017f*ns(x*116,z*76,12);
   float buckled=.546f*snowClumps(x+.057f*low,z,.203f)+.471f*snowClumps(x,z,.107f);
   float boulders=0;
   if(bank>0&&z<31){
     float slabs=.197f+.164f*step(-.39f,.56f,eddy)+.112f*low;
     boulders=slabs*snowClumps(x,z,.319f)+.034f*ns(x*3.7f,z*4.9f,941);
     boulders+=.336f*snowClumps(x+.036f*low,z+.013f*f,.063f);
     boulders+=.027f*ns(x*7.f+.474f*eddy,z*4.12f,27);
   }
   // Compression varies with wind loading. Old deep impressions collect
   // rounded clods at the upwind lip. The crust between them stays smooth.
   float hard=step(-.31f,.46f,ns(x*1.136f,z*.732f,149)+.19f*low);
   float crust=.441f+.469f*hard+.19f*bank;
   float pack=shelf+.022f*low+.032f*eddy+crust*(crosswind+.72f*crystals);
   float field=pack+buckled*(.378f+.211f*low+.222f*hard+.649f*bank)+.667f*bank*boulders*step(31.f,27.f,z);
   if(z<39.f) {
     float ruts=step(38.8f,26.f,z);
     float w=x+.086f*ns(x*.68f,z*.413f,232)+.049f*low+.024f*eddy;
     float trail=w+.229f*(z-17)+.603f;
     float hollow=ns(w*2.11f+.032f*z,z*.851f,531);
     float stamping=step(.157f,.521f,hollow-.174f*low+.081f*f);
     float corridor=step(-1.14f,-2.8f,trail)*step(-8.1f,-5.9f,trail);
     float ridges=.091f*gauss((trail+2.87f)/.281f)+.063f*gauss((trail+4.064f)/.217f)
                  +.093f*gauss((trail+4.65f)/.423f)+.073f*gauss((trail+1.96f)/.289f);
     float lower=.131f*gauss((trail+3.49f)/.411f)+.071f*gauss((trail+4.38f)/.371f);
     float chunks=snowClumps(x+.078f*eddy,z+.051f*low,.362f);
     float humps=.429f*chunks+.046f*ns(x*2.17f,z*2.43f,139);
     float spread=.339f+.236f*corridor+.157f*bank+.186f*hard;
     field+=.341f*ruts*corridor*snowClumps(x+.029f*low,z+.059f*powder,.112f);
     field+=ruts*(.519f*(ridges*(1+.518f*low)-lower)+spread*humps-stamping*(.024f+.046f*corridor));
     if(z>14&&z<18&&x>.34f&&x<2.17f){
       float mound=gauss((x-1.077f)/.181f)*gauss((z-16.17f)/.323f);
       field+=mound*(.079f+.033f*eddy);
     }
   }
   return drift*(.17f+.83f*front)*step(5.9f,8.11f,z)+field*(.217f+.927f*front);
 }
 void snowpack() {
   const int sw=screen.w;
   vector<float> row(sw),prev(sw),prevY(sw),ao(sw),hill(sw),ending(sw),zStart(sw);
   vector<V> prevColor(sw);
   float prevZ=110.f;
   for(int i=0;i<sw;i++){
    float x=(i+.25f)/AA-pad;
    ending[i]=path(x,{{-100,711},{160,708},{600,721},{995,709},{1400,715},{1640,701},{1920,680},{2040,683}})+1.77f*ns(x*.011f,363)+.83f*ns(x*.061f,7)+.559f*ns(x*.196f,174)+.704f*ns(x*.424f,86);
    float m=step(1370.f,1770.f,x);
    ending[i]+=m*(3.66f*ns(x*.025f,21)+2.871f*ns(x*.155f,912));
    ending[i]+=(1-m)*(.947f*ns(x*.112f,19)+1.112f*ns(x*.041f,731))+.457f*ns(x*.381f,84);
    zStart[i]=eye*focal/(ending[i]-669);
    prevY[i]=(ending[i]+pad)*AA;
    prevColor[i]=V(247,250,253);
   }
   // Perspective-adaptive snow displacement mesh sampled along viewing rays.
   // Sweep toward the lens so nearer ridges bury the hollows behind them.
   for(float z=109.9f;z>6.91f;){
     float focalRatio=focal/z,dx=1/(focalRatio*AA),dz=prevZ-z;
     float rough=step(76.f,19.f,z);
     for(int i=0;i<sw;i++){
       float x=(i-AA*(960+pad))*dx;
       row[i]=snowHeight(x,z);
     }
     float rightH=-1,rightWide=-1;
     for(int i=sw-1;i>=0;i--){
       float x=(i-AA*(960+pad))*dx;
       float height=row[i];
       float slope=(row[min(i+1,sw-1)]-row[max(0,i-1)])/(2*dx);
       float slopeZ=(prev[i]-height)/dz-x/z*slope;
       V n=normalized(V(-slope,1,-slopeZ));
       float direct=sat(dot(n,sun));
       rightH=max(height,rightH-dx*.535f);
       rightWide=max(height,rightWide-dx*.236f);
       float shade=step(.001f,.012f,rightH-height),cover=step(.004f,.077f,rightWide-height);
       hill[i]=max(height,hill[i]-dz*.425f);
       float cavity=step(.005f,.082f,hill[i]-height);
       float slopeBias=step(1.304f,3.134f,x);
       float ao=sat(.581f*cover+.561f*cavity)*(1-.029f*slopeBias);
       float reflect=step(-.55f,.7f,n.y-.56f);
       float grit=ns(x*106.21f,z*106.21f,811);
       V dark=V(105,109,116)+V(63)*reflect-V(89,84,76)*ao+V(13,9,8)*slopeBias;
       V lit=V(248,248,249)+V(13)*(direct-.36f)-V(48,45,43)*ao+V(3)*slopeBias;
       float mix=step(.024f,.49f,direct)*(1-.94f*shade);
       mix=lerp(mix,step(-.071f,.439f,direct+.167f*slopeBias)*(1-.792f*shade),.869f*slopeBias);
       V col=lerp(V(244,246,248),lerp(dark,lit,mix),.189f+.827f*rough);
       col+=V(7)*grit*rough;
       if(z>14.f&&z<18.f&&x>.34f&&x<2.17f){
         float roots=gauss((x-1.066f+.021f*grit)/.217f)*gauss((z-16.12f)/.438f);
         col=lerp(col,V(33,28,21),roots*step(.224f,.699f,roots+.59f*shade+.28f*grit));
       }
       float nearY=((eye-height)*focalRatio+669+pad)*AA;
       // Distant section follows broad undulations at the foot of the forest.
       nearY+=step(37.f,87.f,z)*max(0.f,(712-ending[i])*-1.8f);
       if(nearY>(ending[i]+pad)*AA){
          int y0=max(0,(int)ceilf(prevY[i])),y1=min((int)floorf(nearY),screen.h-1);
          for(int y=y0;y<=y1;y++){
            float k=(y-prevY[i])/max(.00001f,nearY-prevY[i]);
            screen(i,y)=lerp(prevColor[i],col,k);
            if((i%AA)==0&&(y%AA)==0)snowZ(i/AA,y/AA)=lerp(prevZ,z,k);
          }
          prevY[i]=nearY;
       }
       prevColor[i]=col;
     }
     std::swap(row,prev);prevZ=z;
     z-=max(.0048f,.000494f*z+.19f*sq(1-rough));
   }
 }
 void fineDetail(){
  auto scrub=[&](int x,int y,int count,float k){
   for(int i=0;i<count;i++){
     float len=dice.between(8,52)*k;
     float ox=x+dice.signed1()*30*k,oy=y+dice.signed1()*7*k;
     float bend=dice.signed1()*24*k;
     V stem=lerp(V(54,49,42),V(143,129,105),dice.get());
     float px=ox,py=oy;
     speck(ox,oy,2.6f*k,stem*.4f,.52f);
     for(int j=1;j<=9;j++){
       float t=j/9.f;
       float xx=ox+t*bend+1.6f*dice.signed1();
       float yy=oy-len*t*(1.53f-.66f*t)+dice.signed1();
       stalk(px,py,xx,yy,k*(.89f-.33f*t),stem,.79f);
       px=xx;py=yy;
     }
     speck(ox,oy-2,2.25f*dice.get(),V(247),.75f);
   }
  };
  // Clumps of older stems survive at the lip of the drift.
  for(int i=0;i<44;i++){
    float x=dice.between(1445,1977);
    float y=path(x,{{1400,715},{1640,701},{1920,680},{2040,683}});
    float e=dice.between(2,11);
    float h=dice.between(1.3f,5.1f);
    V shade=lerp(V(137,150,164),V(228,229,234),dice.get());
    for(int k=0;k<9;k++) {
      float a=dice.signed1();
      float ox=x+a*e,oy=y+(a*a-.56f)*h+dice.signed1()*2;
      float r=dice.between(.382f,1.963f);
      speck(ox,oy,r*1.16f,shade,.92f);
      speck(ox+r*.44f,oy-r*.62f,r,V(251,253,254),.95f);
    }
  }
  scrub(1131,917,63,1.11f);scrub(1000,1025,16,.49f);scrub(1180,964,13,.37f);scrub(499,918,5,.28f);
 }
 void resolve(){
  for(int y=0;y<R;y++)for(int x=0;x<B;x++){
    V c=0;
    for(int j=0;j<AA;j++)for(int i=0;i<AA;i++)c+=screen(x*AA+i,y*AA+j);
    view(x,y)=tone(c/(AA*AA));
  }
  Image tmp(B,R);
  for(int pass=0;pass<2;pass++){
   for(int y=0;y<R;y++){
    float near=step(907.f,1177.f,y-pad);
    float sigma=lerp(.341f,.65f,step(302.f,510.f,y-pad))+1.327f*near;
    int radius=max(1,(int)ceilf(sigma*2.24f));float weights[8],total=0;
    for(int i=0;i<=radius;i++){weights[i]=expf(-.5f*sq(i/sigma));total+=weights[i]*(i?2:1);}
    for(int x=0;x<B;x++){
     V c=0;
     for(int i=-radius;i<=radius;i++)c+=view.bound(x+(pass?0:i),y+(pass?i:0))*weights[abs(i)];
     tmp(x,y)=c/total;
    }
   }
   std::swap(tmp,view);
  }
 }
 void expose(const Camera &c,Image& bg,Grid& z)const{
  if(!view.w){
   bg.fill(V(229,235,243));for(int y=682;y<H;y++)for(int x=0;x<W;x++)bg(x,y)=V(251,252,253);
   return;
  }
  float k=c.frame/300;
  for(int y=0;y<H;y++){
    float h=step(665.f+c.dy,795.f+c.dy,y);
    float high=step(581.f+c.dy,102.f+c.dy,y);
    for(int x=0;x<W;x++){
      float u=x/(float)W;
      float dx=lerp(c.dx-(1-u)*high*12.f*step(.0f,.33f,k)+(u-.5f)*10.f*k,c.shift,h);
      float dy=lerp(c.dy,c.dyPeak,high*(1-u));
      float bx=x-dx+pad,by=y-dy+pad;
      V shift=c.shiftAt(max(6.f,snowZ.interp(bx,by)));
      bx-=shift.x;by-=shift.y;
      bg(x,y)=view.interp(bx,by);z(x,y)=snowZ.interp(bx,by);
    }
  }
 }
};
