#pragma once
#include "groom.hpp"
// Shift of the remote plaster is large compared with the foreground parallax.
// A laterally moving pool of sunlight sweeps over the rough wall and shelf.
struct Room{
 Plate& eye;
 const Pose& a;
 float cx,drift,sunset,day,dusk,ground,baseboard;
 Room(Plate& plate):eye(plate),a(eye.pose){
  cx=a.flame.x-6.4f;
  drift=key(a.t,{{0,0},{8,-65},{17,-128},{24,-167},{30,-183},{36,-181},
     {48,-158},{65,-132},{85,-96},{110,-44},{129,-1},{141,31},{159,86},
     {178,156},{187,187},{192,191},{205,190},{215,187},{225,191},{255,194}});
  sunset=s(210,232,a.t);
  day=key(a.t,{{0,.55f},{14,.83f},{28,1},{46,.99f},{74,.892f},{108,.71f},
      {141,.44f},{164,.24f},{190,.02f},{211,.03f},{229,.0f}});
  dusk=s(114,192,a.t);
  ground=469;
  baseboard=324+2*s(44,214,a.t);
 }
 V backdrop(float x,float y)const{
  V p{x-drift,y,0};
  float swirl=noise(V(p.x*.011f+.007f*y,y*.012f,1.6f));
  V uv{p.x+11.f*swirl,y+8.1f*swirl,1.71f};
  float plaster=noise(uv*.017f)+.69f*noise(uv*.045f)+.37f*noise(uv*.089f);
  float longWave=noise(V((uv.x+uv.y*.86f)*.032f,uv.y*.008f,1.9f));
  float mottling=plaster*9.9f+12.8f*longWave+6.3f*swirl;
  float wash=s(347,1245,p.x)*(.98f+.04f*bell((y-93)/177.f));
  float coarse=s(136,522,p.x);
  V base=V(91,84,78)-V(9,9,8)*s(77,456,p.x);
  base+=V(135,101,79)*wash;
  base+=V(7,5,4)*spot((x-706)/229,(y-250)/164);
  base+=V(1,.84f,.73f)*(mottling*(.2f+coarse*.87f));
  base-=V(19,12,9)*(dusk*s(272,625,p.x));
  V purple=V(89,57,62)+V(6,14,15)*s(683,3,x)+V(-9,4,11)*s(711,960,x);
  purple+=V(1,.8f,.73f)*(mottling*.21f+3.f*swirl);
  base=mix(base,purple,sunset);
  V ledge=mix(V(48,44,45),V(42,51,57),s(328,374,y));
  ledge+=V(34,26,18)*day;
  ledge+=V(8,7,6)*s(369,402,y);
  ledge+=V(12,7,5)*spot((x-cx)/174,(y-332)/42);
  ledge-=V(13,5,0)*sunset*s(567,186,x);
  return mix(base,ledge,s(baseboard-13,baseboard+13,y));
 }
 float occlusion(float x,float y,V center,float rx,float ry)const {
  float height=max(0.f,ground+.095f*center.z-center.y);
  float u=(x-center.x)/rx,w=(y-ground-.095f*center.z)/ry;
  return spot(u,w)*expf(-height/48.f);
 }
 V stone(float x,float y)const{
  float centre=ground-5.9f+.0054f*x;
  float z=(y-centre)/.095f;
  V world(x,ground+.095f*z,z);
  float shadow=1-eye.lights.shaft.light(world,.81f,.34f,2.5f);
  if(y>482&&y<545){
    float softness=s(478,532,y);
    float sum=0;
    for(int k=-3;k<=3;++k){
     float weight=4-abs(k);
     V offset=V(0,3.32f,34.95f)*(k*softness);
     sum+=(1-eye.lights.shaft.light(world+offset,.8f,.24f,3.7f))*weight;
    }
    shadow=mix(shadow,sum/16.f,s(482,504,y));
  }
  float feet=0;
  if(y>432&&y<504&&x<731)feet=eye.lights.sole.feet(V(x,y,(y-ground)/.095f));
  float touch=occlusion(x,y,a.tail+Y*44,61,3.4f)*.65f;
  touch=max(touch,occlusion(x,y,a.tail+Y*36+X*33,50,5)*.67f);
  touch=max(touch,occlusion(x,y,a.seat+Y*53+X*34,109,9.8f)*.81f);
  touch=max(touch,occlusion(x,y,a.fore+Y*18,73,5.4f)*.67f);
  touch=max(touch,occlusion(x,y,a.hand+Y*22,54,6)*.81f);
  touch=max(touch,occlusion(x,y,{cx,476,77},109,6.2f)*.77f);
  touch=sat(touch+.73f*feet*(1.f-.62f*touch));
  float drift=s(431,467,y);
  V floor=V(169,177,171)-V(7,7,6)*dusk*(1-drift);
  floor+=V(14,9,8)*s(455,488,y);
  floor+=V(9,8,7)*s(388,0,x);
  V tile=mix(floor,V(68,66,63)+V(3,2,1)*s(459,502,y),shadow);
  tile=mix(tile,V(16,17,22),touch);
  // Frosted specular reflection in the front edge of the stone.
  float edge=516+19*x/960-5.f*dusk+5.f*s(30,0,a.t);
  V lip=V(64,57,58)+V(16,19,23)*s(601,23,x);
  tile=mix(tile,lip,s(edge-8,edge+9,y));
  float glow0=spot((x-cx)/53,(y-517.f)/34.f);
  float glow1=spot((x-cx-6)/42,(y-535.f)/29.f);
  tile+=V(57,33,21)*glow0+V(94,68,44)*glow1;
  tile+=V(34,9,15)*spot((x-cx)/86,(y-486.f)/14.f);
  tile+=V(1,.62f,.48f)*(159.f*spot((x-a.tail.x+51)/19,(y-526.f)/36));
  tile+=V(131,76,51)*spot((x-a.seat.x+37)/30,(y-532.f)/28);
  tile+=V(33,26,19)*spot((x-240)/72,(y-540.f)/26);
  return tile;
 }
 void grains(){
  // Project irregular mineral grains at grazing incidence. Their actual
  // heights produce the bright stipple on the shadow boundary.
  float scale=eye.r;
  int bottom=min(eye.h,int(scale*507.f)),top=int(scale*419.f);
  int W=eye.w;
  vector<V> stoneBed(size_t(bottom-top)*W);
  for(int y=top;y<bottom;++y)for(int i=0;i<W;++i)
    stoneBed[(y-top)*W+i]=eye.film[y*W+i].c;
  float driftX=8.2f*s(0,220,a.t)+.056f*drift;
  for(int row=-271;row<=233;++row)for(int col=-14;col<931;++col){
   uint32_t seed=hashU(row*84321u+col*4811u);
   float z=row*1.69f+1.64f*uni(seed);
   float x=col*1.06f+uni(seed+3)+driftX*(z+112.f)/246.f;
   float y=ground+.095f*z;
   float offset=.65f+.81f*uni(seed+17);
   float width=scale*(.53f+.92f*uni(seed+5)),height=scale*offset*1.14f;
   float px=x*scale-.5f,py=(y-.24f*offset)*scale-.5f;
   if(px<1||px>=W-1||py<=top+1||py>=bottom-1)continue;
   V albedo=stoneBed[(int(py)-top)*W+int(px)];
   float tone=.84f+.34f*rnd(seed+7);
   float cover=s(416,448,y)*s(503,481,y);
   if(cover<=0)continue;
   float invW=1/width,invH=1/height;
   int x0=max(0,int(ceilf(px-width))),x1=min(W-1,int(px+width));
   int y0=max(top,int(ceilf(py-height))),y1=min(bottom-1,int(py+height));
   float intensity=cover*(.65f+.47f*s(29,108,albedo.x));
   for(int j=y0;j<=y1;++j){
    float b=(j-py)*invH;
    for(int i=x0;i<=x1;++i){
     float a=(i-px)*invW;
     float r2=a*a+b*b;
     if(r2>1)continue;
     float lit=max(0.f,-.71f*a-.66f*b+.13f*sqrtf(1-r2));
     float diffuse=.36f+1.57f*lit+.74f*sq(lit);
     float opacity=sat((1-r2)*3.f*intensity);
     Sample& tap=eye.film[j*W+i];
     tap.c=mix(tap.c,albedo*(tone*diffuse),opacity);
    }
   }
  }
 }
 void walls(){
  int f=eye.r>=3?2:1;
  for(int j=0;j<eye.h;j+=f)for(int i=0;i<eye.w;i+=f){
   float x=(i+.5f*f)/eye.r,y=(j+.5f*f)/eye.r;
   float floorLine=403+12.f*dusk+3.f*(x-411)/566;
   V c;
   if(y<floorLine-18)c=backdrop(x,y);
   else if(y>floorLine+20)c=stone(x,y);
   else c=mix(backdrop(x,y),stone(x,y),s(floorLine-17,floorLine+21,y));
   Sample tap{power(c),-2000,SetWall};
   eye.film[j*eye.w+i]=tap;
   if(f==2){
    eye.film[j*eye.w+i+1]=tap;
    eye.film[(j+1)*eye.w+i]=tap;
    eye.film[(j+1)*eye.w+i+1]=tap;
   }
  }
  grains();
 }
};
