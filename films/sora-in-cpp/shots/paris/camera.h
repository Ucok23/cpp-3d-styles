#pragma once
#include "atelier.h"
namespace camera {
// Intensity transport for the last glass and the shutter. Values below
// the toe still have a linear component. Bright slivers consequently
// transfer their energy through the aperture even when subpixel.
inline float linear(float x){x=std::clamp(x,0.f,367.f);return x*(1+.0053f*x);}
inline float code(float e){return (sqrtf(max(.01f,1.f+.0212f*e))-1)*(1/.0106f);}
inline V radiance(V c){return {linear(c.x),linear(c.y),linear(c.z)};}
inline V tone(V c){return {code(c.x),code(c.y),code(c.z)};}
// Preintegrate the pupil, its spherical shoulder and the finite width of
// a photosite. The aperture is evaluated at every depth. It can be reused
// throughout a shot since its shape stays fixed.
struct Pupil{
 static constexpr int taps=8,levels=64;
 struct Point {int x=0,y=0,step=0,r2=0;};
 vector<Point> locations;
 float falloff[levels][2*taps*taps+1]{};
 int range[levels]{};
 explicit Pupil(int w){
  for(int y=-taps;y<=taps;y++)for(int x=-taps;x<=taps;x++)
   locations.push_back({x,y,x+y*w,x*x+y*y});
  std::sort(locations.begin(),locations.end(),[](Point a,Point b){return a.r2<b.r2;});
  for(int n=0;n<levels;n++){
   float r=.42f+n*.092f,s=0;
   for(auto&p:locations){
    float d=sqrtf(float(p.r2));
    float rim=smooth(r+.93f,r-.78f,d);
    float bowl=bell(d/(.79f+.55f*r));
    float blade=.57f*rim+.43f*bowl;
    float psf=.973f*blade+.027f*bell(d/(1.46f+.13f*r));
    if(psf<.001f)continue;
    falloff[n][p.r2]=psf;s+=psf;
    ++range[n];
   }
   for(float&f:falloff[n])f/=s;
  }
 }
};
struct Finish{
 int w,h;
 vector<V> source,focused;
 vector<float> depth;
 vector<uint8_t> radius,bytes;
 Pupil pupil;
 int gw,gh;
 vector<V> bloom,temp;
 Finish(int w,int h):w(w),h(h),source(w*h),focused(w*h),depth(w*h),radius(w*h),bytes(w*h*3),pupil(w),gw(w/4),gh(h/4),bloom(gw*gh),temp(gw*gh){}
 void expose(const Canvas&c,float weight,bool first){
  if(c.w==w){
   for(int i=0;i<w*h;i++){
    if(first){source[i]=radiance(c.rgb[i])*weight;depth[i]=c.zz[i];}
    else source[i]+=radiance(c.rgb[i])*weight;
   }
  }else{
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    int j=(y*2)*c.w+x*2,i=y*w+x;
    V a=radiance(c.rgb[j]),b=radiance(c.rgb[j+1]);
    V d=radiance(c.rgb[j+c.w]),e=radiance(c.rgb[j+c.w+1]);
    V sub=(a+b+d+e)*(weight*.25f);
    if(first){
     source[i]=sub;
     depth[i]=max(max(c.zz[j],c.zz[j+1]),max(c.zz[j+c.w],c.zz[j+c.w+1]));
    }else source[i]+=sub;
   }
  }
 }
 void focus(const Action&a){
  float scale=w/1920.f;
  Action follow(max(0.f,a.f-1.54f));
  float focusZ=follow.project({506,165,-31}).z;
  float focusLag=2.87f*sinf(.044f*a.f)+3.25f*cosf(.092f*a.f);
  focusZ+=focusLag;
  float turn=smooth(.03f,.23f,a.yaw);
  float scatter=1.08f+.13f*turn;
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;
   float z=depth[i];
   float field=sq((x-.55f*w)/w)+sq((y-.32f*h)/w);
   // In weak perspective the defocus disk is proportional to the
   // distance from the focused plane divided by distance from the lens.
   float gap=fabsf(z-focusZ);
   float blur=.0131f*gap*(1710.f/(1710.f-std::clamp(z,-711.f,244.f)));
   if(z< -600)blur=1.35f;
   float size=sqrtf(scatter*scatter+blur*blur)+field*.83f;
   int level=std::clamp(int((size*scale-.42f)/.092f+.5f),0,Pupil::levels-1);
   radius[i]=uint8_t(level);
  }
  auto&points=pupil.locations;
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x,level=radius[i];
   bool center=x>=8&&x<w-8&&y>=8&&y<h-8;
   int n=pupil.range[level];
   auto*kernel=pupil.falloff[level];
   float z=depth[i],area=0;
   V collected;
   for(int t=0;t<n;t++){
    auto p=points[t];
    int j=center?i+p.step:
      std::clamp(y+p.y,0,h-1)*w+std::clamp(x+p.x,0,w-1);
    float dz=depth[j]-z;
    float w0=kernel[p.r2];
    if(dz>41){
     // A foreground ray covers a fraction of the background aperture.
     float cover=pupil.falloff[radius[j]][p.r2];
     w0=mix(w0,cover,smooth(41,101,dz));
    }
    if(dz<-62)w0*=.83f;
    collected+=source[j]*w0;
    area+=w0;
   }
   focused[i]=tone(collected/max(.004f,area));
  }
 }
 void halation(){
  for(int y=0;y<gh;y++)for(int x=0;x<gw;x++){
   V sum;
   for(int j=0;j<4;j++)for(int i=0;i<4;i++){
    V c=focused[(4*y+j)*w+4*x+i];
    float v=.26f*c.x+.61f*c.y+.13f*c.z;
    sum+=c*(.11f+.89f*smooth(139,238,v));
   }
   bloom[y*gw+x]=sum*(1.f/16);
  }
  for(int n:{1,2,3}){
   for(int y=0;y<gh;y++)for(int x=0;x<gw;x++){
    int j=y*gw;
    temp[j+x]=bloom[j+x]*.43f+(bloom[j+max(0,x-n)]+bloom[j+min(gw-1,x+n)])*.285f;
   }
   for(int y=0;y<gh;y++)for(int x=0;x<gw;x++)
    bloom[y*gw+x]=temp[y*gw+x]*.43f+(temp[max(0,y-n)*gw+x]+temp[min(gh-1,y+n)*gw+x])*.285f;
  }
 }
 void finish(const Action&a){
  focus(a);halation();
  Rand r(1205761+uint32_t(a.f)*817404u);
  float scale=w/1920.f;
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;
   float u=(x-.5f*w)/w,v=(y-.5f*h)/w;
   V color=focused[i];
   V rimX=focused[y*w+min(w-1,x+1)]-focused[y*w+max(0,x-1)];
   V rimY=focused[min(h-1,y+1)*w+x]-focused[max(0,y-1)*w+x];
   V radial=(rimX*u+rimY*v)*scale;
   color+=radial*V(.141f,.007f,-.231f);
   float gx=std::clamp(x*.25f-.375f,0.f,gw-1.001f);
   float gy=std::clamp(y*.25f-.375f,0.f,gh-1.001f);
   int j=int(gy)*gw+int(gx);float tx=fract(gx),ty=fract(gy);
   V glow=mix(mix(bloom[j],bloom[j+1],tx),mix(bloom[j+gw],bloom[j+gw+1],tx),ty);
   color+=glow*V(.029f,.021f,.017f);
   color*=.996f-.061f*(u*u+v*v);
   auto shoulder=[](float x){return x>201?201+(x-201)/(1+(x-201)*.0089f):x;};
   color=V(shoulder(color.x),shoulder(color.y),shoulder(color.z));
   float gr=(r.bipolar()+r.bipolar())*(.81f+.40f*smooth(8,138,color.y));
   color+=V(gr,gr,gr+.31f*r.bipolar());
   color=limit(color+V::all(.5f));
   bytes[3*i]=uint8_t(color.x);bytes[3*i+1]=uint8_t(color.y);bytes[3*i+2]=uint8_t(color.z);
  }
 }
};
}
