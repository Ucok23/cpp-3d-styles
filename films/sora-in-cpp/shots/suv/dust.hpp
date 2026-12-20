#pragma once
#include "draught.hpp"
// A moving, three-dimensional extinction volume enclosing both wheels.
// Each parcel deposits its conserved mass into a compact ellipsoidal
// kernel. Integrate the directional and camera paths separately.
struct Plume {
    static constexpr int W=184,H=80,D=170;
    static constexpr float cell=.043f;
    static constexpr V lo{-3.54f,-.108f,-6.24f};
    struct Volume { V scatter;float rho=0;float direct=0; };
    vector<Volume> voxels;
    vector<float> optical;
    const Shot& sh;
    V eye;
    static int index(int x,int y,int z){return (z*H+y)*W+x;}
    int z0=D,z1=0;
    // Intersect the rays of a small sensor tile with the occupied
    // depth planes. The bounds conservatively surround every non-zero
    // sample and its neighbours, including outside the projected wheel.
    static constexpr int tile=8,band=8;
    struct Range {int a=D,b=0;};
    int tilesX=0,tilesY=0;
    vector<Range> support;
    void visible(){
        Camera const& cam=sh.cam;
        tilesX=(cam.w+tile-1)/tile;
        tilesY=(cam.h+tile-1)/tile;
        support.assign(tilesX*tilesY,Range{});
        V a=cam.from(sh.track.at(lo)),u=cam.local(sh.track.x)*cell;
        V v=cam.local(sh.track.y)*cell,w=cam.local(sh.track.z)*cell;
        for(int z=z0;z<=z1;z++){
            V row=a+w*float(z);
            int x0=int(minX[z]),x1=int(maxX[z]);
            int y0=int(minY[z]),y1=int(maxY[z]);
            for(int j=y0;j<=y1;j+=band){
                int left=W,right=-1;
                int high=min(y1,j+band-1);
                for(int y=j;y<=high;y++){
                    auto values=&voxels[index(0,y,z)];
                    int l=x0,r=x1;
                    while(l<=r&&l<left&&values[l].rho<.00020f)l++;
                    if(l>r)continue;
                    left=min(l,left);
                    while(r>l&&r>right&&values[r].rho<.00020f)r--;
                    right=max(r,right);
                }
                if(left>right)continue;
                int xlo=tilesX-1,xhi=0,ylo=tilesY-1,yhi=0;
                bool behind=false;
                for(int y:{j-2,high+2}){
                    V base=row+v*float(y);
                    for(int x:{left-2,right+2}){
                        V eye=base+u*float(x);
                        if(eye.z<.03f){behind=true;continue;}
                        V p=cam.projectCam(eye);
                        xlo=min(xlo,int((p.x-1.f)/tile));
                        xhi=max(xhi,int((p.x+1.f)/tile));
                        ylo=min(ylo,int((p.y-1.f)/tile));
                        yhi=max(yhi,int((p.y+1.f)/tile));
                    }
                }
                if(behind){xlo=0;ylo=0;xhi=tilesX-1;yhi=tilesY-1;}
                xlo=max(0,xlo);xhi=min(tilesX-1,xhi);
                ylo=max(0,ylo);yhi=min(tilesY-1,yhi);
                for(int y=ylo;y<=yhi;y++)for(int x=xlo;x<=xhi;x++){
                    Range& span=support[y*tilesX+x];
                    span.a=min(span.a,z);
                    span.b=max(span.b,z);
                }
            }
        }
    }
    float minX[D],maxX[D],minY[D],maxY[D];
    static V center(int x,int y,int z){return lo+V(float(x),float(y),float(z))*cell;}
    static V voxel(V q){return (q-lo)/cell;}
    Plume(Shot const& shot,Truck const& car):voxels(W*H*D),optical(W*H*D),sh(shot),eye(shot.track.from(shot.cam.origin)){
        for(int z=0;z<D;z++){
            minX[z]=W;maxX[z]=-1;minY[z]=H;maxY[z]=-1;
        }
        WheelWake wake(sh);
        vector<float> mass(W*H*D);
        wake.advect([&](V point,V radius,float amount){
            if(amount<=1.e-8f)return;
            V q=voxel(point),r=radius/cell;
            int x0=max(1,int(ceilf(q.x-r.x))),x1=min(W-2,int(q.x+r.x));
            int y0=max(1,int(ceilf(q.y-r.y))),y1=min(H-2,int(q.y+r.y));
            int a0=max(1,int(ceilf(q.z-r.z))),a1=min(D-2,int(q.z+r.z));
            if(x0>x1||y0>y1||a0>a1)return;
            float factor=2.154f*amount/(radius.x*radius.y*radius.z);
            V inv(1/r.x,1/r.y,1/r.z);
            for(int k=a0;k<=a1;k++){
                float e=1-sq((k-q.z)*inv.z);
                minX[k]=min(minX[k],float(x0));maxX[k]=max(maxX[k],float(x1));
                minY[k]=min(minY[k],float(y0));maxY[k]=max(maxY[k],float(y1));
                for(int j=y0;j<=y1;j++){
                    float d=e-sq((j-q.y)*inv.y);
                    if(d<=0)continue;
                    float radius=sqrtf(d)*r.x;
                    int l=max(x0,int(q.x-radius)),u=min(x1,int(q.x+radius));
                    float* row=mass.data()+index(0,j,k);
                    for(int i=l;i<=u;++i){
                        float value=max(0.f,d-sq((i-q.x)*inv.x));
                        row[i]+=sq(sq(value))*factor;
                    }
                }
            }
        });
        auto fetch=[&](V q){
            q.x=clamp(q.x,0.f,W-1.1f);q.y=clamp(q.y,0.f,H-1.1f);q.z=clamp(q.z,0.f,D-1.1f);
            int x=int(q.x),y=int(q.y),z=int(q.z);
            auto tap=[&](int k){
                auto p=&mass[index(x,y,k)];
                return mix(mix(p[0],p[1],q.x-x),mix(p[W],p[W+1],q.x-x),q.y-y);
            };
            return mix(tap(z),tap(z+1),q.z-z);
        };
        // Sub-voxel turbulence is advected in the local air stream, so the
        // texture follows the parcels instead of sliding along the image.
        for(int z=0;z<D;z++){
            float depth=center(0,0,z).z;
            Recirculation flow(sh,depth);
            if(flow.flux>.0001f){
                minX[z]=min(minX[z],(flow.limitX0-lo.x)/cell);
                maxX[z]=max(maxX[z],(flow.limitX1-lo.x)/cell);
                minY[z]=0;
                maxY[z]=max(maxY[z],(flow.limitY-lo.y)/cell);
            }
            if(maxX[z]<minX[z])continue;
            minX[z]=max(0.f,floorf(minX[z]-4));maxX[z]=min(W-1.f,ceilf(maxX[z]+4));
            minY[z]=max(0.f,floorf(minY[z]-3));maxY[z]=min(H-1.f,ceilf(maxY[z]+3));
            z0=min(z,z0);z1=max(z,z1);
            for(int y=int(minY[z]);y<=maxY[z];y++){
                for(int x=int(minX[z]);x<=maxX[z];x++){
                    int id=index(x,y,z);
                    V p=center(x,y,z);
                    if(p.y<-.03f)continue;
                    float near=mass[id]+(y+1<H?mass[id+W]:0)+(y>0?mass[id-W]:0)+(x+1<W?mass[id+1]:0)+(x>0?mass[id-1]:0);
                    if(near<.00012f&&(flow.flux<.0001f||p.x<flow.limitX0||p.x>flow.limitX1||p.y>flow.limitY))continue;
                    // Convect the sub-voxel field rapidly past the wheel, then
                    // transfer energy from the far wake into the taller eddies.
                    float shaft=step(.21f,1.49f,p.y);
                    V u=(p+V(-sh.t*.54f,-sh.t*.83f,sh.t*3.97f))*V(2.74f,2.56f,2.21f);
                    u+=V(.031f,.063f,.098f)*shaft;
                    float n1=noise(u),n2=noise(u+V(21,9,68)),n3=noise(u*2.15f),n4=noise(u*4.29f);
                    float core=flow.density(p,n1,n2,n3+.61f*n4);
                    float density=0;
                    if(near>=.00012f){
                        float scale=.69f+.72f*step(.16f,1.75f,-p.z);
                        V disturb=V(n2+n3*.53f,n1-n3*.45f,.76f*n2+.33f*n4)*(4.74f*scale);
                        float turbulence=max(.016f,1.f+(n1+.57f*n2+.59f*n3+.44f*n4)*2.37f);
                        density=fetch(V(float(x),float(y),float(z))+disturb)*turbulence;
                    }
                    float fine=flow.jet.density(p,n1,n2,n3);
                    float extinction=core+density*flow.escape(p.x,p.y,p.z,n2);
                    voxels[id].rho=(extinction+fine)*step(-.04f,.072f,p.y);
                    voxels[id].direct=fine/(.049f+extinction+fine);
                }
            }
        }
        light(car);
        visible();
    }
    float sunRay(float x,float y,float z)const{
        int i=int(x),j=int(y),k=int(z);
        if(x<0||y<0||z<0||i>=W-1||j>=H||k>=D-1)return 0;
        auto p=&optical[index(i,j,k)];
        return mix(mix(p[0],p[1],x-i),mix(p[W*H],p[W*H+1],x-i),z-k);
    }
    void light(Truck const& car){
        float dx=sh.sun.x/sh.sun.y,dz=sh.sun.z/sh.sun.y;
        float stepLength=cell/sh.sun.y;
        float cold=window(8.65f,9.04f,11.24f,11.48f,sh.t);
        float shadeLate=window(16.82f,17.96f,19.59f,20.48f,sh.t);
        float warm=step(6.9f,15.f,sh.t);
        V powder=mix(V(219,203,182),V(237,210,182),warm);
        float cut=window(14.96f,15.091f,15.26f,15.38f,sh.t);
        float sunlit=window(15.27f,15.68f,16.09f,16.62f,sh.t);
        V sky=mix(V(94,81,75),V(67,58,54),sat(cold+.91f*cut));
        for(int y=H-1;y>=0;--y){
            for(int z=D-2;z>=0;--z){
                for(int x=W-2;x>=0;--x){
                    int id=index(x,y,z);
                    auto& q=voxels[id];
                    float tau=sunRay(x+dx,y+1,z+dz);
                    optical[id]=tau+stepLength*q.rho;
                    if(q.rho<.0003f)continue;
                    V p=center(x,y,z);
                    float high=step(.08f,1.16f,p.y);
                    float skyLight=.59f+.41f*high;
                    float bodyLight=car.visibility(p,.018f);
                    float gap=clearing(p.x-p.y*dx,sh.s+p.z-p.y*dz,p.y);
                    float transmittance=expf(-.76f*min(10.f,tau+.5f*stepLength*q.rho));
                    float incident=gap*bodyLight;
                    float edge=step(.01f,1.36f,fabsf(p.x));
                    float side=.13f*edge+.29f*high;
                    float lit=incident*(.46f+.54f*transmittance)+(.26f+.43f*high)*(1.f-bodyLight)*(.76f+.24f*gap)*(1-.73f*cold);
                    lit+=step(.09f,.56f,-p.z)*high*(.066f+.084f*warm)*step(.24f,.61f,gap);
                    float ambient=(.74f+.26f*transmittance)*skyLight;
                    float bounce=step(.1f,1.4f,p.y)*step(.37f,1.44f,abs(p.x));
                    if(p.x>0)lit+=.17f*bounce+.12f*shadeLate*step(1.09f,2.1f,p.x);
                    float lee=window(18.39f,18.89f,19.51f,19.93f,sh.t)*step(1.25f,.33f,fabsf(p.x));
                    lit*=1.f-.41f*lee;
                    float cavity=window(9.94f,10.23f,10.59f,10.81f,sh.t);
                    lit+=cavity*step(.19f,.98f,p.y)*.45f;
                    float lightShaft=step(.38f,.96f,-p.x)*step(.16f,.97f,p.y);
                    lit+=.22f*cavity*lightShaft;
                    lit*=1.f-.66f*cut;
                    lit+=sunlit*.12f*step(.23f,.98f,p.y);
                    // Large optical-depth gradients mark the rolled edges of
                    // small eddies. Modulate the broad ambient component by
                    // the solid angle exposed to clear air.
                    float grad=y>0&&y<H-1?voxels[id-W].rho-voxels[id+W].rho:0;
                    float rim=clamp(grad/(1.56f+q.rho),-.85f,.89f);
                    V base=sky*(ambient+.17f*rim);
                    float length=step(.71f,3.64f,-p.z);
                    float ripple=.052f*noise(V(p.x*4.91f,p.y*4.12f,(p.z+sh.t*2.78f)*3.91f));
                    float texture=.98f+ripple-.076f*length;
                    V direct=powder*(.691f+.123f*high+.263f*transmittance+side*.061f)*texture;
                    direct+=V(8,0,-11)*(length*warm);
                    q.scatter=mix(base,direct,sat(lit))*(1.f+.36f*rim);
                    // Fine particles near the shaded rock wall catch cool
                    // sky reflected from the opposite side of the gorge.
                    float crown=step(.91f,1.87f,p.x)*step(15.72f,17.09f,sh.t);
                    float offside=step(.82f,1.42f,p.x)*(1-cold)*step(5.f,7.47f,sh.t);
                    float fog=step(.93f,1.5f,p.y)*window(18.34f,18.74f,19.82f,20.38f,sh.t);
                    V blueHaze=V(173,165,161)*(1.f+.21f*rim+.071f*transmittance);
                    q.scatter=mix(q.scatter,blueHaze,sat(.74f*crown+.39f*offside+.59f*fog+.31f*sunlit*offside));
                    // Premultiply the scattering term by the extinction.
                    if(q.direct>.0001f){
                        float glint=step(.06f,.35f,gap)*(.54f+.46f*bodyLight);
                        float chance=(.91f+.21f*transmittance+.098f*rim);
                        V honey=V(243,222,195)*(.61f+.34f*chance);
                        q.scatter=mix(q.scatter,honey,q.direct*.813f*glint);
                    }
                    float clay=window(11.16f,11.46f,14.68f,15.1f,sh.t);
                    float hot=step(.01f,.34f,gap)*step(.21f,.63f,p.x)*clay;
                    float clean=step(.69f,.83f,p.x)*window(11.29f,11.49f,12.f,12.22f,sh.t);
                    q.scatter+=V(13,14,11)*hot*step(.28f,.69f,-p.z);
                    q.scatter+=V(14,12,9)*clean;
                    // Sky illumination of the sheltered wheel changes
                    // later than the warm backscatter on the outside lip.
                    float passenger=step(.09f,.53f,p.x);
                    float crest=window(11.55f,11.96f,14.61f,15.18f,sh.t);
                    float dimple=window(14.76f,15.02f,15.29f,15.43f,sh.t+.047f*p.z);
                    float rightGap=window(15.19f,15.34f,15.42f,15.61f,sh.t+.029f*p.z);
                    float foggy=window(15.37f,15.57f,17.18f,17.56f,sh.t);
                    float fan=step(.75f,1.46f,p.x)*step(.34f,1.48f,-p.z);
                    q.scatter*=1.f-.149f*passenger*crest-.105f*foggy*(1.f-passenger)-.17f*dimple-.45f*rightGap*passenger;
                    q.scatter=mix(q.scatter,V(206,196,185),fan*(.62f*crest+.43f*foggy));
                    q.scatter+=V(17,19,26)*(1.f-passenger)*crest;
                    q.scatter+=V(13,13,18)*fan*(1.f-dimple);
                    q.scatter=irradiance(q.scatter)*q.rho;
                }
            }
        }
    }
    V tint(V color,V ray,float end,int px=-1,int py=-1)const{
        V dir=sh.track.local(ray);
        if(dir.y>-.14f||dir.z<.15f)return color;
        V q=voxel(eye);
        float xSlope=dir.x/dir.z,ySlope=dir.y/dir.z;
        float endZ=q.z+dir.z*end/cell;
        float ds=cell*len(dir)/dir.z;
        int first=max(z0,int(q.z+1.f)),last=min(z1,int(endZ+.5f));
        if(first>last)return color;
        if(px>=0&&py>=0){
            auto span=support[(py/tile)*tilesX+px/tile];
            first=max(first,span.a);
            last=min(last,span.b);
        }
        float x0=q.x-xSlope*q.z,y0=q.y-ySlope*q.z;
        float op=1;V total;
        for(int z=first;z<=last;z++){
            float x=x0+z*xSlope,y=y0+z*ySlope;
            if(y<0)break;
            if(y<minY[z]||y>=maxY[z]||x<minX[z]||x>=maxX[z])continue;
            int i=int(x),j=int(y);
            float tx=x-i,ty=y-j;
            auto p=voxels.data()+index(i,j,z);
            auto bilerp=[&](auto member){
                return mix(mix(p[0].*member,p[1].*member,tx),mix(p[W].*member,p[W+1].*member,tx),ty);
            };
            float rho=bilerp(&Volume::rho);
            if(rho<.0003f)continue;
            float tr=expf(-rho*ds*sat(endZ-z+.5f));
            V weighted=bilerp(&Volume::scatter);
            total+=weighted*(op*(1-tr)/rho);op*=tr;
            if(op<.001f)break;
        }
        V hit=q+dir*(end/cell);
        if(hit.y<5.f&&hit.y>0&&op>.03f){
            float shadow=sunRay(hit.x,hit.y,hit.z);
            // The rolling column also shields the track under its lee.
            // Preserve the sky fill as the direct sun is interrupted.
            float diffuse=.12f+.08f*step(.73f,2.89f,abs(hit.x*cell+lo.x));
            color*=diffuse+(1.f-diffuse)*expf(-.81f*shadow);
        }
        return total+color*op;
    }
};
