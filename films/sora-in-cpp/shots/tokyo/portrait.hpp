#pragma once
#include "performance.hpp"
#include "complexion.hpp"

inline V chrome(V n,V v,float gold=0) {
    V r=n*(2*dot(n,v))-v;
    float a=.10f+.58f*smooth(-.12f,.1f,r.y)+.24f*smooth(.2f,.85f,r.x);
    a+=1.32f*pow16(pos(dot(r,unit(V(-.72f,.15f,.16f)))))+1.14f*pow16(pos(dot(r,unit(V(.59f,-.09f,.6f)))));
    a+=.55f*g((abs(r.x)-.23f)*11)*smooth(-.75f,.3f,r.y);
    a*=1-.76f*g((r.y-.45f)*7);
    return mix(V(198,225,249),V(252,191,131),gold)*a+V(1,3,6);
}
struct Portrait {
    Draw& d;
    const Performance& s;
    Mat H;
    int lod;
    float time;
    tissue::Skin panels;
    float smile,press,bias,question;
    float breadth=0,chinLift=0,bite=0,skew=0,purse=0,aperture=0;
    Portrait(Draw& d,const Performance& perf):d(d),s(perf),H(perf.head),lod(perf.scale>1.45f?3:perf.scale>.47f?2:1),time(perf.t){
        // The corners spread as her lips part, purse in profile and relax on the turn.
        static constexpr float expression[][5]={
          {0,.14f,.15f,-.09f,0},{11.7f,.09f,.3f,.14f,.4f},{21,.17f,0,-.1f,0},
          {24.4f,.38f,.15f,.17f,1.f},{26,.19f,.3f,.28f,-.18f},{34,.08f,.3f,-.12f,.19f},
          {36.6f,.21f,.4f,-.25f,.1f},{37.4f,.33f,.42f,-.4f,-.18f},{39,.11f,.2f,-.15f,.2f},
          {40.2f,.13f,.1f,.08f,.1f},{41.1f,.31f,-.02f,.22f,.45f},{41.9f,.64f,-.07f,.68f,.91f},
          {42.6f,.5f,.1f,.51f,.47f},{43.6f,.46f,.06f,.19f,.21f},{44.45f,.37f,.19f,.12f,.37f},
          {45.5f,.01f,.48f,-.18f,.25f},{47,-.06f,.61f,-.14f,.09f},{48.8f,.09f,.48f,.03f,.21f},
          {49.9f,.13f,.2f,.28f,.29f},{50.6f,.38f,.17f,.55f,.23f},{51.1f,.44f,.01f,.84f,.36f},
          {51.6f,.56f,-.08f,.78f,.47f},{52.65f,.22f,.21f,.19f,.58f},
          {54.3f,.15f,.27f,-.08f,.21f},{55.6f,.04f,.34f,-.3f,.33f},{59.966f,.26f,.28f,-.24f,.31f}};
        auto keys=track(time,expression);
        smile=keys[0]+.035f*sinf(time*5.77f);
        press=keys[1]+.024f*sinf(time*10.1f);bias=keys[2];
        question=keys[3]+.075f*sinf(time*3.97f);
        aperture=s.openness;
        if(!s.close)return;
        // The changing bite works against the lip depressors during the
        // slow smile. Units are mm, followed by a dimensionless aperture.
        // Each beat controls a span of skin, including the chin pad and ala.
        static constexpr float gestures[][7]={
            // frame, stretch, elevation, retraction, asymmetry, press, open
            {1098,1.24f,.51f,.58f,-.68f,.1f,.17f},
            {1111,1.18f,1.64f,.52f,-.65f,.3f,.0f},
            {1129,1.19f,1.16f,.43f,-.88f,.27f,.01f},
            {1149,1.36f,.19f,.51f,-.95f,.21f,.06f},
            {1174,1.42f,.7f,.62f,-.71f,.05f,.03f},
            {1190,1.56f,.91f,.73f,-.22f,-.17f,.035f},
            {1203,1.36f,.88f,.92f,-.26f,.15f,.17f},
            {1212,1.41f,.24f,1.18f,.22f,.34f,.18f},
            {1223,1.41f,-.37f,1.86f,1.05f,.29f,.28f},
            {1239,1.14f,-.57f,1.95f,1.11f,.17f,.51f},
            {1249,.84f,.04f,.83f,.65f,.31f,.67f},
            {1261,.56f,1.79f,.39f,.42f,.45f,.74f},
            {1275,-.8f,.27f,.21f,.33f,.41f,.62f},
            {1294,-1.06f,.62f,.44f,1.06f,.18f,.37f},
            {1315,-1.f,1.32f,.48f,1.26f,.48f,.34f},
            {1330,.09f,1.04f,.68f,.71f,.51f,.37f},
            {1353,-.58f,.12f,1.89f,.91f,.63f,.45f},
            {1366,-.82f,.48f,2.73f,.65f,.84f,.48f},
            {1380,-.69f,1.21f,2.81f,.67f,1.12f,.45f},
            {1398,-.53f,.71f,2.39f,.89f,.58f,.34f},
            {1418,-.01f,1.62f,2.04f,.88f,.26f,.13f},
            {1429,.05f,1.19f,1.46f,.57f,.16f,.077f},
            {1441,.13f,.56f,1.64f,.3f,.13f,.108f},
            {1455,.26f,.26f,1.42f,.37f,.29f,.21f},
            {1473,.31f,.06f,1.4f,.27f,.24f,.37f},
            {1486,.89f,.44f,.61f,-.32f,.1f,.26f},
            {1494,1.26f,.71f,.21f,-.54f,.14f,.32f},
            {1505,-.39f,.29f,0,-.39f,.11f,.28f},
            {1515,-1.12f,.51f,.07f,-.47f,.08f,.24f},
            {1527,-1.37f,.39f,.02f,.45f,-.01f,.33f},
            {1538,-1.31f,.44f,.11f,.52f,.21f,.34f},
            {1544,-1.74f,.61f,.31f,.51f,.03f,.32f},
            {1548,-1.87f,.88f,.47f,.62f,.11f,.104f},
            {1554,-2.06f,1.64f,.96f,1.19f,.32f,.06f},
            {1561,-2.17f,.86f,1.13f,1.14f,.81f,.43f},
            {1575,-2.78f,1.44f,1.46f,1.84f,1.37f,.84f},
            {1588,-2.42f,1.05f,1.3f,1.76f,.5f,.56f},
            {1601,-.76f,1.16f,.56f,-.43f,-.21f,.29f},
            {1620,-.28f,1.01f,.43f,-.66f,.14f,.31f},
            {1645,0,0,0,0,0,.27f},{1681,0,0,0,0,0,.25f}};
        auto c=track(s.frame,gestures);
        breadth=c[0];chinLift=c[1];bite=c[2];skew=c[3];purse=c[4];
        aperture=mix(clamp01(c[5]),s.openness,smooth(1645,1690,s.frame));
    }
    V acting(V q)const{
        if(q.z<15.9f)return H(q);
        float x=q.x,y=q.y,u=abs(x);
        float front=smooth(32,78,q.z);
        float corner=gauss((u-24.4f)/13.2f,(y+57)/10.3f);
        float dental=gauss(x/46,(y+58.5f)/18.84f);
        float cheekLift=gauss((u-39)/14.6f,(y+42.61f)/14.76f);
        float vermilion=gauss(x/24,(y+58)/10.1f);
        float jaw=smooth(-53,-79,y);
        float brow=gauss((u-29)/26,(y-21)/9);
        float side=copysignf(1,x);
        q.x+=front*(side*(1.31f*smile-1.57f*press)*corner+.42f*bias*vermilion+.41f*jaw*bias);
        q.y+=front*((2.25f*smile+1.39f*bias*side-.62f)*corner-.84f*aperture*jaw+.4f*vermilion*press);
        // The corner of the lip and its dimple share this displacement.
        // Moving the cartilage of the lip independently detaches the dimple.
        float zip=.14f+.66f*press-.22f*smile;
        float stretch=1.12f*breadth+1.91f*zip+.68f*(1.f-bias)-.31f;
        float around=gauss((u-25.28f)/15.9f,(y+57.8f)/11.68f)*smooth(.3f,12.4f,u);
        q.x+=front*(skew*dental+side*stretch*around+.18f*side*breadth*cheekLift);
        q.y+=front*(chinLift*dental+.32f*chinLift*jaw+.32f*cheekLift*breadth+.057f*purse*(y+58)*vermilion);
        q.z+=.68f*front*gauss(x/21.4f,(y+59.47f)/14.47f);
        q.z+=1.22f*front*gauss(x/13.74f,(y+69.33f)/4.76f);
        q.z+=1.55f*front*gauss(x/17.f,(y+45.83f)/4.74f);
        q.z+=.63f*front*gauss(x/6.81f,(y+37.54f)/3.96f);
        q.y-=.41f*front*dental;
        q.z-=front*(bite*dental+.24f*skew*side*corner+.61f*aperture*jaw);
        q.z-=front*.48f*corner*press;
        q.y+=front*(1.38f*question+.54f*side*bias)*brow;
        q.z+=front*(2.28f*press*vermilion-.36f*jaw*aperture-.89f*smile*corner);
        q.z+=front*.9f*smile*gauss((u-39)/14,(y+41)/13);
        q.z+=front*.19f*sinf(time*3.3f)*gauss((u-14)/6,(y+31)/6);
        float shift=.19f*sinf(time*4.82f)+.36f*skew;
        q.x+=front*(.53f+shift)*dental;
        q.x+=front*shift*jaw;
        // Rotate the mandible from its hinge below the zygoma. Even a
        // few degrees change the shadow beneath the lip and the chin.
        float activation=smooth(-49,-83,y)*smooth(16,63,q.z);
        float open=.019f*aperture+.0029f*bite-.0038f*purse;
        q.y-=activation*open*(q.z-18.f);
        q.z+=activation*open*(q.y+16.f);
        float sidePull=clamp(-s.turnRate*.003f,-.48f,.48f);
        q.x+=front*sidePull*jaw;
        // Tension across the buccal fat pad rises as the chin clears.
        float draw=gauss((time-52.19f)/.67f,(x+38.f)/19.f)*front;
        q.x+=1.69f*draw*g((y+75.f)/19.1f);
        q.z-=1.04f*draw*g((y+68.f)/24.1f);
        float fold=gauss((u-26.8f+(y+57)*.243f)/3.6f,(y+61.6f)/14.81f);
        q.z-=front*fold*(.48f+.21f*breadth+.28f*smile+.39f*press);
        q.z+=front*gauss((u-30.92f)/4.7f,(y+64.f)/17.5f)*(.62f+.34f*breadth);
        return H(q);
    }
    V acting(float x,float y,float z)const{return acting(V{x,y,z});}
    int count(int low,int med,int high)const{return lod==1?low:lod==2?med:high;}
    // Transverse cranial profile, in millimetres. Gradually change the jaw oval into
    // the flatter forehead and cranium. The z planes are the face and occiput.
    static V section(float y){
        static constexpr float form[][4]={
            {-102.3f,.05f,78.3f,78.18f},{-101.2f,10.26f,89,58},{-99.5f,16.17f,94.2f,38.3f},
            {-96,24.8f,99.9f,17},{-91,33.16f,102.7f,1},{-85,40.68f,102.9f,-10.6f},
            {-78,45.31f,100.62f,-17.4f},{-75,46.76f,99.39f,-22},{-68,49.66f,99.06f,-31},
            {-60,52.74f,99.41f,-47},{-51,56.21f,99.71f,-62},{-42,59.3f,98.06f,-75},
            {-36,62.3f,94.4f,-82},{-31,63.7f,90.6f,-87},{-24,65.5f,86.4f,-92},
            {-15,67.1f,83.8f,-98},{-3,68.2f,82.7f,-101},{9,68.5f,85.2f,-104},
            {19,68.9f,88.9f,-105},{29,69.2f,88.4f,-106},{46,69,84.1f,-104},
            {59,66,78,-99},{76,60,68,-91},{92,48,53.2f,-69},{104,28.4f,29,-42},{110,.1f,0,-2}};
        auto l=track(y-.84f,form),p=track(y,form),r=track(y+.84f,form);
        return {(.54f*p[0]+.23f*(l[0]+r[0])),(.54f*p[1]+.23f*(l[1]+r[1])),p[2]};
    }
    static float contour(float x,float y){
        float u=abs(x+.35f*g((y+32)*.05f));
        // Nasal bridge, paired tip cartilages, alar margin and vestibule.
        static constexpr float ridge[][3]={
            {-46,0,6.4f},{-40,1.76f,5.6f},{-37,7.7f,5.6f},{-35,15.3f,6.9f},
            {-32,21.97f,9.1f},{-30,23.7f,9.35f},{-28,25.06f,9.6f},{-25,26.36f,10.f},
            {-22,25.3f,10.59f},{-16,21.65f,10.54f},{-6,16.7f,10.9f},
            {0,12.3f,10.3f},{9,5.2f,12.3f},{16,2.9f,13.6f},{26,0,14.9f}};
        auto bridgeForm=track(y,ridge);
        float bridge=bridgeForm[0]*g(u/bridgeForm[1]);
        float tip=2.02f*gauss((u-4.01f)/4.6f,(y+28.75f)*.176f);
        float wing=10.55f*gauss((u-12.61f)*.192f,(y+29.53f-.033f*x)*.156f);
        wing+=2.4f*gauss((u-14.87f)*.41f,(y+32.41f+.13f*(u-13))*.264f);
        wing+=.88f*gauss((u-10.21f)*.25f,(y+31.52f-.24f*(u-10))*.65f);
        float nostril=-5.1f*gauss((u-10.11f)*.262f,(y+32.32f-.26f*(u-9.8f))*.45f);
        wing-=2.13f*gauss((u-18.74f)*.61f,(y+30.4f)*.22f);
        wing-=1.85f*gauss((u-14.1f)*.28f,(y+36.43f+.20f*(u-14)-.044f*x)*.66f);
        wing+=1.22f*gauss((u-2.1f)*.26f,(y+36.81f)*.58f);
        float philtrum=(-.55f*g(u/3.77f)+.78f*g((u-4.5f)*.34f))*g((y+43)*.15f);
        // Orbicularis oris, paired oral depressors, chin pads and the nasolabial fold.
        float muscle=g(u/15);
        philtrum+=muscle*(3.18f*g((y+48)/10)+2.2f*g((y+63)/10));
        philtrum-=.91f*gauss((u-21)/5,(y+63)/9);
        philtrum+=.62f*gauss((u-17)/8,(y+50)/5);
        philtrum+=.8f*gauss((u-4.3f)/2.2f,(y+43)/6.5f);
        float jaw=1.18f*gauss((u-5)/12,(y+86)/10.2f)-.28f*gauss((u-5)/13,(y+74)/7.4f);
        jaw-=.55f*gauss(u/3.6f,(y+94)/6.2f);
        jaw+=1.26f*gauss((u-28.4f)/7.3f,(y+76.4f-.31f*(u-28.4f))/16.6f);
        float dimple=-.71f*gauss((u-24.96f)*.31f,(y+57.85f-.031f*x)*.32f);
        float fold=-1.07f*gauss((u-(16.24f-(y+30)*.406f))*.243f,(y+49)*.048f);
        fold+=1.16f*gauss((u-(23.3f-(y+30)*.35f))*.18f,(y+39)*.063f);
        float cheeks=9.05f*gauss((u-42)/20.8f,(y+24-(u-42)*.247f)/20.8f);
        cheeks-=1.34f*gauss((u-46)/16.6f,(y+46-(u-49)*.51f)/13.5f);
        float orbit=-2.68f*gauss((u-31)/20,(y-3)/11.6f)+2.84f*gauss((u-27)/22,(y-19)/8.9f);
        orbit+=.68f*gauss((u-20)/11,(y-8+(u-25)*.07f)/2.66f);
        float smile=1.29f*gauss((u-34)/7.35f,(y+56)/12.2f);

        float cornerRecession=-4.12f*g((y+59-.09f*(u-16))/17.5f)*smooth(5.7f,27.2f,u)*smooth(49.4f,25.8f,u);
        float buccal=-1.67f*gauss((u-41)/16.5f,(y+55-.57f*(u-39))/19.f);
        float span=1-.19f*g((y+34)/4.4f)-.32f*gauss((u-12)/4.5f,(y+31)/5.7f);
        float sideBulge=.84f*g((u-9.35f)/4.1f)*g((y+19)/8.6f);
        float apex=bridge*.934f+tip*.31f+wing*span+nostril*.43f+sideBulge;
        // Round the tip and lateral crura into the alae with a differentiable
        // union. At the alar crease the lower lobe stands clear of the septum.
        if(u<24 && y>-45 && y<-8) {
            float z=section(y).y-.0067f*u*u;
            auto blend=[](float a,float b,float width){
                float h=clamp01(.5f+.5f*(b-a)/width);
                return mix(a,b,h)+width*h*(1-h);
            };
            float d=1-sq(u/9.86f)-sq((y+28.41f-.047f*x)/8.83f);
            float e=1-sq((u-12.43f)/6.08f)-sq((y+29.65f-.032f*x)/6.28f);
            float dome=103.06f+9.06f*sqrtf(pos(d))-z;
            float ala=96.22f+6.55f*sqrtf(pos(e))-z;
            apex=mix(apex,blend(apex,dome,2.18f),smooth(-.21f,.24f,d));
            apex=mix(apex,blend(apex,ala,2.11f),smooth(-.32f,.24f,e));
            apex+=.53f*nostril;
            apex+=1.56f*gauss(u/3.75f,(y+34.5f)/2.65f);
            apex+=.86f*gauss((u-12.58f)/3.4f,(y+34.66f-.39f*(u-13.06f))/1.26f);
            apex-=1.63f*gauss((u-18.25f)/1.45f,(y+31)/4.65f);
        }
        return apex+philtrum+jaw+fold+dimple+cheeks+orbit+smile+cornerRecession+buccal;
    }
    // Paired lower lateral cartilages, the roof of the nasal vestibule and
    // the columella. Each column is an anatomical meridian in millimetres
    // from the bridge to the philtrum. These sections roll under the tip.
    static float entry(float x,float y,float* nyOut=nullptr) {
        float u=abs(x+.11f), t=(u-10.11f-.021f*x)/3.85f;
        float ny=y+32.33f-.29f*(u-10.2f)+1.01f*t*t-.017f*x;
        if(nyOut)*nyOut=ny;
        return sq(t)+sq(ny/(1.35f+.46f*smooth(-.71f,.87f,ny)-.38f*t));
    }
    static V cartilage(float x,float y,float z){
        if(y<=-43||y>=-13||abs(x)>22||z<68)return V(x,y,z);
        float u=abs(x+.24f);
        float fade=smooth(-43,-38,y)*smooth(-13,-21,y)*smooth(21.13f,17.42f,u);
        static constexpr float sections[][11]={
            // septum, foot, facet, dome, crus, ala, outer roll, sulcus
            {-43,101,101,100,100,99,98,97,96,95,94},
            {-40,100.35f,100.68f,99.83f,98.88f,98.31f,97.87f,97.26f,96.15f,95,94},
            {-38,101.98f,101.31f,99.66f,98.35f,97.35f,96.69f,95.95f,94.7f,93.53f,93.55f},
            {-36.64f,104.25f,103.61f,100.26f,98.72f,97.46f,96.66f,96.05f,94.63f,93.21f,93.41f},
            {-35.8f,107.13f,106.14f,102.32f,99.56f,98.28f,97.39f,96.87f,95.12f,92.77f,93.1f},
            {-34.5f,110.36f,109.22f,104.4f,100.65f,99.24f,98.65f,98.46f,96.35f,92.07f,92.61f},
            {-32.6f,112.87f,111.89f,107.85f,104.48f,102.27f,101.72f,100.17f,97.4f,91.65f,91.85f},
            {-30.8f,114.03f,113.28f,110.34f,106.44f,103.94f,103.01f,101.44f,98.22f,91.11f,90.82f},
            {-28.5f,114.32f,113.61f,110.71f,107.15f,104.22f,103.3f,101.35f,98.09f,90.83f,89.81f},
            {-26,114.02f,113.27f,110.42f,106.69f,103.32f,101.95f,99.33f,95.72f,90.32f,89.05f},
            {-23,112.32f,111.54f,107.68f,103.86f,100.34f,98.19f,95.44f,92.55f,88.81f,87.48f},
            {-20,109.32f,108.06f,104.04f,100.2f,96.9f,94.4f,91.45f,89.59f,87,85.37f},
            {-16,104.61f,102.97f,99.68f,96.92f,93.62f,91.27f,88.78f,87.5f,85.66f,84},
            {-13,102.58f,101.05f,98.15f,95.56f,92.03f,89.9f,87,85.51f,84,82.67f}
        };
        auto b=track(y-.018f*x,sections);
        const float arch[][2]={{-3.2f,b[1]},{0,b[0]},{3.2f,b[1]},{5.55f,b[2]},{7.61f,b[3]},{9.89f,b[4]},
                              {11.93f,b[5]},{14.37f,b[6]},{16.28f,b[7]},{18.32f,b[8]},{20.9f,b[9]}};
        float f=track(u,arch)[0];
        float ny,r=entry(x,y,&ny);
        float vestibule=smooth(.91f,.026f,r);
        float rim=g((r-1.63f)*1.52f)*smooth(-1.7f,.49f,ny);
        // Curl the outer lip down and the passage upwards into the head.
        float floor=gauss((u-11.45f)/3.75f,(ny+2.56f)/1.58f);
        float strut=gauss(u/3.12f,(y+36.37f)/1.18f);
        float tip=gauss(u/7.64f,(y+32)/6.32f);
        f+=.49f*rim-3.24f*vestibule+.86f*strut-1.18f*floor;
        f+=.26f*x*.1f*tip+.22f*gauss((u-3.16f)/2.55f,(y+29)/4.34f);
        f+=1.11f*gauss(u/5.71f,(y+34.26f)/2.89f)-.04f*gauss(u/6.5f,(y+30.21f)/3.17f);
        float h=.22f*tip-1.19f*strut+.13f*x*.1f-.18f*rim;
        h+=1.34f*vestibule-.1f*floor+.11f*gauss((u-10)/4.31f,(ny+.68f)/3.f);
        h-=.92f*gauss((u-16.47f)/2.16f,(y+33.47f)/3.51f);
        f-=1.27f*gauss((u-15.84f)/2.48f,(y+33.16f)/4.17f);
        f-=.57f*gauss((u-10.26f)/3.44f,(ny+1.62f)/1.48f);
        float lobule=gauss(u/15.4f,(y+31.6f)/7.9f);
        h+=1.28f*lobule+.49f*gauss((u-9)/9.f,(y+33.3f)/3.4f);
        f+=.67f*gauss((u-3.f)/8.8f,(y+29.5f)/8.3f);
        f+=.76f*gauss(u/7.24f,(y+24.78f)/4.7f)+1.18f*gauss(u/5.6f,(y+34.32f)/2.62f);
        f-=1.38f*gauss(u/6.67f,(y+37.32f)/2.87f);
        return V(x,y+h*fade,mix(z,f,fade));
    }
    static V skull(float a,float y){
        V q=section(y);float u=sinf(a),v=cosf(a);
        float x=q.x*u;
        float rearward=smooth(90,18,q.y*v);
        float base=smooth(-43,-83,y);
        float mandibular=rearward*base;
        float cheek=smooth(-102,-69,y)*smooth(87,24,y);
        float center=mix(q.z,q.y,.51f)+cheek*12;
        float z=center+v*((v>0?q.y-center:center-q.z));
        float angle=smooth(.72f,-.03f,v);
        x-=copysignf(1.54f*angle*g((y+67.8f)/18.f),x);
        x+=copysignf(1.26f*angle*g((y+44.4f)/13.6f),x);
        // The angle of the mandible sits behind the masseter. Retain the
        // lower edge below the ear then sweep it forward under the cheek.
        float ramus=gauss((y+62.4f-.36f*(25-z))/19.f,(z-20.41f)/28.9f);
        x+=copysignf(4.96f*ramus*smooth(25,51,abs(x)),x);
        float lower=gauss((y+83.4f-.63f*(40-z))/15.37f,(z-41.3f)/21.5f);
        x+=copysignf(2.31f*lower*smooth(15,39,abs(x)),x);
        if(v>0){
            z+=cheek*(1-v)*v*21.87f+smooth(0,.39f,v)*contour(x,y);
            z+=.55f*g((y+9)*.042f)*sinf(a*3.2f+.6f);
            z+=.24f*sinf(a*7-.1f)*g((y+53)*.046f);
        }
        x+=.76f*g((y+61)*.031f)+.36f*cheek*smooth(40,63,abs(x));
        // The mandibular angle is more pronounced on her near side.
        // Carry the lateral offset through the mental protuberance.
        x+=1.24f*smooth(-46,-83,y)+.67f*smooth(-69,-98,y);
        x+=1.64f*gauss((x+39.3f)/13.1f,(y+60.31f)/20.84f);
        z-=.89f*gauss((y+84.17f)/7.82f,(x+19.4f)/5.44f)*smooth(51,83,z);
        // Taper the facial pillar in front of the angle. A slightly deeper
        // groove on her left leads from the oral commissure to the jowl.
        x-=copysignf(3.61f*gauss((y+79.f-.3f*(z-56))/19.3f,(z-55)/20.3f)*smooth(23,48,abs(x)),x);
        x-=copysignf(1.51f*gauss((y+94.8f)/8.1f,(z-66)/22.f)*smooth(7,31,abs(x)),x);
        float chin=smooth(-68,-86,y)*smooth(-104,-95,y)*smooth(71,101,z);
        x-=copysignf(1.17f*gauss((y+87.f)/7.3f,(z-62)/18.7f)*smooth(18,41,abs(x)),x);
        z-=.88f*chin;
        z+=2.62f*gauss(x/19.46f,(y+87.3f)/8.65f)*smooth(65,92,z);
        z-=.71f*gauss(x/11.6f,(y+76)/5.2f)*smooth(67,94,z);
        x-=copysignf(.88f*gauss((y+91.4f)/9.3f,(z-81.f)/16.2f)*smooth(6,23,abs(x)),x);
        z-=.88f*gauss((y+84.2f)/8.f,(x+13.6f)/4.86f)*smooth(66,90,z);
        return cartilage(x,y+.93f*mandibular*smooth(65,13,z),z);
    }
    static float surface(float x,float y){
        return skull(asinf(clamp((x-.76f*g((y+61)*.031f))/section(y).x,-.999f,.999f)),y).z;
    }
    V skin(V p,V n,float ao=1.f,float blush=0)const{
        V view=d.cam.view(p);
        if(panels.ready)return panels.shade(p,n,view,ao,blush);
        // Broad reflected city light, warm back bounce and negative fill at camera right.
        V key=unit(V(-.93f,.45f,.81f)),coldFill=unit(V(.62f,.75f,.89f));
        float b=smooth(-.93f,1.04f,dot(n,key)),c=smooth(-.66f,1.25f,dot(n,coldFill));
        float r=pos(dot(n,V(-.93f,.17f,-.29f)));
        float l=pos(dot(n,unit(V(.92f,.49f,-.23f))));
        float facing=clamp01(dot(n,view));
        V color=V(59,46,51)+V(141,146,149)*b+V(53,62,69)*c;
        color+=V(86,65,53)*pow4(r)+V(28,44,64)*pow4(l);
        color+=V(31,36,52)*pow4(1-facing)*(.21f+b*.39f);
        color+=V(10,13,18)*pow16(pos(dot(unit(key+view),n)));
        color+=V(6,10,14)*pow16(pos(dot(unit(coldFill+view),n)));
        color+=V(9,-10,-12)*blush;
        color=color*mix(V(.73f,.76f,.85f),V(.99f,.997f,.99f),s.grade);
        float side=smooth(-30,57,p.x);
        color+=V(-16,-10,2)*side;
        color+=V(25,12,1)*g((p.x+54)/31.f)*smooth(23,-56,p.y);
        float L=lum(color);
        color*=1-.135f*smooth(216,325,L);
        if(!s.close)color=color*V(.86f,.84f,.81f)+V(3,2,1);
        return color*ao;
    }
    V skinTexture(V c,int i,int j)const{
        if(lod<2)return c;
        float depth=1000.f/d.f.z[j*d.f.w+i];
        V q=H.local(d.cam.eye+V(((i+.5f)/d.f.s-d.cam.sx)/d.cam.lens,(d.cam.sy-(j+.5f)/d.f.s)/d.cam.lens,-1)*depth);
        float x=q.x,y=q.y;
        // An arcuate surface coordinate keeps pores round as the cheek turns away.
        float u=x*.82f-copysignf(.63f,x)*(q.z-85.f)*smooth(11,57,abs(x));
        float z=noise(u*.65f,y*.68f,471);
        float jac=.85f+.26f*sn(u*.17f,y*.17f);
        float patches=sn(u*.068f+y*.044f,y*.12f);
        float mottling=sn(u*.23f+y*.022f,y*.24f+q.z*.03f);
        float pits=sn(u*1.49f+.24f*z,y*1.78f-.1f*z,138);
        float fuzz=sn(u*3.61f+y*.71f,y*3.43f,587);
        float freckle=pow8(pos(sn(u*.92f+q.z*.18f,y*.93f+x*.13f,433)))*smooth(14,52,abs(x));
        float cheek=gauss((x-52)/11.5f,(y+32)/18.5f);
        float lip=gauss((abs(x)-23)/5.5f,(y+63)/8.1f);
        float weather=(.71f+.46f*cheek+.29f*lip);
        V detail=V(5,6,7)*patches+V(7,7.5f,8)*mottling+V(6,7,7)*pits+V(7,6.5f,6)*fuzz;
        detail+=V(6,2,2)*sn(u*.34f,y*.33f,238)+V(9,8,6)*(z-.42f);
        detail-=V(18,17,15)*pow4(pos(-pits))*jac+V(46,43,41)*freckle;
        detail-=V(21,30,26)*cheek*pow4(pos(sn(u*.41f,y*.374f,744)));
        float crease=gauss((abs(x)-26)/10,(y+62)/17);
        float big=sn(.29f*u,.33f*y,21)+.37f*sn(.51f*u,.42f*y,23);
        float tiny=sn(2.7f*u+.03f*y,2.4f*y-.36f*u,27);
        float sun=sn(.04f*u-.021f*y,.06f*y,646);
        detail+=V(7,6,9)*big*(.76f+.33f*crease+.34f*cheek);
        detail+=V(2,4,5)*sun+V(5,5,5)*tiny;
        detail-=V(29,41,43)*pow4(pos(-big*.76f-.03f))*cheek;
        c+=detail*.72f*weather*smooth(31,134,lum(c));
        float grease=gauss((abs(x)-32)/24,(y+38)/35);
        float pitLight=sn(u*1.14f+.13f*z,y*1.03f,412);
        float bridge=gauss(x/12,(y+28)/19);
        float freckles=pow4(pos(sn(u*.371f,y*.319f,135)))*
            (.3f+.72f*pow4(pos(sn(u*.814f,y*1.19f,29))));
        c-=V(24,26,19)*freckles*grease;
        c+=V(9,9,10)*pow8(pos(pitLight))*(.46f*grease+bridge);
        // Tiny low-contrast follicles over the chin and cheek trail shadow.
        float whisker=pow8(pos(-sn(u*1.24f+.016f*y,y*1.062f,563)));
        c-=V(19,20,21)*whisker*gauss(x/14,(y+95.3f)/7.9f);
        return c;
    }
    // A transverse curve from the chin to the nape. At each station we
    // join the actual facial section to the moving neckline in three
    // dimensions. The second ring turns the direction under the bone.
    struct Link {
        float a, seam, meridian, depth;
        V jaw, out, under, tangent, anchor, in;
        // A short displacement curve along the meridian. The sampling
        // intervals are finer on the inside of the mandibular turn.
        static constexpr int intervals=44, seamAt=26;
        array<V,intervals+1> correction{};
    };
    Link mandible(float a) const {
        static constexpr float stations[][7]={
            // skull angle, cheek margin, underside x/y/z, throat angle, depth
            {0,-93.64f,1.42f,-101.08f,69.3f,.000f,119.6f},
            {.21f,-93.46f,5.71f,-100.51f,69.1f,.117f,119.3f},
            {.51f,-92.78f,13.07f,-98.65f,67.3f,.290f,118.7f},
            {.82f,-90.71f,21.93f,-95.11f,61.4f,.514f,117.3f},
            {1.09f,-87.86f,29.47f,-92.43f,55.1f,.713f,115.3f},
            {1.38f,-80.63f,38.07f,-88.49f,39.2f,1.02f,110.7f},
            {1.57f,-72.83f,43.82f,-83.46f,28.8f,1.24f,108.4f},
            {1.82f,-61.69f,49.91f,-73.82f,12.7f,1.474f,101.7f},
            {2.08f,-52.06f,48.42f,-66.18f,-6.8f,1.824f,94.5f},
            {2.33f,-47.78f,43.66f,-62.81f,-26.3f,2.185f,91.48f},
            {2.67f,-45.1f,26.19f,-62.03f,-55.7f,2.614f,90.1f},
            {2.94f,-44.f,11.12f,-61.87f,-65.21f,2.92f,90.f},
            {PI,-44.f,0.f,-61.9f,-68.3f,PI,90.f}};
        float A=abs(a),side=copysignf(1.f,a);
        auto row=track(A,stations);
        float merge=smooth(2.15f,0.f,A);
        // Match the natural midline of the asymmetric chin at the seam.
        float x=1.53f*merge+side*(row[1]-1.42f*g(A*4));
        float y=row[2]+1.08f*sinf(a*1.51f)*merge-.49f*gauss((x-16)/8.16f,(row[2]+99)/11.3f);
        float z=row[3]+.71f*sinf(a)*merge;
        // The masseter ends on a curved angle, above the mental pad.
        // Pull the lower plane up behind it to preserve the submandibular hollow.
        y+=3.66f*gauss((A-1.33f)/.63f,(z-31.f)/42.f)+2.04f*gauss((A-.77f)/.46f,(z-59.f)/24.f);
        z+=1.44f*merge;
        V q=skull(a,row[0]);
        V p=acting(q),pre=acting(skull(a,row[0]+.87f));
        V b=acting(V(x,y,z));
        float u=.5f+side*row[4]/TAU, depth=row[5];
        V neck=throat(u,(depth-35)/183.f);
        V below=throat(u,(depth-34.34f)/183.f);
        float tip=smooth(1.42f,.1f,A);
        V out=unit(p-pre)*(4.84f+3.75f*tip);
        V span=H.local(neck-p);
        V direction=V(span.x*.91f,span.y*(1-.81f*tip),span.z);
        direction=unit(H.dir(direction));
        Link result{a,row[0],u,depth,p,out,b,direction,neck,unit(below-neck)};
        constexpr int segments=Link::intervals, seam=Link::seamAt;
        // Average over actual arclength on the loft, instead of its
        // nonuniform parameters. The skin rolls across the jaw bone,
        // keeping the chin tight and the angle below the ear round.
        float width=smooth(.22f,1.06f,A)*smooth(2.44f,1.91f,A);
        float sigma=2.04f+3.52f*width;
        float factor=-.5f/(sigma*sigma);
        V spare;
        array<V,segments+1> rail;
        array<float,segments+1> arc{};
        for(int i=0;i<=segments;i++){
            float h=(i-seam)*(i<seam?.024f:.008f);
            rail[i]=unrounded(result,h,spare);
            if(i)arc[i]=arc[i-1]+length(rail[i]-rail[i-1]);
        }
        for(int i=3;i<segments-2;i++){
            float distance=arc[i]-arc[seam];
            float w=smooth(18,7,abs(distance))*smooth(1,8,i)*smooth(segments-1,segments-8,i);
            if(w<.0001f)continue;
            float sum=0;
            V correction;
            for(int j=1;j<segments;j++){
                float delta=arc[j]-arc[i];
                float g=expf(factor*delta*delta)*(arc[j+1]-arc[j-1]);
                sum+=g;correction+=g*(rail[j]-rail[i]);
            }
            V shift=correction/max(.001f,sum);
            V tangent=unit(rail[i+1]-rail[i-1]);
            result.correction[i]=(shift-tangent*(dot(tangent,shift)*.83f))*w;
        }
        return result;
    }
    V unrounded(const Link& l,float h,V& rest) const {
        if(h>=0){
            float y=mix(l.seam,110.f,h);
            rest=skull(l.a,y);
            V p=acting(rest);
            if(y>-43 && y<-13 && rest.z>68 && abs(rest.x)<22)rest.y=y;
            return p;
        }
        V p;
        if(h<=-1) {
            float z=mix(l.depth,217.9f,-1-h);
            p=throat(l.meridian,(z-35)/183.f);
        }else if(h<-.432f) {
            float t=(-h-.432f)/.568f;
            float length1=length(l.anchor-l.under);
            p=bez(l.under,l.under+l.tangent*(length1*.36f),
                         l.anchor-l.in*(length1*.39f),l.anchor,t);
        }else{
            float t=-h/.432f;
            float length1=length(l.under-l.jaw);
            p=bez(l.jaw,l.jaw+l.out,l.under-l.tangent*(length1*.43f),l.under,t);
        }
        rest=H.local(p);
        // Wide shots have a slightly longer portrait optic. Ease that
        // perspective down into the jacket without a second projected seam.
        if(!s.close&&h<-.73f){
            float scale=mix(1.f,s.cam.lens/s.portraitOptic().lens,smooth(-.73f,-1.68f,h));
            V ref=H(0,0,104);
            p.x=ref.x+(p.x-ref.x)*scale;
            p.y=ref.y+(p.y-ref.y)*scale;
        }
        return p;
    }
    V envelope(const Link& l,float h,V& rest) const {
        V p=unrounded(l,h,rest);
        // The mandibular plane tightens when the head lifts. Carry the
        // compression under the ramus into the throat on the same surface.
        float strain=.74f*g((time-52.14f)/.71f)*smooth(.08f,.64f,H.z.x);
        float pull=gauss((l.a+1.27f)/.67f,(h+.022f)/.169f);
        float fold=gauss((l.a+1.16f)/.82f,(h+.29f)/.28f);
        p+=strain*(H.y*(2.07f*pull+2.24f*fold)+H.x*(1.86f*pull+.72f*fold));
        float j=Link::seamAt+h*(h<0?1/.024f:1/.008f);
        if(j<1||j>=Link::intervals-1)return p;
        int i=int(j);float u=j-i;
        auto& C=l.correction;
        V off=bez(C[i],C[i]+(C[i+1]-C[i-1])*(1.f/6.f),
                  C[i+1]-(C[i+2]-C[i])*(1.f/6.f),C[i+1],u);
        p+=off;
        rest=mix(rest,H.local(p),smooth(.053f,.012f,h));
        return p;
    }
    template<class F>void castActor(F&& sink)const{
        constexpr int M=184;
        array<Link,M+1> columns;
        for(int i=0;i<=M;i++){
            float a=(float(i)/M-.5f)*TAU;
            columns[i]=mandible(a-.66f*sinf(a));
        }
        sink(M,222,[&](float u,float v){
            V rest;
            float h=v>.3f?(v-.3f)/.7f:(v-.3f)/.15f;
            return envelope(columns[int(M*u+.5f)],h,rest);
        });
    }
    // Keep the projection/intersection pass separate from material
    // evaluation. Every triangle, including the rear of the ear and chin,
    // participates in tissue transport, shadows and the depth contest.
    // Only the final visible vertices need the full pigment and pore pass.
    template<class Shade>void epidermisPass(int m,int n,const vector<V>& p,Shade shade){
        auto finish=[&](V c,int i,int j){return skinTexture(c,i,j);};
        auto point=[&](float u,float v){return p[int(u*m+.5f)+(m+1)*int(v*n+.5f)];};
        if(d.receiver||lod<2){d.patch(m,n,point,shade,finish,true);return;}
        Film& f=d.f;
        const int pitch=m+1;
        vector<unsigned char> touched(f.w*f.h,0);
        vector<V> pts(p.size()),lit(p.size());
        for(size_t k=0;k<p.size();k++)pts[k]=d.proj(p[k]);
        auto hit=[&](V uv,int i,int j){touched[j*f.w+i]=1;return uv;};
        // Store a barycentric pair and an exact integer triangle index
        // in the three channels of each pixel that passes the z test.
        for(int j=0;j<n;j++)for(int i=0;i<m;i++){
            int a=i+pitch*j,b=a+1,c=b+pitch,e=a+pitch;
            float z=2.f*a;
            d.triangle({pts[a],{0,0,z}},{pts[b],{1,0,z}},{pts[c],{0,1,z}},hit);
            z+=1.f;
            d.triangle({pts[a],{0,0,z}},{pts[c],{1,0,z}},{pts[e],{0,1,z}},hit);
        }
        vector<unsigned char> used(p.size(),0);
        for(size_t k=0;k<touched.size();k++)if(touched[k]){
            int tri=int(f.rgb[k].z),a=tri>>1;
            used[a]=used[a+pitch+1]=used[a+((tri&1)?pitch:1)]=1;
        }
        const float du=1.f/m,dv=1.f/n;
        for(int j=0;j<=n;j++)for(int i=0;i<=m;i++){
            int k=j*pitch+i;if(!used[k])continue;
            V ds=p[k+(i<m?1:1-m)]-p[k+(i?-1:m-1)];
            V dt=p[k+(j<n?pitch:0)]-p[k-(j?pitch:0)];
            V norm=unit(cross(ds,dt));
            if(dot(norm,d.cam.eye-p[k])<0)norm=-norm;
            lit[k]=shade(p[k],norm,i*du,j*dv);
        }
        // Spread irradiance over the narrow join below the masseter.
        // Neighbours follow the actual mesh, with a short diffusion length.
        vector<V> direct=lit;
        for(int j=2;j<n-1;j++){
            const int faceRows=count(125,225,471),bridgeRows=count(26,48,94);
            int deltaRow=j-n+faceRows;
            float h=float(deltaRow)/(deltaRow>=0?faceRows:bridgeRows);
            if(h<-.34f||h>.086f)continue;
            for(int i=1;i<m;i++){
                int k=i+pitch*j;
                if(!used[k])continue;
                V sum;float w=0;
                for(int q=-2;q<=2;q++){
                    int a=k+q*pitch;
                    if(!used[a])continue;
                    V delta=p[a]-p[k];
                    float t=expf(-dot(delta,delta)*.094f);sum+=direct[a]*t;w+=t;
                }
                float blur=.86f*smooth(-.34f,-.16f,h)*smooth(.086f,.028f,h);
                lit[k]=mix(lit[k],sum/max(w,.0001f),blur);
            }
        }
        for(int j=0;j<f.h;j++)for(int i=0;i<f.w;i++){
            int k=j*f.w+i;if(!touched[k])continue;
            V uv=f.rgb[k];
            int tri=int(uv.z),a=tri>>1,b=a+1+(tri&1)*pitch,c=a+pitch+1-(tri&1);
            V base=lit[a];
            f.rgb[k]=finish(base+(lit[b]-base)*uv.x+(lit[c]-base)*uv.y,i,j);
        }
    }
    void jaw(){
        int n=count(104,210,472),head=count(125,225,471);
        int junction=count(26,48,94),base=count(33,67,118),m=head+junction+base;
        vector<V> rest((n+1)*(m+1));
        auto id=[&](float u,float v){return int(v*m+.5f)*(n+1)+int(u*n+.5f);};
        auto coordinate=[&](float v){
            float j=roundf(v*m);
            if(j<base)return j/base-2;
            if(j<base+junction)return (j-base)/junction-1;
            return (j-base-junction)/head;
        };
        vector<Link> links(n+1);
        for(int i=0;i<=n;i++) {
            float a=(float(i)/n-.5f)*TAU;
            links[i]=mandible(a-.66f*sinf(a));
        }
        vector<V> points(rest.size());
        for(int j=0;j<=m;j++){
            float h=coordinate(float(j)/m);
            for(int i=0;i<=n;i++){
                size_t k=i+(n+1)*j;
                points[k]=envelope(links[i],h,rest[k]);
            }
        }
        tissue::Field field(n,m);
        if(panels.ready)panels.transport(field,points,d.cam);
        epidermisPass(n,m,points,[&](V p,V N,float u,float v){
            int key=id(u,v);
            V q=rest[key];
            auto epidermis=[&](float shade,float blood){
                if(!panels.ready)return skin(p,N,shade,blood);
                return panels.finish(p,N,shade,blood,field.samples[key],field.result[key]);
            };
            float h=coordinate(v);
            float neckMix=smooth(-.085f,-.72f,h);
            auto throatLight=[&](){
                float depth=-p.y;
                float front=smooth(-.29f,.96f,cosf(TAU*(links[int(u*n+.5f)].meridian-.5f)));
                float under=expf(-pos(depth-99.f)*.047f);
                float contact=smooth(149.f,174.f,depth);
                float shade=.978f-.19f*under-.246f*contact;
                shade-=.07f*gauss((p.y+151)/17,(p.x-36)/36);
                shade+=.024f*g((N.x+.77f)*4.f);
                float red=.45f+.26f*front+.12f*g((depth-139)/18);
                V light=epidermis(shade,red)+V(8,4,3)*smooth(97,160,depth);
                float turn=sin((s.headTurn-s.swivel)*DEG);
                float nearJaw=g((depth-112)/21.f);
                // The near awning ends as she turns past the crossing.
                // A second street-facing bounce now reaches her throat.
                float curb=smooth(-.17f,.58f,turn)*g((time-52.21f)/.76f);
                light+=V(31,36,38)*curb*gauss((depth-116.7f)/32.f,(p.x+12.7f)/35.7f);
                float window=smooth(18,-32,p.x);
                float farShoulder=smooth(-9,38,p.x);
                float shoulder=smooth(91,119,depth);
                // Reflection from the pavement migrates below the chin.
                light+=V(5,9,11)*window*nearJaw;
                light+=V(-8,1,12)*farShoulder*shoulder;
                light+=V(8,9,12)*g((p.x+12)/19.f)*smooth(89,118,depth);
                light+=V(8,10,14)*smooth(96,118,depth)*abs(turn);
                light-=V(11,18,21)*g((depth-104)/14.f)*g((p.x-5-24*turn)/15.8f);
                light+=V(13,8,4)*window*smooth(.06f,.65f,turn)*nearJaw;
                light-=V(19,25,29)*smooth(11,41,p.x)*smooth(.42f,.92f,-turn)*smooth(83,119,depth);
                light-=V(5,12,14)*g((depth-121.1f+5.17f*sinf(u*TAU-.81f))/8.3f);
                float key=smooth(.032f,.45f,turn);
                float back=smooth(.39f,.75f,-turn);
                light-=V(10,22,27)*g((depth-108)/23.7f)*g((p.x+6)/18.6f);
                light-=V(14,15,12)*g((depth-136)/38.f)*smooth(3,42,p.x);
                light-=V(13,16,16)*window*key*g((depth-127.3f)/27.4f);
                light-=V(14,14,18)*window*back*g((depth-139.f)/34.3f);
                light-=V(12,9,5)*g((depth-94.4f)/19.f)*back;
                float az=TAU*(links[int(u*n+.5f)].meridian-.5f);
                float muscleAxis=.226f+1.14f*smooth(169,63,depth)+.163f*sinf(az)*turn;
                float tense=clamp01(-sinf(az)*turn);
                float dip=abs(az)-muscleAxis-.31f*smooth(98,154,depth);
                float lobe=g((depth-133.4f)/33.9f);
                light+=V(11,20,24)*tense*lobe*g((dip+.22f)/.22f);
                light-=V(26,37,39)*tense*lobe*g((dip-.42f)/.41f);
                float ridge=sin(az),roll=cos(az);
                float axis=depth+8.18f*ridge*ridge+4.5f*ridge*turn+2.57f*roll*s.headLift*.11f;
                float edge=depth+8.15f*ridge*ridge+4.41f*sinf(2.51f*az)+.087f*s.headLift;
                float falls=g((axis-124.2f)/1.86f)+.78f*g((edge-137.4f)/1.37f)+.57f*g((edge-148.51f)/1.62f);
                float rises=g((axis-121.4f)/2.2f)+.78f*g((edge-135.5f)/1.86f)+.52f*g((edge-146.42f)/1.6f);
                float flex=front*(.37f+.47f*back+.24f*key);
                light+=V(8,11,13)*rises*flex-V(15,18,16)*falls*flex;
                light+=V(7,9,11)*gauss((depth-110.57f)/9.2f,(p.x+11.5f)/19.3f)*back;
                light-=V(26,22,26)*back*lobe*front;
                light-=V(17,13,15)*window*back*lobe*front;
                // Broken overhead light falls across the long muscle as
                // the head swings back. The cast shadow stays on the throat.
                float lowerFace=abs(links[int(u*n+.5f)].a);
                float trip=g((time-52.18f)/.71f);
                // High chin, visible contralateral sternocleidomastoid.
                float run=az+1.32f-.0082f*(depth-91.f);
                light-=V(35,34,36)*trip*g(run/.47f)*g((depth-122.3f)/25.f);
                light-=V(12,16,12)*trip*g((run+.27f)/.28f)*g((depth-109.9f)/31.4f);
                light+=V(21,23,19)*trip*gauss((run-.47f)/.24f,(depth-128.2f)/38.f);
                float throatShadow=smooth(.42f,.92f,lowerFace)*smooth(1.94f,1.31f,lowerFace);
                float occJaw=g((h+.407f)/.24f)*throatShadow;
                float forwardTurn=smooth(.038f,.51f,turn);
                float returned=smooth(.07f,.54f,-turn);
                light-=V(27,32,31)*occJaw*(.31f+.37f*returned);
                light-=V(13,11,6)*g((depth-121.8f)/14.81f)*back*front;
                light+=V(14,24,21)*back*gauss((h+.704f)/.174f,(abs(az)-.51f)/.32f);
                light+=V(33,41,40)*gauss((h+.69f)/.21f,(abs(az)-.48f)/.46f)*forwardTurn;
                light-=V(4,3,2)*smooth(.3f,.6f,abs(az))*forwardTurn*g((h+.85f)/.39f);
                float turnPulse=g((time-52.21f)/.79f);
                float platysma=az+.93f+.0094f*(depth-109.f)-.15f*turn;
                light-=V(37,31,27)*turnPulse*g((platysma-.46f)/.29f)*g((depth-125.f)/33.94f);
                light+=V(14,9,4)*turnPulse*g((platysma+.04f)/.21f)*g((depth-133.f)/42.5f);
                light+=V(16,6,-2)*turnPulse*g((platysma-.26f)/.48f)*g((depth-117.3f)/27.35f);
                light-=V(17,27,33)*g((depth-119.3f)/18.12f)*front*back;
                light+=V(12,15,20)*gauss((h+.74f)/.22f,(lowerFace-.69f)/.43f)*(1-returned);
                light+=V(7,12,21)*g((depth-120.f)/24.f)*front*back;
                light+=V(13,7,3)*key*window*smooth(81,113,depth);
                // The dark side of the jaw is still illuminated by the street.
                // Bring up very low values with a smooth skylight contribution.
                float horizon=smooth(-1.29f,-.71f,h)*(.57f+.43f*back);
                light+=V(42,47,56)*horizon*smooth(117.f,-19.f,lum(light));
                return light;
            };
            if(neckMix>=1)return throatLight();
            float x=abs(q.x),y=q.y;
            float face=smooth(8,65,q.z);
            float redness=.82f*gauss((x-41)/22,(y+25)/16)+.86f*gauss(x/16,(y+30)/10);
            float turn=smooth(16,77,abs(s.headTurn));
            float ny;
            float nostril=entry(q.x,y,&ny);
            float ao=1;
            ao-=.415f*smooth(1.69f,.43f,nostril);
            ao-=.21f*gauss((x-15.47f)/1.8f,(y+35.72f)/2.21f);
            ao+=.12f*gauss(x/5.9f,(y+34.71f)/3.36f);
            ao-=.074f*gauss(x/16,(y+36.2f)/1.82f);
            ao-=.071f*gauss((x-50)/17.3f,(y+43-.48f*(x-51))/12.7f);
            ao+=.048f*gauss((x-47)/13,(y+31-.51f*(x-47))/9);
            ao-=.17f*gauss((x-61)/10,(y+18)/21);
            ao-=.28f*gauss((x-61)/7,(y+17)/23)*gauss((q.z-12)/21,0);
            ao-=.029f*gauss((x-29.f)/5.2f,(y+69)/9);
            ao-=.103f*g((y+105)*.111f);
            ao-=.13f*gauss((x-41)/19,(y+76)/11.2f)*turn;
            // Sunglass and brow ambient shadows. Rise towards both hinges.
            float lens=smooth(11,21,x)*smooth(57,47,x);
            float lower=-28.1f+.016f*sq(x-33.1f);
            ao-=.11f*g((y-lower)/3.66f)*lens;
            ao-=.06f*g((y-lower+1)/7.f)*lens;
            ao-=.29f*gauss((x-63)/9,(y+4)/6);
            ao-=.22f*gauss((x-45)/16,(y-5)/7);
            ao-=(.33f-.091f*turn)*gauss((x-24.32f-1.97f*g((time-51.81f)/.47f))/3.09f,(y+58.04f)/3.29f);
            ao-=(.11f-.063f*turn)*gauss((x-22.6f)/7.5f,(y+59.6f)/4.8f);
            ao-=.049f*gauss((x-26.6f+(y+56)*.12f)/3.8f,(y+63.f)/8.f);
            ao-=.063f*gauss((x-10.6f)/5,(y+72)/5.03f);
            ao-=.031f*gauss((x-44.6f)/16.1f,(y+46.5f-(x-43)*.32f)/10.5f);
            ao-=(.155f-.026f*turn)*gauss(x/13,(y+71.6f)/3.97f);
            ao-=.2f*gauss((x-32)/27,(y+7)/18);
            ao-=.11f*gauss((x-56)/13,(y+1)/37);
            ao-=.23f*gauss((x-32)/23,(y-2)/7);
            ao-=.26f*smooth(56,78,y);
            ao-=.17f*gauss((x-59)/13,(y-39)/31);
            ao=mix(.76f,ao,smooth(8,40,q.z));
            V c=epidermis(max(.11f,ao),redness*face);
            c+=V(5,2,-4)*gauss((x-47)/14,(y+33)/17);
            c-=V(5,13,12)*gauss((x-9.1f)/6.4f,(y+30.22f)/4.8f);
            c+=V(10,5,7)*gauss((x-4)/6,(y+33)/4);
            c=mix(c,V(43,14,26),smooth(1.64f,.14f,nostril)*face);
            c-=V(5,8,6)*gauss((x-10.37f)/3.5f,(ny+1.76f)/1.46f)*face;
            c-=V(13,16,18)*gauss((x-4.69f)/6.34f,(y+33.86f)/3.8f)*smooth(-6.63f,2.4f,q.x)*face;
            c-=V(18,23,21)*gauss((x-17.36f)/1.93f,(y+34.16f)/4.41f)*face;
            c+=V(14,11,16)*gauss((x-10.f)/6.6f,(ny+2.35f)/1.41f)*face;
            c-=V(11,17,13)*gauss(x/4.45f,(y+35.27f)/1.67f)*face;
            if(face>.1f&&nostril<7.f) {
                V inner=V(37,13,26)+V(27,21,24)*smooth(1.42f,-1.88f,ny);
                c=mix(c,inner,smooth(1.52f,.33f,nostril)*.53f);
                float exitPlane=gauss((x-10.84f)/5.1f,(ny+1.22f-.27f*(x-10.6f))/1.43f);
                c+=V(36,27,31)*exitPlane*smooth(.52f,.91f,abs(H.z.x));
            }
            c-=V(12,16,17)*gauss((x-15.73f)/3.04f,(y+36.64f)/1.76f)*face;
            float wingCurve=sq((x-12)/6.56f)+sq((y+31.11f-.036f*q.x)/6.25f);
            float arc=g((wingCurve-1.0f)*3.52f)*smooth(-27.f,-34.f,y);
            c-=V(17,23,20)*arc*face;
            c+=V(24,13,19)*gauss((x-14.44f)/2.67f,(y+32.33f)/2.89f)*face;
            c-=V(8,14,11)*gauss((x-16.52f)/2.81f,(y+35.62f)/2.78f)*face;
            c-=V(50,57,56)*gauss(x/4.17f,(y+36.36f)/1.68f)*face;
            c-=V(22,26,28)*gauss((x-3.6f)/6.9f,(y+34.97f)/3.25f)*face;
            c+=V(9,10,12)*gauss(x/4.53f,(y+31.06f)/3.59f)*face;
            c+=V(47,44,46)*gauss((x-10.76f)/4.35f,(ny+1.07f)/1.09f)*face*abs(H.z.x);
            c-=V(12,17,20)*gauss((x-14.18f)/3.22f,(y+33.9f)/3.51f)*face*abs(H.z.x);
            c+=V(4,11,18)*gauss(x/10.37f,(y+19.51f)/6.75f)*face;
            c+=V(7,13,19)*gauss(x/17,(y+41.8f)/5.68f)*face;
            c-=V(16,15,16)*gauss((x-53)/8,(y+34.4f)/23.f)*face;
            c-=V(14,16,19)*gauss((x-9.f)/6,(y-17.8f)/13.1f)*face;
            c+=V(7,12,18)*gauss((x-22.f)/5.5f,(y+51.24f)/4.2f)*face;
            c-=V(28,33,39)*gauss((x-22.67f-1.97f*g((time-51.81f)/.47f))/2.63f,(y+57.69f)/2.17f)*face;
            float strand=gauss((x-28.15f+.173f*(y+62.f))/3.01f,(y+73.1f)/15.2f);
            c-=V(13,18,19)*strand*(.76f-.71f*s.head.z.x*s.head.z.x);
            c-=V(37,41,39)*gauss(x/13,(y+97.39f)/5.2f)*face;
            c-=V(22,32,35)*gauss((q.x+13)/5.29f,(y+95.91f+.4f*q.x)/9.41f)*face;
            c+=V(11,13,16)*gauss((q.x+21)/7.83f,(y+90.f)/6.72f)*face;
            c+=V(12,9,4)*gauss((x-17)/17.8f,(y+96.3f)/4.83f)*face;
            c+=V(8,7,3)*gauss((q.x+22)/12.14f,(y+88.41f)/6.67f)*face;
            c-=V(19,24,31)*gauss((x-15.47f)/7.29f,(y+99.46f)/2.47f)*face;
            c-=V(12,18,23)*gauss((x-9)/13,(y+71.13f)/3.64f)*face;
            c-=V(41,46,53)*gauss(x/13,(y+70.12f)/1.96f)*face;
            c-=V(26,28,31)*gauss((x-23.12f)/3.01f,(y+58.03f)/2.13f)*face*(1-.79f*abs(H.z.x));
            c+=V(-15,-8,1)*gauss(x/9,(y+25.85f)/6.8f)*face;
            c+=V(8,4,7)*g((x-29)/26)*g((y-43)/18);
            c-=V(20,17,14)*gauss((x-14)/8,(y-17)/5.9f);
            c+=V(13,9,8)*gauss((x-17)/8,(y-9)/6);
            c+=V(-10,-6,6)*smooth(31,68,x)*g((y+27)/39);
            if(x>8 && x<52 && y>1 && y<22){
                float z=(x-31)/21.f;
                float eyelid=10.42f-5*z*z+.91f*z;
                c-=V(63,81,83)*(g((y-eyelid)*.93f)+.36f*g((y-eyelid-2.16f)*.78f))*smooth(1,.71f,abs(z));
                c+=V(13,10,11)*g((y-eyelid+2)*1.8f);
            }
            if(lod>1){
                static constexpr float spots[][3]={{42,-32,.55f},{39,-36,.35f},{52.3f,-41.6f,.63f},{43.25f,-36.2f,.46f},
                     {57,-31,.41f},{29,-84,.5f},{-25,-68,.47f},{-39,-37,.39f},{-44,34,.57f},
                     {-40,18,.29f},{51,24,.68f},{44,18,.45f},{56,-25,.53f},{9,-87,.45f},{17,34,.45f}};
                for(auto& spot:spots)c-=V(45,46,43)*gauss((q.x-spot[0])/spot[2],(y-spot[1])/spot[2]);
            }
            if(q.z>35.f&&y>8.f&&y<36.f&&x<55.f)c=stain(c,q);
            if(neckMix>0)c=mix(c,throatLight(),neckMix);
            float submental=smooth(.049f,-.17f,h);
            c+=V(33,39,46)*smooth(102.f,-11.f,lum(c))*submental*(1-neckMix);
            return c;
        });
    }
    void mouth(){
        // The curled free edge and the dry border of the lips have
        // distinct trajectories. Both are rooted in the moving muzzle.
        float widen=.22f*g((time-51.12f)/.29f)+1.71f*g((time-51.81f)/.41f)+1.32f*g((time-52.36f)/.34f);
        float span=25.04f-2.15f*abs(H.z.x)+widen;
        float set=clamp01(smooth(48.9f,50.3f,time)*smooth(52.42f,51.83f,time));
        float profile=abs(H.z.x);
        float gape=aperture*(.85f+.29f*set+.16f*g((time-52.29f)/.121f));
        gape*=1-.31f*g((time-40.92f)/.52f);
        gape+=.14f*g((time-52.41f)/.215f)+.076f*g((time-51.75f)/.14f);
        auto mid=[&](float x){
            float contour=-57.9f+.02f*x-.27f*g((x-.37f)*3.8f)+.11f*sinf(3.2f*PI*x+.24f);
            contour-=.16f*g(x*3.26f);
            contour-=1.31f*x*g((time-51.63f)/.71f);
            contour+=1.26f*x*g((time-52.32f)/.46f);
            contour+=.14f*x*set-.42f*x*(1-set)*bias;
            contour+=.32f*skew*x+.22f*sin(1.36f*PI*x)-.84f*pow4(x)+.18f*x*x;
            contour+=.24f*set*g((x+.46f)*3.75f)-.21f*g((x-.52f)*4.11f);
            return contour;
        };
        auto slit=[&](float x){
            float taper=smooth(.916f,.21f,abs(x));
            float lobe=.17f*g((x+.21f)*6.53f)-.12f*g((x-.1f)*5.94f);
            return (.066f+(2.04f+1.47f*profile)*gape)*taper*(1+lobe-.18f*skew*x);
        };
        auto lip=[&](float u,float v,bool lower){
            float x=2*u-1,ax=abs(x);
            float X=x*span+.21f+.43f*pow4(x);
            float b=pos(1-x*x),separation=slit(x);
            float muscle=.18f*smile+.31f*purse;
            float bow=10.18f*powf(b,.89f)-1.31f*b*g((x+.014f)*6.13f);
            bow+=1.74f*g((x+.31f)/.28f)+1.81f*g((x-.314f)/.247f);
            bow+=.13f*sinf(PI*7.7f*x)-.25f*g((x+.72f)*6);
            float lowerBorder=-(11.84f+separation*.23f+.72f*profile)*powf(b,.762f);
            lowerBorder-=.19f*g((x-.28f)/.31f);
            lowerBorder+=.07f*g((x+.13f)/.13f);
            float height=lower?lowerBorder:bow;
            height*=(.94f+.06f*smooth(.94f,.46f,ax))*(1.f-.092f*purse);
            float irregular=.126f*sn(17*x,2.1f)+.072f*sn(x*47,3)
                           -(lower?.21f:.44f)*g((x+.22f)/.42f)+.089f*x;
            float y=mid(x)+mix(lower?-separation:separation,height,v)+irregular*v;
            y+=.48f*profile*g((x+.36f)*1.97f)+.64f*x*pow4(x)-.21f*profile*pow4(x);
            float taper=smooth(.63f,1.f,ax);
            y+=(lower?-1.25f:1.46f)*taper*smooth(1.f,.904f,ax)*v;
            float bell=powf(pos(sinf(PI*v)),.79f);
            // Cup of the lower lip and the two tubercles of the upper.
            // The philtral pillars flatten where they meet the vermilion.
            float bulge=(lower?2.41f:2.84f)*b*(.77f+.56f*bell-.79f*powf(v,1.68f));
            float tubercles=g((x+.321f)*4.5f)+.93f*g((x-.277f)*4.91f);
            if(lower){
                bulge+=.38f*tubercles*bell+.47f*g((x+.11f)*4.79f)*bell;
                bulge-=.71f*g(x*3.41f)*g((v-.19f)*3.71f);
                bulge-=.91f*profile*g((x+.18f)*3.71f)*g((v-.27f)*3.04f);
                bulge+=.47f*g((x-.11f)*3.48f)*g((v-.77f)*4.7f);
                bulge+=.68f*g((abs(x)-.52f)*4.34f)*g((v-.65f)*3.14f);
            }else{
                bulge+=.47f*tubercles*bell+.73f*g((x-.04f)*4.33f)*bell;
                bulge+=.32f*g((x+.17f)*2.4f)*g((v-.22f)*4.38f);
            }
            bulge+=.51f*purse*bell*b*(lower?1.f:.43f)+profile*b*(.02f+1.56f*bell);
            // On lip release the lower vermilion rolls out, continuing
            // ahead of the incisors even when their edges are exposed.
            if(lower)bulge+=profile*b*(.36f+.57f*smooth(.39f,.92f,v));
            bulge-=.71f*gauss((ax-.86f)/.12f,v/.4f);
            bulge-=.24f*g((ax-.81f)*8.1f)*muscle;
            float curl=pow4(pos(1-v*6.f))*(lower?.46f:.23f)*b;
            float dent=sn(x*24.4f-v*(x+.41f),v*1.56f,157);
            float flesh=.14f*sn(x*11+v*.48f,v*2.1f)+.092f*dent*bell;
            float z=surface(X,y)+.26f+bulge*(1-.34f*taper)+.27f*g((y+54)/9)+flesh-curl;
            z+=.64f*smooth(.59f,.87f,ax)+.34f*bell*pow4(x);
            z-=.37f*pow8(v)*b;
            y+=.24f*v*bell*(lower?1.f:-1.f);
            return acting(X,y,z);
        };
        // The oral cavity and the slightly skewed lower edges of the
        // two incisors. The inner surfaces are hidden by the rolled edge
        // of the lip when she draws the corners back together.
        d.patch(count(39,89,153),count(8,16,31),[&](float u,float v){
            float x=u*2-1,X=x*(span+.03f)+.29f;
            float y=mid(x)+(v-.5f)*(4.48f*slit(x)+.54f)*smooth(.995f,.48f,abs(x));
            float depth=.486f+.32f*g(x/.48f);
            return acting(X,y,surface(X,y)+depth);
        },[&](V p,V,float u,float v){
            float red=.43f+.33f*sn(u*7,v*3,755);
            return V(25,1,9)+V(32,4,9)*red*g((v-.12f)*3.73f);
        });
        if(gape>.021f)for(int i=-2;i<2;i++){
            float w=i==0||i==-1?7.61f:5.89f;
            float center=(i<0?-1:1)*(w/2+(i==-1||i==0?0:7.62f))+.47f;
            d.patch(count(9,16,25),count(4,7,12),[&](float u,float v){
                float a=2*u-1;
                float X=center+.497f*w*a,x=X/span;
                float left=i<0?.034f:-.012f;
                float bite=.21f+left*a+.091f*pow4(a)+.34f*smooth(7,14,abs(X));
                float y=mid(x)+slit(x)*(v*1.81f-.99f+.87f*bite)+.087f*(i==0?1:-1);
                float z=surface(X,y)+.92f+.39f*(1-a*a)+ .23f*v;
                return acting(X,y,z);
            },[&](V p,V n,float u,float v){
                float groove=1-pow8(2*u-1);
                float shadow=smooth(-.14f,.18f,v)*smooth(1.f,.52f,v)*(.74f+.26f*groove);
                float emergence=smooth(.021f,.14f,gape)*smooth(13.4f,5.06f,abs(center));
                float side=clamp01(-H.z.x);
                float turned=smooth(26,33,s.headTurn)*g((time-52.57f)/.61f);
                float fade=emergence*shadow*(.79f+1.17f*side)*(1-.39f*turned);
                fade*=1+.31f*g((time-52.46f)/.22f);
                float mottling=.94f+.09f*sn(9*u,4*v,17);
                return mix(V(44,2,15),V(109,84,99),clamp01(fade*mottling*groove)*(.87f+1.17f*side));
            });
        }
        for(bool lower:{false,true})d.patch(count(56,117,232),count(16,36,84),
        [&](float u,float v){return lip(u,v,lower);},
        [&](V p,V n,float u,float v){
            float x=2*u-1,ax=abs(x);
            V toEye=d.cam.view(p);
            float nl=dot(n,unit(V(-.814f,.57f,.68f)));
            float grazing=1-clamp01(dot(n,toEye));
            float up=pos(dot(n,unit(V(-.31f,.51f,.86f))));
            float ao=(1-.485f*pow4(x))*mix(.65f-.21f*smooth(.05f,.37f,gape),1,smooth(.009f,.146f,v));
            ao*=.98f+.063f*sn(u*6.41f,v*5,91);
            // The matte pigment has lower reflectance in deep creases.
            // A narrow film along the wet edge catches the window.
            float light=clamp01(.54f+.44f*nl+.14f*up);
            V base=lower?V(206,2,60):V(165,1,55);
            V color=mix(V(68,0,22),base,light);
            if(lower){
                color+=V(26,5,20)*pow4(up);
                color*=1-(.31f-.1f*profile)*smooth(.46f,.91f,v);
                color*=1-.23f*smooth(.38f,.94f,u);
                color+=V(7,13,29)*smooth(.49f,.95f,u)*g((v-.37f)*3.8f);
                color+=V(20,8,18)*profile*g((v-.51f)*3.67f);
                color+=V(20,4,11)*g((x-.11f)*4.58f)*g((v-.44f)*3.22f);
                color+=V(11,0,3)*g((v-.36f)*5.31f)+V(23,4,15)*profile*pow4(up);
            }else{
                color*=.53f+.452f*smooth(.18f,.865f,v);
                color+=V(11,1,13)*profile;
                color+=V(9,1,5)*g((v-.44f)/.31f);
                color*=1-.34f*smooth(.29f,.78f,u);
                color+=V(18,0,2)*smooth(.28f,.81f,v);
            }
            float wrinkle=sn(u*22+v*1.2f,v*3,21);
            float strain=u*51+v*x*4.3f+.42f*wrinkle;
            float groove=sn(strain,v*2.17f)+.47f*sn(strain*2,v*14);
            float edgePigment=sn(119*u,v*15,769)+.51f*sn(54*u,v*8,43);
            float oil=pow4(pos(sn(73*u+v,v*33,48)+.21f*edgePigment));
            float broken=clamp01(.71f+.31f*wrinkle+.26f*groove);
            float band=g((v-.3f-.08f*x-.073f*wrinkle)*8.f);
            color+=V(41,19,33)*oil*pow4(up);
            color+=V(8,4,6)*groove*broken+V(6,2,3)*wrinkle;
            color+=V(48,11,24)*band*broken*(lower?.43f:.23f);
            color+=V(43,24,29)*clamp01(pow4(oil))*g((v-.42f)*4.61f)*smooth(.41f,.72f,u);
            color+=V(42,13,27)*g((v-.183f-.05f*x)*10.f)*broken*(lower?.78f:.08f);
            color+=V(36,26,31)*grazing*pow4(up);
            color*=ao*(.974f+.089f*g((u-.27f)*4));
            float edge=smooth(.772f+.072f*edgePigment,1.014f,v);
            edge=max(edge,.88f*smooth(.856f,1.006f,ax));
            if(edge>0){
                V skinEdge=skin(p,n,.83f,.69f);
                skinEdge=mix(skinEdge,V(93,0,31),.123f+.38f*smooth(.63f,1.f,ax));
                color=mix(color,skinEdge,edge);
                color+=V(6,5,4)*edgePigment*edge;
            }
            if(!s.close) color=color*V(.69f,.67f,.68f)+V(6,3,4);
            return color;
        });
    }
    void eyelids(){
        // Sclera, iris, mobile upper lid, crease and lashes behind the sunglass rims.
        for(float side:{-1.f,1.f}){
            float lift=question*.36f;
            auto arc=[&](float u,float v){
                float h=.5f-.5f*cosf(u*PI);
                float x=side*(9+37*h);
                float t=pos(sinf(PI*h));
                float y=-8.8f+17.7f*v+t*(1.92f+lift)-.81f*h;
                float sphere=8.42f*powf(pos(t),.91f)*powf(sinf(PI*v)+.000001f,1.37f);
                float z=surface(x,y)+(sphere+.35f)*smooth(0,.31f,t);
                z+=1.84f*g((y-5.83f)/4.1f)*t*smooth(1,.78f,v);
                z-=1.9f*(1-smooth(0,.21f,v)*smooth(1,.64f,v)*smooth(0,.31f,t));
                return acting(x,y,z);
            };
            d.patch(count(20,43,88),count(10,28,58),arc,[&](V p,V n,float u,float v){
                V q=H.local(p);
                float x=abs(q.x);
                float opening=3.7f*smooth(11,17,x)*smooth(51,42,x);
                float y=q.y+.2f-.06f*(x-27);
                float dist=abs(y)-opening;
                float weight=1-.18f*g((dist-3.11f)/1.44f);
                float blend=smooth(0,.25f,v)*smooth(1,.68f,v)*smooth(0,.17f,u)*smooth(1,.83f,u);
                V color=skin(p,n,mix(.95f,.81f*weight,blend),.18f);
                if(y>0)color-=V(21,24,28)*g((dist-3.54f)*1.36f);
                V eye=mix(V(134,134,144),V(35,27,35),smooth(41,22,sq(x-31-bias*side)+sq(y)));
                color=mix(color,eye,smooth(.85f,-.3f,dist));
                if(y>0)color=mix(color,V(18,15,21),g((dist-.42f)*1.4f));
                return mix(skin(p,H.z,.91f,.12f),color,blend);
            });
        }
    }
    struct Brow {
        float u,center,radius;
        V root;
    };
    Brow follicle(float side,float x)const{
        float lo=9.14f+.36f*side,len=41.71f+.21f*side;
        float u=(x-lo)/len;
        float t=clamp01(u);
        float ridge=20.32f+4.89f*sinf(PI*(.854f*t+.037f));
        ridge-=5.17f*pow4(t)+.68f*(1.f-smooth(.22f,.62f,t));
        ridge+=side*(.82f-.37f*t)+.24f*sn(t*5,side*3.5f,69)+.13f*sinf(13*t+side);
        ridge+=.07f*g((t-.046f)/.17f)+.11f*g((t-.31f)/.26f);
        float radius=.31f+3.73f*smooth(1.12f,.16f,t);
        radius+=.17f*sinf((5.12f*t+.03f)*PI)*smooth(.82f,.31f,t);
        radius-=.44f*g((t-.01f)/.13f);
        return {u,ridge,radius,V(x*side,ridge,0)};
    }
    V stain(V c,V q)const {
        // The stippled cosmetic and dispersed shadow sit on the frontalis
        // surface. There is no second opaque surface under the hair roots.
        float side=copysignf(1,q.x);
        Brow b=follicle(side,abs(q.x));
        float u=b.u;
        float reach=smooth(-.089f,.093f,u)*smooth(1.077f,.828f,u);
        float dy=q.y-b.center;
        float shade=g((dy+.58f)/(b.radius+1.65f))*reach;
        c-=V(21,23,24)*shade;
        c-=V(13,18,22)*gauss((abs(q.x)-12)/7.34f,(q.y-19)/6.88f);
        float pitch=sn(u*36-dy*.184f,dy*.655f,315)+.41f*sn(u*64+dy*.49f,dy*.98f,644);
        float length=smooth(-.041f,.11f,u)*smooth(1.01f,.73f,u);
        float weight=smooth(1.28f,.65f,abs(dy+.21f*pitch)/(b.radius+.16f))*length;
        V shadePigment=V(39,30,41)+V(29,31,35)*pitch;
        c=mix(c,shadePigment,(.57f+.073f*sn(u*7,dy*.42f,671))*weight);
        return c;
    }
    void brows(){
        eyelids();
        for(float side:{-1.f,1.f}){
            auto brow=[&](float u,float v,float depth){
                float x=9.14f+.36f*side+(41.71f+.21f*side)*u;
                Brow b=follicle(side,x);
                float y=b.center+b.radius*v;
                return acting(b.root.x,y,surface(b.root.x,y)+depth);
            };
            int countHairs=count(80,188,451);
            Dice dice{side>0?27u:33u};
            for(int i=0;i<countHairs;i++){
                float u=1.f-powf(dice(),1.28f);
                // Most roots rise towards the tail, a shorter opposing
                // course drops across them from the upper border.
                float mixUp=smooth(.36f,-.07f,u);
                float r=dice();
                bool down=r<.14f+.41f*(1-mixUp);
                float v=down?.41f+.47f*dice():-.93f+1.31f*dice();
                bool outer=i%17==0;
                float co=sn(11.48f*u+side,v*3.67f,14),jitter=dice()-.5f;
                v+=.22f*co+.14f*jitter;
                if(outer) v+=down?.14f:-.16f;
                float climb=.18f+.64f*mixUp+.41f*co+.64f*jitter;
                float dv=down?-.46f-.42f*dice():climb;
                float span=(.127f+.074f*u-.063f*mixUp+.084f*dice())*(.46f+.64f*dice());
                u+=jitter*(.018f+.079f*g(u*8.7f));
                float end=min(u+span,1.012f+.061f*jitter);
                float endv=clamp(v+dv,-.91f,outer?1.33f:1.01f);
                float curl=(down?.087f:.29f)*(.65f+.61f*dice());
                float height=.24f+.64f*dice(),arch=.21f+.19f*dice();
                V last=brow(u,v,.14f+arch*.26f);
                float melanin=powf(dice(),1.69f);
                V dark=V(17,14,25)+V(39,33,39)*melanin;
                float opacity=((outer?.31f:.61f)+.27f*dice())*smooth(1.12f,.62f,u)*(.57f+.43f*smooth(-.07f,.18f,u));
                float catchLight=clamp01(.71f*co+.17f+.27f*dice());
                float width=.072f+.054f*dice();
                if(side<0.f){
                    dark+=V(20,33,59)*smooth(.11f,.68f,u);
                    catchLight+=.26f;
                }
                V prev=dark;
                for(int j=1;j<=5;j++){
                    float t=j*.2f;
                    float w=sinf(PI*t);
                    V current=brow(mix(u,end,t),mix(v,endv,t)+curl*w,.15f+arch*t+height*w);
                    V hue=dark+V(37,36,51)*catchLight*g((t-.46f-.31f*co)*3.85f)+V(16,16,19)*t;
                    d.line(last,current,prev,hue,width*(1-.66f*t),opacity*(1-.39f*pow4(t)),.00004f);
                    last=current;prev=hue;
                }
            }
        }
    }
    struct Auricle {
        struct Point {V pos; float occlusion,relief;};
        int m,n;
        vector<Point> shell;
        template<size_t K>static float lock(V s,const V (&pins)[K]) {
            float d2=100.f;
            V a=pins[0];
            for(int j=1;j<=int((K-1)*4);j++){
                V b=spline(float(j)/((K-1)*4),pins);
                float dx=b.x-a.x,dy=b.y-a.y;
                float k=clamp01(((s.x-a.x)*dx+(s.y-a.y)*dy)/(dx*dx+dy*dy+.00001f));
                V p=mix(a,b,k);
                float t=(sq(s.x-p.x)+sq(s.y-p.y))/sq(p.z);
                d2=min(d2,t);
                a=b;
            }
            return expf(-d2);
        }
        // Each rail carries a radius. The helix returns behind the ear,
        // the antihelix forks around the fossa, and the crura hang over
        // the canal, with a soft fold running down into the lobule.
        static Point sculpt(float u,float r){
            constexpr V outline[]={
                {-3.1f,21.64f},{.7f,24.26f},{6.1f,25.11f},{10.74f,23.37f},{13.41f,20.2f},
                {15.19f,15.1f},{15.88f,8.41f},{15.06f,.42f},{12.7f,-5.98f},
                {8.89f,-10.51f},{3.5f,-16.81f},{-.32f,-22.04f},{-4.71f,-25.84f},
                {-10.82f,-26.37f},{-15.36f,-23.16f},{-16.13f,-18.47f},{-15.34f,-12.21f},
                {-14.02f,-6.47f},{-13.3f,.11f},{-12.32f,5.89f},{-8.42f,13.39f},{-6.19f,18.83f}};
            constexpr V helix[]={
                {-1.9f,-2.41f,1.65f},{-6.7f,5.31f,1.65f},{-8.23f,12.39f,2.41f},{-4.4f,19.67f,2.51f},
                {2.3f,22.49f,2.69f},{9.56f,21.f,2.43f},{12.89f,15.12f,2.56f},{13.46f,5.5f,2.11f},
                {11.94f,-1.73f,2.02f},{8.49f,-7.64f,1.74f},{2.48f,-13.31f,1.76f},{-2.46f,-17.57f,1.6f}};
            constexpr V inner[]={
                {-12.18f,-10.47f,1.86f},{-7.41f,-11.94f,1.92f},{-2.93f,-10.69f,2.01f},
                {2.18f,-9.16f,2.26f},{5.19f,-5.67f,2.78f},{6.16f,1.36f,3.17f},
                {4.81f,7.28f,3.33f},{4.56f,12.53f,2.76f},{3.12f,17.26f,2.37f}};
            constexpr V crus[]={{-4.81f,11.61f,1.34f},{-2.64f,10.02f,1.74f},{.57f,7.82f,1.92f},{4.32f,6.01f,2.49f}};
            constexpr V channel[]={
                {8.64f,18.52f,1.87f},{10.31f,13.02f,1.67f},{10.68f,6.52f,1.71f},
                {9.01f,-1.94f,1.23f},{5.82f,-8.39f,1.16f},{2.11f,-11.56f,.79f},{-3.42f,-14.34f,.94f}};
            constexpr V tragus[]={{-12.86f,3.19f,2.01f},{-11.24f,-1.76f,2.01f},{-12.74f,-6.91f,1.13f}};
            constexpr V tragalNotch[]={{-11.74f,-8.6f,1.31f},{-10.3f,-9.4f,1.26f},{-7.51f,-9.31f,1.38f},{-4.2f,-7.71f,.91f}};
            constexpr V foldEdge[]={{-7.47f,4.23f,1.47f},{-5.13f,1.97f,1.61f},{-1.91f,-.4f,1.96f},{1.26f,-3.45f,1.96f}};
            constexpr V arch[]={{-1.98f,17.81f,1.65f},{2.03f,19.84f,1.61f},{7.19f,18.56f,2.16f},{9.18f,15.32f,1.43f}};
            constexpr V apex[]={{-4.84f,8.77f,1.19f},{-.83f,6.32f,1.24f},{2.17f,4.11f,1.63f},{3.62f,-.32f,1.73f}};
            constexpr V canalEdge[]={{-10.76f,1.59f,1.06f},{-8.54f,-.96f,1.3f},{-9.4f,-5.18f,1.36f},{-8.93f,-8.42f,.84f}};
            // Roll the rim into the back surface before the final return
            // behind the mastoid. The loft is closed, including the lobule.
            float t=smooth(.927f,1.225f,r);
            float roll=smooth(.975f,1.31f,r);
            float radius=r;
            if(r>.926f)radius=.926f+.081f*sinf(min(1.f,(r-.926f)/.127f)*1.5708f)-.86f*roll;
            V q=spline(u,outline,true)*radius;
            float x=q.x,y=q.y,edge=t;
            float rim=lock(q,helix),anti=lock(q,inner),spur=lock(q,crus),dip=lock(q,channel),tab=lock(q,tragus),over=lock(q,arch);
            float lobe=gauss((x+8.94f)/6.17f,(y+20.88f)/5.44f);
            float hollow=gauss((x+6.57f-.46f*y)/4.49f,(y+3.79f-.17f*x)/5.17f);
            float canal=gauss((x+9.76f-.39f*y)/2.72f,(y+3.91f)/4.57f);
            float cup=gauss((x+1.51f+.71f*y)/3.04f,(y-4.78f)/4.01f);
            float bowl=gauss((x-.09f)/4.33f,(y+3.13f)/4.14f);
            float fossa=gauss((x+1.57f)/3.38f,(y-14.07f+.42f*x)/3.54f);
            float under=gauss((x+6.36f)/5.22f,(y+14.2f-.27f*(x+6.1f))/1.36f);
            float notch=lock(q,tragalNotch),slash=lock(q,foldEdge);
            float groove=lock(q,apex),lip=lock(q,canalEdge);
            float ridges=3.38f*rim+3.19f*anti+2.39f*tab+2.43f*spur+2.43f*lobe;
            float fold=ridges-3.84f*hollow-2.65f*canal-3.18f*cup-1.46f*dip-1.78f*over-2.06f*fossa-.89f*under;
            fold-=1.89f*groove+1.26f*lip;
            fold+=1.24f*slash-.81f*notch+.15f*sn(.53f*x,.38f*y,228)*smooth(.93f,.74f,r);
            float root=smooth(.3f,-12.54f,x);
            float off=71.93f+.154f*x+.027f*y+fold;
            off+=2.28f*smooth(-5,10,x)*smooth(-14,9,y);
            off-=1.92f*smooth(14,23,y)*smooth(.3f,1.f,r);
            off-=1.53f*g((x+13.1f)/3.21f)*g((y+17.7f)/4.91f);
            off+=1.73f*g((x+8.8f)/7.03f)*g((y+2.11f)/7.23f);
            off-=3.27f*smooth(-10,-15,x)*smooth(-6,-25,y);
            off-=5.24f*smooth(-6,-13,x)*smooth(-3,14,y);
            off-=1.17f*root*smooth(-14,-25,y);
            off+=2.14f*lobe;
            off+=1.66f*gauss((x+11.46f)/3.4f,(y+3.88f)/6.77f);
            off-=.76f*gauss((x-3.56f)/3.71f,(y+4.34f)/4.5f);
            float outside=mix(off,57.7f+4.76f*smooth(0,21,y),edge);
            outside-=1.24f*smooth(-11,-26,y)*smooth(.7f,1.01f,r);
            float Y=-29.21f+y+.018f*x+edge*mix(1,-1.26f,smooth(-14,10,y));
            Y-=1.92f*smooth(-11.f,-27.16f,y);
            Y+=.48f*gauss((x+11)/3.15f,(y+19)/3.41f);
            float Z=1.28f-x*1.026f-.052f*y+.077f*fold;
            Z-=1.65f*gauss((x+13.13f)/5.46f,(y+21.83f)/6.4f);
            Z-=2.96f*smooth(-8.f,-16.f,x)*smooth(-17,-2,y);
            // A thicker rim at the upper root and a shallow fold around
            // the intertragic incisure separate the two cartilage planes.
            Z+=1.79f*gauss((x+11)/3.76f,(y+2)/4.1f);
            Z-=.93f*gauss((x+5.63f)/8.31f,(y+5.46f)/9.82f);
            Z+=1.54f*gauss((x+12.8f)/2.8f,(y+4.41f)/8.1f);
            float occl=.59f*hollow+.47f*canal+.74f*cup+.27f*bowl+.61f*dip+.64f*over+.71f*fossa+.24f*under+.49f*edge+.26f*notch+.28f*groove+.34f*lip;
            float high=.83f*rim+.83f*anti+.73f*tab+.94f*spur+.37f*lobe+.51f*slash;
            return {{outside,Y,Z},clamp01(occl),high};
        }
        Auricle(int m,int n):m(m),n(n),shell((m+1)*(n+1)) {
            for(int j=0;j<=n;j++)for(int i=0;i<=m;i++)
                shell[j*(m+1)+i]=sculpt(i/float(m),j*1.31f/n);
        }
        const Point& at(float u,float v)const{return shell[int(v*n+.5f)*(m+1)+int(u*m+.5f)];}
    };
    static const Auricle& pinna(int lod){
        if(lod==1){static const Auricle a(48,26);return a;}
        if(lod==2){static const Auricle a(107,63);return a;}
        static const Auricle a(184,119);return a;
    }
    // The near lobule folds against the side of the jaw while the larger
    // cartilage stays seated against the skull. Use this same deformation
    // for the light atlas, wire pivot and visible geometry.
    static V earPoint(const Performance& rig,float side,V q){
        float fold=side>0?.14f:.79f;
        float lobe=smooth(-10,-54,q.y);
        float setting=fold*(.83f+g((rig.frame-1555.9f)/11.1f));
        float lay=setting*(.16f+.84f*lobe);
        float sway=clamp(rig.turnRate,-96.f,96.f)/96.f;
        q.x-=3.97f*lay;
        q.y+=1.46f*lay+.47f*fold*sway;
        q.z+=4.44f*lay-.52f*fold*sway;
        q.z-=.49f*(1.f-fold);
        return rig.head(side*q.x,q.y,q.z);
    }
    template<class F>void castPinna(float side,F&& sink)const{
        auto& mesh=pinna(lod);
        sink(min(90,mesh.m),min(65,mesh.n),[&](float u,float v){
            V q=mesh.at(u,v).pos;
            return earPoint(s,side,q);
        });
    }
    void ears(){
        const auto& shell=pinna(lod);
        for(float side:{-1.f,1.f}){
            int m=shell.m,n=shell.n;
            vector<V> points(shell.shell.size());
            for(size_t i=0;i<points.size();i++){
                V q=shell.shell[i].pos;
                points[i]=earPoint(s,side,q);
            }
            tissue::Field field(m,n);
            if(panels.ready)panels.transport(field,points,d.cam,side);
            auto id=[&](float u,float v){return int(v*n+.5f)*(m+1)+int(u*m+.5f);};
            d.patch(m,n,[&](float u,float v){return points[id(u,v)];},
            [&](V p,V n,float u,float v){
                int k=id(u,v);
                auto detail=shell.shell[k];
                V q=detail.pos;
                float x=1.46f-q.z-.051f*(q.y+29.31f),y=q.y+29.31f;
                float cosine=dot(H.x*side,d.cam.view(p));
                float cheek=smooth(.76f,-.16f,cosine);
                float sidewall=smooth(-.08f,.51f,-cosine);
                float frontal=clamp01(dot(n,d.cam.view(p)));
                float key=clamp01(.46f+.56f*dot(n,unit(V(-.76f,.83f,.72f))));
                V skinColor=panels.ready?panels.finish(p,n,1,.75f,field.samples[k],field.result[k]):skin(p,n,.95f,.74f);
                float base=smooth(.1f,.73f,v);
                // The thin outer rim transmits more red than the thick
                // antihelix. Fold and concha occlusion follow the surface.
                float rim=g((v-.727f)/.068f)*smooth(-20,-9,y);
                float lobe=gauss((x+8.f)/8.6f,(y+19.6f)/7.14f);
                float core=1-smooth(.62f,.891f,v);
                float concha=gauss((x+4.14f)/8.25f,(y+4.67f)/5.68f);
                float warm=smooth(-8.7f,4.47f,x)*(.63f+.37f*base);
                V wax=V(178,151,164)+V(37,46,54)*key+V(18,-4,-6)*warm;
                float blue=gauss((x+6.2f)/14.1f,(y+15.42f)/8.6f);
                wax+=V(6,12,17)*blue;
                float visibility=1-.965f*detail.occlusion;
                float top=g((y-16.78f)/7.01f)*smooth(12.f,-1.75f,x);
                float shadow=gauss((x+7.f)/5.37f,(y-7.91f-.32f*x)/4.21f);
                visibility*=1-.43f*shadow-.23f*top;
                float notch=gauss((x+9.82f-.31f*y)/2.3f,(y+5.81f)/3.49f);
                visibility*=1-.65f*notch;
                V color=mix(skinColor,wax,.47f+.23f*cheek);
                color+=V(24,28,36)*detail.relief*(.74f+.3f*frontal);
                color+=V(24,3,1)*rim;
                V cartilage=V(44,17,29)+V(18,26,39)*concha;
                color=mix(cartilage,color,clamp(visibility,.038f,1.f));
                color+=V(7,12,15)*lobe;
                color+=V(8,13,19)*smooth(-13,-24,y);
                color+=V(27,39,47)*gauss((x+2.9f)/4.4f,(y-9.33f+.57f*x)/1.86f);
                color+=V(16,17,24)*gauss((x-5.4f)/2.91f,(y-5.23f)/9.18f);
                color+=V(14,27,36)*gauss((x+11.68f)/1.94f,(y+3.14f)/6.47f);
                color-=V(15,27,31)*gauss((x+1.8f)/3.61f,(y-13.33f+.25f*x)/3.39f);
                color+=V(13,12,11)*gauss((x+6.87f)/6.08f,(y+12.54f+.23f*x)/1.46f);
                color+=V(6,13,22)*core;
                color+=V(12,24,31)*g((y+1.4f+.71f*x)/1.42f)*gauss((x+1.78f)/5.48f,(y+.37f)/6.63f);
                color-=V(41,53,46)*g((y-2.97f+.82f*x)/1.36f)*gauss((x+3.57f)/6.13f,(y-2.4f)/7.f);
                color-=V(23,31,29)*gauss((x+3.95f)/4.92f,(y-6.21f+.75f*x)/3.27f);
                color-=V(17,41,36)*gauss((x-6.8f-.77f*y)/3.18f,(y+7.31f)/7.09f);
                color+=V(17,17,23)*gauss((x-.87f)/5.4f,(y+6.51f)/2.66f);
                color-=V(21,22,22)*gauss((x+1.87f)/6.1f,(y+2.71f)/2.51f);
                color-=V(18,27,23)*gauss((x-12.5f)/2.8f,(y-2.22f)/11.53f);
                color+=V(10,17,26)*gauss((x+11.73f)/2.61f,(y+2.11f)/6.12f);
                color+=V(10,17,22)*gauss((x+6.6f)/8.f,(y+16.2f)/4.4f);
                float epidermis=sn(x*.86f,y*.88f,331)+.57f*sn(x*2.03f,y*2.07f,641);
                color+=V(6,6,7)*epidermis+V(7,3,1)*sn(x*.36f,y*.44f,116);
                color-=V(20,24,35)*base*smooth(-9.71f,-18,y);
                color-=V(18,26,40)*base*core;
                color-=V(11,24,27)*gauss((x-8.1f)/3.68f,(y+3.6f)/8.33f);
                color-=V(18,42,51)*gauss((x-6.7f-.67f*(y+6.9f))/2.43f,(y+7.71f)/6.4f);
                color-=V(18,18,29)*gauss((x+7.81f)/5.f,(y+5.61f)/4.8f);
                color-=V(28,44,52)*gauss((x-2.43f)/5.1f,(y-2.94f+.71f*x)/1.93f);
                color+=V(23,26,33)*gauss((x+2.19f)/3.2f,(y-11.3f+.75f*x)/1.8f);
                color-=V(38,53,55)*gauss((x+6.26f+.33f*y)/2.27f,(y-5.83f+.21f*x)/5.86f);
                color+=V(15,27,36)*gauss((x+11.63f)/2.86f,(y+1.67f)/5.52f);
                color*=1-.53f*sidewall-.34f*smooth(.84f,1,v);
                color*=1-.48f*cheek*smooth(.76f,.26f,v);
                color+=V(-6,5,17)*cheek;
                color+=V(6,14,19)*cheek*smooth(8,-23,y);
                color+=V(14,9,6)*g((y+19.12f)/6.4f)*warm;
                color-=V(11,14,17)*gauss((x+13.76f)/3.6f,(y+16.33f)/9.f);
                color-=V(21,22,21)*gauss((x+7.11f)/5.6f,(y+22.92f)/1.64f);
                float canal=gauss((x+4.08f-.33f*y)/4.66f,(y+1.82f)/6.82f);
                color=mix(color,V(57,33,55),.421f*canal);
                color+=V(16,27,32)*g((y+9.82f-.33f*x)/4.1f)*g((x+6.12f)/7.1f);
                color+=V(22,25,34)*gauss((x+11.6f-.39f*y)/3.44f,(y+5.31f)/5.83f);
                color-=V(12,15,17)*g((y+21.4f)/9.26f)*g((x+7)/9.5f);
                color-=V(6,9,15)*core*(.44f+.56f*pos(cosine));
                float antitragus=gauss((x+4.71f)/5.4f,(y+10.6f-.34f*x)/2.64f);
                float isthmus=gauss((x+8.91f+.44f*y)/2.91f,(y+.06f)/5.72f);
                float reflex=gauss((x-2.4f)/5.26f,(y+4.67f-.17f*x)/3.73f);
                color+=V(29,31,36)*antitragus+V(32,31,28)*isthmus+V(29,39,42)*reflex;
                color+=V(13,21,25)*gauss((x+5.1f)/6.f,(y+19.63f)/5.74f);
                color-=V(18,13,8)*gauss((x+7.18f-.41f*y)/3.04f,(y+4.34f)/3.9f);
                color+=V(4,21,24)*gauss((x-3.19f)/5.45f,(y+7.61f)/5.27f);
                color-=V(11,14,19)*gauss((x+2.4f)/3.81f,(y+19.47f)/.7f);
                return color;
            },Gouraud{},true);
            // The fastener pierces the fleshy free edge of the lobule.
            // Keep both small studs and the loop on the same moving surface.
            V pin=earPoint(s,side,V(72.92f,-54.46f,10.73f));
            auto metal=[&](V p,V n,float,float){
                V v=d.cam.view(p),r=n*(2*dot(n,v))-v;
                float glint=g((r.x-.17f)*3.61f)+pow16(pos(dot(unit(V(-.46f,.71f,.52f)),r)));
                return chrome(n,v,.19f)*.83f+V(212,216,241)*glint;
            };
            auto pearl=[&](V off,V size){
                V center=pin+H.dir(off);
                d.orb(H.at(center),size,13,9,metal);
            };
            pearl({side*1.44f,.12f,0},{1.43f,1.36f,1.37f});
            pearl({side*1.22f,2.54f,-3.21f},{1.01f,1.03f,.94f});
            pearl({side*2.42f,4.56f,-4.73f},{.66f,.71f,.71f});
            float grav=s.close?1.041f-.045f*g((time-48.27f)/.92f):.827f;
            // Narrow latch through an independent sprung wire on either lobe.
            // The rolled rings pivot freely when she changes direction. When the
            // wire encounters the scarf of hair its rest angle changes as well.
            // First columns are seconds and the unstressed torsion of each
            // hook. The next two give the lateral loading of the clasps.
            static constexpr float seating[][5]={
                {36.51,72,74,-1,2},{37.1,71,76,3,1},{37.6,66,81,2,6},
                {38.6,72,65,6,0},{39.6,83,78,-1,1},{40.6,62,74,4,-1},
                {41.6,71,73,2,-3},{42.6,83,47,-5,2},{43.1,77,49,1,1},
                {44.6,68,51,3,2},{45.1,70,81,1,-4},{45.51,72,63,-2,-8.2},
                {46.1,65,77,-3,-6},{46.7,77,69,-6,-6},{47.6,66,76,2,3},
                {48.5,73,72,-3,-4},{49.3,82,86,-2,4},{50.1,78,53,2,8},
                {50.71,87,43,-5,11},{51.14,80,44,2,8},{51.41,81,45,2,5},
                {51.61,71,36,-4,-6},{51.77,62,41,3,-13},
                {51.93,68,43,-5,-11},{52.11,91,47,6,-4},
                {52.22,86,55,2,8},{52.37,76,51,-4,11},{52.58,89,52,-3,12},
                {52.83,69,61,6,6},{53.1,67,61,5,1},{54.6,67,76,-3,0},
                {55.1,74,53,1,-3},{56.1,73,58,-2,-8}};
            float slack=.93f*g((time-50.7f)/.88f);
            float tilt=0,plane=0,pitchAngle=0;
            float dy=0,dr=0,dp=0;
            const float dt=1/150.f;
            const float angular=9810.f/(1.53f*20.2f*grav);
            // Re-integrate a short damped history per exposure. No hidden
            // timeline state, so out-of-order renders have the same inertia.
            V older,previous;
            int channel=side<0?0:1;
            for(int j=-204;j<=0;j++){
                float t0=max(s.close?36.6f:0.f,time+j*dt);
                Performance h0(t0*30);
                V stem=earPoint(h0,side,V(72.92f,-54.46f,10.73f));
                stem+=V(4.8f*h0.weight,2.94f*h0.impact,1.14f*h0.fling);
                auto seat=track(t0,seating);
                float natural=s.close?seat[channel]:57+6*sinf(t0*4.7f+side);
                float crossLoad=s.close?seat[channel+2]:1.2f*sinf(t0*4.1f);
                if(j==-204){older=previous=stem;plane=natural;tilt=crossLoad;}
                V accel=(stem+older-2*previous)/(dt*dt);
                older=previous;previous=stem;
                float lateral=clamp(accel.x,-2210.f,2210.f)/9810.f;
                float forward=clamp(accel.z,-1830.f,1830.f)/9810.f;
                float gravity=1+clamp(accel.y,-2490.f,2490.f)/9810.f;
                float load=sin((crossLoad-tilt)*DEG)*gravity-lateral*.64f;
                float twist=520.f*(natural-plane)-28*dy+1.05f*side*h0.turnRate;
                dy+=dt*twist;plane+=dt*dy;
                dr+=dt*(angular*load/DEG-16.1f*dr);tilt+=dt*dr;
                dp+=dt*(angular*(forward*.58f-sinf(pitchAngle*DEG)*gravity)/DEG-12.1f*dp);
                pitchAngle+=dt*dp;
            }
            Mat hoop=roll(tilt)*yaw(side*plane)*pitch(pitchAngle);
            float R=20.2f*grav;
            d.line(pin+H.dir(V(.41f*side,1.45f,-2)),pin+V(.17f,-1.21f,0),V(182,190,214),V(61,34,21),.68f,.86f);
            d.patch(count(46,96,163),count(9,20,29),[&](float u,float v){
                float a=TAU*u,b=TAU*v;
                float radius=R+(1.29f-.24f*cosf(a))*cosf(b);
                return pin+hoop(sinf(a)*radius,cosf(a)*radius-R,sinf(b)*(1.26f-.49f*cosf(a)));
            },[&](V p,V n,float u,float v){
                V c=chrome(n,d.cam.view(p),.232f);
                float a=u*TAU;
                float strip=pow4(pos(sinf(a+.5f)))+.74f*pow8(pos(-sinf(a+.31f)));
                c+=V(168,183,192)*strip*.98f;
                float catchSky=g((a-4.73f)/.51f)+.61f*g((a-2.31f)/.29f);
                float coat=.78f+.22f*sinf(2.07f*a-.85f+.38f*time);
                c=c*(.45f+.54f*strip)*coat+V(173,195,232)*catchSky;
                c+=V(83,37,9)*g((a-2.98f)/.42f)*(.71f+.29f*n.z);
                c+=V(53,17,-5)*g((a-5.77f)/1.04f)*g((time-51.f)/.93f);
                c+=V(157,172,194)*(g((a-5.41f)/.29f)+g((a-.54f)/.25f));
                return c*(side<0?1-.75f*slack:1.f);
            },Gouraud{},true);
        }
    }
    // One section of skin from the mastoid attachments down to the
    // medial clavicles. Coordinates stay on the skin as the head turns.
    // The clavicular fossa, thyroid cartilage and the two heads of each
    // sternomastoid travel on the same surface as the jaw. The upper
    // vertebrae absorb most of the rotation. Skin lags on the return.
    V throat(float u,float v)const {
        static constexpr float bands[][4]={
            // distance below eyes, transverse radius, depth, anterior offset
            {35,49.7f,59.2f,-10.7f},{57,50.8f,60.1f,-7.4f},
            {75,48.1f,60.3f,-4.9f},{86,45.7f,58.79f,-4.77f},
            {97,43.68f,55.16f,-5.27f},{107,41.73f,51.63f,-7.03f},
            {123,40.08f,48.96f,-8.62f},{134,40.98f,49.23f,-7.51f},
            {144,43.15f,53.23f,-6.74f},{153,46.85f,59.76f,-5.76f},
            {164,55.56f,69.8f,-4.79f},{179,76.02f,80.94f,-6.1f},
            {194,112.2f,91.f,-7.71f},{218,152.74f,94.1f,-13.84f}};
        float depth=35.f+v*183.f;
        auto section=track(depth,bands);
        float a=(u-.5f)*TAU;
        float base=smooth(76,197,depth);
        float join=smooth(163,62,depth);
        float turn=s.headTurn-s.swivel;
        float rate=clamp(s.turnRate,-132.f,132.f);
        float motion=g((depth-130)/33.f);
        float twist=turn*(.59f*smooth(176,61,depth)+.38f*smooth(164,64,depth));
        twist-=.042f*rate*motion;
        float angle=a+twist*DEG;
        float forward=cosf(a),side=sinf(a);
        float visual=smooth(-.59f,.28f,forward);
        float bridge=smooth(72,102,depth)*smooth(185,142,depth);
        float front=smooth(.28f,.95f,forward);
        float yaw=sinf(DEG*turn);
        // At rest the paired clavicular heads are soft. A stretched
        // contralateral head stands out especially when she looks back.
        float contra=clamp01(-side*(yaw+rate*.0031f));
        float compressed=clamp01(side*yaw);
        float head=smooth(169,63,depth);
        float tension=.73f+1.36f*contra-.32f*compressed+.18f*abs(s.headLift)*.1f;
        float path=.256f+1.19f*head+.09f*side*yaw;
        float lower=smooth(100,159,depth);
        float main=g((abs(a)-path)*(5.23f-.73f*contra));
        float second=g((abs(a)-path-.256f*lower)*(6.65f-.62f*lower));
        float hollow=g((abs(a)-path+.239f)*5.17f);
        float residual=g((abs(a)-path-.371f)*7.26f);
        float scm=visual*tension*bridge*(3.01f*main+1.93f*lower*second-1.27f*hollow-.67f*residual);
        float swallow=.6f*sinf(3.44f*time)+3.97f*g((time-51.86f)/.4f);
        float throat=1.66f*g(a*4.17f)*g((depth-122.48f+swallow)/10.34f);
        throat+=1.39f*g(a*2.43f)*g((depth-112.f)/18.f);
        throat-=1.19f*g(a*3.71f)*g((depth-148.7f)/12.21f);
        throat-=2.43f*g(a*3.1f)*g((depth-161.67f)/6.86f);
        // Shallow compression lines draw obliquely across the thyroid.
        float lift=s.headLift*.117f;
        float folds=depth-124.1f+8.26f*side*side+4.71f*side*yaw+2.68f*forward*lift;
        float folds2=depth-137.7f+8.07f*side*side+4.16f*sinf(a*2.47f)+.89f*lift;
        float folds3=depth-148.9f+9.33f*side*side+5.11f*sinf(a*1.62f)+1.15f*lift;
        float tilt=sin(2.8f*a+.1f*lift);
        float ridges=.71f*g((folds+2.31f)*.39f)-.66f*g(folds*.86f)
                    +.64f*g((folds2+1.68f)*.58f)-.55f*g(folds2*.85f)
                    +.29f*g((folds3+1.79f)*.48f)-.33f*g(folds3*1.2f);
        ridges*=visual*(.36f+.30f*forward-.23f*s.head.z.y+.17f*tilt+.17f*compressed);
        float sternum=(3.41f+.46f*s.headLift*.24f)*g((depth-137.f)/32.76f);
        scm+=contra*sternum*g((abs(a)-path-.46f-.34f*lower)/.24f);
        scm-=contra*sternum*.63f*g((abs(a)-path-.63f-.39f*lower)/.19f);
        float shoulder=abs(side)*section[0];
        float clavicle=3.22f*g((depth-164.3f+.135f*shoulder+2.67f*side)/4.62f)*smooth(4,19,shoulder);
        float mastoid=4.32f*g((depth-66.f+.083f*side)/15.7f)*g((abs(a)-1.56f)/.39f);
        float delta=scm+throat+ridges+clavicle+mastoid;
        float compression=(.7f*compressed+.37f*contra)*motion;
        V axis=s.torso.dir(V(sinf(angle)*(section[0]+delta+compression),0,cosf(angle)*(section[1]+delta)));
        V center=s.torso(0,-depth,section[2]);
        // Keep the sternum seated while the upper spine leans and settles.
        center-=s.torso.o*(1-smooth(94,184,depth));
        float reach=H.z.x*(7.19f*g((depth-106)/46.4f)+1.37f*bridge);
        reach-=smooth(.08f,.61f,H.z.x)*4.78f*motion;
        reach+=smooth(-.52f,-.89f,H.z.x)*4.14f*motion;
        reach-=smooth(.04f,.62f,H.z.x)*5.76f*motion;
        reach+=.027f*rate*motion;
        center.x+=1.01f*(1-base)+reach;
        center.x+=.057f*s.headCant*join*depth*.13f;
        center+=H.z*(3.46f*g((depth-90.1f)/19.f));
        center+=H.z*(3.32f*g((depth-76.2f)/22.7f)*front);
        center.y+=s.headLift*join*forward*.22f;
        // The near clavicle drops while the jaw lifts. The tissue
        // drags across it and the anterior neck lengthens on the turn.
        float lead=g((time-52.21f)/.62f);
        center.x+=3.37f*lead*motion+1.77f*g((time-52.45f)/.37f)*smooth(80,127,depth);
        center.y-=lead*contra*bridge*2.65f;
        center.z+=lead*bridge*(1.87f-.81f*compressed);
        center.z+=.76f*(1-base)*sinf(time*3.42f);
        return center+axis;
    }
    void neck(){panels.prepare(*this);}

};
