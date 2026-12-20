#pragma once
#include "portrait.hpp"

// Unoccluded illumination is carried in linear intensity units. A rectangle of
// office windows contributes a broad reflection, individual fluorescent tubes
// make narrower lobes. The lamps drift behind and above the actor as she walks.
struct WardrobeLight final : MeshReceiver {
    array<tissue::Bank,4> sources;
    V origin{0,-474,11};
    float t=0,finish=0;
    Mat B;
    bool ready=false;
    void begin(const Performance& p){
        t=p.t;finish=p.throwBack;B=p.torso;
        float left=.14f*sinf(.87f*t)+.06f*sinf(1.7f*t);
        float right=.16f*sinf(.91f*t-.74f);
        float night=smooth(16,28,t);
        float warm=g((t-.4f)/1.91f)+g((t-22.5f)/1.61f);
        float fade=1-.48f*finish;
        int size=p.close?896:640;
        sources[0].aim({-.97f,.64f,.54f+left},V(.79f,.83f,.94f),.23f,size);
        sources[1].aim({.16f,.41f,.89f},V(.39f,.49f,.69f),.54f,size);
        sources[2].aim({.92f,.49f,.31f+right},V(.29f,.45f,.71f),.31f,size);
        sources[3].aim({-.88f,.37f,-.49f},V(.74f,.57f,.49f)+V(.75f,.06f,.005f)*warm,.17f,size);
        for(auto &lamp:sources)lamp.scale=size/1210.f;
        ready=true;
    }
    void accept(int m,int n,const V* p)override{
        for(auto &light:sources){
            array<V,81> triangles[2];
            for(int j=0;j<=n;j++){
                auto curr=triangles[j&1].data();auto prev=triangles[(j+1)&1].data();
                for(int i=0;i<=m;i++){
                    curr[i]=light.project(p[j*(m+1)+i]-origin);
                    if(i&&j){
                        light.tri(prev[i-1],prev[i],curr[i]);
                        light.tri(curr[i],curr[i-1],prev[i-1]);
                    }
                }
            }
        }
    }
    float transmittance(V p,V n,int i)const{
        if(!ready)return 1;
        auto &l=sources[i];
        float noL=dot(l.n,n);
        if(noL<-.21f)return 0;
        float occ=l.visibility(p+n*.78f-origin,n,max(.14f,noL));
        return occ*(.19f+.81f*smooth(-.21f,.07f,noL));
    }
    V incident(V p,V n,float wrap=.03f)const{
        V irradiance(.041f,.058f,.087f);
        for(int i=0;i<4;i++){
            float h=dot(sources[i].n,n);
            if(h+wrap>0)irradiance+=sources[i].energy*(transmittance(p,n,i)*(h+wrap)/(1+wrap));
        }
        return irradiance;
    }
    static float distribution(float slope,float alpha){
        float a=alpha*alpha;
        return a*a/sq(a+max(0.f,slope));
    }
    static float fresnel(float cosine,float ior=.044f){
        float x=1-clamp01(cosine);
        return ior+(1-ior)*pow4(x)*x;
    }
    static V output(V e){
        auto tone=[](float c){
            float gamma=sqrtf(pos(c));
            return 255*(gamma<.84f?gamma:.84f+.215f*(1-expf(-4.73f*(gamma-.84f))));
        };
        return V(tone(e.x),tone(e.y),tone(e.z));
    }
    // A narrower blue fluorescent bank across the approach lights the
    // supple upper sleeve. Its near-black return makes compression ridges
    // alternate between cool sheen and grazing shadow as the elbow folds.
    V kidskin(V p,V n,V view,float u,float v)const{
        float gloss=.93f+.06f*sn(u*14,v*21);
        V fill=leather(p,n,view,.48f,.51f,.003f);
        V q=B.local(p-B.o);
        V tangent=unit(cross(n,Y)),bitangent=cross(tangent,n);
        float a=sn(q.x*.046f+q.z*.043f,q.y*.048f);
        float b=sn(q.x*.074f+q.z*.083f,q.y*.073f);
        V N=unit(n+tangent*(.0131f*a)+bitangent*(.0124f*b));
        V R=N*(2*dot(N,view))-view;
        float f=fresnel(dot(N,view),.043f);
        auto tube=[&](V axis,float width,float hh,float top,float slant){
            axis=unit(axis);
            float a=dot(R,axis);
            float q=R.x*axis.z-R.z*axis.x+(R.y-top)*slant;
            float tilt=pos(abs(R.y-top)-hh);
            return distribution(sq(q),width)*distribution(sq(tilt),.25f)*smooth(-.13f,.2f,a);
        };
        float near=.19f+.89f*transmittance(p,N,0);
        float ceiling=.24f+.85f*transmittance(p,N,1);
        float right=.21f+.77f*transmittance(p,N,2);
        float left=tube({-.73f,0,.68f},.334f,.39f,.11f,.13f);
        float top=tube({.11f,0,.86f},.214f,.24f,.25f,-.113f);
        float rightEdge=tube({.79f,0,.54f},.111f,.39f,.21f,.117f);
        float sharp=tube({-.43f,0,.79f},.114f,.42f,.17f,.091f);
        float bounce=pow4(pos(dot(R,unit(V(-.42f,-.83f,.71f)))));
        V light=V(.169f,.496f,1.42f)*left*near;
        light+=V(.17f,.48f,1.13f)*top*ceiling;
        light+=V(.12f,.35f,.87f)*rightEdge*right;
        light+=V(.31f,.73f,1.35f)*sharp*near;
        light+=V(.045f,.099f,.211f)*bounce;
        float roll=.93f+.29f*smooth(.87f,.99f,v);
        float horizon=pow8(pos(dot(R,unit(V(-.29f,.17f,.96f)))));
        float wall=pow8(pos(dot(R,unit(V(-.74f,.29f,-.67f)))));
        float sign=pow8(pos(dot(R,unit(V(-.17f,-.81f,.64f)))));
        light+=V(.17f,.47f,.91f)*horizon*ceiling;
        light+=V(.071f,.158f,.329f)*wall*near;
        light+=V(.079f,.16f,.39f)*sign*ceiling;
        light*=3.94f;
        light*=.82f+.36f*smooth(-.73f,.23f,R.y);
        V energy=fill*fill*(1.f/(255*255))+light*(gloss*f*roll);
        return output(energy);
    }
    V leather(V p,V n,V view,float gain,float lacquer,float azure)const{
        V q=B.local(p-B.o);
        float signedX=q.x+.43f*q.z*copysignf(1.f,q.x);
        float height=q.y;
        float leather=sn(signedX*.069f,height*.043f);
        float pore=sn(signedX*.24f,height*.23f,347);
        float scar=sn(.061f*signedX+.024f*height,.51f*leather+.057f*height,947);
        float alpha=clamp(.171f+.043f*pore+.039f*leather+.058f*azure,.103f,.33f);
        V tx=unit(cross(Y,n)),ty=cross(n,tx);
        V norm=unit(n+tx*(.036f*leather+.018f*pore)+ty*(.037f*scar-.015f*pore));
        V R=norm*(2*dot(view,norm))-view;
        float NV=clamp01(dot(view,norm));
        float F=fresnel(NV);
        float edge=smooth(.49f,-.21f,NV);
        float horizon=smooth(-.38f,.22f,R.y);
        float above=smooth(.33f,.91f,R.y);
        V dye=V(.00206f,.00319f,.00613f);
        dye+=V(.026f,.097f,.22f)*azure;
        dye*=1+.097f*leather+.081f*scar+.039f*pore;
        V reflected=V(.017f,.028f,.056f)*(.21f+.37f*horizon+above)*F;
        V diffuse(.133f,.165f,.219f);
        float vis[4];
        for(int i=0;i<4;i++){
            auto& L=sources[i];
            float cos=dot(L.n,norm);
            vis[i]=transmittance(p,norm,i);
            vis[i]=.076f+.924f*vis[i];
            if(cos<-.19f)continue;
            V half=unit(L.n+view);
            float dotH=clamp01(dot(norm,half));
            float fall=distribution(1-dotH*dotH,alpha+.07f*L.spread);
            float ha=fresnel(dot(half,L.n));
            float geo=smooth(-.19f,.12f,cos);
            diffuse+=L.energy*(pos(.86f*cos+.14f)*vis[i]);
            reflected+=L.energy*(ha*fall*geo*vis[i]*.36f);
        }
        // Vertical boxes are convolved with the GGX NDF along their short axis.
        // The broad cool return breaks up into smaller white highlights at seams.
        auto strip=[&](V axis,float y,float width,float hs,float slope=0.f){
            V plane=unit(V(axis.x,0,axis.z));
            float lateral=R.x*plane.z-R.z*plane.x+slope*(R.y-y);
            float depth=R.x*plane.x+R.z*plane.z;
            float d=pos(abs(R.y-y)-hs);
            float w=width+.61f*alpha;
            return smooth(-.06f,.17f,depth)*distribution(lateral*lateral,w)*distribution(d*d,.31f+alpha);
        };
        float movement=.13f*sinf(.89f*t+.31f)+.047f*sinf(2.33f*t);
        float side=.12f*sinf(t*.73f+.3f);
        float booth=strip({-.788f,0,.61f+movement},.19f,.197f,.36f,.079f);
        float slab=strip({.712f,0,.71f+side},.34f,.121f,.31f,-.13f);
        float blue=strip({-.23f+side,0,.94f},.53f,.083f,.17f,.03f);
        float rim=strip({-.88f,0,-.72f+movement},.1f,.067f,.34f,.118f);
        float hard=strip({.91f,0,-.34f+movement},.17f,.044f,.34f,-.087f);
        float ribs=.66f+.34f*smooth(.31f,.15f,abs(fract(R.y*5.34f+movement)-.4f));
        float boundary=g((R.y-.54f+.07f*R.x)*9.68f);
        float bounce=smooth(.18f,.86f,-R.y);
        reflected+=V(.61f,.98f,1.42f)*(booth*F*vis[0]*ribs);
        reflected+=V(.29f,.63f,1.18f)*(slab*F*vis[2]);
        reflected+=V(.29f,.51f,.87f)*(blue*F*vis[1]);
        reflected+=V(1.4f,1.16f,.94f)*(rim*F*vis[3]);
        reflected+=V(.27f,.49f,.82f)*(hard*F*vis[2]);
        reflected+=V(.52f,.71f,.91f)*(boundary*F*booth*vis[0]);
        reflected+=V(.07f,.12f,.19f)*(F*bounce);
        float neon=g((t-.43f)*.81f)+g((t-22.3f)*1.32f);
        float right=smooth(12,56,q.x);
        reflected+=V(2.43f,.173f,.043f)*(neon*right*F*above*vis[2]);
        // Coloured facings retain the highlights but break them into a large lobe.
        float skyField=pow4(pos(dot(R,unit(V(-.52f,.47f,.67f)))));
        float blueField=pow8(pos(dot(R,unit(V(.72f,.29f,.66f)))));
        float rear=pow16(pos(dot(R,unit(V(-.64f,.38f,-.67f)))));
        float stripLight=g((R.x+.67f)*6.3f)*smooth(.81f,.26f,abs(R.y-.093f));
        reflected+=V(.013f,.029f,.061f)*(skyField*vis[0]+1.47f*blueField*vis[2]);
        reflected+=V(.019f,.029f,.044f)*(stripLight*vis[0]);
        reflected+=V(.112f,.109f,.079f)*(rear*(vis[3]+.17f));
        float flash=pow8(pos(dot(R,unit(V(.16f,.79f,-.62f)))));
        reflected+=V(.94f,.031f,.005f)*flash*neon*right;
        V response=dye*diffuse+reflected*(1.33f*lacquer*(1-.43f*clamp01(azure)));
        response+=V(.00031f,.00034f,.00085f);
        return output(response*sq(gain));
    }
};
