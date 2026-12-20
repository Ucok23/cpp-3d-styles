#pragma once
#include "roller.hpp"

// A compact quadratic kernel reconstructs a continuous water-air interface
// from the material points. Surface nets allow the crest to fold over itself
// and to close around pockets of air. The occlusion and whitewater pass read
// the same particle volume, including the water hidden under the surface.
struct FreeSurface {
 const Roller &box;
 int nx,ny,nz,plane;
 using Ink=Roller::Ink;
 float time;
 static constexpr float level=.451f*Roller::density;
 static constexpr uint8_t material=254;
 static constexpr float dither=.71f;
 static void kernel(float d,float* b){
  b[0]=.5f*sq(.5f-d);b[2]=.5f*sq(.5f+d);b[1]=.75f-d*d;
 }
 FreeSurface(Roller &r):box(r),nx(r.nx),ny(r.ny),nz(r.nz),plane(r.plane),time(r.substep*r.dt){
  for(auto& cell:r.cells)std::construct_at(&cell.optical,Ink{});
  for(const auto& f:r.drops){
   V p=box.grid(f.p);
   int i=int(p.x),j=int(p.y),k=int(p.z);
   float a[3],b[3],c[3];
   kernel(p.x-i-.5f,a);kernel(p.y-j-.5f,b);kernel(p.z-k-.5f,c);
   int first=box.address(i-1,j-1,k-1);
   float kinetic=dot(f.v,f.v);
   for(int z=0;z<3;z++)for(int y=0;y<3;y++){
    float g=b[y]*c[z];
    auto* q=r.cells.data()+first+z*plane+y*nx;
    for(int x=0;x<3;x++){
     float w=g*a[x];
     Ink& v=q[x].optical;
     v.density+=w;
     v.air+=w*f.air;
     v.flow+=f.v*w;
     v.energy+=kinetic*w;
     v.agitation+=f.agitation*w;
     v.sheen+=f.sheen*w;
     v.film+=f.film*w;
    }
   }
  }
 }
 inline Ink sample(V coordinate)const{
  Ink result{};
  if(!box.inside(coordinate))return result;
  box.stencil(coordinate,[&](int index,float w){
   const auto& a=box.cells[index].optical;
   result.density+=w*a.density;result.air+=w*a.air;
   result.flow+=a.flow*w;result.energy+=w*a.energy;
   result.sheen+=a.sheen*w;result.agitation+=a.agitation*w;
   result.film+=a.film*w;
  });
  float inv=1.f/max(.002f,result.density);
  result.flow*=inv;result.air*=inv;result.sheen*=inv;result.agitation*=inv;
  result.film*=inv;
  result.energy=sqrtf(max(0.f,result.energy*inv-len2(result.flow)));
  return result;
 }
 inline float opticalDepth(V p,V dir,float far)const{
  float a=0;
  for(int j=0;j<8;j++){
   V q=p+dir*((j+.36f)*far*.125f*box.inv);
   if(!box.inside(q))break;
   int n=box.address(q);
   float den=box.cells[n].optical.density;
   a+=sat((den-.31f)*.45f)+.41f*box.cells[n].optical.air;
  }
  return far*.125f*a;
 }
 struct NetPoint { V vertex,normal; };
 void draw(Buffer& dst,const Camera& cam)const{
  vector<int> map(box.total,-1);
  vector<NetPoint> net;
  net.reserve(size_t(plane)*2);
  const int stride[3]={1,nx,plane};
  auto quad=[&](int n,int b,int c){
   int a=map[n],e=map[n-b],f=map[n-b-c],g=map[n-c];
   if(a<0||e<0||f<0||g<0)return;
   auto tri=[&](int i,int j,int k){
    dst.raster<true>(net[i].vertex,net[j].vertex,net[k].vertex,
                     net[i].normal,net[j].normal,net[k].normal,material);
   };
   tri(a,e,f);tri(a,f,g);
  };
  for(int k=1;k<nz-2;k++)for(int j=2;j<ny-3;j++)for(int i=2;i<nx-3;i++){
   int n=box.address(i,j,k);
   int index[8]={n,n+1,n+nx,n+nx+1,n+plane,n+plane+1,n+plane+nx,n+plane+nx+1};
   float d[8];
   unsigned mask=0;
   for(int r=0;r<8;r++){
    d[r]=box.cells[index[r]].optical.density-level;
    mask|=unsigned(d[r]>=0)<<r;
   }
   if(mask==0||mask==255)continue;
   V center(0),gradient(0);int crossings=0;
   for(int r=0;r<8;r++){
    V corner{float(r&1),float((r>>1)&1),float(r>>2)};
    for(int s=0;s<3;s++){
     if(r&(1<<s))continue;
     int other=r+(1<<s);
     V axis{float(s==0),float(s==1),float(s==2)};
     float g=d[r]-d[other];
     gradient+=axis*g;
     if((d[r]>=0)==(d[other]>=0))continue;
     center+=corner+axis*(d[r]/g);
     ++crossings;
    }
   }
   if(!crossings)continue;
   center=box.at(i,j,k)+center*(box.step/crossings);
   V p=box.world(center);
   if(p.z<-1.94f)continue;
   float shelf=box.forcing[i+j*nx].bed;
   if(shelf>1.94f&&p.z<shelf+.21f&&p.y<146.f)continue;
   V normal=norm(box.world(gradient));
   // Reject bottom voids. A true overturning lip has air above sea level.
   if(p.z<-.51f&&normal.z<-.61f)continue;
   V vertex=cam.project(p);
   map[n]=int(net.size());
   net.push_back({vertex,normal});
   for(int axis=0;axis<3;axis++){
    if((d[0]>=0)!=(d[1<<axis]>=0))quad(n,stride[(axis+1)%3],stride[(axis+2)%3]);
   }
  }
 }
 // Accumulate bubble optical thickness inside the water, even where the
 // surface above is smooth. A shallow foamy skin scatters warm light. Water
 // stained by bubbles at depth returns the deeper blue-green component.
 V entrainment(V q,V normal,V ray)const{
  V inward=norm(norm(ray)*.69f-normal*.42f);
  V step=box.local(inward)*(.36f*box.inv);
  float transmission=1.f,shallow=0,deep=0;
  for(int j=0;j<10;j++){
   q+=step;
   if(!box.inside(q))break;
   const Ink &c=box.cells[box.address(q)].optical;
   float wet=sat(.43f*c.density);
   float bubbles=sat(c.air*.41f);
   float scatter=wet*bubbles*.49f*transmission;
   shallow+=scatter*S(6.f,0.f,j);
   deep+=scatter;
   transmission*=1-.24f*wet-.33f*bubbles;
  }
  return {shallow,deep,transmission};
 }
 V waterlight(V p,V ray,V normal,const Surge& response,V pool)const{
  V local=box.local(p);
  float a=local.x,d=local.y-phaseAt(a,time);
  float life=time-crestTime(a);
  float active=S(.07f,1.41f,life);
  float east=S(145,199,a);
  float charge=pulse(a,129,38)*pulse(time,4.64f,2.19f);
  float fatigue=S(4.81f,7.69f,time);
  float width=gate(a,box.start+8,box.finish-10,7)*gate(d,-12,5.9f,4.41f);
  float cover=width*S(.73f,1.49f,time)*S(-.23f,.61f,life);
  float shelf=S(96,114,p.y);
  cover*=shelf;
  if(cover<.001f)return pool;
  V q=box.grid(local);
  Ink fluid=sample(q);
  V upwind=norm(V(-.57f,.19f,.52f));
  float through=opticalDepth(q,box.local(norm(V(-.91f,.31f,.27f))),4.18f);
  float sky=opticalDepth(q,box.local(upwind),2.64f);
  float transmission=1/(1+sq(.83f*through));
  float horizon=1/(1+sq(.74f*sky));
  float shell=S(-.85f,2.47f,p.z);
  V subsurface=entrainment(q,normal,ray);
  V motion=box.world(fluid.flow);
  V parcel=response.drift.sample(p.x,p.y);
  float x=p.x+parcel.x,y=p.y+parcel.y;
  Foam bubble=foamPattern(x+.57f*p.z,y-.31f*p.z,time*.63f,0);
  float fleck=fb(a*1.41f-time*.77f,d*1.33f+time*1.47f,3);
  float chop=fb(a*.51f-time*.22f,d*.74f+p.z*.28f+time*1.03f,3);
  float spray=sat(fluid.energy*.42f);
  float contact=sat(.83f*fluid.agitation+.46f*fluid.sheen+.21f*spray);
  float frothCover=S(.09f,.65f,fluid.film+.041f*fleck);
  float disruption=sat(fluid.air+.57f*spray+.37f*S(.26f,2.73f,motion.z));
  V n=norm(normal+.21f*V(fleck,bubble.fine,chop));
  V eye=-norm(ray);
  float mu=sat(dot(n,eye));
  float cloud=sat(.47f+.44f*dot(n,upwind)+.45f*horizon);
  float reflect=.023f+.977f*powf(1-mu,5.f);
  V r=n*(2*mu)-eye;
  float sun=powf(sat(dot(r,norm(V(-.93f,-.48f,.33f)))),84.f);
  V azure=mix(V(4,28,49),V(14,139,166),sat(shell*.42f+.65f*transmission*shell));
  azure+=V(11,36,33)*shell*cloud;
  V skylight=mix(V(57,79,96),V(197,215,221),S(-.61f,.73f,r.z));
  azure=mix(azure,skylight,reflect*.72f);
  azure+=V(186,151,105)*sun;
  float roll=bell((d+.23f)/5.41f);
  float aged=S(3.11f,5.67f,life);
  float column=S(-14.f,-5.1f,d)*S(3.3f,-.3f,d);
  float crown=bell((d+1.33f)/5.94f);
  float sub=sat(.63f*subsurface.x+.51f*subsurface.y);
  float froth=sat((.29f+.79f*sub)*(.48f+.37f*aged+.37f*shell+.27f*disruption));
  float neck=S(-17,-7,d)*S(2.19f,-1.24f,d);
  float curls=fb(.24f*(x+.48f*motion.x),.31f*(y-.71f*motion.y),4);
  float tearing=fb(.83f*x+1.11f*curls,1.14f*y+.71f*bubble.white,3);
  float rivulet=a+.27f*d+.81f*chop+1.23f*curls+.091f*fleck;
  float runoff=fb(rivulet*.72f,.09f*d+.21f*time,3);
  float rill=bell(ridges(1.31f*rivulet+.12f*runoff+.49f*curls)*6.79f);
  float splinter=S(-.27f,.59f,bubble.white+.43f*tearing+.31f*fleck+.21f*chop);
  float glisten=S(.12f,.93f,bubble.net+.44f*runoff+.17f*fleck+.19f*tearing);
  float flowShade=.5f+.31f*curls+.27f*fleck;
  float basin=sat(.11f+.49f*aged+.41f*column+.36f*froth+.33f*chop+.61f*curls);
  float lit=sat(.46f+.37f*cloud+.21f*transmission+.19f*shell+.37f*chop);
  V foamHaze=mix(V(64,147,177),V(174,201,224),lit);
  foamHaze+=V(19,15,11)*curls+V(13,11,7)*tearing;
  azure=mix(azure,foamHaze,froth*sat(.31f+.46f*column+.46f*aged));
  float airway=S(-.61f,.39f,bubble.white+.36f*chop);
  float mist=active*sat(.49f*fluid.air+.41f*roll+.28f*shell+.33f*spray+.16f*aged*airway);
  float strand=fb(.47f*a+.14f*chop,.073f*d-.31f*time+.068f*p.z,3);
  float grooves=fb(a*.78f+chop*.14f,d*.13f-.22f*time,2);
  float rib=1-S(.019f,.15f,fabsf(grooves+.12f*bubble.white+.06f*fleck));
  float foamBody=mist+.18f*chop+.31f*bubble.white+.16f*bubble.net+.107f*fleck;
  float spilling=S(.59f,1.69f,time)*S(3.87f,2.57f,time)*pulse(a,154,31);
  float shoals=S(195,222,a)*S(5.37f,2.47f,time);
  foamBody-=.32f*spilling+.25f*shoals;
  float veil=bell((d+6.1f)/(4.17f+.63f*chop));
  float drained=sat(.49f+.37f*chop+.47f*tearing+.33f*bubble.fine);
  foamBody-=.24f*east*(1-S(1.19f,2.63f,life));
  foamBody-=.23f*veil*drained*(.29f+.71f*east);
  foamBody+=.29f*charge*veil+.29f*contact-.091f;
  foamBody-=.11f*fatigue*sat(.56f+.33f*tearing-.41f*glisten);
  foamBody+=.171f*strand*(1-aged);
  float beam=bell((d+7.3f+1.94f*chop+.73f*curls)/3.41f);
  float bright=pulse(a,142,24)*S(.61f,2.13f,life)*(1-.79f*aged);
  foamBody-=.19f*beam*bright;
  foamBody+=.29f*neck*(.51f+.55f*aged)+.07f*crown+.11f*sub;
  foamBody+=.24f*aged*basin+.092f*column*(.39f+splinter);
  foamBody+=.16f*runoff+.19f*curls+.06f*tearing;
  foamBody-=.094f*S(.38f,1.37f,normal.z)*S(-6.6f,-1.53f,-shell);
  foamBody+=.16f*aged*S(-7,-13,d);
  foamBody+=.19f*aged*airway;
  foamBody+=.31f*(frothCover-.34f)*sat(shell+.41f*contact);
  float foam=S(.31f,.96f,foamBody);
  float strandline=1-S(.018f,.133f,fabsf(strand+.031f*fleck));
  float lace=sat((.73f*bubble.lace+.47f*rib+.21f*bubble.net+.31f*strandline)*disruption);
  float waterStreak=sat(.71f*rill+.33f*glisten+.29f*lace+.27f*runoff);
  float alpha=sat(max(foam,lace)+.34f*waterStreak*column);
  alpha*=1.f-.17f*neck*bright*S(-.9f,.49f,runoff);
  alpha*=1.f-.29f*aged*sat(.47f+.97f*curls-.39f*tearing);
  alpha=sat(alpha+.096f*charge+.17f*contact*neck-.037f);
  float light=sat(.13f+.49f*cloud+.19f*transmission+.14f*shell+.11f*chop);
  V milk=mix(V(87,138,177),V(212,228,241),light);
  milk+=V(17,14,11)*bubble.fine+V(14,9,5)*chop+V(7,5,4)*fleck;
  milk+=V(17,8,3)*mist+V(9,7,3)*spray;
  milk+=V(11,7,1)*pulse(a,133,41);
  milk-=V(17,10,4)*S(2.65f,-.41f,p.z);
  milk+=V(18,12,8)*S(.63f,1.02f,bubble.lace)*aged;
  float globe=fb(.29f*x+.16f*motion.x,.34f*y+.03f*motion.y,3);
  float backscatter=sat(.51f+.53f*globe+.33f*chop+.28f*runoff+.26f*tearing+.12f*fleck);
  float peak=sat(.53f*cloud+.37f*shell+.33f*backscatter);
  V glow=mix(V(121,158,193),V(209,221,233),peak);
  glow+=V(26,22,15)*globe+V(19,17,11)*tearing+V(24,19,11)*backscatter;
  glow-=V(28,16,3)*S(1.93f,-.37f,p.z);
  milk=mix(milk,glow,sat(.14f+.59f*column+.38f*aged));
  milk-=V(27,17,10)*sat(.37f+.73f*runoff-.41f*glisten)*neck;
  milk+=V(16,13,11)*glisten*column;
  milk+=V(21,10,1)*bright*sat(.61f+.52f*globe+.31f*chop);
  V color=mix(azure,milk,alpha);
  V spume=V(225,237,243)+V(16,11,8)*chop+V(4,6,8)*tearing;
  color=mix(color,spume,sat(.51f*waterStreak+.23f*glisten)*sat(cover*1.21f*neck));
  float flicker=S(.12f,.68f,glisten+.63f*rill+.39f*fleck+.31f*bubble.lace);
  color-=V(19,11,4)*sat(.84f-flicker)*column;
  color-=V(14,9,3)*aged*sat(.71f+.69f*curls);
  color+=V(7,6,4)*tearing;
  float litEdge=crown*active*sat(.64f+.27f*chop+.36f*runoff);
  color=mix(color,V(196,219,237)+V(27,21,9)*backscatter,.39f*litEdge);
  // Curved, breaking facets shadow their leeward neighbours. Bubble
  // history gives each isolated cluster its own speed of brightening.
  float breeze=dot(n,norm(V(-.82f,.19f,.37f)));
  float face=sat(.36f+.34f*contact+.39f*breeze+.27f*shell+.11f*transmission);
  float occluded=(1-horizon)*sat(.74f-.47f*breeze+.29f*drained);
  float frothLight=1.f+(face-.5f)*.16f-.131f*occluded;
  color*=frothLight;
  float flash=sat(fluid.sheen*1.17f-.18f);
  color+=V(57,53,41)*(flash-.34f)*sat(.39f+.73f*foam);
  color+=V(28,22,17)*(contact-.24f)*sat(.68f+.31f*cloud);
  color+=V(18,15,11)*charge*sat(.39f+.61f*roll);
  color-=V(9,6,3)*fatigue*sat(.51f+.37f*tearing);
  color-=V(21,11,3)*S(2.43f,.99f,time)*east;
  // Air swept into the thin blade of the toppling lip catches the last
  // direct sunlight. Its changing silhouette and transmitted sky light
  // separate the close bubbles from the blue body below.
  float sheet=S(.71f,3.21f,p.z+.37f*chop);
  float seal=S(4.76f,-.91f,d+.73f*chop+.49f*tearing);
  float cap=sat(1.41f*sheet+.23f*contact+.16f*spray)*seal;
  float salt=S(.19f,.81f,bubble.net+.69f*curls+.57f*runoff+.23f*fleck);
  float scatter=sat(.31f+.61f*transmission+.33f*horizon+.41f*spray-.21f*occluded);
  float white=sat(.11f+.76f*alpha+.27f*salt-.27f*aged);
  color+=V(16,14,11)*cap*(.34f+.57f*white+.37f*scatter);
  color+=V(17,13,9)*charge*sat(.31f+.73f*roll+.51f*sheet);
  color+=V(13,11,9)*neck*pulse(a,153,41)*pulse(time,4.11f,1.19f);
  color-=V(23,17,11)*(spilling+.77f*shoals)*S(1.13f,-4.f,d);
  color+=V(21,19,13)*(salt-.41f)*(.31f+.63f*alpha);
  color+=V(33,28,23)*fatigue*sat(.36f+.61f*white+.33f*contact);
  color+=V(12,11,9)*pulse(a,184,43)*S(1.41f,2.81f,time)*sat(.37f+.49f*sheet+.31f*contact);
  // A newly exposed film catches direct light in small ridges. The
  // same bubbles viewed through the water below take on a turquoise tint.
  float tatters=sat(.61f+.47f*tearing+.39f*runoff+.37f*fleck);
  float newFilm=sat(frothCover*(.51f+.73f*tatters));
  color+=V(31,26,21)*(newFilm-.23f)*sat(.27f+.49f*roll+.41f*sheet);
  color-=V(27,12,5)*(1-newFilm)*sat(.21f+.51f*column-.23f*scatter)*(1-.67f*fatigue);
  color+=V(21,17,11)*pulse(a,172,34)*pulse(time,4.43f,1.67f)*sat(.33f+.57f*column+.31f*neck);
  color+=V(39,23,9)*S(1.14f,2.69f,life)*S(5.31f,3.33f,life)*pulse(a,157,57)*sat(.33f+.73f*roll)*sat(.46f+.43f*backscatter);
  float flank=pulse(a,145,42)*pulse(time,4.24f,1.74f)*S(-3.3f,-11.3f,d);
  float shadow=sat(.21f+.57f*transmission+.31f*salt-.31f*flash+.39f*runoff);
  V bottle=mix(V(24,94,123),V(77,182,196),sat(.34f+.51f*cloud+.41f*transmission));
  color=mix(color,bottle,.41f*flank*(1-shadow));
  float brightKnee=S(203,248,dot(color,V(.231f,.67f,.099f)));
  color-=V(14,13,11)*brightKnee;
  float interior=sat(.52f*shell+.63f*roll+.33f*disruption);
  interior*=1-.19f*aged*S(-8,-14,d);
  return mix(pool,spillingEdge(p,a,d,time,color),cover*sat(.22f+.8f*interior)*(1-.21f*flank));
 }
 void spindrift(Buffer& b,const Camera& cam)const{
  int skip=b.w>2400?2:1;
  int W=b.w/skip,H=b.h/skip;
  struct Plume {float tau,light;};
  vector<Plume> droplets(W*H,Plume{0,0});
  auto scatter=[&](V point,float size,float mass,float light){
   if(point.z<=5||mass<.0021f)return;
   float r=max(.79f,size/skip),u=point.x/skip,v=point.y/skip;
   int x0=max(0,int(u-r)),x1=min(W-1,int(u+r));
   int y0=max(0,int(v-r)),y1=min(H-1,int(v+r));
   float inv=1.f/(r*r);
   for(int y=y0;y<=y1;y++){
    float dy=sq(y-v);
    for(int x=x0;x<=x1;x++){
     float f=1.f-(dy+sq(x-u))*inv;
     if(f<=0)continue;
     int k=skip*(x+b.w*y);
     if(b.depth[k]<point.z-.031f)continue;
     float d=mass*f*f;
     auto &a=droplets[x+y*W];a.tau+=d;a.light+=d*light;
    }
   }
  };
  // Secondary sprays detach from the free surface under strong shear.
  // A short ballistic exposure lets a clump expand into scattering drops.
  for(const auto& jet:box.plumes){
   float age=time-jet.born;
   V p=box.world(jet.p+jet.v*age-up*(4.905f*age*age));
   if(p.z<.26f)continue;
   V c=cam.project(p);
   if(c.z<5||c.x<-40||c.y<-40||c.x>b.w+40||c.y>b.h+40)continue;
   Dice g{jet.id};
   float scale=cam.f/c.z;
   float radius=(.133f+.41f*age)*g.range(.73f,1.31f);
   float horizon=S(106.f,131.f,p.y);
   float opacity=S(.0f,.16f,age)*S(.91f,.38f,age)*jet.energy*(.17f+.83f*horizon);
   opacity*=S(.09f,1.46f,p.z)*(1-.45f*S(4.14f,6.53f,time));
   float warmth=sat(.38f+.21f*g.pick()+.25f*jet.energy+.021f*p.z);
   V white=mix(V(131,175,215),V(241,239,237),warmth);
   scatter(c,scale*radius*2.41f,opacity*.035f,warmth);
   for(int j=0;j<11;j++){
    V delta{g.range(-1,1),g.range(-1,1),g.range(-1,1)};
    V q=p+delta*((.47f+.67f*age)*radius);
    q+=box.world(jet.v)*g.range(-.015f,.015f);
    V s=cam.project(q);
    float r=g.range(.027f,.097f);
    if(j<4)r=radius*g.range(.19f,.68f);
    float alpha=opacity*g.range(.12f,.54f);
    scatter(s,scale*r,alpha,warmth+g.range(-.21f,.17f));
   }
  }
  // Disconnected markers leave the crest under their own momentum.
  for(const auto& f:box.drops){
   if(f.p.z<.23f||f.air<.21f)continue;
   V q=box.grid(f.p);
   float density=box.cells[box.address(q)].optical.density;
   if(density>2.31f)continue;
   V p=box.world(f.p);
   V v=box.world(f.v);
   V a=cam.project(p);
   if(a.z<=1.f)continue;
   float exposure=S(2.29f,.42f,density)*S(.18f,.73f,f.air);
   float scale=cam.f/a.z;
   Dice dice{f.id^21398871u};
   float radius=box.step*scale*dice.range(.19f,.46f);
   float spread=sat(.62f*(2.1f-density));
   exposure*=S(.42f,1.53f,f.p.z);
   V seed=mix(V(138,175,211),V(237,242,243),dice.pick());
   exposure*=.17f+.83f*S(129,147,p.y);
   scatter(a,radius*1.49f,.16f*exposure,.71f);
   for(int j=0;j<5;j++){
    V jitter=V(dice.range(-1,1),dice.range(-1,1),dice.range(-1,1));
    V s=cam.project(p+jitter*(box.step*.51f*spread)+v*dice.range(-.007f,.007f));
    float size=max(.69f,radius*dice.range(.09f,.57f));
    scatter(s,size,.37f*exposure,dice.range(.39f,.93f));
   }
  }
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   const Plume &a=droplets[x+y*W];if(a.tau<.001f)continue;
   float hue=sat(a.light/a.tau);
   float alpha=1.f-expf(-a.tau*.84f);
   V light=mix(V(91,141,196),V(226,234,241),hue);
   light+=V(17,9,3)*(1/(1+sq(.37f*a.tau)));
   for(int j=0;j<skip;j++)for(int i=0;i<skip;i++){
    V &c=b.color[skip*(x+y*b.w)+i+b.w*j];
    c=mix(c,light,alpha);
   }
  }
 }
};
void breakingSea(Buffer& dst,const Scene& scene,const Camera& cam,const CoastDistance& coast,Surge& response,const FreeSurface& fluid,float t){
 Reflection env(scene,cam,3);
 displaceSea(dst,cam,coast,response,t,2,fluid.box.start,fluid.box.finish);
 fluid.draw(dst,cam);
 for(int y=0;y<dst.h;y++)for(int x=0;x<dst.w;x++){
  int k=y*dst.w+x;
  if(dst.material[k]==FreeSurface::material){
   V ray=cam.ray(x,y),p=cam.o+ray*dst.depth[k];
   V n=dst.color[k];
   float a=dot(p,spanWave);
   float d=dot(p,normalWave)-phaseAt(a,t);
   V attr{-8000,d,t-crestTime(a)};
   V pool=shadeWater(cam,coast,response,env,t,x,y,dst.depth[k],attr);
   dst.color[k]=fluid.waterlight(p,ray,n,response,pool);
  }else if(dst.color[k].x<-7900)
    dst.color[k]=shadeWater(cam,coast,response,env,t,x,y,dst.depth[k],dst.color[k]);
 }

}
