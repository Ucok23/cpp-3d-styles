#pragma once
#include "optics.hpp"

// Surface nets in joint space. We assign each intersected cell its average
// edge crossing and emit one quad per crossed lattice edge. Intersections use
// signed distances so tissue can bridge adjacent bones without visible seams.
struct TissueNet {
    V start;
    float step;
    int w,h,depth;
    vector<float> shell,scratch;
    TissueNet(V low,V high,float pitch):start(low),step(pitch),
        w(int(ceilf((high.x-low.x)/pitch)+1)),h(int(ceilf((high.y-low.y)/pitch)+1)),
        depth(int(ceilf((high.z-low.z)/pitch)+1)),shell(w*h*depth,177.f),scratch(w*h*depth,177.f){}
    static float blend(float a,float b,float width){
        float k=pos(width-abs(a-b))/width;
        return min(a,b)-k*k*.25f*width;
    }
    template<class F>void inside(V a,V b,F callback){
        V p=(a-start)/step,q=(b-start)/step;
        int x0=max(0,int(floorf(p.x))),x1=min(w-1,int(ceilf(q.x)));
        int y0=max(0,int(floorf(p.y))),y1=min(h-1,int(ceilf(q.y)));
        int z0=max(0,int(floorf(p.z))),z1=min(depth-1,int(ceilf(q.z)));
        for(int k=z0;k<=z1;k++)for(int j=y0;j<=y1;j++){
            int index=(k*h+j)*w+x0;
            V q=start+V(float(x0),float(j),float(k))*step;
            for(int i=x0;i<=x1;i++,index++,q.x+=step)callback(index,q);
        }
    }
    void bone(V a,V b,float ra,float rb){
        V l=b-a;
        float inverse=1.f/max(.0001f,dot(l,l));
        float reach=max(ra,rb)+5.1f;
        V low=V(min(a.x,b.x),min(a.y,b.y),min(a.z,b.z))-V(reach);
        V high=V(max(a.x,b.x),max(a.y,b.y),max(a.z,b.z))+V(reach);
        inside(low,high,[&](int i,V p){
            float u=clamp01(dot(p-a,l)*inverse);
            float phi=length(p-mix(a,b,u))-mix(ra,rb,u);
            scratch[i]=min(scratch[i],phi);
        });
    }
    template<class F>void unite(V low,V high,F width){
        inside(low,high,[&](int i,V p){
            shell[i]=blend(shell[i],scratch[i],width(p));
            scratch[i]=177.f;
        });
    }
    template<class Shader>void emit(Draw& d,Mat H,Shader shade){
        vector<int> index(w*h*depth,-1);
        vector<Vertex> vertices;
        vertices.reserve(63000);
        int delta[3]={1,w,w*h};
        int jump[8]={0,1,w,w+1,w*h,w*h+1,w*h+w,w*h+w+1};
        static constexpr V axis[3]={X,Y,Z};
        auto link=[&](int i,int axis){
            int a=delta[(axis+1)%3],b=delta[(axis+2)%3];
            int i0=index[i],i1=index[i-a],i2=index[i-a-b],i3=index[i-b];
            if(min(min(i0,i1),min(i2,i3))<0)return;
            d.quad(vertices[i0],vertices[i1],vertices[i2],vertices[i3]);
        };
        for(int k=1;k+1<depth;k++)for(int j=1;j+1<h;j++){
            int i=(k*h+j)*w+1;
            for(int x=1;x+1<w;x++,i++){
                float p0=shell[i];if(abs(p0)>step*4.6f)continue;
                int bits=0;
                float f[8];
                for(int mask=0;mask<8;mask++){
                    f[mask]=shell[i+jump[mask]];
                    if(f[mask]<0)bits|=1<<mask;
                }
                if(bits==255||bits==0)continue;
                int count=0;V q{},gradient{0};
                for(int l=0;l<3;l++){
                    int bit=1<<l;
                    for(int a=0;a<8;a++)if((a&bit)==0){
                        float fa=f[a],fb=f[a|bit];
                        gradient+=axis[l]*(fb-fa);
                        if((fa<0)==(fb<0))continue;
                        float u=fa/(fa-fb);
                        q+=V(float(a&1),float((a&2)>>1),float(a>>2))+axis[l]*u;
                        ++count;
                    }
                }
                if(!count)continue;
                V pt=start+(V(float(x),float(j),float(k))+q/float(count))*step;
                V p=H(pt),n=unit(H.dir(gradient));
                index[i]=(int)vertices.size();
                vertices.push_back({d.proj(p),shade(p,n,pt)});
                for(int axis=0;axis<3;axis++)if((p0<0)!=(f[1<<axis]<0))link(i,axis);
            }
        }
    }
};
