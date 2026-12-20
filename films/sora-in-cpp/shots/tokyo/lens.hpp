#pragma once
#include "wet.hpp"
struct Lens {
    Film& f;
    Film streak;
    vector<V>tmp,sharp,inner;
    Lens(Film& f):f(f),streak(f.w/4,f.h/4),tmp(f.w*f.h){}
    // Two directional box integrals make a soft, compact point-spread function.
    void blur(Film& src,int r,int passes=1){
        int w=src.w,h=src.h;
        float weight=1.f/(2*r+1);
        for(int k=0;k<passes;k++){
            for(int j=0;j<h;j++){
                auto line=src.rgb.data()+j*w;
                auto buf=tmp.data()+j*w;
                V sum=line[0]*float(r+1);
                for(int i=1;i<=r;i++)sum+=line[i];
                for(int i=0;i<w;i++){
                    buf[i]=sum*weight;
                    sum+=line[min(i+r+1,w-1)]-line[max(i-r,0)];
                }
            }
            for(int j=0;j<h;j++){
                auto dest=src.rgb.data()+w*j;
                auto a=tmp.data()+w*min(j+r,h-1),b=tmp.data()+w*max(j-r-1,0);
                if(j==0){
                    for(int i=0;i<w;i++){
                        V sum=b[i]*float(r+1);
                        for(int l=1;l<=r;l++)sum+=b[w*l+i];
                        dest[i]=sum*weight;
                    }
                }else{
                    auto prev=dest-w;
                    for(int i=0;i<w;i++)dest[i]=prev[i]+(a[i]-b[i])*weight;
                }
            }
        }
    }
    void bloom(const Performance& p){
        for(int j=0;j<streak.h;j++)for(int i=0;i<streak.w;i++){
            V sum;
            for(int b=0;b<4;b++)for(int a=0;a<4;a++){
                V c=f.at(i*4+a,j*4+b);
                float k=smooth(102,259,max(c.x,max(c.y,c.z)));
                sum+=c*k;
            }
            streak.at(i,j)=sum*(1.f/16);
        }
        blur(streak,max(1,int(1.34f*f.s+.5f)),2);
        auto add=[&](float intensity){
            for(int j=0;j<f.h;j++)for(int i=0;i<f.w;i++){
                V glow=streak.sample((i-1.5f)*.25f,(j-1.5f)*.25f);
                f.at(i,j)+=glow*intensity;
            }
        };
        add(p.close?.126f:.198f);
        blur(streak,max(2,int(3.65f*f.s+.5f)),2);add(p.close?.077f:.109f);
        // A small part of the light is scattered through the damp air over
        // the two receding avenues, well outside the defocus disc.
        blur(streak,max(3,int(7.87f*f.s+.5f)),2);
        add(.051f+.051f*smooth(10,30,p.t));
    }
    // Integrate very small, high-radiance sources over the defocused aperture.
    // A tiny source crossing a shop jamb loses energy and changes shape as
    // it is obscured. Large wall signs stay on the broad defocus curve.
    void pointSpread(const Performance& p){
        float radius=f.s*(2.64f+.86f*min(3.f,p.scale));
        float area=1.f/(PI*radius*radius);
        int size=int(ceilf(radius+.51f));
        for(int j=0;j<f.h;j++){
            float v=(j+.5f)/f.h-.5f;
            for(int i=0;i<f.w;i++){
                int index=j*f.w+i;
                V c=sharp[index];
                if(c.y<189.f&&c.x<236.f)continue;
                V soft=inner[index];
                float amount=lum(c)-lum(soft);
                if(amount<11.f)continue;
                float u=(i+.5f)/f.w-.5f;
                float blade=1.f-.27f*(u*u+v*v);
                float far=smooth(237,61,f.z[index]);
                float r=radius*blade*(.83f+.17f*far);
                float strength=smooth(11,121,amount)*smooth(173,296,lum(c));
                V tint=V(pos(c.x-119),pos(c.y-133),pos(c.z-151))*area*(.79f*strength);
                float edge=r+.5f,innerR=sq(max(0.f,r-.57f));
                float inv=.83f/r;
                int ymin=max(0,j-size),ymax=min(f.h-1,j+size);
                int xmin=max(0,i-size),xmax=min(f.w-1,i+size);
                for(int y=ymin;y<=ymax;y++){
                    float h=sq(y-j);
                    float fall=edge*edge-h;
                    if(fall<=0)continue;
                    for(int x=xmin;x<=xmax;x++){
                        float k=sq(x-i);
                        if(k>=fall)continue;
                        float w=(k+h<innerR)?1.f:clamp01((fall-k)*inv);
                        f.rgb[y*f.w+x]+=tint*w;
                    }
                }
            }
        }
    }
    void streetFocus(const Performance& p){
        if(p.close){
            float hunting=g((p.frame-1561.3f)/13.6f);
            float radius=max(1.f,f.s*(1.37f+.39f*min(3.f,p.scale)+.54f*hunting));
            int r=int(radius);
            bool rack=p.t>51.7f;
            sharp=f.rgb;
            blur(f,r,2);
            // Fractional radii avoid a pop in the bokeh during the dolly.
            inner=f.rgb;
            f.rgb=sharp;
            blur(f,r+1,2);
            for(size_t k=0;k<f.rgb.size();k++)f.rgb[k]=mix(inner[k],f.rgb[k],radius-r);
            pointSpread(p);
            if(rack){
                float focus=1.e6f/(p.cam.eye.z-38.f);
                float active=smooth(51.7f,56.9f,p.t);
                for(size_t k=0;k<f.rgb.size();k++){
                    float distance=abs(f.z[k]/focus-1);
                    float inFocus=smooth(.97f,.11f,distance);
                    f.rgb[k]=mix(f.rgb[k],sharp[k],active*inFocus*.73f);
                }
            }
        }else{
            // Preserve a focused foreground. Small point lights in the distance
            // stretch into disks as the sensor tracks the oncoming actor.
            int r=max(1,int(f.s*.74f+.46f));
            sharp=f.rgb;blur(f,r);
            for(size_t k=0;k<f.rgb.size();k++){
                float z=f.z[k];
                float scattering=.72f*smooth(141,24,z);
                float damp=.11f+.78f*scattering;
                sharp[k]=mix(sharp[k],f.rgb[k],damp);
            }
            int b=max(1,int(f.s*1.54f+.37f));
            blur(f,b);
            for(size_t k=0;k<f.rgb.size();k++){
                float z=f.z[k];
                float haze=.67f*smooth(49,11,z)+.21f*smooth(104,52,z);
                f.rgb[k]=mix(sharp[k],f.rgb[k],haze);
            }
        }
    }
    void emulsion(const Performance& p){
        // Scatter a small amount of light around the actor's sharp silhouette.
        // The focus rack follows the cheek during the pivot. Loose, rearward
        // strands and wet leather are further from the current focal plane.
        if(!p.close)return;
        sharp=f.rgb;
        blur(f,max(1,int(f.s*.53f+.49f)));
        inner=f.rgb;
        blur(f,max(1,int(f.s*1.69f+.47f)));
        float look=p.head(-32.f*sinf(DEG*p.headTurn),-8.f,77.f).z;
        float near=1000.f/(p.cam.eye.z-look);
        float miss=1.48f*g((p.frame-1577.3f)/5.14f)+.83f*g((p.frame-1551.17f)/2.61f);
        float turn=g((p.frame-1562.3f)/12.14f);
        // A circle of confusion grows linearly with inverse depth. The lens
        // follows the sunglasses, briefly losing focus during the sudden tilt.
        for(int i=0;i<(int)f.rgb.size();i++){
            float depth=f.z[i];
            if(depth<=0){f.rgb[i]=mix(sharp[i],inner[i],.109f);continue;}
            float fabric=f.label[i]==Part::body?.47f+.61f*turn:0.f;
            float radius=abs(depth-near)*10.11f+miss+fabric+.38f*turn;
            float a=.29f+.63f*smooth(.11f,1.26f,radius);
            float b=.76f*smooth(.96f,2.73f,radius);
            f.rgb[i]=mix(mix(sharp[i],inner[i],a),f.rgb[i],b);
        }
    }
    void finish(const Performance& p){
        // Soft response at bright edges, modest field falloff and a cool grade.
        emulsion(p);
        for(int j=0;j<f.h;j++){
            float y=j/float(f.h)-.5f;
            for(int i=0;i<f.w;i++){
                int k=f.w*j+i;
                float x=i/float(f.w)-.5f;
                V c=f.rgb[k];
                V a=f.atEdge(i-1,j),b=f.atEdge(i+1,j),e=f.atEdge(i,j-1),h=f.atEdge(i,j+1);
                float focus=p.close?.67f:.39f;
                c=mix(c,(a+b+e+h)*.25f,focus);
                float vignette=1-(p.close?.156f:.245f)*(sq(x)+sq(y));
                float grain=(rnd(k*381u)+rnd(k+int(p.frame)*1981u)-1);
                V tone=(c-V(7.9f,7.2f,6.8f))*V(1.039f,1.043f,1.071f)+V(5,6,10);
                tone*=vignette;
                if(p.close){
                    float y=.2126f*tone.x+.7152f*tone.y+.0722f*tone.z;
                    float toe=.53f*smooth(36,6,y);
                    float middle=6.6f*g((y-126)/74.f);
                    tone*=1-toe+middle/(16.f+pos(y));
                    tone-=V(6,8,10)*smooth(183.f,243.f,y);
                }
                tone+=V(2.51f,2.71f,2.94f)*grain;
                tmp[k]=tone;
            }
        }
        f.rgb.swap(tmp);
    }
};
inline void reflectBoots(Film& mirror,const Performance& p,const District& l){
    if(p.close||p.t>25.5f)return;
    mirror.clearDepth();
    Camera cam=p.cam;
    Draw d(mirror,cam);
    Wardrobe actor(d,p);
    float y=actor.ground();
    d.cam.eye.y=2*y-cam.eye.y;d.cam.sy=2*l.sky-cam.sy;
    actor.legs();actor.skirt();
}
inline void contact(Film& f,const Performance& p){
    if(p.close||p.t>25.5f)return;
    Draw d(f,p.cam);
    Wardrobe actor(d,p);
    for(float side:{-1.f,1.f}){
        auto st=actor.footprints(side);
        auto shoe=st.foot(0,-94,58);
        V c=d.proj(V(shoe.x,actor.ground(),shoe.z));
        float rx=173*c.z*p.cam.lens*f.s/1000,ry=rx*.39f;
        int lx=max(0,int(c.x-2.6f*rx)),rx1=min(f.w-1,int(c.x+2.6f*rx));
        int ly=max(0,int(c.y-2.6f*ry)),ry1=min(f.h-1,int(c.y+2.6f*ry));
        for(int j=ly;j<=ry1;j++)for(int i=lx;i<=rx1;i++){
            float x=(i-c.x)/rx,y=(j-c.y)/ry;
            float a=gauss(x,y)*(.22f+.24f*st.weight)+gauss(x*2.3f,y*2.6f)*(.08f+.55f*st.weight);
            f.at(i,j)*=1-a*.93f;
        }
    }
}
