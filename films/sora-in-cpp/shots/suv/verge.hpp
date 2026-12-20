#pragma once
#include "forest.hpp"
#include "west_range.hpp"
#include "awns.hpp"
#include "divide.hpp"
// The opposite spur is a folded ridge with its own saddle, eroded gullies
// and a forest on the crest. All roots use the same mountain surface.
struct Ridge {
    struct Spire {V base; float h,width,taper,lean;u32 seed;V hue;};
    vector<Spire> trees;
    WestRange range;
    vector<Vertex> terrain,western;
    static constexpr int westWidth=64,westDepth=85;
    static constexpr int nx=284,nz=44;
    static float crest(float x){
        constexpr float top[]={
            -109,-91,-77,-63,-46,-37,-28,-12,-6,5,11,17,25,32,39,47,55,60,
            61,63,65,68,71,71,74,76,77,79,82,84,87,89,92,95,97,100};
        float dip=13.1f*window(-129.f,-78.f,12.f,67.f,x);
        float notch=window(-21.f,-6.f,8.f,31.f,x);
        float main=sample(top,(x+160.f)/10.f)-12.f+7.3f*fbm(x*.037f,86,4)-dip-9.82f*notch;
        return mix(main,Divide::ridge(x),Divide::arc(x));
    }
    static float backbone(float x){return mix(399.f+.081f*x+19.f*fbm(x*.024f,168,4),Divide::cross(x),Divide::arc(x));}
    static V point(float x,float dz){
        float z=backbone(x)+dz;
        float folds=fbm(.026f*x+.006f*z,.016f*z,5,.65f);
        float roughness=fbm(x*.15f,z*.28f,3);
        float h=crest(x)-fabsf(dz)*.828f+folds*(.63f+.18f*fabsf(dz))+2.3f*roughness;
        return {x,h,z};
    }
    Ridge(){
        RNG rnd(57819);
        for(int j=0;j<nz;j++)for(int i=0;i<nx;++i){
            float x=-183.f+i*3.51f,dz=-148.f+j*3.81f;
            V p=point(x,dz);
            float crack=fbm(p.x*.085f,p.z*.071f,5);
            float level=.62f+.52f*step(-.14f,.35f,crack);
            float gullies=step(.127f,.016f,fabsf(crack+.28f*noise(x*.41f,dz*.041f)));
            float west=window(-146.f,-124.f,52.f,77.f,x);
            V tint=mix(V(18,20,23),V(67,51,36),west*(.69f+.31f*level));
            float behind=window(11.f,29.f,83.f,117.f,x);
            tint=mix(tint,V(31,33,30)+V(21,17,12)*crack,behind*.93f);
            V c=tint*level*(1.f-.37f*gullies)+V(8,6,6)*rnd.f();
            terrain.push_back({p,c});
        }
        for(int j=0;j<westDepth;j++)for(int i=0;i<westWidth;i++){
            float x=-95.f+i*2.32f,z=2.49f*j-7.f;
            V p=WesternSpur::face(x,z);
            float stratum=fbm(x*.12f,z*.09f,3);
            V color=mix(V(20,24,14),V(66,53,34),step(-.11f,.49f,stratum));
            western.push_back({p,color*(.86f+.63f*stratum)});
        }
        RNG w(46251);
        for(float z=4;z<183;z+=w(1.47f,3.54f)){
            for(float x=-84;x<43;x+=w(1.34f,3.37f)){
                if(z<80.f&&x> -19.f)continue;
                V p=WesternSpur::face(x,z);
                if(x>23&&z>122.f&&w.f()<.69f)continue;
                float h=w(11,19)*(1.f-.45f*step(17,37,x));
                if(z>159.f)h*=.73f;
                float openness=step(-.28f,.46f,noise(z*.12f,x*.095f));
                if(w.f()<.55f*openness)continue;
                V tint=V(17,21,14)*w(.46f,1.8f)+V(2,2,6);
                trees.push_back({p-Y*1.14f,h,w(.123f,.23f),w(.38f,.81f),w.tri()*.093f,w.n,tint});
            }
        }
        RNG ridge(140924);
        for(int row=0;row<19;row++){
            for(float x=-148.f;x< -40.f;x+=ridge(1.63f,4.31f)){
                float dz=ridge(-2.6f,2.98f)-row*3.29f;
                float gap=noise(x*.057f,dz*.044f)+.62f*noise(x*.21f,dz*.18f);
                if(gap<-.41f)continue;
                float base=step(-149.f,-106.f,x);
                float h=ridge(11.4f,19.97f)+base*3.8f+gap*7.9f;
                if(row>3&&x<-76.f)h*=.63f;
                if(x<-125.f)h*=.61f;
                if(x>-73.f&&x<-66.f&&row>1)continue;
                V root=point(x,dz)-Y*1.83f;
                V tint=mix(V(14,18,19),V(44,48,33),ridge(.01f,.74f));
                tint*=.78f+.56f*noise(x*.09f,dz*.14f);
                trees.push_back({root,h,ridge(.081f,.162f),ridge(.41f,.82f),ridge.tri()*.071f,ridge.n,tint});
            }
        }
        for(int r=0;r<36;r++){
            for(float x=-51.f;x<360.f;x+=rnd(1.78f,3.57f)){
                float dz=rnd(-3.2f,3.2f)-3.81f*r;
                float h=rnd(12.1f,20.1f)+4.1f*noise(x*.16f,36);
                if(r>3)h*=rnd(.93f,1.52f);
                if(r>3&&x<42.f&&r>15)continue;
                V root=point(x,dz)-Y*1.64f;
                float exposure=.86f+.19f*noise(x*.18f,dz*.47f)+.15f*noise(x*.073f,dz*.072f);
                V hue=V(17,23,16)*rnd(.27f,1.63f)*exposure+V(2,3,7);
                trees.push_back({root,h,rnd(.113f,.203f),rnd(.43f,.94f),rnd.tri()*.083f,rnd.n,hue});
            }
        }
        // An open crease separates two fir stands high above the cut.
        // The forest has several distinct ages on either side of the gap.
        for(auto& t:trees){
            if(t.base.z<278.f||t.base.x< -134.f||t.base.x>201.f)continue;
            float x=t.base.x,z=t.base.z;
            float sun=step(-.34f,.29f,noise(x*.11f,z*.07f)+.36f*noise(x*.184f,z*.14f));
            float clearing=window(-121.f,-111.f,-84.f,-76.f,x)+window(-59.f,-52.f,-39.f,-28.f,x);
            clearing+=window(-18.f,-11.f,16.f,32.f,x);
            float seed=rand01(t.seed);
            float weight=sat(.56f*sun+.53f*clearing+.12f*step(400.f,322.f,z));
            float patch=window(-35.f,-19.f,7.1f,26.f,x);
            weight*=1.f-.76f*patch;
            float lee=window(1.f,34.f,124.f,198.f,x);
            weight=sat(weight+lee*(.16f+.33f*step(-.12f,.19f,noise(x*.117f,z*.073f))));
            float glade=window(23.f,42.f,81.f,116.f,x)*window(334.f,352.f,391.f,422.f,z);
            weight*=1.f-.66f*glade;
            t.h*=1.f-.31f*lee+.18f*glade;
            t.width*=1.f+.47f*lee-.29f*glade;
            if(seed<weight)t.h=0;
            else{
                t.width*=.94f+.36f*seed+.31f*patch;
                t.h*=.92f+.19f*noise(x*.083f,z*.115f)-.24f*clearing+.16f*patch;
                t.hue=t.hue*V(.85f,.76f,.73f);
            }
        }
        trees.erase(std::remove_if(trees.begin(),trees.end(),[](Spire const& t){return t.h<.1f;}),trees.end());
    }
    void render(Shot const& sh,Buffer& g)const{
        Camera const& cam=sh.cam;
        range.render(cam,g);
        vector<Vertex> view;
        view.reserve(terrain.size());
        for(auto& v:terrain)view.push_back({cam.from(v.p),v.a});
        for(int j=1;j<nz;j++)for(int i=1;i<nx;i++){
            auto const& a=view[j*nx+i];
            if(a.p.z<0||fabsf(a.p.x)>1.f*a.p.z+14||fabsf(a.p.y)>.56f*a.p.z+28)continue;
            auto const& b=view[j*nx+i-1];
            auto const& c=view[(j-1)*nx+i-1];
            auto const& d=view[(j-1)*nx+i];
            g.triangle(cam,a,b,c,BRUSH);
            g.triangle(cam,c,d,a,BRUSH);
        }
        {
            view.clear();
            for(auto& v:western)view.push_back({cam.from(v.p),v.a});
            for(int j=1;j<westDepth;j++)for(int i=1;i<westWidth;i++){
                const auto& a=view[j*westWidth+i];
                if(a.p.z<.43f||fabsf(a.p.x)>a.p.z+8||fabsf(a.p.y)>.55f*a.p.z+12)continue;
                const auto& b=view[j*westWidth+i-1];
                const auto& c=view[(j-1)*westWidth+i-1];
                const auto& d=view[(j-1)*westWidth+i];
                g.triangle(cam,a,b,c,BRUSH);g.triangle(cam,c,d,a,BRUSH);
            }
        }
        Visibility visible(g);
        for(auto const& t:trees){
            V p=cam.from(t.base);

            if(p.z<18||fabsf(p.x)>p.z*.88f||p.y>p.z*.54f||p.y+t.h<-.53f*p.z)continue;
            V stem=cam.local(V(t.lean*t.h,t.h,0));
            if(visible.hidden(cam,p,p+stem,t.width*t.h*1.57f))continue;
            V b=cam.projectCam(p),u=cam.projectCam(p+stem);
            if(max(b.y,u.y)<0||min(b.x,u.x)>cam.w+80||max(b.x,u.x)<-80)continue;
            RNG rnd(t.seed);
            g.line(b,u,.82f,.24f,t.hue*.64f);
            for(int i=0;i<22;++i){
                float y=(i+rnd(.13f,.86f))/22;
                float span=t.width*powf(max(.001f,1-y),t.taper);
                V base=t.base+V(t.lean*y,y,0)*t.h;
                V a0=cam.project(base);
                for(int j=0;j<4;j++){
                    float a=(j+rnd.f()*.72f)*pi*.5f;
                    V dir{cosf(a),rnd(-.39f,.57f)+y*.17f,sinf(a)};
                    float r=t.h*span*rnd(.55f,1.13f);
                    V end=base+dir*r;
                    float light=.33f+.27f*y+.44f*sq(sinf(a))+.44f*rnd.f();
                    V q=cam.project(end);
                    float rad=max(.41f,r*cam.f*q.z*.32f);
                    g.line(a0,q,rad,rad*.31f,t.hue*light);
                    if(rad>.75f){
                        V l=cam.project(end+V(.17f,.3f,-.18f)*r);
                        g.line(mix(a0,q,.77f),l,rad*.59f,.24f,t.hue*(light*1.34f));
                    }
                }
            }
        }
    }
};
struct Verge {
    Awns awns;
    struct Grass {V base;float size,s;u32 id;V color;};
    struct Stone {V base;float radius,s;u32 id;V hue;};
    vector<Grass> tufts;
    vector<Stone> rocks;
    Verge(){
        RNG rng(96872);
        for(float s=-4;s<393;s+=.173f){
            float left=roadLeft(s),right=roadRight(s);
            for(int i=0;i<10;i++){
                float z=s+rng(-.1f,.1f);
                float x=i<6?left+rng(-.56f,.19f):right+rng(-.14f,.41f);
                float early=step(24,14,z);
                float density=step(17,66,z)*step(203,137,z);
                if(rng.f()>(x<0?.18f+.81f*early+.16f*density:.09f+.41f*early))continue;
                float light=x<0?1.f:.44f;
                V hue=mix(V(128,137,58),V(181,161,101),rng.f())*light;
                tufts.push_back({surface(x,z)-Y*.018f,rng(.052f,.187f),z,u32(tufts.size())+4612,hue});
            }
            for(int j=0;j<21;j++){
                float z=s+rng(-.083f,.083f);
                float size=.0072f+.066f*sq(sq(rng.f()));
                float x;
                if(j<6)x=rng(-.51f,.48f)+(rng.f()>.5f?left:right);
                else if(j<14)x=rng(left,right);
                else x=right+rng(.013f,4.16f);
                if(x>right+.13f)size*=rng(1.2f,4.96f);
                if(x<right-.5f&&x>left+.5f)size*=.37f;
                V base=surface(x,z);
                V hue=mix(V(122,100,80),V(201,192,175),rng.f());
                if(x>right+.13f)size*=.58f;
                rocks.push_back({base,size,z,u32(rocks.size())+502,hue});
            }
            if(s<23){
                for(int i=0;i<14;i++){
                    float z=s+rng(-.1f,.1f),x=left-rng(.36f,6.31f);
                    V p=surface(x,z);
                    if(noise(x*.67f,z*.86f)>.225f||rng.f()<.074f)
                        tufts.push_back({p-Y*.016f,rng(.049f,.171f),z,u32(tufts.size())+3131,V(101,107,49)*rng(.58f,1.24f)});
                    else rocks.push_back({p,rng(.019f,.081f),z,u32(rocks.size())+412,V(127,113,94)*rng(.37f,1.24f)});
                }
            }
        }
    }
    void render(Shot const& sh,Buffer& g)const{
        Camera const& cam=sh.cam;
        awns.render(sh,g);
        for(auto const& rock:rocks){
            if(rock.s<sh.s-4.8f||rock.s>sh.s+37.f)continue;
            V center=cam.from(rock.base);
            if(center.z<.75f||fabsf(center.x)>center.z*.91f+.26f||fabsf(center.y)>center.z*.53f+.26f)continue;
            float r=rock.radius;
            if(r*cam.f<center.z*.36f)continue;
            RNG rand(rock.id);
            float lateral=dot(rock.base-road.center(rock.s),road.right(rock.s));
            V right=road.right(rock.s),forward=road.slope(rock.s);
            float dx=(height(lateral+r,rock.s)-height(lateral-r,rock.s))/(2.f*r);
            float dz=(height(lateral,rock.s+r)-height(lateral,rock.s-r))/(2.f*r);
            V side=unit(right+Y*clamp(dx,-1.7f,2.1f)),along=unit(forward+Y*clamp(dz,-1.27f,1.27f));
            V normal=unit(cross(along,side));
            V sun=road.basis(rock.s).world(sunlight(rock.s));
            float base=rand(.24f,.69f)*r;
            V top=normal*base+side*(r*rand.tri()*.287f)+along*(r*rand.tri()*.32f);
            V p=side*r;
            for(int j=1;j<=7;j++){
                float a=tau*j/7;
                V q=j==7?side*r:(side*cosf(a)+along*(sinf(a)*.76f)+normal*(rand.tri()*.18f))*r;
                V face=unit(cross(q-top,p-top));
                if(dot(face,normal)<0)face=-face;
                float diffuse=dot(face,sun);
                auto stone=[&](V v){
                    V attr{lateral+dot(v,right),rock.s+dot(v,forward),diffuse};
                    return Vertex{center+cam.local(v),attr};
                };
                g.triangle(cam,stone(top),stone(q),stone(p),EARTH);
                p=q;
            }
        }
        for(auto const& grass:tufts){
            if(grass.s<70.f)continue;
            if(grass.s<sh.s-5.3f||grass.s>sh.s+31.f)continue;
            V root=cam.from(grass.base);
            if(root.z<.75f||fabsf(root.x)>root.z*.86f+.28f||fabsf(root.y)>root.z*.5f+.26f)continue;
            RNG rand(grass.id);
            float r=grass.size;
            float lateral=dot(grass.base-road.center(grass.s),road.right(grass.s));
            float light=rand(.52f,1.21f)*(.17f+.83f*clearing(lateral,grass.s));
            for(int j=0;j<14;j++){
                V base=root+cam.local({rand.tri()*r*.63f,0,rand.tri()*r*.68f});
                V blade=base+cam.local({rand.tri()*r*.74f,rand(.42f,1.24f)*r,rand.tri()*r*.74f});
                float width=max(.42f,r*cam.f*.039f/root.z);
                g.line(cam.projectCam(base),cam.projectCam(blade),width,.23f,grass.color*light*rand(.57f,1.28f));
            }
        }
    }
};
