#pragma once
#include "garment.h"
#include "motion.h"
#include "hands.h"

// Cloth state lives in the renderer. Each evaluation first advances the
// low-mass sewn panels from rest. A range render integrates the preceding
// steps too, so the cloth at a cut is exactly the same as in a full take.
struct PanelDynamics {
    enum Cut { TEE, TRACK_PANTS };
    Cut cut;
    explicit PanelDynamics(Cut type=TEE):cut(type){}
    static constexpr int level=2;
    static constexpr int substeps=3;
    static constexpr int iterations=4;
    struct Node {
        V x,previous,goal,normal;
        float mobility,attach,inside,outside,slide;
    };
    // The guide handles broad motion. A second degree of freedom
    // carries local buckling out of the surface. In-plane compression
    // can release along an edge by increasing this signed height.
    struct Wave {
        float height=0,velocity=0,seed=0,ease=0;
        float laplacian=0,force=0,weight=0,attenuation=0,compliance=0,limit=0;
    };
    struct Link {
        int i,j;
        float natural,current,compliance,slack,weight;
    };
    struct Volume {
        V origin,axis;
        float length,a,b;
    };
    struct Target {
        vector<V> position,normal;
        array<Volume,6> limbs;
    };
    Garment cage;
    Target previous,goal;
    vector<Node> particle;
    vector<Link> links;
    vector<Wave> relief;
    int warpEdges=0;
    vector<vector<int>> adjacency;
    vector<V> correction;
    array<vector<V>,5> history;
    vector<V> displacement;
    int last=-1;
    static V inertialFrame(const Performance& p) {
        return {.46f*(p.axis.x-490),24.f*(p.rise-.5f),0};
    }
    template<class Design>
    void dress(int frame,Target& target,const Design& design){
        float t=float(frame<0?128:frame);
        Performance p(t,Camera(t));
        if(frame<0){
            // Draft relaxed material with neither shoulder advanced.
            auto& r=p.shoulders;
            p.upperTwist=p.lowerTwist=p.arm=r.turn=r.roll=r.reach=0;
            p.hip={-34,-322,0};p.rise=.5f;p.step=.35f;
            r.pivot={-30,-113,0};
            for(int j=0;j<2;j++){
                float side=j?-1.f:1.f;
                auto& a=r.arms[j];
                a.cap=r.pivot+Z*(side*62);
                a.upper=V{-.21f,-.89f,side*.35f}.unit();
                a.elbow=a.cap+a.upper*108.5f;
                // A little flex at the knee keeps the resting inseam
                // from taking up the full distance to a straight ankle.
                auto& f=p.foot[j];
                f.hip=p.hip+V{-16.f,2.f,31.f*side+7.8f};
                f.knee=f.hip+V{.117f,-1.f,.04f*side}.unit()*FEMUR;
                f.ankle=f.knee+V{-.154f,-1.f,-.11f*side}.unit()*TIBIA;
                f.phase=.102f;

            }
        }
        cage.reset();
        design(cage,p);
        cage.form(level);
        cage.b=cage.control;
        for(const auto& r:cage.levels){
            cage.a.swap(cage.b);
            r.process(cage.a,cage.b);
        }
        cage.computeNormals();
        V root=inertialFrame(p);
        target.position.resize(cage.b.size());
        for(size_t i=0;i<cage.b.size();++i)target.position[i]=root+cage.b[i].p;
        target.normal=cage.normals;
        int j=0;
        if(cut==TEE)for(int arm=0;arm<2;arm++){
            const auto& a=p.shoulders.arms[arm];
            Grasp grasp(p,arm);
            target.limbs[j++]={root+a.cap,a.upper,108.5f,23.36f,20.72f};
            target.limbs[j++]={root+a.elbow,a.fore,(a.wrist-a.elbow).len(),18.6f,12.7f};
            // The knuckles brush the lower side seam on the return swing.
            target.limbs[j++]={root+a.wrist,grasp.palm.u,27.f,11.7f,14.2f};
        }else for(auto a:p.foot){
            target.limbs[j++]={root+a.hip,(a.knee-a.hip).unit(),FEMUR,31.5f,25.2f};
            target.limbs[j++]={root+a.knee,(a.ankle-a.knee).unit(),TIBIA,25.2f,14.6f};
        }
    }
    void draft(const Target& relaxed){
        particle.resize(cage.b.size());links.clear();
        for(size_t i=0;i<cage.b.size();++i) {
            const auto& p=cage.b[i];
            auto& a=particle[i];
            float h=p.warp.y;
            if(cut==TRACK_PANTS){
                // The waistband grips the body. The loose panels below
                // have extra ease behind the knees and along the cuff.
                float yoke=smooth(.015f,.123f,h);
                float back=smooth(.76f,-.46f,p.warp.x);
                float cuff=gauss((h-.815f)*22);
                float calf=gauss((h-.681f)*12);
                float knee=gauss((h-.47f)*11);
                float freedom=yoke*(.48f+.09f*back-.25f*calf-.24f*knee+.27f*knee*back+.12f*cuff);
                freedom*=1-.19f*cuff;
                a.mobility=.021f+.83f*freedom;
                a.attach=.301f-.231f*freedom+.31f*(1-yoke);
                a.inside=.21f+4.7f*freedom;
                a.outside=.39f+9.4f*freedom;
                a.slide=.47f+10.5f*freedom;
                continue;
            }
            float arm=smooth(.001f,.21f,p.panel.z);
            float loose=mix(.31f+.54f*smooth(157,313,h),.12f+.43f*smooth(.23f,.87f,p.panel.z),arm);
            loose*=smooth(83,127,h);
            float neck=smooth(123,79,h)*(1-arm);
            float seam=smooth(316,327,h)*(1-arm);
            a.mobility=.045f+.78f*loose+.14f*arm;
            a.attach=.28f-.219f*loose+.51f*neck+.08f*arm;
            a.inside=.26f+3.8f*loose;
            a.outside=.5f+8.9f*loose+1.2f*seam;
            a.slide=.9f+9.7f*loose+3.2f*seam;
        }
        adjacency.assign(particle.size(),{});
        correction.resize(particle.size());
        auto& adjacent=adjacency;
        relief.assign(particle.size(),{});
        for(size_t i=0;i<cage.b.size();++i){
            const auto& p=cage.b[i];
            auto& h=relief[i];
            V x=relaxed.position[i];
            if(cut==TRACK_PANTS){
                float v=p.warp.y;
                float back=smooth(.58f,-.3f,p.warp.x);
                float crease=gauss((v-.48f)*11);
                float calf=gauss((v-.695f)*13);
                float cushion=smooth(.014f,.131f,v)*smooth(.836f,.817f,v);
                h.attenuation=(.88f-.31f*calf-.34f*crease+.44f*crease*back)*cushion;
                h.ease=.019f+.027f*h.attenuation+.018f*fiber(x*.031f);
                h.seed=.91f*fiber(x*.073f)+.43f*fiber(x*.141f);
                h.compliance=1.003f+.14f*fiber(x*.031f);
                h.limit=.14f+3.4f*h.attenuation;
                continue;
            }
            float arm=smooth(.012f,.26f,p.panel.z);
            float back=smooth(.14f,-.81f,p.warp.x);
            float torso=smooth(88,137,p.warp.y)*smooth(329,303,p.warp.y);
            float free=smooth(.044f,.41f,p.panel.z)*smooth(1.f,.83f,p.panel.z);
            float stretched=smooth(-.16f,.58f,p.warp.x)*gauss((p.warp.y-191)/52);
            h.attenuation=mix(torso*(1-.52f*back-.47f*stretched),.73f*free,arm);
            h.ease=.018f+(.018f+.014f*smooth(165,270,p.warp.y))*h.attenuation;
            h.ease+=.013f*fiber(x*.021f)*h.attenuation;
            h.seed=fiber(x*.073f)+.31f*fiber(x*.138f);
            h.compliance=.97f+.11f*fiber(x*.023f);
            h.limit=.16f+3.05f*h.attenuation;
        }
        auto add=[&](int i,int j,float compliance,float extra,float weight){
            float d=(relaxed.position[i]-relaxed.position[j]).len();
            if(d<.13f||d>38)return;
            float ease=(particle[i].mobility+particle[j].mobility)*.5f;
            float looseness=fiber((relaxed.position[i]+relaxed.position[j])*.011f);
            ease*=.57f+.42f*looseness;
            links.push_back({i,j,d,d,compliance,extra*ease,weight});
        };
        for(auto f:cage.quads){
            for(int k=0;k<4;k++){
                int a=f[k],b=f[(k+1)%4];
                auto& adj=adjacent[a];
                if(std::find(adj.begin(),adj.end(),b)!=adj.end())continue;
                adjacent[a].push_back(b);adjacent[b].push_back(a);
                // Slight reserve in the horizontal weft. The vertical
                // warp bears most of the weight of the hanging shirt.
                float v=fabsf(cage.b[a].warp.y-cage.b[b].warp.y);
                if(cut==TRACK_PANTS)v*=289.f;
                add(a,b,.035f,mix(.066f,.032f,smooth(.4f,2.8f,v)),.69f);
            }
        }
        warpEdges=int(links.size());
        for(auto f:cage.quads){
            add(f[0],f[2],.52f,.018f,.47f);
            add(f[1],f[3],.52f,.018f,.47f);
        }
        // A second ring of softer stretch links resists sharp buckling.
        for(size_t i=0;i<adjacent.size();++i){
            auto& ring=adjacent[i];
            for(size_t a=0;a<ring.size();a++)for(size_t b=a+1;b<ring.size();b++){
                V u=(relaxed.position[ring[a]]-relaxed.position[i]).unit();
                V v=(relaxed.position[ring[b]]-relaxed.position[i]).unit();
                if(u.dot(v)<-.55f)add(ring[a],ring[b],.32f,.004f,.32f);
            }
        }
    }
    void buckle(float time) {
        // Resist curvature changes, not slopes. Compression favours
        // displacement orthogonal to the principal contraction, and
        // tension along a seam stretches the same fold lengthwise.
        for(auto& a:relief)a.laplacian=a.weight=a.force=0;
        for(int k=0;k<warpEdges;k++){
            const auto& e=links[k];
            auto& a=relief[e.i];auto& b=relief[e.j];
            float dh=b.height-a.height;
            float length2=(particle[e.i].x-particle[e.j].x).sqr();
            float length=sqrtf(length2+dh*dh);
            float spacing=e.natural;
            float amount=smooth(.91f,2.21f,spacing);
            float target=e.natural*(1+.5f*(a.ease+b.ease)+e.slack);
            float strain=clamp((length-target)/target,-.20f,.19f);
            float inplane=clamp(6.38f*strain,-1.11f,1.05f);
            float weight=amount*clamp(4.64f/spacing,.56f,1.94f);
            float impulse=weight*inplane*dh;
            a.force+=impulse;b.force-=impulse;
            a.weight+=weight;b.weight+=weight;
            a.laplacian+=dh*weight;b.laplacian-=dh*weight;
        }
        for(auto& a:relief){
            float w=1/max(1.f,a.weight);
            a.laplacian*=w;a.force*=w;
        }
        for(int k=0;k<warpEdges;k++){
            const auto& e=links[k];
            auto& a=relief[e.i];auto& b=relief[e.j];
            float weight=smooth(.91f,2.21f,e.natural)*clamp(4.64f/e.natural,.56f,1.94f);
            float bend=.625f*weight*(b.laplacian-a.laplacian);
            a.force-=bend/max(1.f,a.weight);
            b.force+=bend/max(1.f,b.weight);
        }
        for(size_t i=0;i<relief.size();++i){
            auto& a=relief[i];const auto& p=particle[i];
            float w=a.attenuation;
            float drive=clamp((p.x-p.goal).dot(p.normal),-1.74f,1.74f);
            float rest=.147f*a.seed+.17f*drive;
            float elastic=a.force*a.compliance-(.038f+.19f*(1-w))*a.height;
            a.velocity=.831f*a.velocity+.78f*(elastic+.13f*rest*w);
            float next=a.height+a.velocity;
            a.height=clamp(next,-a.limit,a.limit);
            if(a.height!=next)a.velocity=0;
        }
    }
    void pin(Node& a)const{
        V shift=a.x-a.goal;
        float d=a.normal.dot(shift);
        V tangential=shift-a.normal*d;
        float max2=a.slide*a.slide;
        if(tangential.sqr()>max2)tangential=tangential.unit()*a.slide;
        a.x=a.goal+tangential+a.normal*clamp(d,-a.inside,a.outside);
    }
    void step(float time,float t) {
        const float g=3740.f/sq(30.f*substeps);
        const V air{-.092f+.031f*wave(time*.097f),-g,.017f*wave(time*.051f)};
        for(size_t i=0;i<particle.size();++i){
            auto& p=particle[i];
            V x=p.x;
            p.goal=mix(previous.position[i],goal.position[i],t);
            p.normal=mix(previous.normal[i],goal.normal[i],t).unit();
            V speed=(x-p.previous)*(.77f+.11f*p.mobility);
            float flow=air.dot(p.normal);
            p.x=x+speed+air*p.mobility+p.normal*(.17f*flow*p.mobility);
            p.x=mix(p.x,p.goal,p.attach);
            p.previous=x;
            pin(p);
        }
        for(auto& e:links){
            float length=(particle[e.i].goal-particle[e.j].goal).len();
            float m=clamp(e.natural,length*.89f,length*1.115f);
            e.current=mix(length,m,e.weight)+length*e.slack;
        }
        // Position based distance, shear and bending constraints. Reverse
        // the sweep on alternate iterations to avoid bias along the seam.
        for(int pass=0;pass<iterations;++pass){
            for(size_t k=0;k<links.size();++k){
                auto& e=links[pass&1?links.size()-k-1:k];
                auto& a=particle[e.i];auto& b=particle[e.j];
                V d=b.x-a.x;
                float length=sqrtf(d.sqr()+1.e-7f);
                float lambda=(length-e.current)/(length*(a.mobility+b.mobility+e.compliance));
                V step=d*lambda;
                a.x=a.x+step*a.mobility;b.x=b.x-step*b.mobility;
            }
            // Smooth residual curvature relative to the anatomical
            // guide. This resists the short alternating buckle which a
            // regular grid of stretch-only links would develop.
            for(size_t i=0;i<particle.size();++i)
                correction[i]=particle[i].x-particle[i].goal;
            for(size_t i=0;i<particle.size();++i){
                auto& a=particle[i];
                const auto& near=adjacency[i];
                if(!near.empty()){
                    V mean{};
                    for(int j:near)mean=mean+correction[j];
                    V offset=mean/float(near.size())-correction[i];
                    a.x=a.x+offset*.37f;
                }
                pin(a);
            }
        }
        // The sleeve rides outside the biceps, while the side of the
        // shirt tucks behind the forearm as it brushes the rib cage.
        // For the trousers either thigh may displace the inseam.
        for(int j=0;j<(cut==TEE?6:4);j++){
            auto a=previous.limbs[j];auto b=goal.limbs[j];
            V o=mix(a.origin,b.origin,t),d=mix(a.axis,b.axis,t).unit();
            for(size_t i=0;i<particle.size();i++){
                auto& p=particle[i];
                if(fabsf(p.goal.z-o.z)>62)continue;
                V r=p.x-o;
                float f=clamp(r.dot(d),0.f,a.length);
                float radius=mix(a.a,a.b,f/a.length);
                V cr=r-d*f;
                if(cr.sqr()>=sq(radius+.55f))continue;
                V normal=cr.unit();
                p.x=p.x+normal*((radius+.55f)-cr.len());
                pin(p);
            }
        }
        buckle(time);
    }
    // Bending a woven panel back across itself is much harder than
    // buckling it. Constrain the signed area of the two diagonals in
    // the tangent plane of the anatomical guide before subdivision.
    void keepOrientation(vector<V>& shift){
        for(int pass=0;pass<7;pass++){
            int changed=0;
            for(size_t i=0;i<cage.quads.size();++i){
                auto q=cage.quads[(pass&1)?cage.quads.size()-i-1:i];
                V u=goal.position[q[2]]-goal.position[q[0]];
                V v=goal.position[q[3]]-goal.position[q[1]];
                V n=u.cross(v);
                float area2=n.sqr();
                if(area2<.012f)continue;
                u=u+shift[q[2]]-shift[q[0]];
                v=v+shift[q[3]]-shift[q[1]];
                V r=u.cross(v);
                float signedArea=n.dot(r);
                float correction=clamp(signedArea,.47f*area2,1.82f*area2)-signedArea;
                if(correction==0&&r.sqr()<5.2f*area2)continue;
                if(!correction){
                    n=r;
                    correction=sqrtf(5.2f*area2*r.sqr())-r.sqr();
                }
                V a=v.cross(n),b=n.cross(u);
                float step=.47f*correction/(a.sqr()+b.sqr()+1e-6f);
                float bound=.28f*sqrtf(area2/(r.sqr()+1.e-6f));
                float limit=1.f/(1.f+fabsf(step)*bound);
                a=a*(step*limit);b=b*(step*limit);
                shift[q[2]]=shift[q[2]]+a;shift[q[0]]=shift[q[0]]-a;
                shift[q[3]]=shift[q[3]]+b;shift[q[1]]=shift[q[1]]-b;
                changed++;
            }
            if(!changed)break;
        }
    }
    void capture(int frame){
        auto& state=history[frame%5];
        state.resize(particle.size());
        for(size_t i=0;i<particle.size();++i){
            float h=relief[i].height*relief[i].attenuation;
            state[i]=particle[i].x-goal.position[i]+particle[i].normal*h;
        }
        keepOrientation(state);
        last=frame;
    }
    template<class Design>
    const vector<V>& sample(float time,const Design& design){
        int i=clamp(int(time),0,598);
        if(last<0||last-i>3){
            dress(-1,goal,design);
            draft(goal);
            dress(0,goal,design);
            previous=goal;
            for(size_t k=0;k<particle.size();k++)
                particle[k].previous=particle[k].x=goal.position[k];
            for(int j=0;j<18;j++)step(0,1.f);
            capture(0);
        }
        int to=min(i+2,598);
        while(last<to){
            std::swap(previous,goal);
            dress(last+1,goal,design);
            for(int j=1;j<=substeps;++j){
                float sub=j/float(substeps);
                step(last+sub,sub);
            }
            capture(last+1);
        }
        // Integrate the lag of the lining through the rapid change
        // from heel strike to loaded knee. The current physical pose
        // remains the guide for the entire coat of moving fabric.
        auto& a=history[max(0,i-1)%5];auto& b=history[i%5];
        auto& c=history[min(598,i+1)%5];auto& d=history[to%5];
        displacement.resize(a.size());
        float t=time-i,u=1-t;
        float A=u*u*u/6,D=t*t*t/6,B=2.f/3.f-t*t+.5f*t*t*t,C=1-A-B-D;
        float mass=cut==TEE?.59f:.92f;
        for(size_t j=0;j<a.size();++j){
            V filtered=a[j]*A+b[j]*B+c[j]*C+d[j]*D;
            displacement[j]=mix(mix(b[j],c[j],t),filtered,mass);
        }
        return displacement;
    }
};
