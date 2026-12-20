#pragma once
#include "backdrop.hpp"
#include "spectrum.hpp"
inline WindSea wind;
// Shortest horizontal distance to the actual exposed rock and to the headlands.
// The two wetting fronts are derived from the scene's geometry once at launch.
struct CoastDistance{
 static constexpr float scale=2.6f;
 static constexpr int w=1170,h=1064;

 static constexpr float remoteScale=1.17f;
 static constexpr int outerW=738,outerH=1452;
 vector<float> all,wall,bed,outer;
 static V proj(V p){return {(p.x+212)*scale,(p.y-84)*scale,512-p.z};}
 static V farProjection(V p){return {(p.x+82)*remoteScale,(p.y-486)*remoteScale,512-p.z};}
 void distances(const Buffer &map,vector<float>& d,float edge,float resolution=scale){
  int w=map.w,h=map.h;
  d.resize(w*h);
  for(int j=0;j<h;++j)for(int i=0;i<w;++i){
   int k=j*w+i;
   float a=map.depth[k]<512-edge?0:300;
   if(i>0)a=min(a,d[k-1]+1);
   if(j>0){
    a=min(a,d[k-w]+1);
    if(i>0)a=min(a,d[k-w-1]+1.4142f);
    if(i+1<w)a=min(a,d[k-w+1]+1.4142f);
   }
   d[k]=a;
  }
  for(int j=h-1;j>=0;--j)for(int i=w-1;i>=0;--i){
   int k=j*w+i;
   float a=d[k];
   if(i+1<w)a=min(a,d[k+1]+1);
   if(j+1<h){
    a=min(a,d[k+w]+1);
    if(i>0)a=min(a,d[k+w-1]+1.4142f);
    if(i+1<w)a=min(a,d[k+w+1]+1.4142f);
   }
   d[k]=a;
  }
  for(auto& f:d)f/=resolution;
 }
 CoastDistance(const Scene &s){
  Buffer map(w,h,false);
  for(auto tri:s.tris){
   V p=s.verts[tri.a].p;
   if(p.y>530||p.y<65||p.x<-259)continue;
   map.raster<false>(proj(p),proj(s.verts[tri.b].p),proj(s.verts[tri.c].p));
  }
  bed.resize(w*h);
  for(int i=0;i<w*h;i++)bed[i]=512-map.depth[i];
  distances(map,all,.28f);distances(map,wall,6.2f);
  // The outer reefs lie beyond the breaker simulation. A second top-down
  // projection preserves their individual waterline and lee for the swell.
  Buffer outerMap(outerW,outerH,false);
  for(auto tri:s.tris){
   V p=s.verts[tri.a].p;
   if(p.y<462||p.x<-106||p.x>577||p.y>1740)continue;
   outerMap.raster<false>(farProjection(p),farProjection(s.verts[tri.b].p),farProjection(s.verts[tri.c].p));
  }
  distances(outerMap,outer,.37f,remoteScale);
 }
 float reef(V point)const{
  V p=farProjection(point);
  int x=int(floorf(p.x)),y=int(floorf(p.y));
  if(x<0||x>=outerW-1||y<0||y>=outerH-1)return 122;
  const float* a=&outer[y*outerW+x];
  float value=mix(mix(a[0],a[1],p.x-x),mix(a[outerW],a[outerW+1],p.x-x),p.y-y);
  return value+26*S(26,1,p.x)+29*S(21,0,p.y);
 }
 void lookup(float x,float y,float& dr,float& dc)const{
  V p=proj({x,y,0});
  int u=int(p.x),v=int(p.y);
  if(u<0||v<0||u>=w-1||v>=h-1){dr=dc=108;return;}
  auto rr=[&](const vector<float>& d){
   const float* a=&d[v*w+u];return mix(mix(a[0],a[1],p.x-u),mix(a[w],a[w+1],p.x-u),p.y-v);
  };
  dr=rr(all);dc=rr(wall);
 }
};
constexpr V normalWave{-.84549f,.53399f,0};
constexpr V spanWave{.53399f,.84549f,0};
// The first part of the crest loses momentum on the shallow reef. Deeper
// water lets the eastern end catch up as the drone comes round the point.
inline float crestTime(float at){
 return 1.08f+.0056f*(at-125)+1.18f*pulse(at,227,36)+.18f*sinf(at*.097f)+.31f*pulse(at,149,30)-.28f*S(135,113,at);
}
inline float swellDistance(float t){
 return 23.36f+11.36f*t-.29f*t*t-4.52f*S(1.65f,4.14f,t)+1.71f*S(5.31f,7.71f,t);
}
inline float swellVelocity(float t){return 30.f*(swellDistance(t+1.f/60)-swellDistance(t-1.f/60));}
// The inshore wing outruns the rest across the narrow submerged channel.
// It folds back into the lee of the shelf as the central bore catches up.
inline float refraction(float a,float t){
 float lead=4.43f*S(144,113,a)*S(.65f,2.13f,t)*S(7.64f,4.61f,t);
 float wrap=4.34f*S(119,86,a)*S(1.53f,4.14f,t);
 float shoal=2.13f*pulse(a,163,22)*pulse(t,5.97f,1.52f);
 float channel=1.93f*pulse(a,119,24)*S(.87f,1.86f,t)*S(5.77f,3.45f,t);
 float refloat=3.17f*pulse(a,134,48)*S(6.67f,8.37f,t);
 return lead+wrap-shoal+channel+refloat;
}
inline float phaseAt(float at,float t){
 float deep=swellDistance(t);
 float turn=.00035f*sq(at-211);
 float reef=S(169,101,at)*(.61f+.87f*t);
 float rip=.93f*sinf(at*.039f+.42f*t)+.44f*sinf(at*.112f-.52f*t);
 rip+=S(3.6f,7.88f,t)*(.81f*sinf(at*.083f+t*.76f)+.52f*sinf(at*.211f-.53f*t));
 float lead=turn-reef+rip+refraction(at,t)+1.31f*pulse(at,216,51);
 return deep+min(lead,7.47f);
}
// The short western breaker precedes the long outside line. Its upper
// flank encounters the shelf first and rotates as the rest runs into it.
inline float shelfPhase(float a,float t){
 float time=t-2.79f;
 float travel=time<0?time*17.62f:36.1f*(1-expf(-.641f*time));
 float bend=a-121;
 float curve=(.304f*bend+.0127f*bend*bend)*S(2.92f,6.27f,t);
 return 129.43f+travel+4.86f*S(4.44f,8.12f,t)-curve+.55f*sinf(a*.31f+.67f*t)+.23f*sinf(a*.86f-t*1.38f);
}
inline float shelfGrowth(float t){return S(1.43f,3.08f,t)*(1-.73f*S(5.38f,7.89f,t));}
inline float shelfBreadth(float t){return 10.4f+11.1f*S(3.49f,5.94f,t);}
inline float shelfChurn(float a,float t){
 return pulse(a,121.8f,shelfBreadth(t))*shelfGrowth(t);
}
#include "surge.hpp"
struct Wave{
 V at;
 float d,age;
};
inline Wave surface(V p,float t,const CoastDistance& dist,const Surge* response=nullptr){
 float x=p.x,y=p.y;
 float along=dot(p,spanWave),d=dot(p,normalWave)-phaseAt(along,t);
 float age=t-crestTime(along);
 float splash=0;
 float dr,dc;dist.lookup(x,y,dr,dc);
 float swash=S(6.5f,.0f,dr)*(.59f+.71f*sinf(t*1.54f+x*.29f-y*.17f)+1.1f*fb(x*.42f+.42f*t,y*.51f+.71f*t,3));
 float swirlForce=S(38,0,dc)*gate(y,153,347,28);
 float waveFade=S(393,298,y)*S(76,110,y);
 if(d>-35&&d<17&&waveFade>0){
  float b=S(-.46f,.85f,age);
  float rise=S(.48f,2.78f,age);
  float rough=fb(.19f*along-t*.51f,.23f*d+t*1.5f,3);
  d+=.47f*N(along*.27f,t*.41f)+rough*.58f*b+.7f*b*N(.063f*along,t*.31f);
  float power=(1-.64f*S(224,287,along)*S(1.46f,3.87f,t))*S(357,231,along);
  float amp=(2.17f+1.33f*b+.48f*sinf(along*.092f+t*.92f)-.41f*S(2.1f,6.5f,age))*power;
  float roll=bell(d/(d>0?5.5f+2.f*rise:15.f));
  float cap=bell(d/(d>0?2.8f+1.9f*rise:4.8f+2.7f*rise));
  float h=amp*(.71f*roll+.29f*cap)-1.09f*bell((d-7.8f)/8)-.7f*bell((d+16)/13);
  h+=b*(.96f*rough+.59f*fb(.74f*along+t,.52f*d+1.85f*t,2))*bell((d+3)/11);
  h+=1.27f*rise*bell((d+8)/12)*pulse(along,138,37);
  h+=.49f*b*fb(.23f*along-t*.31f,.41f*d+.78f*t,3)*bell((d+8)/12);
  float push=(.63f+1.41f*b-.46f*rise)*bell((d+.64f)/3.81f)*power;
  p+=normalWave*(push*waveFade);
  splash+=h*waveFade;
 }
 if(along>82.f&&along<165.f&&y<278.f){
  float g=dot(V(x,y,0),normalWave)-shelfPhase(along,t);
  float b=shelfChurn(along,t);
  float strength=S(1.39f,3.09f,t)*pulse(along,121.f,19.f)*(1-.64f*S(5.26f,7.47f,t));
  float shelf=fb(along*.19f-.62f*t,g*.27f+.79f*t,3);
  float lift=1.26f*strength+1.28f*b-.85f*S(5.31f,8.21f,t)*b;
  lift+=1.06f*shelf*b;
  lift*=1-.21f*sin(along*.51f-.71f*t)*b;
  float rough=fb(along*.24f-t*.47f,g*.31f+t*.76f,3);
  float fold=bell((g+.54f*rough)/(g>0?3.48f:5.86f));
  float spray=.48f*b*bell((g+4.3f)/10.6f)*rough;
  float crest=bell((g+.93f+rough*.73f)/2.48f);
  splash+=fold*(lift+.64f*rough*strength)+spray-.23f*strength*bell((g+8)/7);
  splash+=crest*b*(.67f+.94f*fb(.41f*along+.34f*t,.57f*g+.83f*t,3));
  p+=normalWave*(fold*(.43f*strength+.48f*b));
 }
 if(y>390&&y<820){
  float b=beachDistance(x,y);
  float g=frac((b+2.31f*t+.97f*sinf(y*.078f+.31f*t))/42+.5f)-.5f;
  splash+=1.67f*bell(g/.18f)*gate(b,0,85,15)*gate(y,455,727,42);
 }
 if(y>516&&x>-57){
  float reef=dist.reef(p);
  if(reef<21.f){
   float phase=.51f*x-.39f*y+1.8f*t;
   float cross=fb(x*.31f-t*.36f,y*.17f+.39f*t,3);
   float rim=S(18,1,reef);
   splash+=rim*(.31f+.49f*cross+.44f*sin(phase-.42f*reef));
   splash+=.37f*rim*rim*sinf(phase*1.71f+.31f*cross);
  }
 }
 float sea=.13f*sinf(x*.31f-y*.12f+t*1.6f)+.12f*sinf(y*.54f+.15f*x-.83f*t)+.27f*fb(x*.137f+t*.36f,y*.138f,3);
 p.z=splash+(sea+wind.swell.read(x,y).z)*S(890,355,y)+swash+.57f*swirlForce*fb(x*.22f+t*.62f,y*.42f+1.2f*t,3);
 if(response&&dr<32)p.z+=response->height(p.x,p.y);
 return {p,d,age};
}
// Displaced parametric sea mesh. Triangles are allocated where the camera can
// see a metre of surface. The crest breaks over the face and occludes its foot.
void displaceSea(Buffer& dst,const Camera& cam,const CoastDistance& dist,const Surge& response,float t,int jump,float from=0,float to=0){
 int n=dst.w/jump+5;
 vector<V> line(n),attrib(n);
 auto draw=[&](V a,V b,V c,V ca,V cb,V cc){
  // An affine depth gradient suffices over the short edges near the camera.
  dst.raster<true>(a,b,c,ca,cb,cc);
 };
 for(int j=-6;j<dst.h+dst.h/5;j+=jump){
  V topLeft,bottomLeft,tl,bl;
  for(int i=0;i<n;++i){
   int x=(i-2)*jump;
   V q=cam.plane(x,j);
   Wave ww=surface(q,t,dist,&response);
   if(to>from&&ww.d>-22&&ww.d<12){
    float a=dot(q,spanWave);
    float area=gate(a,from+8,to-10,7)*gate(ww.d,-12,5.9f,4.41f);
    float life=t-crestTime(a);
    float turned=S(-.41f,.49f,life);
    ww.at.z=mix(ww.at.z,min(ww.at.z,-.81f),area*S(.39f,1.17f,t)*turned);
   }
   V bot=cam.project(ww.at),attribBot={-8000,ww.d,ww.age};
   // The geodesic horizon remains at infinity.
   if(cam.ray(x,j).z>=-.012f)bot={float(x),float(j),7200};
   V top=line[i],attribTop=attrib[i];
   if(j>-6&&i){
    if(max(top.z,bot.z)>90.f){
     draw(topLeft,top,bot,tl,attribTop,attribBot);
     draw(topLeft,bot,bottomLeft,tl,attribBot,bl);
    }
   }
   line[i]=bot;attrib[i]=attribBot;
   topLeft=top;bottomLeft=bot;tl=attribTop;bl=attribBot;
  }
 }
}
// Distances to adjacent turbulent cells. Only their moving interfaces retain
// bright bubbles when a raft of foam starts breaking up.
inline float cellular(float x,float y){
 int ix=int(floorf(x)),iy=int(floorf(y));
 x-=ix;y-=iy;
 float a=8,b=9;
 for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
  u32 k=hash32(u32(ix+i)+u32(iy+j)*49681u);
  float d=sq(i+.072f+.856f*float(k&65535)/65536-x)+sq(j+.072f+.856f*float(k>>16)/65536-y);
  b=min(b,max(a,d));a=min(d,a);
 }
 return sqrtf(b)-sqrtf(a);
}
inline float sqdist(float x,float y,float a,float b){return sq(x-a)+sq(y-b);}
struct Foam {
 float lace,white,net,fine,mist;
};
// Three differently sized eddies wrinkle a foam cell. A longer-lived broken
// network transports white tendrils over the flatter pools between impacts.
// Distort both sides of each advancing sheet on different scales. A
// persistent body survives the broken white filaments at its edges.
inline Foam foamPattern(float x,float y,float t,float speed){
 float tx=x+t*speed*.72f,ty=y-t*speed*.71f;
 float a=fb(tx*.096f+t*.063f,ty*.106f,3);
 float b=fb(ty*.117f-51,tx*.115f+t*.054f,3);
 float u=tx+3.11f*b+1.43f*a,v=ty+2.94f*a-1.6f*b;
 float c=fb(u*.319f+t*.12f,v*.294f-t*.13f,3);
 float e=fb(v*.378f+19,u*.297f+t*.21f,3);
 u+=.92f*e+.43f*c;v+=.91f*c-.57f*e;
 float fine=fb(u*.89f+t*.34f,v*.94f,3);
 float fuzz=N(x*3.17f+.27f*t,y*3.29f-.49f*t);
 float k=cellular(u*.22f+t*.033f+fine*.067f,v*.194f+u*.12f+e*.109f+fine*.061f);
 float small=cellular(.49f*u+.093f*t+.163f*fine,.43f*v+.092f*u+.079f*c);
 float line=fabsf(N(u*.39f+t*.068f,v*.41f-t*.08f)+.19f*fine+.055f*fuzz);
 float lace=max(S(.092f,.003f,k),S(.112f,.006f,line)*(.56f+.29f*b));
 lace=max(lace,S(.104f,.003f,small)*(.38f+.31f*e+.27f*abs(fine)));
 float veil=max(1-S(.004f,.169f,k),.47f*S(.178f,.009f,small));
 float body=.245f*a+.205f*b+.165f*c+.149f*e+.168f*fine+.087f*fuzz;
 return {lace,body,veil,fine,fuzz};
}
#include "wash.hpp"
// The rocks and warm hills are seen reflected in the back of the bay. A
// second perspective pass below the mean waterline supplies the directions
// visible to a smooth surface. Short waves scatter this image.
struct Reflection{
 int scale;
 Buffer sky;
 Reflection(const Scene &scene,const Camera& cam,int div):scale(div),sky(cam.w/div,cam.h/div){
  Camera mirror=cam;
  mirror.f/=scale;mirror.w=sky.w;mirror.h=sky.h;
  mirror.o.z*=-1;mirror.R.z*=-1;mirror.U.z*=-1;mirror.F.z*=-1;
  sky.paint(scene,mirror);
 }
 V sample(float x,float y,float d,V fallback)const{
  int i=int(x/scale+.5f),j=int(y/scale+.5f);
  if(i<0||j<0||i>=sky.w||j>=sky.h)return fallback;
  int k=i+j*sky.w;
  if(sky.depth[k]+.2f<d||sky.depth[k]>4200)return fallback;
  return mix(sky.color[k],fallback,.39f);
 }
};
// A wind-aligned wave train is superimposed on two longer swells. Distinct
// phase speeds spread the reflections without changing their average colour.
inline V glitter(V ray,V p,float t,float depth,const Camera& cam,const Reflection& sky,int sx,int sy,float distance){
 float x=.9689f*p.x+.2474f*p.y,y=.9689f*p.y-.2474f*p.x;
 float m=depth/cam.f;
 float horizon=-ray.z/sqrtf(len2(ray));
 float drift=N(x*.077f,y*.117f-t*.39f);
 float swell=.66f*N(.14f*x+.078f*y-.31f*t,.37f*y-.07f*x-t*.51f)+.34f*N(.39f*x+.11f*y+t*.21f,.63f*y-.23f*x-.68f*t);
 float q=y+.64f*drift+.18f*swell;
 float r1=N(.49f*x+.07f*q+t*.29f,1.03f*q-.31f*x-.84f*t);
 float r2=N(.64f*x-.16f*q-.41f*t,1.96f*q+.37f*x-1.09f*t);
 float r3=N(1.13f*x+.51f*q+.57f*t,3.37f*q-.92f*x-1.48f*t);
 float r4=N(1.73f*x-.63f*q-.42f*t,5.32f*q+.43f*x-1.64f*t);
 float ripples=.19f*drift+.33f*swell+.31f*r1+.27f*r2*S(.77f,.24f,m)+.23f*r3*S(.51f,.13f,m)+.15f*r4*S(.34f,.07f,m);
 // The ellipse covered by a sensor pixel grows faster along the
 // direction of sight. Integrate small capillaries across that footprint.
 float footprint=m*sqrtf(1.f/max(.061f,horizon));
 V facet=wind.read(p,footprint);
 V normal=norm(V(-facet.x,-facet.y,1));
 V direction=norm(ray);
 float incidence=sat(-dot(normal,direction));
 float gradient=incidence-horizon;
 float steep=horizon+.047f*ripples+.009f*r1+.34f*gradient;
 float skyGlow=1-S(.035f,.386f,steep);
 float pale=S(.15f,.083f,steep);
 V reflected=mix(V(26,32,42),V(213,219,224),skyGlow);
 reflected=mix(reflected,V(237,234,230),pale);
 float deep=S(.27f,.48f,steep);
 V base=mix(reflected,V(2.7f,6.5f,10.7f),deep);
 float bank=S(41,-10,p.x)*gate(p.y,114,242,76);
 float green=S(321,178,p.y)*bank;
 base=mix(base,V(2,32,30)+V(3,9,7)*drift,green*.88f);
 float coast=S(438,693,p.y)*S(191,75,p.x);
 float haze=S(339,498,p.y)*S(222,112,p.x);
 V air=mix(V(101,118,136),V(219,216,205),S(.31f,.08f,horizon));
 if(haze>.001f||distance<48){
  float reach=sat(.77f*haze+.42f*S(48,2,distance));
  float a=cam.f*(.030f+.039f*S(208,582,p.y));
  V mirror=sky.sample(sx+a*(.54f*swell+.41f*r1-3.86f*facet.x),sy+a*(.67f*ripples+.12f*r2+4.71f*facet.y),depth,air);
  float factor=.34f*reach*sat(1.11f-ripples);
  base=mix(base,mirror,factor);
 }
 base=mix(base,V(174,126,98),.37f*coast);
 base*=1-.073f*gate(p.y,352,505,86);
 float fog=S(587,755,p.y)*gate(p.x,3,129,77);
 base=mix(base,V(144,143,145),.23f*fog);
 base+=V(5,6,8)*(swell+.92f*r1+.62f*r2+.43f*r3+.36f*r4)*(1-pale);
 base+=V(24,26,29)*sq(sat(2.04f*ripples+.07f))*S(.54f,.19f,horizon)*(1-pale);
 base+=V(3.45f,4.14f,6.12f)*gate(p.y,110,291,53);
 float steel=S(334,205,p.y);
 base*=1+.23f*ripples*steel;
 float shine=powf(1-incidence,5.f);
 float flatSpecular=powf(1-horizon,5.f);
 float windward=gate(p.y,98,310,57);
 float shineDelta=min(.27f,max(-.18f,shine-flatSpecular));
 base+=V(81,94,113)*(shineDelta*windward);
 float glint=powf(sat(.37f-4.44f*gradient+.23f*r2+.16f*r3),4.f);
 base+=V(10,11,14)*glint*windward;
 base+=V(2.2f,1.8f,1.7f)*windward;
 base+=V(12,14,14)*gradient*S(226,379,p.y);
 base+=V(6,7,8)*sat(-4.3f*gradient)*S(291,421,p.y);
 if(p.y<572)base=anglingLight(p,normal,direction,base,t,m,swell,gradient,ripples);
 base*=1-.21f*gate(p.y,98,193,63)*S(33,83,p.x)*S(3.77f,7.24f,t);
 float distanceTint=S(666,1037,p.y);
 if(distanceTint>0){
  float sheet=fb(p.x*.011f+.08f*t,p.y*.066f-.21f*t,3);
  float distantSwell=fb(ray.x*3.1f+.07f*t,81.f*ray.z+.21f*t,4);
  float rim=S(.041f,.102f,horizon);
  float tones=S(-.68f,.47f,distantSwell+.28f*sheet);
  V bank=mix(V(223,220,222),V(252,244,232),tones);
  bank+=V(7,9,11)*rim*sheet;
  bank+=V(11,9,6)*S(.19f,.53f,sheet+.51f*drift+.31f*r1);
  bank-=V(11,7,1)*sq(S(-.13f,-.57f,distantSwell))*(1-rim);
  base=mix(base,bank,distanceTint*.91f);
 }
 float sunPath=spot(p,394,640,179,250);
 float pearl=gate(p.y,498,679,218)*S(115,334,p.x);
 base+=V(37,38,39)*sunPath*(.47f+.91f*ripples);
 base+=V(19,21,27)*pearl*(.63f+.67f*ripples+.42f*swell);
 base-=V(12,7,1)*spot(p,167,686,102,93)*(.68f+.51f*swell+.31f*r1);
 base+=V(18,17,13)*spot(p,89,647,113,107)*sat(.34f+.57f*ripples+.48f*r1);
 base*=1-.23f*spot(p,111,809,117,109);
 base*=1-.22f*spot(p,188,861,131,119);
 float lip=S(523,618,p.y)*S(955,809,p.y);
 if(lip>.0001f){
  float shoulder=S(.71f,.09f,fabsf(r2+drift*.53f));
  base+=V(26,21,17)*S(.34f,.73f,r1+ripples+.38f*swell)*shoulder*lip;
 }

 return base;
}
struct WaveTail{
 float age,width,lip,root;
 WaveTail(float a,float t,float localAge){
  // The rocks pull the swash into islands. Short crests catch up where
  // the bottom rises, and the lee of the tall stack stays sheltered.
  float shadow=pulse(a,222,35);
  float delay=1.61f+.0018f*(a-131)+.27f*pulse(a,151,24)+1.72f*shadow-.39f*S(136,113,a);
  float speed=7.49f+.89f*pulse(a,186,19)-.87f*pulse(a,154,20)-1.56f*shadow;
  age=max(0.f,t-delay);
  width=1.43f+speed*age*S(.03f,2.13f,age);
  width+=S(4.41f,7.65f,t)*(15.9f*pulse(a,144,36)+6.3f*pulse(a,219,22));
  width+=4.41f*pulse(t,4.61f,1.63f)*gate(a,132,198,33);
  width+=S(3.34f,6.13f,t)*(2.61f*pulse(a,133,27)+1.61f*pulse(a,192,24));
  width-=3.43f*pulse(t,2.14f,.91f)*pulse(a,171,47);
  width*=(1+.053f*N(a*.081f,t*.33f))*(1-.121f*S(4.73f,8.36f,t));
  width+=1.37f*S(3.1f,5.71f,t)*pulse(a,153,69);
  width+=6.84f*pulse(t,4.31f,3.37f)*S(141,112,a);
  width-=2.83f*pulse(t,2.73f,1.37f)*pulse(a,147,29);
  width-=3.62f*pulse(t,5.86f,1.2f)*pulse(a,163,24);
  width-=2.71f*pulse(t,5.13f,4.33f)*pulse(a,227,26);
  width-=4.51f*S(6.13f,8.21f,t)*pulse(a,126,41);
  lip=S(-.08f,.86f,localAge);
  root=S(1.25f,4.62f,localAge);
 }
};
inline V shadeWater(const Camera& cam,const CoastDistance& coast,const Surge& response,const Reflection& sky,float t,int x,int y,float z,V attr){
 V ray=cam.ray(x,y),p=cam.o+ray*z;
 float u=p.x,v=p.y,d=attr.y,age=attr.z;
 if(z>4400.f){
  float elevation=-ray.z;
  V sky=mix(V(245,221,195),V(236,234,232),S(-.034f,.014f,elevation));
  sky+=V(4,5,6)*fb(ray.x*1.7f,ray.z*155.f,4);
  return sky;
 }
 float dr,dc;coast.lookup(u,v,dr,dc);
 float macro=fb(u*.063f+.12f*t,v*.076f,3);
 float along=dot(p,spanWave);
 float reef=v>517&&u>-58?coast.reef(p):108;
 V c=glitter(ray,p,t,z,cam,sky,x,y,min(dc,reef));
 // Three receding foam lines across the sand. Sunlight warms the outer one.
 if(v>352){
  if(v<877){
   float b=beachDistance(u,v);
   float sand=gate(v,447,705,69)*gate(b,-6,81,16);
   float mist=N(u*.79f+.08f*t,v*.83f+t);
   float cross=fb(u*.049f+.089f*t,v*.063f+.31f*t,3);
   float curl=fb(u*.117f-.27f*t,v*.131f+.34f*t,3);
   float foamNoise=fb(u*.33f+.57f*t,v*.43f+.74f*t,4);
   float shoreRipples=fb(u*.236f+.22f*t,v*.24f+.32f*t,3);
   float white1=3.43f-1.21f*t+3.7f*sinf(.047f*v+.29f*t);
   float white2=47.1f-2.31f*t+2.61f*sinf(.028f*v+.26f*t);
   float white3=94.6f-3.8f*t+4.71f*sinf(.038f*v-.43f*t);
   float displaced=b+2.91f*macro+.64f*curl+1.47f*cross;
   float foam=2.41f*foamNoise+.97f*mist+1.23f*curl;
   float wave1=S(4.6f,-1.33f,white1-displaced+foam)*S(22,8,displaced-white1+1.37f*foam);
   float wave2=S(2.7f,-1.31f,white2-displaced+foam)*S(24,9,displaced-white2+2.33f*foam);
   float wave3=S(2.3f,-1.71f,white3-displaced+foam)*S(16,6,displaced-white3+1.31f*foam);
   float field=sat(.43f+.43f*mist+.71f*curl+.41f*cross);
   float beach=sat(wave1+wave2+wave3)*gate(v,431,728,63);
   beach*=.79f+.21f*field+.11f*shoreRipples;
   float sun=gate(b,-26,97,27)*gate(v,409,730,47);
   c=mix(c,V(206,151,114)+V(14,8,3)*shoreRipples,sun*(.61f+.23f*cross));
   c=mix(c,V(145,159,166),S(19,-7,b)*.61f*sun);
   V haze=mix(V(165,183,205),V(250,240,229),S(1,42,b));
   haze+=V(11,13,17)*foamNoise+V(18,14,9)*cross+V(9,8,6)*curl;
   c=mix(c,haze,sat(beach));
   float crest=sat(bell((displaced-white1-2)/2.3f)+bell((displaced-white2-2)/2.9f)+bell((displaced-white3-2)/2.31f));
   c+=V(17,19,23)*sat(crest*beach);
   float wetShore=spot(p,137,744,76,84);
   c=mix(c,V(139,81,43),wetShore*.76f);
   c+=V(13,10,7)*shoreRipples*wetShore;
   c*=1-.29f*spot(p,107,773,51,72);
  }
  if(reef<44){
   float orbit=.42f*sinf(.61f*t+.39f*u)+.56f*sinf(.73f*t+.34f*v);
   float sheet=fb(u*.109f-.13f*t,v*.096f+.23f*t,3);
   float shear=fb(u*.37f-.64f*t,v*.41f+.13f*t,3);
   float crackle=fb(u*.81f-.74f*t,v*.73f-.67f*t,3);
   float phase=.51f*u-.39f*v+1.8f*t;
   float near=S(21,.43f,reef+3.27f*sheet);
   float open=S(0,54,u);
   float horizon=S(1127,709,v);
   float shadow=near*(.41f+.43f*horizon+.13f*sheet);
   float gold=S(71,115,u)*S(222,166,u)*gate(v,592,772,47);
   V lee=mix(V(72,79,93),V(128,77,48),gold);
   lee+=V(23,18,11)*sheet+V(11,13,16)*crackle;
   c=mix(c,lee,.61f*shadow*open);
   float outflow=1.13f*sinf(phase-.37f*reef)+.91f*orbit;
   float extent=reef+.91f*sheet+.76f*shear+.53f*crackle;
   float front=bell((extent-2.73f-outflow)/1.84f);
   float lace=bell((shear+.39f*sheet+.37f*crackle)/.23f);
   float foot=S(2.21f,.16f,extent);
   float wave=S(13.f,2.37f,extent+outflow);
   float pulse=sat(.47f+.29f*sheet+.51f*shear+.31f*crackle+.21f*orbit+.11f*sinf(phase));
   float foam=sat(front*(.47f+.39f*pulse)+foot*.63f+wave*lace*(.21f+.41f*pulse));
   c=mix(c,V(225,231,237)+V(19,17,16)*crackle,foam*sat(.41f+.79f*pulse)*open);
  }
  if(v>446)return c;
 }
 float front=gate(d,-78,4,21)*gate(v,93,322,38);
 float side=gate(along,103,142,15)*gate(v,126,219,24);
 float intertidal=gate(u,-135,138,28)*gate(v,145,353,36);
 float westBay=gate(v,173,272,23)*S(-109,-149,u);
 if(dr>33&&front<.0001f&&side<.0001f&&intertidal<.0001f&&westBay<.0001f)return c;
 Backwash back{};
 if(dr<32)back=response.get(u,v);
 V parcels=response.drift.sample(u,v);
 float tx=u+parcels.x-.082f*back.x,ty=v+parcels.y-.082f*back.y;
 tx+=.31f*fb(u*.38f+.31f*t,v*.41f,2);
 ty+=.34f*fb(v*.34f-.26f*t,u*.27f+.17f*t,2);
 Foam f=foamPattern(tx,ty,t*.46f,0);
 float waveNoise=f.white+.31f*macro;
 float knot=S(6.5f,.35f,dr+1.8f*macro);
 V glass=c;
 // The spent breaker in front of the ochre wall has a warm shadow and a
 // drifting net. Its tail starts to submerge as the next wave approaches.
 float warm=S(39,-15,u);
 float backEdge=165.8f+.00283f*sq(u+8)+1.07f*t+7.1f*macro+2.1f*f.fine;
 float fade=S(-7,14,v-backEdge);
 float shelf=gate(u,-128,4,34)*gate(v,144,239,35)*fade;
 float rebound=spot(p,-34,179,71,37);
 float veil=shelf*(.43f+.063f*S(59,8,dc)+.051f*rebound-.114f*S(1.9f,6.4f,t));
 float sideLight=S(8,69,u);
 float cliffShadow=spot(p,31,279,33,70);
 // Intersecting swash in the pocket behind the sunlit stack.
 float barrier=205.f+.55f*(u-40)+.0025f*sq(u-72)+4.8f*macro+1.5f*f.fine;
 float open=S(-5,22,v-barrier)*S(145,119,u+macro*9)*S(389,324,v+macro*18)*S(0,37,u);
 float south=spot(p,31,205,72,55);
 float shoal=spot(p,67,256,69,81);
 float pool=spot(p,99,308,79,89);
 float eddy=south*(.36f-.16f*S(.28f,5.8f,t));
 float swell=spot(p,111,286,49,101)*S(1.31f,4.72f,t);
 float whitewater=veil+open*(.397f+.19f*shoal+.14f*pool)+eddy+.127f*shoal+.179f*swell;
 whitewater+=.104f*spot(p,95,263,29,46)+.073f*spot(p,68,261,19,36);
 whitewater+=.061f*spot(p,-53,210,37,19);
 float wake=S(.041f,.46f,whitewater);
 float turbulence=whitewater+1.12f*f.white+.24f*macro+.18f*f.net+.063f*f.mist;
 turbulence-=.149f*shoal*S(1.84f,6.42f,t);
 turbulence+=.035f*sinf(u*.22f+v*.19f-.61f*t);
 float cover=S(.27f,.895f,turbulence)*wake;
 float threads=sat(.69f+.47f*f.mist+.61f*f.fine+.36f*macro);
 float trails=f.lace*S(.08f,.51f,whitewater)*(.72f+.14f*sideLight)*threads;
 float flecks=S(.21f,.71f,f.fine+.46f*f.mist+.27f*macro+.39f*f.net);
 float opacity=sat(max(cover,trails)+(.068f+.23f*flecks)*wake);
 float energy=sat(whitewater+f.white*.83f);
 V wash=mix(V(23,76,103),V(62,59,41),warm);
 c=mix(c,wash,sat(whitewater*.98f));
 V foam=mix(V(126,167,197),V(229,240,246),S(.24f,.99f,energy));
 foam=mix(foam,V(142,147,149)+V(25,29,30)*energy,warm*.87f);
 foam*=1+.128f*f.fine+.047f*f.mist+.069f*macro;
 c=mix(c,foam,opacity);
 c*=1-.41f*cliffShadow;
 c+=V(2,8,17)*sat(1.4f*shoal+1.25f*cliffShadow+.27f*south);
 // The earlier breaker drains back through the western reef in the opening
 // seconds. Deep water shows through the thin, stretched network of bubbles.
 float old=S(5.54f,.57f,t);
 float outflow=spot(p,25.1f,182.6f-1.01f*t,62,40)+.46f*spot(p,11,149,35,24);
 outflow*=old;
 if(outflow>.001f){
  float stream=.48f+.59f*f.white+.35f*f.net+.22f*macro;
  V rolling=V(11,47,66)+V(52,63,72)*stream;
  float strands=max(f.lace*threads*(.57f+.46f*S(-.16f,.52f,f.fine+macro)),S(.73f,1.07f,stream));
  rolling=mix(rolling,V(156,188,204)+V(22)*f.fine,strands);
  rolling+=V(43,39,31)*flecks;
  c=mix(c,rolling,sat(outflow*1.47f));
 }
 // Shallows around the black platform lie in the shadow of the approaching
 // swell. The small stones in the channel appear and vanish as wash recedes.
 float darkShelf=spot(p,9,139,41,22)+.54f*spot(p,-15,127,36,21);
 float spread=spot(p,87.7f,179.1f,17,13);
 c*=1.f-.57f*sat(darkShelf)*S(2,-19,d-31)*S(5.37f,3.62f,t);
 float sunlight=spot(p,-23,168+1.34f*t,58,23);
 // Wash from the preceding wave spreads west and then loses air as it drains.
 float dissipating=spot(p,-74,197,39,27)*S(4.74f,.13f,t);
 float intake=spot(p,-21,185,51,32)*S(2.14f,.19f,t);
 float drain=spot(p,-27,187,59,28)*S(2.31f,8.3f,t);
 float tearing=sat(.47f+.37f*f.fine+.61f*f.white+.73f*f.net+.27f*macro);
 V returnLight=V(157,161,157)+V(26,24,21)*f.fine+V(17,19,23)*macro;
 c=mix(c,returnLight,sat((.71f*dissipating+.39f*intake)*(.31f+.57f*tearing+.33f*f.lace)));
 c*=1-.31f*drain*(.33f+.67f*tearing);
 c+=V(39,16,2)*sunlight*S(5,0,t)*(.79f+.46f*macro);
 c+=V(3,14,11)*sunlight*S(5,0,t);

 if(dr<30){
  float linger=S(15,5,dr);
  float activity=sat((back.foam+.36f*back.rise-.105f)*1.06f)*linger;
  float illumination=.47f+.31f*S(104,260,v)+.21f*f.fine+.16f*back.rise;
  V reentry=mix(V(62,101,141),V(222,238,249),sat(illumination));
  c=mix(c,reentry,activity*sat(.23f+f.white+.62f*f.lace+.43f*back.rise+.18f*f.mist));
 }
 if(dr<14){
  // Run-up and backwash around the bottom of each stack. Shadowed feet
  // absorb the bright wash before the next small surge arrives.
  float wash=dr+1.44f*macro+.51f*f.fine+.83f*sinf(t*1.51f+u*.37f-v*.17f);
  float bounce=.5f+.5f*sinf(1.39f*t+u*.23f-v*.14f);
  float wall=S(19,2,dc);
  float ring=S(5.8f+.71f*bounce,-1.53f,wash);
  float shadow=wall*S(5.4f,-.41f,dr+f.fine)*sat(1.41f-.88f*shoal);
  float cap=ring*S(.075f,.53f,f.white+.34f*f.net+.35f*ring+.11f*bounce);
  float far=S(166,239,v);
  V suds=mix(V(72,111,146),V(217,229,242),sat(.44f*far+.29f*ring+.29f*bounce+.33f*f.white));
  float strength=mix(.62f,.89f,far)*(1-.59f*wall*warm);
  strength*=1-.33f*sat(darkShelf+spread);
  c=mix(c,suds,sat(max(cap,ring*f.lace)*strength));
  c*=1-.63f*shadow*(1-.45f*bounce);
  c=mix(c,V(226,240,248),sat(knot*(.17f+.81f*bounce)*f.lace*.71f));
 }
 c=easternFan(p,t,c,{tx,ty,0},f,dr,dc,macro);
 c=thinningSheets(response.raft,p,{tx,ty,0},c,glass,f,t,macro,dc,dr,d);
 // In open water a short sheet climbs the isolated rock, slides off
 // and breaks into an uneven collar rather than continuing with the swell.
 float isolated=spot(p,83,180,18,16);
 if(isolated>.0001f){
  float hit=.71f*bell((t-.26f)/.84f);
  float age=1.6f*t;
  float cave=fb(.18f*tx+.69f*t,.21f*ty+.49f*t,3);
  float dd=dr+1.26f*macro+.81f*f.fine+1.43f*sinf(age+.38f*u-.41f*v)+1.37f*cave;
  float front=1.9f+1.1f*sinf(age+.51f*f.white);
  float swish=bell((dd-front)/(1.34f+.88f*hit))*(.37f+.37f*f.lace+.43f*f.white);
  c*=1-.57f*isolated*S(.49f,1.31f,t);
  c=mix(c,V(151,184,214),sat((1.09f*swish+.58f*hit)*isolated));
  float pulse=hit*spot(p,82-3.9f*t,181+1.1f*t,11,9);
  float flow=S(.19f,.49f,.36f*parcels.z+.63f*f.lace+.54f*swish+.39f*cave+.21f*macro);
  c=mix(c,V(214,232,251)+V(16,12,8)*macro,sat(pulse*1.39f*(.76f+.47f*flow)));
  float stripe=bell((dd-.72f-.26f*f.mist)/1.14f)*S(-.27f,.37f,f.white+.52f*f.lace+.12f*macro);
  float rim=bell((dd-1.86f)/2.67f)*sat(.47f+.47f*f.fine+.29f*f.net);
  float band=1-S(.26f,.91f,fabsf(dd-2.83f+.41f*f.white+.33f*f.fine));
  c=mix(c,V(149,178,228)+V(13,16,23)*macro,isolated*sat(rim+.33f*band));
  c=mix(c,V(226,235,241),isolated*stripe*(.57f+.41f*flow));
  float drain=S(6.73f,2.11f,dr)*S(2.14f,5.3f,t);
  float lace=sat(.23f+.86f*f.net+.45f*f.fine+.21f*f.mist);
  c*=1-.49f*isolated*drain*sat(.47f+.69f*cave-.37f*f.fine);
  c=mix(c,V(135,171,222),sat(.49f*isolated*drain*lace));
  c=mix(c,V(218,233,248),sat(.53f*drain*isolated*S(.58f,.93f,f.lace+.41f*f.mist+.31f*macro)));
  float surge=bell((dr-3.6f+.81f*f.fine+.79f*cave)/2.74f);
  float shoreArc=S(181,169,v+.71f*cave+.53f*macro);
  float wash=surge*shoreArc*sat(.34f+.59f*f.lace+.39f*cave+.51f*f.white);
  c=mix(c,V(178,204,224)+V(23,19,12)*macro,isolated*wash*S(2.64f,5.41f,t));
 }
 if(westBay>.001f){
  float beach=West::strand(u);
  float proximity=v-beach+1.93f*macro+.57f*f.fine;
  float runup=S(-19,-1,proximity);
  float push=proximity+3.06f*sinf(1.31f*t+.17f*u)+.76f*f.mist;
  float sweep=bell((push+11+1.02f*sinf(.6f*t))/3.7f);
  c=mix(c,V(78,66,61)+V(11,12,9)*macro,westBay*runup);
  float light=S(.21f,.79f,.46f*macro+.38f*f.mist+.53f*f.net+.61f*f.lace);
  c=mix(c,V(175,172,174),.53f*westBay*sweep*light);
  float longFoam=bell((push+22+.63f*macro)/.83f)+.63f*bell((push+17+1.43f*macro)/1.09f);
  c=mix(c,V(202,213,224),.74f*westBay*sat(longFoam)*light);
 }
 if(side>.0001f){
  float g=dot(p,normalWave)-shelfPhase(along,t);
  float growth=shelfGrowth(t);
  float width=shelfBreadth(t);
  float split=pulse(along,122.7f,width);
  float wave=g+1.03f*macro+.73f*f.fine+.37f*f.mist;
  float taperSide=gate(along,112,139,8);
  float slope=bell((wave+2.3f)/9.3f)*side*S(1.69f,2.84f,t)*taperSide;
  float windward=S(120,102,along);
  float depth=S(1.17f,-7.f,wave);
  V face=mix(V(62,128,133),V(9,62,58),depth);
  c=mix(c,face,slope*(.48f+.23f*windward));
  float age=S(5.19f,7.68f,t);
  float spread=1.91f+35.5f*S(2.49f,6.18f,t)+7.f*age;
  float taper=S(2.f,-1.91f,wave)*S(-spread-5,-.69f*spread,wave);
  float position=sat(-wave/spread);
  float meander=122.7f-6.37f*position+1.74f*macro;
  float fan=10.9f+6.3f*S(3.8f,6.4f,t)-position*5.1f;
  float lobe=pulse(along,meander,fan);
  float charge=sat(parcels.z+.54f*lobe);
  float curls=fb(.174f*tx,.147f*ty-.11f*t,3);
  float bright=f.white+.157f*f.mist+.13f*f.net+.128f*macro+.16f*curls+.067f*charge;
  float bubbles=max(S(-.06f,.34f,bright),f.lace*.87f);
  float raft=taper*sat(lobe*1.42f)*bubbles*S(2.03f,3.12f,t);
  float spindrift=bell(wave/(1.74f-age*.56f));
  float edge=spindrift*sat(1.41f*split+.38f*side)*growth*(1-.13f*age);
  float foam=side*sat(raft*(1-.42f*age)+edge);
  V white=mix(V(121,177,196),V(215,225,231),sat(.48f+.39f*curls+.51f*f.white+.59f*spindrift));
  c=mix(c,white+V(23,19,16)*pulse(t,4.01f,1.94f)*spindrift,foam);
  c=shelfHaze(p,t,c,V(tx,ty,0),f,along,wave,macro,growth,age);
 }
 if(front>.0001f){
  WaveTail tail(along,t,age);
  float lee=S(226,283,along);
  float deepShadow=spot(p,5,116,31,14)+.76f*spot(p,22,119,24,12);
  float q=gate(v,101,282,19)*front*(1-.61f*lee*S(1.7f,3.3f,t))*(1-.21f*sat(deepShadow));
  float lip=tail.lip*q,grow=tail.root;
  float width=max(.91f,tail.width);
  float roughness=fb(along*.171f+t*.22f,d*.205f-t*.59f,3);
  float rake=fb(.083f*along+.21f*t,.17f*d-.58f*t,3);
  float h=d+waveNoise*.62f+roughness*2.17f*grow+1.31f*grow*rake;
  float run=S(.54f,2.44f,age);
  float waveArea=bell((d+3.3f)/10.5f);
  float wakeArea=bell((d+width*.53f)/(.65f*width+4.f));
  float energy=waveArea*q*S(-.21f,.96f,age)+.43f*wakeArea*lip;
  c=mix(c,V(11,101,111)+V(21,31,34)*f.white,sat(energy*.52f));
  // Flecks stretch into long down-face striations as they slide down the
  // back of the breaking wave. They fragment in the shallows around reefs.
  float focus=pulse(along,142,37)+.67f*pulse(along,191,21);
  float filaments=gate(h,-17,-1.5f,11.f)*run*(1.f-.84f*grow)*(.19f+1.31f*focus);
  filaments*=.71f+.38f*S(2.57f,4.73f,t);
  auto draw=drawdown(along,d,t,age,z/cam.f,f);
  filaments*=1-.43f*draw.clear;
  if(filaments>.0005f){
   float wind=.94f*N(.133f*along+.024f*h,t*.31f)+.36f*macro;
   float curve=fb(.27f*along+.071f*h,.061f*h-.13f*t,3);
   float wobble=fb(u*.41f+t*.09f,v*.42f-.14f*t,3);
   float phase=along+.036f*h+wind*(.46f+.37f*S(-1,-21,h))-.31f*t;
   phase+=.11f*roughness+.21f*fb(.24f*tx+.19f*t,.23f*ty-.13f*t,3);
   phase+=.84f*curve+.18f*wobble+.073f*f.fine;
   phase+=.44f*S(-9,-27,h)*fb(along*.54f,h*.36f,2);
   float thread=fb(phase*.51f,.028f*h+.12f*t,2);
   float fiber=N(phase*1.14f+thread*.15f,.031f*h+.16f*t);
   float trail=1.f-S(.022f,.145f,fabsf(thread+.011f*f.mist+.015f*f.fine));
   trail=max(trail,S(.19f,.011f,fabsf(fiber))*.63f);
   float exposed=filaments*q*(.66f+.32f*roughness+.39f*macro+.21f*wobble);
   exposed*=S(-32,-17,h+4.7f*wind);
   c-=V(3,14,12)*filaments*gate(h,-14,-5,7);
   exposed*=.76f+.47f*S(-.34f,.46f,macro+wobble+.37f*f.fine);
   c=mix(c,V(214,237,244),sat(exposed*(.014f+trail*1.34f)));
  }
  float jaggedness=1+.053f*macro+.092f*roughness;
  float extent=width*jaggedness;
  float island=pulse(along,142,26)*pulse(age,2.95f,1.66f);
  float ribbed=pulse(along,191,21)*S(.66f,1.96f,age);
  float rear=extent*(1-.241f*island+.07f*ribbed);
  float body=S(2.04f,.79f,h)*S(-rear*1.081f-1,-(.24f+.21f*grow)*rear,h);
  float crest=bell((h+.26f)/(1.29f+1.23f*grow));
  float strength=body*(.82f+.23f*roughness)+.36f*crest;
  Foam b=foamPattern(tx+76.23f,ty-14.68f,t*.59f,0);
  float bubbles=parcels.z;
  float churn=fb(along*.35f-.17f*t,.42f*d-.98f*t,3);
  float breakUp=S(-5,-19,h)*grow;
  float fizz=strength+(.14f*bubbles-.08f)*breakUp+(.71f+.71f*breakUp)*b.white+.16f*b.fine+.16f*b.net+.127f*macro+churn*.14f;
  float rippled=fb(.34f*tx+.71f*f.white,.39f*ty+.37f*macro,4);
  float scatter=fb(2.37f*tx+t*.34f,2.47f*ty-.29f*t,3);
  float fluff=sat(.31f+.41f*scatter+.63f*b.fine+.74f*b.net+.37f*macro);
  fizz+=breakUp*(.44f*rippled+.23f*scatter+.27f*fluff-.077f);
  float cream=S(.24f,.79f,fizz)*S(.009f,.33f,strength);
  float lace=S(-rear-5,-.53f*rear,h)*S(4.2f,.69f,h)*b.lace*.88f;
  float swirl=S(-.28f*rear,-rear,h)*S(-1.22f*rear,-.88f*rear,h)*grow;
  float threads=max(.84f*b.lace,.81f*f.lace)*swirl;
  float density=lip*sat(max(max(cream,lace),threads)+.064f*body);
  float current=S(.15f,.69f,fluff+.31f*f.lace+.42f*b.white-.11f*macro);
  float laceBody=sat(.47f*body+.87f*threads+.63f*lace);
  density+=lip*sat(.21f*current+.36f*fluff)*laceBody*breakUp;
  density*=1-.21f*breakUp*S(-.17f,.48f,macro-.37f*churn);
  density*=1-.53f*draw.clear;
  float slope=S(-width,0,h);
  V snow=mix(V(156,193,218),V(211,225,234),slope);
  snow-=V(11,9,6)*pulse(along,123,43)*S(.71f,2.8f,age);
  snow+=V(26,23,18)*b.white+V(14,13,11)*b.fine+V(6,6,5)*b.mist;
  float aeration=S(.11f,.81f,roughness+.34f*b.fine+.56f*churn);
  snow+=V(31,24,19)*roughness+V(21,16,11)*churn;
  float depthBand=pulse(h,-3.1f+churn,2.67f)*pulse(age,2.72f,3.16f);
  snow-=V(32,17,3)*depthBand*(1-aeration);
  snow+=V(25,14,6)*aeration;
  snow+=V(9,4,-2)*sat(crest+.29f*b.fine);
  snow+=V(31,21,11)*rippled*breakUp+V(17,13,7)*scatter*breakUp;
  float worn=S(3.5f,6.39f,age)*S(-2.7f,-17,h);
  float breakup=S(-.03f,.57f,rippled+.48f*b.white+.21f*scatter+.12f*b.fine);
  density*=1.f-.21f*worn*breakup;
  snow-=V(5,5,5)*worn;
  snow+=V(9,8,6)*S(3.71f,6.11f,age)*sat(.49f+.61f*roughness+.31f*churn);
  snow+=V(11,10,9)*S(4.29f,6.51f,age)*sat(1.3f+.49f*churn+.43f*roughness);
  c=mix(c,snow,sat(density));
  c=mix(c,V(236,240,243)+V(28,22,17)*f.white,crest*lip*.71f);
  float streaming=swirl*tail.lip*front*(.24f+.57f*current);
  streaming*=1-.73f*draw.clear;
  if(streaming>.0005f){
   float drape=fb(tx*.53f+.097f*t,ty*.46f-t*.088f,3);
   float vorticity=S(.19f,.63f,.15f*bubbles+.22f*macro+drape*.42f+f.white+.21f*f.net+.16f*b.net);
   V residue=V(145,178,211)+V(19,21,22)*drape;
   c=mix(c,residue,sat(streaming*(.26f+vorticity+.47f*f.lace)));
  }
  float band=cub(S(1.3f,.24f,d))*S(-1.78f,-.38f,d)*q;
  c=mix(c,V(214,226,229),sat((1-tail.lip)*band*(.036f+.21f*roughness+.115f*f.net)));
  if(draw.clear>.0001f){
   float turn=S(-17,-6,d+.47f*rake);
   float shore=pulse(along,151,35);
   V ink=mix(V(6,26,42),V(8,121,144),turn*shore);
   c=mix(c,ink+V(17,34,39)*rake,sat(draw.clear*.41f));
   V fiber=V(184,221,241)+V(33,29,24)*f.fine;
   c=mix(c,fiber,sat(1.23f*draw.line+.24f*draw.edge));
  }
 }
 c=shoalBreaker(p,c,f,{tx,ty,0},t,along,d,dr);
 return spillingEdge(p,along,d,t,c);
}
void ocean(Buffer& dst,const Scene& scene,const Camera& cam,const CoastDistance& dist,Surge& response,float t,bool fast){
 Reflection sky(scene,cam,3);
 displaceSea(dst,cam,dist,response,t,fast?4:2);
 for(int y=0;y<dst.h;y++)for(int x=0;x<dst.w;x++){
  int k=y*dst.w+x;
  if(dst.color[k].x<-7900)
   dst.color[k]=shadeWater(cam,dist,response,sky,t,x,y,dst.depth[k],dst.color[k]);
 }
}
