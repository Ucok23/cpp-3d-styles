#pragma once
#include "ground.hpp"

// Dry stems bend down the grade. Fresh tufts colonise cracks in the dust,
// while loose fragments collect under the lip of the first bank. Growth
// is concentrated around adult plants and in the shaded drainage line.
struct Awns {
    struct Stem {V a,b,c;float ra,rb;};
    struct Clump { V p;float size,s;int first,last;};
    vector<Stem> twig;
    vector<Clump> stands;
    void put(float x,float s,float r,float age,bool branch,RNG &rnd){
        V soil=surface(x,s);
        V across=unit(surface(x+.083f,s)-surface(x-.083f,s));
        V along=unit(surface(x,s+.081f)-surface(x,s-.081f));
        V normal=unit(cross(along,across));
        if(normal.y<.028f)return;
        V up=unit(Y*.71f+normal*.29f);
        V decline=normal-Y*dot(normal,Y);
        float lean=rnd(-.57f,.92f);
        int first=int(twig.size());
        float height=soil.y-road.center(s).y;
        float shade=sunSpace.direct(x,s,height+r*.4f,.085f,.91f);
        float sky=skylight(x,s);
        float bounce=shade*.83f+.09f+.125f*sky;
        float warm=rnd(.68f,1.16f);
        V tint=mix(V(109,115,53),V(179,142,88),age)*(warm*bounce);
        V root=soil-normal*r*.071f;
        if(branch){
            root+=normal*r*.157f;
            V u=unit(along*rnd.tri()+across*rnd.tri());
            V side=unit(cross(u,normal));
            int bends=rnd.i(4)+3;
            float curvature=rnd(-.41f,.41f),width=r*rnd(.032f,.108f);
            auto limb=[&](float f){
                return root+(u*(2.f*f-1.f)+side*(curvature*f*(1-f)*4.f)
                    +normal*(.089f*sinf(f*11.9f)-.47f*sq(f-.57f)))*r;
            };
            tint=V(99,77,53)*(warm*bounce);
            for(int j=0;j<bends;j++){
                float a=j/float(bends),b=(j+1.f)/bends;
                V from=limb(a),to=limb(b);
                twig.push_back({from,to,tint*rnd(.69f,1.29f),width*(1-a*.51f),width*(1-b*.51f)});
                V joint=mix(from,to,rnd(.12f,.89f));
                V tip=joint+(u*.28f+side*rnd(-.49f,.49f)+normal*rnd(-.086f,.19f))*r;
                if(j&&rnd.f()<.72f)twig.push_back({joint,tip,tint*rnd(.83f,1.47f),width*.39f,width*.14f});
            }
        }else{
            int n=5+rnd.i(19);
            float phi=rnd(0,tau);
            for(int i=0;i<n;i++){
                phi+=2.399963f+rnd(-.163f,.172f);
                float vigor=rnd(.38f,1.16f);
                V out=unit(across*cosf(phi)+along*sinf(phi));
                float width=r*rnd(.009f,.039f);
                float spread=rnd(.35f,1.49f);
                V base=root+out*(r*rnd(.01f,.24f));
                V force=decline*(.39f*r)+along*(lean*.21f*r);
                V end=base+out*(r*spread)+up*(vigor*r*(1.17f-.41f*spread))+force;
                V elbow=mix(base,end,.47f)+up*(vigor*r*(.13f+.09f*age))+.037f*r*across;
                V hue=tint*(rnd(.76f,1.31f)*(1.05f-.19f*spread));
                twig.push_back({base,elbow,hue*.74f,width,.85f*width});
                twig.push_back({elbow,end,hue*1.17f,width*.85f,width*.15f});
                if(!i||rnd.f()<.097f){
                    V tassel=end+unit(end-elbow)*(.29f*r);
                    V light=mix(hue,V(207,174,111)*bounce,age)*1.24f;
                    twig.push_back({end,tassel,light,width*1.28f,width*.41f});
                    twig.push_back({tassel,tassel+up*(.16f*r),light*.78f,width*.41f,width*.03f});
                }
            }
        }
        if(r>.06f)shadeMap.stamp(x,s,.81f*r,branch?.27f:.34f);
        stands.push_back({root,r,s,first,int(twig.size())});
    }
    Awns(){
        RNG r(90155);
        for(float s=-6;s<77.f;s+=.077f){
            float margin=step(10.f,25.f,s);
            float capacity=mix(16.f,6.f,margin);
            for(int j=0;j<capacity;++j){
                float d=j<3?r(-.14f,.67f):r(.14f,6.93f);
                float z=s+r.tri()*.143f;
                float seam=.53f*noise(d*.88f,z*.52f)+.71f*noise(d*2.31f,z*.96f)+.43f*noise(d*5.21f,z*2.9f);
                bool branch=r.f()<.13f;
                float margin=step(2.76f,.26f,d);
                float wet=step(.69f,.17f,d);
                float mass=.07f+.37f*margin+.42f*wet+.53f*seam;
                mass*=1.f-.91f*Bench::depth(d,z);
                mass+=.13f*branch;
                if(s>36.f)mass+=.17f;
                if(r.f()>mass)continue;
                float x=roadLeft(z)-d;
                float scale=r(.027f,.112f)*(.92f+.37f*seam+.29f*margin);
                if(branch)scale*=r(.89f,2.67f);
                float age=sat(r(.27f,.91f)+.19f*seam-.34f*margin);
                put(x,z,scale,age,branch,r);
                if(!branch&&r.f()<.48f){
                    int n=2+r.i(5);
                    for(int k=0;k<n;k++){
                        float a=r.tri()*scale*5.f,b=r.tri()*scale*3.f;
                        put(x+a,z+b,scale*r(.19f,.89f),age,false,r);
                    }
                }
            }
            if(s<54.f){
                float channel=window(7.f,13.f,20.7f,29.f,s);
                if(channel>0){
                    float t=road.elapsed(s);
                    CrossSection cut(s,t);
                    for(int i=0;i<5;i++){
                        if(r.f()>channel*(.73f+.79f*noise(s*.78f,19)))continue;
                        put(cut.water+r.tri()*.27f,s+r.tri()*.18f,r(.031f,.096f),r(.19f,.49f),false,r);
                    }
                }
            }
            for(int i=0;i<6;i++){
                float z=s+r.tri()*.143f,d=r(.27f,1.97f);
                float vigor=step(-.23f,.34f,noise(s*.78f,d*.53f)+.33f*noise(s*2.2f,d*4.1f));
                if(r.f()>.13f+.63f*vigor)continue;
                float x=roadRight(z)+d;
                float scale=r(.062f,.34f)*(.72f+.51f*vigor);
                put(x,z,scale,r(.46f,.99f),r.f()<.37f,r);
            }
        }
    }
    void render(Shot const& sh,Buffer& g)const{
        const auto& cam=sh.cam;
        for(auto const& clump:stands){
            if(clump.s<sh.s-6.f||clump.s>sh.s+31.f)continue;
            V eye=cam.from(clump.p);
            float margin=clump.size*3.f;
            if(eye.z<.71f||fabsf(eye.x)>.82f*eye.z+margin||fabsf(eye.y)>.47f*eye.z+margin)continue;
            float pixels=cam.f/eye.z;
            if(pixels*clump.size<.46f)continue;
            for(int j=clump.first;j<clump.last;j++){
                const Stem& k=twig[j];
                V a=cam.from(k.a),b=cam.from(k.b);
                if(min(a.z,b.z)<.41f)continue;
                float radius=k.ra*pixels;
                g.line(cam.projectCam(a),cam.projectCam(b),max(.27f,radius),max(.11f,k.rb*pixels),k.c);
            }
        }
    }
};
