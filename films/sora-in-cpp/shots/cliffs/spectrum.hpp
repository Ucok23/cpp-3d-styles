#pragma once
#include "core.hpp"
#include <complex>

// Wind waves ride on top of the longer shoaling waves. Each band has its
// own dispersive phase speed and an angular spread about the prevailing
// wind. The optical footprint progressively integrates the short wavelengths.
struct GravityBand {
 using Complex=std::complex<float>;
 static constexpr int N=256;
 static constexpr int mask=N-1;
 struct Mode {Complex amplitude;float omega;};
 vector<Mode> spectral;
 vector<V> slopes;
 float xAxis,yAxis,scale;
 std::array<Complex,N> twiddle;
 GravityBand(float metres,float bearing,float peak,float exponent,float sigma,u32 seed):
   spectral(N*N),slopes(N*N),xAxis(cosf(bearing)),yAxis(sinf(bearing)),scale(N/metres){
  for(int n=0;n<N;n++)twiddle[n]={cosf(TAU*n/N),sinf(TAU*n/N)};
  Dice rng{seed};float weight=0;
  float k0=TAU/peak;
  for(int j=0;j<N;j++)for(int i=0;i<N;i++){
   int m=j*N+i;
   float x=TAU*(i<N/2?i:i-N)/metres;
   float y=TAU*(j<N/2?j:j-N)/metres;
   float k=sqrtf(x*x+y*y);
   if(k<.0001f)continue;
   float direction=powf(sat(.96f*y/k+.04f),exponent)+.043f;
   float ratio=k0/k;
   float spectrum=sq(sq(ratio))*expf(-1.28f*sq(ratio))*direction;
   float cutoff=S(.84f,.56f,k/(PI*scale));
   float magnitude=sqrtf(max(.0f,-spectrum*logf(max(1.e-8f,rng.pick()))))*cutoff;
   float phase=rng.pick()*TAU;
   spectral[m].amplitude={cosf(phase)*magnitude,sinf(phase)*magnitude};
   // Deep water dispersion with surface tension in the capillary tail.
   spectral[m].omega=sqrtf(k*(9.81f+.000073f*k*k));
   weight+=.5f*sq(magnitude)*sq(scale)*(sq(sinf(x/scale))+sq(sinf(y/scale)));
  }
  float normalize=sigma/sqrtf(weight);
  for(auto& m:spectral)m.amplitude*=normalize;
 }
 void transform(Complex* p,int stride)const{
  for(int i=1,j=0;i<N;i++){
   int bit=N>>1;
   for(;j&bit;bit>>=1)j^=bit;
   j^=bit;
   if(i<j)std::swap(p[i*stride],p[j*stride]);
  }
  for(int length=2;length<=N;length*=2){
   int advance=N/length;
   for(int j=0;j<N;j+=length)for(int i=0;i<length/2;i++){
    int a=(i+j)*stride,b=(i+j+length/2)*stride;
    Complex u=p[a],v=p[b]*twiddle[i*advance];
    p[a]=u+v;p[b]=u-v;
   }
  }
 }
 void evaluate(float time){
  vector<Complex> z(N*N);
  for(int i=0;i<N*N;i++){
   float phase=-time*spectral[i].omega;
   z[i]=spectral[i].amplitude*Complex(cosf(phase),sinf(phase));
  }
  for(int i=0;i<N;i++)transform(z.data()+i*N,1);
  for(int i=0;i<N;i++)transform(z.data()+i,N);
  for(int j=0;j<N;j++)for(int i=0;i<N;i++){
   float x=.5f*scale*(z[j*N+((i+1)&mask)].real()-z[j*N+((i-1)&mask)].real());
   float y=.5f*scale*(z[((j+1)&mask)*N+i].real()-z[((j-1)&mask)*N+i].real());
   slopes[j*N+i]={xAxis*x-yAxis*y,yAxis*x+xAxis*y,z[i+j*N].real()};
  }
 }
 inline V read(float a,float b)const{
  float x=(xAxis*a+yAxis*b)*scale;
  float y=(xAxis*b-yAxis*a)*scale;
  float u=floorf(x),v=floorf(y);
  float s=x-u,t=y-v;
  int i=int(u)&mask,j=int(v)&mask;
  int ii=(i+1)&mask,jj=(j+1)&mask;
  return mix(mix(slopes[i+j*N],slopes[ii+j*N],s),mix(slopes[i+jj*N],slopes[ii+jj*N],s),t);
 }
};
struct WindSea {
 GravityBand swell{104.61f,.38f,19.7f,5.1f,.048f,216622};
 GravityBand waves{29.31f,-.47f,3.1f,12.4f,.063f,17318};
 GravityBand ripples{11.78f,-.21f,.71f,18.1f,.074f,541709};
 void evaluate(float t){
  swell.evaluate(t);waves.evaluate(t);ripples.evaluate(t);
 }
 V read(V p,float footprint)const{
  V q=swell.read(p.x,p.y);
  float m=S(1.15f,.19f,footprint);
  if(m>.001f){
   V mid=waves.read(p.x+.19f*q.z,p.y-.71f*q.z);
   q+=mid*m;
   float f=S(.49f,.127f,footprint);
   if(f>.001f)q+=ripples.read(p.x+.28f*q.z,p.y-.23f*q.z-.21f*mid.x)*f;
  }
  return q;
 }
};
