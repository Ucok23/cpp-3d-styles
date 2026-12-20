#pragma once
#include "ground.hpp"
// Lenses of schist and granite intrude through the cut. Neighbouring
// fragments share a strike and dip but split at different joint angles.
struct Talus {
    struct Face {V a,b,c;V ua,ub,uc;int tag;};
    struct Seam {V center;float radius,s;int start,count;};
    vector<Face> faces;
    vector<Seam> pieces;
    void split(RNG& r,float x,float s,float length,float width,float thickness,float strike,int tag,float ridge=0){
        V root=surface(x,s);
        V along=unit(surface(x,s+.28f)-surface(x,s-.28f));
        V away=unit(surface(x+.24f,s)-surface(x-.24f,s));
        V up=unit(cross(along,away));
        V tangent=unit(along*cosf(strike)+away*sinf(strike));
        V edge=unit(cross(up,tangent));
        V normal=unit(up+edge*r(-.19f,.21f)+tangent*r(-.17f,.18f));
        V pos=root+normal*(ridge-.22f*thickness);
        V light=road.basis(s).world(sunlight(s));
        V axis=road.right(s),trend=road.slope(s);
        SunSpace::Stem proj(s);
        int start=int(faces.size());
        auto facet=[&](V a,V b,V c,V outward){
            V n=unit(cross(b-a,c-a));
            if(dot(n,outward)<0)n=-n;
            float level=dot(n,light);
            auto uv=[&](V p){return V{x+dot(p-root,axis),s+dot(p-root,trend),level};};
            faces.push_back({a,b,c,uv(a),uv(b),uv(c),tag});
            sunSpace.triangle(proj.point(a),proj.point(b),proj.point(c));
        };
        constexpr int cap=13;
        int count=8+r.i(cap-7);
        V top[cap],shoulder[cap],base[cap];
        float cut=r(.57f,.94f),sweep=r(-.29f,.36f);
        float pivot=r(.11f,.63f);
        V peak=pos+tangent*(length*r(-.35f,.35f))+edge*(width*r(-.35f,.35f))+normal*(thickness*r(.93f,1.26f));
        for(int i=0;i<count;i++){
            float angle=tau*(i+r(-.22f,.22f))/count;
            float u=cosf(angle),v=sinf(angle);
            float growth=r(.86f,1.14f);
            u=copysignf(powf(fabsf(u),.63f),u)*growth;
            v=copysignf(powf(fabsf(v),.67f),v)*growth;
            V rim=tangent*(length*(u+.11f*v))+edge*(width*(v+u*sweep));
            base[i]=pos+rim*r(.67f,1.21f)-normal*(thickness*r(.69f,1.21f));
            shoulder[i]=pos+rim+normal*(thickness*(pivot+r(-.21f,.16f)));
            top[i]=pos+rim*(cut+r(-.15f,.13f))+normal*(thickness*(.84f+r(-.12f,.099f)));
        }
        for(int k=0;k<count;k++){
            int j=(k+1)%count;
            V face=(shoulder[k]+shoulder[j])*.5f-pos;
            facet(peak,top[k],top[j],normal);
            facet(top[k],top[j],shoulder[j],face);
            facet(top[k],shoulder[j],shoulder[k],face);
            facet(shoulder[k],shoulder[j],base[k],face);
            facet(shoulder[j],base[k],base[j],face);
            facet(pos-normal*thickness,base[k],base[j],-normal);
        }
        pieces.push_back({pos,2.06f*(max(length,width)+thickness),s,start,int(faces.size())-start});
    }
    // A tilted outcrop with abraded edges. The crown follows the fold,
    // chipped at its long leading edge. Broken wedges split off along the
    // exposed joints. Project the full relief into the common light atlas.
    void ledge(RNG& rng,float x0,float s0,float length,float breadth,
               float shear,float relief,int kind,int seed){
        int nu=max(6,int(length*4.9f)),nv=max(8,int(breadth*7.1f));
        float tilt=rng(-.71f,.51f),chip=rng(.086f,.21f),bow=rng(-.54f,.63f);
        float drift=rng(-.53f,.47f);
        float phase=rng(0,190);
        struct Point { V p,uv,sun; };
        vector<Point> a(nv+1),b(nv+1);
        int start=int(faces.size());V average;
        auto stamp=[](Point a,Point b,Point c,int k,vector<Face>& faces){
            V n=unit(cross(b.p-a.p,c.p-a.p));
            V sun=road.basis(a.uv.y).world(sunlight(a.uv.y));
            float diffuse=dot(n,sun);
            a.uv.z=b.uv.z=c.uv.z=diffuse;
            faces.push_back({a.p,b.p,c.p,a.uv,b.uv,c.uv,k});
            sunSpace.triangle(a.sun,b.sun,c.sun);
        };
        for(int i=0;i<=nu;i++){
            float u=float(i)/nu;
            float x=x0+u*length;
            float course=s0+length*u*shear+bow*u*(1.f-u)*4.f;
            float fracture=noise(x*.91f,phase)+.46f*noise(x*3.21f,seed+171);
            float lower=noise(x*.36f,seed)*.41f+fracture*.13f;
            float upper=noise(x*.51f,seed+9)*.29f+noise(x*1.06f,seed+51)*.19f;
            float width=breadth*(.77f+.33f*sinf(pi*u)+.17f*noise(x*.16f,seed+42));
            for(int j=0;j<=nv;j++){
                float v=float(j)/nv;
                float d=length*u+tilt*v+chip*noise(v*7.41f,u*5.16f+seed);
                float y=width*(v-.5f)+mix(lower,upper,v);
                float s=course+y+drift*noise(.13f*d,3.56f*v+phase);
                float p=x0+d;
                float bed=frac(y*1.86f+.081f*d+.47f*fracture);
                float broken=step(.016f,.126f,bed)-bed;
                float rill=fracture*.039f+.073f*noise(d*.31f,v*5.3f+seed);
                float cover=step(.01f,.131f,v+rill)*step(1.0f,.92f,v+rill*.78f)
                           *step(.002f,.096f,u-.029f*fracture)*step(1.f,.89f,u-.046f*upper);
                float under=step(.056f,.001f,u)+step(.937f,1.f,u)+step(.084f,.0f,v)+step(.912f,1.f,v);
                float h=height(p,s);
                float crown=relief*(.67f+.49f*noise(d*.19f,v*.82f+phase)+.16f*broken+.062f*fracture);
                crown+=.043f*noise(x*1.43f,s*3.73f)+.111f*noise(d*.49f,s*1.57f);
                h+=cover*crown-.21f*under-.059f;
                V world=road.point(p,s,h);
                b[j]={world,{p,s,0},SunSpace::Projection(s).at(p,s,h)};
                average+=world;
                if(i&&j){
                    stamp(a[j-1],a[j],b[j],kind,faces);
                    stamp(b[j],b[j-1],a[j-1],kind,faces);
                }
            }
            a.swap(b);
        }
        V center=average/float((nu+1)*(nv+1));
        pieces.push_back({center,length*1.09f+breadth*1.41f,s0,start,int(faces.size())-start});
        int count=int(length*.71f);
        for(int k=0;k<count;k++){
            float d=rng(.079f,.981f),x=x0+length*d;
            float z=s0+length*d*shear+bow*d*(1.f-d)*4.f-breadth*rng(.39f,.69f);
            float size=rng(.17f,1.08f)*step(.04f,.28f,d);
            if(size<.046f)continue;
            split(rng,x,z,size*.76f,size*rng(.16f,.37f),size*rng(.053f,.19f),
                pi*.5f-shear+rng(-.14f,.12f),kind,.06f);
        }
    }
    Talus(){
        RNG slabs(578602);
        ledge(slabs,3.41f,171.26f,13.74f,3.63f,-.293f,.53f,SCHIST,41);
        ledge(slabs,5.26f,182.38f,11.36f,6.58f,-.34f,.49f,GRANITE,64);
        ledge(slabs,3.65f,192.49f,14.69f,3.86f,-.31f,.71f,SCHIST,13);
        ledge(slabs,3.74f,199.47f,8.94f,2.16f,-.25f,.37f,GRANITE,94);
        ledge(slabs,4.18f,203.03f,16.8f,3.98f,-.24f,.47f,SCHIST,121);
        ledge(slabs,3.96f,212.54f,17.81f,4.1f,-.17f,.36f,RUST,262);
        ledge(slabs,6.83f,224.75f,14.2f,5.58f,-.03f,.49f,GRANITE,32);
        ledge(slabs,8.94f,232.44f,10.36f,5.23f,.11f,.33f,RUST,25);
        ledge(slabs,4.43f,249.61f,15.73f,3.3f,-.273f,.54f,GRANITE,11);
        ledge(slabs,4.16f,254.31f,19.41f,4.94f,-.221f,.68f,SCHIST,60);
        ledge(slabs,4.74f,265.21f,18.35f,5.11f,-.249f,.84f,SCHIST,172);
        ledge(slabs,3.35f,269.35f,21.81f,3.77f,-.119f,.51f,GRANITE,252);
        ledge(slabs,4.04f,273.13f,21.1f,3.71f,-.109f,.81f,SCHIST,217);
        ledge(slabs,5.47f,281.47f,19.3f,6.23f,.092f,.43f,GRANITE,304);
        ledge(slabs,8.24f,288.02f,19.41f,4.22f,.069f,.79f,SCHIST,129);
        ledge(slabs,8.24f,294.61f,22.76f,4.71f,.173f,.38f,RUST,13);
        ledge(slabs,8.46f,306.73f,19.92f,5.47f,.06f,.48f,GRANITE,241);

        RNG chips(961702);
        for(float s=139.f;s<301.f;s+=chips(.045f,.134f)){
            float amount=.044f+.78f*window(160.f,169.f,180.f,185.f,s)
                +.23f*window(184.f,190.f,202.f,207.f,s)
                +.34f*window(212.f,221.f,254.f,265.f,s)+.12f*window(260.f,268.f,284.f,296.f,s);
            float bed=noise(s*.91f,28)+.41f*noise(s*.37f,12);
            if(chips.f()>amount*(1.f+bed*1.47f))continue;
            int number=1+chips.i(3);
            for(int k=0;k<number;k++){
                float z=s+chips.tri()*.12f;
                float x=roadLeft(z)+.124f+.246f*chips.tri()+.127f*noise(z*.151f,27);
                float reach=chips(.039f,.131f)*(1.f+1.27f*amount);
                if(chips.f()<.083f)x+=chips(.23f,1.09f);
                split(chips,x,z,reach,reach*chips(.29f,.69f),reach*chips(.16f,.38f),
                    chips(-.51f,.43f),chips.f()>.85f?GRANITE:CHALK,.0f);
            }
        }
        RNG r(2545687);
        // Named, persistent formations serve as landmarks around the turn.
        split(r,6.94f,124.74f,1.26f,.85f,.64f,-.07f,QUARTZ,.32f);
        split(r,6.81f,122.71f,.83f,.76f,.58f,.24f,QUARTZ,.49f);
        split(r,7.37f,125.85f,.92f,.93f,.57f,.157f,RUST,.16f);
        split(r,3.63f,91.07f,.34f,.21f,.135f,.06f,GRANITE);
        split(r,4.85f,158.71f,1.41f,.92f,.52f,1.06f,SCHIST);
        split(r,5.19f,160.74f,1.23f,.72f,.37f,1.13f,SCHIST);
        split(r,-3.75f,276.98f,.097f,.079f,.026f,.1f,GRANITE);
        split(r,-3.66f,281.08f,.123f,.082f,.036f,.09f,GRANITE);
        for(float s=-5;s<342;s+=r(.54f,2.43f)){
            int n=r.i(5)+2;
            float offset=.24f+13.7f*sq(r.f());
            float angle=.74f+.54f*noise(.091f*s,54.f);
            float scale=.17f+1.08f*step(1.33f,5.61f,offset);
            float cells=fbm(s*.057f,offset*.19f);
            if(cells<-.295f)continue;
            float moisture=fbm(s*.031f+13,offset*.34f);
            int kind=moisture>.16f?SCHIST:moisture<-.28f?RUST:GRANITE;
            float sheet=r(.37f,1.27f)*scale;
            float width=r(.34f,.87f);
            if(s>83&&s<99)sheet*=.29f;
            if(s>208&&s<304){angle*=1.34f;sheet*=.51f;}
            for(int j=0;j<n;j++){
                float u=offset+sheet*(j-n*.5f)*r(.21f,.67f);
                if(u<.16f)continue;
                float z=s+sheet*(j-n*.5f)*r(.36f,.78f)+r(-.21f,.22f);
                float extent=sheet*r(.48f,1.47f);
                split(r,roadRight(z)+u,z,extent,width*extent*r(.46f,.84f),extent*r(.1f,.29f),
                      angle+r(-.09f,.11f),kind);
            }
        }
    }
    void render(Shot const& sh,Buffer& g)const{
        const auto& cam=sh.cam;
        for(auto const& lens:pieces){
            if(lens.s<sh.s-14.f||lens.s>sh.s+167.f)continue;
            V p=cam.from(lens.center);
            float d=lens.radius;
            if(p.z+d<.48f||fabsf(p.x)>.82f*p.z+d*1.32f||fabsf(p.y)>.47f*p.z+d*1.21f)continue;
            auto end=lens.start+lens.count;
            for(int i=lens.start;i<end;i++){
                auto& f=faces[i];
                g.triangle(cam,{cam.from(f.a),f.ua},{cam.from(f.b),f.ub},{cam.from(f.c),f.uc},f.tag);
            }
        }
    }
};
