#include "machine.h"
#include "tailoring.h"
#include <chrono>
int main(int argc,char** argv){
    const int first=argc>1?atoi(argv[1]):0, count=argc>2?atoi(argv[2]):150-first;
    const float az=argc>3?atof(argv[3]):0;
    const int samples=argc>4?atoi(argv[4]):5;
    if(samples!=1&&samples!=3&&samples!=5&&samples!=7)return 2;
    if(first<0||count<1||count>150||first+count>599)return 2;
    Renderer print;
    Scene s;
    auto start=std::chrono::steady_clock::now();
    for(int i=first;i<first+count;++i){
        // A finite shutter integrates the rotating foot and the camera
        // at the same instants. Each exposure uses a new 3D performance.
        int half=samples/2;
        for(int pass=0;pass<samples;++pass){
            int j=pass%2?-(pass+1)/2:pass/2;
            float dt=.435f*j/samples;
            float t=clamp(i+dt,0.f,598.f);
            Camera camera(t),view(t,az);
            view.x+=.68f*j/samples;
            view.y+=.62f*((pass*2+half)%samples-half)/samples;
            Performance pose(t,camera);
            s.clear();
            treadmill(s,camera,pose);
            runner(s,pose);
            print.render(s,view,pass==0);
            if(!pass)print.plate(view,s);
            print.expose(1.f/samples);
        }
        print.lensPass(i);
        if(fwrite(print.out.data(),1,N,stdout)!=N)return 4;
        if(i==first||i+1==first+count||(i+1)%60==0){
            std::chrono::duration<double> sec=std::chrono::steady_clock::now()-start;
            fprintf(stderr,"frame %d  %zu triangles  %.2f fps\n",i,s.face.size(),(i+1-first)/sec.count());
        }
    }
    return fflush(stdout)!=0;
}
