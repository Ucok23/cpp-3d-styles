#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <chrono>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <initializer_list>
#include <string>
using namespace std;
using u32=uint32_t;
constexpr float PI=3.14159265358979323846f, TAU=2*PI, DEG=PI/180;
inline float sq(float x){return x*x;}
inline float clamp01(float x){return min(1.f,max(0.f,x));}
inline float mix(float a,float b,float t){return a+(b-a)*t;}
inline float smooth(float a,float b,float x){float v=clamp01((x-a)/(b-a));return v*v*(3-2*v);}
inline float fract(float x){return x-floorf(x);}
inline float pos(float x){return max(0.f,x);}
inline float g(float u){return expf(-u*u);}
inline float gauss(float u,float v){return expf(-u*u-v*v);}
inline float signedpow(float a,float b){return copysignf(powf(abs(a),b),a);}
inline float pow4(float a){return sq(sq(a));}
inline float pow8(float a){return sq(pow4(a));}
inline float pow16(float a){return sq(pow8(a));}
inline float pow32(float a){return sq(pow16(a));}
inline u32 hash32(u32 k){
    k^=k>>16; k*=0x7feb352d; k^=k>>15; k*=0x846ca68b; k^=k>>16; return k;
}
inline float rnd(u32 seed){return float(hash32(seed)>>8)*0x1p-24f;}
struct Dice{u32 seed;float operator()(){return rnd(++seed);}float between(float l,float h){return mix(l,h,(*this)());}};
inline float noise(float x,float y,u32 seed=0){
    float fx=floorf(x),fy=floorf(y),u=x-fx,v=y-fy;
    u=u*u*(3-2*u);v=v*v*(3-2*v);
    u32 h=unsigned(int(fx))*423719u+unsigned(int(fy))*97109u+seed;
    return mix(mix(rnd(h),rnd(h+423719),u),mix(rnd(h+97109),rnd(h+423719+97109),u),v);
}
inline float sn(float x,float y,u32 seed=0){return noise(x,y,seed)*2-1;}
struct V{
    float x=0,y=0,z=0;
    constexpr V()=default;
    constexpr V(float v):x(v),y(v),z(v){}
    constexpr V(float x,float y,float z=0):x(x),y(y),z(z){}
    inline V operator*(float a) const{return {x*a,y*a,z*a};}
    inline V operator/(float a) const{return *this*(1.f/a);}
    inline V operator*(V a) const{return {x*a.x,y*a.y,z*a.z};}
    inline V operator+(V a) const{return {x+a.x,y+a.y,z+a.z};}
    inline V operator-() const{return {-x,-y,-z};}
    inline V operator-(V a) const{return {x-a.x,y-a.y,z-a.z};}
    V& operator+=(V b){return *this=*this+b;} V& operator-=(V b){return *this=*this-b;}
    V& operator*=(float b){return *this=*this*b;}
};
inline V operator*(float k,V a){return a*k;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float length(V a){return sqrtf(dot(a,a));}
inline V unit(V a){return a*(1.f/sqrtf(max(1.e-17f,dot(a,a))));}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline V mix(V a,V b,float t){return a+(b-a)*t;}
inline float lum(V c){return dot(c,V(.24f,.65f,.11f));}
static constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
struct Mat{
    V x=X,y=Y,z=Z,o{};
    V dir(V a) const{return x*a.x+y*a.y+z*a.z;}
    V local(V a) const{return {dot(x,a),dot(y,a),dot(z,a)};}
    V operator()(V a) const{return dir(a)+o;}
    V operator()(float a,float b,float c=0) const{return (*this)(V(a,b,c));}
    Mat operator*(Mat b) const{return {dir(b.x),dir(b.y),dir(b.z),(*this)(b.o)};}
    Mat at(V a)const{return {x,y,z,a};}
};
inline Mat yaw(float a){a*=DEG;float s=sinf(a),c=cosf(a);return {{c,0,-s},Y,{s,0,c}};}
inline Mat pitch(float a){a*=DEG;float s=sinf(a),c=cosf(a);return {X,{0,c,-s},{0,s,c}};}
inline Mat roll(float a){a*=DEG;float s=sinf(a),c=cosf(a);return {{c,s,0},{-s,c,0},Z};}
template<class T> inline T herm(T a,T b,T m,T n,float t){
    return a+(m+((b-a)*3-m*2-n+((a-b)*2+m+n)*t)*t)*t;
}
template<class T>inline T cat(T a,T b,T c,T d,float u){return herm(b,c,(c-a)*.5f,(d-b)*.5f,u);}
template<class T>inline T path(float u,const T* p,int count,bool loop=false){
    float f=u*(loop?count:count-1);int b=int(floorf(f));float t=f-b;
    auto at=[&](int j)->T{return p[loop?(j+count)%count:clamp(j,0,count-1)];};
    return cat(at(b-1),at(b),at(b+1),at(b+2),t);
}
template<class T,int N>inline T spline(float u,const T (&p)[N], bool loop=false){return path(u,p,N,loop);}
inline V bez(V a,V b,V c,V d,float u){float v=1-u;return a*(v*v*v)+b*(3*u*v*v)+c*(3*v*u*u)+d*(u*u*u);}
inline V bez(V a,V b,V c,float u){float v=1-u;return a*(v*v)+b*(2*u*v)+c*(u*u);}
template<size_t N, size_t K>array<float,K-1> track(float time,const float (&data)[N][K]){
    int b=0;while(b+2<N&&data[b+1][0]<time)b++;
    auto a=data[max(0,b-1)],l=data[b],r=data[b+1],d=data[min(int(N)-1,b+2)];
    float h=r[0]-l[0],t=clamp01((time-l[0])/h);array<float,K-1> out;
    for(int i=1;i<K;i++)out[i-1]=herm(l[i],r[i],(r[i]-a[i])*h/(r[0]-a[0]),(d[i]-l[i])*h/(d[0]-l[0]),t);
    return out;
}
struct Camera{
    // Image coordinates in 960x540, scaled only at the last projection.
    float lens=1000, sx=480,sy=270;
    V eye{0,0,3500};
    V project(V p)const{
        p=p-eye;float q=-1.f/p.z;
        return {sx+p.x*lens*q,sy-p.y*lens*q,q*1000};
    }
    V view(V pos)const{return unit(eye-pos);}
};
// Visibility labels refer to pieces of the live rig. They let the shutter
// follow the handbag, coat, head and stage independently where they overlap.
enum class Part : unsigned char { street,water,body,leg,coat,satin,bag,hair,head };
struct Film{
    int w,h;float s;
    vector<V> rgb;
    vector<float> z;
    vector<Part> label;
    Film(int w,int h):w(w),h(h),s(w/960.f),rgb(w*h),z(w*h),label(w*h){}
    void clear(V color=0){fill(rgb.begin(),rgb.end(),color);clearDepth();}
    void clearDepth(){fill(z.begin(),z.end(),0.f);fill(label.begin(),label.end(),Part::street);}
    V& at(int x,int y){return rgb[y*w+x];}
    V atEdge(int x,int y)const{return rgb[clamp(y,0,h-1)*w+clamp(x,0,w-1)];}
    V sample(float x,float y)const{
        x=clamp(x,0.f,w-1.0001f);y=clamp(y,0.f,h-1.0001f);
        int a=int(x),b=int(y);float u=x-a,v=y-b;
        auto p=rgb.data()+b*w+a;return mix(mix(p[0],p[1],u),mix(p[w],p[w+1],u),v);
    }
    void write()const{
        vector<unsigned char> bytes(3*w);
        for(int y=0;y<h;y++){
            for(int x=0;x<w;x++){
                V a=rgb[y*w+x];bytes[x*3]=clamp(int(a.x+.5f),0,255);
                bytes[x*3+1]=clamp(int(a.y+.5f),0,255);bytes[x*3+2]=clamp(int(a.z+.5f),0,255);
            }
            if(fwrite(bytes.data(),1,bytes.size(),stdout)!=bytes.size())exit(10);
        }
    }
};
struct Vertex{V p,c;};
struct Gouraud{V operator()(V q,int,int)const{return q;}};
struct MeshReceiver {
    virtual ~MeshReceiver()=default;
    virtual void accept(int m,int n,const V* grid)=0;
};
struct Draw{
    MeshReceiver *receiver=nullptr;
    Part part=Part::street;
    Film& f;Camera cam;
    Draw(Film& f,Camera camera):f(f),cam(camera){}
    V proj(V p)const{auto a=cam.project(p);return {f.s*a.x-.5f,f.s*a.y-.5f,a.z};}
    template<class Shader=Gouraud>inline void triangle(Vertex a,Vertex b,Vertex c,Shader shader={}){
        if(a.p.z<0||b.p.z<0||c.p.z<0)return;
        int x0=max(0,int(ceilf(min(a.p.x,min(b.p.x,c.p.x))))),x1=min(f.w-1,int(floorf(max(a.p.x,max(b.p.x,c.p.x)))));
        int y0=max(0,int(ceilf(min(a.p.y,min(b.p.y,c.p.y))))),y1=min(f.h-1,int(floorf(max(a.p.y,max(b.p.y,c.p.y)))));
        if(x0>x1||y0>y1)return;
        V e=b.p-a.p,h=c.p-a.p;
        float det=e.x*h.y-e.y*h.x;if(abs(det)<1.e-6f)return;
        float id=1.f/det, ux=h.y*id,uy=-h.x*id,vx=-e.y*id,vy=e.x*id;
        V dc=b.c-a.c,ec=c.c-a.c;
        float px=x0-a.p.x;
        for(int j=y0;j<=y1;j++){
            const float py=j-a.p.y;
            float u=px*ux+py*uy,v=px*vx+py*vy;
            int k=f.w*j+x0;
            for(int i=x0;i<=x1;i++,k++,u+=ux,v+=vx){
                if(u>=-.00005f&&v>=-.00005f&&u+v<=1.00005f){
                    float z=a.p.z+u*e.z+v*h.z;if(z<f.z[k])continue;
                    f.z[k]=z; f.label[k]=part; f.rgb[k]=shader(a.c+dc*u+ec*v,i,j);
                }
            }
        }
    }
    template<class Shader=Gouraud>void quad(Vertex a,Vertex b,Vertex c,Vertex d,Shader shader={}){
        triangle(a,b,c,shader);triangle(a,c,d,shader);
    }
    void plane(V a,V b,V c,V d,V color){quad({proj(a),color},{proj(b),color},{proj(c),color},{proj(d),color});}
    // Reject only cells whose four corners all lie outside one side of the
    // camera. Retain the actual grid for the finite difference normals along
    // the crop, and leave the shadow casters intact outside the image.
    bool frustum(int m,int n,const vector<V>& grid,vector<unsigned char>& use)const{
        if(grid.size()<448)return true;
        int stride=m+1;
        unsigned all=15,any=0;
        use.resize(grid.size());
        for(size_t k=0;k<grid.size();k++){
            auto p=cam.project(grid[k]);
            unsigned out=(p.x<-.2f)|((p.x>960.2f)<<1)|((p.y<-.2f)<<2)|((p.y>f.h/f.s+.2f)<<3);
            use[k]=out;all&=out;any|=out;
        }
        if(all)return false;
        if(!any){use.clear();return true;}
        auto a=use.data();
        for(int j=0;j<n;j++)for(int i=0;i<m;i++){
            int k=j*stride+i;
            if(a[k]&a[k+1]&a[k+stride]&a[k+stride+1]&15)continue;
            a[k]|=16;a[k+1]|=16;a[k+stride]|=16;a[k+stride+1]|=16;
        }
        return true;
    }
    // Finite difference smooth mesh normals. The shader receives a view-facing normal.
    template<class Pos,class Shade,class Shader=Gouraud>void patch(int m,int n,Pos pos,Shade shade,Shader shader={},bool wrapU=false){
        if(receiver){m=min(56,m);n=min(81,n);}
        vector<V> grid((n+1)*(m+1));vector<Vertex> row[2];row[0].resize(m+1);row[1].resize(m+1);
        const float du=1.f/m,dv=1.f/n;
        for(int j=0;j<=n;j++)for(int i=0;i<=m;i++)grid[j*(m+1)+i]=pos(i*du,j*dv);
        if(receiver){receiver->accept(m,n,grid.data());return;}
        vector<unsigned char> use;
        if(!frustum(m,n,grid,use))return;
        for(int j=0;j<=n;j++){
            auto p=grid.data()+j*(m+1);
            auto curr=row[j&1].data(),prev=row[1-(j&1)].data();
            for(int i=0;i<=m;i++){
                if(!use.empty()&&!(use[j*(m+1)+i]&16)){curr[i].p.z=-1;continue;}
                V a=p[i],ds=p[i==m?(wrapU?1:i):i+1]-p[i==0?(wrapU?m-1:i):i-1],dt=p[i+(j<n?m+1:0)]-p[i-(j>0?m+1:0)];
                V N=unit(cross(ds,dt));if(dot(N,cam.eye-a)<0)N=-N;
                curr[i]={proj(a),shade(a,N,i*du,j*dv)};
                if(i&&j)quad(prev[i-1],prev[i],curr[i],curr[i-1],shader);
            }
        }
    }
    template<class Shade>void orb(Mat basis,V size,int m,int n,Shade shade){
        patch(m,n,[&](float u,float v){
            float a=TAU*u,b=(v-.5f)*PI;
            return basis(size*V(sinf(a)*cosf(b),sinf(b),cosf(a)*cosf(b)));
        },shade,Gouraud{},true);
    }
    // A thin three-dimensional fibre with coverage from the projected radius.
    void line(V p,V q,V c0,V c1,float width,float opacity=1.f,float bias=0.f){
        fibre(p,q,width,opacity,bias,[&](){return pair{c0,c1};});
    }
    template<class Tint>
    void fibre(V p,V q,float width,float opacity,float bias,Tint tint){
        if(receiver)return;
        p=proj(p);q=proj(q);if(p.z<0||q.z<0)return;
        V d=q-p;bool flip=abs(d.x)<abs(d.y);
        if(flip){swap(p.x,p.y);swap(q.x,q.y);}
        bool reverse=p.x>q.x;
        if(reverse)swap(p,q);
        if(q.x-p.x<.1f)return;
        int nx=flip?f.h:f.w,ny=flip?f.w:f.h;
        int start=max(0,int(ceilf(p.x))),end=min(nx-1,int(ceilf(q.x))-1);
        if(start>end)return;
        float inv=1/(q.x-p.x),dr=(q.y-p.y)*inv;
        float scale=width*cam.lens*.00025f*(p.z+q.z)*f.s*sqrtf(1+dr*dr);
        float half=max(.5f,scale);opacity*=min(1.f,scale*2);
        V c0,c1;bool ready=false;
        for(int x=start;x<=end;x++){
            float t=(x-p.x)*inv,y=mix(p.y,q.y,t),z=mix(p.z,q.z,t)+bias;
            int lo=max(0,int(ceilf(y-half-.5f))),hi=min(ny-1,int(floorf(y+half+.5f)));
            for(int j=lo;j<=hi;j++){
                int k=flip?x*f.w+j:j*f.w+x;
                if(z<f.z[k])continue;
                if(!ready){
                    auto c=tint();c0=c.first;c1=c.second;
                    if(reverse)swap(c0,c1);
                    ready=true;
                }
                V C=mix(c0,c1,t);
                float alpha=opacity*clamp01(half+.5f-abs(y-j));
                f.rgb[k]=mix(f.rgb[k],C,alpha);
                if(alpha>.64f){f.z[k]=z;f.label[k]=part;}
            }
        }
    }
};
inline auto flat(V color){return [=](V,V,float,float){return color;};}
