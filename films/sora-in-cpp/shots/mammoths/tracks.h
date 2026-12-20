#pragma once
#include "herd.h"
#include "valley.h"

// Each footprint first crushes the pack under the heel, then rolls a small
// bank ahead of the toes. Footprints are reconstructed in world coordinates
// from the same stamps as the gait, so a range render needs no warm-up.
struct SnowContact {
  const Camera& c;
  const Stage* stage;
  struct Stamp {float land,leave;int foot,id;};
  static constexpr Stamp marks[]={
    {-43,21,1,0},{14,60,0,0},{67,117,1,0},{113,188,0,0},{178,240,1,0},{237,317,0,0},{298,353,1,0},
    {-67,23,0,1},{-5,73,1,1},{59,124,0,1},{116,180,1,1},{171,240,0,1},{236,292,1,1},{300,351,0,1},
    {-45,8,0,2},{1,43,1,2},{53,92,0,2},{94,135,1,2},
    {141,182,0,2},{191,229,1,2},{236,266,0,2},{283,329,1,2},{320,372,0,2}
  };
  static constexpr int count=sizeof(marks)/sizeof(marks[0]);
  static Stamp markAt(int i){
    Stamp q=marks[i%count];
    if(i>=count){q.foot+=2;q.land-=29;q.leave-=29;}
    return q;
  }
  SnowContact(const Camera& cam,const Stage* surface=nullptr):c(cam),stage(surface){}
  float screened(V w)const{
    if(!stage)return 0;
    V q=stage->onGround(w);
    float cover=0;
    for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
      float a=q.x+2.9f*i,b=q.y+1.7f*j;
      float k=stage->cast.interp(a,b);
      float fiber=stage->woolCast.interp(a,b);
      if(k>q.z+.017f)cover+=1;
      else cover+=fiber/(1.f+fiber)*step(.44f,.03f,w.y);
    }
    return cover/9.f;
  }
  struct SnowPoint{
    V p,tint;
    float amount;
  };
  void crush(const Landscape& land,Image& canvas,Grid& depth,int index)const{
    Stamp mark=markAt(index);
    float f=c.frame-mark.land;
    if(f< -11||f>162||mark.id>2)return;
    float pressure=step(-11.f,2.f,f);
    float roll=step(-11.f,2.f,f);
    float life=step(162.f,127.f,f);
    if(pressure*life<.001f)return;
    Camera frame(mark.land); Pose body(frame,mark.id);
    const auto &pad=body.feet[mark.foot];
    V boot=pad.centre;boot.y=0;
    float orientation=pad.facing(mark.foot%2?1.f:-1.f,body.turn);
    float release=c.frame-mark.leave;
    float lever=gauss((release-8.f)/6.34f);
    float wave=gauss((f+2.f)/6.176f);
    float settled=step(2.f,19.f,f);
    float size=body.size;
    float k=focal/boot.z;
    float fidelity=mark.foot<2?1.f:.649f;
    int N=max(53,int(1.28f*k*fidelity)),M=max(51,int(.927f*k*fidelity));
    float dx=1.72f/N,dz=2.05f/M;
    vector<float> a(N+1),b(N+1),heights(N+1),depthChange(N+1);
    vector<SnowPoint> upper(N+1),lower(N+1);
    // These four relief parameters belong to the untouched terrain.
    // Each stamp has a fixed world-space centre and orientation, so its
    // packet of procedural clods can be reused at every shutter time.
    // Pressure, moving snow, geometry and lighting still change every time.
    struct Crust {float height,lump,rough,ridge;};
    static array<vector<Crust>,2*count> crystals;
    auto &tile=crystals[index];
    size_t needed=(N+1)*(M+1);
    bool lay=tile.size()!=needed||std::getenv("FRESH_SNOW");
    if(lay)tile.resize(needed);
    V foot=c.image(boot);
    int x0=int(foot.x-k*1.11f),y0=int(foot.y-.452f*k);
    int w=int(2.21f*k),h=int(1.04f*k);
    Grid nearest(w,h);nearest.fill(1e4f);
    Image rgb(w,h);Grid opa(w,h);
    auto tri=[&](const SnowPoint& a,const SnowPoint& b,const SnowPoint& d){
      Stage::raster(w,h,a.p,b.p,d.p,[&](int x,int y,float u,float v){
        float z=a.p.z+(b.p.z-a.p.z)*u+(d.p.z-a.p.z)*v;
        if(z>=nearest(x,y))return;
        nearest(x,y)=z;
        opa(x,y)=a.amount+(b.amount-a.amount)*u+(d.amount-a.amount)*v;
        rgb(x,y)=a.tint+(b.tint-a.tint)*u+(d.tint-a.tint)*v;
      });
    };
    for(int j=0;j<=M;j++){
      float z=boot.z+.91f-j*dz;
      for(int i=0;i<=N;i++){
        float x=boot.x-.86f+i*dx;
        V local=rotXZ(V(x,0,z)-boot,-orientation)/size;
        float sx=local.x/.417f,sz=(local.z+.074f)/.529f;
        auto& rest=tile[j*(N+1)+i];
        if(lay){
          rest.height=land.snowHeight(x,z);
          rest.lump=land.snowClumps(x,z,.123f);
          rest.rough=ns(x*19,z*15,22)+.54f*ns(x*41,z*31,994);
          rest.ridge=.084f+.065f*rest.rough+.041f*ns(x*7,z*10,87)+.61f*rest.lump;
        }
        float rough=rest.rough;
        float r=safeSqrt(sx*sx+sz*sz)+.044f*rough;
        float force=pressure*step(-.814f-roll*1.11f,-.096f-roll*1.159f,sz);
        float lip=gauss((r-1.068f-.061f*roll-.071f*wave)/.228f);
        float pack=step(1.045f,.70f,r);
        float height=rest.height;
        float lump=rest.lump;
        float ridge=rest.ridge*lip;
        ridge*=size*(.963f+wave*.713f-.291f*settled);
        ridge+=lever*gauss((r-.978f)*4.81f)*(.052f+.026f*rough)*step(.1f,-1.f,sz);
        ridge*=.722f+.382f*sat(abs(sx))-.251f*sat(-sz);
        float imprint=lerp(height,-.117f+.019f*rough,pack)+ridge-.017f*step(-.39f,-1.21f,sz);
        float mouth=step(1.193f,.694f,abs(sx));
        float edge=sz+1.193f-.196f*sx*sx;
        float rise=gauss((edge+.024f*rough)/.212f);
        // Powder compressed against the fronts of the five nails has a
        // coherent crest. Loose grains crest the sides of that ridge.
        float smooth=roll*mouth*rise;
        float crest=(.063f+.016f*wave-.024f*settled)+.021f*rough+.218f*lump;
        imprint=lerp(imprint,max(crest,imprint*.57f),smooth);
        imprint+=.018f*roll*mouth*gauss((edge+.168f)*6.3f);
        imprint+=.029f*settled*step(.47f,.0f,abs(r-1.f));
        a[i]=lerp(height,imprint,force*(.97f+.029f*rough));
        b[i]=min(1.f,pack+.65f*lip);
        depthChange[i]=step(1.714f,1.27f,r)*life*pressure;
      }
      float topH=-1.f;
      for(int i=N;i>=0;i--){
        float x=boot.x-.86f+i*dx,y=a[i];
        float hX=(a[min(i+1,N)]-a[max(0,i-1)])/(dx*2);
        float hZ=j?(heights[i]-y)/dz:0;
        V n=normalized(V(-hX,1,-hZ));
        topH=max(y,topH-dx*.524f);
        float shade=step(.003f,.018f,topH-y);
        float dark=step(.003f,.096f,topH-y);
        float direct=step(.018f,.523f,dot(n,sun))*(1-shade);
        float tint=ns(x*93,z*112);
        V cool=V(146,157,172)+V(29)*n.y-V(72)*dark;
        V warm=V(249,249,251)+V(11)*n.y;
        V col=lerp(cool,warm,direct)*(1-.138f*b[i])+V(9)*tint;
        lower[i]={c.image({x,y,z})-V(x0,y0,0),col,depthChange[i]};
        if(i<N&&j){
          tri(upper[i],upper[i+1],lower[i]);
          tri(upper[i+1],lower[i+1],lower[i]);
        }
      }
      std::swap(a,heights);
      std::swap(upper,lower);
    }
    for(int j=0;j<h;j++)for(int i=0;i<w;i++){
      int x=x0+i,y=y0+j;
      if(x<0||x>=W||y<0||y>=H)continue;
      float amt=opa(i,j);if(amt<.002f)continue;
      if(depth(x,y)<boot.z-1.019f)continue;
      canvas(x,y)=lerp(canvas(x,y),rgb(i,j),amt);
      depth(x,y)=lerp(depth(x,y),nearest(i,j),amt);
    }
  }
  void track(const Landscape& land,Image& canvas,Grid& depth)const{
    for(int i=0;i<2*count;i++)crush(land,canvas,depth,i);
  }

  // Volume integration for close powder, clipped along a camera ray by the
  // actual snow and animal geometry. Noise is carried by the local eddy.
  void eddy(Image& dst,const Grid& depth,V center,V radius,float density,float age,float seed,float warmth)const{
    if(density<.005f)return;
    V p=c.image(center);
    float k=focal/(center.z-radius.z)*1.23f;
    float cast=screened(center);
    int x0=max(0,int(p.x-(radius.x+.16f*radius.z)*k)),x1=min(W-1,int(p.x+(radius.x+.16f*radius.z)*k));
    int y0=max(0,int(p.y-(radius.y+.16f*radius.z)*k)),y1=min(H-1,int(p.y+(radius.y+.16f*radius.z)*k));
    V freq=V(1/radius.x,1/radius.y,1/radius.z);
    V phase(seed*.719f+age*.42f,seed*1.542f-age*1.53f,seed*.54f-age*.42f);
    for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
      float hit=(depth(x,y)-center.z)*freq.z;
      if(hit<=-1.23f)continue;
      V d=c.ray(x,y);
      V q=(d*center.z+c.from()-center)*freq;
      V axis=d*radius.z*freq;
      float j=-dot(q,axis)/dot(axis,axis);
      float r2=norm2(q+axis*j);
      if(r2>=1.42f)continue;
      float r=safeSqrt((1.42f-r2)/norm2(axis));
      float first=j-r,last=min(hit,j+r);if(last<=first)continue;
      float sum=0,light=0;
      constexpr int steps=5;
      float dt=(last-first)/steps;
      for(int s=0;s<steps;s++){
        V pt=q+axis*(first+dt*(s+.5f));
        V h=pt*V(2.2f,1.65f,1.82f)+phase;
        float n=ns3(h),m=ns3(h*2.18f+V(n*.63f));
        float sand=ns3(h*6.67f+V(3.56f,2.49f,7.25f)+V(m*.76f));
        float dd=sat(.843f-norm2(pt)+.43f*n+.34f*m+.19f*sand);
        float aim=.58f+.37f*pt.x+.28f*pt.y+.34f*n+.17f*m;
        sum+=dd;light+=dd*aim;
      }
      if(sum<.005f)continue;
      float scatter=1-expf(-sum*dt*density);
      float sunlit=sat(light/sum+.149f-warmth*.124f-.356f*cast);
      V hue=lerp(V(99,114,137),V(257,257,258),sunlit);
      hue=lerp(hue,V(169,149,128),warmth*(1-sunlit));
      dst(x,y)=lerp(dst(x,y),hue,scatter);
    }
  }
  // Sintered crumbs thrown out by the rolling heel. Each is an irregular
  // rounded 3D flake that can obscure the ankle or pass behind it. Its
  // tumbling orientation, key light and partial extinction vary in flight.
  void crumb(Image& dst,const Grid& depth,V p,float radius,float seed,float age,float life)const{
    if(age<0||age>=life||p.y<-.014f)return;
    V q=c.image(p);
    float size=radius*focal/q.z;
    if(size<.18f)return;
    float opacity=step(life,.681f*life,age)*step(0,.036f,age)*sat(size*1.417f);
    float spin=age*(14.51f+seed*.061f)+seed;
    float aspect=.731f+.156f*cosf(.832f*spin);
    float ca=cosf(spin),sa=sinf(spin);
    float shade=screened(p);
    int x0=max(0,int(q.x-size-1)),x1=min(W-1,int(q.x+size+1));
    int y0=max(0,int(q.y-size-1)),y1=min(H-1,int(q.y+size+1));
    for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
      float dx=(x-q.x)/size,dy=(q.y-y)/size;
      float u=ca*dx-sa*dy,v=(sa*dx+ca*dy)/aspect;
      float r=norm2(V(u,v,0))+.171f*ns(u*1.7f+seed,v*2.3f,19);
      if(r>1.32f)continue;
      float h=safeSqrt(1-r);
      if(depth(x,y)<q.z-h*radius)continue;
      float alpha=sat(.51f+(1-r)*size*.672f)*opacity;
      V n=normalized(V(dx,dy,-h));
      float direct=step(-.171f,.463f,dot(n,sun));
      float glitter=ns(u*6,v*7,int(seed))*.139f;
      V color=lerp(V(127,142,167),V(255,255,255),sat(.24f+.791f*direct+glitter-.49f*shade));
      dst(x,y)=lerp(dst(x,y),color,alpha);
    }
  }
  void spray(Image& dst,const Grid& depth,const Stamp& mark,bool release)const{
    float start=release?mark.leave:mark.land;
    float elapsed=(c.frame-start)/30.f;
    if(elapsed<-.39f||elapsed>(release?2.79f:1.62f))return;
    Camera frame(start);Pose body(frame,mark.id);V pos=body.feet[mark.foot].centre;pos.y=0;
    float sz=body.size*(mark.id?.887f:1.f);
    float shadow=mark.foot%2?0.f:.25f;
    bool rear=mark.foot>=2;
    std::array<V,13> prints{};
    if(release){
      for(int k=0;k<=12;k++){
        Camera sample(start+3.4f*k);Pose actor(sample,mark.id);
        V bottom=actor.feet[mark.foot].centre;
        bottom.y=0;
        prints[k]=bottom;
      }
    }
    auto origin=[&](float t){
      if(!release)return pos;
      float u=clip(t*30/3.4f,0.f,11.999f);
      return lerp(prints[int(u)],prints[int(u)+1],frac(u));
    };
    Rng r(1041u+uint32_t(start+400)*7147u);
    // In a step the first powder is kicked forward by the toes. The larger
    // clouds are left hanging on either side as the curled foot comes free.
    int count=rear?7:mark.id>0?12:26;
    for(int i=0;i<count;i++){
      float flank=i%2?1.f:-1.f;
      float birthTime=release?r.between(.043f,1.146f):r.between(-.473f,.11f);
      float time=elapsed-birthTime;
      float q=r.get(),drift=r.between(.19f,.75f),speed=r.between(.167f,.726f);
      float birth=r.between(.064f,.154f),life=r.between(.516f,1.192f);
      float seed=r.between(1,239),weight=r.between(.45f,1.31f);
      if(time<0||time>=life)continue;
      float d=time/life;
      bool outward=i<21;
      V place=origin(birthTime)+V(flank*(outward?.402f+drift*time:.194f+time*drift),
              birth*.41f+time*speed*(1-.67f*d),-.492f+.984f*q-time*.276f)*sz;
      if(release)place.z-=.231f*time;
      else place.z+=.371f*step(-.21f,-.486f,birthTime);
      V radius=V(.183f+time*.499f,.117f+time*.399f,.22f+time*.443f)*sz;
      if(!outward)radius*=1.162f;
      if(!release)radius*=.937f;
      float a=step(0.f,.122f,time)*(1-d)*(1-.524f*d);
      if(!mark.id&&flank<0)a*=.614f;
      if(!mark.id&&flank>0)a*=1.461f;
      if(!mark.id&&mark.foot==0)a*=.883f;
      float warmth=.428f+shadow+.17f*(flank<0);
      if(rear)a*=.647f;
      eddy(dst,depth,place,radius,a*weight*(release?2.186f:1.493f)*(.878f+.122f*step(10.f,32.f,pos.z)),time,seed,warmth);
    }
    // The first burst is displaced laterally by the back of the pad and
    // the faster second burst rolls forwards at the toes. The pressure front
    // is left behind as the boot withdraws.
    if(mark.id<2&&!rear){
      Rng flakes(5317u+uint32_t(start+400)*7717u+release);
      int count=mark.id?54:236;
      for(int i=0;i<count;i++){
        float flank=(i%2)?1.f:-1.f;
        float seed=flakes.between(13.f,111.f);
        bool toe=(i%5)<3;
        float delay=release?flakes.between(.129f,.692f):
                     toe?flakes.between(-.211f,.163f):flakes.between(-.381f,-.11f);
        float t=elapsed-delay;
        float angle=toe?flakes.between(.07f,1.617f):flakes.between(1.081f,2.206f);
        float speed=flakes.between(.37f,1.593f);
        float up=flakes.between(.31f,2.179f)*(release?1.219f:.92f);
        float life=flakes.between(.234f,.697f);
        float b=flakes.between(.41f,2.61f);
        float size=.0017f+.0125f*powf(flakes.get(),4.351f);
        if(t<=0||t>=life)continue;
        float u=(1-expf(-t*b))/b;
        float rise=.024f+(up+9.81f/b)*u-9.81f*t/b;
        if(rise<-.014f)continue;
        float dx=flank*sinf(angle)*(.396f+u*speed);
        float dz=-.089f-cosf(angle)*(.489f+u*speed);
        if(release)dz-=.369f*u;
        V start=origin(delay);
        V loc=start+V(dx,rise,dz)*sz;
        crumb(dst,depth,loc,size*sz,seed,t,life);
      }
    }
    // Ice grains separate from each burst. Friction and gravity limit each
    // flight. A short projected streak integrates motion across the shutter.
    int grains=rear?146:mark.id?355:2038;
    for(int i=0;i<grains;i++){
      float a=r.between(-2.065f,2.065f),sx=sinf(a),sz0=-cosf(a);
      float birthTime=release?r.between(.071f,.884f):r.between(-.316f,.133f);
      float t=elapsed-birthTime;
      float radius=.00076f+.0073f*powf(r.get(),4.11f),drag=r.between(.59f,2.96f);
      float speed=r.between(.442f,2.223f),vertical=r.between(.33f,2.47f);
      float phase=r.get(),lit=r.get(),alpha=r.between(.29f,.86f);
      if(t<=0.f)continue;
      float u=(1-expf(-drag*t))/drag;
      float y=.035f+(vertical+9.81f/drag)*u-9.81f*t/drag;
      if(y<0)continue;
      V ball=origin(birthTime)+V(sx*(.367f+speed*u),y,sz0*(.387f+.85f*speed*u)-.142f-.23f*t)*sz;
      V screen=c.image(ball);
      V v=V(sx*speed*expf(-drag*t),(vertical+9.81f/drag)*expf(-drag*t)-9.81f/drag,sz0*speed*.65f*expf(-drag*t)-.12f);
      V trail=c.image(ball+v*((norm2(c.pupil)>0?.0041f:.011f)*sz))-screen;
      float rr=radius*sz*focal/screen.z;
      int samples=min(5,int(1+sqrtf(sq(trail.x)+sq(trail.y))*1.3f));
      V color=lerp(V(124,132,147),V(254,254,255),sat(.38f+.49f*lit+.27f*sx-.298f*screened(ball)));
      for(int j=0;j<samples;j++){
        V target=screen+trail*((j+phase)/samples-.5f);
        int x0=max(0,int(target.x-rr)),x1=min(W-1,int(target.x+rr+1));
        int y0=max(0,int(target.y-rr)),y1=min(H-1,int(target.y+rr+1));
        for(int yy=y0;yy<=y1;yy++)for(int xx=x0;xx<=x1;xx++){
          if(target.z>depth(xx,yy))continue;
          float coverage=min(1.f,1.6f*rr)*sat(rr+.498f-safeSqrt(sq(xx-target.x)+sq(yy-target.y)));
          dst(xx,yy)=lerp(dst(xx,yy),color,alpha*coverage/samples);
        }
      }
    }
  }
  // Snow carried on the sloping edge of the pad separates as the ankle
  // uncoils. Each flake inherits the velocity of its own attachment and
  // tumbles into the small wake behind it. Reconstruct the past pose at
  // emission instead of moving the grains along with the present ankle.
  void shed(Image& dst,const Grid& depth,const Stamp& mark)const{
    float elapsed=(c.frame-mark.leave)/30.f;
    if(elapsed<.051f||elapsed>2.683f||mark.id>1||mark.foot>1)return;
    float side=mark.foot?1.f:-1.f;
    for(int j=0;j<27;j++){
      float delay=(j+.861f)/15.f;
      float t=elapsed-delay;
      if(t<0||t>=.786f)continue;
      float frame=mark.leave+30*delay;
      Camera sample(frame),prev(frame-.66f);
      Pose a(sample,mark.id),b(prev,mark.id);
      const Foot& p=a.feet[mark.foot];
      const Foot& q=b.feet[mark.foot];
      float speed=step(.008f,.127f,p.phase)*step(.926f,.748f,p.phase);
      if(speed<.01f)continue;
      Rng rng(mixbits(uint32_t(mark.leave+300)*193u+j*2977u));
      float angle=rng.between(-1.873f,1.873f);
      V offset=V(.354f*sinf(angle),rng.between(.024f,.081f),-.083f-.399f*cosf(angle))*a.size;
      V origin=p.orient(offset,p.facing(side,a.turn));
      V last=q.orient(offset,q.facing(side,b.turn));
      V vel=(origin-last)*(30.f/.66f);
      float alpha=speed*step(-.047f,.047f,origin.y)*step(0,.084f,t)*step(.774f,.277f,t);
      if(alpha<.016f)continue;
      float approach=1-expf(-2.71f*t);
      V wind=vel*(.193f*approach)+V(rng.signed1()*.121f,.041f,.071f)*approach;
      V center=origin+wind;center.y=max(.012f,center.y-1.273f*t*t);
      float r=(.071f+.267f*t)*a.size;
      float weight=alpha*(mark.id?.268f:.518f);
      eddy(dst,depth,center,V(r*1.16f,r*.678f,r*1.31f),weight,t,rng.get()*18.3f,.613f);
      for(int k=0;k<11;k++){
        float drag=rng.between(.79f,3.118f);
        float u=(1-expf(-drag*t))/drag;
        V dv=vel*rng.between(.386f,.957f)+V(rng.signed1()*.541f,rng.signed1()*.47f,rng.signed1()*.42f);
        V loc=origin+dv*u;
        loc.y+=9.81f*(u-t)/drag;
        float size=.00161f+.0124f*powf(rng.get(),3.171f);
        crumb(dst,depth,loc,size*a.size,rng.get()*148.f,t,.632f);
      }
    }
  }
  // A broad moving foot entrains a thin sheet of loose snow even
  // between toe-off and the next stamp. Sample the changing pressure
  // under the turned sole and leave the disturbed powder in world space.
  // Only part of the horizontal momentum survives in the wake.
  void wake(Image& dst,const Grid& depth,const Stamp& mark)const{
    if(mark.id==2||mark.foot>=2)return;
    float since=c.frame-mark.leave;
    if(since<4||since>75)return;
    float side=mark.foot?1.f:-1.f;
    for(int j=0;j<30;j++){
      float age=(since-(4+1.781f*j))/30.f;
      if(age<0||age>.638f)continue;
      float birth=mark.leave+4+1.781f*j;
      Camera sample(birth),previous(birth-.73f);
      Pose body(sample,mark.id),before(previous,mark.id);
      const auto &ft=body.feet[mark.foot];
      const auto &last=before.feet[mark.foot];
      float gain=step(.071f,.311f,ft.phase)*step(.971f,.779f,ft.phase);
      if(gain<.002f)continue;
      Rng r(mixbits(199343u+uint32_t(mark.land+300)*157u+j*571u));
      float wing=j%2?1.f:-1.f;
      float front=step(.217f,-.178f,ft.pitch);
      V d=body.size*V(wing*r.between(.111f,.287f),.021f,
                     r.between(-.111f,.05f)+lerp(.127f,-.389f,front));
      V origin=ft.orient(d,ft.facing(side,body.turn));
      V vel=(origin-last.orient(d,last.facing(side,before.turn)))*(30.f/.73f);
      float clearance=step(.596f,.054f,origin.y/body.size);
      float speed=step(.091f,2.741f,norm(vel));
      float lift=(.054f+.224f*speed)*body.size;
      float drag=(1-expf(-age*4.5f))/4.5f;
      V center=origin+vel*(.617f*drag);
      center.x+=wing*(.128f+drag*r.between(.433f,1.072f))*body.size;
      center.z+=body.size*r.between(-.344f,-.129f);
      center.y=(.031f+lift*age*1.837f)*step(.934f,.391f,age);
      float alive=step(0,.099f,age)*step(.63f,.21f,age);
      float weight=gain*speed*clearance*alive*r.between(1.443f,2.386f);
      if(weight<.006f)continue;
      float extent=r.between(.161f,.238f)*body.size+age*.571f;
      float height=extent*(.327f+.291f*clearance);
      eddy(dst,depth,center,V(extent,height,1.226f*extent),
        weight*(mark.id?.719f:1.389f),age,r.get()*73.6f,.736f);
      for(int k=0;k<12;k++){
         V throwSpeed=vel*r.between(.116f,.711f);
         throwSpeed.x+=wing*r.between(.161f,.881f);
         throwSpeed.y=body.size*r.between(.271f,1.139f);
         V now=V(origin.x,.023f,origin.z)+throwSpeed*drag;
         now.y+=9.81f*(drag-age)/4.5f;
         float scale=body.size*r.between(.0017f,.0071f)*clearance;
         crumb(dst,depth,now,scale,r.get()*139.f,age,.561f);
      }
    }
  }
  void flurries(Image& dst,const Grid& depth)const{
    for(int i=0;i<2*count;i++){
      Stamp stamp=markAt(i);
      spray(dst,depth,stamp,false);
      spray(dst,depth,stamp,true);
      shed(dst,depth,stamp);
      wake(dst,depth,stamp);
    }
    // The breath of a running animal condenses briefly. Each wisp keeps
    // the position at emission, rises with the entrained air and thins.
    for(int id=0;id<2;id++){
      float t=c.seconds;
      for(int k=0;k<9;k++){
        float birth=floorf(t*12.f)/12.f-k/12.f;
        float age=t-birth;
        float pulse=step(.15f,.86f,cosf(birth*2.267f+.162f*id+1.19f));
        float alpha=step(0,.146f,age)*step(.711f,.181f,age)*pulse;
        if(alpha<.04f)continue;
        Camera past(birth*30);
        Pose animal(past,id);
        V nose=animal.proboscis;
        float t0=1-expf(-age*4.4f);
        V cloud=nose+V(.187f*t0+.11f*age,-.22f*t0+.193f*sq(age),-.18f*t0-.19f*age);
        cloud.y=max(.023f+.039f*age,cloud.y);
        float r=.061f+.313f*age;
        eddy(dst,depth,cloud,V(r*1.242f,r*.849f,r*1.097f),.091f*alpha,age,13.832f+birth,.23f);
      }
    }
    // Light brushes from the proboscis only when it comes close to the snow.
    Pose a(c,0);
    float active=step(.197f,.041f,a.proboscis.y);
    if(active>.009f){
      for(int i=0;i<5;i++){
        float t=i*.2f;
        V pos=a.proboscis+V(.231f*ns(17.2f,t*9),.027f*t,.165f*ns(11.17f,t*8));
        pos.y=.024f+.067f*t;
        eddy(dst,depth,pos,V(.154f,.058f,.174f),.196f*active,c.seconds,8.19f+i*1.31f,.714f);
      }
    }
  }
};
