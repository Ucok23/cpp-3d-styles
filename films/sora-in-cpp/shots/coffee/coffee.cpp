// Two vessels in a cup. RGB24 to stdout. No runtime media dependencies.
#include "ship.hpp"
#include "raster.hpp"
#include "sea.hpp"
#include "optics.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>
using namespace wake;
using Clock=std::chrono::steady_clock;
static double ms(Clock::time_point a,Clock::time_point b){return std::chrono::duration<double,std::milli>(b-a).count();}
int main(int argc,char**argv){
 if(argc<5){fprintf(stderr,"usage: coffee W H FIRST COUNT [STEP=1 [SSAA=2 [EXPOSURES=1]]]\n");return 2;}
 int w=atoi(argv[1]),h=atoi(argv[2]),first=atoi(argv[3]),count=atoi(argv[4]);
 int step=argc>5?atoi(argv[5]):1,aa=argc>6?atoi(argv[6]):2,exposures=argc>7?atoi(argv[7]):1;
 if(w<16||h<9||w>3840||16*h!=9*w||first<0||count<1||step<1||aa<1||aa>4||
    exposures<1||exposures>16||(long long)first+(long long)(count-1)*step>449||
    1LL*w*h*aa*aa>9500000||1LL*w*h>4800000){
  fprintf(stderr,"invalid frame request\n");return 2;
 }
 vector<unsigned char> output(size_t(w)*h*3);
 Basin basin;
 vector<V> sensor;
 if(exposures>1)sensor.resize(size_t(w)*h);
 for(int j=0;j<count;j++){
  int f=first+j*step;
  auto start=Clock::now();
  double seaTime=0,shipTime=0,lensTime=0;
  int tris=0;
  basin.upTo(f*4);
  std::fill(sensor.begin(),sensor.end(),V());
  for(int k=0;k<exposures;k++){
   // A centered 168 degree shutter. At each time the helm, bilge,
   // brace, cloth, wake and reflected rays are independently evaluated.
   float x=(k+.5f)/exposures-.5f;
   float dt=clamp(f+.46666667f*x,0,449)-f;
   auto begin=Clock::now();
   Stage stage((f+dt)/30.f,w);
   vector<Env> water(size_t(w)*h);
   sea(stage,w,h,water,basin);
   auto a=Clock::now();
   Exposure near(w*h),far(w*h);
   {
    Raster r(w,h,aa,water,stage);
    if(exposures>1&&exposures%2==0)r.shutter=k%2;
    float jitter=exposures>1?.78f:0;
    r.lens.shift=V(x,fract((k+.5f)*(exposures>2?1.618034f:1.f))-.5f,0)*jitter;
    for(auto p:{&stage.B,&stage.A}){
     HullMesh mesh(p->silver);Ship ship(*p,mesh);
     r.draw(mesh,*p,p->silver?far:near);
     if(!k)tris+=mesh.count();
    }
   }
   auto b=Clock::now();
   develop(stage,w,h,water,near,far,output,exposures>1?&sensor:nullptr,1.f/exposures,k+1==exposures);
   auto c=Clock::now();
   seaTime+=ms(begin,a);shipTime+=ms(a,b);lensTime+=ms(b,c);
  }
  if(!j||j%15==0||j+1==count){
   fprintf(stderr,"frame %3d    sea %.1f   ships %.1f   lens %.1f   total %.1f ms   %d triangles   %d exposures\n",
     f,seaTime,shipTime,lensTime,ms(start,Clock::now()),tris,exposures);
  }
  if(fwrite(output.data(),1,output.size(),stdout)!=output.size())return 1;
 }
 return fflush(stdout)!=0;
}
