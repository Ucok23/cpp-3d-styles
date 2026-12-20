#pragma once
// Every tile records its farthest guaranteed opaque depth. Since the strand
// rasterizer linearly interpolates depth, a swept ribbon entirely behind
// those depths cannot affect the sensor. Its extinction and ground shadow
// are still evaluated. Rebuild after finishing each hide and before drawing
// its wool. The margin allows the strand width to expand along a diagonal.
struct Occlusion {
 static constexpr int pitch=8;
 const Stage& stage;
 Grid farthest;
 Occlusion(const Stage& s):stage(s),
   farthest((s.animal.w+pitch-1)/pitch,(s.animal.h+pitch-1)/pitch){
   for(int y=0;y<s.animal.h;y++){
     const Pixel* p=&s.animal(0,y);
     float *q=&farthest(0,y/pitch);
     for(int x=0;x<s.animal.w;x+=pitch){
       float d=q[x/pitch];
       int end=min(x+pitch,s.animal.w);
       for(int k=x;k<end;k++)d=max(d,p[k].alpha>=.999f?p[k].z:1.e5f);
       q[x/pitch]=d;
     }
   }
 }
 bool seen(const Beast::Strand& r)const{
   float minZ=1.e4f,ax=1.e5f,ay=1.e5f,bx=-1.e5f,by=-1.e5f;
   for(V p:r.xyz){
     V q=stage.project(p);
     ax=min(ax,q.x);ay=min(ay,q.y);
     bx=max(bx,q.x);by=max(by,q.y);
     minZ=min(minZ,q.z);
   }
   float margin=1.14f+.721f*r.width*stage.aa*focal/minZ;
   if(bx+margin<0||by+margin<0||ax-margin>=stage.animal.w||ay-margin>=stage.animal.h)return false;
   int i0=max(0,int(ax-margin)/pitch),i1=min(farthest.w-1,int(bx+margin)/pitch);
   int j0=max(0,int(ay-margin)/pitch),j1=min(farthest.h-1,int(by+margin)/pitch);
   for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
     if(farthest(i,j)+.0012f>=minZ)return true;
   }
   return false;
 }
};
