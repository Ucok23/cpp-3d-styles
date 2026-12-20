#pragma once
#include "optics.hpp"
// Small-scale world-space surface finish. The pigment field is synthesized on
// construction. Its lattice is periodic, but walls use different projections.
struct Facades{
    static constexpr int side=512;
    vector<V> stucco=vector<V>(side*side);
    Facades(){
        auto cell=[](float x,float y,U mask,U seed){
            U i=U(int(x)),j=U(int(y));
            x=fade(x-i);y=fade(y-j);
            auto at=[&](U a,U b){return rnd(seed+(a&mask)*2573+(b&mask)*4813)-.5f;};
            return mix(mix(at(i,j),at(i+1,j),x),mix(at(i,j+1),at(i+1,j+1),x),y);
        };
        for(int j=0;j<side;++j)for(int i=0;i<side;++i){
            float u=float(i)/side,v=float(j)/side;
            V n;
            for(int k=0;k<6;++k){
                float hz=8<<k;
                float f=1.f/(1+.34f*k);
                n.x+=cell(u*hz,v*hz,U(hz)-1,2417*k)*f;
                n.y+=cell(u*hz,v*hz,U(hz)-1,5944*k+53291)*f;
                n.z+=cell(u*hz,v*hz,U(hz)-1,311*k+98314)*f;
            }
            stucco[i+j*side]=n;
        }
    }
    V sample(float x,float y)const{
        int u=int(floorf(x)),v=int(floorf(y)),i=u&(side-1),j=(v&(side-1))*side;
        int a=(i+1)&(side-1),b=(j+side)&(side*side-1);
        x-=u;y-=v;
        return mix(mix(stucco[i+j],stucco[a+j],x),mix(stucco[i+b],stucco[a+b],x),y);
    }
    V shade(const Raster& frame,const Shot& s,int i,int j,float inv,V c)const{
        // Reconstruct the metre-space hit and local orientation before either
        // lens distortion or integration over the train's shutter interval.
        float z=1/inv;
        constexpr float k=Shot::samplesPerPixel;
        float m=z/(850*s.field*k);
        float x=s.eyeX+(i+frame.jitterX-872*k)*m+s.travel*((j+frame.jitterY)/k-346+s.horizon-445)/720;
        float h=s.eyeY-(j+frame.jitterY-346*k)*m;
        float finish=frame.finish(i,j)*z;
        float edge=0,under=0,sideF=0,roof=0;
        if(j>=18&&i>=10&&j<frame.invZ.h-9&&i<frame.invZ.w-10){
            auto dz=[&](int dx,int dy){return (frame.invZ(i+dx,j+dy)-inv)*z*z;};
            float h1=dz(-1,0),h2=dz(1,0),v1=dz(0,-1),v2=dz(0,1);
            float slant=min(fabsf(h1),fabsf(h2))/m;
            float tilt=min(fabsf(v1),fabsf(v2))/m;
            sideF=smooth(.38f,.93f,slant);
            roof=smooth(.42f,.92f,tilt);
            auto cavity=[&](float f,float k){
                return sat((f-k*.33f)*5)*sat(1-.44f*f);
            };
            float gate=1-.76f*roof;
            under=gate*(.30f*cavity(dz(0,-2),2*m)+.31f*cavity(dz(-1,-5),4*m)+.23f*cavity(dz(2,-9),5*m)+.16f*cavity(dz(-2,-16),9*m));
            edge=.39f*cavity(max(h1,h2),m)+.25f*cavity(max(v1,v2),m)+.36f*cavity(max(dz(-4,0),dz(4,0)),4*m);
        }
        float w=mix(x,z,sideF),v=mix(h,z,roof);
        V dust=sample(w*67.1f+z*11.71f,v*69.1f+x*2.44f);
        V streak=sample(w*115.1f+h*.7f,v*6.47f+z*7.1f);
        V grime=sample(w*12.3f+z*3.41f,h*10.8f+z*2.74f);
        float age=grime.x+.24f*streak.z;
        float drip=sat(streak.y*.61f+.16f)*(.51f+.69f*sat(age));
        float high=1-.49f*smooth(31.f,96.f,z);
        float light=1+.114f*dust.x*high+.063f*age-.156f*drip;
        float lime=sat(.36f+streak.x*.75f+age*.39f);
        light+=.077f*dust.z*lime*high;
        light*=1-.48f*under-.247f*edge;
        light*=.93f+.069f*smooth(1.1f,5.6f,h);
        // Chalk, rain streaks and a little lichen in the tile courses.
        c*=light;
        c+=V(4.3f,2.1f,-.7f)*(grime.y*high);
        c+=V(.8f,2.6f,1.4f)*(dust.z*roof*high);
        if(finish>1.5f){
            // Subpixel transfer function of a rolled tile edge. Use its projected
            // size, not the reference, to attenuate frequencies above Nyquist.
            float du=.16f,dv=.31f;
            if(i>0&&j>0&&i+1<frame.invZ.w&&j+1<frame.invZ.h){
                auto delta=[&](int u,int v){
                    float depth=frame.invZ(u,v);
                    if(depth<=0||frame.finish(u,v)<=0)return 1.f;
                    return abs(frame.finish(u,v)/depth-finish);
                };
                du=min(delta(i-1,j),delta(i+1,j));
                dv=min(delta(i,j-1),delta(i,j+1));
            }
            float area=(du*du+dv*dv)*k*k;
            float fall=sat((.53f-area)*2.29f);
            bool glazed=finish>252;
            float row=finish-(glazed?256:0)+streak.y*(glazed?.004f:.012f);
            float across=frame.crossfall(i,j)*z;
            float ridge=across+.018f*streak.z;
            float phase=fract(row);
            float stagger=(int(row)&1)?.417f:0.f;
            float roll=fract(ridge+stagger);
            U brick=U(int(floorf(ridge+stagger)))*6371u+U(int(row))*1811u;
            float rain=rnd(brick)-.5f;
            float u=2*PI*(row-.082f),v=2*PI*roll;
            float wave=cosf(u),tiny=sinf(u);
            float fine=smooth(.009f,.08f,area);
            float hip=(.089f+.102f*fine)*wave*fall;
            hip+=(.053f*tiny-.064f*fall*(2*wave*wave-1))*fall;
            float crease=1-smooth(.032f,.113f,min(roll,1-roll));
            float groove=sat(1-6.3f*m*k);
            float patina=(rnd(U(int(row)))-.5f)*.071f+.094f*rain;
            c*=1+hip+patina+.057f*groove*cosf(v+.31f)-.22f*groove*crease;
            // One flank of each glazed roll mirrors a strip of moving sky.
            // The cut edge toward the adjacent row is in warm local shade.
            float aim=(s.eyeX-x)*inv;
            float glint=sq(sq(max(0.f,cosf(v-.41f+aim*2.3f))));
            float facet=sq(max(0.f,wave-.07f));
            float sheen=(.67f+1.1f*glint)*facet*fall;
            c+=V(3.4f,5.7f,6.1f)*sheen*high;
            c+=V(1.36f,2.48f,3.72f)*(.68f+.34f*dust.z)*smooth(33,9,z);
            c+=V(6.5f,1.9f,-3.5f)*(rain*high);
            c-=V(8,9,10)*(sat(1-6.8f*phase)*fall);
            if(glazed){
                // These blue tiles have a curved wet bevel. A narrow strip
                // faces the bright sky while the next sees the dark eave.
                // Use the projected width to integrate very fine reflection
                // lobes instead of letting them alias as the lens moves.
                float glaze=fall*smooth(.017f,.068f,area);
                float crest=wave*.891f+tiny*.43f;
                float mirror=.74f+.26f*glint;
                float coat=.94f+.13f*dust.y-.11f*drip;
                float lambert=1.f+.061f*crest*glaze;
                c*=lambert;
                float incident=glaze*mirror*coat;
                float shine=crest*(1.f+.46f*smooth(15,10,z));
                c+=V(15.3f,20.8f,21.8f)*(incident*shine);
                float blue=.4f+.69f*sat(crest);
                c+=V(9.f,10.8f,13.f)*(incident*blue);
                c=vmax(c,V(6,9,10));
            }
        } else if(finish<-.5f){
            float ux=(i/k-872)/(850*s.field);
            float az=finish< -1.5f?1.f-abs(ux):ux;
            float q=sample(az*370.f+h*.4f+z*.5f,h*19.1f+az*8.3f).y;
            float band=sample(az*1353.f+x*.2f,h*3.5f).z;
            float fresnel=.071f+.15f*sq(az);
            float wet=mix(1.f,.63f,under);
            float head=smooth(.48f,.18f,abs(fract(3.51f*h+.27f*az)-.5f));
            V reflection=V(29,36,47)+V(44,52,61)*(q+band*.58f)+V(19,27,31)*head;
            c+=reflection*fresnel*wet;
            if(finish<-2.5f){
                // Frosted stairwell glass reflects the pale cloudbank with a
                // broad grazing lobe and softly diffuses the unlit interior.
                float haze=ga((ux-.213f)/.43f);
                float streak=sample(az*121.f+h*1.1f,h*9.7f+az*1.53f).x;
                c+=V(2,9,8)+V(9,12,14)*(haze+.217f*streak);
                c=mix(c,V(58,86,77),.17f);
            }
        }
        return vmax(V(2,3,4),c);
    }
};
