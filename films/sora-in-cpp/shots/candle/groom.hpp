#pragma once
#include "lighting.hpp"
#include "fibre_stack.hpp"
// The lens is a high focal length camera. The meshes are tessellated at
// native feature size. Curved fibres carry depth all the way to their tips.
enum SurfaceTag : unsigned char {
 SetWall, Wax, Pelt, Forearm, BackArm, Palm, Brush, Skull, Crown, Horn, Globe, Muzzle, Auricle
};
struct Sample {
 V c;
 float z=-50000.f;
 SurfaceTag tag=SetWall;
};
struct Coat {
 V c;                // diffuse flux in display units
 V d{};              // desired comb, in world coordinates
 float length=0;     // guard hairs extend up to 1.7 times this length
 float spread=.25f;  // cross-fibre disorder
 float breadth=.31f;
 float lift=.43f;
 float fuzz=.12f;
 float depth=1;
};
struct Knot{
 V p,n;
 V c;
 V d;
 V shade,steer;
 float length,spread,breadth,fuzz;
};
struct Plate {
 int w,h;
 float r;
 vector<Sample> film;
 FibreTiles layers;
 bool translucent=false;
 SurfaceTag current=SetWall;
 Pose pose,before,after;
 Lights lights;
 bool shadowOnly=false;
 bool clean=false;
 int q=2;
 uint64_t hairs=0;
 Plate(int W,int H,float frame,int quality):w(W),h(H),r(W/960.f),film((size_t)W*H),pose(frame),before(frame-1.33f),after(frame+1.33f),q(quality){}
 void open(){
  translucent=q>=2;
  if(translucent)layers.allocate(w,h);
 }
 void close(){
  if(!translucent)return;
  layers.resolve(w,h,[&](const FibreStack& h,int k){
   auto &f=film[k];
   if(h.a.z<=f.z)return;
   auto over=[&](const FibreLayer& l){
    if(l.z<=f.z)return;
    float alpha=l.alpha();
    f.c=mix(f.c,l.rgb(),alpha);
    if(alpha>.25f){f.tag=SurfaceTag(l.tag());f.z=l.z;}
   };
   over(h.c);over(h.b);over(h.a);
  });
  translucent=false;
 }
 V project(V a)const{return {a.x*r-.5f,a.y*r-.5f,a.z};}
 void facet(V p,V a,V b,V c,V d,V e){
  // p,a,b are projected vertices. c,d,e are the per-vertex linear radiances.
  int ix=max(0,int(ceilf(min({p.x,a.x,b.x})))),xx=min(w-1,int(floorf(max({p.x,a.x,b.x}))));
  int iy=max(0,int(ceilf(min({p.y,a.y,b.y})))),yy=min(h-1,int(floorf(max({p.y,a.y,b.y}))));
  if(ix>xx||iy>yy)return;
  V u=a-p,v=b-p;
  float det=u.x*v.y-u.y*v.x;
  if(abs(det)<1.e-8f)return;
  float m=v.y/det,n=-v.x/det,o=-u.y/det,k=u.x/det;
  for(int j=iy;j<=yy;++j){
   float l=(ix-p.x)*m+(j-p.y)*n, t=(ix-p.x)*o+(j-p.y)*k;
   Sample* row=film.data()+j*w+ix;
   for(int i=ix;i<=xx;++i,++row,l+=m,t+=o){
    if(l>=-1.e-4f&&t>=-1.e-4f&&l+t<1.0001f){
     float z=p.z+u.z*l+v.z*t;
     if(row->z<z){row->z=z;row->tag=current;row->c=c+(d-c)*l+(e-c)*t;}
    }
   }
  }
 }
 // A line splat integrates the cross-section of one tapering strand over a
 // sample footprint. Every segment is z-tested against the previous fibres.
 template<bool swap> void strip(V p,V a,V c,V d,float width,float width2){
  if(swap){std::swap(p.x,p.y);std::swap(a.x,a.y);}
  if(p.x>a.x){std::swap(a,p);std::swap(c,d);std::swap(width,width2);}
  float dx=a.x-p.x;
  if(dx<.0001f)return;
  float inv=1.f/dx;
  float slope=(a.y-p.y)*inv;
  float widen=sqrtf(1+slope*slope);
  int xlim=swap?h:w,ylim=swap?w:h;
  int i0=max(0,int(ceilf(p.x))),i1=min(xlim-1,int(ceilf(a.x))-1);
  if(i0>i1)return;
  for(int i=i0;i<=i1;++i){
   float f=(i-p.x)*inv,y=mix(p.y,a.y,f),z=mix(p.z,a.z,f),b=mix(width,width2,f)*widen;
   int l=max(0,int(ceilf(y-b-.5f))),u=min(ylim-1,int(y+b+.5f));
   V color=mix(c,d,f);
   for(int j=l;j<=u;++j){
    Sample& tap=film[swap?i*w+j:j*w+i];
    if(z<tap.z)continue;
    if((!swap?j:i)>r*(469.22f+.095f*z))continue;
    float coverage=min({1.f,2*b,b+.5f-abs(j-y)});
    if(translucent){
      layers(swap?j:i,swap?i:j).insert(z,coverage,color,current);
    }else{
      tap.c=mix(tap.c,color,coverage);
      if(coverage>.17f){tap.z=z;tap.tag=current;}
    }
   }
  }
 }
 void line(V p,V a,V c,V d,float from,float to){
  if(abs(a.y-p.y)>abs(a.x-p.x))strip<true>(p,a,c,d,from,to);
  else strip<false>(p,a,c,d,from,to);
 }
 // Tuft guides are pinned to parameter space. Each root belongs to a
 // jittered group whose guard hairs bunch together and open at the tips.
 // Guide colour, cut length, crimp and wind response vary independently.
 // Trace the local grooming direction on the curved support. This uses
 // the actual UV Jacobian, including the squeeze around the closing lids.
 // Locks drift around the ridge above the lip instead of leaving it on a
 // straight tangent. Neighbouring roots relax into a common guide.
 void trace(vector<Knot>& grid,int pitch,int rows){
  for(int j=1;j<rows;++j)for(int i=1;i<pitch-1;++i){
   Knot& a=grid[j*pitch+i];
   if(a.length<1.5f)continue;
   V dx=((&a)[1].p-(&a)[-1].p)*.5f;
   V dy=((&a)[pitch].p-(&a)[-pitch].p)*.5f;
   float xx=dot(dx,dx),yy=dot(dy,dy),xy=dot(dx,dy);
   float det=xx*yy-xy*xy;
   if(det<1.e-6f)continue;
   float x=dot(dx,a.d),y=dot(dy,a.d);
   float k=.57f*a.length/det;
   float u=i+k*(x*yy-y*xy),v=j+k*(y*xx-x*xy);
   int xi=int(u),yi=int(v);
   if(xi<0||xi>=pitch-1||yi<0||yi>=rows)continue;
   Knot* b=grid.data()+yi*pitch+xi;
   V next=mix(mix(b->d,b[1].d,u-xi),mix(b[pitch].d,b[pitch+1].d,u-xi),v-yi);
   float agreement=s(.14f,.87f,dot(a.d,next));
   V diff=onPlane(next-a.d,a.d);
   a.steer=diff*agreement;
  }
 }
 void fibre(V p,V n,V dir,V steer,V color,V shade,const Knot& guide,uint32_t tuft,
            float l,float spread,float radius,float fuzz,uint32_t seed){
  float t=rnd(seed+9),v=rnd(seed+75),m=rnd(seed+27);
  float guard=s(.949f,1.f,uni(seed+23));
  float under=s(-.07f,-.88f,t);
  bool face=current==Skull;
  bool body=current==Pelt;
  bool ears=current==Horn||current==Auricle;
  bool arm=current==Forearm;
  float silky=face?.58f:(ears?.72f:.85f);
  float beam=body?1.81f:ears?1.42f:face?.89f:1.f;
  l*=.98f+.145f*t+.27f*guard-.21f*under;
  V side=norm(cross(n,dir));
  float follow=(face?.239f:.43f)+.144f*rnd(tuft+676)+.092f*t;
  V cluster=onPlane((guide.p-p)+(guide.d-dir)*(.52f*l),n);
  float r2=len2(cluster);
  cluster*=min(follow*(1-.65f*guard),.21f*l/sqrtf(.0001f+r2));
  float flutter=.049f*rnd(tuft+3)+.035f*rnd(tuft+4);
  float tension=1.f-.26f*guard;
  V tangent=norm(dir+side*(v*spread*.48f)+n*((m*.058f+flutter)*silky+.139f*guard));
  V whip=side*((.086f*rnd(tuft+55)+.058f*rnd(tuft+56))*silky);
  V curl=side*(fuzz*(.25f*rnd(seed+112)+.62f*rnd(tuft+108)));
  V arch=n*(.182f+.048f*m+.028f*t);
  V crimp=(side*(.035f*rnd(tuft+412)+.019f*rnd(seed+180))+n*(.015f*rnd(seed+71)))*l;
  V crimp2=(side*(.051f*rnd(tuft+99)))*l;
  V end=p+(tangent+steer*(.72f*tension)+whip)*l+cluster;
  V bow=(arch-steer*(.66f*tension)+curl-whip)*l;
  auto along=[&](float u){
    float t=u*(1-u);
    V form=crimp*(t*(2.2f-13.4f*t))+crimp2*(t*(1-2*u));
    return project(mix(p,end,u)+bow*t+curl*(l*t*(u-.5f)*4.28f)+form);
  };
  // Multiple scattering in the roots and two skewed, tangent-dependent
  // specular lobes along the cuticle. The window and the candle separate
  // on guard hairs as the animal turns its face.
  V T=norm(end-p);
  V H=norm(lights.sun+Z),J=norm(lights.window+Z),K=norm(norm(pose.flame-p)+Z);
  auto lobe=[&](V h,float tilt){
   float c=sat(1.f-sq(dot(T,h)+tilt));float a=sq(sq(sq(c)));return a*sq(a);
  };
  float sun=lobe(H,-.12f),window=lobe(J,.09f),fire=lobe(K,-.13f);
  // Dark guard hairs separate pale tufts. The density of the
  // undercoat varies over the hide, particularly near the feet.
  float texture=.317f*beam;
  float tufts=body?.297f:ears?.26f:face?.169f:.217f;
  float pigment=.879f-.051f*(beam-1.f)+texture*rnd(seed+11)+tufts*rnd(tuft+29);
  pigment=max(.171f,pigment);
  pigment*=1-(body?.34f:.243f)*under+.29f*guard;
  float relief=s(.34f,.87f,uni(tuft+724))*s(.57f,.96f,uni(seed+267));
  pigment+=.207f*relief*beam;
  float shift=.71f*m+.9f*rnd(tuft+17);
  V hue=V(1,.997f,.99f)+V(.047f,-.029f,-.053f)*shift;
  V diffuse=power(color*hue*pigment);
  float sunlit=shade.x*(.24f+.76f*sun);
  float soot=shade.y*window;
  V specular=V(72,54,33)*sunlit+V(19,14,11)*soot+V(28,15,8)*(shade.z*fire);
  specular*=.89f+.32f*relief+.23f*beam*relief;
  V caustic=V(27,17,14)*(shade.x*sun)+V(10,8,7)*soot;
  specular*=.38f+.55f*uni(seed+37)+.48f*guard;
  caustic*=.45f+.38f*uni(seed+74);
  if(current==BackArm){
   // Velvet on the reach scatters primarily through the red cortex.
   float red=s(.09f,.4f,pose.palm)*(1-pose.plant);
   specular=specular*mix(V(1),V(.49f,.23f,.29f),red);
   caustic=caustic*mix(V(1),V(.37f,.21f,.17f),red);
  }
  float scale=radius*r*(.962f+.216f*m-.064f*guard);
  if(face||body||ears)scale*=1.f+.091f*relief;
  if(arm)scale*=.956f;
  float tip=1+(face?.184f:.235f)*rnd(tuft+82);
  V a=project(p),b=project(end);
  if(q<=1){
   V h=along(.46f),j=along(.78f);
   line(a,h,diffuse*.28f,diffuse*.88f+specular*.38f,scale,scale*.9f);
   line(h,j,diffuse*.88f+specular*.38f,diffuse*1.32f+specular,scale*.9f,scale*.65f);
   line(j,b,diffuse*1.32f+specular,(diffuse*1.65f+specular+caustic)*tip,scale*.65f,scale*.05f);
  }else{
   V g=along(.23f),h=along(.47f),j=along(.715f),k=along(.89f);
   V g0=diffuse*.231f,g1=diffuse*.52f+specular*.18f,g2=diffuse*.951f+specular*.39f;
   V g3=diffuse*1.27f+specular*.79f,g4=(diffuse*1.41f+specular+caustic*.44f)*tip;
   V g5=(diffuse*(1.4f+.25f*guard)+specular*.74f+caustic)*tip;
   // A curved fibre picks up the strip light first on the underside of
   // its crown and again closer to its tip, where the cuticle turns away.
   float tint=.093f*rnd(seed+38)+.071f*rnd(tuft+621);
   g1*=.995f+.7f*tint;g2*=1.f-.76f*tint;g3*=.98f+.9f*tint;g4*=.98f-.87f*tint;
   line(a,g,g0,g1,scale,scale*.99f);
   line(g,h,g1,g2,scale*.99f,scale*.94f);
   line(h,j,g2,g3,scale*.94f,scale*.793f);
   line(j,k,g3,g4,scale*.793f,scale*.52f);
   line(k,b,g4,g5,scale*.52f,scale*.017f);
  }
  ++hairs;
 }
 void groom(const Knot& a,const Knot& b,const Knot& c,const Knot& d,const Knot* grid,
            int pitch,int rows,int i,int j,int count,uint32_t prim){
  if(a.n.z<-.42f&&b.n.z<-.42f&&c.n.z<-.42f&&d.n.z<-.42f)return;
  if(max({a.length,b.length,c.length,d.length})<.12f)return;
  if(a.p.x<-48||a.p.y<-48||a.p.x>1008||a.p.y>592)return;
  if(q==0)count=max(1,count/5);else if(q==1)count=max(1,count/2);
  uint32_t seed=hashU(prim+(j*pitch+i)*37231u);
  int size=prim==582643u?5:4;
  int cx=i/size,cy=j/size;
  float best=1.e6f;
  uint32_t tuft=0;
  const Knot* master=&a;
  for(int l=cy-1;l<=cy+1;++l)for(int k=cx-1;k<=cx+1;++k){
   uint32_t handle=hashU(prim+l*84851u+k*657929u);
   float uu=size*(k+.14f+.72f*uni(handle));
   float vv=size*(l+.14f+.72f*uni(handle+97));
   float d2=sq(uu-i-.5f)+sq(vv-j-.5f);
   if(d2<best){
    best=d2;tuft=handle;
    master=grid+pitch*std::clamp(int(vv+.5f),0,rows)+std::clamp(int(uu+.5f),0,pitch-1);
   }
  }
  for(int j=0;j<count;++j){
   uint32_t id=seed+j*8593u;
   float u=uni(id),v=uni(id+1),wa=(1.f-u)*(1.f-v),wb=u*(1.f-v),wc=(1.f-u)*v,wd=u*v;
   #define BLEND(prop) (a.prop*wa + b.prop*wb + c.prop*wc + d.prop*wd)
   float l=BLEND(length);
   if(l<.12f)continue;
   V n=norm(BLEND(n)),p=BLEND(p),dir=BLEND(d);
   float width=BLEND(breadth)*(q==0?1.75f:q==1?1.2f:1.f);
   fibre(p,n,dir,BLEND(steer),BLEND(c),BLEND(shade),*master,tuft,l,BLEND(spread),width,BLEND(fuzz),id);
   #undef BLEND
  }
 }
 V follow(V position,uint32_t prim)const{
  V previous=position,current=position,next=position;
  if(prim==582643u||prim==6482u||prim==3347u){
    V rest=pose.skull.local(position);
    previous=before.skull*rest;next=after.skull*rest;
  }else if(prim==718||prim==9194){
    previous=before.fore;next=after.fore;current=pose.fore;
  }else if(prim==132||prim==5148){
    previous=before.hand;next=after.hand;current=pose.hand;
  }else if(prim==585){
    previous=before.tail;next=after.tail;current=pose.tail;
  }
  V wind=(previous-next)*.032f+(current*2-previous-next)*.144f;
  return wind;
 }
 // Evaluate a differential surface and attached strand field, then close it
 // with two consistent triangles per grid cell. Normals come from the current
 // pose, so all contact shadows and sheen follow the animation.
 template<class Surface,class Shader>
 void mesh(int cols,int rows,Surface surface,Shader shade,int rootDensity=0,uint32_t seed=617,bool invert=false){
  if(shadowOnly){
   cols=max(9,(cols+1)/2);
   rows=max(6,(rows+1)/2);
  }
  int pitch=cols+1;
  vector<Knot> grid((rows+1)*pitch);
  float is=1.f/cols,it=1.f/rows;
  for(int j=0;j<=rows;++j)for(int i=0;i<=cols;++i)
   grid[j*pitch+i].p=surface(i*is,j*it);
  if(shadowOnly){
   lights.cast(grid,pitch,rows);
   if(!rootDensity||q<2||clean)return;
  }
  for(int j=0;j<=rows;++j)for(int i=0;i<=cols;++i){
   Knot& a=grid[j*pitch+i];
   V dx=(&a)[i<cols].p-(&a)[-(i>0)].p,dy=(&a)[j<rows?pitch:0].p-(&a)[j>0?-pitch:0].p;
   V n=norm(cross(dx,dy));
   if(invert)n=-n;
   a.n=n;
   Coat f=shade(a.p,n,i*is,j*it);
   a.c=f.c;
   if(f.length>0){
    V dir=norm(onPlane(f.d,n)+f.d*(.22f+.15f*abs(dot(f.d,n))));
    a.d=norm(dir+n*f.lift);a.length=f.length;
    V drag=follow(a.p,seed);
    a.d+=onPlane(drag,n)*min(.087f,.18f/(.01f+len(drag)));
    a.spread=f.spread;a.breadth=f.breadth;a.fuzz=f.fuzz;
    if(shadowOnly){
     float area=.25f*len(cross(dx,dy));
     lights.wool.add(a.p,n,a.d,a.length,area,f.breadth);
    }
   }else a.length=0;
  }
  if(shadowOnly)return;
  if(rootDensity&&!clean){
   trace(grid,pitch,rows);
   if(q<2)lights.cast(grid,pitch,rows,true);
   for(Knot& a:grid)if(a.length>0){
     V mid=a.p+a.d*(a.length*.61f)+a.n*.52f;
     float direct=1.f,other=1.f;
     if(q>=2){
      direct=lights.wool.transmittance(mid,lights.sun);
      other=lights.wool.transmittance(mid,lights.window);
     }else{
      direct=lights.key.canopy(mid);
      other=lights.fill.canopy(mid);
     }
     float rim=s(-.09f,.6f,dot(a.n,lights.sun));
     float front=s(-.16f,.74f,dot(a.n,lights.window));
     V flame=pose.emission(-.17f)-mid;
     float scatter=pose.intensity*(19000.f/(18500.f+len2(flame)))*lights.wool.transmittance(mid,norm(flame))*lights.fire.light(mid);
     a.shade=V(direct*rim,other*front,scatter);
     a.c*=.746f+.237f*mix(direct,other,front);
     a.c+=V(38,16,9)*scatter;
   }
  }
  vector<V> colors(grid.size());
  for(size_t i=0;i<colors.size();++i){
   auto& a=grid[i];
   float scale=rootDensity&&!clean?mix(1.f,.61f,s(.1f,1.7f,a.length)):1.f;
   colors[i]=power(a.c*scale);
  }
  for(int j=0;j<rows;++j)for(int i=0;i<cols;++i){
   int off=j*pitch+i;
   V a=project(grid[off].p),b=project(grid[off+1].p),c=project(grid[off+pitch].p),d=project(grid[off+pitch+1].p);
   V *col=colors.data()+off;
   facet(a,b,c,col[0],col[1],col[pitch]);
   facet(c,b,d,col[pitch],col[1],col[pitch+1]);
  }
  if(rootDensity&&!clean){
   for(int j=0;j<rows;++j)for(int i=0;i<cols;++i){
    int off=j*pitch+i;auto*a=grid.data()+off;
    groom(a[0],a[1],a[pitch],a[pitch+1],grid.data(),pitch,rows,i,j,rootDensity,seed);
   }
  }
 }
 template<class Shader> void ball(V center,V size,Axes basis,Shader shade,int n=48,int roots=0,uint32_t seed=314){
  mesh(2*n,n,[&](float u,float v){
   float a=(u-.5f)*tau,b=(v-.5f)*(pi-.0003f);
   return center+basis*(V(sinf(a)*cosf(b),sinf(b),cosf(a)*cosf(b))*size);
  },shade,roots,seed);
 }
 template<class Path,class Shape,class Shader>
 void sweep(Path path,V right,Shape shape,Shader shade,int rows,int cols,int roots=0,uint32_t seed=417){
  // Construct a smoothly transported basis on the centerline of the sweep.
  vector<Axes> frame(rows+1);vector<V> points(rows+1);
  for(int i=0;i<=rows;++i){
   float t=float(i)/rows;
   V axis=norm(path(min(t+.001f,1.f))-path(max(0.f,t-.001f)));
   V sideways=norm(onPlane(right,axis)),front=norm(cross(sideways,axis));
   frame[i]={sideways,axis,front};points[i]=path(t);
   right=sideways;
  }
  mesh(cols,rows,[&](float u,float v){
   int j=int(v*rows+.5f);float a=(u-.5f)*tau;
   V radius=shape(a,v);
   return points[j]+frame[j]*V(sinf(a)*radius.x,radius.y,cosf(a)*radius.z);
  },shade,roots,seed);
 }
};
