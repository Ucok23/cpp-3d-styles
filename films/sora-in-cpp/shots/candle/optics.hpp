#pragma once
#include "groom.hpp"
inline void boxPass(vector<V>& im,vector<V>& tmp,int w,int h,int R){
 float gain=1.f/(R*2+1);
 for(int y=0;y<h;++y){
  V*row=im.data()+y*w,*out=tmp.data()+y*w;
  V c=row[0]*(R+1.f);
  for(int i=1;i<=R;++i)c+=row[i];
  for(int x=0;x<w;++x){
   out[x]=c*gain;
   c+=row[min(w-1,x+R+1)]-row[max(0,x-R)];
  }
 }
 vector<V> acc(w);
 for(int y=0;y<=R;++y)for(int x=0;x<w;++x)acc[x]+=tmp[y*w+x]*(y?1.f:R+1.f);
 for(int y=0;y<h;++y){
  const V *a=tmp.data()+min(h-1,y+R+1)*w,*b=tmp.data()+max(0,y-R)*w;
  V* row=im.data()+y*w;
  for(int x=0;x<w;++x){row[x]=acc[x]*gain;acc[x]+=a[x]-b[x];}
 }
}
inline vector<V> expose(const Plate& plate,int w,int h){
 auto& p=plate.pose;
 vector<V> im(w*h),work(w*h);
 int factor=plate.w/w;
 float rz=w/960.f;
 for(int y=0;y<h;++y)for(int x=0;x<w;++x){
  V c;
  for(int j=0;j<factor;++j)for(int i=0;i<factor;++i)c+=plate.film[(y*factor+j)*plate.w+x*factor+i].c;
  im[y*w+x]=c/float(factor*factor);
 }
 // A projected circle of confusion is determined from the 3D hit.
 // The curved focal surface crosses the eyes and again at the candle.
 // Approximate the aperture integral by interpolating three low-pass bands.
 vector<float> defocus(im.size());
 for(int j=0;j<h;++j)for(int i=0;i<w;++i){
  int k=j*w+i;
  float x=(i+.5f)/rz,y=(j+.5f)/rz;
  const Sample& tap=plate.film[(j*factor+factor/2)*plate.w+i*factor+factor/2];
  float z=tap.z, coc=.37f;
  switch(tap.tag) {
    case Globe: coc=.58f+.0047f*abs(z-212);break;
    case Skull:
      coc=.361f+.0041f*abs(z-224)*s(-47,121,x-p.skull.o.x);
      coc+=.17f*s(82,11,y);
      coc+=.73f*s(99,171,x-p.skull.o.x);
      break;
    case Horn: coc=.51f+.85f*s(163,50,z);break;
    case Auricle: coc=.49f+.27f*s(169,46,z);break;
    case Crown: coc=.67f;break;
    case Palm:
      coc=.694f+.53f*s(87,33,z)+1.29f*s(38,-34,z);
      coc+=.64f*s(81,57,p.t)*s(13,31,p.t);
      coc+=1.17f*s(142,151,p.t)*s(166,157,p.t);
      coc+=.41f*s(142,156,p.t);
      coc+=.62f*s(145,127,p.t)*s(125,142,p.t);
      break;
    case BackArm: coc=2.21f-1.27f*p.plant+.74f*s(5,-42,z);break;
    case Brush: coc=.422f;break;
    case SetWall:
      coc=y<416?.5f:.15f+3.31f*s(461,421,y)+3.1f*s(467,496,y);
      break;
    case Wax: coc=.46f;break;
    case Muzzle:coc=.38f+.0026f*abs(z-215);break;
    case Pelt: coc=.224f;break;
    case Forearm: coc=.28f;break;
  }
  float radius=coc*rz*.5f;
  defocus[k]=sq(radius);
 }
 // The nearest strands scatter a fraction of their flux to both sides
 // of the geometric silhouette. An aperture straddling a background hit
 // and a nearby lock carries the foreground blur into adjacent samples.
 vector<float> halo(w*h);
 for(int j=1;j<h-1;++j)for(int i=1;i<w-1;++i){
  int k=j*w+i;
  int u=i*factor+factor/2,v=j*factor+factor/2;
  const auto* point=plate.film.data()+v*plate.w+u;
  float current=defocus[k];
  for(int b=-1;b<=1;++b)for(int a=-1;a<=1;++a){
   const auto& p=point[b*factor*plate.w+a*factor];
   if(p.z<point->z+9.f||p.tag==SetWall)continue;
   float energy=.69f*defocus[k+a+b*w]+.13f*rz;
   current=max(current,energy);
  }
  halo[k]=current;
 }
 for(int k=0;k<w*h;++k)defocus[k]=max(defocus[k],halo[k]);
 vector<V> blur=im;
 float prior=0;
 for(int R: {1,max(1,int(rz*.65f)),max(1,int(rz*1.42f))}){
  boxPass(blur,work,w,h,R);
  float next=prior+float(R*(R+1))/3.f;
  for(int i=0;i<w*h;++i){
    float k=sat((defocus[i]-prior)/(next-prior));
    im[i]=mix(im[i],blur[i],k);
  }
  prior=next;
 }
 const int d=4,ww=w/d,hh=h/d;
 vector<V> flare(ww*hh);
 for(int y=0;y<h;++y)for(int x=0;x<w;++x){
  V c=im[y*w+x];flare[(y/d)*ww+x/d]+=c*(s(83,328,max3(c))*(1.f/(d*d)));
 }
 boxPass(flare,work,ww,hh,max(1,int(rz*2.2f)));
 boxPass(flare,work,ww,hh,max(1,int(rz*2.1f)));
 auto glow=flare;
 boxPass(glow,work,ww,hh,max(1,int(rz*7.5f)));
 boxPass(glow,work,ww,hh,max(1,int(rz*7.5f)));
 for(int j=0;j<h;++j)for(int i=0;i<w;++i){
  int k=j*w+i;
  float x=(i+.5f)/rz,y=(j+.5f)/rz;
  float u=max(0.f,(i+.5f)/d-.5f),v=max(0.f,(j+.5f)/d-.5f);
  int l=min(ww-2,int(u)),m=min(hh-2,int(v));
  auto sample=[&](const vector<V>& arr){
   const V* a=arr.data()+m*ww+l;
   return mix(mix(a[0],a[1],u-l),mix(a[ww],a[ww+1],u-l),v-m);
  };
  V light=sample(flare)*.092f+sample(glow)*V(.054f,.044f,.031f);
  light+=V(46,13,6)*spot((x-p.flame.x)/44,(y-p.flame.y+18)/62);
  light+=V(11,2,1)*spot((x-p.flame.x)/72,(y-p.flame.y+14)/87);
  light+=V(37,1,1)*spot((x-p.hand.x)/35,(y-p.hand.y-23)/24)*s(174,52,len(p.flame-p.hand))*p.palm;
  im[k]+=light;
 }
 return im;
}
// Film response and grain occur once, after integrating over the whole
// shutter interval. Colour is carried as scene-linear RGB until this point.
inline vector<unsigned char> develop(const vector<V>& radiance,float gain,int frame){
 vector<unsigned char> out(3*radiance.size());
 for(size_t k=0;k<radiance.size();++k){
  V rgb=display(radiance[k]*gain);
  float grain=rnd(k+uint32_t(frame)*98423u)*.7f;
  auto color=[&](float v){
   if(v>218.f)v=218.f+45.f*(1-expf((218.f-v)/45.f));
   return (unsigned char)std::clamp(v+.5f+grain,0.f,255.f);
  };
  out[k*3]=color(rgb.x);out[k*3+1]=color(rgb.y);out[k*3+2]=color(rgb.z);
 }
 return out;
}
