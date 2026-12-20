#pragma once

// CPU visibility and local transport. The acceleration structure contains
// the actual triangle surfaces of the athlete and equipment, including
// the insides of the cuffs and the space between the fingers.
struct ScalarTransport {
    struct Ray {
        V o,d,inv;
        explicit Ray(V p,V l):o(p),d(l) {
            auto reciprocal=[](float v){return 1.f/(fabsf(v)>.0000001f?v:copysignf(.0000001f,v));};
            inv={reciprocal(l.x),reciprocal(l.y),reciprocal(l.z)};
        }
    };
    static V lower(V a,V b){return{min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
    static V upper(V a,V b){return{max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
    static float axis(V a,int i){return i==0?a.x:i==1?a.y:a.z;}
    struct Box {
        V lo{1e9f,1e9f,1e9f},hi{-1e9f,-1e9f,-1e9f};
        void add(V p){lo=lower(lo,p);hi=upper(hi,p);}
        void expand(const Box& q){lo=lower(q.lo,lo);hi=upper(q.hi,hi);}
        int longest()const{
            V e=hi-lo;
            return e.x>e.y?(e.x>e.z?0:2):(e.y>e.z?1:2);
        }
        bool test(const Ray& r,float limit)const{
            V p=lo-r.o,q=hi-r.o;
            float x=p.x*r.inv.x,a=q.x*r.inv.x;
            float y=p.y*r.inv.y,b=q.y*r.inv.y;
            float z=p.z*r.inv.z,c=q.z*r.inv.z;
            float near=max(0.f,max(min(x,a),max(min(y,b),min(z,c))));
            float far=min(limit,min(max(x,a),min(max(y,b),max(z,c))));
            return near<=far;
        }
    };
    struct Node {
        Box box;
        int base=0,size=0,dir=0;
    };
    struct Triangle {
        V a,e,f,n;
        int index;
    };
    struct Item {
        Box box;V center;int index;
    };
    struct Hit {
        float distance,u,v;
        int face;
        explicit Hit(float d):distance(d),u(0),v(0),face(-1){}
    };
    vector<Item> item;
    vector<Node> hierarchy;
    vector<Triangle> triangle;
    const Scene* scene=nullptr;
    ScalarTransport(){
        item.reserve(524000);hierarchy.reserve(275000);triangle.reserve(524000);
    }
    void split(int k,int lo,int hi,int depth){
        // Midpoint split over primitive centres. A new partition is
        // constructed at the centre of every shutter interval.
        Box total,centres;
        for(int i=lo;i<hi;i++){
            total.expand(item[i].box);
            centres.add(item[i].center);
        }
        hierarchy[k].box=total;
        int count=hi-lo;
        if(count<=7||depth>=41){
            hierarchy[k].base=lo;hierarchy[k].size=count;
            return;
        }
        int dim=centres.longest();
        float plane=.5f*axis(centres.lo+centres.hi,dim);
        auto m=std::partition(item.begin()+lo,item.begin()+hi,[=](const Item& v){return axis(v.center,dim)<plane;});
        int mid=int(m-item.begin());
        if(mid==lo||mid==hi)mid=(lo+hi)>>1;
        int l=int(hierarchy.size());
        hierarchy[k].base=l;hierarchy[k].dir=dim;
        hierarchy.emplace_back();hierarchy.emplace_back();
        split(l,lo,mid,depth+1);
        split(l+1,mid,hi,depth+1);
    }
    // During a finite exposure the topology stays constant. Update
    // every triangle and refit bounds from the leaves to the root.
    // Primary visibility and the full light transport are evaluated
    // again at each shutter time, including any new occluders.
    void refit(const Scene& s) {
        for(auto& tr:triangle){
            auto f=s.face[tr.index];
            tr.a=s.vertex[f.a].p;
            tr.e=s.vertex[f.b].p-tr.a;
            tr.f=s.vertex[f.c].p-tr.a;
            tr.n=tr.e.cross(tr.f);
        }
        for(int i=int(hierarchy.size())-1;i>=0;i--){
            Node& n=hierarchy[i];
            if(!n.size){
                n.box=hierarchy[n.base].box;
                n.box.expand(hierarchy[n.base+1].box);
            }else{
                Box b;
                for(int j=0;j<n.size;j++){
                    auto f=s.face[triangle[n.base+j].index];
                    b.add(s.vertex[f.a].p);
                    b.add(s.vertex[f.b].p);
                    b.add(s.vertex[f.c].p);
                }
                n.box=b;
            }
        }
    }
    void build(const Scene& s,bool partition=true) {
        scene=&s;
        if(!partition&&triangle.size()==s.face.size()&&!hierarchy.empty()){
            refit(s);return;
        }
        item.clear();
        for(int i=0;i<int(s.face.size());++i) {
            auto f=s.face[i];
            V a=s.vertex[f.a].p,b=s.vertex[f.b].p,c=s.vertex[f.c].p;
            Box box;box.add(a);box.add(b);box.add(c);
            item.push_back({box,(a+b+c)*(1/3.f),i});
        }
        hierarchy.clear();hierarchy.emplace_back();
        split(0,0,int(item.size()),0);
        triangle.resize(item.size());
        for(size_t i=0;i<item.size();i++){
            int j=item[i].index;auto f=s.face[j];
            V a=s.vertex[f.a].p,e=s.vertex[f.b].p-a,v=s.vertex[f.c].p-a;
            triangle[i]={a,e,v,e.cross(v),j};
        }
    }
    template<bool any>bool intersectTriangles(const Node& b,const Ray& r,Hit& hit)const{
        int end=b.base+b.size;
        for(int j=b.base;j<end;j++){
            const Triangle& tr=triangle[j];
            V delta=r.o-tr.a;
            float det=-tr.n.dot(r.d);
            if(fabsf(det)<1e-9f)continue;
            float inv=1/det;
            float z=delta.dot(tr.n)*inv;
            if(z<=.012f||z>=hit.distance)continue;
            V w=delta.cross(r.d);
            float u=w.dot(tr.f)*inv;
            if(u<0||u>1)continue;
            float v=-w.dot(tr.e)*inv;
            if(v<0||v+u>1)continue;
            if constexpr(any)return true;
            hit.distance=z;hit.u=u;hit.v=v;hit.face=tr.index;
        }
        return false;
    }
    template<bool any>bool cast(const Ray& r,Hit& hit)const{
        int stack[48],n=1;stack[0]=0;
        while(n){
            const Node& b=hierarchy[stack[--n]];
            if(!b.box.test(r,hit.distance))continue;
            if(!b.size){
                bool backwards=axis(r.d,b.dir)<0;
                stack[n++]=b.base+!backwards;
                stack[n++]=b.base+backwards;
                continue;
            }
            if(intersectTriangles<any>(b,r,hit))return true;
        }
        return hit.face>=0;
    }
    bool clear(V p,V d,float limit)const {
        Hit hit(limit);
        return !cast<true>(Ray(p,d),hit);
    }
    Vertex sample(int index,float u,float v)const{
        auto f=scene->face[index];
        const auto& a=scene->vertex[f.a];const auto& b=scene->vertex[f.b];const auto& c=scene->vertex[f.c];
        V point=a.p+(b.p-a.p)*u+(c.p-a.p)*v;
        V normal=a.n+(b.n-a.n)*u+(c.n-a.n)*v;
        float tone=a.tone+(b.tone-a.tone)*u+(c.tone-a.tone)*v;
        return{point,normal.unit(),tone,a.finish};
    }
};

// On Clang the four grandchildren of a volume can be intersected
// together. Keep the same near-to-far ordering and triangle test as the
// portable path. All other compilers use scalar bounds.
#if defined(__clang__) && defined(__has_builtin)
# if __has_builtin(__builtin_elementwise_min) && __has_builtin(__builtin_elementwise_max)
#  define TREADMILL_WIDE_BOXES
# endif
#endif
#if defined(TREADMILL_WIDE_BOXES)
struct Transport:ScalarTransport {
    using F4=float __attribute__((ext_vector_type(4)));
    struct Align {
        F4 lx,ly,lz,hx,hy,hz;
        int child[4];
        uint8_t order[8],active;
        unsigned test(const Ray& r,float stop)const{
            F4 ax=(lx-r.o.x)*r.inv.x, bx=(hx-r.o.x)*r.inv.x;
            F4 ay=(ly-r.o.y)*r.inv.y, by=(hy-r.o.y)*r.inv.y;
            F4 az=(lz-r.o.z)*r.inv.z, bz=(hz-r.o.z)*r.inv.z;
            auto least=[](F4 a,F4 b){return __builtin_elementwise_min(a,b);};
            auto most=[](F4 a,F4 b){return __builtin_elementwise_max(a,b);};
            F4 close=most(most(least(ax,bx),least(ay,by)),most(least(az,bz),F4(0)));
            F4 far=least(least(most(ax,bx),most(ay,by)),least(most(az,bz),F4(stop)));
            auto ok=close<=far;
            return ((ok[0]&1)|(ok[1]&2)|(ok[2]&4)|(ok[3]&8))&active;
        }
    };
    vector<Align> wide;
    vector<array<int,4>> lanes;
    int pack(int parent){
        const auto node=hierarchy[parent];
        if(node.size)return -parent-1;
        int index=int(wide.size());
        wide.emplace_back();lanes.emplace_back();
        Align q{};
        int directions[2];
        array<int,4> slot{};
        for(int i=0;i<2;++i){
            int first=node.base+i;
            const Node& subtree=hierarchy[first];
            directions[i]=subtree.dir;
            for(int j=0;j<(subtree.size?1:2);++j){
                int lane=2*i+j;
                slot[lane]=subtree.size?first:subtree.base+j;
                q.child[lane]=pack(slot[lane]);q.active|=1<<lane;
            }
        }
        for(int signs=0;signs<8;++signs){
            int far=1-((signs>>node.dir)&1);
            int near=1-far;
            int a=2*far+1-((signs>>directions[far])&1);
            int b=2*near+1-((signs>>directions[near])&1);
            q.order[signs]=a|((a^1)<<2)|(b<<4)|((b^1)<<6);
        }
        lanes[index]=slot;wide[index]=q;
        return index;
    }
    void collect(bool redo=true){
        if(redo){
            wide.reserve(120000);lanes.reserve(120000);
            wide.clear();lanes.clear();pack(0);
        }
        for(int i=0;i<int(wide.size());i++){
            auto& q=wide[i];
            F4 lx,ly,lz,hx,hy,hz;
            for(int lane=0;lane<4;lane++){
                auto b=hierarchy[lanes[i][lane]].box;
                lx[lane]=b.lo.x;ly[lane]=b.lo.y;lz[lane]=b.lo.z;
                hx[lane]=b.hi.x;hy[lane]=b.hi.y;hz[lane]=b.hi.z;
            }
            q.lx=lx;q.ly=ly;q.lz=lz;q.hx=hx;q.hy=hy;q.hz=hz;
        }
    }
    void build(const Scene& s,bool partition=true) {
        bool rebuilt=partition||triangle.size()!=s.face.size()||hierarchy.empty();
        ScalarTransport::build(s,rebuilt);
        collect(rebuilt);
    }
    bool clear(V p,V d,float limit)const {
        Hit hit(limit);
        return !cast<true>(Ray(p,d),hit);
    }
    template<bool any>bool cast(const Ray& r,Hit& hit)const{
        int stack[72],n=1;stack[0]=0;
        int signs=(r.d.x<0)|((r.d.y<0)<<1)|((r.d.z<0)<<2);
        if(wide.empty())return ScalarTransport::cast<any>(r,hit);
        while(n){
            int id=stack[--n];
            if(id>=0){
                const auto& q=wide[id];
                unsigned mask=q.test(r,hit.distance);
                if(!mask)continue;
                int pattern=q.order[signs];
                for(int k=0;k<4;k++){
                    int digit=(pattern>>(2*k))&3;
                    stack[n]=q.child[digit];
                    n+=(mask>>digit)&1;
                }
                continue;
            }
            const Node& b=hierarchy[-id-1];
            if(intersectTriangles<any>(b,r,hit))return true;
        }
        return hit.face>=0;
    }
};
#else
using Transport=ScalarTransport;
#endif
