#pragma once
#include "atelier.h"
namespace face {
// Fine surface of the stratum corneum. A cell is a small patch between
// several natural furrows. The furrows turn and change pitch as tension
// passes from the smooth forehead to the malar pad and the tip of the nose.
struct Relief {
 float crest=0,channel=0,pitting=0,vascular=0,oil=0,water=0;
 Relief()=default;
 Relief(float x,float y,bool ala=false){
  if(x<350||x>691||y>354||y<2)return;
  const float bend=noise(x*.047f,y*.047f,2912u);
  const float u=x+.16f*y+1.71f*bend+.35f*noise(x*.31f,y*.27f,311u);
  // Integrate the tangent field locally rather than rotating about the
  // stage origin. Cells can stretch around a fold without tearing apart.
  const float uv=.41f*noise(.17f*u,.19f*y,531u)+.42f*noise(.27f*u,.24f*y,919u);
  float a=u*(ala?.34f:.292f)+.36f*uv;
  float b=(y+(ala?.64f:.23f)*x+1.49f*bend+1.51f*uv)*(ala?.287f:.205f);
  int i0=int(floorf(a)),j0=int(floorf(b));
  float first=5,second=5,spot=0,dx=0,dy=0;
  for(int j=j0-1;j<=j0+1;j++)for(int i=i0-1;i<=i0+1;i++){
   float p=a-i-.5f-.508f*randCell(i,j,7977);
   float q=b-j-.5f-.489f*randCell(i,j,2753);
   float r=p*p+q*q;
   if(r<first){
    dx=p;dy=q;
    second=first;first=r;spot=randCell(i,j,6124);
   }else if(r<second)second=r;
  }
  float ridge=sqrtf(second)-sqrtf(first);
  float grain=bell(ridge/(.089f+.051f*spot));
  float worn=bell((ridge-.173f)/.147f);
  float pore=bell(sqrtf(first)/(.163f+.064f*spot));
  float pit=pore*(.52f+2.73f*(dx-dy));
  float fore=g(x,y,594,64,94,57);
  float cheek=g(x,y,432,238,77,54)+.48f*g(x,y,490,286,57,36);
  float angleWeight=gate(381,666,43,x)*gate(12,317,42,y);
  float skin=ala?1.f:sat(fore+.51f*cheek+.36f*angleWeight);
  float dryness=(.41f+.21f*spot+.34f*bend+.31f*uv)*skin;
  float cut=gate(-.57f,.56f,.27f,uv)*skin;
  crest=(.44f*worn+.17f*spot)*dryness;
  channel=(.73f*grain+.27f*worn)*dryness;
  pitting=(.61f+.53f*spot)*pit*cut;
  float red=noise(.041f*x,.035f*y,1691u)+.37f*noise(.087f*x,.091f*y,1673u);
  float branch=noise(.112f*u,.066f*(y+.57f*x),737u);
  vascular=skin*(.36f*red+.25f*branch+.24f*bend);
  oil=skin*sat(.54f+.31f*red+.24f*bend+.29f*spot+.23f*uv-.39f*grain-.42f*pore);
  water=skin*(.35f*uv+.32f*spot+.28f*branch+.37f*worn-.23f*grain-.12f*pore);
 }
 float height()const{return .19f*crest-.141f*channel-.227f*pitting+.09f*water;}
 V transmission()const{
  float dark=21*channel+13*pitting;
  return V(1.f,.93f,.88f)*(16*crest-dark+3*water)+V(12,-4,-6)*vascular;
 }
};
struct Arc {
 float line=0,width=0,brow=0,temple=0,sag=0;
 Arc(float x,float y){
  if(x<351||x>704||y<2||y>317)return;
  float h=x-568.f;
  float grain=noise(.071f*x,.083f*y,823u)+.33f*noise(.267f*x,.127f*y,635u);
  float v=54+.045f*h+4.87f*sinf(.0251f*h)-.00058f*h*h+1.71f*sinf(x*.048f)+.49f*grain;
  float w=74+.018f*h+2.46f*sinf(.033f*h)+1.44f*sinf(.063f*x)-.27f*grain;
  float d=x-613.6f+.077f*(y-99)+.00315f*sq(y-99)+.49f*grain;
  float upper=gate(521,633,61,x);
  float lower=gate(470,537,53,x);
  float corrugator=gate(80,129,28,y);
  line=upper*bell((y-v+.9f)/(1.126f+.127f*grain));
  line+=lower*.73f*bell((y-w)/(1.4f+.11f*grain));
  line+=.41f*upper*bell((y-v+18+.057f*h+2.42f*cosf(.051f*x))/1.5f)*smooth(546,641,x);
  width=upper*(.77f*bell((y-v-6)/6.47f)-.62f*bell((y-v+4.27f)/6.7f));
  width+=lower*(.51f*bell((y-w-6)/4.7f)-.46f*bell((y-w+2.f)/4.12f));
  brow=corrugator*(.67f*bell((d+4.6f)/3.28f)-bell((d-.16f)/1.88f));
  brow-=corrugator*.36f*bell((d-2.31f)/3.47f);
  temple=gate(87,138,32,y)*gate(437,522,59,x);
  sag=bell((x-452+.076f*(y-235))/77)*bell((y-226)/41);
 }
};
}
