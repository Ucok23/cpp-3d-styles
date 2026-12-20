#include "backdrop.hpp"
#include "sunlight.hpp"
#include "weather.hpp"
#include "spray.hpp"
#include "settlement.hpp"
#include "brush.hpp"
#include "horizon.hpp"
#include "cape.hpp"
#include "wedges.hpp"
#include <string>
#include <charconv>
#include <memory>
#include "freeSurface.hpp"
#include "lens.hpp"
int main(int argc,char** argv){
 auto integer=[&](int at,int fallback){
  if(argc<=at)return fallback;
  int n=0;
  const char* begin=argv[at];
  const char* end=begin+std::strlen(begin);
  auto result=std::from_chars(begin,end,n);
  return (result.ec==std::errc()&&result.ptr==end&&n>=0&&n<=1920)?n:-1;
 };
 constexpr int cutIn=60,cutOut=210;
 int first=integer(1,cutIn);
 int count=integer(2,cutOut-first);
 int w=integer(3,1920),h=w*17/30;
 int step=integer(4,1);
 std::string mode=argc>5?argv[5]:"flow";
 bool fast=mode=="fast";
 bool fluid=mode=="flow"||mode=="master";
 int sampling=(mode=="cinema"||mode=="master")?2:1;
 bool valid=mode=="native"||mode=="cinema"||fast||fluid;
 if(!valid||argc>6||first<0||count<1||step<1||w<120||w>1920||first+(count-1)*step>255){
  fprintf(stderr,"Usage: ./cliffs [FIRST=60] [COUNT=210-FIRST] [WIDTH=1920] [STEP=1] [fast|native|cinema|flow|master]\n");
  return 1;
 }
 Stopwatch clk;
 Scene scene;
 terrain(scene);rocks(scene);oceanBluffs(scene);remoteCoast(scene);buildings(scene);foliage(scene);backRanges(scene);mountainRoad(scene);fracturedRock(scene);hangingScrub(scene);crowns(scene);dikes(scene);exposedRoot(scene);Highway::landscape(scene);Bay::debris(scene);Bay::island(scene);exposedSpur(scene);shelteredCopse(scene);
 West::exposedRibs(scene);
 Chaparral::grove(scene);
 Wedges::build(scene);
 fprintf(stderr,"Land %zu vertices, %zu triangles in %.2fs\n",scene.verts.size(),scene.tris.size(),clk.sec());
 expose(scene,fast);
 CoastDistance coastDist(scene);
 Surge response(coastDist);
 std::unique_ptr<Roller> roller;
 if(fluid)roller=std::make_unique<Roller>(&coastDist,mode=="flow"?.47f:.38f);
 fprintf(stderr,"Light baked at %.2fs\n",clk.sec());
 Buffer frame(w*sampling,h*sampling);
 Print print(w,h);
 for(int k=0;k<count;++k){
  int n=first+k*step;
  Camera cam(float(n)/255,frame.w,frame.h);
  Stopwatch t;
  frame.reset();
  for(int y=0;y<frame.h;y++)for(int x=0;x<frame.w;x++)frame.color[y*frame.w+x]=mix(V(205,216,218),V(7,21,27),S(0,.74f,float(y)/frame.h));
  frame.paint(scene,cam);
  visitors(frame,cam,n/30.f);
  response.advance(n);
  wind.evaluate(n/30.f);
  auto finish=[&](const FreeSurface* fluid){
   Spindrift spray{frame,cam,coastDist,response,n/30.f};
   if(!fluid)spray.lip();
   spray.shoreBreak();spray.impact();
   print.write(frame,cam,n,fast,fluid);
  };
  if(roller){
   roller->advance(n);
   FreeSurface splash(*roller);
   breakingSea(frame,scene,cam,coastDist,response,splash,n/30.f);
   weather(frame,cam,n/30.f);
   wetFaces(frame,cam,response,n/30.f);
   splash.spindrift(frame,cam);
   finish(&splash);
  }else{
   ocean(frame,scene,cam,coastDist,response,n/30.f,fast);
   weather(frame,cam,n/30.f);
   wetFaces(frame,cam,response,n/30.f);
   finish(nullptr);
  }
  if(k<3||(k+1)%8==0)fprintf(stderr,"Frame %d (%.3f s) elapsed %.2f s\n",n,t.sec(),clk.sec());
 }
}
