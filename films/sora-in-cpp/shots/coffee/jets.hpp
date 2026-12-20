#pragma once
// Short, stretched droplets torn off the pressure ridge. Included inside
// Pearls, so the trajectories and lens intersections share the same table
// coordinate system and depth buffer as floating bubble caps.
 void droplet(V center,V axis,float radius,float stretch,float cover,float milk,float blur) {
  V s=view(center),a=view(unit(axis));
  float len=radius*max(1.f,stretch);
  int i0=max(0,int((s.x-len)*zoom)),i1=min(w-1,int((s.x+len)*zoom));
  int j0=max(0,int((s.y-len)*zoom)),j1=min(h-1,int((s.y+len)*zoom));
  float k=1.f/(stretch*stretch)-1;
  float A=1.f+k*a.z*a.z;
  for(int j=j0;j<=j1;++j)for(int i=i0;i<=i1;++i){
   auto& env=out[j*w+i];
   if(env.z>s.z+len)continue;
   float dx=((i+.5f)/zoom-s.x)/radius;
   float dy=((j+.5f)/zoom-s.y)/radius;
   float c=dx*a.x+dy*a.y;
   float halfB=k*a.z*c;
   float D=halfB*halfB-A*(dx*dx+dy*dy+k*c*c-1);
   if(D<=0)continue;
   float dz=(sqrt(D)-halfB)/A;
   float z=s.z+radius*dz;
   if(z<=env.z)continue;
   V n=unit(unview(V(dx,dy,dz)+a*(k*(c+a.z*dz))));
   V ray=reflected(n);
   float fresnel=fourth(1-clamp(dot(n,eye)));
   float angle=clamp(.43f+.59f*dot(n,key));
   float window=step(.12f,.41f,ray.y)*step(.31f,-.51f,ray.z)*step(.74f,.26f,ray.x);
   float strip=step(.29f,.93f,-ray.x)*step(.66f,.22f,ray.z);
   float rim=step(.91f,.24f,n.y)*step(.47f,.87f,-n.x);
   float edge=step(.14f,.85f,ray.y)*step(.7f,.1f,ray.z);
   V black=mix(V(4,2,2),V(57,24,9),.34f*angle+.49f*rim);
   V gold=mix(V(64,31,14),V(235,211,164),angle);
   V color=mix(black,gold,milk);
   color=mix(color,V(247,245,240),clamp(max(window,strip)+.39f*edge+.18f*fresnel));
   color+=V(177,174,157)*highPower(dot(n,halfKey));
   float alpha=cover*step(.01f,.33f,D)*clamp(radius*zoom*.91f);
   env.c=mix(env.c,capped(color),alpha);
   env.n=mix(env.n,n,alpha);
   env.z=max(env.z,mix(min(z,env.z),z,smooth(alpha*2.4f)));
   env.coc=mix(env.coc,blur*zoom,alpha);
   env.foam=mix(env.foam,milk,alpha);
  }
 }
 template<class Surface>void breaking(const Surface& surf) {
  float now=stage.t;
  if(now<2.24f||now>5.75f)return;
  float enter=step(2.24f,2.75f,now)*step(5.13f,4.2f,now);
  if(enter<.002f)return;
  // A burst consists of a large attached tongue, a thinner continuation
  // and the smaller beads that leave it. They inherit the motion of the
  // crest at release rather than following its later deformation.
  constexpr float rate=68.f;
  int end=int(rate*now);
  for(int birth=end-33;birth<=end;birth++){
   uint32_t id=hash32(44321u*birth+737599u);
   auto coin=[&](int i){return uniform(id+unsigned(i)*91979u);};
   float start=(birth+.89f*coin(1))/rate;
   float age=now-start;
   if(age<=0||age>.43f)continue;
   float arc=coin(2);
   bool top=arc>.26f;
   float spread=top?19.f:64.f;
   float across=spread*(coin(3)+coin(4)-1)-(top?0:33);
   auto position=[&](float t){
    auto pos=Waves::tipAt(t*30);
    float x=pos[0]+across;
    Porcelain cup(t);
    Waves state(x,t,cup,surf.a,surf.b);
    return V(x,state.wave.h-1.37f,state.wave.v/se);
   };
   V from=position(start);
   V travel=(position(start+.019f)-position(start-.019f))*(1.f/.038f);
   travel.x=clamp(travel.x*.54f,-92,92);
   travel.y=clamp(travel.y*.46f,-51,61);
   travel.z=clamp(travel.z*.56f,-29,43);
   float velocity=(top?54:24)*(1+.42f*coin(5));
   V speed=travel+V(39*(coin(6)-.41f),velocity,23*(coin(7)-.5f));
   float mass=.53f+1.56f*sq(coin(8));
   float load=top?.026f+.19f*coin(9):.14f+.62f*coin(10);
   for(int l=0;l<4;l++){
    float rank=l/3.f;
    float ratio=1-.58f*rank;
    float life=.35f-.16f*rank;
    if(age>=life)continue;
    V launch=speed*(1-.51f*rank)+V(6*(coin(12+l)-.5f),5*coin(16+l),2*coin(20+l));
    V g(0,-548.f,0);
    V p=from+launch*age+g*(.5f*age*age);
    V direction=launch+g*age;
    float opacity=enter*step(0,.04f,age)*step(life,.62f*life,age)*(.74f+.26f*coin(22+l));
    float size=mass*ratio*(1+.16f*coin(26+l));
    float length=1.f+step(6,107,mag(direction))*(1.15f+.51f*coin(31+l));
    droplet(p,direction,size,length,opacity,load,.86f+.39f*rank);
   }
  }
 }
