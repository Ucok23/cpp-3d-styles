#pragma once
#include "street.hpp"

struct WetRoad {
    Film& f;Film& mirror;const District& l;const Performance& p;
    float t,S,lane,edge,vd,drift,shift,xStart,xFar,axis,dry,grass;
    float coverX,coverY,coverW,coverH;
    float curbY,curbX,curbFoot,curbBend,bronzeLine,lipHeight;
    bool close;
    explicit WetRoad(Film& f,Film& m,const District& l,const Performance& p):f(f),mirror(m),l(l),p(p),t(p.t),S(l.sky),close(l.close){
        static constexpr float wide[][8]={
        // t, line x at lower edge, near curb x, ramp x, apex x, pavement edge x, crosswalk y, end of brick
        {0,87,1003,832,465,811,333,392},
        {3,60,964,789,449,780,335,378},
        {6,22,938,712,469,715,348,364},
        {9,11,933,688,481,714,350,351},
        {12,-32,901,699,510,717,363,348},
        {15,-9,931,742,579,755,372,345},
        {17,6,942,735,610,747,380,340},
        {19,-7,898,694,575,696,383,335},
        {21,-23,814,594,488,596,385,327},
        {23,-41,789,492,378,503,391,324},
        {25,-33,827,392,313,402,399,321},
        {27,-19,859,325,293,340,404,320},
        {30,-3,958,273,278,287,408,315},
        {32,5,1014,229,267,234,422,313},
        {34,19,1094,205,277,211,428,313},
        {36.6f,48,1221,191,304,192,439,310}};
        // Pavement survey. The curb has two levels. A low bronze separator
        // curves into the gutter and a taller stone lip rises before the arcade.
        static const float levels[][7]={
          {0,348,824,1058,13,84,393},{3,337,739,951,21,2,378},{6,339,697,927,23,-17,370},
          {9,342,662,919,13,-7,357},{12,338,671,934,12,-23,354},{15,334,703,952,3,-32,353},
          {17,333,712,944,-4,-37,344},{19.2f,334,661,921,2,-41,346},
          {21,337,552,863,9,-29,354},{23,339,478,828,9,-31,363},
          {25,339,437,829,9,-16,357},{27,336,385,837,8,-19,362},
          {30,333,308,945,4,-14,371},{32,333,253,1041,11,7,381},
          {33,333,233,1122,9,21,383},{34.5f,332,219,1179,18,29,387},
          {36.6f,331,201,1221,17,49,389}};
        auto walk=track(t,levels);
        curbY=walk[0];curbX=walk[1];curbFoot=walk[2];curbBend=walk[3];bronzeLine=walk[4];lipHeight=walk[5];
        auto q=track(t,wide);
        lane=q[0];edge=q[1];vd=q[2];axis=q[3];xFar=q[4];grass=q[5];dry=q[6];
        xStart=l.corner-145*l.k;
        drift=.514f*t+.077f*sinf(t*.74f)+.095f*sinf(1.47f*t);
        shift=(l.corner-480)/116;
        // The lid gives a stable third registration point for the near road.
        // Its projected major/minor axes define both dolly and camera heading.
        static const float grate[][5]={
          {0,100,482,96,30},{.5f,124,469,89,26},{1.5f,151,445,80,24},
          {2.5f,195,427,70,21},{3.5f,259,413,62,18},{4.5f,306,403,58,15},
          {5.5f,344,393,53,14},{6.5f,364,390,46,12},{7.5f,381,385,42,12},
          {8.5f,395,378,40,10},{10,416,371,37,9},{12,429,363,33,8},
          {14,462,352,31,7},{16,478,347,29,7}};
        auto gr=track(t,grate);
        coverX=gr[0];coverY=gr[1];coverW=gr[2];coverH=gr[3];
        float into=smooth(9,15,t);
        float plane=1.11f/max(51.f,coverY-S);
        drift=mix(950.f*plane-4.92f,.546f*t+.11f*sinf(t*.6f),into);
        shift=mix((coverX-480)*plane+1.974f,(l.corner-480)/116,into);
        if(close){
            drift=.514f*t+.077f*sinf(t*.74f)+.095f*sinf(1.47f*t);

            xFar=l.other+15;
            axis=l.banner-19-112*g((t-37)/1.81f)-67*g((t-45.3f)/2.3f)+38*g((t-54.6f)/1.61f)+31*g((t-58.36f)/1.91f);
            static constexpr float corner[][3]={
                {43.6f,-45,144},{44.61f,-34,137},{45,-17,129},{45.6f,-14,136},
                {46.33f,-9,135},{47.91f,-6,126},{48.71f,-8,128},{49.9f,-34,135},
                {51.1f,-2,130},{51.9f,3,116},{52.53f,8,107},{53.47f,17,96},
                {54.32f,15,104},{54.95f,16,119},{55.6f,9,116},{56.9f,-11,109},{60,-41,93}};
            auto bend=track(t,corner);
            float entry=smooth(43.58f,44.95f,t);
            axis=mix(axis,l.banner+bend[0]-17+5*smooth(51.61f,52.63f,t),entry);
            lipHeight=mix(min(193.f,(l.crossline-S)*.436f),bend[1],entry);
            vd=xFar;
            lane=axis-192;edge=1266;dry=S+16;grass=S+98;
            shift=(l.banner-219)/140;
        }
    }
    inline V reflection(float x,float y,float nx,float ny,float rough)const{
        float s=mirror.s;
        float sx=(x+nx)*s,sy=(S*2-y+ny)*s;
        float h=s*(.43f+rough*12.3f);
        auto r=[&](float x,float y){return mirror.sample(x,y);};
        return r(sx,sy)*.36f+(r(sx-1.15f*s,sy-h)+r(sx+1.15f*s,sy+h))*.22f
            +(r(sx,sy-h*2.1f)+r(sx,sy+h*2.1f))*.1f;
    }
    void render(){
        float minY=S+3;
        int first=max(0,int(minY*f.s));
        float broad=smooth(0,17,t),late=smooth(17,32,t);
        float yaw=mix(480.f,240+(l.lane-217)*.58f,smooth(9,15,t));
        float darkLimit=l.corner+144*l.k;
        float bronze=smooth(29,1,t);
        Arcade shop(l);
        // Façade geometry determines the location of shadows, seams and the
        // run-off at the junction of pavement and pillar.
        struct Footing{float top,z,shade,recess;};
        vector<Footing> foundation(f.w);
        int j=0;
        for(int i=0;i<f.w;i++){
            float x=(i+.5f)/f.s;
            while(j<12&&shop.at(j+1)<x)j++;
            float dx=x-shop.at(j),span=shop.width(j);
            float foot=shop.floor(x);
            foundation[i]={foot,shop.z(x),smooth(-5,4,dx)*smooth(span+7,span-2,dx),
                x>=shop.at(0)?1-smooth(span+2,span-1,dx):0};
        }
        float clean=smooth(18,32,t);
        float walk=smooth(31,0,t);
        float curbStart=smooth(12,27,t);
        for(int row=first;row<f.h;row++){
            float y=(row+.5f)/f.s;
            float ratio=(y-S)/1.11f;
            float dist=950.f/ratio;
            float vz=dist-drift;
            float depth=1000.f/950*ratio;
            float point=(y-S)/(540.f-S);
            float rise=clamp01((y-S-41)/(540.f-S-41));
            float beta=clamp01((y-S-39)/(540.f-S-39));
            float s0=(y-curbY)/(540-curbY);
            float route=mix(curbX,curbFoot,s0)+curbBend*sinf(PI*s0);
            float gradient=(curbFoot-curbX+PI*curbBend*cosf(PI*s0))/(540-curbY);
            float wallWidth=max(1.f,gradient*ratio*.131f);
            float promenade=smooth(curbY-21,curbY+9,y);
            float dryCross=smooth(30,23,t);
            float apexY=lipHeight;
            float arcStart=mix(xStart,max(162.f,l.other-74),late);
            float arcRise=clamp01((y-S-36)/max(1.f,apexY-S-36));
            float arcFall=clamp01((y-apexY)/(540-apexY));
            float curve=arcRise*(2-arcRise);
            float mark=y<apexY?mix(arcStart,axis,curve):mix(axis,bronzeLine,mix(arcFall,arcFall*arcFall,late*.71f));
            mark-=smooth(27,33,t)*19;
            if(y>apexY)mark+=g((t-10)/2.3f)*48*sinf(PI*arcFall);
            mark+=24*g((t-24)/3.1f)*smooth(1,.71f,arcFall);
            if(close){
                float height=lipHeight;
                float q=(y-S-height)/max(1.f,height);
                mark=axis-(axis+52)*sq(q*(q<0?1.57f:1.19f));
                if(y>S+height*1.84f)mark=-396;
                route=widthExit(y);
            }
            float laneWidth=ratio*mix(.246f,.196f,late);
            float footprint=max(1.f/ratio,dist/(y-S))/f.s;
            float fine=1.f/sqrtf(1.f+sq(footprint*64.f));
            float mediumGate=1.f/sqrtf(1.f+sq(footprint*14.f));
            float power=clamp01((y-S-41)/192);
            float wetFocus=clamp01((135.f-dist)*.016f);
            for(int i=0;i<f.w;i++){
                int k=row*f.w+i;
                if(f.z[k]>=depth-.25f)continue;
                float x=(i+.5f)/f.s;
                float xx=(x-yaw)/ratio-shift;
                float grain=rnd(unsigned(k)*271u+1121)*2-1;
                float xStreet=x-1.23f*(y-S);
                float ry=(x-mark)/max(ratio,.01f);
                float gritLight=smooth(S+14,S+158,y);
                float broadDamp=smooth(S+19,S+122,y);
                // The water sheet and exposed aggregate occupy the same ground
                // coordinates. Capillary waves deform the reflected camera rays.
                float large=sn(xx*1.43f+vz*.12f,vz*1.71f);
                float field=sn(xx*3.9f,vz*4.1f);
                float medium=sn(xx*10.8f,vz*9.7f)*(.23f+.77f*mediumGate);
                float small=sn(xx*36.6f,vz*24.9f)*(.32f+.68f*mediumGate);
                float crack=sn(xx*85,vz*73)*(.26f+.74f*fine);
                float grit=sn(xx*162,vz*142)*(.29f+.71f*fine);
                float irregular=sn(xx*6.31f+medium*.4f,vz*8.61f+small*.2f,483);
                float flow=sn(xx*2.9f+.13f*vz,vz*1.1f,91);
                float lens=sn(xx*7.13f,vz*3.2f,781);
                float rind=sn(xx*.63f+.14f*vz,vz*.48f,32);
                float m=.42f*large+.21f*field+.17f*medium+.089f*small+.059f*grit+.46f*rind+.21f*flow;
                float spill=.44f*flow+.23f*lens+.31f*rind+.29f*irregular+.21f*crack;
                float stagger=smooth(mark-1.6f,mark+1.7f,x);
                float dryEdge=lipHeight-15*smooth(16,3,t)+((x-axis)*.164f)*smooth(23,9,t)+medium*.71f;
                float brick=smooth(dryEdge+1.3f,dryEdge-.3f,y)*stagger*smooth(18,5,t);
                float left=smooth(mark+51,mark-74,x);
                float sidewalk=smooth(3,49,x-mark);
                float pool=smooth(-.14f,.19f,m+.21f*stagger+.04f*late-.12f*left);
                float wet=smooth(-.45f,.04f,m+.27f*stagger+.12f*late);
                float rough=.058f+.77f*sq(1-pool)+.24f*abs(field)+.17f*abs(spill);
                float n=.27f*large+.24f*small+.37f*grain+.33f*crack+.36f*grit;
                float nx=3.1f*field+1.7f*medium+2.6f*small+crack+2.6f*large+grain*.87f;
                float ny=13*medium+9*field+15*crack+19*small+grain*7.3f;
                float wave=1.19f-.27f*stagger;
                nx*=wave*(1-.74f*pool);ny*=wave*(1-.68f*pool);
                nx+=1.87f*irregular;
                ny+=7.14f*irregular+(.33f+.81f*stagger)*(10*flow+7*grain+15*spill);
                nx+=.81f*flow+2.14f*spill;
                V r=reflection(x,y,nx,ny,rough);
                float a=sn(xx*1.85f,vz*2.16f,612);
                float vlight=smooth(.14f,.62f,point);
                V base=V(6,10,17)+V(14,20,25)*(a*.46f+.56f);
                V aggregate=base*(.61f+.46f*n+.39f*small)+V(6,9,15)*pow4(pos(grit));
                float cool=g((x-l.corner+62)/(57+power*77));
                float stripe=g((x-(l.lane-93))/(131+power*58));
                float warm=g((x-darkLimit)/(58+power*37));
                float volume=.64f-.23f*power+.19f*n;
                float alley=clamp01(.66f*stripe+cool);
                V bounce=V(113,163,192)*(alley*volume)+V(194,74,18)*(volume*warm);
                bounce+=V(219,178,162)*g((x-l.lantern+59)/78)*(.105f+.41f*late);
                float hot=smooth(.035f,.27f,point);
                float paint=0;
                if(!close){
                    // The near crossing rotates in perspective as the camera rounds
                    // the corner. Broad paint is pitted, fractured and partly flooded.
                    float opening=smooth(0,13,t);
                    float stage=smooth(.6f,10.7f,t);
                    float turn=smooth(19,27,t);
                    float post=.074f+.091f*stage+.136f*turn;
                    float along=y-S+(x-319)*post;
                    float laneStart=12+3*stage-6*turn;
                    float extent=37+19*stage+26*turn;
                    float row=along-laneStart;
                    float depth=max(0.f,row/extent);
                    float period=1.07f+.31f*stage;
                    float lineZ=row/(7.9f+3.73f*stage+4.13f*depth)*period;
                    float stripes=fract(lineZ);
                    float stamp=smooth(.017f,.083f,stripes)*smooth(.59f,.51f,stripes);
                    float support=smooth(-1,2,row)*smooth(extent+5,extent-3,row);
                    float lane=smooth(mark-47,mark-92,x)*smooth(l.lane+91,l.lane+29,x);
                    float dash=fract((x-.51f*along)/max(19.f,ratio*.83f));
                    float eras=smooth(.25f,.31f,dash)*smooth(.87f,.79f,dash);
                    float eroded=smooth(-.44f,-.016f,spill+.67f*field+.21f*medium);
                    float lanes=mix((.31f+.69f*eras)*eroded,.91f+.073f*eroded,stage);
                    paint=stamp*support*lane*lanes;
                    float x1=(x-l.other)/max(6.61f,ratio*.81f);
                    float opposite=smooth(l.other-157*l.k,l.other-137*l.k,x)*smooth(l.other+56*l.k,l.other+43*l.k,x);
                    opposite*=smooth(S+26*l.k,S+35*l.k,y)*smooth(S+57*l.k,S+49*l.k,y);
                    paint=max(paint,opposite*smooth(.047f,.12f,fract(x1))*smooth(.55f,.49f,fract(x1)));
                    float crossingFront=smooth(128,211,x)*smooth(363,295,x)*smooth(7,0,t);
                    float angleY=y-S-39+.119f*(x-230);
                    float offset=fract((x+.68f*y)/34.f);
                    float chevron=smooth(.07f,.13f,offset)*smooth(.78f,.59f,offset);
                    paint=max(paint,crossingFront*chevron*smooth(-8,3,angleY)*smooth(37,26,angleY));
                    float line=abs(y-S-69+x*.091f);
                    paint=max(paint,.91f*smooth(1.67f,.46f,line)*smooth(257,169,x)*smooth(6.f,.17f,t));
                    float fleck=smooth(-.29f,.33f,large+.27f*small+.13f*grain);
                    paint*=.87f+.11f*fleck;
                }
                float rim=smooth(-.27f,.19f,m+.12f);
                // The rough centre scatters the white box sign, whereas the deeper
                // puddles retain black gaps between the orange and cyan reflections.
                float beam=smooth(-.38f,.19f,field+.26f*medium+.29f*large);
                float swale=smooth(-.077f,.16f,m+.11f*irregular);
                float intensity=(.104f+.19f*wet+.59f*pool)*(1-.27f*left);
                V reflected=r*intensity;
                reflected+=bounce*(.14f+.37f*wet+.42f*swale);
                float sheen=(.36f+.84f*pow4(pos(.65f*crack+.28f*small+.39f*grit))+.17f*grain);
                reflected+=V(123,182,226)*sheen*(.57f+swale)*cool*(1-pool);
                reflected+=V(77,106,139)*swale*left*(.42f+.53f*beam);
                float streetWhite=g((x-l.corner+89)/(139+41*power));
                reflected+=V(71,99,131)*streetWhite*(.48f+.43f*beam)*smooth(2,18,t);
                float curbGlaze=.28f+.52f*beam+.41f*wet;
                reflected+=V(154,43,7)*warm*curbGlaze*(.37f+.24f*power);
                float glaze=smooth(-.13f,.22f,irregular*.54f+field*.63f+.35f*m);
                reflected*=1-.44f*left*(1-glaze)*smooth(219,141,ratio);
                float pearl=smooth(.19f,.55f,pool)*g((x-l.corner+52)/101.f)*smooth(6,19,t);
                reflected+=V(27,34,39)*pearl;
                float peak=max(reflected.x,max(reflected.y,reflected.z));
                if(peak>104.f)reflected*=((104.f+119.f*(1-expf(-(peak-104.f)/114.f)))/peak);
                float centralDark=g((x-l.other+22)/(61+power*44))*smooth(18,0,t);
                reflected*=1-.73f*centralDark;
                // Polished pools retain chromatic silhouettes; random facets in
                // the exposed asphalt return a much wider lobe of the same signs.
                float localDrop=smooth(.31f,-.16f,spill);
                float black=smooth(.18f,-.24f,m-.18f*lens+.13f*irregular);
                float glance=g((spill+.063f)*10.f);
                float dark=black*localDrop;
                float glitter=pow4(pos(.63f*grain+.24f*medium+.51f*grit));
                float skyPlate=g((x-l.corner+52)/(98+17*power));
                float sheen2=smooth(.47f,-.24f,m+.37f*spill);
                reflected+=V(112,159,197)*skyPlate*glitter;
                reflected+=V(74,92,128)*glance*skyPlate*(.27f+.51f*localDrop);
                reflected*=1-.57f*dark;
                float web=g(m*14.7f)*g((field-.3f)*1.1f);
                V lit=aggregate*(.8f-.44f*wet)+reflected*(.61f+.39f*hot);
                lit+=V(17,20,25)*web+V(16,19,24)*n*(.46f+.5f*rough);
                lit*=.83f+.13f*wet+.23f*n*(1-.63f*pool);
                if(!close){
                    // Asphalt and paving share a tilted film of standing water.
                    // Smooth pools return the sharp mirror camera. Coarse aggregate
                    // breaks its highlights into a wider back-scattering lobe.
                    float scratches=.53f*small+.36f*crack+.24f*grit;
                    float height=.61f*m+.36f*irregular+.14f*field+.11f*scratches;
                    float chill=smooth(49,133,y-S);
                    float striations=sn(xx*3.11f+vz*.71f,vz*1.32f,87);
                    float flooded=smooth(-.16f,.16f,height+.06f*flow+.077f*striations);
                    float capillary=1-flooded;
                    float bend=.47f+.69f*capillary;
                    float sx=(x+bend*(1.1f*medium+1.24f*small+.74f*flow+1.61f*field));
                    float sy=2*S-y+bend*(4.71f*small+3.66f*medium+1.6f*grain+5.6f*field);
                    V mirrorSharp=mirror.sample(sx*mirror.s,sy*mirror.s);
                    float clamped=clamp01(flooded+.16f*stagger);
                    V direct=mix(r,mirrorSharp,.39f+.55f*clamped);
                    float cold=sn(xx*.83f+vz*.31f,vz*.74f,73);
                    float distortion=medium*1.7f+small*1.5f+crack*.83f+.73f*grain;
                    float spec=g((x-l.corner+33)/(87+21*power));
                    float mass=.54f*grain+.29f*small+.19f*medium+.43f*grit;
                    float scale=.69f+.41f*small+.38f*grit+.43f*grain;
                    float gloss=clamp01(.57f+.31f*crack+.37f*grain+.12f*irregular);
                    float pit=smooth(-.436f,-.039f,height+.084f*small-.061f*grain);
                    float facets=pow4(pos(.78f*crack+.56f*grain+.37f*small));
                    float stream=g((height+.13f)*9.6f);
                    V stone=V(8,13,21)+V(17,21,29)*(.54f+.39f*irregular+.14f*mass);
                    V glint=V(173,225,261)*facets;
                    V coldLight(189,239,275);
                    if(x<mark+7){
                        // Wheel tracks break the shallow pools on the left carriageway.
                        float surface=height-.19f*lens+.33f*large+.11f*scratches;
                        float spray=smooth(-.15f,.097f,surface);
                        float ramp=grass+42-.137f*x+7*field-7*rind;
                        float run=smooth(ramp-14,ramp+19,y);
                        float crossing=smooth(S+33,S+124,y);
                        float puddle=clamp01(.92f*run+.36f*crossing+.35f*clean);
                        float tracks=smooth(-.41f,.13f,large-.41f*flow+.16f*grain+scratches*.23f);
                        float grey=smooth(5,12,t);
                        V coldAsphalt=V(17,28,42)+stone*.71f+V(26,33,31)*(.49f*spray+.31f*tracks);
                        coldAsphalt+=V(24,35,47)*g((x-l.lane+111)/64);
                        // Standing water is nearly horizontal. A few milliradians
                        // of wave slope displace long vertical neon penumbras.
                        float slip=sn(xx*1.72f+vz*.36f,vz*3.67f,91);
                        float slosh=sn(xx*3.16f+vz*.41f,vz*8.97f,694);
                        float dx=sn(xx*2.4f+vz*.92f,vz*15.12f+xx*1.56f,313);
                        float ripple=4.31f*dx+6.3f*slip+2.45f*slosh+.84f*small;
                        float crest=sn(xx*1.28f,vz*1.58f-.44f*xx,27);
                        float clear=smooth(-.28f,.11f,surface+.11f*slip+.04f*medium+.09f*slosh);
                        float silk=.19f+.71f*clear+.17f*tracks;
                        float wobble=(20.41f*crest+ripple*1.19f+.41f*grain)*(1.01f-.76f*clear);
                        float rowY=2*S-y+(4.2f*field+29*dx+19*slip+3.89f*medium)*(.76f-.31f*clear);
                        V lamp=mirror.sample((x+wobble)*mirror.s,rowY*mirror.s);
                        float vane=x-l.lane+wobble*1.09f;
                        float slot=.44f+smooth(185,231,ratio)*.71f;
                        float slat=g((vane+124)/27.f);
                        float edge=g((vane+189)/6.41f)+g((vane+153)/8.37f);
                        float rose=g((vane+103)/4.21f)+g((vane+51)/13);
                        float broad=g((vane-68)/31.f);
                        float cut=g((vane+8)/(41+29*grey));
                        float veil=clamp01(.69f*smooth(.14f,-.27f,flow-.19f*irregular)+.28f*spill);
                        float ink=g((vane-88)/71);
                        float part=smooth(.15f,.46f,crest-.43f*slosh+.41f*large-.061f*grain);
                        V core=V(11,18,31)*(.72f+.31f*large);
                        V sheen=lamp*(.093f+.41f*clear+.19f*slosh);
                        sheen+=V(181,180,192)*slat+V(212,235,244)*edge;
                        sheen+=V(158,59,69)*rose+V(143,164,171)*broad;
                        sheen*=.43f+.51f*silk;
                        sheen*=1-.71f*cut;
                        sheen+=V(51,67,83)*(1-silk)*(.63f+.51f*spill);
                        sheen+=V(31,46,64)*part+V(39,57,73)*stream;
                        sheen+=V(121,156,191)*gloss*ink*grey*.44f;
                        sheen*=1-.43f*veil;
                        float angle=.93f+.34f*clear-.22f*power;
                        float poster=g((vane+109)/(46+17*power));
                        float flare=g((vane+149)/(7+6*power));
                        float blade=g((vane-92)/(11+23*power));
                        V panel=V(153,146,169)*poster+V(162,207,233)*flare+V(107,149,176)*blade;
                        sheen+=panel*smooth(-.31f,.23f,surface+.26f*slip+.13f*field);
                        sheen+=V(57,71,88)*tracks*part;
                        sheen*=1-.53f*part*g((vane-27)/63);
                        float rippleW=sn(xx*1.17f+vz*.12f,vz*.71f,142);
                        sheen*=.93f+.33f*rippleW+.13f*dx;
                        sheen+=V(76,81,92)*pow4(pos(.3f*grain+crack+.2f*dx));
                        V sheet=core+sheen*angle;
                        lit=mix(coldAsphalt,sheet,puddle);
                        if(clean>.001f){
                            float turn=axis-x;
                            float intensity=smooth(91,232,x);
                            float wash=g((x-mark+63)/(107+72*intensity));
                            float slot=g((x-l.lantern+3)/54);
                            float border=sn(xx*1.8f+vz*.81f,vz*3.31f+.31f*xx,78);
                            float runoff=smooth(-.21f,.11f,.64f*surface+.31f*border-.41f*crest+.17f*dx);
                            float signOffset=x-l.lantern+7*wobble;
                            float red=g((signOffset+139)/38);
                            float cyan=g((signOffset+184)/16);
                            float amber=g((signOffset+119)/12);
                            V sky=V(176,221,251)*(.55f+.49f*clear);
                            sky+=V(62,79,93)*(.54f+.37f*field)+lamp*.38f;
                            sky+=V(219,85,14)*red+V(171,88,3)*amber+V(21,129,151)*cyan;
                            V base=V(7,17,31)+lamp*(.11f+.21f*part);
                            float pale=clamp01(1.21f*runoff+.17f*tracks-.091f);
                            float rim=smooth(19,79,mark-x);
                            float canal=smooth(.13f,.39f,abs(border+.14f*crest));
                            pale*=1-.81f*(1-rim)*canal;
                            V film=mix(base,sky,pale);
                            film+=V(53,67,78)*stream;
                            lit=mix(lit,film,clean*(.55f+.43f*wash));
                        }
                    }else{
                        // The white cinema screen, sodium canopy and fluorescent
                        // shopfront light different stretches of wet aggregate.
                        float reveal=smooth(72,176,y-S);
                        float traction=sn(xx*1.41f,vz*.87f,163);
                        float edgeGlint=smooth(mark-8,mark+92,x);
                        float ice=smooth(-.49f,-.03f,.74f*height+.17f*mass+.13f*field);
                        float plaque=smooth(-.491f,-.176f,.49f*height+.391f*wet+
                            .309f*irregular+.188f*flow+.26f*grain-.26f);
                        float darkSeam=smooth(.13f,-.28f,spill+.31f*field+.17f*small);
                        float skyDisk=g((x-l.corner+69)/(83+51*power));
                        float glare=.24f+.62f*gloss+.14f*irregular+.11f*flow;
                        float returnSky=glare*(.19f+.91f*ice)*(.29f+.74f*plaque)*(1-.61f*darkSeam);
                        float leftBlack=smooth(mark-9,mark+69,x);
                        float moment=1.06f+.14f*smooth(3,17,t);
                        V road=V(4,9,19)+V(9,14,19)*mass;
                        road+=coldLight*(returnSky*moment*skyDisk*(.53f+.51f*leftBlack));
                        road+=glint*(.43f+.67f*skyDisk)*pit;
                        road+=V(61,84,106)*stream*spec*gloss;
                        road+=V(123,156,177)*spec*pow4(pos(.51f*grain+.67f*crack+.38f*grit));
                        float silver=1-.63f*spec-.21f*darkSeam;
                        float reflected=.29f+.61f*flooded;
                        float theatre=smooth(111,245,y-S)*smooth(11,0,t);
                        float coolLeft=g((x-l.corner+117)/98);
                        float reflectionRow=2*S-y+1.6f*medium+3.41f*field+7.1f*flow+2.7f*small;
                        float scud=sn(xx*2.1f+.53f*vz,vz*.74f,731);
                        float fall=sn(xx*.43f,vz*.51f,383);
                        float high=smooth(-.49f,.29f,scud+.71f*height-.21f*field+.21f*small);
                        float wander=(3.31f*scud+1.71f*small+1.34f*medium+2.41f*field)*(.71f+.91f*(1-clamped));
                        V lamp=mirror.sample(mirror.s*(x+wander),mirror.s*reflectionRow);
                        float sill=smooth(34,-87,x-l.other);
                        float source=smooth(-23,67,x-l.corner);
                        float shade=smooth(.39f,-.11f,scud-.17f*field-.41f*large+.23f*small);
                        float floor=.29f+.37f*high+.41f*shade;
                        V litSources=mix(direct,lamp,.36f+.57f*flooded)*
                            (reflected*silver*(1-.51f*sill*source)*floor);
                        litSources+=V(36,61,72)*coolLeft*ice;
                        float x0=x-l.corner+distortion*2.1f+8*irregular;
                        float x1=x-l.other+distortion+3.6f*flow;
                        float amber=g((x0-86)/(21.7f+31*power));
                        float peach=g((x0-142)/23)+.46f*g((x0-94)/11);
                        float shaft=g((x0-184)/7.f);
                        float dark=g((x1+13)/45.f);
                        float cyan=g((x1-37)/7.14f);
                        float flash=g((x1-58)/9.62f);
                        float vermilion=g((x1-46)/4.7f);
                        float hot=smooth(25,7,t);
                        float winter=.41f+.57f*flooded+.34f*mass;
                        V sodium=V(287,143,19)*amber+V(222,79,32)*peach+V(218,73,17)*shaft;
                        sodium+=V(151,73,26)*g((x0-124)/(109+21*power))*(.13f+.31f*high+.17f*mass);
                        sodium*=1-.52f*darkSeam;
                        V boxes=V(76,211,254)*cyan+V(249,218,173)*flash+V(218,13,24)*vermilion;
                        litSources+=sodium*(hot*winter)+boxes*(hot*(.52f+.61f*flooded));
                        litSources*=1-.76f*dark*hot;
                        litSources*=1-.37f*smooth(.36f,-.29f,traction)*sq(hot);
                        float walk=smooth(4,15,t)*smooth(26.7f,21,t);
                        float sign=g((x-l.lantern+15)/164.f);
                        float streak=g((x-l.corner+67)/227.f);
                        V wall=V(51,74,99)*streak+V(121,67,47)*sign;
                        litSources+=wall*(walk*(.67f+.34f*flooded+.24f*gloss));
                        float trough=sn(xx*1.19f+.513f*vz,vz*.736f,938);
                        float broken=smooth(.077f,-.19f,.38f*height+.21f*spill+.27f*irregular+.12f*small-.03f*grain+.51f*trough);
                        float slate=g((x-l.corner+117)/211.f)*walk;
                        litSources+=V(89,112,142)*slate*(.73f+.32f*gloss);
                        litSources*=.89f+.27f*high+.17f*ice;
                        float channel=clamp01(.83f*spec+.51f*walk);
                        road*=.93f+.13f*channel;
                        float tramline=g((x-l.corner+229)/(77+91*power))*smooth(6,0,t);
                        lit=road+litSources*(1-.79f*tramline);
                        lit*=1-broken*(.67f+.16f*fall)*(.21f+.71f*walk+.31f*channel);
                        lit+=V(31,43,54)*spec*gloss*(1-broken);
                        if(clean>.001f){
                            float corridor=smooth(19,25,t);
                            float track=smooth(8,146,x-mark);
                            float tx=(x-l.lane*.21f)/ratio-.21f*vz;
                            float tz=vz+.071f*xx;
                            float ta=fract(tx*2.39f+.53f*floorf(tz*1.92f));
                            float tb=fract(tz*1.92f);
                            float joint=smooth(.029f,.004f,min(ta,tb));
                            float patch=sn(floorf(tx*2.39f),floorf(tz*1.92f),84);
                            float moist=smooth(-.47f,.46f,rind+.58f*m+.29f*small);
                            float a=.87f+.14f*patch+.17f*large+.11f*irregular+.17f*n;
                            V c=V(31,46,61)*(a-.084f);
                            c+=V(39,48,65)*g((x-l.lantern-217)/211.f)*(.37f+.21f*gloss);
                            c+=direct*(.031f+.11f*moist*moist);
                            c*=1-.41f*joint;
                            c+=V(117,126,149)*(facets*.37f+stream*.053f);
                            float bronze=g((x-l.lantern+38)/(113+83*power));
                            float corridorLight=g((x-l.lantern+2)/161);
                            c+=V(218,94,37)*(bronze*(.83f+.24f*moist)*smooth(36,27,t));
                            c+=V(136,106,102)*(corridorLight*(.59f+.27f*ice));
                            c*=.9f+.11f*grit;
                            float belt=smooth(mark+131,mark,x);
                            V arc=V(166,196,213)*(.61f+.39f*gloss)*(.61f+.39f*ice)+direct*.27f;
                            arc+=V(163,81,49)*bronze*(.37f+.48f*ice);
                            c=mix(c,arc,belt*(.47f+.36f*flooded));
                            lit=mix(lit,c,corridor);
                        }
                    }
                    lit=V(3,5,9)+V(pos(lit.x-12),pos(lit.y-14),pos(lit.z-17))*1.18f;
                    float peak=max(lit.x,max(lit.y,lit.z));
                    if(peak>143)lit*=((143.f+98.f*(1-expf(-(peak-143)/98.f)))/peak);
                }else{
                    // In the reverse track the asphalt is overtaken by wet slate.
                    // Its reflection is broad except along the flooded lane to the left.
                    float slope=(x-mark)/ratio;
                    float run=smooth(-.89f,.16f,m+.27f*flow+.39f*irregular+.09f*crack);
                    float rimLight=g((x-mark-41)/(102+31*power));
                    float shop=g((x-l.banner+2)/(113+14*power));
                    float skyLight=g((x-l.banner-126)/(193+41*power));
                    float frost=g((x-l.banner+91)/(41+19*power));
                    float store=g((x-l.banner-19)/37);
                    float pearl=smooth(.26f,.61f,rim)*(.81f+.13f*large+.12f*small);
                    float film=smooth(.11f,.62f,flow+.31f*large+.19f*medium);
                    float scuff=.27f*field+.29f*crack+.21f*medium+.11f*grain+.14f*small;
                    float broad=g((x-l.banner-62+3*large+1.61f*medium)/(87+31*power));
                    float front=g((x-l.banner+23+7*flow)/58);
                    float rail=g((x-l.banner-118-2.61f*irregular)/(21.1f+29*power));
                    float rip=sn(.91f*xx-.04f*vz,7.9f*vz,711);
                    float grip=.85f+.11f*field+.12f*medium+.092f*crack;
                    V stone=V(18,35,57)+V(20,32,44)*run+V(13,21,27)*m;
                    stone+=V(31,44,53)*scuff+V(11,17,22)*pearl;
                    stone+=r*(.026f+.071f*film+.065f*pow4(pos(field)));
                    stone+=V(36,39,54)*rimLight*(.64f+.43f*run);
                    stone+=V(23,39,49)*skyLight*(.48f+.22f*run);
                    stone+=V(43,19,18)*store*(.41f+.35f*run);
                    stone+=V(69,77,81)*frost*pearl;
                    stone+=V(24,35,41)*glitter;
                    stone+=V(92,91,89)*broad*grip*(.71f+.21f*rip);
                    stone+=V(71,41,34)*rail*grip*(.61f+.36f*field);
                    stone+=V(69,67,63)*front*(.71f+.28f*run);
                    // Rain pools at the stone edge run along the shop fronts.
                    // A thin film stretches the reflected pendant lamps in the
                    // eye direction, with a rougher reflection between pools.
                    float shine=smooth(2,33,y-foundation[i].top);
                    float streak=6.31f+21*rough+9.1f*power;
                    float sx=(x+3.7f*nx+2.71f*medium-.053f*(y-S))*mirror.s;
                    float sy=(2*S-y+ny*.74f+19*flow)*mirror.s;
                    V low=mirror.sample(sx+3.63f*mirror.s,sy-streak*mirror.s);
                    V high=mirror.sample(sx-3.63f*mirror.s,sy+streak*mirror.s);
                    V fieldLight=low*.36f+high*.37f+r*.27f;
                    float ink=smooth(.09f,.74f,field-.31f*crack+.39f*m);
                    float wetness=clamp01(.41f*film+.39f*run+.31f*ink);
                    float gloss=shine*(.11f+.22f*wetness+.21f*pow4(pos(rip)));
                    stone+=fieldLight*V(.97f,.83f,.71f)*gloss;
                    float rib=g((x-l.banner-77+4.1f*nx+.07f*(y-S))/26.f);
                    float paleBlue=g((x-l.banner+9+1.14f*nx)/22.f);
                    stone+=V(31,13,12)*(rib*shine*(.57f+.43f*run));
                    stone+=V(11,29,42)*(paleBlue*shine*(.81f+.21f*run));
                    stone*=1-.14f*shine*pow4(pos(irregular));
                    float pale=smooth(17,96,y-S)*smooth(l.crossline+1,l.crossline-47,y);
                    stone*=.79f+.16f*pale;
                    // A shallow, broken grounding reflection at the kerb.
                    float step=smooth(.12f,.94f,slope);
                    float sink=smooth(.39f,1.f,flow+.27f*medium+.36f*field);
                    float beam=g((x-l.banner-124+2.81f*nx+.13f*(y-S))/21.7f);
                    stone+=V(43,21,14)*beam*step*(.46f+.39f*grip);
                    stone*=1-.27f*sink;
                    stone=stone*V(1.03f,.97f,.93f);
                    V lane=V(144,167,196)+V(39,46,56)*run+V(49,36,29)*frost;
                    V pool=V(21,27,49)+V(62,69,81)*max(0.f,large+.35f*crack);
                    float paint=smooth(-.41f,-.68f,m+.41f*flow+.18f*small);
                    lane=mix(lane,pool,paint);
                    lane+=r*(.061f+.29f*run);
                    float patch=smooth(27,-13,x-mark);
                    lit=mix(stone,lane,patch);
                    float curbShadow=smooth(.013f,.61f,slope);
                    float channel=1-.41f*(1-curbShadow)*smooth(-.1f,.03f,slope);
                    lit*=channel;
                    float curb=smooth(.21f,.14f,slope)*smooth(-.397f,-.32f,slope);
                    float groove=slope+.019f*small+.018f*crack;
                    V band=V(14,22,39)+V(23,32,42)*(scuff+1.1f*rim);
                    band+=V(257,209,196)*g((groove-.065f)*17.61f)*grip;
                    band+=V(114,126,143)*g((slope+.308f)*39.f);
                    band+=V(76,98,127)*g((groove+.224f)*14.9f)*(.73f+.18f*field);
                    band+=V(107,71,68)*g((groove+.153f)*37.f)*grip;
                    band+=r*(.11f+.14f*ink);
                    band+=V(88,63,69)*g((slope+.022f)*24)*smooth(-.19f,.39f,field);
                    float depression=smooth(-.04f,-.091f,slope)*smooth(-.31f,-.21f,slope);
                    V glaze=V(29,42,56)+V(91,112,131)*pow4(pos(.44f+field+.31f*irregular));
                    glaze+=V(261,237,234)*g((slope+.141f+.014f*small)*27.f)*smooth(-.17f,.27f,spill);
                    glaze+=V(141,149,174)*g((slope+.199f+.011f*medium)*23.f);
                    glaze+=V(79,99,127)*smooth(.07f,.55f,m);
                    band=mix(band,glaze,depression);
                    lit=mix(lit,band,curb);
                    float tile0=fract(.87f*xx+.17f*vz),tile1=fract(vz*1.36f+.041f*xx);
                    float seam=smooth(.031f,.009f,min(tile0,tile1));
                    lit*=1-.36f*seam;
                    float hard=smooth(300,99,l.crossline-S);
                    float bank=smooth(-.56f,.04f,slope);
                    lit*=1-.26f*hard*smooth(l.crossline-41,l.crossline,y)*bank;
                    float peak=max(lit.x,max(lit.y,lit.z));
                    if(peak>143)lit*=((143.f+93.f*(1-expf(-(peak-143)/107.f)))/peak);
                }
                // Surface detail is carried through the occlusion of the signs by
                // the reflected boot and moving hem, including the broken edge.
                if(!close&&t<=25.5f){
                    int sx=clamp(int((x+nx)*mirror.s),0,mirror.w-1);
                    int sy=clamp(int((2*S-y+ny)*mirror.s),0,mirror.h-1);
                    if(mirror.z[sy*mirror.w+sx]>.001f){
                        V leg=mirror.at(sx,sy);
                        V under=V(2,4,7)+leg*.48f+aggregate*(.12f+.28f*rough);
                        lit=mix(lit,under,.81f+.16f*pool);
                    }
                }
                if(!close&&x>route){
                    float height=.131f;
                    float along=(x-route)/wallWidth;
                    float edge=clamp01(along);
                    float lift=1/(1.f-height/1.11f);
                    float zCorner=dist/mix(1.f,lift,edge)-drift;
                    float plane=(x-route-wallWidth)/ratio;
                    float course=zCorner+.053f*plane;
                    float id=floorf(course*2.09f);
                    float stone=fract(course*2.09f);
                    float joint=min(stone,1-stone);
                    float gap=smooth(.017f,.077f,joint);
                    float crest=1.31f*smooth(.068f,.017f,abs(stone-.071f))+.31f*g((stone-.91f)*17);
                    float patch=sn(id,1,317);
                    float grain0=n+.61f*sn(edge*7,course*29,92);
                    float wetStone=smooth(-.21f,.17f,m+.33f*irregular);
                    float glimmer=g((x-l.banner-318)/105);
                    float sideShade=.57f+.36f*edge+.23f*patch+.24f*grain0;
                    float topHue=.72f+.17f*medium+.33f*grain+.14f*grit;
                    V fascia=V(52,62,79)*sideShade;
                    fascia+=V(19,24,36)*(crest+.71f*wetStone)*edge;
                    fascia+=r*(.041f+.071f*wetStone);
                    fascia*=.31f+.69f*gap;
                    fascia*=smooth(.028f,.17f,along)*.66f+.33f;
                    fascia+=V(37,41,53)*g((along-.913f)*13)*(.74f+.43f*grain);
                    fascia+=V(27,36,42)*g((along-.992f)*59)*(.81f+.21f*n);
                    float tileX=fract((plane+.39f*floorf(course/.51f))*1.37f);
                    float tileZ=fract(course/.51f);
                    float chalk=smooth(.047f,.008f,min(tileX,tileZ));
                    V slab=(V(17,26,39)+V(11,19,28)*glimmer)*topHue;
                    slab+=V(12,19,27)*wetStone+r*(.067f+.189f*wetStone*wetStone);
                    slab+=V(66,84,97)*pow4(pos(grain0))*glimmer;
                    slab*=1-.36f*chalk;
                    float shelf=foundation[i].top;
                    float shadow=(.34f+.56f*foundation[i].shade)*g((y-shelf)/15.f);
                    slab*=1-.69f*shadow;
                    slab+=r*(.63f*foundation[i].recess*smooth(0,.37f,spill)*smooth(128,0,abs(y-shelf)));
                    float coping=smooth(.241f,.21f,plane);
                    V top=V(49,60,74)*(.66f+.16f*patch+.37f*grain0)*(.61f+.39f*gap)+r*.113f;
                    V curb=mix(fascia,mix(slab,top,coping),smooth(.94f,1.035f,along));
                    curb*=.61f+.36f*smooth(0,17,t);
                    lit=mix(lit,curb,promenade);
                }else if(x>route){
                    float a=fract(xx*1.73f),b=fract(vz*1.69f);
                    float seam=smooth(.027f,.069f,min(a,b));
                    float along=(x-route)/ratio;
                    float kerb=smooth(.48f,.421f,along);
                    float vertical=smooth(.333f,.298f,along);
                    V c=V(11,18,29)+base*.53f+V(11,16,21)*n+r*(.068f+.32f*pow4(pos(m)));
                    float shelf=foundation[i].top;
                    float shadow=(.34f+.56f*foundation[i].shade)*g((y-shelf)/14.f);
                    c*=1-.68f*shadow;
                    c+=V(53,68,83)*foundation[i].recess*glitter;
                    c+=r*(.67f*foundation[i].recess*smooth(.11f,.49f,spill)*smooth(128,0,abs(y-shelf)));
                    c+=V(14,27,39)*smooth(.51f,.91f,m);
                    c*=.72f+.28f*seam;
                    float joints=fract(vz*2.51f+along*.32f);
                    float segment=smooth(.004f,.072f,min(joints,1-joints));
                    float variation=sn(floorf(vz*2.51f),0,71);
                    V curb=(V(66,75,89)+V(29,34,47)*n)*(1-.39f*vertical)*(.37f+.63f*segment);
                    curb*=1+.21f*variation+.23f*crack+.11f*grit;
                    curb+=V(38,52,71)*g((along-.315f)*31)*(.81f+.23f*grit);
                    curb+=V(49,52,63)*g((along-.301f)*57)*(.61f+.36f*crack);
                    curb+=r*(.16f+.17f*wet)*(1-vertical);
                    curb*=.69f+.53f*pool;
                    lit=mix(c,curb,kerb);
                }else{
                    float shadow=smooth(79,1,route-x)*(.41f+.48f*power);
                    if(!close){
                        float along=(route-x)/ratio;
                        float strip=smooth(.551f,.493f,along)*smooth(24,15,t)*promenade;
                        float block=fract(vz*1.77f+.21f*along);
                        float joint=smooth(.031f,.069f,min(block,1-block));
                        V gutter=V(36,35,46)*(.71f+.41f*large+.23f*grain)*(.46f+.51f*joint);
                        gutter+=r*(.06f+.22f*wet*wet);
                        gutter+=V(61,32,17)*g((along-.491f)*37);
                        lit=mix(lit,gutter,strip);
                    }
                    lit*=1-.72f*shadow;
                    if(brick>.002f){
                        float A=fract(xx*4.2f+floorf(vz*6.3f)*.5f);
                        float B=fract(vz*6.3f);
                        float joint=smooth(.017f,.078f,min(A,B));
                        V terracotta=V(77,56,58)*(.65f+.31f*joint+.23f*medium)+r*(.066f+.184f*pow4(rim));
                        terracotta+=V(28,21,17)*warm;
                        float gutter=abs(y-S-79-(x-axis)*.069f+.39f*small);
                        float channel=smooth(4.23f,2.71f,gutter);
                        terracotta=mix(terracotta,V(18,14,15)+r*.79f,channel*wet);
                        lit=mix(lit,terracotta,brick);
                    }
                    if(!close&&x>axis&&t<16){
                        float turn=y-dryEdge;
                        if(abs(turn)<laneWidth*.31f){
                            float trim=turn/laneWidth;
                            V edging=V(71,39,22)+r*.77f+V(79,46,21)*g((trim+.17f)/.17f);
                            edging*=1-.64f*smooth(.04f,.12f,trim);
                            lit=mix(lit,edging,.89f*smooth(16,3,t));
                        }
                    }
                }
                if(close){
                    float border=413+.71f*(y-l.crossline)+.49f*(l.exit-796);
                    border+=108.f*smooth(48.31f,49.03f,t)*smooth(54.53f,54.08f,t);
                    float st=y-l.crossline+.012f*(x-border)+.66f*small;
                    float spread=max(1.f,l.crossline-S);
                    float cap=smooth(-14,0,st);
                    float tiles=smooth(-3,4,x-border);
                    // The field of raised tactile studs sits one course beside
                    // the stop bar. Use perspective-space paver coordinates.
                    float pace=(x-border)/ratio;
                    float tail=vz+.171f*pace;
                    float gx=pace+.31f*tail;
                    float ix=floorf(gx*3.1f),iy=floorf(tail*3.1f);
                    float tx=fract(gx*3.1f),ty=fract(tail*3.1f);
                    float grout=smooth(.071f,.014f,min(min(tx,ty),min(1-tx,1-ty)));
                    float ge=(tx*5.f+.5f),gv=(ty*5.f+.5f);
                    float dx=fract(ge)-.51f,dy=fract(gv)-.49f;
                    float rad=sqrtf(dx*dx+dy*dy);
                    float stud=smooth(.39f,.23f,rad);
                    float height=gauss((dx+.04f)*3.6f,(dy+.14f)*4.1f);
                    float shine=gauss((dx+.11f)*4.8f,(dy+.21f)*8.1f);
                    float worn=smooth(.26f,.02f,rad);
                    float pit=smooth(.21f,.58f,m+.41f*field+.19f*small+.09f*grain);
                    float lane=smooth(-.24f,.36f,rind+.57f*medium+.34f*field+.11f*grit);
                    float rough=.41f*small+.24f*medium+.17f*crack+.19f*grit+.37f*grain;
                    V pavement=V(17,32,56)+V(23,43,59)*lane+V(41,53,73)*rough;
                    pavement+=V(14,22,37)*rind+V(32,47,61)*pow4(pos(crack+.37f*grain));
                    pavement+=r*(.046f+.049f*lane);
                    V brickwork=V(31,49,68)+V(16,19,29)*sn(ix,iy,24)+V(26,38,46)*rough;
                    brickwork+=V(12,21,34)*stud+V(75,99,118)*height+V(80,94,102)*shine;
                    brickwork-=V(29,36,49)*gauss(dx*3.3f,(dy-.25f)*6.6f);
                    brickwork*=1-.46f*grout;
                    brickwork+=r*(.047f+.072f*stud);
                    float kerb=g((pace-.047f)*27);
                    brickwork*=1-.69f*kerb;
                    brickwork+=V(73,93,107)*g((pace-.071f)*63);
                    V crossing=mix(pavement,brickwork,tiles);
                    float final=smooth(53.58f,54.88f,t);
                    float raw=(1-spread/max(10.f,y-S+8+.013f*(x-border)+small*.65f+grit*.51f))*(4.89f+1.41f*final)-.000014f*x;
                    float density=fract(raw);
                    float stripe=smooth(.004f,.043f,density)*smooth(.55f,.47f,density)*smooth(4.77f,4.64f,raw);
                    float flake=sn(xx*34+medium,vz*47,743);
                    float chipped=smooth(.43f,.78f,.62f*grit+.27f*medium+.43f*crack+.29f*small+.24f*grain);
                    float crackle=g((.81f*field+.43f*medium+.12f*small+.11f*crack)*21.f);
                    float chip=smooth(-.13f,.67f,.51f*large+.44f*field+.37f*flake);
                    float wear=1-.42f*chipped-.27f*chip*crackle-.17f*g((density-.08f)*17)*chip;
                    V lime=V(199,218,241)*(.99f+.044f*medium+.038f*grain+.048f*small+.036f*grit);
                    crossing=mix(crossing,lime,stripe*(1-tiles)*clamp01(wear));
                    crossing*=1.f-.018f*smooth(.1f,.79f,power);
                    lit=mix(lit,crossing,cap);
                    lit+=V(8,19,32)*smooth(1,.33f,power)*(.67f+.25f*field);
                }
                if(paint>.001f)lit=mix(lit,V(188,209,228)*(.97f+.11f*n)+r*.083f,paint*.95f);
                float u=(x-mark)/(laneWidth+.01f);
                if(!close&&u>-.41f&&u<.62f&&y>S+35){
                    float cap=smooth(-.4f,-.32f,u)*smooth(.57f,.42f,u);
                    V c=mix(V(107,128,161),V(152,96,51),bronze)+r*.34f;
                    if(!close){
                        c+=V(33,22,17)*g((u+.03f)*5.71f);
                        float ridge=abs(fract((x+.31f*y)*.143f)-.5f);
                        float hatch=abs(fract((x-.29f*y)*.271f)-.5f);
                        c*=1-.25f*smooth(.1f,.021f,min(hatch,ridge))*smooth(0,.91f,power);
                    }
                    c*=.98f+.077f*grain+.27f*g((u+.26f)*47)+.093f*small;
                    c*=.69f+.31f*smooth(.002f,.05f,fract(xx*3.91f+vz*.67f));
                    c*=1-.79f*smooth(.11f,.16f,u);
                    lit=mix(lit,c,cap);
                }
                if(t<16&&x<mark-20){

                    float ax=(x-coverX)/coverW,ay=(y-coverY+.093f*(x-coverX))/coverH;
                    float r=ax*ax+ay*ay;
                    if(r<1.03f){
                        float phase=atan2f(ay,ax);
                        float radial=sqrtf(r);
                        float teeth=smooth(.12f,.47f,cosf(25*phase+radial*8));
                        float hatch=fract(ax*11.7f-ay*2.37f);
                        float lug=fract(ay*11.7f+ax*2.37f);
                        float brushed=smooth(.33f,.46f,abs(hatch-.41f))*.87f+smooth(.036f,.009f,abs(lug-.13f));
                        brushed*=1-.61f*smooth(.13f,.74f,ax);
                        brushed+=.62f*teeth*g((radial-.8f)*28);
                        V c=base*.48f+V(51,59,68)*(brushed*.89f+g((r-.86f)*56)+.71f*g((r-.94f)*71));
                        c+=V(38,35,31)*pow4(pos(sinf(31*ax+7*ay)))*smooth(.2f,.99f,radial);
                        lit=mix(lit,c,smooth(10,6.1f,t)*smooth(1.025f,.97f,r));
                    }
                }
                f.rgb[k]=lit; f.z[k]=depth; f.label[k]=Part::water;
            }
        }
    }
    float widthExit(float y)const{
        return (l.other+12)+(y-S-21.f)*4.8f;
    }
};
