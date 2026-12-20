#pragma once
#include "herd.h"

// Vortex volumes live in camera frusta. Each cell occupies a finite width
// along the viewing ray. Advection and illumination use metric distances.
// Tightly bounded frusta keep a wide column of powder at useful resolution
// without allocating the empty space between the column and the camera.
struct Storm {
 // Populate random lattice corners in the small domain visited by a
 // rising billow. This is the same procedural noise as ns3(), including
 // when a tendril strays outside the domain. No repetition is introduced.
 struct Lattice {
   int x0=0,y0=0,z0=0,n=0;
   vector<float> values;
   Lattice(V center,int count,bool use){
     if(!use)return;
     n=count;
     x0=(int)floorf(center.x)-n/2;
     y0=(int)floorf(center.y)-n/2;
     z0=(int)floorf(center.z)-n/2;
     values.resize(n*n*n);
     int p=0;
     for(int k=0;k<n;k++)for(int j=0;j<n;j++)for(int i=0;i<n;i++)
        values[p++]=rand3(i+x0,j+y0,k+z0);
   }
   float value(V p)const{
     int x=(int)floorf(p.x),y=(int)floorf(p.y),z=(int)floorf(p.z);
     int i=x-x0,j=y-y0,k=z-z0;
     if(n<2||i<0||j<0||k<0||i>=n-1||j>=n-1||k>=n-1)return ns3(p);
     float a=herm(p.x-x),b=herm(p.y-y),c=herm(p.z-z);
     const float* ptr=&values[i+n*(j+n*k)];
     auto layer=[&](int offset){
        const float* f=ptr+offset;
        return lerp(lerp(f[0],f[1],a),lerp(f[n],f[n+1],a),b);
     };
     return lerp(layer(0),layer(n*n),c)*2-1;
   }
 };
 const Camera& c;
 int x0,y0,sample,w,h,d;
 float nearZ,farZ,dd,px,ray;
 struct Medium {float tau,irradiance;};
 vector<Medium> grid;
 int startX=10000,stopX=0,startY=10000,stopY=0;
 Storm(const Camera &camera,int left,int top,int right,int bottom,int rate,float nearPlane,float farPlane,int slices):
   c(camera),x0(left),y0(top),sample(rate),w((right-left)/rate+2),h((bottom-top)/rate+2),d(slices),
   nearZ(nearPlane),farZ(farPlane),dd((farPlane-nearPlane)/slices),px(.5f*(nearPlane+farPlane)/focal),ray(dd/px),
   grid(w*h*d) {}
 Medium* at(int i,int j){return grid.data()+(i*h+j)*d;}
 float toX(float x)const{return (x-x0)/sample;}
 float toY(float y)const{return (y-y0)/sample;}
 float toZ(float z)const{return (z-nearZ)/dd-.5f;}
 // Advect material around a tapered vortex ring. Expansion follows the age
 // of a rolling wave front, with eddies left on both the rising outer side
 // and the descending inner one.
 void deposit(V ctr,V radius,float thickness,float id,float buoyancy,float swirl,float fluff=1){
   if(abs(thickness)<.002f)return;
   V center=c.project(ctr);
   float magnification=focal/max(.2f,ctr.z-radius.z);
   float sx=(radius.x+radius.z*abs(ctr.x)/ctr.z)*magnification*1.37f;
   float sy=(radius.y+radius.z*abs(ctr.y-eye)/ctr.z)*magnification*1.37f;
   int i0=max(0,int(toX(center.x-sx))),i1=min(w-1,int(toX(center.x+sx))+1);
   int j0=max(0,int(toY(center.y-sy))),j1=min(h-1,int(toY(center.y+sy))+1);
   int k0=max(0,int(toZ(ctr.z-radius.z*1.36f))),k1=min(d-1,int(toZ(ctr.z+radius.z*1.36f))+1);
   if(i1<=i0||j1<=j0||k1<=k0)return;
   V inv(1/radius.x,1/radius.y,1/radius.z);
   float coverage=thickness*dd/radius.z;
   float t=c.seconds;
   V shift{id*3.244f-t*.071f*swirl,id*1.712f-t*buoyancy*.251f,id*.313f-t*.112f};
   float wind=.743f*sinf(id*1.7f+t*.593f)+.329f*cosf(id*.917f+t*.947f);
   float roll=swirl*(.87f+.54f*wind);
   float bend=.183f*cosf(.734f*t+id*.651f);
   float stretch=.132f*sinf(t*.819f-id*.478f);
   int volume=std::getenv("FRESH_EDDIES")?0:(i1-i0)*(j1-j0)*(k1-k0);
   Lattice large(shift,10,volume>3200);
   Lattice medium(shift*2.58f+V(0,3.371f,0),18,volume>30100);
   Lattice small(shift*5.641f+V(0,1.237f,0),34,volume>207000);
   startX=min(startX,i0);stopX=max(stopX,i1);startY=min(startY,j0);stopY=max(stopY,j1);
   for(int i=i0;i<=i1;i++){
     float x=(x0+i*sample-960-c.shift)/focal;
     for(int j=j0;j<=j1;j++){
       float y=(c.horizon-y0-j*sample)/focal;
       V direction(x,y,1),inc=direction*(inv*dd);
       V origin=(direction*(nearZ+.5f*dd)+V(0,eye,0)-ctr)*inv;
       float half=dot(inc,inc);
       float center=-dot(inc,origin)/half;
       float r2=norm2(origin+inc*center);
       if(r2>1.77f)continue;
       float width=safeSqrt((1.79f-r2)/half);
       int lo=max(k0,int(center-width)),hi=min(k1,int(center+width)+1);
       V q=origin+inc*lo;
       auto* line=at(i,j);
       for(int k=lo;k<=hi;k++,q+=inc){
         float radial=norm2(q),shell=1-radial;
         if(shell<-.781f)continue;
         if(thickness<0&&line[k].tau<1e-5f)continue;
         V p=q*V(2.196f,1.869f,2.12f);
         // The head rolls outward as the rising air entrains the rim.
         float r=1.054f-1.49f*(q.x*q.x+q.z*q.z);
         float phase=.117f*roll;
         p.y-=roll*r*(.247f+.098f*q.y)+bend*q.z;
         p.x+=roll*(q.x*q.y*.29f-.24f*q.z)+bend*q.y+stretch*q.x;
         p.z+=roll*(q.z*q.y*.264f+.24f*q.x)-stretch*q.z;
         p+=V(phase*q.z,phase*q.x,phase*q.y);
         p+=shift;
         float v=large.value(p);
         float f=medium.value(p*2.58f+V(v*.642f,3.371f,v*.761f));
         float g=small.value(p*5.641f+V(f*.674f,1.237f+v*.28f,f*.916f));
         float a=shell+fluff*(.423f*v+.193f*f+.104f*g);
         if(thickness<0){
           line[k].tau*=1-min(1.f,-thickness)*step(-.02f,.671f,a);
           continue;
         }
         if(a<-.118f)continue;
         float fine=ns3(p*12.63f+V(3.841f,g*.68f,4.391f));
         a+=.059f*fluff*fine;
         float concentration=step(-.013f,.197f,a)*(.397f+.387f*a+.317f*v+.283f*f+.219f*g+.191f*fine);
         float ground=step(-.098f,.14f,eye+y*(nearZ+(k+.5f)*dd));
         line[k].tau+=coverage*max(0.f,concentration)*ground;
       }
     }
   }
 }
 void lobe(float x,float y,float radiusX,float radiusY,float thickness,float id,float depth=.51f,float buoyancy=1,float swirl=1,float fluff=1){
   float z=lerp(nearZ,farZ,depth),scale=z/focal;
   float rz=min(min(radiusX,radiusY)*.84f*scale,(farZ-nearZ)*.357f);
   deposit(c.unproject(x,y,z),V(radiusX*scale,radiusY*scale,rz),thickness,id,buoyancy,swirl,fluff);
 }
 void boils(float x,float y,float rx,float ry,int seed,float power,float clock){
   // A rolling front feeds lesser billows from the upper and lower sides.
   Rng rng(seed*7139u+53u);
   for(int k=0;k<10;k++){
     float a=rng.between(-2.73f,1.53f);
     float e=clock*rng.between(.63f,1.369f)+k*1.12f;
     float w=rng.between(.127f,.332f)*(.843f+.181f*cosf(e*.684f));
     float p=.894f+.123f*cosf(e)*sinf(a);
     float u=a-.099f*sinf(e);
     float dx=p*cosf(u),dy=p*sinf(u);
     float r=rng.between(.69f,1.13f);
     float h=rng.between(.261f,.732f);
     lobe(x+rx*dx,y+ry*dy,w*rx*r,w*ry,power*r,seed+k*4,h,1.682f,1.532f,1.271f);
   }
 }
 void sunlight(){
   // Integrate from the sun, then a second sweep from the sky. The incidence
   // varies across the narrow viewing frustum. A diffuse term models photons
   // scattered repeatedly through the pack.
   int stride=d+1;
   vector<float> previous((h+2)*stride),next((h+2)*stride);
   vector<float> sky(d);
   float dz=.272f*sample/ray;
   float sy=.53f;
   float scale=1.163f*sample/ray;
   for(int i=stopX;i>=startX;i--){
     std::fill(sky.begin(),sky.end(),0.f);
     float x=sample*i+x0;
     float stepZ=clip(dz/(1-.24f*(x-960.f)/focal),.006f,.942f);
     for(int j=startY;j<=stopY;j++){
       float y=sample*j+y0;
       float stepY=sy+.251f*(y-c.horizon)/focal;
       const float *src=previous.data()+stride*(j+1);
       float *dst=next.data()+stride*(j+1);
       auto *p=at(i,j);
       for(int k=0;k<d;k++){
         float light=lerp(lerp(src[k],src[k+1],stepZ),lerp(src[k-stride],src[k-stride+1],stepZ),stepY);
         float tau=p[k].tau;
         float diffuse=sky[k];
         light+=.5f*scale*tau;
         diffuse+=.5f*tau*(sample/ray);
         dst[k]=light+.5f*scale*tau;
         sky[k]=diffuse+.5f*tau*(sample/ray);
         if(tau<=1e-5f)continue;
         float a=expf(-light*.71f),b=expf(-diffuse*.461f),multiple=expf(-light*.143f);
         float bounce=step(529.f,805.f,y);
         p[k].irradiance=sat(.289f+.194f*a+.182f*b+.321f*multiple+.089f*bounce);
       }
     }
     std::swap(previous,next);
   }
 }
 void composite(Image& dst,const Grid& depth,Stage& stage,float exposure=1){
   if(stopX<startX)return;
   sunlight();
   Image radiance(w,h);Grid opacity(w,h),distance(w,h),spread(w,h);
   for(int i=startX;i<=stopX;i++)for(int j=startY;j<=stopY;j++){
     auto *p=at(i,j);
     float total=0,ill=0,m=0,s=0;
     for(int k=0;k<d&&total<.999f;k++)if(p[k].tau>1.e-5f){
        float a=(1-total)*(1-expf(-p[k].tau));
        ill+=p[k].irradiance*a;
        total+=a;m+=a*k;s+=a*k*k;
     }
     opacity(i,j)=total;
     if(total>.0001f){
       float mean=m/total;
       distance(i,j)=nearZ+dd*(.5f+mean);
       spread(i,j)=dd*(.69f+1.529f*safeSqrt(s/total-mean*mean));
       float light=sat(ill/total*exposure);
       V col=lerp(V(144,155,178),V(247,249,252),light);
       radiance(i,j)=col*total;
     }
   }
   int xBegin=max(0,x0+startX*sample-sample),xEnd=min(W,x0+stopX*sample+sample);
   int yBegin=max(0,y0+startY*sample-sample),yEnd=min(H,y0+stopY*sample+sample);
   V underLens=c.shiftAt(.5f*(nearZ+farZ));
   for(int y=yBegin;y<yEnd;y++)for(int x=xBegin;x<xEnd;x++){
     float u=toX(float(x)-underLens.x),v=toY(float(y)-underLens.y);
     float a=opacity.interp(u,v);
     if(a<.0003f)continue;
     V light=radiance.interp(u,v);
     float z=distance.interp(u,v),r=max(.03f,spread.interp(u,v));
     auto apply=[&](V &color,float hit,float alpha){
       if(hit<nearZ||alpha==0)return;
       float visibility=hit>farZ?1:step(z-r,z+r,hit);
       color=color*(1-a*visibility)+light*(alpha*visibility);
     };
     apply(dst(x,y),depth(x,y),1);
     if(x>=stage.x0&&x<stage.x1&&y>=stage.y0&&y<stage.y1){
       int i=(x-stage.x0)*stage.aa,j=(y-stage.y0)*stage.aa;
       for(int sy=0;sy<stage.aa;sy++)for(int sx=0;sx<stage.aa;sx++){
         auto &q=stage.animal(i+sx,j+sy);
         apply(q.c,q.z,q.alpha);
       }
     }
   }
 }
};
