#pragma once
#include "alpine.h"

// The underskin of the trunk is a flexible tube. Its skin is a sheet folded
// across the direction of contraction and broken into plates along the grain.
// Build the relief once on the relaxed muscle, then carry it with the animal.
namespace HideDetail {
struct Cell {
  float seam,edge;
};
inline Cell cell(float x,float y,int seed){
  int i=(int)floorf(x),j=(int)floorf(y);
  float a=10,b=10;
  for(int iy=j-1;iy<=j+1;iy++)for(int ix=i-1;ix<=i+1;ix++){
    float px=ix+.075f+.85f*rand2(ix,iy,seed);
    float py=iy+.1f+.8f*rand2(ix,iy,seed+756);
    float d=sq(x-px)+sq(y-py);
    b=min(b,max(a,d));a=min(a,d);
  }
  float e=safeSqrt(b)-safeSqrt(a);
  return {gauss(e*9.3f),step(.31f,.0f,e)};
}
struct Relief {
  float depth,age,shade,dirt,tau;
};
struct Follicles {
  Bitmap<Relief> tile;
  static Relief sample(float a,float t,int id){
    // t runs from the bridge to the tip. The larger bends at the top spread
    // under the weight of the lower trunk. Smaller wrinkles split off along
    // either side of a bend and gradually disappear into the flank.
    float x=a*.362f,y=t*3.30f;
    float q=step(.28f,.82f,t),r=step(.59f,.27f,t);
    float s=x+id*3.17f;
    float radial=sinf(a),shoulder=1-cosf(a);
    float center=gauss(radial*1.17f);
    float side=step(.46f,.92f,abs(radial))*step(.50f,.24f,t);
    float sag=shoulder*(.107f*step(.492f,.259f,t)-.027f*q)+.023f*radial*(.281f+ns(y*1.1f,3+id));
    float cant=q*(.014f*radial+.013f*ns(5.11f*s,3.7f*y,631));
    float buckle=(.011f-.004f*q)*fb(s*5.37f,y*4.58f,3,.446f,594);
    float gy=y-sag+(.0113f-.0047f*q)*fb(7*s,5*y,3,.55f,91)+.0023f*ns(s*55,y*49,37)+cant+buckle;
    // Shortening is greater at the bridge than on the two flanks.
    gy+=.122f*step(.0f,.214f,y)*step(1.94f,.864f,y)*(.37f+.63f*center);
    float gx=s+.024f*ns(s*4,y*4,98)+.0056f*fb(s*21,y*11,3,.53f,71);
    // Relaxed distances between primary folds, in metres of skin.
    constexpr float bend[]={
      -.19f,.039f,.296f,.501f,.694f,.861f,1.054f,1.237f,1.412f,1.558f,1.687f,1.805f,
      1.889f,1.983f,2.040f,2.103f,2.168f,2.224f,2.282f,2.342f,2.406f,2.451f,2.49f,
      2.53f,2.568f,2.608f,2.646f,2.682f,2.722f,2.766f,2.806f,2.848f,2.886f,2.928f,
      2.972f,3.009f,3.041f,3.086f,3.122f,3.162f,3.20f,3.246f,3.293f,3.37f,3.45f
    };
    constexpr int count=sizeof(bend)/sizeof(bend[0]);
    int b=std::upper_bound(bend+1,bend+count-1,gy)-bend;
    float mid=step(.26f,.54f,t)*step(.87f,.59f,t);
    float wrinkle=0,occlusion=0,wear=0,incisions=0,raised=0;
    for(int k=max(b-2,1);k<min(b+2,count-1);k++){
      float spacing=min(bend[k]-bend[k-1],bend[k+1]-bend[k]);
      float shift=ns(3.1f*s,k*3.77f,49)*.121f+ns(s*17,k*4.51f,24)*.029f;
      shift+=.073f*radial*ns(k*.243f,4.561f);
      float pull=step(-.35f,-.81f,ns(6*s,k*1.17f,334));
      shift+=(.059f+.11f*side)*pull;
      float cut=gy-bend[k]-spacing*shift;
      float width=(.0103f+spacing*.024f)*(.734f+.537f*noise(gx*12,k,86))*(1-.447f*q);
      float dist=cut/width;
      float erosion=(.51f+.81f*noise(gx*5.f,k*6.5f,51))*(.79f+.31f*noise(gx*23.f,k*1.35f,3));
      float breakage=step(-.663f,-.223f,ns(7*gx+ns(11*s,4*y)*.192f,3.16f*k,995));
      float arc=gauss((radial*.613f+.52f*ns(k*.7f,9.58f))/.447f);
      erosion*=(1-.34f*side)*(1-.68f*pull)*(.681f+.491f*breakage)*(.823f+.346f*arc);
      float valley=gauss(dist*(.62f+.21f*center));
      float upper=gauss((dist+1.7f)*.476f),lower=gauss((dist-1.9f)*.53f);
      float amplitude=erosion*(.022f+.009f*mid-.014f*q);
      // The upper lip of a fold protrudes, with an undercut just below.
      wrinkle+=amplitude*(.677f*upper-1.089f*valley+.216f*lower);
      wear+=.71f*erosion*(upper+.35f*lower);
      occlusion+=erosion*valley;
      float branch=(cut/spacing-.403f-.249f*ns(gx*8.4f,k*2.11f)-.25f*radial)/.089f;
      float secondary=gauss(branch)*step(.36f,.71f,noise(gx*9.6f,k,93));
      wrinkle-=amplitude*.352f*secondary;occlusion+=secondary*.33f;
      // Each lip has its own population of short cracks. They stop at
      // the next compression fold and are sheared by the resting muscle.
      if(k<=11){
        float high=bend[k+1]-bend[k];
        float h=cut/high;
        if(h>-.089f&&h<1.117f){
           float pitch=.061f+.019f*rand2(k,k,87);
           float lane=gx/pitch+.513f*ns(k*.973f,4.2f);
           int idx=int(floorf(lane));
           for(int j=idx-1;j<=idx+1;j++){
              float position=j+.016f+.965f*rand2(k,j,5231);
              float tilt=.814f*(rand2(j,k,1783)-.5f);
              float x=lane-position-tilt*(h-.417f)-.082f*ns(6*h,3.31f*j,173);
              float span=.291f+.629f*rand2(k,j,724);
              float start=-.09f+(1.14f-span)*rand2(j,k,19);
              float presence=step(start-.046f,start+.136f,h)*step(start+span+.061f,start+span-.143f,h);
              float radius=.067f+.115f*rand2(j,k,489);
              float strength=(.411f+.846f*rand2(j,k,419))*presence;
              float cut=gauss(x/radius);
              float roll=gauss((x+.23f)/.16f);
              incisions+=cut*strength;
              raised+=roll*strength;
           }
        }
      }
    }
    // A vertical grain above the tusk roots, blunted by weathering. Further
    // down, tension shears the small scales towards the circumferential folds.
    float grainstep=.064f+.031f*noise(s*2,gy*2,99);
    float u=gx/grainstep +.24f*ns(gx*9,gy*2.42f,53)+.067f*ns(gx*41,y*13);
    float v=gy*3.43f+.42f*ns(gx*6,gy*3,111);
    Cell cracked=cell(u,v,72);
    Cell grain=cell(gx*34,gy*42,730);
    float scales=(cracked.seam*.68f+cracked.edge*.47f)*(.78f+.51f*ns(gx*11,v*1.13f,66));
    float speckle=fb(gx*89,gy*71,3,.51f);
    float split=sat(-.33f+ns(gx*43,gy*3.7f,19));
    float plates=.0056f*ns(gx*21,gy*6.7f)+.0031f*ns(gx*63,gy*11,25)
                   -.0051f*scales-.0038f*split-.0181f*incisions+.0057f*raised;
    plates*=.863f+.261f*ns(gx*7,gy*6,591);
    float grooves=.0023f*ns(gx*27,gy*54,3)-.0013f*grain.seam+.00094f*speckle;
    float foldbreak=step(.26f,.72f,ns(7*gx,gy*2.14f,291));
    float scar=step(.38f,.677f,ns(gx*23,gy*3.96f,311))*step(.36f,.51f,t)*step(.96f,.76f,t);
    wrinkle*=1-.599f*foldbreak-.159f*scar;
    float fine=.0037f*ns(gx*21,gy*11)*step(.43f,.63f,t)-.0064f*scar
      +.0071f*ns(gx*16,gy*9)*step(.271f,.51f,t)*step(.82f,.59f,t);
    float muscle=.009f*ns(gx*6.8f,gy*3.74f,97)+.006f*ns(gx*12,gy*6.4f,33);
    float wrinkles=(wrinkle+plates*r+grooves*(.78f-.36f*q)+fine+muscle)*(1-.97f*step(.938f,.993f,t));
    float dark=occlusion*(.82f-.443f*foldbreak-.036f*q)+incisions*.483f*r+scales*.203f*r+.107f*grain.edge+.192f*split*r+.164f*scar;
    float stain=fb(gx*21,gy*18,4,.57f,38);
    float ash=fb(gx*6.4f,gy*4.4f,5,.57f,17);
    float age=.844f+.101f*ash+.131f*stain+.088f*speckle+.34f*wear+.273f*raised;
    float shade=sat(1-dark*(1-.74f*step(.91f,.976f,t)));
    return {wrinkles,age,shade,ash,r};
  }
  void lay(int uSteps,int vSteps,int id){
    if(tile.w==uSteps+1&&tile.h==vSteps+1)return;
    tile.resize(uSteps+1,vSteps+1);
    for(int j=0;j<=vSteps;j++)for(int i=0;i<=uSteps;i++){
      float a=tau*(i/(float)uSteps-.5f);
      a-=.566f*sinf(a);
      tile(i,j)=sample(a,j/(float)vSteps,id);
    }
  }
  const Relief& operator()(float u,float v)const{
    return tile(int(u*(tile.w-1)+.5f),int(v*(tile.h-1)+.5f));
  }
};
}
