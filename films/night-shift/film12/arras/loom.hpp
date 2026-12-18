#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <utility>
#include <vector>
#include "../../common/ext_float.hpp"

// A small embroidery workroom.  The drawing primitives are lengths of wool,
// not filled shapes.  The cutting of the lengths takes place in motif space,
// before a figure is reflected, galloped, or photographed through the lens.
namespace arras {
using std::sin, std::cos, std::abs, std::sqrt, std::min, std::max, std::floor;
constexpr float pi=3.14159265359f, tau=2*pi;
inline float clamp(float x){return x<0?0:x>1?1:x;}
inline float smooth(float x){x=clamp(x);return x*x*(3-2*x);}
inline float ease(float a,float b,float x){return smooth((x-a)/(b-a));}
inline float bell(float t,float a,float b,float c,float d){return ease(a,b,t)*ease(d,c,t);}
inline float sq(float x){return x*x;}
inline float fract(float t){return t-floor(t);}
inline float lerp(float a,float b,float u){return a+u*(b-a);}
inline unsigned hash(unsigned v){
    v^=v>>16; v*=0x7feb352du; v^=v>>15; v*=0x846ca68bu; return v^(v>>16);
}
inline float rnd(unsigned n){return (hash(n)>>8)*(1.f/(1<<24));}
inline float wig(unsigned n){return 2*rnd(n)-1;}
inline float noise(int k,float x){
    int i=(int)floor(x);return lerp(wig(unsigned(k)+i),wig(unsigned(k)+i+1),smooth(x-i));
}
struct V{
    float x=0,y=0;
    constexpr V()=default;
    constexpr V(float x,float y):x(x),y(y){}
    constexpr V operator-() const{return {-x,-y};}
    constexpr V operator+(V p) const{return {x+p.x,y+p.y};}
    constexpr V operator-(V p) const{return {x-p.x,y-p.y};}
    constexpr V operator*(float f) const{return {x*f,y*f};}
    constexpr V operator/(float f) const{return {x/f,y/f};}
    V &operator+=(V p){x+=p.x;y+=p.y;return *this;}
    V &operator-=(V p){x-=p.x;y-=p.y;return *this;}
};
inline V operator*(float f,V p){return p*f;}
inline V lerp(V a,V b,float u){return a+(b-a)*u;}
inline V perp(V v){return {-v.y,v.x};}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y;}
inline float norm2(V a){return dot(a,a);}
inline float len(V a){return sqrt(norm2(a));}
inline V unit(V a){return a/max(.00001f,len(a));}
inline V polar(float a,float s=1){return {cos(a)*s,sin(a)*s};}
inline V rot(V a,float t){float s=sin(t),c=cos(t);return {a.x*c-a.y*s,a.x*s+a.y*c};}
inline float ang(V a){return atan2f(a.y,a.x);}
inline V bez(V a,V b,V c,V d,float t){
    float u=1-t; return a*(u*u*u)+b*(3*u*u*t)+c*(3*u*t*t)+d*(t*t*t);
}
struct P:std::vector<V>{
    using std::vector<V>::vector;
    P& l(V a){push_back(a);return *this;}
    P& q(V a,V d,int n=8){
        V u=back();for(int i=1;i<=n;i++){float t=float(i)/n;push_back(lerp(lerp(u,a,t),lerp(a,d,t),t));}return *this;
    }
    P& c(V a,V b,V d,int n=12){
        V u=back();for(int i=1;i<=n;i++)push_back(bez(u,a,b,d,float(i)/n));return *this;
    }
    P& close(){return l(front());}
    P line(float f0,float f1)const;
};
inline P oval(V c,float rx,float ry,float a=0,int n=28){
    P p;p.reserve(n);V u=polar(a,rx),v=polar(a+pi/2,ry);
    for(int i=0;i<n;i++){float t=tau*i/n;p.push_back(c+u*cos(t)+v*sin(t));}return p;
}
inline P leaf(V a,V b,float w,float bend=0){
    V dv=b-a,e=perp(unit(dv));
    return P{a}.c(a+dv*.34f+e*(w+bend),b-dv*.3f+e*(w*.65f+bend),b,7)
               .c(b-dv*.45f+e*(bend-w*.55f),a+dv*.18f+e*(bend-w),a,7);
}
struct Length {
    const P& p;std::vector<float> d;float total=0;
    Length(const P& p):p(p){d.reserve(p.size());d.push_back(0);for(int i=1;i<(int)p.size();++i){total+=len(p[i]-p[i-1]);d.push_back(total);}}
    V at(float z)const{
        if(z<=0)return p.front();
        if(z>=total)return p.back();
        int i=std::upper_bound(d.begin(),d.end(),z)-d.begin();
        return lerp(p[i-1],p[i],(z-d[i-1])/max(.0001f,d[i]-d[i-1]));
    }
};
inline P P::line(float a,float b)const{
    if(size()<2)return *this;
    Length s(*this);a*=s.total;b*=s.total;P p{s.at(a)};
    for(int i=1;i<(int)size();i++)if(s.d[i]>a&&s.d[i]<b)p.push_back((*this)[i]);
    p.push_back(s.at(b));return p;
}
struct X{
    V o={0,0},u={1,0},v={0,1};
    V dir(V p)const{return u*p.x+v*p.y;}
    V operator()(V p) const{return o+dir(p);}
    X sub(V t,float s=1,float a=0,int mirror=1)const{
        V e=polar(a,s);return {(*this)(t),dir(e*mirror),dir(perp(e))};
    }
    float scale() const{return len(u);}
    V inverse(V p)const{V d=p-o;float s=1/norm2(u);return {dot(d,u)*s,dot(d,v)*s};}
};
using C = cxxext::Float4;
inline C rgb(unsigned c){return C{float((c>>16)&255),float((c>>8)&255),float(c&255),0};}
inline C mix(C a,C b,float u){return a+(b-a)*u;}
inline C tint(C c,float f){return c*(1-f)+C{248,229,177,0}*f;}
inline C dye(C c,float f){return c*(1+f)+C{7,5,2,0}*f;}
inline const C ink=rgb(0x263537),dark=rgb(0x282924),peat=rgb(0x4e3b2d),
    woad=rgb(0x34595a),sea=rgb(0x467675),sage=rgb(0x8c9a77),edam=rgb(0xb0b083),
    green=rgb(0x566141),moss=rgb(0x77723c),clay=rgb(0x99412b),rust=rgb(0xb85432),
    madder=rgb(0x922f25),copper=rgb(0xb37447),fawn=rgb(0xbc8b53),
    straw=rgb(0xd8ad5b),gold=rgb(0xce902e),honey=rgb(0xe8bd5f),cream=rgb(0xedd9aa),
    pale=rgb(0xf2e4c4),flax=rgb(0xdbc99f),bone=rgb(0xffefcb),none=C{0,0,0,0};
inline bool present(C c){return c.x!=0||c.y!=0||c.z!=0;}

struct Fibre {
    float light,edge,ply;
};
struct Twist {
    // The helical groove is part of the yarn, not a light drawn across the frame.
    static constexpr int H=192,W=256;
    Fibre map[H][W];
    Twist(){
        for(int y=0;y<H;y++)for(int i=0;i<W;i++){
            float x=(i+.5f)/W*2-1;
            float a=(y+.5f)/H*tau+2.6f*asinf(x);
            float z=sqrt(max(0.f,1-x*x));
            float valley=std::pow(.5f+.5f*cos(a),6.f);
            float hair=(.6f*cos(a*4+4*x)+.43f*cos(a*7+8*x)+.35f*sin(a*11-6*x))*.052f;
            map[y][i]={.82f+.282f*z-.128f*x*x,.201f*x,.054f*sin(a)-.185f*valley+.038f+hair};
        }
    }
};
inline const Twist yarn;
struct Tease {
    virtual bool lift(V& a,V& b,float& w,C& c,unsigned k,float& alpha)=0;
};
struct Frame{
    Tease* unpick=nullptr;
    int W,H;float px;
    std::vector<C> pix;
    Frame(int w,int h):W(w),H(h),px(w/1920.f),pix(size_t(w)*h){}
    inline bool visible(V a,V b,float m=0) const{
        return max(a.x,b.x)+m>=0&&min(a.x,b.x)-m<W&&max(a.y,b.y)+m>=0&&min(a.y,b.y)-m<H;
    }
    inline bool visible(V c,float r)const{return c.x+r>=0&&c.y+r>=0&&c.x-r<W&&c.y-r<H;}
    void stain(V a,V b,float w,float strength){
        V D=b-a;float l=len(D);V d=l>.0001f?D/l:V{1,0};V n=perp(d);
        float r=w*.5f+.4f;if(!visible(a,b,r))return;
        int lx=max(0,int(min(a.x,b.x)-r)),rx=min(W-1,int(max(a.x,b.x)+r));
        int ly=max(0,int(min(a.y,b.y)-r)),ry=min(H-1,int(max(a.y,b.y)+r));
        float yaw=d.x/(d.y==0?.0001f:d.y),span=r/max(.0001f,abs(d.y)),rr=r*r;
        for(int y=ly;y<=ry;y++){
            float dy=y+.5f-a.y;int i=lx,j=rx;
            if(abs(d.y)>.01f){float xx=a.x+yaw*dy; i=max(i,int(xx-span));j=min(j,int(xx+span));}
            if(i>j)continue;
            V t(i+.5f-a.x,dy);float u=dot(d,t),v=dot(n,t);
            for(C* out=pix.data()+size_t(y)*W+i;i<=j;i++,u+=d.x,v+=n.x,out++){
                float k=sq(v)+sq(min(u,0.f)+max(u-l,0.f));
                if(k<rr)*out*=1-strength*sq(1-k/rr);
            }
        }
    }
    // All dimensions below this line are detector pixels.  A strand has a
    // buried tip, an occlusion skirt, a circular section and three plies.
    void strand(V a,V b,float w,C c,unsigned key,float alpha=1,float twist=0,float amplitude=1){
        if(unpick&&!unpick->lift(a,b,w,c,key,alpha))return;
        if(w<.065f||alpha<.002f||!visible(a,b,w+2))return;
        V D=b-a;float l=len(D);V d=l>.0001f?D/l:V{1,0},n=perp(d);
        float r=w*.5f,rim=min(2.3f,.16f*w+.14f),pad=r+.62f+rim;
        float yaw=d.x/(d.y==0?.0001f:d.y),span=pad/max(.0001f,abs(d.y));
        int lx=max(0,int(min(a.x,b.x)-pad)),rx=min(W-1,int(max(a.x,b.x)+pad));
        int ly=max(0,int(min(a.y,b.y)-pad)),ry=min(H-1,int(max(a.y,b.y)+pad));
        if(rx<lx||ry<ly)return;
        float off=float(hash(key)&65535)/65536.f+twist;
        float N=1.f/max(.9f,w),pitch=.78f*N;
        float m=clamp((w-.74f)*.48f),light=-(.49f*n.x+.87f*n.y);
        float glow=.72f+.28f*m;float maxAlpha=min(1.f,w)*alpha;
        float widthNoise=clamp(w*.16f);float shadeMul=alpha*min(.22f,w*.042f);
        float invrim=1/(rim+.66f),distance2=pad*pad;
        C silk={28,25,23,0};
        for(int y=ly;y<=ry;y++){
            float dy=y+.5f-a.y;int i=lx,j=rx;
            if(abs(d.y)>.01f){float xx=a.x+yaw*dy; i=max(i,int(xx-span));j=min(j,int(xx+span));}
            if(i>j)continue;
            V t(i+.5f-a.x,dy);float u=dot(d,t),v=dot(n,t);C* out=pix.data()+size_t(y)*W+i;
            for(;i<=j;i++,u+=d.x,v+=n.x,out++){
                float k=min(u,0.f)+max(u-l,0.f);
                float q=sq(v)+sq(k); if(q>distance2)continue;
                float edge=k==0?abs(v):sqrt(q);
                float ph=(u*pitch+off);float beat=fract(ph);
                float dist=r-edge+amplitude*widthNoise*(.07f-abs(beat-.5f)*.19f);
                float inked=min(maxAlpha,alpha*max(0.f,dist+.5f));
                if(inked<.998f){float f=clamp(1+(dist-.23f)*invrim);
                    *out *= 1-shadeMul*f;}
                if(inked<=0)continue;
                float x=clamp(.5f+v*N);
                const Fibre g=yarn.map[int(beat*(Twist::H-.01f))][int(x*(Twist::W-.01f))];
                float depth=1-.13f*amplitude*clamp(-k*N*2+max(0.f,k*N*4));
                float sheen=(g.light-1+g.edge*light)*glow+g.ply*m;
                C wool=(c+(c+silk)*sheen)*depth;
                float old=out->w;
                float cap=(1.33f-1.18f*sq(2*x-1))*(.89f+.89f*g.ply*m);
                wool.w=max(old*.98f,min(9.f*px,w*(.31f+.44f*cap)+min(w*.39f,old*.52f)));
                *out+= (wool-*out)*inked;
            }
        }
    }
    void write()const{
        std::vector<unsigned char> line(size_t(W)*3);
        for(int y=0;y<H;y++){
            const C* p=pix.data()+size_t(y)*W;auto q=line.data();
            for(int x=0;x<W;x++,p++){
                C c=*p;
                for(int k=0;k<3;k++)*q++=(unsigned char)min(255.f,max(0.f,c[k]+.5f));
            }
            if(fwrite(line.data(),1,line.size(),stdout)!=line.size())exit(3);
        }
    }
};

struct Brush {
    Frame* F; X tr;float scale;unsigned seed;
    float alpha=1;
    Brush(Frame& f,X t,unsigned s=17):F(&f),tr(t),scale(t.scale()),seed(s){}
    Brush sub(V at,float sc=1,float angle=0,int mirror=1,unsigned tag=0)const{
        Brush b(*F,tr.sub(at,sc,angle,mirror),hash(seed+tag));b.alpha=alpha;return b;
    }
    bool on(V p,float r)const{return F->unpick||F->visible(tr(p),r*scale);}
    bool on(const P& p,float r)const{
        if(F->unpick)return true;
        float l=1e8f,t=l,k=-l,d=-l;
        for(auto v:p){v=tr(v);l=min(l,v.x);t=min(t,v.y);k=max(k,v.x);d=max(d,v.y);}
        return F->visible({l,t},{k,d},r*scale+1);
    }
    void one(V a,V b,C c,float w,unsigned k=0,float f=1)const{F->strand(tr(a),tr(b),w*scale,c,seed+k,alpha*f);}
    void hair(V a,V z,C c,float width,unsigned h,float alpha=.66f)const{
        if((width*scale<1.6f)||F->unpick)return;
        V u=unit(z-a),v=perp(u);
        float cross=wig(h+37)<0?-1.f:1.f;
        float flow=wig(h+993)<0?-1.f:1.f;
        V at=lerp(a,z,rnd(h+555))+v*(cross*width*.39f);
        V bend=at+v*(width*cross*(.19f+.23f*rnd(h+47)))+u*(width*flow*.63f);
        V end=bend+v*(cross*width*wig(h+11)*.25f)+u*(width*flow*(.21f+.77f*rnd(h+316)));
        float w=min(.99f,width*(.086f+.049f*rnd(h+437)));
        one(at,bend,c,w,h,alpha);one(bend,end,tint(c,.21f),w*.74f,h+57,alpha*.79f);
    }
    void hole(V p,float w,float deep=.4f)const{if(F->unpick)return;V a=tr(p);F->stain(a,a,w*scale,deep*alpha);}
    void shadow(const P& p,V off,float w,float deep)const{
        for(int i=1;i<(int)p.size();i++)F->stain(tr(p[i-1]+off),tr(p[i]+off),w*scale,deep*alpha);
    }
    // Split/stem stitch, each forward contact tucked under the last.  The
    // endpoint displacements make a slim stem rope even along a straight line.
    void stem(const P& p,C c,float w=5,float step=0,unsigned tag=0)const{
        if(p.size()<2||w*scale<.11f||!present(c)||!on(p,w))return;
        Length s(p);if(s.total<.02f)return;
        if(step<=0)step=w*2.85f;
        int count=max(1,int(s.total/max(.07f,step)+.5f));
        float dx=s.total/count;unsigned key=seed+tag+371;
        V a=p.front();float phase=rnd(key);
        for(int i=0;i<count;i++){
            V b=i==count-1?p.back():s.at(dx*(i+1+.072f*wig(key+9*i)));
            V d=unit(b-a),n=perp(d);float z=w*(.082f+.074f*wig(key+i*127));
            V x=a-(i?d*(w*.19f)+n*z:V{});
            V y=b+(i==count-1?V{}:d*(w*.14f)+n*z);
            auto h=key+i*107u; float size=w*(1+.083f*wig(h+32));
            if(scale*w>3.5f&&i%2==0)hole(a,w*1.39f,.39f);
            F->strand(tr(x),tr(y),size*scale,dye(c,.045f*wig(h)),h,alpha,phase);
            if(rnd(h+451)<.42f)hair(x,y,c,w,h);
            if(rnd(h+137)<.11f)hair(x,y,tint(c,.25f),w*1.1f,h+284);
            phase+=.4f;a=b;
        }
    }
    void ring(const P& p,C c,float w=5,float step=0,unsigned tag=0)const{
        if(p.size()<2)return;
        if(norm2(p.back()-p.front())<.0001f)return stem(p,c,w,step,tag);
        P q(p);q.push_back(p.front());stem(q,c,w,step,tag);
    }
    // Satin & Bayeux laid work.  Both the long parallel fillings and the
    // shorter lattice are individually cut at the shape edges in local space.
    void lay(const P& p,C c,float angle=0,float w=5,C line=none,float sw=4,unsigned tag=0,bool couch=true)const{
        if(p.size()<3||!on(p,max(sw,w)))return;
        if(w*scale<.09f)return;
        V D=polar(angle),N=perp(D);
        unsigned key=hash(seed+tag);float q=rnd(key+13);
        auto cut=[&](V u,V v,float pitch,int row){
            P flat;flat.reserve(p.size());float low=1e8f,hi=-low;
            V anchor=p.front();
            for(V x:p){V a=x-anchor;float yy=dot(a,v);
                flat.emplace_back(dot(a,u),yy); low=min(low,yy);hi=max(hi,yy);}
            if(hi-low<.005f)return;
            int n=max(1,int(std::ceil((hi-low)/pitch)));
            if(row&&n<2)return;
            float dx=(hi-low)/n;
            std::vector<float> hits;hits.reserve(12);
            for(int i=0;i<n;i++){
                unsigned h=key+101*i+row*10723u;float sy=low+dx*(i+.5f+.049f*wig(h+19));
                hits.clear();V a=flat.back();
                for(V b:flat){
                    if((a.y>sy)!=(b.y>sy))hits.push_back(a.x+(b.x-a.x)*(sy-a.y)/(b.y-a.y));
                    a=b;
                }
                if(hits.size()>1)std::sort(hits.begin(),hits.end());
                for(int j=0;j+1<(int)hits.size();j+=2){
                    float left=hits[j],right=hits[j+1],length=right-left;
                    if(length<.07f)continue;
                    float width=(row?.76f:1.f)*w*(1+.063f*wig(h+23));
                    if(!row&&n==1)width=min(width,(hi-low)*1.18f);
                    if(row&&length<w*3.4f)continue;
                    V x=anchor+u*left+v*sy,y=x+u*length;
                    if(!F->unpick&&!F->visible(tr(x),tr(y),w*scale+1))continue;
                    float inset=min(.31f*width,.25f*length);
                    V ax=x+u*inset+v*(width*.047f*wig(h+22));
                    V by=y-u*inset+v*(width*.047f*wig(h+27));
                    if(row){
                        one(ax,by,dye(c,-.011f+.079f*wig(h+16)),width,h);
                        float jump=w*(3.9f+.14f*wig(h+37));
                        for(float z=w*(1.3f+.5f*(i%2)+q);z<length-w*.44f;z+=jump){
                            V loc=x+u*z;V s=v*(w*.69f)+u*(w*.16f+.12f*w*wig(h+43));
                            if(w*scale>2.85f){hole(loc-s,w*.91f,.4f);hole(loc+s,w*.91f,.4f);}
                            one(loc-s,loc+s,tint(c,.106f+.049f*wig(h)),w*.721f,h+57);
                        }
                    }else{
                        C color=dye(c,.067f*wig(h+652)+.059f*noise(key+127,i*.32f));
                        if(length>6*w&&width*scale>1.33f&&!F->unpick){
                            // The lay relaxes at its longest crossing.  Its own
                            // pitch continues across the slight bend in the yarn.
                            int spans=min(9,int(length/(w*6))+1);V prev=ax;float phase=0;
                            float slack=width*(.092f*wig(h+38)+.18f*wig(key+128));
                            for(int k=1;k<=spans;k++){
                                float t=float(k)/spans;
                                V end=lerp(ax,by,t)+v*((4*t*(1-t))*(slack+width*.048f*wig(h+198*k)));
                                F->strand(tr(prev),tr(end),width*scale,color,seed+h+3,alpha,phase,k==spans?.96f:.68f);
                                phase+=len(prev-end)*.78f/width;prev=end;
                            }
                        }else one(ax,by,color,width,h+3);
                        if(rnd(h+361)<.71f)hair(ax,by,tint(color,.113f),width,h+51);
                    }
                }
            }
        };
        cut(D,N,w*.865f,0);
        if(couch&&w*scale>.7f)cut(N,D,w*(6.7f+q*.8f),1);
        if(present(line)&&sw>0)ring(p,line,sw,0,tag+31);
    }
    void eye(V pt,float rx,float ry,C col,C edge=none,float lw=2,float angle=0,unsigned tag=0)const{
        if(!on(pt,max(rx,ry)+lw))return;
        if(min(rx,ry)*scale<.85f){
            V a=polar(angle,max(0.f,rx-ry));one(pt-a,pt+a,col,2*ry,tag);return;
        }
        lay(oval(pt,rx,ry,angle,18),col,angle,min(3.8f,min(rx,ry)*.88f),edge,lw,tag,false);
    }
};
}
