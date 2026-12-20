#pragma once
#include "sea.hpp"
#include <memory>

// A moving fluid box resolves the part of the ocean in which the incoming
// wave turns over. The three local axes are the span of the breaker, its
// direction of travel, and vertical. Velocities are in the inertial frame.
// Only the origin of the computational grid moves.
//
// Material points carry velocity and entrained air. The pressure solve works
// on face fluxes and the pressure difference is projected back onto the
// particles. Relaxation at the outer boundaries supplies the incoming swell.
struct Roller {
 struct Marker {
  V p,v;
  float air;
  u32 id;
  float agitation=0;
  float sheen=0;
  // Fine bubbles about to burst in a mobile surface film.
  float film=0;
 };
 struct Plume {
  V p,v;
  float born,energy;
  u32 id;
 };
 vector<Plume> plumes;
 struct Column {
  float eta,gradient,phase,speed,bed;
  float shear,breakup,turn,eddy,side,shoaling;
  float cover,region;
  float pump,volume;
 };
 struct Node {
  V motion;
  float weight;
  V old;
  float air;
 };
 // Only the particles, pressure and boundary conditions survive the
 // substep. Reuse the projection storage for the exposure's optical field.
 struct Ink {float density,air,energy;V flow;float agitation,sheen,film;};
 union Cell {Node hydro; Ink optical; Cell():hydro{}{} };
 struct Equation { float rhs,omega; };
 enum Type:uint8_t { Gas, Water, Solid };
 static constexpr float dt=1.f/60,gravity=9.81f;
 static constexpr int density=3;
 static constexpr float margin=1.29f;
 int nx,ny,nz,plane,total,substep=0;
 float step,inv,low,start,finish;
 V origin;
 const CoastDistance* coast;
 vector<Column> forcing;
 vector<Cell> cells;
 vector<V> face;
 vector<Equation> row;
 vector<float> pressure;
 vector<uint8_t> type,count;
 vector<int> liquid;
 vector<Marker> drops;
 Dice rng{376168};
 static float travel(float t){return swellDistance(t);}
 static float speed(float t){return swellVelocity(t);}
 static V local(V p){return {dot(p,spanWave),dot(p,normalWave),p.z};}
 static V world(V p){return spanWave*p.x+normalWave*p.y+up*p.z;}
 inline V at(int i,int j,int k)const{
  return origin+V(i+.5f,j+.5f,k+.5f)*step;
 }
 inline V grid(V p)const{return (p-origin)*inv;}
 inline int address(int i,int j,int k)const{return i+j*nx+k*plane;}
 inline int address(V q)const{return int(q.x)+int(q.y)*nx+int(q.z)*plane;}
 inline bool inside(V q)const{
  return q.x>=margin&&q.x<nx-margin&&q.y>=margin&&q.y<ny-margin&&q.z>=margin&&q.z<nz-margin;
 }
 Roller(const CoastDistance* coast,float metres=.38f,float a=63.f,float end=246.f):
    step(metres),inv(1.f/metres),low(-3.41f),start(a),finish(end),coast(coast){
  nx=ceilf((end-start)*inv)+4;
  ny=ceilf(32.4f*inv)+4;
  nz=ceilf(12.1f*inv)+4;
  plane=nx*ny;total=plane*nz;
  forcing.resize(plane);
  cells.resize(total);face.resize(total);row.resize(total);
  pressure.resize(total);type.resize(total);count.resize(total);
  liquid.reserve(total/2);
  drops.reserve(size_t(total)*3/2);
  forcingAt(0);
  reservoir(true);
 }
 static float terrain(const CoastDistance* coast,V p){
  if(!coast)return -100;
  V g=CoastDistance::proj(world(p));
  int x=int(g.x+.5f),y=int(g.y+.5f);
  if(x<0||x>=coast->w||y<0||y>=coast->h)return -100;
  return coast->bed[y*coast->w+x];
 }
 static float incoming(float d,float amp){
  float rear=bell(d/(d>0?5.87f:14.73f));
  float lip=bell(d/(d>0?3.64f:5.88f));
  return amp*(.73f*rear+.27f*lip)-.75f*bell((d-7.71f)/7.1f)-.47f*bell((d+15.34f)/10.7f);
 }
 void forcingAt(float t){
  origin=V(start-2*step,travel(t)-19.4f-2*step,low-2*step);
  for(int i=0;i<nx;i++){
   float a=at(i,0,0).x;
   float age=t-crestTime(a);
   float h=S(-.31f,1.08f,age);
   float delayed=pulse(a,188,51)*S(.11f,2.53f,age);
   h*=1-.24f*delayed*S(3.74f,1.41f,age);
   float turn=S(.19f,2.16f,age);
   float fatigue=S(4.09f,6.66f,age);
   float bore=S(3.1f,5.67f,t);
   float side=gate(a,start+7,finish-9,7);
   float exposure=pulse(a,154,84);
   float shoal=1-.63f*S(219,287,a)*S(1.46f,3.86f,t);
   float group=fb(a*.137f,t*.81f,3);
   float ledge=fb(a*.085f-.24f*t,t*.54f,3);
   float rotor=fb(a*.079f+.26f*t,.83f*t,4);
   // An offshore section spills while the shallower reef forces a plunge.
   float spilling=S(129,166,a)*S(238,197,a)*gate(t,1.61f,3.47f,1.49f);
   float plunging=pulse(a,121,26)*pulse(t,4.01f,1.76f);
   float window=sinf(a*.189f+t*.93f)*.24f+group*.71f+ledge*.58f+.39f*rotor;
   float collapse=S(.39f,-.34f,window)*S(1.09f,2.87f,age);
   float amp=2.19f+1.22f*h+.33f*sinf(a*.093f+t*.92f)-.59f*S(2.31f,6.71f,age);
   amp+=.57f*pulse(a,132,28)*pulse(t,4.24f,1.72f);
   amp-=.61f*pulse(a,213,24)*pulse(t,5.67f,1.4f);
   amp*=shoal;
   amp+=.37f*group*h*(1-.41f*bore);
   amp*=1-.27f*fatigue-.23f*collapse;
   amp*=1-.21f*spilling+.061f*plunging;
   float column=phaseAt(a,t)+.67f+.49f*h*fb(a*.128f,t*.71f,3);
   column+=.84f*pulse(a,136,23)*pulse(t,4.53f,1.97f);
   column+=turn*(1.27f*window-.74f*collapse)*(1-.66f*bore)*(1-.49f*spilling);
   float leadSpeed=30.f*(refraction(a,t+1.f/60)-refraction(a,t-1.f/60));
   float c=speed(t)-.87f*S(169,101,a)+leadSpeed;
   for(int j=0;j<ny;j++){
    V p=at(i,j,0);
    auto& q=forcing[i+j*nx];
    float d=p.y-column;
    float roughness=fb(a*.287f+t*.55f,d*.347f-t*.72f,3);
    float disturbance=.37f*roughness*h*bell((d+1)/11.f);
    q.eta=incoming(d,amp)+disturbance;
    q.gradient=(incoming(d+.28f,amp)-incoming(d-.28f,amp))/.56f;
    q.phase=d;q.speed=c;q.bed=max(low,terrain(coast,p));
    q.shear=(.34f+.99f*h)*bell(d/13)*(1-.51f*collapse);
    q.breakup=h*(1-.28f*fatigue)*sat(.59f+.71f*window+.44f*roughness);
    q.breakup*=1-.47f*collapse;
    q.breakup*=1-.44f*bore;
    q.turn=turn;
    q.eddy=roughness;
    q.shoaling=spilling;
    q.side=h*(2.07f*group+1.87f*roughness+.37f*rotor)*(1-.26f*bore)+.19f*fb(d*.25f,a*.146f,2);
    q.cover=side*gate(d,-14.1f,6.7f,4.1f)*gate(float(j),11,ny-12,9);
    q.region=sat(h*(.24f+.35f*exposure+.47f*turn));
   }
  }
 }
 // Shallow travelling-wave stream function c*eta*(q+beta*q*(q-1)).
 // Its derivative integrates to c*eta across the vertical section. The shear
 // moves faster particles to the top and turns them over the wave face.
 V incident(const Column& a,float z)const{
  float height=max(1.31f,a.eta-low);
  float q=sat((z-low)/height);
  float beta=a.shear,ratio=a.eta/height;
  float gradient=1+beta*(2*q-1);
  float flux=a.speed*ratio;
  float along=a.side*q*bell(a.phase/11.f);
  float front=flux*gradient;
  float vertical=-a.speed*a.gradient*q*(1+beta*(q-1)-ratio*gradient);
  float tip=S(.39f,.89f,q)*a.breakup;
  front+=tip*(5.14f+1.68f*a.eddy)*bell((a.phase+.7f)/3.42f);
  vertical+=tip*(5.05f+2.13f*a.eddy)*bell((a.phase+1.21f)/2.79f)*(1-.53f*a.shoaling);
  vertical-=tip*1.32f*bell((a.phase-2.1f)/2.14f);
  return {along,front,vertical};
 }
 void reservoir(bool begin){
  // Generate precisely the swept volume at the advancing boundary.
  // Refilling every underoccupied cell would create mass under compression.
  float span=begin?step:(travel(substep*dt)-travel((substep-1)*dt));
  float particles=span*inv*density;
  for(int k=2;k<nz-2;k++){
   float z=origin.z+(k+.5f)*step;
   if(z>5.17f)break;
   for(int j=begin?2:ny-3;j<ny-2;j++)for(int i=2;i<nx-2;i++){
    int n=address(i,j,k);
    const auto& a=forcing[i+j*nx];
    if(z-.5f*step>a.eta||z+.5f*step<a.bed)continue;
    V center=at(i,j,k);
    int amount=int(particles+rng.pick());
    for(int q=0;q<amount;q++){
     V offset={rng.range(-.49f,.49f),rng.range(.5f-span*inv,.5f),rng.range(-.49f,.49f)};
     V p=center+offset*step;
     if(p.z<a.bed||p.z>a.eta)continue;
     V flow=incident(a,p.z)+offset*.083f;
     drops.push_back({p,flow,0,rng.i});
     ++count[n];
    }
   }
  }
 }
 template<class F> inline void stencil(V q,F op)const{
  q-=V(.5f);
  int x=int(q.x),y=int(q.y),z=int(q.z);
  float a=q.x-x,b=q.y-y,c=q.z-z;
  int n=address(x,y,z);
  float l=(1-a)*(1-b),r=a*(1-b),u=(1-a)*b,v=a*b;
  op(n,l*(1-c));op(n+1,r*(1-c));op(n+nx,u*(1-c));op(n+nx+1,v*(1-c));
  n+=plane;
  op(n,l*c);op(n+1,r*c);op(n+nx,u*c);op(n+nx+1,v*c);
 }
 void volumeControl(){
  // The simulated strip has an open deep boundary. Use the low spatial
  // frequencies of the volume residual to prescribe its small return flux.
  for(auto& c:forcing)c.volume=c.pump=0;
  for(auto& f:drops){
   V q=grid(f.p);
   forcing[int(q.x)+nx*int(q.y)].volume+=step/density;
  }
  for(int j=2;j<ny-2;j++)for(int i=2;i<nx-2;i++){
   auto& a=forcing[i+nx*j];
   if(a.bed>low+.29f)continue;
   float mean=0,weight=0;
   for(int v=-2;v<=2;v++)for(int u=-2;u<=2;u++){
    const auto& b=forcing[(i+u)+(j+v)*nx];
    if(b.bed>low+.29f)continue;
    float w=(3-abs(v))*(3-abs(u));
    mean+=w*(b.eta-b.bed-b.volume);weight+=w;
   }
   a.pump=max(-1.78f,min(3.1f,2.31f*mean/max(weight,1.f)));
   float amount=max(.0f,a.pump)*dt*inv*density;
   if(amount>rng.pick()){
    V p=at(i,j,2)+step*V(rng.range(-.47f,.47f),rng.range(-.47f,.47f),rng.range(-.46f,.35f));
    V v=incident(a,p.z);v.z+=a.pump;
    drops.push_back({p,v,0,rng.i});
   }
  }
  size_t keep=0;
  for(auto f:drops){
   if(f.p.z<low+step){
    V g=grid(f.p);float flux=forcing[int(g.x)+nx*int(g.y)].pump;
    if(flux<0&&rng.pick()<-flux*dt*inv)continue;
   }
   drops[keep++]=f;
  }
  drops.resize(keep);
 }
 void transfer(){
  for(auto& cell:cells)std::construct_at(&cell.hydro,Node{});
  for(const Marker& f:drops){
   stencil(grid(f.p),[&](int n,float mass){
    Node& q=cells[n].hydro;q.weight+=mass;q.motion+=f.v*mass;q.air+=f.air*mass;
   });
  }
  liquid.clear();
  for(int k=0;k<nz;k++){
   float z=origin.z+(k+.5f)*step;
   for(int col=0;col<plane;col++){
    int n=col+k*plane;
    auto &a=forcing[col];
    auto &q=cells[n].hydro;
    bool solid=z<a.bed-.047f;
    if(solid||q.weight<1.e-8f){
     q.motion=q.old=V(0);
     type[n]=solid?Solid:Gas;
     pressure[n]=0;
     continue;
    }
    float invmass=1.f/q.weight;
    q.motion*=invmass;
    q.air*=invmass;
    q.old=q.motion;
    V free=q.motion-up*(gravity*dt);
    float aerosol=S(.56f,.021f,q.weight);
    float high=S(a.eta+.09f,a.eta+1.36f,z);
    float deep=S(.34f*a.eta-1.31f,low+.41f,z);
    float speed=.19f+.11f*deep+.18f*(1-a.cover);
    float control=speed*(1-.94f*high)*(1-.71f*aerosol);
    V target=incident(a,z);
    q.motion=mix(free,target,control);
    // Above the lip the rising sheet encounters air, curls into the
    // prevailing wind and bleeds transverse momentum into fine spray.
    float summit=S(a.eta+1.43f,a.eta+3.47f,z)*S(.29f,2.1f,q.motion.z);
    float drag=summit*dt*min(16.f,.41f*sq(q.motion.z)+1.14f);
    q.motion.z-=drag;
    q.motion.y+=.38f*drag;
    float agitation=a.breakup*S(a.eta-2.3f,a.eta-.31f,z)*bell((a.phase+.29f)/3.84f);
    q.motion.z+=agitation*(.071f+.116f*a.eddy)*(1-high);
    float vortex=a.turn*S(a.eta-1.96f,a.eta-.35f,z)*bell((a.phase+3.47f)/6.41f);
    q.motion.z+=vortex*(.076f*a.side+.19f*a.eddy);
    q.motion.x+=vortex*(.15f*a.eddy+.064f*a.side);
    if(q.weight>.77f&&k>0&&k<nz-1&&col>=nx+1&&col<plane-nx-1){
     type[n]=Water;
     liquid.push_back(n);
     pressure[n]*=.57f;
    }else{
     type[n]=Gas;pressure[n]=0;
    }
   }
  }
 }
 void project(){
  // Face-centred velocity from neighbouring marker velocities. No flow
  // through the bed, atmospheric pressure on the empty side of a free face.
  for(int n:liquid){
   auto velocity=[&](int a,int b,float V::*axis){
    if(type[a]==Solid||type[b]==Solid)return 0.f;
    const auto& l=cells[a].hydro;const auto& r=cells[b].hydro;
    return (l.weight*(l.motion.*axis)+r.weight*(r.motion.*axis))/(l.weight+r.weight);
   };
   face[n].x=velocity(n-1,n,&V::x);
   face[n].y=velocity(n-nx,n,&V::y);
   face[n].z=velocity(n-plane,n,&V::z);
   if(type[n+1]!=Water)face[n+1].x=velocity(n,n+1,&V::x);
   if(type[n+nx]!=Water)face[n+nx].y=velocity(n,n+nx,&V::y);
   if(type[n+plane]!=Water)face[n+plane].z=velocity(n,n+plane,&V::z);
  }
  for(int n:liquid){
   float div=face[n+1].x+face[n+nx].y+face[n+plane].z-face[n].x-face[n].y-face[n].z;
   float excess=max(-.057f,min(.51f,.147f*(cells[n].hydro.weight-density)));
   if(n<6*plane)excess+=.25f*forcing[n%plane].pump;
   int open=6-(type[n-1]==Solid)-(type[n+1]==Solid)-(type[n-nx]==Solid)-(type[n+nx]==Solid)
            -(type[n-plane]==Solid)-(type[n+plane]==Solid);
   row[n]={excess-div,1.f/max(1,open)};
  }
  for(int iter=0;iter<11;iter++){
   for(int n:liquid){
    float avg=pressure[n-1]+pressure[n+1]+pressure[n-nx]+pressure[n+nx]+pressure[n-plane]+pressure[n+plane];
    float p=(avg+row[n].rhs)*row[n].omega;
    pressure[n]=max(.0f,min(13.f,mix(pressure[n],p,1.47f)));
   }
  }
  for(int n:liquid){
   float p=pressure[n];
   auto correction=[&](int dn,float V::*axis){
    float a=type[n-dn]==Solid?0:face[n].*axis+pressure[n-dn]-p;
    float b=type[n+dn]==Solid?0:face[n+dn].*axis+p-pressure[n+dn];
    return .5f*(a+b);
   };
   V velocity{correction(1,&V::x),correction(nx,&V::y),correction(plane,&V::z)};
   // Store only the force increment. A PIC component damps high-frequency
   // noise without discarding the accelerated jets from the previous step.
   cells[n].hydro.motion=mix(cells[n].hydro.motion,velocity,.96f)-cells[n].hydro.old;
  }
  for(int n=0;n<total;n++)if(type[n]!=Water)cells[n].hydro.motion-=cells[n].hydro.old;
 }
 void carry(){
  float t=substep*dt;
  plumes.erase(std::remove_if(plumes.begin(),plumes.end(),[&](const Plume& p){return t-p.born>1.31f;}),plumes.end());
  for(Marker& f:drops){
   V previous(0),delta(0);float width=0,cloud=0;
   stencil(grid(f.p),[&](int n,float weight){
    const Node& q=cells[n].hydro;previous+=q.old*weight;delta+=q.motion*weight;width+=q.weight*weight;cloud+=q.air*weight;
   });
   float isolated=S(1.18f,.16f,width);
   float kick=len(delta);
   float shear=len(previous-f.v);
   V v=mix(f.v,previous,.054f*(1-.87f*isolated))+delta;
   v*=min(1.f,19.41f/sqrtf(len2(v)+1.e-6f));
   V g=grid(f.p);
   const auto& a=forcing[int(g.x)+nx*int(g.y)];
   float surface=S(a.eta-2.87f,a.eta-.09f,f.p.z);
   float agitation=sat((shear-.52f)*.42f+(kick-.17f)*2.67f+.67f*isolated);
   float turnover=surface*a.breakup*bell((a.phase+.8f)/5.7f);
   float source=turnover*(.092f+.26f*agitation)+.21f*agitation*a.turn*surface;
   f.air=mix(f.air*.9923f,1.f,sat(source));
   // The outer sheet gains small white bubbles when nearby parcels
   // collide. Dense water returning under the surface rinses them away.
   float skimming=S(3.4f,1.29f,width);
   float impact=S(.31f,.88f,agitation+.19f*turnover+.29f*skimming);
   float airSupply=sat((cloud-f.air)*2.73f+.56f*cloud+.57f*f.air);
   float fresh=impact*airSupply*sat(.21f*surface+.73f*skimming+.26f*turnover);
   f.film=mix(f.film*(.977f-.113f*(1-skimming)),1.f,.33f*fresh);
   // Entrained bubbles live substantially longer than the film of water
   // that flashes on the first contact. Carry both histories through the roll.
   float crest=S(.87f,2.81f,f.p.z);
   float set=sat(.83f*agitation+.39f*isolated+.44f*turnover);
   float flash=S(.32f,.87f,set+crest*.16f);
   f.agitation=mix(f.agitation,agitation,.25f);
   f.sheen=max(f.sheen*.92f,flash);
   f.sheen*=1-.017f*S(1.24f,-.21f,f.p.z);
   if(f.p.z>1.38f&&f.air>.34f&&width<3.22f){
    float energy=f.air*S(1.15f,3.41f,f.p.z)*sat(.49f+.69f*agitation+.28f*turnover+.33f*isolated);
    energy*=1-.47f*S(5.43f,8.34f,t);
    u32 id=hash32(f.id+3473491u*substep);
    if(randf(id)<.039f*energy*energy){
     Dice g{id+3u};
     float rise=g.range(1.54f,4.61f)*(.53f+.47f*energy)+v.z*.54f;
     V velocity=V(v.x*.84f+g.range(-1.48f,1.49f),v.y*.71f+g.range(-.81f,2.13f),rise);
     plumes.push_back({f.p,velocity,t,energy,g.i});
    }
   }
   f.p+=v*dt;
   f.v=v;
  }
 }
 void contain(){
  std::fill(count.begin(),count.end(),0);
  size_t retained=0;
  for(auto f:drops){
   V q=grid(f.p);
   if(!inside(q))continue;
   int n=address(q),col=int(q.x)+nx*int(q.y);
   float bed=forcing[col].bed;
   if(f.p.z<bed){
    float penetration=bed-f.p.z;
    if(penetration>step*1.43f)continue;
    float slopeX=forcing[col+1].bed-forcing[col-1].bed;
    float slopeY=forcing[col+nx].bed-forcing[col-nx].bed;
    V normal=norm(V(-slopeX,-slopeY,2*step));
    float incoming=min(.0f,dot(normal,f.v));
    f.v-=normal*(1.25f*incoming);
    f.v*=.76f;
    f.p.z=bed+.035f;
    if(bed>low+.29f)f.air=max(f.air,sat(-incoming*.26f));
    q=grid(f.p);if(!inside(q))continue;
    n=address(q);
   }
   if(count[n]>=9)continue;
   ++count[n];drops[retained++]=f;
  }
  drops.resize(retained);
 }
 void advance(int frame){
  while(substep<frame*2){
   volumeControl();transfer();project();carry();
   ++substep;
   forcingAt(substep*dt);
   contain();reservoir(false);
  }
 }
};
