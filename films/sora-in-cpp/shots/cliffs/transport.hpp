#pragma once
// Passive surface transport. The shallow-water solve handles pressure against
// the bed. This wider grid follows material parcels out beyond the reefs so a
// lace of bubbles can slow, turn, tear and wash back through the breaking lip.
// X and Y store the displacement to an earlier material position. Z stores
// recently entrained air. New air comes from the two independent breakers.
struct Transport {
 struct Site {
  float along,across,time,cove,reef,west;
  float obstacle,nx,ny;
  float spinX,spinY,phase;
 };
 static constexpr int w=504,h=430;
 static constexpr float step=2.f/3.f,inv=1.5f,dt=1.f/30;
 static constexpr float x0=-166.f,y0=83.f;
 vector<Site> site;
 vector<V> previous,future,current;
 static V position(int i,int j){return {x0+step*i,y0+step*j,0};}
 explicit Transport(const CoastDistance& coast):site(w*h),previous(w*h,V(0)),future(w*h,V(0)),current(w*h,V(0)){
  auto distance=[&](float x,float y){float r,c;coast.lookup(x,y,r,c);return r;};
  auto potential=[](float x,float y){
   return 1.36f*fb(x*.107f,y*.081f,3)+.86f*fb(x*.209f,y*.198f,2);
  };
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   V p=position(i,j);
   float x=p.x,y=p.y;
   auto &a=site[i+j*w];
   a.along=dot(spanWave,p);a.across=dot(normalWave,p);
   a.time=crestTime(a.along);
   a.cove=spot(p,82,249,61,68);
   a.reef=spot(p,17,184,67,51);
   a.west=gate(x,-135,-14,32)*gate(y,138,215,44);
   a.obstacle=S(7.8f,.38f,distance(x,y));
   V n=norm(V(distance(x+1,y)-distance(x-1,y),distance(x,y+1)-distance(x,y-1),0));
   a.nx=n.x;a.ny=n.y;
   a.spinX=.89f*(potential(x,y+.63f)-potential(x,y-.63f));
   a.spinY=.89f*(potential(x-.63f,y)-potential(x+.63f,y));
   a.phase=TAU*N(x*.087f,y*.094f);
  }
 }
 V sample(float x,float y)const{
  float u=(x-x0)*inv,v=(y-y0)*inv;
  if(u<.0f||u>=w-1||v<.0f||v>=h-1)return V(0);
  int i=int(u),j=int(v);
  float a=u-i,b=v-j;
  const V* q=previous.data()+i+j*w;
  V f=mix(mix(q[0],q[1],a),mix(q[w],q[w+1],a),b);
  return f*gate(u,15,w-16,13)*gate(v,14,h-15,13);
 }
 template<class Fluid> void advance(float t,const Fluid& fluid){
  float crest[1100],shelf[1100];
  for(int i=0;i<1100;i++){
   crest[i]=phaseAt(i*.5f-64,t);
   shelf[i]=shelfPhase(i*.5f-64,t);
  }
  float early=S(3.1f,-.31f,t),still=S(1.7f,4.63f,t),later=S(3.38f,6.94f,t);
  float turn=pulse(t,3.04f,1.43f);
  for(int j=1;j<h-1;j++)for(int i=1;i<w-1;i++){
   int k=i+j*w;
   const Site& a=site[k];
   V p=position(i,j);
   float h=(a.along+64)*2;
   int n=int(h);
   float d=a.across-mix(crest[n],crest[n+1],h-n);
   float age=t-a.time;
   float impact=gate(a.along,68,236,48)*S(-.55f,.67f,age);
   float wave=bell((d+.95f)/8.34f)*impact;
   float lift=bell((d+6.5f)/19.3f)*impact;
   float cross=a.across-mix(shelf[n],shelf[n+1],h-n);
   float shore=bell((cross+1.61f)/8.44f)*shelfChurn(a.along,t);
   // Longshore drift and the outward current left by the preceding wave.
   float drainage=a.cove*S(2.68f,.35f,t);
   float vx=.19f+1.21f*early+.59f*a.reef*early;
   float vy=.14f-1.05f*early-.43f*a.reef*early;
   vx+=a.cove*(.81f*early-1.29f*still-3.94f*turn);
   vy-=6.4f*drainage+a.cove*(.37f*still+1.11f*turn);
   vx+=a.reef*(.87f-.63f*later);
   vy-=a.reef*(.37f+.28f*early);
   vx+=a.west*(.47f-.37f*later);
   vy-=a.west*.47f*S(1.43f,2.61f,t)*S(5.59f,3.61f,t);
   vy+=a.west*(-.52f+1.18f*early+1.41f*later);
   vx+=a.west*(.41f-.64f*later);
   // A packet travels with the lip before losing its horizontal momentum.
   float surge=(4.31f*wave+2.19f*lift)*(1-.31f*later)*(1-.73f*a.cove);
   vx+=surge*normalWave.x-5.31f*shore;
   vy+=surge*normalWave.y+5.41f*shore;
   float roll=.61f+.44f*cosf(.91f*t+a.phase)+1.97f*wave+1.12f*shore;
   vx+=roll*a.spinX;vy+=roll*a.spinY;
   if(a.obstacle>.0f){
    auto local=fluid.get(p.x,p.y);
    float normal=vx*a.nx+vy*a.ny;
    vx-=normal*a.nx*a.obstacle;vy-=normal*a.ny*a.obstacle;
    float mixBed=a.obstacle*.59f;
    vx=mix(vx,local.x*.89f,mixBed);vy=mix(vy,local.y*.89f,mixBed);
   }
   // The limiter keeps the characteristic inside the adjacent cell. A
   // small strain relaxation prevents singularities at stagnation points.
   float du=max(-.97f,min(.97f,-vx*dt*inv));
   float dv=max(-.97f,min(.97f,-vy*dt*inv));
   int offset=k;
   float tx=du,ty=dv;
   if(tx<0)tx+=1,--offset;
   if(ty<0)ty+=1,offset-=w;
   const V* q=previous.data()+offset;
   V at=mix(mix(q[0],q[1],tx),mix(q[w],q[w+1],tx),ty);
   V dx=previous[k+1]-previous[k-1];
   V dy=previous[k+w]-previous[k-w];
   float strain=.25f*inv*inv*(sq(dx.x)+sq(dx.y)+sq(dy.x)+sq(dy.y));
   float decay=.9982f-.0077f*a.obstacle-.0032f*wave;
   decay-=.043f*S(.64f,4.21f,strain);
   decay-=.022f*S(63,223,sq(at.x)+sq(at.y));
   at.x=at.x*decay+step*du;
   at.y=at.y*decay+step*dv;
   float source=wave*(.19f+.11f*roll)+shore*.34f;
   current[k]={vx,vy,min(1.f,source*1.81f)};
   at.z=mix(at.z*.9934f,1.f,sat(source));
   future[k]=at;
  }
  std::swap(future,previous);
 }
};
