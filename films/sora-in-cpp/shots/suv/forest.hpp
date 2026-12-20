#pragma once
#include "ground.hpp"
#include "visibility.hpp"
#include "understory.hpp"
#include "western.hpp"
#include "west_range.hpp"
#include "divide.hpp"

// Plant generation is all in model space. Needles and shoots are drawn as
// small depth-tested splats, woody limbs as tapered segments and trunk
// facets. Each crown is deterministic and view-independent.
struct Twig {V a,b; float r,q; V color;};
struct Tuft {V p;float r,k;V axis;};
struct FoliageGroup {V p;float r;int first,end;};
struct Flora {
    V lean;
    vector<Twig> branches;
    vector<Tuft> coarse,medium,fine;
    vector<FoliageGroup> low,mid,hi;
    static void partition(vector<Tuft>const& tips,vector<FoliageGroup>& groups,int count){
        for(int i=0;i<int(tips.size());i+=count){
            int end=min(i+count,int(tips.size()));
            V lo(10.f),hi(-10.f);
            for(int k=i;k<end;k++){
                V a=tips[k].p,b=a+tips[k].axis;
                float r=2.01f*tips[k].r;
                lo={min(lo.x,min(a.x,b.x)-r),min(lo.y,min(a.y,b.y)-r),min(lo.z,min(a.z,b.z)-r)};
                hi={max(hi.x,max(a.x,b.x)+r),max(hi.y,max(a.y,b.y)+r),max(hi.z,max(a.z,b.z)+r)};
            }
            groups.push_back({(lo+hi)*.5f,len(hi-lo)*.5f,i,end});
        }
    }
    float radius;
    V stem(float y)const{return Y*y+lean*(y*y)+V{.0024f,0,.0018f}*sinf(y*9);}
    void pine(int seed){
        RNG rnd(873+seed*7723);
        float bare=rnd(.14f,.58f);
        float width=rnd(.083f,.176f);
        float hanging=rnd(-.17f,.18f);
        bool dead=seed==10||seed==11;
        if(seed==9){bare=.64f;width=.131f;hanging=-.33f;}
        if(dead){bare=.975f;width=.133f;}
        if(seed==12){bare=.115f;width=.164f;hanging=-.114f;}
        if(seed==13){bare=.501f;width=.123f;hanging=-.47f;}
        if(seed==14){bare=.371f;width=.161f;hanging=-.52f;}
        if(seed==15){bare=.413f;width=.104f;hanging=.086f;}
        radius=rnd(.008f,.017f);
        lean=V(rnd.tri()*.057f,0,rnd.tri()*.051f);
        if(seed==9){radius=.021f;lean={-.019f,0,.007f};}
        if(seed==12){radius=.0176f;lean={-.057f,0,.03f};}
        if(seed==13){radius=.029f;lean={.018f,0,-.021f};}
        if(seed==14){radius=.0087f;lean={-.031f,0,.082f};}
        if(seed==15){radius=.0164f;lean={-.069f,0,-.031f};}
        if(dead){radius=seed==10?.035f:.028f;lean=seed==10?V(-.144f,0,.016f):V(-.006f,0,.024f);}
        int stories=dead?8:(seed==12?40:seed==14?33:(18+seed*7%18));
        for(int i=0;i<stories;i++){
            float y0=.09f+(.9f/stories)*(i+rnd.f()*.5f);
            float h=step(bare-.155f,bare+.08f,y0);
            float openness=.91f+.36f*noise(y0*6.31f,seed+101.f)+.23f*noise(y0*17.1f,seed*3.2f);
            if(seed==14)openness=.85f+.22f*noise(y0*10.57f,31.f);
            float radiusAtY=width*openness*powf(1-y0,seed==14?.51f:.43f+.14f*noise(seed,12));
            int count=3+rnd.i(6);
            float turn=rnd(0,tau);
            for(int j=0;j<count;j++){
                float y=y0+rnd.tri()*.015f,angle=turn+tau*(j+rnd.tri()*.38f)/count;
                float growth=rnd(.63f,1.33f);
                float span=radiusAtY*growth*(.96f+.16f*sin(1.0f*angle+seed*5.14f));
                float starved=step(.27f,.42f,noise(cosf(angle)*2.93f+seed,sinf(angle)*2.93f+y*6.1f));
                span*=1.f-.64f*starved;
                bool living=y>bare+rnd.tri()*.149f&&!dead;
                if(!living){
                    if(rnd.f()<(seed==13?.098f:.41f))continue;
                    span*=rnd(.16f,.98f);
                }
                if(dead){if(rnd.f()>.21f)continue;span*=.63f;}
                V dir(cosf(angle),0,sinf(angle)),side(-dir.z,0,dir.x);
                V origin=stem(y);
                float droop=rnd(-.37f,.04f)+hanging+(y*y)*.45f;
                float bend=rnd(.05f,.24f);
                if(!living)droop=rnd(-.95f,.28f);
                if(seed==13&&!living)droop=rnd(-1.5f,-.23f);
                float sun=dot(dir,V(.37f,0,.61f));
                auto limb=[&](float k){return origin+dir*(k*span)+Y*((droop+bend*k)*k*span)+side*(.048f*span*sinf(k*8));};
                int stemCount=living?4:3;
                for(int k=0;k<stemCount;k++){
                    float a=float(k)/stemCount,b=float(k+1)/stemCount;
                    float r=.0021f*(1.20f-y*.76f)*growth*(dead?2.f:seed==13?1.35f:1.f);
                    V c=V(37,28,24)*rnd(.39f,.91f)+V(3,5,9);
                    branches.push_back({limb(a),limb(b),r*(1-.89f*a),r*(1-.89f*b),c});
                }
                if(!living){
                    for(int k=0;k<6;k++){
                        float a=rnd(.21f,.92f);
                        V p=limb(a),q=p+(dir*.27f+side*rnd(-.29f,.29f)-Y*rnd(.01f,.41f))*((1-a)*span);
                        branches.push_back({p,q,.00087f,.0002f,V(22,19,20)});
                    }
                    continue;
                }
                float tips=step(.25f,1.f,y);
                float base=rnd(.34f,1.12f)*(.74f+.23f*h+.27f*tips);
                int sprays=10+rnd.i(6);
                float size=clamp(span,.025f,.133f);
                if(seed==14)size*=.54f;
                for(int k=0;k<sprays;k++){
                    float v=(k+.5f+rnd.tri()*.32f)/sprays;
                    float length=size*(1.f-.85f*v)*rnd(.28f,.58f);
                    V p=limb(v);
                    float level=base*(.26f+.71f*v+.36f*sun+.13f*rnd.tri());
                    coarse.push_back({p,.003f+length*.168f,level*.29f,dir*length*.39f});
                    for(int sd:{-1,1}){
                        V d=(side*(sd*rnd(.51f,.93f))+dir*rnd(.31f,.82f)+Y*rnd(-.54f,.23f))*length;
                        float value=level*rnd(.52f,1.37f);
                        for(int m=0;m<4;m++){
                            float u=(m+.35f+rnd.tri()*.35f)/4;
                            V z=p+d*u+Y*(length*(u*u-.7f*u)*.43f);
                            float breadth=(1.f-.66f*u)*(.0025f+length*.103f);
                            float sunlight=value*(.49f+.54f*u+.37f*rnd.tri());
                            medium.push_back({z,breadth,sunlight*.86f,d*.32f});
                            for(int j=0;j<3;j++){
                                V q=V(rnd.tri(),rnd.tri()-.15f,rnd.tri())*breadth*1.78f;
                                float weight=.84f+.55f*q.y/breadth+.45f*rnd.tri();
                                fine.push_back({z+q,breadth*rnd(.24f,.49f),weight*sunlight+.048f,q*.54f+d*.16f});
                            }
                        }
                    }
                }
            }
        }
        if(dead){
            // Storm damage on the promontory. Wind has stripped the needles
            // from the west-facing trunk and bent its last branch back down.
            branches.clear();
            V c=V(20,13,14);
            for(int i=0;i<28;i++){
                float y=rnd(.54f,.978f),a=rnd(0,tau);
                V p=stem(y),d=V(cosf(a),rnd(-.9f,.34f),sinf(a))*rnd(.036f,.099f);
                if(seed==11)d*=.70f;
                V q=p+d,z=q+d*rnd(.1f,.4f)-Y*rnd(.002f,.036f);
                branches.push_back({p,q,.0049f,.0032f,c});
                branches.push_back({q,z,.0032f,.00052f,c});
            }
            V p=stem(.773f),q=stem(.97f),v=q+V(.045f,.078f,.02f);
            if(seed==10){
                branches.push_back({p,q+V(.045f,-.045f,.02f),.021f,.012f,c});
                branches.push_back({q+V(.045f,-.045f,.02f),v,.012f,.007f,c});
                branches.push_back({q,q+V(.119f,-.038f,.014f),.008f,.006f,c});
                branches.push_back({q+V(.09f,-.026f,.014f),q+V(.154f,.016f,.01f),.006f,.001f,c});
                for(int i=0;i<16;i++){
                    float u=i/16.f,w=(i+1)/16.f;
                    auto snag=[&](float a){return q+V(-.238f*a,.145f*sinf(a*2.93f)-.034f*a,-.025f*a);};
                    branches.push_back({snag(u),snag(w),.010f*(1-u),.010f*(1-w),c});
                    if(u<.25f)continue;
                    V end=snag(u)+V(-rnd(.016f,.052f),rnd(-.09f,.001f),rnd.tri()*.074f);
                    if(i==10)end-=Y*.118f;
                    branches.push_back({snag(u),end,.0031f,.001f,c});
                    for(int k=0;k<6;k++){
                        V st=end+(snag(u)-end)*rnd(.01f,.59f);
                        V tip=st+V(-rnd(.002f,.024f),rnd(-.063f,.021f),rnd.tri()*.021f);
                        branches.push_back({st,tip,.0019f,.00029f,c});
                        if(i>10)medium.push_back({tip+V(rnd.tri(),rnd.tri(),rnd.tri())*.003f,.0062f,.26f,tip-st});
                    }
                }
            }
        }
        if(seed==11){
            // Tall lightning-scarred tree behind the first pair of snags.
            for(int i=0;i<13;i++){
                float u=rnd(.47f,.981f);
                float a=rnd(0,tau),r=rnd(.049f,.238f)*(1.32f-u);
                V start=stem(u),dir(cosf(a),0,sinf(a)),side(-dir.z,0,dir.x);
                V q=start+dir*r+Y*r*rnd(-.38f,.31f);
                V tip=q+dir*r*.28f+Y*r*rnd(-.58f,.47f)+side*r*.19f;
                branches.push_back({start,q,.0042f,.0022f,{31,24,24}});
                branches.push_back({q,tip,.0022f,.001f,{22,19,18}});
                for(int k=0;k<8;k++){
                    V t=mix(start,q,rnd(.41f,1.f));
                    V b=t+(side*rnd.tri()+dir*.61f-Y*rnd(.13f,1.07f))*(r*.46f);
                    branches.push_back({t,b,.0017f,.0003f,{18,14,17}});
                }
            }
        }
        // Snow, wind and competing crowns change whole branch families.
        // The same three-dimensional deformation acts on the woody centre,
        // the sprays, their end points and each individual needle group.
        if(!dead){
            float gale=rnd(.21f,.45f);
            float angle=rnd(0,tau);
            V wind(cosf(angle),0,sinf(angle));
            auto growth=[&](V q){
                V v=q-stem(q.y);
                v.y=0;float r=len(v);
                if(r<.00001f)return q;
                V side=v/r;
                float harsh=step(.35f,.95f,q.y);
                float lift=step(.0f,.049f,r);
                float a=dot(side,wind);
                float u=.61f*side.x+.39f*side.z;
                float b0=noise(seed*2.69f+u*2.27f,q.y*7.12f);
                float b1=noise(seed*3.19f+u*.89f,q.y*18.43f+.41f*side.z);
                float stripe=step(.004f,.25f,.33f*b0+.7f*b1-.16f*a);
                float split=step(.72f,-.47f,a)*step(.006f,.34f,b0+.54f*b1);
                float width=.971f+.29f*b0+.21f*b1-.14f*stripe-.37f*split+.13f*a;
                float sway=(-.11f+.61f*b0+.749f*b1+.146f*a);
                if(seed==14){
                    float flare=step(.66f,.98f,q.y);
                    width*=1.f+.33f*flare-.13f*stripe;
                    sway+=-.21f*flare+.41f*noise(u*3.29f,q.y*12.3f);
                    q.y-=lift*step(.66f,.95f,q.y)*.016f;
                }
                float flatten=gale*lift*r*(.14f+.69f*harsh);
                q+=wind*flatten+v*(lift*(width-1.f));
                q.y+=lift*(sway*r+.012f*b0+.008f*b1);
                return q;
            };
            for(auto& b:branches){b.a=growth(b.a);b.b=growth(b.b);}
            auto drape=[&](vector<Tuft>& buds){
                for(auto& bud:buds){
                    V p=growth(bud.p),q=growth(bud.p+bud.axis);
                    float light=noise(p.x*8.37f+p.z*7.12f,p.y*13.71f);
                    bud.k*=1.f+.66f*light;
                    bud.r*=1.f+.28f*light;
                    bud.p=p;bud.axis=q-p;
                }
            };
            drape(coarse);drape(medium);drape(fine);
        }
        partition(coarse,low,16);
        partition(medium,mid,56);
        partition(fine,hi,108);
    }
};
struct Plant {
    float x,s;
    V root;
    float h,w,angle;
    int type;
    V color;
    float lift;
    float radius;
};
struct Forest {
    static constexpr int shrub=16;
    std::array<Flora,shrub> shapes;
    Understory understory;
    vector<Plant> grove;
    void tree(float x,float s,float h,int kind,float brightness,float angle,float w){
        float fat=shapes[kind].radius;
        V sun(46,53,24);
        if(kind%3==1)sun={51,54,35};
        if(kind%3==2)sun={39,52,30};
        grove.push_back({x,s,surface(x,s)-Y*.21f,h,w,angle,kind,sun*brightness,.0f,fat*h});
        if(s< -4.f||s>357.f||x< -28.f)return;
        const Flora& f=shapes[kind];
        SunSpace::Stem proj(s);
        Basis b=Basis{}.yaw(angle);
        auto point=[&](V p){
            return proj.point(grove.back().root+b.world(p*V(w,1,w))*h);
        };
        V stem=point(f.stem(0));
        for(int i=1;i<=14;i++){
            float k=i/14.f;
            V tip=point(f.stem(k));
            sunSpace.wood(stem,tip,fat*h*(1.09f-k+.071f),fat*h*(1.09f-k));
            stem=tip;
        }
        for(auto &twig:f.branches){
            if(twig.r*h<.026f)continue;
            sunSpace.wood(point(twig.a),point(twig.b),twig.r*h,twig.q*h);
        }
        for(size_t j=0;j<f.coarse.size();j+=3){
            auto const& tuft=f.coarse[j];
            sunSpace.spray(point(tuft.p),h*w*tuft.r*1.48f);
        }
    }
    Forest(){
        RNG r(116735);
        for(int k=0;k<shrub;k++)shapes[k].pine(k);
        // Art-directed skyline, lone stump and trunks at the two corners.
        tree(-16.54f,33.1f,31.1f,13,.39f,.12f,1.08f);

        tree(-13.73f,12.81f,18.7f,4,.73f,.42f,1.16f);
        tree(-7.79f,128.08f,18.7f,12,1.53f,.59f,.94f);
        tree(-8.16f,132.57f,9.79f,12,2.13f,-.77f,2.28f);
        tree(-7.59f,131.83f,13.33f,8,1.69f,.89f,1.67f);
        tree(-8.91f,133.34f,7.61f,2,1.29f,.82f,1.84f);
        tree(7.74f,149.55f,20.91f,14,1.08f,-.69f,.92f);
        tree(11.3f,209.62f,18.42f,13,.61f,.49f,.88f);
        tree(12.f,201.63f,16.42f,9,.83f,.37f,.89f);
        tree(8.63f,179.61f,19.7f,9,.76f,.49f,.96f);

        // The far stand is on a separate promontory across the drop.
        auto far=[&](V top,float h,int type,float brightness,float rotation,float width){
            float station=338.f;
            float x=-24.f;
            V root=top-Y*h-Basis{}.yaw(rotation).world(shapes[type].stem(1.f)-Y)*(h*width);
            // Keep the surveyed tip, including its lean. Lengthen the stem
            // only where the bed falls away below the stand.
            float length=max(0.f,root.y-WestRange::saddle(root.x,root.z).y+1.21f);
            root.y-=length;
            width*=h/(h+length);
            float radius=shapes[type].radius*h;
            h+=length;
            grove.push_back({x,station,root,h,width,rotation,type,V(51,55,35)*brightness,0,radius});
        };
        far({-72.41f,-11.01f,296.05f},29.2f,10,.86f,-.82f,1.f);
        far({-73.22f,-8.59f,301.45f},30.5f,11,.71f,-.63f,1.f);
        far({-67.04f,4.93f,326.95f},35.1f,11,.66f,.46f,.58f);
        grove.back().radius*=.46f;
        far({-78.14f,3.86f,324.56f},38.9f,14,1.43f,1.63f,1.46f);
        far({-67.87f,-7.56f,307.35f},26.f,15,.91f,1.89f,.94f);
        RNG crag(42538);
        for(int j=0;j<104;j++){
            // A dense fringe of younger trees lower on the same spur.
            float h=crag(14.f,27.f);
            float z=crag(297.f,337.f);
            V top(crag(-80.f,-67.f),crag(-31.f,-18.f),z);
            far(top,h,crag.i(9),crag(.49f,.83f),crag(0,tau),crag(.98f,1.46f));
        }
        for(int j=0;j<27;j++){
            float z=307+j*1.98f;
            float h=r(23,34);
            V peak(r(-81,-68),r(-16.f,-6.f)+step(291,346,z)*7,z);
            peak.y-=6.31f+4.13f*noise(z*.42f,11);
            far(peak,h,r.i(8),r(.65f,1.08f),r(0,tau),r(.72f,1.21f));
        }
        far({-121.25f,-40.72f,291.78f},34.f,14,.86f,.64f,1.19f);
        far({-118.f,-45.f,301.5f},31.f,5,.86f,1.69f,1.15f);
        far({-128.f,-42.1f,310.23f},38.f,4,.74f,2.83f,1.14f);
        // Dense pines before the canyon, occasional shorter trees below it.
        for(float s=-4;s<417;s+=1.8f){
            for(int j=0;j<7;j++){
                float z=s+r(0.f,1.76f);
                float x=roadLeft(z)-1.8f-j*3.37f-r(.31f,3.53f);
                bool near=z<63,finish=z>358;
                if(z<25&&x> -11.8f)continue;
                if(!(near||finish)&&x>-12)continue;
                if(z>288&&x< -14.4f)continue;
                if(r.f()>(near?.88f:finish?.79f:.28f))continue;
                float h=r(10.f,23.f);
                if(!near&&!finish)h=clamp(-height(x,z)-r(1.3f,4.5f),2.f,11.1f);
                if(z>255&&z<318)h*=.65f;
                if(x< -29.f)continue;
                int kind=r.i(9);float power=r(.52f,1.11f),angle=r(0,tau),width=r(.72f,1.23f);
                if(z>11&&z<33&&x> -17.f&&x< -10.f)continue;
                if(z>307.f&&x<0.f)continue;
                if(z>167.f&&z<249.f&&x< -12.76f)continue;
                tree(x,z,h,kind,power,angle,width);
            }
        }
        // A higher, more open forest on the road cut.
        for(float s=-5.f;s<417.f;s+=2.68f){
            for(int j=0;j<9;j++){
                float z=s+r(0,2.68f);
                float x=roadRight(z)+1.47f+j*4.3f+r(.06f,4.07f);
                float chance=.092f+.35f*step(9,21,x)+.24f*step(46,12,z)+.29f*step(243,329,z);
                chance*=step(37.f,17.f,x);
                if(z>268&&z<338&&x>19)chance*=.36f;
                if(r.f()>chance)continue;
                if(x<6&&z>64&&z<264)continue;
                float h=r(7.6f,18.4f);
                int shape=r.i(9);
                float value=r(.61f,1.32f),turn=r(0,tau),width=r(.66f,1.22f);
                if(z>243&&z<315&&x<14.2f){
                    if(z<302&&x>9.5f)h*=.51f;
                    else continue;
                }
                if(z>222&&z<275&&x>13.2f&&x<23.f){
                    if(noise(z*.12f+1.f,x*.22f)>-.21f)continue;
                    h*=.76f;
                }
                if(z>276.f&&z<342.f&&x<19.f&&x>13.1f)h*=.71f;
                if(z>226.f&&z<310.f&&x<31.f){
                    float incision=step(4.8f,12.f,x)*step(29.7f,17.9f,x);
                    float dark=window(228.f,236.f,255.f,259.f,z);
                    float open=window(255.f,261.f,285.1f,303.f,z);
                    float shadow=step(.32f,.14f,noise(z*.132f,x*.187f));
                    float threshold=.07f+.47f*incision+.67f*dark+.58f*open;
                    if(shadow<threshold)continue;
                }
                float bare=window(248.f,262.f,314.f,336.f,z)*step(34.f,25.f,x);
                float lip=window(292.f,326.f,364.f,381.f,z)*step(22.f,12.f,x);
                float snag=step(368.f,387.f,z)*step(11.f,4.f,x);
                if(bare>.34f||lip>.161f||snag>.06f)continue;
                if(z>245.f&&z<313.f&&x>21.f){
                    h*=.79f+.26f*noise(x*.26f,z*.1f);
                    if(noise(x*.17f,z*.12f)<.21f)continue;
                }
                tree(x,z,h,shape,value,turn,width);
            }
        }
        // Five individual trunks on the face of the hairpin. Their
        // spacing and the granite fractures separate the two sunlit folds.
        tree(7.02f,247.97f,15.81f,14,1.39f,1.17f,1.37f);
        tree(7.24f,248.19f,8.54f,7,1.17f,.39f,1.34f);
        tree(20.38f,254.23f,23.63f,13,.85f,-.6f,.87f);
        tree(19.52f,243.61f,18.96f,9,.51f,.38f,1.07f);
        tree(17.72f,227.24f,21.91f,14,.81f,-1.93f,1.29f);
        tree(22.65f,239.92f,27.7f,4,.71f,.9f,1.47f);
        tree(18.57f,256.27f,19.08f,12,.69f,-2.43f,.89f);
        tree(20.47f,259.16f,21.86f,9,.71f,-.98f,1.26f);
        tree(4.76f,284.88f,8.62f,12,1.48f,-1.26f,2.09f);
        tree(5.47f,284.21f,6.58f,4,.93f,2.27f,1.17f);
        tree(7.66f,225.95f,14.f,9,.86f,.44f,.92f);
        tree(8.35f,218.1f,16.2f,9,.8f,.18f,1.1f);
        tree(8.7f,215.21f,15.6f,6,.87f,.39f,.89f);
        tree(8.49f,212.46f,16.4f,4,.91f,.11f,1.f);

        tree(6.1f,74,19.5f,9,.81f,1.72f,1.f);
        tree(5.2f,95,21.4f,1,1.f,1.33f,1.1f);
        tree(8.2f,116,19.5f,9,.94f,1.17f,1.f);
        tree(29.96f,244.3f,19.6f,13,.77f,.48f,1.11f);
        tree(32.71f,248.5f,18.f,9,.8f,1.91f,.93f);
        // Uneven skyline on the far side of the second turn.
        tree(7.38f,352.42f,24.1f,4,.61f,1.34f,1.54f);
        tree(5.2f,361.75f,21.91f,2,.79f,.83f,1.34f);
        tree(12.5f,360.84f,24.21f,12,.64f,2.58f,1.11f);
        // The far saddle carries a group of mature, heavily limbed firs.
        for(float x:{-129.f,-127.f,-112.f,-98.f,-91.f,-87.f,-75.f,-58.f,-54.f,-42.f}){
            float h=19.84f+r(-3.41f,5.21f)+step(-129.f,-67.f,x)*5.67f;
            int id=r.i(9);
            float w=r(.76f,1.41f);
            V root{x,Divide::ridge(x)-1.42f,Divide::cross(x)+r(-1.f,1.f)};
            grove.push_back({-35.f,341.21f,root,h,w,r(0,tau),id,V(47,52,37)*r(.77f,1.15f),0,shapes[id].radius*h});
        }
        tree(14.12f,346.28f,26.9f,9,.82f,1.48f,1.16f);
        tree(6.47f,326.13f,18.4f,4,.81f,1.76f,1.18f);
        // A few isolated mature trunks rising from the split plates.
        tree(27.92f,274.41f,19.11f,15,.83f,.73f,1.21f);
        tree(28.13f,282.3f,12.6f,6,.91f,1.21f,1.25f);
        tree(32.24f,265.76f,16.34f,3,.64f,.94f,1.43f);
        tree(31.02f,284.67f,11.61f,9,1.13f,-1.24f,1.57f);
        tree(31.01f,278.3f,14.48f,5,.73f,1.19f,1.26f);
        tree(17.44f,289.16f,7.37f,15,.77f,.89f,1.31f);
        tree(25.79f,298.48f,18.97f,3,.89f,1.91f,1.34f);
        tree(23.57f,303.91f,18.14f,9,.94f,-.81f,1.58f);
        tree(32.19f,296.28f,12.62f,6,1.19f,-.38f,1.14f);
        tree(11.31f,302.71f,8.19f,4,1.19f,-.18f,1.38f);
        tree(3.91f,300.1f,4.17f,15,.88f,1.14f,1.54f);
        tree(26.91f,262.3f,8.43f,3,.91f,-1.41f,1.61f);
        tree(25.78f,259.21f,9.61f,4,1.23f,.78f,1.23f);
        tree(19.89f,270.71f,6.46f,8,1.12f,.63f,1.34f);
        tree(16.36f,266.81f,4.72f,15,.93f,-.38f,1.38f);
        tree(18.06f,238.13f,9.44f,6,1.14f,-.41f,1.31f);
        // Sparse mature firs above the exposed granite fin.
        tree(30.66f,279.84f,9.34f,3,1.27f,1.81f,1.32f);
        tree(25.11f,281.06f,14.36f,15,.83f,2.43f,1.01f);
        tree(28.52f,293.27f,16.81f,13,.78f,-1.71f,1.16f);
        tree(31.54f,295.48f,8.4f,2,1.21f,.4f,1.72f);
        tree(32.49f,300.91f,12.63f,4,.94f,.17f,1.39f);
        tree(28.27f,307.42f,13.87f,8,1.07f,-1.9f,1.43f);
        tree(8.38f,214.77f,9.2f,12,.74f,.71f,1.29f);
        tree(4.28f,228.31f,5.88f,9,.81f,.49f,1.46f);
        // Lower, brighter trees on the floor of the opening ravine.
        tree(-14.83f,205.29f,6.37f,12,1.58f,.78f,1.51f);
        tree(-15.23f,201.67f,5.21f,4,1.36f,1.31f,1.38f);
        tree(-14.76f,194.34f,5.49f,15,1.44f,1.08f,1.53f);
        tree(-17.81f,212.39f,6.66f,2,1.41f,.34f,1.47f);
        tree(-18.91f,277.52f,11.41f,3,.75f,.84f,1.27f);
        tree(-18.71f,284.61f,12.16f,5,.68f,1.28f,1.31f);
        tree(-18.04f,293.89f,13.14f,8,.74f,-1.71f,1.46f);
        tree(-17.53f,295.81f,13.96f,2,.94f,-1.1f,1.13f);
        // A low stand follows the granite, then two individual stunted
        // trees above the junction of the exposed seams.
        tree(11.31f,321.82f,21.21f,6,.96f,1.58f,1.27f);
        tree(12.81f,324.78f,18.21f,3,.79f,.74f,1.37f);
        tree(10.74f,312.72f,18.39f,9,.91f,.41f,.86f);
        tree(6.07f,306.41f,4.84f,12,.96f,1.11f,1.29f);
        tree(26.18f,301.8f,16.23f,7,.97f,-.64f,1.4f);


        tree(27.46f,289.94f,12.17f,9,.94f,.38f,.93f);
        tree(4.3f,322.11f,14.1f,14,.91f,.23f,1.31f);
        tree(-7.88f,41.12f,24.4f,6,.64f,-.89f,.84f);
        tree(-8.3f,47.31f,24.2f,4,.53f,-.59f,.86f);
        tree(-9.3f,50.89f,22.8f,12,.55f,.54f,1.03f);
        tree(-14.63f,58.14f,27.8f,2,.66f,.14f,1.21f);
        tree(-13.1f,66.31f,19.3f,9,.62f,-1.8f,.91f);
        // Larger individual conifers break the skyline of the approach.
        auto west=[&](float x,float z,float h,int id,float width,float angle){
            V pos=WesternSpur::face(x,z)-Y*.29f;
            float station=max(7.f,z*.68f);
            grove.push_back({-35.f,station,pos,h,width,angle,id,V(40,48,22)*.92f,0,shapes[id].radius*h});
        };
        west(9.4f,96.3f,26.7f,3,1.16f,.89f);
        west(10.2f,112.3f,25.9f,4,.91f,-1.48f);
        west(15.51f,102.8f,19.1f,15,1.07f,1.37f);
        west(21.6f,120.1f,19.7f,6,.99f,.02f);
        west(28.7f,129.4f,17.6f,14,.92f,1.09f);
        west(-34.f,32.31f,26.1f,12,1.11f,.44f);
    }
    void trunk(Plant const& p,Flora const& f,Buffer& g,Camera const& cam,Space const& pose)const{
        bool dead=p.type==10||p.type==11;
        int sectors=dead?28:16;
        V prev[32],cur[32];
        float ratio=clamp(p.color.y/50.f,.46f,1.33f);
        V bark=dead?V(63,30,26):V(54,40,32);
        if(p.type==13)bark=V(21,17,16);
        if(p.type==14)bark=V(53,30,25);
        for(int i=0;i<=16;i++){
            float v=i/16.f;
            float radius=p.radius*powf(max(.03f,1.f-v),dead?(p.type==11&&p.w<.7f?.37f:.13f):.72f)*(1.f+.21f*step(.16f,.0f,v));
            V c=pose.at(f.stem(v)*V(p.h*p.w,p.h,p.h*p.w));
            for(int j=0;j<sectors;j++){
                float a=tau*j/sectors;
                V radial=pose.world({cosf(a),0,sinf(a)});
                V offset=(i==16&&dead)?Y*p.h*noise(j*1.76f,p.type)*.025f:V();
                cur[j]=cam.from(c+radial*radius*(1.f+.12f*noise(i*.61f,j))+offset);
            }
            if(!i){std::memcpy(prev,cur,sizeof(cur));continue;}
            for(int j=0;j<sectors;j++){
                int k=(j+1)%sectors;
                float a=tau*(j+.5f)/sectors;
                V radial=pose.world({cosf(a),0,sinf(a)});
                float light=dot(radial,road.basis(p.s).world(sunlight(p.s)));
                float val=(.13f+.19f*v+.87f*sat(.16f+light))*(1.f+.45f*noise(j+12.4f,i*.41f));
                if(dead)val=(val+.075f)*(.89f+.8f*noise(j*1.27f,i*.17f));
                V color=V(2,2,4)+bark*(val*ratio);
                g.triangle(cam,{prev[j],color},{prev[k],color},{cur[k],color},BRUSH);
                g.triangle(cam,{prev[j],color},{cur[k],color},{cur[j],color},BRUSH);
            }
            std::memcpy(prev,cur,sizeof(cur));
        }
    }
    void render(const Shot& shot,Buffer& g)const{
        const auto& cam=shot.cam;
        float kx=.51f*cam.w/cam.f,ky=.51f*cam.h/cam.f;
        Visibility visible(g);
        struct Visit{float depth;const Plant *plant;};
        vector<Visit> queue;
        queue.reserve(grove.size()/3);
        for(auto const& p:grove){
            if(p.s<shot.s-22.f&&p.x> -34.f)continue;
            V a=cam.from(p.root),b=a+cam.local(Y)*p.h;
            float extent=p.type<shrub?p.h*p.w*.41f:p.w*1.67f;
            if(visible.hidden(cam,a,b,extent))continue;
            queue.push_back({a.z,&p});
        }
        std::sort(queue.begin(),queue.end(),[](Visit a,Visit b){return a.depth<b.depth;});
        int nDrawn=0;
        for(auto item:queue){
            auto const& p=*item.plant;
            if(nDrawn==105||nDrawn==280||nDrawn==633){visible.update(g);nDrawn++;}
            const auto& f=shapes[p.type];
            bool pine=p.type<shrub;
            float height=p.h,width=pine?p.h*p.w:p.w;
            float radius=pine?width*.24f:width*1.5f;
            V origin=cam.from(p.root);
            if(origin.z+radius<.45f||fabsf(origin.x)>kx*origin.z+radius*1.36f||
               origin.y>ky*origin.z+radius*1.43f||origin.y+height<-ky*origin.z-radius)continue;
            float projected=height*cam.f/max(.6f,origin.z);
            float dim=projected/cam.scale;
            if(dim<1.f)continue;
            if(nDrawn>100&&visible.hidden(cam,origin,origin+cam.local(Y)*height,
                pine?height*p.w*.41f:width*1.67f))continue;
            ++nDrawn;
            Basis b=Basis{}.yaw(p.angle);
            V A=cam.local(b.x)*width,B=cam.local(b.y)*height,C=cam.local(b.z)*width;
            auto cameraPoint=[&](V q){return origin+A*q.x+B*q.y+C*q.z;};
            if(pine){
                trunk(p,f,g,cam,Space(b,p.root));
                if(dim>58){
                    for(auto const& l:f.branches){
                        V a=cameraPoint(l.a),z=cameraPoint(l.b);
                        if(min(a.z,z.z)<.54f)continue;
                        if(a.y>ky*a.z&&z.y>ky*z.z)continue;
                        V pa=cam.projectCam(a),pb=cam.projectCam(z);
                        if(max(pa.x,pb.x)<0||min(pa.x,pb.x)>=g.w||min(pa.y,pb.y)>=g.h||max(pa.y,pb.y)<0)continue;
                        float r=l.r*height*cam.f*pa.z;
                        if(r<.47f&&p.type<9)continue;
                        g.line(pa,pb,max(.45f,r),max(.30f,l.q*height*cam.f*pb.z),l.color);
                    }
                }
            }
            float lift=.97f+.21f*noise(p.s*.76f,p.x*.53f);
            if(p.type==12)lift*=.84f;
            if(p.s>207.f&&p.x>0)lift*=.87f+.39f*noise(p.s*.25f,p.x*.19f);
            if(p.s<145.f&&p.x<0)lift*=1.57f;
            V dark=pine?V(2.3f,3.1f,7.1f):V(5,6,8);
            V hue=p.color*lift;
            if(pine)hue*=1.17f+.37f*noise(p.root.x*.093f,p.root.z*.081f);
            auto layer=[&](vector<Tuft>const& buds,vector<FoliageGroup>const& groups,float radiusScale,float minRadius,float strength,float recess){
                float reach=max(height,width)*cam.f*radiusScale;
                for(auto const& group:groups){
                    V center=cameraPoint(group.p);
                    float bound=group.r*max(height,width)*1.16f;
                    if(center.z+bound<.48f||fabsf(center.x)>kx*center.z+1.39f*bound||fabsf(center.y)>ky*center.z+1.21f*bound)continue;
                    if(nDrawn>100&&visible.hidden(cam,center,center,bound))continue;
                    for(int i=group.first;i<group.end;i++){
                    auto const& q=buds[i];
                    V c=cameraPoint(q.p);
                    if(c.z<.49f||fabsf(c.x)>kx*c.z+.23f||fabsf(c.y)>ky*c.z+.22f)continue;
                    V p3=cam.projectCam(c);
                    float r=reach*q.r*p3.z;
                    if(r<minRadius)continue;
                    V color=dark+hue*(max(.009f,q.k)*strength);
                    float seed=q.p.x*39.14f+q.p.y*129.37f+q.p.z*14.71f;
                    g.foliage(p3,max(.44f,min(r,76.f)),1.f/cam.f,color,pine?FIR:SAGE,seed,recess);
                    if(recess==0&&r>.61f){
                        V end=cameraPoint(q.p+q.axis);
                        if(end.z>.46f)g.line(p3,cam.projectCam(end),min(r*.62f,1.37f),.25f,color*.98f);
                        if(r>1.03f){
                            float ang=seed*13.08f;
                            V xy=A*std::cos(ang)+C*std::sin(ang);
                            V d=(xy*.73f+B*.34f)*q.r;
                            if(end.z>.48f&&end.z+d.z>.48f)g.line(p3,cam.projectCam(end+d),min(r*.436f,.91f),.18f,color*1.23f);
                        }
                    }
                    }
                }
            };
            layer(f.coarse,f.low,pine?1.f:1.14f,0,.95f,.66f);
            if(dim>(pine?23.f:3.f))layer(f.medium,f.mid,pine?1.14f:.89f,.14f,1.14f,.25f);
            if(dim>(pine?93.f:12.f))layer(f.fine,f.hi,1.17f,.21f,1.15f,0.f);
        }
        understory.draw(shot,g);
    }
};

inline V clusterTint(V base,V p,int kind,float dist){
    float scale=kind==FIR?14.f:23.f;
    float grit=noise(p*scale)+.71f*noise(p*(scale*2.34f));
    float light=.95f+.59f*grit;
    if(dist<24)light+=.29f*noise(p*(scale*4.11f));
    V tone=base*light;
    return tone;
}
