#pragma once
#include "atelier.h"
namespace tissue {
// Radius here is a sample neighbourhood on a physical parametric surface.
// The dual scale normals keep pores on the interface, above the softer dermis.
struct Surface {
 Grid& patch; int i,j;
 V get(int x,int y)const{
  return patch.at(std::clamp(i+x,0,patch.nx),std::clamp(j+y,0,patch.ny)).p;
 }
 V normal(int radius)const{
  auto a=get(radius,0)-get(-radius,0);
  auto b=get(0,radius)-get(0,-radius);
  auto n=unit(cross(a,b));
  return n.z<0?-n:n;
 }
 float visibility(V n,int steps=5)const {
  // A cosine-weighted horizon integral on the tangent disk.
  static constexpr int axes[][2]={{1,0},{1,1},{0,1},{-1,1},{-1,0},{-1,-1},{0,-1},{1,-1}};
  V at=get(0,0);
  float obscuration=0;
  for(auto& d:axes){
   float h=0;
   for(int s=1;s<=steps;s++){
    int r=1<<s;
    V a=get(d[0]*r,d[1]*r)-at;
    float q=dot(a,a);
    float k=(dot(a,n)-.18f)/sqrtf(.04f+q);
    h=max(h,k/(1+.00054f*q));
   }
   obscuration+=h*h;
  }
  return 1-.125f*obscuration;
 }
};
template<class F>void shade(Grid&g,F shader){
 for(int y=0;y<=g.ny;y++) for(int x=0;x<=g.nx;x++)
  shader(g.at(x,y),Surface{g,x,y});
}
}
