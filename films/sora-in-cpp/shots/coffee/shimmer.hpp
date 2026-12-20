#pragma once
// A dynamic acceleration structure over the actual ship geometry. Used
// exclusively for rays reflected by the moving coffee surface. A ray can
// pass between stays or find a bright edge of the shaded hull below them.
struct MirrorHull {
 struct Bounds {
  V lo=V(1e6f),hi=V(-1e6f);
  void enclose(V p){
   lo={min(lo.x,p.x),min(lo.y,p.y),min(lo.z,p.z)};
   hi={max(hi.x,p.x),max(hi.y,p.y),max(hi.z,p.z)};
  }
  V center()const{return (lo+hi)*.5f;}
  V span()const{return hi-lo;}
  float test(V p,V inv,float distance)const{
   V u=(lo-p)*inv,v=(hi-p)*inv;
   float near=max(min(u.x,v.x),max(min(u.y,v.y),min(u.z,v.z)));
   float far=min(max(u.x,v.x),min(max(u.y,v.y),max(u.z,v.z)));
   return max(.11f,near)<=min(distance,far)?near:1e5f;
  }
 };
 struct Split {Bounds box;int l=0,r=0,i=0,count=0;};
 struct Prim {V centroid;int id;};
 struct Hit {int id=-1;float t=214,u=0,v=0;};
 const HullMesh& mesh;
 vector<Prim> prim;
 vector<Split> tree;
 explicit MirrorHull(const HullMesh& mesh):mesh(mesh) {
  prim.reserve(mesh.count()/2);
  for(int i=0;i<int(mesh.count());i++){
   auto f=mesh.face(i);
   // Filaments below a fraction of the footprint are integrated by
   // the broad, rough lobe. Preserve spars, boards, sails and hardware.
   V a=f.a.p,b=f.b.p,c=f.c.p;
   V n=cross(b-a,c-a);
   if(f.mat.type==cord||f.mat.type==rope||dot(n,n)<.72f)continue;
   prim.push_back({(a+b+c)*(1.f/3),i});
  }
  tree.reserve(prim.size()/2+10);
  build(0,int(prim.size()));
 }
 int build(int begin,int end) {
  int id=int(tree.size());
  tree.emplace_back();
  Bounds box,centroids;
  for(int j=begin;j<end;j++){
   const auto& p=prim[j]; const auto f=mesh.face(p.id);
   centroids.enclose(p.centroid);
   box.enclose(f.a.p);box.enclose(f.b.p);box.enclose(f.c.p);
  }
  tree[id].box=box;tree[id].i=begin;
  if(end-begin<=8){tree[id].count=end-begin;return id;}
  V span=centroids.span(),mid=centroids.center();
  int axis=span.x>max(span.y,span.z)?0:span.y>span.z?1:2;
  auto component=[&](V a){return axis==0?a.x:axis==1?a.y:a.z;};
  float split=component(mid);
  auto it=std::partition(prim.begin()+begin,prim.begin()+end,[&](const Prim& p){return component(p.centroid)<split;});
  int cut=int(it-prim.begin());
  if(cut<=begin+1||cut>=end-1)cut=(begin+end)/2;
  int left=build(begin,cut),right=build(cut,end);
  tree[id].l=left;tree[id].r=right;
  return id;
 }
 Hit trace(V p,V r)const {
  Hit hit;
  auto reciprocal=[](float x){return 1.f/(fabs(x)<1e-7f?.0000001f:x);};
  V inv(reciprocal(r.x),reciprocal(r.y),reciprocal(r.z));
  int stack[96],n=1;stack[0]=0;
  while(n>0){
   const auto& node=tree[stack[--n]];
   if(node.box.test(p,inv,hit.t)>hit.t)continue;
   if(node.count==0){
    if(n>92||node.l==0)continue;
    float a=tree[node.l].box.test(p,inv,hit.t);
    float b=tree[node.r].box.test(p,inv,hit.t);
    if(a<b){
     if(b<hit.t)stack[n++]=node.r;
     if(a<hit.t)stack[n++]=node.l;
    }else{
     if(a<hit.t)stack[n++]=node.l;
     if(b<hit.t)stack[n++]=node.r;
    }
    continue;
   }
   for(int k=node.i;k<node.i+node.count;k++){
    int index=prim[k].id;const auto f=mesh.face(index);
    V a=f.a.p,b=f.b.p-a,c=f.c.p-a;
    V h=cross(r,c);
    float det=dot(b,h);
    if(fabs(det)<1.e-8f)continue;
    float inverse=1/det;
    V s=p-a;float u=dot(s,h)*inverse;
    if(u<0||u>1)continue;
    V q=cross(s,b);float v=dot(r,q)*inverse;
    if(v<0||u+v>1)continue;
    float t=dot(c,q)*inverse;
    if(t>.14f&&t<hit.t)hit={index,t,u,v};
   }
  }
  return hit;
 }
 V pigment(const Hit& hit,V p,V ray,const Pose& ship,const Shadow& light)const{
  const auto face=mesh.face(hit.id);
  auto& a=face.a;auto& b=face.b;auto& c=face.c;
  V n=unit(a.n+(b.n-a.n)*hit.u+(c.n-a.n)*hit.v);
  float u=a.u+(b.u-a.u)*hit.u+(c.u-a.u)*hit.v;
  float v=a.v+(b.v-a.v)*hit.u+(c.v-a.v)*hit.v;
  V spot=p+ray*hit.t;
  float vis=1-.69f*light.maps[0].cover(spot,n).direct;
  V pigment=paint(n,u,v,face.mat,vis,ship.t,ship.silver);
  float fog=step(44,190,hit.t);
  return mix(pigment,V(17,12,11),.16f+.48f*fog);
 }
};
