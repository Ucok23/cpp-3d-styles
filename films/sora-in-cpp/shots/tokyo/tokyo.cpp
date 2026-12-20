#include "eyewear.hpp"
#include "hair.hpp"
#include "wardrobe.hpp"
#include "street.hpp"
#include "wet.hpp"
#include "commuters.hpp"
#include "lens.hpp"
#include "exposure.hpp"
#include <charconv>
#include <string_view>
#include <stdexcept>

namespace {
// Build with the performance and wardrobe for the selected camera only.
#ifdef TOKYO_WIDE
constexpr int firstFrame=0, endFrame=1098, editStart=360;
#else
constexpr int firstFrame=1098, endFrame=1799, editStart=1470;
#endif
int integer(std::string_view text){
    int value=0;
    const char* end=text.data()+text.size();
    auto result=std::from_chars(text.data(),end,value);
    if(result.ptr!=end||result.ec!=std::errc{})
        throw std::invalid_argument("Expected an integer.");
    return value;
}
struct CameraBody {
    Film f,mirror;
    Lens lens;
    Exposure shutter;
    vector<V> energy;
    CameraBody(int w,int h):f(w,h),mirror(w/2,h/2),lens(f),shutter(f){}
    void lightStreet(const Performance& s,float width){
        f.clear(V(60,82,112));
        District layout(s);
        Street(f,layout).paintDistrict();
        Street(mirror,layout,true).paintDistrict();
        Commuters(mirror,layout,true).draw();
        reflectBoots(mirror,s,layout);
        WetRoad(f,mirror,layout,s).render();
        Commuters(f,layout).draw();
        contact(f,s);
        lens.bloom(s);lens.streetFocus(s);
        shutter.begin(s,layout,lens.tmp,width);
    }
    void expose(const Performance& s,float width){
        f.clearDepth();
        Draw d(f,s.cam);
        Wardrobe(d,s).render();
        d.part=Part::head;
        Portrait portrait(d,s);
        // Keep topology, skin sampling and strand identities constant as
        // the close shot pulls out through the usual detail thresholds.
        if(s.close)portrait.lod=3;
        portrait.neck();d.cam=s.portraitOptic();portrait.jaw();portrait.mouth();portrait.brows();portrait.ears();
        d.part=Part::hair;Hair hair(d,s);hair.lod=portrait.lod;hair.render();
        d.part=Part::head;Eyewear glasses(d,s);glasses.lod=portrait.lod;glasses.render();
        shutter.develop(s,lens.tmp,width);
    }
    void frame(int index){
        Performance center(index);
        float width=Exposure::interval(center);
        // The street has its own analytic shutter over the complete interval.
        // The quicker portrait poses occult that same street for fractions of it.
        lightStreet(center,width);
        // During rapid turns, occlusion and specularity change appreciably over
        // one shutter. Split exposure into subintervals and rerasterize each pose.
        int parts=1;
        if(index>=1548&&index<=1567)parts=2;
        if(index>=1553&&index<=1561)parts=3;
        if(index>=1572&&index<=1582)parts=2;
        if(index>=1386&&index<=1394)parts=2;
        if(index>=1784&&index<=1798)parts=2;
        if(parts>1){
            energy.assign(f.rgb.size(),V());
            for(int i=0;i<parts;i++){
                float offset=width*((2*i+1)/float(parts)-1);
                Performance s(index+offset);
                if(i)f.rgb=shutter.plate;
                expose(s,width/parts);
                for(size_t k=0;k<energy.size();k++)energy[k]+=Exposure::linear(f.rgb[k]);
            }
            for(size_t k=0;k<energy.size();k++)f.rgb[k]=Exposure::expose(energy[k]*(1.f/parts));
        }else expose(center,width);
        lens.finish(center);
        f.write();
        if(ferror(stdout))throw std::runtime_error("Could not write RGB frame.");
    }
};
}

int main(int argc,char**argv){
    try{
        int start=argc>1?integer(argv[1]):editStart;
        if(start<firstFrame||start>=endFrame)
            throw std::invalid_argument("Choose frames within this camera's range. See tools/extend.py --list.");
        int count=argc>2?integer(argv[2]):min(150,endFrame-start);
        int width=argc>3?integer(argv[3]):1920;
        if(argc>4||count<1||count>endFrame-start||width<128||width>1920||width%16!=0)
            throw std::invalid_argument("Use ./tokyo [start [count [width]]]. Width must be 128..1920 and divisible by 16.");
        CameraBody rig(width,width*9/16);
        auto begin=chrono::steady_clock::now();
        for(int index=start;index<start+count;index++){
            rig.frame(index);
            if((index-start)%10==0||index==start+count-1)
                fprintf(stderr,"frame %d  %.3fs/frame\n",index,chrono::duration<double>(chrono::steady_clock::now()-begin).count()/(index-start+1));
        }
        if(fflush(stdout)!=0)throw std::runtime_error("Could not flush RGB stream.");
        return 0;
    }catch(const std::exception& e){
        fprintf(stderr,"Tokyo render failed. %s\n",e.what());return 1;
    }
}
