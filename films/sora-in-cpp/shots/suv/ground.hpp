#pragma once
#include "truck.hpp"
#include "east_face.hpp"
#include "shade.hpp"
#include "washed_road.hpp"
#include "strata.hpp"
#include "opening.hpp"
// The road is a swept height surface. Width, cambers and rock shelves
// follow the same arc coordinate that drives the body, tires and dust.
inline float roadLeft(float s){
    constexpr float w[]={3.55f,4.78f,6.11f,6.86f,7.19f,7.74f,6.87f,6.35f,6.18f,5.59f,5.29f,5.14f,5.31f,5.54f,4.76f,4.28f,4.27f,4.32f,4.81f,5.03f,4.69f,4.19f,3.95f,3.83f,4.04f};
    return -sample(w,road.elapsed(s))+.122f*noise(s*.29f,213)+.035f*noise(s*2,63);
}
inline float roadRight(float s){
    constexpr float w[]={2.43f,1.72f,1.36f,1.52f,1.67f,2.52f,2.71f,2.34f,1.97f,1.69f,1.88f,1.86f,1.79f,2.19f,2.28f,2.28f,2.32f,2.21f,2.28f,2.27f,2.39f,2.18f,1.61f,1.73f,2.54f};
    float lip=sample(w,road.elapsed(s))+.17f*noise(s*.31f,50)+.089f*noise(s*1.3f,64);
    // At the exit the retreating bank has let a thin fan of decomposed
    // granite spill out on the track. Small rills split the upper edge.
    float shoulder=window(209.36f,212.89f,235.64f,240.6f,s);
    float fan=window(210.44f,213.49f,217.02f,219.93f,s);
    float edge=2.517f+.37f*fan+.12f*noise(s*.49f,46)+.087f*noise(s*1.89f,93);
    return mix(lip,edge,shoulder);
}
inline float hillside(float x,float s,float l,float r){
    float crossSlope=road.bank(s)+.006f*sinf(s*.21f)+.006f*sinf(.049f*s);
    float h=x*crossSlope-.003f*sq(clamp(x,-4.f,4.f));
    h+=.019f*noise(x*.94f,s*.61f)+.008f*noise(x*2.45f,s*2.79f);
    h+=.005f*noise(x*6.83f,s*4.41f);
    float d=max(x-r,l-x);
    if(d<.32f){
        float t=road.elapsed(s);
        h+=step(.32f,-.25f,d)*CrossSection(s,t).relief(x,s,t);
    }
    if(d>-.29f){
        float width=step(-.29f,.43f,d);
        float t=road.elapsed(s);
        float macro=fbm(x*.31f,s*.25f,4,.48f);
        float tab=fbm(x*1.48f+s*.82f,s*1.06f,4,.51f);
        float local=.37f*macro+.24f*tab+.093f*noise(x*6.47f,s*7.23f);
        float broad=fbm(x*.061f,s*.042f,3,.57f);
        float rise=0;
        if(x<0){
            float shoulder=step(3.8f,1.35f,t);
            float amount=1.14f*shoulder-.84f;
            float distance=max(0.f,d);
            rise=distance*(amount+.14f*broad)+step(0.f,3.5f,d)*.55f*shoulder;
            rise+=min(1.f,d*.11f)*(1.29f*macro+3.35f*broad)+step(.48f,4.5f,d)*step(22.f,8.f,s)*1.98f;
            rise*=mix(.79f,1.2f,step(5.f,7.f,t));
            // A shallow ditch turns to the outer lip of the gorge.
            rise-=.17f*window(-.23f,.41f,.66f,1.72f,d)*shoulder;
            // The wood on the first outside shoulder sits on a low bench.
            // A gully begins below the standing trunk at station 33.
            float bench=window(15.f,27.f,36.f,66.f,s)*step(4.7f,9.7f,d);
            rise+=2.77f*bench;
            rise-=.39f*step(1.1f,4.f,d)*window(-21.f,-6.f,11.f,19.f,s);
            rise+=step(6.f,17.f,d)*window(31.f,48.f,63.f,91.f,s)*4.31f;
            float verge=window(155.f,184.f,265.f,306.f,s);
            float turn=window(206.f,218.f,241.f,251.f,s);
            float terrace=verge*(.54f+.094f*turn)+window(56.f,68.f,89.f,101.f,s)*.53f;
            terrace+=window(262.f,275.f,294.f,313.f,s)*.37f;
            // A shelf near the crown of the ravine is broken by seasonal
            // washouts. The deeper gully remains visible between clumps.
            float lip=max(0.f,d);
            rise+=terrace*(min(10.f,lip)+step(0.f,2.4f,lip)*.49f);
            rise+=verge*step(.52f,3.17f,lip)*(1.17f*broad+.38f*macro);
            rise-=verge*window(186.f,194.f,200.f,205.f,s)*step(.34f,4.47f,d)*1.7f;
            float shelf=window(190.7f,195.5f,201.65f,205.3f,s);
            rise-=shelf*(step(.02f,.31f,d)*1.64f+step(.39f,2.76f,d)*1.31f);
            rise-=window(285.f,298.f,341.f,357.f,s)*step(.19f,3.71f,d)*1.03f;
            rise+=window(251.f,263.f,273.f,289.f,s)*step(.07f,1.37f,d)*.39f;
            rise+=window(183.f,195.f,201.f,206.f,s)*step(5.2f,10.9f,d)*1.53f;
            rise+=window(191.8f,194.3f,201.44f,204.71f,s)*step(1.53f,3.89f,d)*1.74f;
            rise-=window(276.f,293.f,307.f,319.f,s)*step(1.61f,5.04f,d)*1.16f;
            rise+=turn*window(2.3f,5.13f,11.7f,14.68f,d)*.63f;
            rise+=window(209.f,221.f,253.f,267.f,s)*window(.04f,.78f,1.85f,2.7f,d)*.27f;
        }else{
            float first=step(6.1f,4.55f,t);
            float high=window(6.f,8.f,10.85f,14.f,t);
            float rise0=1.02f+first*.61f+high*.28f+.31f*noise(s*.22f,15);
            float depth=max(0.f,d);
            rise=min(depth,1.23f)*rise0+max(0.f,depth-1.23f)*(.562f+.27f*high-.223f*first);
            rise+=step(.7f,3.42f,d)*(.64f*macro+.97f*broad);
            rise+=step(2.f,13.f,d)*(1.15f*macro+4.5f*broad);
            rise+=step(9.f,31.f,d)*(.54f*high-.68f*first-.87f*step(11.f,18.f,t))*max(depth-9.f,0.f)*.46f;
        }
        if(x>0){
            // A ridgeline lies above the road cut, with gullies separating
            // the open spurs. The road is partially hidden on the far side.
            float rib=fbm(s*.048f+d*.024f,d*.031f);
            float cap=17.7f+5.2f*rib+9.5f*window(9.2f,12.f,16.6f,19.f,t)
                             +5.7f*window(17.1f,19.4f,22.7f,25.f,t);
            rise+=step(1.0f,7.f,d)*d*(.214f*window(7.8f,10.8f,19.4f,22.8f,t)+.042f*step(3.f,7.f,t));
            rise+=step(1.4f,9.4f,d)*2.2f*window(11.5f,14.4f,20.3f,25.7f,t);
            // Two crossing sets of joints. Outer beds break into ledges
            // where the cut intersects the dip of the bedding plane.
            float seam=(x*.67f-s*.23f)+.21f*noise(x*.45f,s*.53f)+.8f*broad;
            float fault=step(.09f,.21f,frac(seam))-frac(seam);
            float joints=frac(s*.641f+x*.887f+.22f*macro);
            float slip=step(.36f,.56f,joints)-joints;
            float revealed=step(.3f,1.9f,d)*(.22f+.58f*step(-.4f,.24f,broad));
            rise+=revealed*(fault*.19f+slip*.13f)*step(-.08f,.31f,macro);
            rise+=step(3.1f,8.f,d)*window(210.f,224.f,277.f,293.f,s)*(.76f*macro+.91f);
            float shelf=window(199.f,224.f,278.f,314.f,s);
            if(shelf>.001f){
                // The sunny spur beyond the hairpin falls much less steeply
                // than the road cut itself. It carries long beds of shale.
                float crossfall=.396f+.121f*noise(s*.045f,d*.055f);
                float spur=min(d,1.45f)*.98f + max(0.f,d-1.45f)*crossfall;
                spur+=step(1.1f,4.3f,d)*.82f;
                spur+=step(1.f,5.3f,d)*(.40f*macro+.55f*broad);
                spur+=step(3.5f,12.f,d)*(.69f*macro+2.6f*broad+1.01f*rib);
                spur+=revealed*(fault*.17f+slip*.11f)*step(-.09f,.25f,macro);
                float relief=step(2.1f,8.2f,d)*window(218.f,231.f,255.f,273.f,s);
                spur+=relief*(.99f+.64f*noise(.27f*d-.097f*s,s*.041f));
                rise=mix(rise,spur,shelf*step(1.08f,4.61f,d));
                cap=mix(cap,31.f+6.f*rib,shelf);
            }
            // The crag above the road has a seam of exposed pale granite.
            rise-=step(.9f,4.7f,d)*window(136.f,146.f,156.f,173.f,s)*2.3f;
            rise-=step(1.3f,4.8f,d)*window(111.f,119.f,127.f,134.f,s)*.84f;
            float roll=step(cap-1.2f,cap+9.f,d);
            rise-=roll*max(0.f,d-cap)*.85f;
            rise=Stone::field(rise,x,d,s,macro,tab);
            local*=1.f-.63f*Fault::reach(s,d);
        }
        if(x<0)rise+=window(214.f,222.f,250.f,268.f,s)*window(-.1f,.31f,1.2f,2.4f,d)*.38f;
        if(x<0&&s<76.f){
            float mass=Bench::field(rise,d,s,macro,broad);
            float k=step(4.12f,11.5f,s)*step(50.f,41.2f,s)*step(9.7f,6.5f,d);
            local*=.53f+.47f*step(29.f,73.f,s)-.19f*k;
            rise=mass;
        }
        if(x>0&&s<102.f){
            // The broken, steep, partly undercut wall above the opening
            // rain gutter, then a lighter cut of crushed granite.
            float core=window(.07f,.41f,1.07f,1.91f,d);
            float block=fbm(s*.62f,d*.91f,3,.67f);
            float moss=fbm(s*.26f,d*.33f,4,.61f);
            local+=step(64.f,39.f,s)*core*(.23f*block+.36f*moss);
            float cap=window(12.f,19.f,38.f,51.f,s)*step(.09f,.72f,d);
            rise+=cap*(.26f+.73f*moss+.38f*block);
            rise+=window(57.f,61.f,64.f,72.f,s)*step(.05f,1.12f,d)*1.38f;
            float granite=window(67.f,74.f,84.f,97.f,s);
            rise-=granite*(.39f*core+.31f*step(.05f,.61f,d));
            local*=1.f-granite*core*.51f;
        }
        h+=width*(rise+local);
    }
    return h;
}
inline float height(float x,float s){return hillside(x,s,roadLeft(s),roadRight(s));}
inline V surface(float x,float s){return road.point(x,s,height(x,s));}
struct Landscape {
    static constexpr float ds=.122f;
    static constexpr float s0=-13.f;
    vector<float> xs;
    vector<Vertex> grid;
    int rows,cols;
    Landscape(){
        for(float x=-33;x<46;){
            xs.push_back(x);
            if(fabsf(x)<8)x+=.058f;
            else if(fabsf(x)<16)x+=.24f;
            else x+=.53f;
        }
        cols=int(xs.size());rows=(433.f-s0)/ds;
        grid.resize(cols*rows);
        for(int i=0;i<rows;i++){
            float s=s0+i*ds;V c=road.center(s),r=road.right(s);
            float left=roadLeft(s),right=roadRight(s);
            for(int j=0;j<cols;j++){
                float x=xs[j],y=hillside(x,s,left,right);
                grid[i*cols+j]={c+r*x+Y*y,{x,s,0}};
            }
        }
        skylight.build([&](float x,float s){
            int col=min(cols-1,int(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin()));
            int row=clamp(int((s-s0)/ds+.5f),0,rows-1);
            return grid[row*cols+col].p.y;
        });
        vector<V> previous(cols),current(cols);
        for(int i=0;i<rows;i++){
            float s=s0+i*ds;SunSpace::Projection projection(s);
            for(int j=0;j<cols;j++){
                auto const& a=grid[i*cols+j];
                current[j]=projection.at(a.a.x,s,a.p.y-road.center(s).y);
            }
            if(i)for(int j=1;j<cols;j++){
                sunSpace.triangle(previous[j-1],previous[j],current[j]);
                sunSpace.triangle(current[j],current[j-1],previous[j-1]);
            }
            current.swap(previous);
        }
        for(int i=0;i<rows;i++){
            float s=s0+i*ds; V sun=road.basis(s).world(sunlight(s));
            for(int j=0;j<cols;j++){
                auto& a=grid[i*cols+j];
                V dx=grid[i*cols+min(j+1,cols-1)].p-grid[i*cols+max(0,j-1)].p;
                V dz=grid[min(i+1,rows-1)*cols+j].p-grid[max(0,i-1)*cols+j].p;
                V n=unit(cross(dz,dx));
                a.a.z=dot(n,sun);
            }
        }
    }
    void project(Shot const& shot,Buffer& g)const{
        const Camera& cam=shot.cam;
        vector<Vertex> prev(cols),curr(cols);
        int begin=max(0,int((shot.s-11-s0)/ds));
        // All the way through to the far saddle. Keeping the entire
        // surface prevents the horizon moving across the roots of trees.
        int end=rows-1;
        float kx=.507f*cam.w/cam.f,ky=.507f*cam.h/cam.f;
        for(int i=begin;i<=end;i++){
            const auto* row=grid.data()+i*cols;
            for(int j=0;j<cols;j++)curr[j]={cam.from(row[j].p),row[j].a};
            if(i!=begin){
                for(int j=1;j<cols;j++){
                    Vertex a=prev[j-1],b=prev[j],c=curr[j],d=curr[j-1];
                    float z=max(max(a.p.z,b.p.z),max(c.p.z,d.p.z));
                    if(z<.43f)continue;
                    if(min(min(a.p.x,b.p.x),min(c.p.x,d.p.x))>z*kx||
                       max(max(a.p.x,b.p.x),max(c.p.x,d.p.x))<-z*kx||
                       min(min(a.p.y,b.p.y),min(c.p.y,d.p.y))>z*ky||
                       max(max(a.p.y,b.p.y),max(c.p.y,d.p.y))<-z*ky)continue;
                    g.triangle(cam,a,b,c,EARTH);g.triangle(cam,c,d,a,EARTH);
                }
            }
            prev.swap(curr);
        }
    }
};
inline V groundColor(V attr,V p,Shot const& shot,Truck const& car,bool &movingShadow,int mineralType=EARTH){
    float x=attr.x,s=attr.y,t=road.elapsed(s),light=attr.z;
    float L=roadLeft(s),R=roadRight(s);
    float u=x-L,v=R-x,edge=min(u,v);
    float distance=max(0.f,s-shot.s+6);
    float texture=step(30,6,distance);
    float n=noise(x*2.11f,s*.94f),nn=noise(x*8.75f,s*4.46f),n3=noise(x*28.55f,s*22.9f);
    float grain=0;
    if(texture>.03f)grain=texture*noise(x*62.f,s*53.84f);
    float w=mix(1.0f,1.021f,step(10.8f,12.5f,t))-.052f*step(15.2f,18.37f,t);
    float under=0,cast=1,ao=1;
    if(s-shot.s<6.5f&&fabsf(x)<4.5f){
        V q=shot.track.from(p);
        cast=car.penumbra(q);movingShadow|=cast<.982f;
        float dx=max(0.f,fabsf(q.x)-.71f),dz=max(0.f,fabsf(q.z-2.05f)-1.79f);
        under=step(1.1f,.0f,dx*dx+dz*dz);
        ao=1-.83f*under;
    }
    float ridge=mineralType==EARTH?step(-.14f,.09f,-edge+n*.052f+nn*.163f+n3*.077f+grain*.065f):1.f;
    V c;
    if(ridge<1){
        Aggregate gravel(x,s,t,u,v,n,nn,n3,grain,texture);
        c=gravel.color;
        float clear=clearing(x,s);
        // Fine road powder settles towards the bottom of the two ruts.
        // The top of the apron is softer red clay, ungraded near its lip.
        float clay=step(15.48f,18.36f,t);
        float grind=step(-2.27f,-3.14f,x+.13f*n);
        float settled=clay*grind*step(.11f,.58f,u)*step(-.36f,.14f,n+.49f*nn);
        V compact=V(184,164,142)+V(16,15,14)*(noise(x*1.24f,s*.51f)+.38f*nn+.44f*grain);
        c=mix(c,compact,settled*.61f);
        float nextBend=window(292.f,298.f,362.f,384.f,s);
        clear=mix(clear,.999f,nextBend*.91f);
        c+=V(22,19,14)*nextBend;
        float diffuse=cast*clear*sat(.57f+.463f*light);
        V shade=V(8,11,17)+V(4,5,7)*(1-cast)*.54f;
        shade+=V(12,13,16)*(window(14.2f,14.7f,15.3f,15.7f,t)*(1.f-clear));
        shade+=V(4,4,6)*(step(7.2f,0.f,t)+step(13.7f,18.f,t));
        shade*=.93f+.22f*clear+.09f*(1-cast);
        shade+=V(8,11,14)*(1.f-cast)*(.51f+.46f*step(14.41f,15.76f,t));
        V toe=shade*(.83f+.24f*n+.09f*n3);
        // Integrate the finite solar disc in linear light. The material
        // remains visible through the partial shadow under an opening.
        V incident=mix(toe,c,clear*sat(.57f+.463f*light));
        if(cast>.001f&&cast<.999f)c=record(mix(irradiance(toe),irradiance(incident),cast))*ao;
        else c=mix(toe,c,diffuse)*ao;
    }
    if(ridge>0){
        float altitude=p.y-road.center(s).y;
        float d=-edge;
        float east=x>0?1.f:0.f;
        float rugged=step(.22f,1.19f,d);
        float valley=(1.f-east)*step(2.41f,6.9f,t);
        float loose=(1.f-east)*step(4.87f,2.91f,t);
        float broad=fbm(x*.32f+s*.081f,s*.27f,4,.58f);
        float terrain=fbm(x*.67f,s*.61f,3);
        // The strike of the exposed layers bends as the road turns.
        float plane=p.y*.79f-p.z*.127f-p.x*.428f+.076f*broad;
        float gouge=fbm(plane*3.63f,p.z*.67f+p.x*.82f,4,.52f);
        float fracture=fbm(plane*11.32f,p.z*2.91f+p.x*3.19f,4,.57f);
        float strata=step(.097f,.012f,fabsf(gouge+.24f*fracture));
        float chips=step(.037f,.004f,fabsf(fracture+.24f*grain));
        float wet=step(-.213f,.18f,broad+.29f*terrain+.13f*gouge);
        float earth=step(-.26f,.014f,terrain+.49f*broad-.41f*n+.14f*n3);
        V rock=mix(V(132,102,78),V(150,142,128),wet);
        V soil=mix(V(148,119,90),V(196,176,139),wet);
        float mineral=step(.07f,.75f,rugged*(.62f+.68f*terrain)+.2f*gouge);
        if(mineralType==SCHIST)rock=V(89,80,82);
        if(mineralType==GRANITE)rock=V(146,136,124);
        if(mineralType==QUARTZ)rock=V(202,153,114);
        if(mineralType==RUST)rock=V(143,109,73);
        if(mineralType==CHALK)rock=V(249,221,181);
        if(mineralType!=EARTH)mineral=.95f;
        float moss=step(.08f,.43f,broad-.34f*terrain+.38f*n+.24f*nn+.19f*n3);
        float granite=window(5.24f,6.01f,7.24f,7.93f,t)*east;
        float lip=step(.36f,.99f,d+.21f*nn+.14f*n+.069f*n3);
        float foot=step(3.9f,1.29f,d);
        if(mineralType==EARTH){
            rock=mix(rock,V(122,117,111),granite*foot);
            soil=mix(soil,V(196,155,111),granite*foot);
            mineral=mix(mineral,lip,granite*foot);
        }
        V base=mix(soil,rock,mineral);
        V needles=mix(V(79,84,50),V(151,142,96),earth);
        base=mix(base,needles,moss*(.59f+.33f*(1.f-east))*(1.f-granite));
        base+=V(1,.94f,.86f)*(24*broad+27*terrain+17*n+21*nn+49*n3+64*grain);
        base+=V(1,.98f,.95f)*((52*gouge+52*fracture-26*strata-26*chips)*mineral);
        if(mineralType==EARTH){
            if(loose>.001f)base=mix(base,Bench::pigment(d,s,n,nn,n3,grain,broad),loose);
        }
        // Occlusion is evaluated at the actual exposed layer, including
        // rocks above the underlying gridded cut.
        float occluder=sunSpace.direct(x,s,altitude,.067f,.976f);
        float gap=1.f;
        float canyon=window(7.21f,8.26f,11.12f,12.38f,t)*step(10.f,4.09f,d);
        float inner=window(11.7f,12.54f,14.79f,16.13f,t)*step(4.64f,1.27f,d);
        float spurs=window(15.52f,16.47f,18.36f,19.66f,t)*step(2.69f,1.09f,d);
        spurs+=window(17.24f,17.76f,18.22f,19.03f,t)*step(5.27f,1.45f,d)*.89f;
        float crevice=window(18.42f,19.44f,20.76f,21.97f,t)*step(4.42f,1.98f,d);
        float cast=sat(canyon+inner+spurs+crevice);
        if(east)gap*=sq(1.f-cast);
        if(east)gap*=1.f-.985f*window(4.01f,4.67f,4.96f,5.73f,t)*step(3.64f,.91f,d);
        if(east)gap*=1.f-.99f*window(13.85f,14.31f,15.23f,15.51f,t)*step(8.93f,2.7f,d);
        if(!east){
           gap*=1.f-.80f*step(1.6f,8.2f,d)*valley;
           gap*=1.f-.984f*window(185.f,193.f,202.91f,209.7f,s)*step(-.31f,.081f,d);
        }
        float exposure=occluder*gap;
        if(east&&s<79.f){
            float root=window(-.43f,.31f,.86f,1.62f,d)*step(72.f,44.f,s);
            float undercut=window(3.2f,8.5f,19.3f,49.4f,s);
            exposure*=1.f-root*(.98f-.17f*undercut);
            base=mix(base,V(104,68,46)+V(1,.96f,.93f)*(19.f*nn+31.f*n3+47.f*grain),root*.62f);
        }
        float shade=shadeMap(x,s);
        float sky=skylight(x,s);
        float localVista=clamp(sky,.08f,1.f);
        float cavity=(.45f+.55f*earth)*(.61f+.39f*localVista)*(1-.77f*shade);
        float bounce=step(3.7f,.21f,d)*(.74f+.26f*step(6.64f,4.19f,t));
        float diffuse=sat(.034f+.97f*light);
        if(mineralType==EARTH)diffuse=mix(diffuse,.98f,loose*.47f);
        V value=illuminate(base,exposure*diffuse*(1-.57f*shade),
            cavity*sq(localVista)*(1.f-.66f*cast),bounce*(1-.76f*cast));
        if(east&&s<85.f){
            float foot=step(1.24f,.36f,d)*step(77.f,64.f,s);
            value*=1.f-foot*.49f;
            value+=V(4,1,5)*step(46.f,61.f,s);
        }
        if(east&&s>223.f&&s<306.f){
            float slope=step(1.94f,5.73f,d)*window(223.f,236.f,289.f,306.f,s);
            float gravel=window(227.f,234.1f,241.6f,255.3f,s+.12f*d+.8f*terrain);
            float crown=window(263.f,278.f,287.f,304.f,s+.26f*d+.66f*terrain);
            float moss=step(.014f,.32f,terrain+broad*.49f+.33f*n+.24f*nn+.14f*n3);
            V grain=mix(V(128,112,87),V(184,127,77),gravel);
            grain=mix(grain,V(146,143,86),sat(crown*.7f+moss*.59f));
            float rill=step(.17f,.023f,fabsf(gouge));
            grain+=V(1,.95f,.81f)*(46.f*nn+63.f*fracture+43.f*terrain+32.f*broad-17.f*rill+17.f*n);
            float glow=step(.16f,.74f,light)*(.47f+.36f*exposure)+.14f*exposure;
            float bare=mineralType==EARTH?1.f:.29f;
            value=mix(value,grain*glow,slope*bare*(.37f+.24f*exposure));
        }
        if(east&&s>202&&s<315&&mineralType!=EARTH){
            float striation=fbm(s*2.74f+x*.55f,x*.67f,3,.49f);
            float filament=fbm(s*7.79f+x*1.12f,x*1.26f,3,.53f);
            float rib=step(.044f,.007f,fabsf(striation+.36f*filament));
            float ridge=step(.43f,.17f,fabsf(striation+.42f*fracture));
            float black=step(.087f,.009f,fabsf(frac(s*.91f+x*.044f+.19f*striation)-.36f));
            value*=.83f+.22f*ridge-.24f*black+.27f*striation+.19f*filament;
            value+=V(34,32,28)*(rib*.57f*exposure);
        }
        float notch=window(7.31f,8.06f,8.53f,9.32f,t)*east*step(8.4f,2.2f,d);
        value+=V(11,10,17)*notch;
        if(mineralType==QUARTZ)value+=V(31,18,13)*(.94f+.58f*fracture+.41f*light+.24f*terrain);
        if(mineralType==CHALK){
            V color=V(247,217,174)+V(1,.97f,.84f)*(41*fracture+28*terrain+27*grain);
            value=illuminate(color,clearing(x,s)*sat(.226f+.77f*light),.47f,.41f);
        }
        if(east&&s>195.f&&s<291.f){
            float edgeLight=window(195.f,205.f,264.f,291.f,s)*step(.74f,2.1f,d);
            value=mix(value,base*(.24f+.48f*sat(light+.18f))+.08f*value,edgeLight*exposure*.38f);
            value+=V(14,9,6)*window(.12f,.47f,1.1f,1.8f,d);
        }
        if(east){
            value=EasternRib::shade(value,x,s,d,light,exposure,mineralType);
            // Strong sky fill in the shadowed cut. Broader exposed beds
            // alternate with nearly black slate on the higher slope.
            float spur=window(209.f,225.f,305.f,325.f,s)*step(2.27f,6.31f,d);
            float luma=(value.x+value.y*2.f+value.z)*.25f;
            float bounce=step(38.f,84.f,luma);
            V contrast=(value-V(9.4f,10.4f,8.9f))*(1.24f+.14f*bounce);
            value=mix(value,contrast,spur);
        }
        if(east&&s>188.f){
            float bench=window(195.f,204.f,224.f,239.f,s)*step(8.6f,2.4f,d);
            float lee=window(227.f,238.f,288.f,306.f,s)*step(4.24f,1.29f,d);
            value=mix(value,V(6,5,9)+V(31,28,27)*max(.0f,terrain+.42f*n),sat(.73f*bench+.57f*lee));
        }
        if(east){
            float talus=window(150.f,158.f,216.f,236.f,s)*step(7.1f,2.71f,d);
            V slate=V(1,2,5)+value*V(.39f,.54f,.69f);
            value=mix(value,slate,talus*step(83.f,16.f,value.y));
        }
        if(!east){
            float light=window(173.f,179.f,201.f,205.f,s)*step(1.05f,2.77f,d);
            value=mix(value,base*(.79f+.29f*terrain),light*.83f);
        }
        c=mix(c,value,ridge);
    }
    // Blue skylight filters through the deep cut before the track
    // emerges into the warm reflection from the next wall.
    float dark=step(66.f,7.f,c.y);
    float canyon=window(123.f,131.f,148.f,159.f,s)*step(-2.1f,.16f,x);
    c=mix(c,c*V(.61f,.77f,.96f)+V(.36f,1.41f,4.76f),dark*canyon);
    return c*w;
}
// The horizon has a thin layer of cool haze above the western valley.
// Terrain is geometric, including the three distant ranges.
inline V skyline(V ray){
    V direction=unit(ray);
    float az=atan2f(direction.x,direction.z),elevation=asinf(direction.y);
    float west=step(-.46f,-1.14f,az);
    float horizon=mix(-.037f,-.201f,west);
    float h=elevation-horizon;
    float inversion=step(.054f,.004f,h+.0061f*noise(az*11.6f,14.f));
    float haze=step(.222f,.013f,h);
    float cleft=step(-.89f,-.53f,az);
    V blue=V(103,163,234)+V(17,19,21)*cleft;
    V rayleigh=mix(blue,V(165,216,271),haze);
    float n=fbm(az*12.58f,elevation*66.2f,5,.53f);
    float cloud=step(.021f,.006f,fabsf(h-.006f+.018f*n));
    V mist=mix(V(204,212,239),V(254,246,235),cloud*.61f);
    rayleigh=mix(rayleigh,mist,inversion*(.86f+.14f*cloud));
    if(h<-.013f)rayleigh=mix(rayleigh,V(113,135,163),step(-.012f,-.067f,h));
    return rayleigh;
}
