#pragma once
#include "studio.h"
#include <map>

// A sewn garment is a cage of quad panels. The cuff, hem and collar are
// open boundaries. Every other edge is shared, including the underarms.
// Catmull-Clark refinement carries warp, weft and panel coordinates through
// the mesh so that stretch folds move with the cloth.
struct Thread {
    V p,warp{},panel{};
    float seam=0,drape=0;
    Thread operator+(const Thread& b)const{
        return {p+b.p,warp+b.warp,panel+b.panel,seam+b.seam};
    }
    Thread operator*(float r)const{return {p*r,warp*r,panel*r,seam*r};}
};
struct Garment {
    using Quad=array<int,4>;
    struct Edge { int a,b,left,right; };
    struct Node {
        vector<int> near,faces;
        int borderA=-1,borderB=-1;
        void add(int k){if(borderA<0)borderA=k;else borderB=k;}
    };
    struct Refine {
        vector<Node> v;
        vector<Edge> e;
        vector<Quad> f;
        Refine(int vertices,vector<Quad> base):v(vertices),f(std::move(base)){
            std::map<std::pair<int,int>,int> id;
            for(int j=0;j<int(f.size());++j){
                auto q=f[j];
                for(int i=0;i<4;i++){
                    int a=q[i],b=q[(i+1)&3];
                    v[a].faces.push_back(j);
                    auto key=std::minmax(a,b);
                    auto it=id.emplace(key,int(e.size()));
                    if(it.second) {
                        e.push_back({a,b,j,-1});
                        v[a].near.push_back(b); v[b].near.push_back(a);
                    } else e[it.first->second].right=j;
                }
            }
            for(auto r:e)if(r.right<0){v[r.a].add(r.b);v[r.b].add(r.a);}
        }
        vector<Quad> split()const{
            int centroid=int(v.size()),edges=centroid+int(f.size());
            std::map<std::pair<int,int>,int> id;
            for(int i=0;i<int(e.size());++i)id[std::minmax(e[i].a,e[i].b)]=edges+i;
            vector<Quad> out;out.reserve(f.size()*4);
            for(int j=0;j<int(f.size());++j){
                auto q=f[j];int k[4];
                for(int i=0;i<4;++i)k[i]=id[std::minmax(q[i],q[(i+1)&3])];
                for(int i=0;i<4;++i)out.push_back({q[i],k[i],centroid+j,k[(i+3)&3]});
            }
            return out;
        }
        int count()const{return int(f.size()+v.size()+e.size());}
        void process(const vector<Thread>& in,vector<Thread>& out)const{
            out.resize(count());
            auto centers=out.data()+v.size();
            for(int j=0;j<int(f.size());++j){
                auto q=f[j];centers[j]=(in[q[0]]+in[q[1]]+in[q[2]]+in[q[3]])*.25f;
            }
            for(int j=0;j<int(e.size());++j){
                auto r=e[j];auto mid=in[r.a]+in[r.b];
                centers[f.size()+j]=r.right<0?mid*.5f:(mid+centers[r.left]+centers[r.right])*.25f;
            }
            for(int j=0;j<int(v.size());++j){
                auto& a=v[j];float n=float(a.near.size());
                if(n==0)out[j]=in[j];
                else if(a.borderB>=0)
                    out[j]=in[j]*.75f+(in[a.borderA]+in[a.borderB])*.125f;
                else{
                    Thread sum{};
                    for(int i:a.near)sum=sum+in[i];
                    for(int i:a.faces)sum=sum+centers[i];
                    out[j]=sum*(1/(n*n))+in[j]*(1-2/n);
                }
            }
        }
    };
    vector<Refine> levels;
    vector<Quad> quads;
    vector<Thread> control,a,b;
    vector<V> normals;
    void reset(){control.clear();}
    int stitch(Thread p){control.push_back(p);return int(control.size()-1);}
    void panel(int a,int b,int c,int d,bool reverse=false){
        if(levels.empty())quads.push_back(reverse?Quad{a,d,c,b}:Quad{a,b,c,d});
    }
    void form(int depth=2){
        if(!levels.empty())return;
        int count=int(control.size());
        for(int j=0;j<depth;j++){
            auto& r=levels.emplace_back(count,std::move(quads));
            quads=r.split();count=r.count();
        }
    }
    void computeNormals(){
        normals.assign(b.size(),V{});
        for(auto q:quads){
            V n=(b[q[2]].p-b[q[0]].p).cross(b[q[3]].p-b[q[1]].p);
            for(int j:q)normals[j]=normals[j]+n;
        }
        for(auto& v:normals)v=v.unit();
    }
    template<class F>void cut(Scene& s,Finish finish,F displace,int depth=2,const vector<V>* deformation=nullptr){
        form(depth);
        b=control;
        for(const auto& r:levels){
            a.swap(b);r.process(a,b);
            if(deformation&&b.size()==deformation->size()){
                for(size_t k=0;k<b.size();++k)b[k].p=b[k].p+(*deformation)[k];
            }
        }
        computeNormals();
        if(deformation){
            // Local curvature controls the amount of light reaching
            // the nap at the bottom of a small fold.
            for(auto q:quads)for(int j=0;j<4;j++){
                int k=q[j],l=q[(j+1)%4];
                V edge=(b[l].p-b[k].p).unit();
                b[k].drape+=normals[k].dot(edge)*.5f;
                b[l].drape-=normals[l].dot(edge)*.5f;
            }
        }
        int start=int(s.vertex.size());
        for(int i=0;i<int(b.size());i++){
            float tone=displace(b[i],normals[i]);
            s.vertex.push_back({b[i].p,{},tone,finish});
        }
        computeNormals();
        for(int i=0;i<int(b.size());i++)s.vertex[start+i].n=normals[i];
        for(auto q:quads){
            s.face.push_back({start+q[0],start+q[1],start+q[2]});
            s.face.push_back({start+q[2],start+q[3],start+q[0]});
        }
    }
};
