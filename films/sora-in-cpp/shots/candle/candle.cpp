#include <ctime>
#include "set.hpp"
#include "optics.hpp"
#include "stage.hpp"
#include "actor.hpp"

// A short exposure keeps the individual tufts intact at the near-still poses.
// Estimate projected travel at eyelid rims, horn tips, forefeet and phalanges.
// For sweeps wider than two pixels, evaluate the entire rig and optics at
// separate times while the shutter is open.
struct Shutter {
 float interval=.287f;
 int samples=1;
 Shutter(int frame,int width,int quality){
  if(quality<3)return;
  Plate p(0,0,frame-.5f,quality),q(0,0,frame+.5f,quality);
  const Pose &a=p.pose,&b=q.pose;
  auto travel=[](V A,V B){return rad(A.x-B.x,A.y-B.y);};
  float reach=travel(a.fore,b.fore);
  Paw left(p),right(q);
  for(int j=2;j<left.count;j+=3){
   auto& from=left.parts[j];auto& to=right.parts[j];
   reach=max(reach,travel(left.H*(from.base+from.axis),right.H*(to.base+to.axis)));
  }
  float face=0;
  for(V mark:{V(-163,-164,76),V(144,-141,82),V(0,40,190),V(-96,0,129)}){
   face=max(face,travel(a.skull*mark,b.skull*mark));
  }
  for(int side:{-1,1}){
   Orbit before(a,side),after(b,side);
   auto edge=[](const Orbit& eye){
    return eye.E+eye.outer*V(eye.side*eye.centerX,eye.middle-eye.half,Orbit::R);
   };
   face=max(face,travel(edge(before),edge(after)));
  }
  float fast=max(face,reach);
  interval+=.107f*s(2.5f,8.f,reach)*s(13.f,5.f,face);
  float trail=fast*interval*(width/960.f);
  samples=1+int(trail>2.38f)+int(trail>4.71f)+int(trail>7.17f)+int(trail>9.72f);
 }
 float time(int frame,int sample)const{
  return frame+interval*((sample+.5f)/samples-.5f);
 }
};

vector<V> photograph(float t,int width,int height,int quality,uint64_t& strands){
 // Quality 2 resolves the native sensor directly, using analytic
 // fractional coverage for each strand. Quality 3 supersamples the lens.
 int factor=quality>=3?2:1;
 Plate eye(width*factor,height*factor,t,quality);
 eye.lights.prepare(eye.pose,quality);
 eye.shadowOnly=true;
 Stage table(eye);
 table.candle();
 act(eye);
 eye.shadowOnly=false;
 Room(eye).walls();
 eye.open();
 eye.current=Wax;
 table.candle();
 act(eye);
 eye.close();
 table.fire();
 strands=eye.hairs;
 return expose(eye,width,height);
}
int main(int argc,char**argv){
 // Retain the original timeline for rig and shutter continuity.
 // Absolute frames 15 to 164 form the five-second print.
 int first=argc>1?atoi(argv[1]):15,count=argc>2?atoi(argv[2]):150;
 int width=argc>3?atoi(argv[3]):1920,quality=argc>4?atoi(argv[4]):2;
 if(first<0||first>255||count<1||count>256-first||width<480||width>1920||width%120||quality<0||quality>3)return 2;
 int height=width*17/30;
 auto tick=std::chrono::steady_clock::now();
 auto cpu=std::clock();
 int exposures=0;
 for(int i=first;i<first+count;++i){
  auto start=std::chrono::steady_clock::now();
  uint64_t strands=0;
  Shutter shutter(i,width,quality);
  auto light=photograph(shutter.time(i,0),width,height,quality,strands);
  for(int j=1;j<shutter.samples;++j){
   auto layer=photograph(shutter.time(i,j),width,height,quality,strands);
   for(size_t k=0;k<light.size();++k)light[k]+=layer[k];
  }
  auto bytes=develop(light,1.f/shutter.samples,i);
  if(fwrite(bytes.data(),1,bytes.size(),stdout)!=bytes.size())return 3;
  exposures+=shutter.samples;
  float dt=std::chrono::duration<float>(std::chrono::steady_clock::now()-start).count();
  if(i==first||(i-first+1)%8==0||i==first+count-1){
   float wall=std::chrono::duration<float>(std::chrono::steady_clock::now()-tick).count();
   double total=double(std::clock()-cpu)/CLOCKS_PER_SEC;
   fprintf(stderr,"Frame %d, %llu strands, %d exposures, %.3fs. Total %d exposures, %.2fs CPU, %.2fs wall.\n",
           i,(unsigned long long)strands,shutter.samples,dt,exposures,total,wall);
  }
 }
 return fflush(stdout)!=0;
}
