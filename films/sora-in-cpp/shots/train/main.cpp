#include "town.hpp"
#include "coach.hpp"
#include "materials.hpp"
#ifndef TRAIN_SAMPLES
#define TRAIN_SAMPLES 8
#endif

// Floating-point light returns are combined before quantisation to the 8-bit movie.
// Distances and anti-aliasing widths below are in native camera pixels.
struct TrainFilm{
    static_assert(TRAIN_SAMPLES>=1,"TRAIN_SAMPLES must be a positive integer");
    Daylight sky;
    district::Town town;
    Facades facades;
    Raster sensor;
    static constexpr int LW=int(1744*Shot::samplesPerPixel),LH=int(918*Shot::samplesPerPixel);
    Raster pinhole{LW,LH};
    RGB accum{LW,LH};
    RGB direct,tmp,image,soft,temp;
    Image<float> coverage{LW,LH};
    vector<uint8_t> rgb=vector<uint8_t>(3*N);
    carriage::Coach coach;
    void exterior(const Shot&s){
        accum.fill(V(0));coverage.fill(0);
        if(pinhole.finish.w==1){
            pinhole.finish=Image<float>(LW,LH);
            pinhole.crossfall=Image<float>(LW,LH);
        }
        constexpr int shutterSamples=TRAIN_SAMPLES;
        // Stratify the time integral and interleave sub-pixel coverage positions.
        for(int i=0;i<shutterSamples;++i){
            float dt=(i+.5f)/shutterSamples-.5f;
            Shot sub(s.f+dt*(.365f+.035f*sinf(s.f*.041f)));
            pinhole.jitterX=fract(.5f+.731f*(i-.5f*(shutterSamples-1)));
            pinhole.jitterY=fract(.5f+.391f*(i-.5f*(shutterSamples-1)));
            town.draw(pinhole,sub);
            for(int j=0;j<LH;++j)for(int i=0;i<LW;++i){
                const int k=i+j*LW;
                if(pinhole.invZ.data[k]>0){
                    accum.data[k]+=facades.shade(pinhole,sub,i,j,pinhole.invZ.data[k],pinhole.rgb.data[k])*(1.f/shutterSamples);
                    coverage.data[k]+=1.f/shutterSamples;
                }
            }
        }
        for(int y=0;y<H;++y)for(int x=0;x<W;++x){
            V uv=s.filmToLens(x,y);
            direct(x,y)=accum.sample(uv.x,uv.y);
            float a=1-coverage.sample(uv.x,uv.y);
            V c=direct(x,y);
            float late=smooth(139,177,s.f);
            float dim=smooth(68,94,s.f)*smooth(149,133,s.f);
            float green=.32f*c.x+.58f*c.y+.1f*c.z;
            c=mix(c,V(green),.061f+.12f*late);
            c*=.987f+.039f*late-.058f*dim;
            float inv=pinhole.invZ.sample(uv.x,uv.y);
            float haze=smooth(22,74,inv>0?1/inv:0);
            float diffuse=smooth(55,91,s.f)*smooth(204,159,s.f);
            c+=V(7.5f,9.4f,11.2f)*haze*diffuse;
            c+=V(2.8f,3.6f,4.8f)*((1-a)*late);
            direct(x,y)=c;
            if(a>.0001f){
                if(y<s.bearing(x)+48){
                    float wash=.69f+.31f*smooth(82,157,y);
                    float stop=smooth(127,148,s.f)*smooth(180,154,s.f);
                    V light=V(2.3f,2.6f,1.9f)+V(11,10,7)*(stop+.77f*late);
                    direct(x,y)+=vmin(V(255),sky.at(x,y,s)+V(-1.5f,0,3.8f)+light*wash)*a;
                }
                else direct(x,y)+=V(29,34,34)*a;
            }
            sensor.invZ(x,y)=inv;
        }
        blur(direct,tmp,soft,1,0);
        for(int i=0;i<N;++i){
            direct.data[i]=mix(direct.data[i],soft.data[i],sat(sensor.invZ.data[i]*5.47f));
        }
        conductors(direct,s);
    }
    void composite(const Shot&s){
        coach.render(sensor,s,tmp,soft);
        for(int y=0;y<H;++y){
            float lx=s.xLeft(y),rx=s.xRight(y);
            for(int x=0;x<W;++x){
                float off[4]={s.yTop(x)-y,y-s.yBot(x),lx-x,x-rx};
                int side=off[1]>off[0]?1:0;
                if(off[2]>off[side])side=2;
                if(off[3]>off[side])side=3;
                float d=off[side];
                V col;
                if(d>=.5f)col=metal(d,side<2?x:y,side,s.f);
                else {
                    V outside=direct(x,y);
                    col=outside;
                    col=coach.returnLight(x,y,s,outside);
                    float lens=1-.034f*sq((x-640)/640.f)-.038f*sq((y-340)/360.f);
                    float gasket=1-.245f*sat((14+d)/14)-.17f*sat((2+d)/2);
                    col*=lens*gasket;
                    if(d>-.5f)col=mix(col,metal(0,side<2?x:y,side,s.f),d+.5f);
                }
                image(x,y)=col;
            }
        }
        blur(image,tmp,soft,1,1);
        blur(soft,tmp,temp,4,4);
        for(int i=0;i<N;++i){
            V c=mix(image.data[i],soft.data[i],.17f);
            c=mix(c,temp.data[i],.039f);
            float grain=(rnd(i+U(s.f*907111))-.5f)*1.64f;
            c+=V(.51f+grain);
            rgb[3*i]=uint8_t(std::clamp(c.x,0.f,255.f));rgb[3*i+1]=uint8_t(std::clamp(c.y,0.f,255.f));rgb[3*i+2]=uint8_t(std::clamp(c.z,0.f,255.f));
        }
    }
    void frame(int n){
        Shot s(float(n)+.0f);
        exterior(s);composite(s);
    }
};
int main(int argc,char** argv){
    vector<int> frames;
    auto usage=[](){
        fprintf(stderr,"usage ./train [first=60] [count=210-first] [step=1] or ./train --frames N [N ...]\n");
        return 1;
    };
    if(argc>1&&std::string(argv[1])=="--frames"){
        if(argc<3)return usage();
        for(int i=2;i<argc;i++){
            int n=atoi(argv[i]);
            if(n<0||n>=256)return usage();
            frames.push_back(n);
        }
    }else{
        // Argument frame numbers stay on the original 30 fps clock. The
        // selected five-second cut begins at 2 s and stops just before 7 s.
        int first=argc>=2?atoi(argv[1]):60,count=argc>=3?atoi(argv[2]):210-first,step=argc>=4?atoi(argv[3]):1;
        if(first<0||first>=256||count<=0||count>256||step<=0||step>256||first+(count-1)*step>=256)return usage();
        for(int i=0;i<count;++i)frames.push_back(first+i*step);
    }
    int count=int(frames.size());
    TrainFilm shot;
    auto start=std::chrono::steady_clock::now();
    for(int i=0;i<count;++i){
        int n=frames[i];
        shot.frame(n);
        if(fwrite(shot.rgb.data(),1,shot.rgb.size(),stdout)!=shot.rgb.size())return 1;
        if(i==0||i==count-1||i%20==19){
            double s=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
            fprintf(stderr,"frame %03d  %d/%d (%.3fs/frame)\n",n,i+1,count,s/(i+1));
        }
    }
}
