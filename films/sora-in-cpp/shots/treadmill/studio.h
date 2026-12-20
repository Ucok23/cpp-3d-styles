// Monochrome stage. World +X points to the jogger's right of frame, +Y up,
// +Z toward the lens. All surfaces, including the actor, enter both the
// illumination and the picture projection as triangles in the same space.
#pragma once
#include "camera.h"
#include <vector>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <limits>

using std::clamp, std::min, std::max, std::vector;
constexpr float pi=3.14159265358979323846f;
inline float rad(float degrees) { return degrees*(pi/180.f); }
inline float sq(float x) { return x*x; }
inline float sat(float x) { return clamp(x,0.f,1.f); }
inline float smooth(float a,float b,float t) { float h=sat((t-a)/(b-a));return h*h*(3-2*h); }
inline float gauss(float x) { return expf(-.5f*x*x); }
template<typename T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
inline float wave(float x){return sinf(2*pi*x);}
inline uint32_t scramble(uint32_t x){
    x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;
}
inline float rand01(uint32_t x){return float(scramble(x)>>8)/16777216.f;}
struct V {
    float x=0,y=0,z=0;
    V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};}
    V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
    V operator-()const{return{-x,-y,-z};}
    V operator*(float a)const{return{x*a,y*a,z*a};}
    V operator/(float a)const{return{x/a,y/a,z/a};}
    float dot(V b)const{return x*b.x+y*b.y+z*b.z;}
    float sqr()const{return dot(*this);}
    float len()const{return sqrtf(sqr());}
    V cross(V b)const{return{y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
    V unit()const{return (*this)/sqrtf(sqr()+1e-18f);}
    V yaw(float a)const{return{x*cosf(a)+z*sinf(a),y,z*cosf(a)-x*sinf(a)};}
    V pitch(float a)const{return{x*cosf(a)-y*sinf(a),y*cosf(a)+x*sinf(a),z};}
};
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
// Repeatable object-space variation for skin pores, stubble and weave.
// Cubic fades avoid a visible grid on a turning surface.
inline float fiber(V p) {
    float x=floorf(p.x),y=floorf(p.y),z=floorf(p.z);
    auto t=p-V{x,y,z};
    auto fade=[](float a){return a*a*(3.f-2.f*a);};
    t={fade(t.x),fade(t.y),fade(t.z)};
    auto seed=uint32_t(int(x))*1283u+uint32_t(int(y))*34169u+uint32_t(int(z))*646103u;
    auto atX=[&](uint32_t id){return mix(rand01(id),rand01(id+1283u),t.x);};
    auto atY=[&](uint32_t id){return mix(atX(id),atX(id+34169u),t.y);};
    return 2*mix(atY(seed),atY(seed+646103u),t.z)-1;
}
struct Basis {
    V o,u=X,v=Y,w=Z;
    V vec(V p)const{return u*p.x+v*p.y+w*p.z;}
    V operator()(V p)const{return o+vec(p);}
    V operator()(float x,float y,float z=0)const{return (*this)(V{x,y,z});}
    Basis sub(V offset,float yaw=0,float pitch=0)const{
        return {(*this)(offset),vec(X.pitch(pitch).yaw(yaw)),vec(Y.pitch(pitch).yaw(yaw)),vec(Z.yaw(yaw))};
    }
};
struct Camera {
    float x,y,sx,sy,g,az,el,ref,refY,t;
    float magnification(float depth)const{return sy+(el/520)*(depth-112.f);}
    Camera(float time,float alt=0):t(time){
        auto po=at(pan,t); auto l=at(lens,t);
        float rise=l[2];
        x=po[0]-.41f*rise-1.f;y=po[1];
        sx=(po[0]+l[0]-x)/880;
        sy=(l[1]-.48f*rise-2.f)/484;
        g=rise/880; az=-.053f-.0034f*rise+alt;
        el=.158f;
        ref=po[0];refY=po[1]-l[1];
        x+=112*alt;
    }
    V project(V p)const{
        return {x+sx*p.x+az*(p.z-112),
                y-magnification(p.z)*p.y+g*(p.x-440)+el*(p.z-112),
                p.z-(az/sx)*p.x+(el/sy)*p.y};
    }
    // Differentiate the projection along its sightline. The pitch changes
    // sign at head height and across the arc of the moving camera.
    V eye(V p)const{
        float dx=-az/sx;
        float dy=(el*(1-p.y/520)+g*dx)/magnification(p.z);
        return V{dx,dy,1}.unit();
    }
    V unproject(float u,float v,float z)const{
        float a=(u-x-az*(z-112))/sx;
        return {a,(y+g*(a-440)+el*(z-112)-v)/magnification(z),z};
    }
};

enum Finish { PAINT, LEATHER, FABRIC, KNIT, SKIN, PORTRAIT, HAIR, WOOL, TWILL, FOAM, MESH, RUBBER, METAL, GLASS, DARK };
struct Surface { V p,radial; float tone; };
struct Vertex { V p,n; float tone; Finish finish; };
struct Face { int a,b,c; };
struct Scene {
    int subject=0;
    vector<Vertex> vertex;
    vector<Face> face;
    Scene(){vertex.reserve(282000);face.reserve(524000);}
    void clear(){vertex.clear();face.clear();}
    template<typename F> void grid(int nu,int nv,Finish finish,F loc,bool wrap=true){
        int stride=wrap?nu:nu+1;
        int start=int(vertex.size());
        auto id=[&](int i,int j){return start+j*stride+i;};
        for(int j=0;j<=nv;++j)for(int i=0;i<stride;++i){
            Surface v=loc(float(i)/nu,float(j)/nv);
            vertex.push_back({v.p,v.radial,v.tone,finish});
        }
        for(int j=0;j<=nv;++j)for(int i=0;i<stride;++i){
            auto& v=vertex[id(i,j)];
            int left=wrap?(i+nu-1)%nu:max(0,i-1);
            int right=wrap?(i+1)%nu:min(nu,i+1);
            V du=vertex[id(right,j)].p-vertex[id(left,j)].p;
            V dv=vertex[id(i,min(nv,j+1))].p-vertex[id(i,max(j-1,0))].p;
            V n=du.cross(dv).unit();
            if(n.dot(v.n)<0)n=-n;
            if(n.sqr()<.1f)n=v.n.unit();
            v.n=n;
            if(i<nu&&j<nv){
                int l=id(i,j),r=id(right,j);
                face.push_back({l,r,l+stride});
                face.push_back({r,r+stride,l+stride});
            }
        }
    }
    void oval(const Basis& b, V size, float tone,Finish f,int nu=14,int nv=10){
        grid(nu,nv,f,[&](float u,float v)->Surface{
            float a=u*2*pi,l=pi*(v-.5f)*.9998f;
            V q=b.vec({size.x*cosf(a)*cosf(l),size.y*sinf(l),size.z*sinf(a)*cosf(l)});
            return {b.o+q,q,tone};
        });
    }
    void line(V a,V b,float r0,float r1,float tone,Finish f,int n=10){
        V w=(b-a).unit(),v=(fabsf(w.z)<.85f?Z:Y).cross(w).unit(),u=w.cross(v);
        grid(n,2,f,[&](float theta,float t)->Surface{
            float h=2*pi*theta;
            V q=(u*cosf(h)+v*sinf(h))*mix(r0,r1,t);
            return{mix(a,b,t)+q,q,tone};
        });
    }
    void bead(V a,V b,float r,float tone,Finish f,int n=10) {
        line(a,b,r,r,tone,f,n);
        oval({a},{r,r,r},tone,f,n,5);
        oval({b},{r,r,r},tone,f,n,5);
    }
    // Parametric bar with rounded sides. The end sections need not be equal.
    template<class Tone>void beam(V a,V b,V up,float h0,float h1,float depth,float bevel,Finish f,Tone tone,int nv=48){
        V dir=(b-a).unit(),z=dir.cross(up).unit(),y=z.cross(dir);
        grid(24,nv,f,[&](float u,float v)->Surface{
            float t=u*4,ang=pi*.5f*(floorf(t)+std::clamp((t-floorf(t)-.08f)*1.2f,0.f,1.f));
            float h=mix(h0,h1,v)*.5f,wd=depth*.5f;
            float y0=(floorf(t)==0||floorf(t)==3?1:-1)*(h-bevel)+cosf(ang)*bevel;
            float z0=(floorf(t)<2?1:-1)*(wd-bevel)+sinf(ang)*bevel;
            V q=y*y0+z*z0;
            return {mix(a,b,v)+q,q,tone(v,y0/h,z0/wd)};
        });
        // Four slightly inset end faces joining the rounded ring to the core.
        for(int end:{0,1}){
            float h=(end?h1:h0)*.5f;
            V o=end?b:a;
            grid(12,3,f,[&](float u,float v)->Surface{
                float theta=u*2*pi;
                float scale=.998f*v/max(.0001f,max(fabsf(cosf(theta)),fabsf(sinf(theta))));
                V pt=o+y*(h-.5f*bevel)*(scale*cosf(theta))+z*(depth*.5f-.5f*bevel)*(scale*sinf(theta));
                return {pt,dir*(end?1.f:-1.f),tone(float(end),scale*cosf(theta),scale*sinf(theta))*.74f};
            });
        }
    }
    void beam(V a,V b,V up,float h,float d,float r,float tone,Finish f=METAL){
        beam(a,b,up,h,h,d,r,f,[=](float,float,float){return tone;},18);
    }
};

#include "emitter.h"

constexpr int W=1920,H=1080,N=W*H;
constexpr int SW=1030,SH=860;
constexpr float SUNX=.652f,SUNY=.26f;
static const V toward=V{-SUNX,SUNY,1}.unit();
struct Pixel { float x,y,z,l; };
struct Renderer {
    StudioLight lighting;
    struct Sample {V n;float tone,energy;Finish finish;};
    vector<Sample> sample=vector<Sample>(N);
    vector<int> visible=vector<int>(N);
    vector<Pixel> vp;
    vector<float> shadow=vector<float>(SW*SH);
    vector<float> zbuf=vector<float>(N);
    vector<float> surface=vector<float>(N);
    vector<float> image=vector<float>(N);
    vector<float> aux=vector<float>(N);
    vector<float> clean=vector<float>(N);
    vector<float> diffusion=vector<float>(N);
    vector<unsigned char> out=vector<unsigned char>(N);
    // The projecting source sits farther left than the camera fill.
    static constexpr float keyX=.846f,keyY=.281f;
    static Pixel sun(V a){return {a.x+keyX*a.z+64,738-a.y+keyY*a.z,a.z,0};}
    // An affine orthographic triangle scan. Edge stepping across rows keeps
    // even an almost horizontal specular bevel inexpensive to draw.
    static constexpr int FW=W/4,FY=700,FH=(H-FY+112)/4;
    vector<float> returnDepth=vector<float>(FW*FH);
    vector<float> returnLight=vector<float>(FW*FH);
    vector<float> spread=vector<float>(FW*FH);
    template<bool shade,bool mirror=false>void draw(const Face& f,int index=-1){
        constexpr int width=mirror?FW:shade?W:SW,height=mirror?FH:shade?H:SH;
        Pixel a=vp[f.a],b=vp[f.b],c=vp[f.c];
        if(a.y>b.y)std::swap(a,b);
        if(a.y>c.y)std::swap(a,c);
        if(b.y>c.y)std::swap(b,c);
        float ax=b.x-a.x,ay=b.y-a.y,bx=c.x-a.x,by=c.y-a.y;
        float den=ax*by-ay*bx;
        if(fabsf(den)<.0001f)return;
        int bottom=min(int(ceilf(c.y)),height);
        int start=max(0,int(ceilf(a.y)));
        if(start>=bottom)return;
        float id=1/den;
        float dzdx=((b.z-a.z)*by-(c.z-a.z)*ay)*id;
        float dzdy=((c.z-a.z)*ax-(b.z-a.z)*bx)*id;
        float dldx=((b.l-a.l)*by-(c.l-a.l)*ay)*id;
        float dldy=((c.l-a.l)*ax-(b.l-a.l)*bx)*id;
        float slope=bx/by,left=ax/max(1.e-7f,ay),right=(c.x-b.x)/max(1.e-7f,c.y-b.y);
        float *depth=mirror?returnDepth.data():shade?zbuf.data():shadow.data();
        for(int y=start;y<bottom;++y){
            float x0=a.x+slope*(y-a.y),x1=y<b.y?a.x+left*(y-a.y):b.x+right*(y-b.y);
            int lo=max(0,int(ceilf(min(x0,x1)))), hi=min(width,int(ceilf(max(x0,x1))));
            float z=a.z+dzdy*(y-a.y)+dzdx*(lo-a.x);
            float l=a.l+dldy*(y-a.y)+dldx*(lo-a.x);
            int k=y*width+lo;
            for(int x=lo;x<hi;++x,++k){
                if(depth[k]<z){
                    depth[k]=z;
                    if constexpr(mirror)returnLight[k]=l;
                    else if constexpr(shade){surface[k]=l;visible[k]=index;}
                }
                z+=dzdx;
                if constexpr(shade||mirror)l+=dldx;
            }
        }
    }
    // Enamel, anodized metal and smoked glass on the rig.
    float finishMachine(const Vertex& v,const Camera& cam)const{
        V n=v.n;
        float l=n.dot(toward);
        float tone=v.tone;
        V eye=cam.eye(v.p);
        float rim=sat(n.dot(eye));
        if(v.finish==PAINT)return tone;
        if(v.finish==METAL){
            float spec=sat(n.dot((toward+eye).unit()));
            return tone*(.45f+.46f*sat(l)+.12f*rim)+32*powf(spec,22.f)+2;
        }
        if(v.finish==GLASS)return 11+tone*(.15f+.32f*sat(l)+.52f*(1-rim));
        if(v.finish==DARK)return 8+tone*(.25f+.72f*sat(l));
        return tone;
    }
    void render(const Scene& s,const Camera& c,bool middle=true){
        vp.resize(s.vertex.size());
        lighting.build(s,middle);
        if(middle){
            // The wall is far out of focus and lit by the broad key.
            // Its penumbra uses the centre of the shutter interval.
            std::fill(shadow.begin(),shadow.end(),-9000);
            for(size_t i=0;i<s.vertex.size();++i)vp[i]=sun(s.vertex[i].p);
            for(auto f:s.face)draw<false>(f);
        }
        std::fill(zbuf.begin(),zbuf.end(),-9000);
        int first=s.face[s.subject].a;
        float xlo=W,ylo=H,xhi=0,yhi=0;
        for(int i=0;i<int(s.vertex.size());++i){
            const auto& v=s.vertex[i];V p=c.project(v.p);
            float l=i<first?finishMachine(v,c):0;
            vp[i]={p.x,p.y,p.z,l};
            if(i>=first){
                xlo=min(xlo,p.x);xhi=max(xhi,p.x);
                ylo=min(ylo,p.y);yhi=max(yhi,p.y);
            }
        }
        int left=clamp(int(floorf(xlo)),0,W),right=clamp(int(ceilf(xhi))+1,0,W);
        int top=clamp(int(floorf(ylo)),0,H),bottom=clamp(int(ceilf(yhi))+1,0,H);
        for(int i=0;i<int(s.face.size());++i)draw<true>(s.face[i],i);
        uint32_t noise=scramble(uint32_t(c.t*1000.f)+799);
        for(int y=top;y<bottom;y++)for(int x=left;x<right;x++){
            int i=y*W+x;
            if(zbuf[i]<-8000||visible[i]<s.subject)continue;
            auto f=s.face[visible[i]];
            Pixel a=vp[f.a],b=vp[f.b],d=vp[f.c];
            float dx=(i%W)-a.x,dy=(i/W)-a.y;
            float ax=b.x-a.x,ay=b.y-a.y,bx=d.x-a.x,by=d.y-a.y;
            float scale=1.f/(ax*by-ay*bx);
            float u=(dx*by-dy*bx)*scale,v=(dy*ax-dx*ay)*scale;
            auto p=lighting.sample(visible[i],u,v);
            sample[i]={p.n,p.tone,lighting.diffuse(p,c.eye(p.p),scramble(noise+i)),p.finish};
        }
        // Average the light reaching adjacent samples of one continuous
        // surface. The normal and depth tests preserve knuckles, seams and
        // occlusion edges. Albedo is evaluated separately at every point.
        for(int y=top;y<bottom;y++)for(int x=left;x<right;x++){
            int i=y*W+x;
            if(zbuf[i]<-8000||visible[i]<s.subject)continue;
            auto a=sample[i];
            float sum=0,weight=0;
            bool flesh=a.finish==SKIN||a.finish==PORTRAIT;
            for(int dy=-2;dy<=2;dy++)for(int dx=-2;dx<=2;dx++){
                if(unsigned(x+dx)>=W||unsigned(y+dy)>=H)continue;
                int j=i+dx+W*dy;
                if(fabsf(zbuf[j]-zbuf[i])>7.5f||visible[j]<s.subject||sample[j].finish!=a.finish)continue;
                float turn=max(0.f,1.f-a.n.dot(sample[j].n));
                float depth=sq(zbuf[j]-zbuf[i]);
                float w=1/(1+(flesh?.19f:.31f)*(dx*dx+dy*dy)+10*turn+.154f*depth);
                sum+=sample[j].energy*w;weight+=w;
            }
            surface[i]=StudioLight::print(a.tone,sum/max(.01f,weight));
        }
    }
    template<int R> static void blur(float* src,float* tmp){
        constexpr float inv=1.f/(R*2+1);
        for(int y=0;y<H;++y){
            int a=y*W;
            float sum=src[a]*(R+1);
            for(int i=1;i<=R;++i)sum+=src[a+i];
            for(int x=0;x<W;++x){
                tmp[a+x]=sum*inv;
                sum+=src[a+min(W-1,x+R+1)]-src[a+max(0,x-R)];
            }
        }
        array<float,W> sum;
        for(int x=0;x<W;++x)sum[x]=tmp[x]*(R+1);
        for(int i=1;i<=R;++i)for(int x=0;x<W;++x)sum[x]+=tmp[i*W+x];
        for(int y=0;y<H;++y){
            int next=min(H-1,y+R+1)*W,prev=max(0,y-R)*W;
            for(int x=0;x<W;++x){src[y*W+x]=sum[x]*inv;sum[x]+=tmp[next+x]-tmp[prev+x];}
        }
    }
    static constexpr int BW=SW/4,BH=SH/4;
    vector<float> wallLight=vector<float>(BW*BH),tmpLight=vector<float>(BW*BH);
    void softenWall(){
        // Area-source footprint on the distant sweep. Integrate the fresh
        // depth map over a broad penumbra independently of the key shadow.
        for(int y=0;y<BH;y++)for(int x=0;x<BW;x++){
            int count=0;
            for(int k=0;k<4;k++)for(int j=0;j<4;j++)
                count+=shadow[(y*4+k)*SW+x*4+j]>-199;
            wallLight[y*BW+x]=count/16.f;
        }
        constexpr int R=7;
        for(int pass=0;pass<3;++pass){
            for(int y=0;y<BH;y++)for(int x=0;x<BW;x++){
                float a=0;
                for(int k=-R;k<=R;k++)a+=wallLight[y*BW+clamp(x+k,0,BW-1)];
                tmpLight[y*BW+x]=a/(2*R+1);
            }
            for(int y=0;y<BH;y++)for(int x=0;x<BW;x++){
                float a=0;
                for(int k=-R;k<=R;k++)a+=tmpLight[clamp(y+k,0,BH-1)*BW+x];
                wallLight[y*BW+x]=a/(2*R+1);
            }
        }
    }
    float occlusion(float u,float v)const{
        u=u*.25f-.5f;v=v*.25f-.5f;
        int k=int(v)*BW+int(u);
        u-=int(u);v-=int(v);
        return mix(mix(wallLight[k],wallLight[k+1],u),mix(wallLight[k+BW],wallLight[k+BW+1],u),v);
    }
    // Ground the machine on the polished sweep. Reconstruct the
    // actual ray/plane intersection at the level of the rollers.
    // Contact shadows stay tight, the deck casts a longer, softer
    // shadow diagonally across the studio floor.
    float deckShadow(const Camera& c,float x,float y)const{
        constexpr float height=102.5f;
        float slope=c.el*(1+height/520)-c.g*c.az/c.sx;
        float u=(x-c.x)/c.sx;
        float z=112+(y-c.y-c.sy*height-c.g*(u-440))/slope;
        if(z>119||z< -609)return 0;
        float q=u-c.az*(z-112)/c.sx;
        Pixel p=sun({q,-height,z});
        if(p.x<7||p.y<7||p.x>=SW-8||p.y>=SH-8)return 0;
        float total=0;
        int width=z>10?1:z>-125?3:5;
        for(int k=-1;k<2;k++)for(int j=-1;j<2;j++){
            int i=int(p.y+k*width)*SW+int(p.x+j*width);
            total+=shadow[i]>z+1.1f;
        }
        float fade=smooth(118,84,z)*smooth(-572,-332,z);
        return fade*total/9;
    }
    // Extend the virtual camera below the black floor. The running foot,
    // wheels and polished side rail all turn up in this second projection.
    // A brushed rubber surface stretches the lobe along the sightline.
    template<int R,bool horizontal> void roughen(const float* source,float* output){
        constexpr int U=horizontal?FW:FH,V=horizontal?FH:FW;
        constexpr int step=horizontal?1:FW,skip=horizontal?FW:1;
        for(int v=0;v<V;v++){
            const float* line=source+v*skip;
            float sum=0;
            for(int k=-R;k<=R;++k)sum+=line[max(k,0)*step];
            for(int u=0;u<U;u++){
                output[v*skip+u*step]=sum/(2*R+1);
                sum+=line[min(U-1,u+R+1)*step]-line[max(0,u-R)*step];
            }
        }
    }
    void reflect(const Scene& s,const Camera& c){
        std::fill(returnDepth.begin(),returnDepth.end(),-9000);
        std::fill(returnLight.begin(),returnLight.end(),9);
        int first=s.face[s.subject].a;
        int top=-1;
        for(int i=0;i<int(s.vertex.size());i++){
            const auto& v=s.vertex[i];
            // The cut lies above the reflected frustum at every camera angle.
            if(v.p.y>275){vp[i]={0,10000,-9000,0};continue;}
            auto p=c.project({v.p.x,-205-v.p.y,v.p.z});
            float energy=i<first?finishMachine(v,c):.85f*v.tone;
            vp[i]={p.x*.25f,(p.y-FY)*.25f,p.z,energy};
            top=i;
        }
        for(auto f:s.face){
            if(f.a>top||min({vp[f.a].y,vp[f.b].y,vp[f.c].y})>FH)continue;
            if(max({vp[f.a].y,vp[f.b].y,vp[f.c].y})>9000)continue;
            draw<false,true>(f);
        }
        for(int k=0;k<3;k++){
            roughen<6,true>(returnLight.data(),spread.data());
            roughen<10,false>(spread.data(),returnLight.data());
        }
    }
    float floorLight(int x,int y)const{
        int i=(x/4)+(y-FY)/4*FW;
        float u=(x%4)*.25f,v=((y-FY)%4)*.25f;
        return mix(mix(returnLight[i],returnLight[i+(x<W-4)],u),
                   mix(returnLight[i+FW],returnLight[i+FW+(x<W-4)],u),v);
    }
    void cyclorama(const Camera& cam){
        softenWall();
        // A curved seamless wall behind the runner, a strip of bounced
        // silver at the tangent, then a matte black floor. Project occluders
        // from the softbox onto that wall before adding lens diffusion.
        array<float,W> right,bounce,floorGlow,polish,shade,room;
        float nearKey=smooth(-.044f,.046f,cam.g);
        V roller[]={cam.project({45.4f,-102.5f,96.f}),cam.project({802.4f,-102.5f,96.f})};
        float axis=cam.ref+at(drift,cam.t)[0];
        for(int x=0;x<W;++x){
            float mid=(x-1180)*.00089f;
            right[x]=18.2f-6.0f*sq(mid);
            bounce[x]=11.2f*gauss((x-(axis-645))*.00171f)
                     +27*gauss((x-(axis-380))*.00531f)
                     +21*gauss((x-(axis+271))*.00542f);
            float u=x-cam.x;
            floorGlow[x]=(7.2f+2.1f*nearKey)*gauss((u-284.f)*.0027f);
            shade[x]=smooth(-60.f,42.f,u)*smooth(1030.f,860.f,u);
            room[x]=16.f+3.2f*gauss((u+130)*.0021f);
            float width=1.f/(104.f-34.f*nearKey);
            polish[x]=(3.8f+23.5f*nearKey)*gauss((u-84)*width);
        }
        float tangent=cam.y-103;
        float wall=-462;
        for(int y=0;y<H;++y){
            float vignet=3*sq((y-583)*.0018f);
            float floor=smooth(tangent+30,tangent+92,y);
            float floorLift=gauss((y-(cam.y+211))*.013f);
            for(int x=0;x<W;++x){
                int i=y*W+x;
                float edge=y-tangent-.48f*cam.g*(x-axis);
                float band=1.f/(1+sq(edge*.024f)+sq(sq(edge*.031f)));
                float sweep=1.f/(1.f+sq((edge+68)*.015f));
                float l=right[x]-vignet+band*bounce[x]+2.7f*sweep;
                l-=3.f/(1.f+sq((edge-54)*.034f));
                // The back wall receives a softened shadow of the actual rig.
                V p=cam.unproject(x,y,wall);
                // The recessed cyc receives a larger, softer shadow than the floor.
                auto a=sun(p);
                a.y=a.y*.78f+61;
                a.x=(a.x-521)*.868f+542;
                if(a.x>14&&a.x<SW-15&&a.y>14&&a.y<SH-16){
                    float cnt=occlusion(a.x,a.y);
                    float exposure=smooth(axis-300,axis-128,x);
                    if(edge>-38)exposure=max(exposure,smooth(-38,36,edge)*.68f);
                    float coverage=smooth(14,40,a.x)*smooth(SW-16,SW-42,a.x);
                    coverage*=smooth(14,41,a.y)*smooth(SH-18,SH-55,a.y);
                    float gradient=smooth(0,.87f,cnt);
                    float darkness=gradient*.888f*exposure*coverage;
                    l=mix(l,10.45f,darkness);
                }
                if(floor>0){
                    float v=y-(cam.y+76+cam.g*(x-cam.x-440));
                    float under=shade[x]*gauss((v+16.f)*.024f);
                    float contact=0;
                    for(auto wheel:roller){
                        float dx=x-wheel.x,dy=y-wheel.y;
                        contact+=8.4f/(1.f+sq((dx-4)*.041f)+sq((dy+2)*.22f));
                    }
                    float gloss=polish[x]*smooth(21.f,126.f,v);
                    float reflection=y>FY?.081f*(floorLight(x,y)-12):0;
                    float lit=room[x]+floorGlow[x]*floorLift+gloss+reflection;
                    float occluded=deckShadow(cam,x,y);
                    lit=mix(lit,10.6f,.81f*occluded);
                    l=mix(l,lit-under*8.94f-contact,floor);
                }
                image[i]=max(6.f,l);
            }
        }
    }
    void plate(const Camera& c,const Scene& s){
        reflect(s,c);
        cyclorama(c);
        clean=image;
    }
    void expose(float weight){
        for(int i=0;i<N;++i)if(zbuf[i]>-8000.f){
            // Compute a circle of confusion from the sample depth.
            // The focus plane lies just inside the front handrail.
            // Integrate the radiance leaving it at each shutter time
            // so moving silhouettes diffuse into the background too.
            float focus=smooth(19,106,fabsf(zbuf[i]-154));
            float amount=.061f+.288f*focus;
            float light=weight*(surface[i]-clean[i]);
            image[i]+=light*(1-amount);
            diffusion[i]+=light*amount;
        }
    }
    void lensPass(int frame){
        blur<3>(diffusion.data(),aux.data());
        for(int i=0;i<N;++i){image[i]+=diffusion[i];diffusion[i]=0;}
        blur<1>(image.data(),aux.data());
        blur<1>(image.data(),aux.data());
        // Small silver-halide texture. The film is nearly noiseless at black.
        uint32_t seed=scramble(frame+48);
        for(uint32_t i=0;i<N;++i){
            float c=image[i];
            float density=c*(255.f-c)*(1.f/16256);
            float grain=(rand01(i+seed)+rand01(i+seed*3539)-1)*(.82f+2.5f*density);
            out[i]=uint8_t(clamp(.5f+c+grain,0.f,255.f));
        }
    }
};
