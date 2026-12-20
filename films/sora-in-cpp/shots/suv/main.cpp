#include "exposure.hpp"
int main(int argc,char** argv){
    int first=argc>1?atoi(argv[1]):360;
    if(first<0||first>=600)return 2;
    int count=argc>2?atoi(argv[2]):min(150,600-first);
    int w=argc>3?atoi(argv[3]):1280,h=w*9/16;
    int stride=argc>4?atoi(argv[4]):1;
    int quality=argc>5?atoi(argv[5]):3;
    if(count<1||count>150||w<160||w>1920||w%16||stride<1||quality<1||quality>12)return 2;
    if(first+(count-1LL)*stride>=600)return 2;
    using Clock=std::chrono::steady_clock;
    auto a=Clock::now();
    vector<unsigned char> out(w*h*3);
    Take take(w,quality);
    for(int k=0;k<count;k++){
        int frame=first+k*stride;
        Shot sh=take.shoot(frame,out);
        if(fwrite(out.data(),1,out.size(),stdout)!=out.size())return 3;
        if(k%30==0||k+1==count){
            float elapsed=std::chrono::duration<float>(Clock::now()-a).count();
            fprintf(stderr,"frame %d at %.2fs, yaw %.2f pitch %.2f roll %.2f cost %.3fs/frame\n",frame,sh.t,sh.ax*57.3,sh.ay*57.3,sh.roll*57.3,elapsed/(k+1));
        }
    }
}
