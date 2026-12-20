#pragma once
#include "motion.h"
#include "dynamics.h"

using Waistband=array<V,16>;
static constexpr int shirtBands=23;
static void tailorShirt(Garment& cut,const Performance& p) {
    // Front, back and raglan caps are one surface, sewn around the shoulder
    // blades. Upper rings follow the clavicles, lower rings the pelvis.
    struct Band { float y,rx,rz; };
    static constexpr Band ribs[]={
        {78,19.9f,24.9f},{79,21.1f,26.6f},{81,23.2f,29.3f},{86,27.2f,40},
        {103,32,59},{123,42,69},{144,49,71},{163,53,68},
        {176,55,67},{190,55,64},{205,53,62},{219,52,61},
        {235,51,60},{248,51,59},{261,52,61},{277,54,62},
        {289,56,64},{300,59,68},{311,61,69},{321,63,71},
        {325,64,71},{328,64,72},{329,63,71}};
    constexpr int sectors=16, nr=sizeof(ribs)/sizeof(Band);
    static_assert(nr==shirtBands);
    const auto& rig=p.shoulders;
    auto breath=at(lumbar,p.time);
    float swing=rig.reach;
    float pulse=wave(p.step-.16f);
    float shortSwing=at(shoulderKeys,p.time-.84f)[2]*pi/180.f;
    float lag=(shortSwing-rig.turn)*5;
    float air=smooth(.14f,.91f,p.rise);
    float shoulderBack=smooth(.42f,-.57f,swing);
    float shoulderFront=smooth(-.25f,.9f,swing);
    auto id=[&](int i,int j){return j*sectors+(i+sectors)%sectors;};
    for(int j=0;j<nr;j++){
        Band r=ribs[j];
        float h=r.y;
        float early=smooth(85,32,p.time);
        float volume=smooth(78,122,h);
        float pelvis=smooth(156,314,h);
        float chest=smooth(76,117,h)*smooth(205,128,h);
        float turn=mix(rig.turn*smooth(78,115,h),p.lowerTwist,smooth(117,308,h));
        turn+=lag*.052f*gauss((h-205)*.014f);
        float cx=mix(-16.2f,rig.pivot.x,volume);
        cx=mix(cx,p.hip.x+3,pelvis);
        cx+=breath[0]*spineCentre(h);
        cx+=2.8f*gauss((h-173)*.035f);
        cx-=early*(4+5*shoulderBack)*smooth(194,267,h);
        cx+=4*shoulderBack*smooth(43,77,p.time)*smooth(205,267,h);
        for(int i=0;i<sectors;++i){
            float a=i*(2*pi/sectors),co=cosf(a),si=sinf(a);
            float y=-h-(8.75f+8.3f*co)*smooth(127,78,h);
            float inhale=wave(p.time*.018f+.18f);
            float deltoid=smooth(-.18f,-.94f,co)*smooth(81,96,h)*smooth(148,104,h);
            y-=.85f*deltoid;
            y-=2.6f*sat(co)*shoulderBack*smooth(184,105,h);
            float carry=gauss((h-273)/60);
            float loosen=gauss((h-322)/23);
            // The front lifts off the pelvis during extension and rests
            // again as the support foot takes weight.
            float flare=shoulderBack*(.64f+.56f*air-.29f*early);
            float settle=1.95f*wave(p.step-.47f)+1.9f*wave((p.stride+p.step)*.5f+.25f);
            y+=settle*loosen*sat(-co);

            y+=(rig.pivot.y+114+rig.roll*si)*chest;
            float v=smooth(239,328,h);
            float hem=p.hip.y+326+1.6f*wave(p.step+.6f)+2.f*lag+3*early;
            y+=v*(hem-8.5f+1.9f*air+co*(.55f-4.6f*swing)-.65f*shoulderFront);
            float x=r.rx*(1-.047f*shoulderBack*gauss((h-165)*.021f));
            x+=4.5f*gauss((h-170)/49)*smooth(.7f,1.f,co);
            x+=(2+early*2.3f)*smooth(198,248,h)-5*smooth(292,327,h);
            x+=4*shoulderBack*smooth(208,267,h)*smooth(310,270,h);
            x+=7.2f*gauss((h-276)/47)*sat(-co);
            x+=3.6f*gauss((h-265)/39)*sat(co);
            x+=1.1f*gauss((h-191)/68)*sat(co)*smooth(.12f,.8f,shoulderBack);
            x-=3.5f*shoulderBack*gauss((h-194)/29)*smooth(.4f,-.6f,co);
            float z=r.rz;
            float sternumDimple=gauss((h-140)/37)*smooth(.85f,1,co);
            float rib=gauss((h-193+17*co)/21)*gauss((co-.54f)/.33f);
            float pec=gauss((h-162+7*co)/24)*gauss((co-.79f)/.21f);
            x+=2.8f*pec-.94f*sternumDimple+1.3f*rib;
            z+=2.4f*pec+1.8f*rib+.71f*inhale*pec;
            x+=breath[1]*spineEase(h);
            V loc=V{x*co,0,z*si}.yaw(turn);
            V pos={cx+loc.x,y,loc.z};
            pos.x-=1.2f*deltoid;
            float backCurve=gauss((h-133)/30);
            float protract=smooth(.08f,.52f,swing)*smooth(1.f,.72f,swing);
            pos.x+=(2.76f+3.62f*protract)*sat(-co)*backCurve;
            pos.x-=(1.65f+3.f*shoulderFront)*sat(co)*gauss((h-124)/27);
            float sternum=smooth(-.22f,.39f,co);
            pos.x+=sternum*(-6.2f*shoulderBack*gauss((h-124)/33)+1.9f*inhale*gauss((h-185)/36));
            pos.x+=sternum*flare*(-8.f*carry+13.6f*loosen);
            pos.x-=2.6f*shoulderFront*sternum*gauss((h-203)/58);
            pos.x-=2.2f*shoulderFront*sternum*smooth(292,320,h);
            pos.x-=3.4f*gauss((h-258)/38)*sternum;
            pos.x+=1.8f*gauss((h-217)/36)*sternum;
            pos.x-=1.79f*gauss((h-188)/43)*sternum*shoulderBack;
            pos.x-=2.3f*gauss((h-258)/39)*sternum*shoulderBack;
            pos.x+=sternum*shoulderFront*(3*carry-3*loosen);
            pos.x-=2.2f*sat(-co)*loosen;
            pos.x+=sat(-co)*shoulderBack*(4.5f+1.4f*settle)*gauss((h-251)/52);
            pos.x+=1.2f*sat(co)*gauss((h-198)/28);
            // Torso wrings briefly behind the arms at a change of direction.
            pos.x-=2.3f*pulse*si*gauss((h-251)*.019f);
            cut.stitch({pos,{co,h,si},{0,0,0},j==0?-.34f:j==1?.12f:j==2?-.20f:0.f});
            int k=id(i,j);
            bool armpit=(j>=3&&j<7)&&((i>=2&&i<6)||(i>=10&&i<14));
            if(j+1<nr&&!armpit)cut.panel(k,id(i+1,j),id(i+1,j+1),id(i,j+1));
        }
    }
    // Each armhole has sixteen edges. A deep hollow under the lifted arm
    // separates its shadow from the loose side seam of the cotton tee.
    for(int side:{1,-1}){
        auto& arm=rig.arms[side>0?0:1];
        float q=swing*side;
        V d=arm.upper,f=Z.cross(d).unit(),outer=d.cross(f)*float(side);
        int arc[16];
        constexpr int di[]={-2,-2,-2,-1,0,1,2,2,2,2,2,1,0,-1,-2,-2};
        constexpr int dj[]={0,-1,-2,-2,-2,-2,-2,-1,0,1,2,2,2,2,2,1};
        for(int i=0;i<16;++i){
            int k=id((4+di[i])*side,5+dj[i]);
            arc[i]=k;
            auto& c=cut.control[k];
            c.panel={cosf(i*2*pi/16),sinf(i*2*pi/16),.002f};
        }
        struct Sleeve {float u,r,fall;};
        static constexpr Sleeve stations[]={
            {.18f,29,3},{.36f,30,14},{.54f,29,29},{.70f,27.5f,43},
            {.84f,27,53},{.93f,27.6f,57},{.968f,28,59},{1,27,61},
            {1.02f,25.2f,60.7f},{1.03f,24.8f,58}};
        for(auto a:stations){
            int path[16];
            for(int i=0;i<16;i++){
                float u=i*2*pi/16,co=cosf(u),si=sinf(u);
                float v=a.u;
                float hood=1-smooth(.10f,.6f,v);
                float crease=1.6f*sinf(u*3+v*4+q)+.7f*wave(v*3-co+pulse*.12f);
                float start=-11*sat(si)+30*sat(-si);
                float fall=a.fall+start*hood+2.91f*smooth(.46f,.98f,v);
                fall+=co*(2.45f+1.61f*sat(-q))*v*v+si*2.28f*v;
                float opening=smooth(.47f,.89f,v);
                fall+=opening*(.86f*sinf(u*3+q)+1.36f*sinf(u+2.2f*lag));
                fall-=opening*sat(-si)*(3.1f+1.4f*sat(-q));
                float cap=gauss((a.fall-18)/21);
                float r=a.r+.12f+crease*.69f+.22f*sat(-q)*smooth(.19f,.9f,v);
                r+=1.66f*cap*(1-.33f*sat(co));
                r+=1.2f*sat(-q)*gauss((fall-47)/17)*sat(-co);
                r-=opening*(2.78f*sat(-si)+1.76f*sat(-co)*sat(-q));
                r+=.96f*gauss((fall-43)/15)*wave(4*u/(2*pi)+.32f*lag+.19f*q);
                V o=arm.cap+d*fall;
                V n=f*(co*r)+outer*(si*(r-.35f));
                V point=o+n;
                // The cap flattens across the upper deltoid and tucks into
                // the deep crease where the armpit lifts.
                point.z-=side*17.5f*hood*sq(sat(si+.7f));
                point.y-=hood*4.5f*co;
                point.x+=2.8f*hood*q;
                float retract=smooth(0,-.75f,q);
                // The back rim lifts first. The narrow tongue of fabric
                // on the inside of the arm catches last.
                point=point-d*(3.2f*opening*retract*smooth(.76f,-.2f,co));
                point=point+f*(5.3f*retract*opening*sat(co));
                point.x-=retract*1.42f*(1-v)*sat(-co);
                point.x+=retract*3.7f*gauss((fall-47)/22);
                point.x-=2.1f*retract*sat(-co)*gauss((fall-9)/22);
                float freeEdge=gauss((v-.98f)/.15f)*smooth(.1f,.98f,co);
                point.y-=freeEdge*(2.4f+4.6f*retract);
                point.x+=1.65f*freeEdge*retract;
                point.x-=1.45f*sat(co)*smooth(-.1f,.43f,q)*gauss((fall-24)/23);
                point.y+=.65f*cap*retract*sat(-co);
                float tension=sat(-q)*gauss((fall-43)/25);
                point.z+=side*2.3f*sat(si)*tension;
                point.y-=3.5f*tension*sat(co);
                point.y+=1.8f*retract*sat(co)*gauss((fall-48)/30);
                // Relax the far cap against the scapula. The sleeve
                // boundary should emerge tangentially from the shoulder.
                if(side<0){
                    point.y-=retract*3*hood;
                    point=scapula(point,q,0);
                }
                if(side<0&&q>0){
                    point.x-=shoulderBack*9*gauss((point.y+133)/30);
                }
                if(i==4&&v<.3f)point.y+=1;
                float reach=max(0.f,(-point.y-76)*.88f+40.f);
                float excess=point.x+reach;
                float soft=.5f*(sqrtf(sq(excess)+sq(5.8f))-excess);
                point.x+=soft*smooth(165,104,-point.y)*(side>0?1.f:1-retract);
                path[i]=cut.stitch({point,{co,118+fall,si},{co,si,v},
                    -.22f*gauss((v-.952f)*55)-.34f*smooth(1.001f,1.026f,v)});
            }
            for(int i=0;i<16;i++){
                int j=(i+1)%16;
                cut.panel(arc[i],arc[j],path[j],path[i],side<0);
            }
            for(int i=0;i<16;++i)arc[i]=path[i];
        }
    }
}

static void shirt(Scene& s,const Performance& p,Waistband& hem) {
    static PanelDynamics simulation;
    static Garment cut;
    const auto& drape=simulation.sample(p.time,tailorShirt);
    cut.reset();
    tailorShirt(cut,p);
    const auto& rig=p.shoulders;
    float swing=rig.reach;
    float pulse=wave(p.step-.16f);
    float shortSwing=at(shoulderKeys,p.time-.84f)[2]*pi/180.f;
    float lag=(shortSwing-rig.turn)*5;
    float shoulderBack=smooth(.42f,-.57f,swing);
    float shoulderFront=smooth(-.25f,.9f,swing);
    const auto& arm=rig.arms[0];
    V pitCorner=arm.cap+arm.upper*58+Z.cross(arm.upper).unit()*21;
    cut.cut(s,FABRIC,[&](Thread& pt,V normal){
        V warp=pt.warp;
        float co=warp.x,si=warp.z,h=warp.y;
        float a=atan2f(si,co);
        float sleeve=pt.panel.z;
        float in=smooth(.015f,.27f,sleeve);
        float y=h-210;
        float back=gauss((co+.63f)*2.7f);
        float side=si*si;
        // Side vent, weighted bottom and a tiny doubled seam.
        float grip=.27f+.199f*swing+.056f*lag+.083f*wave((p.stride+p.step)*.5f+.13f);
        float vent=co-grip;
        float lift=22.3f+3.3f*wave(p.step+.14f)+1.7f*lag;
        float rise=lift*expf(-sqrtf(sq(vent)+.0016f)*(2.57f-.58f*shoulderFront+.8f*sat(-vent)))*smooth(258,328,h);
        rise-=3.4f*smooth(.17f,.66f,vent)*smooth(278,328,h)*shoulderFront;
        rise+=1.3f*wave(.92f*co-.4f*lag+.035f*p.time)*smooth(269,329,h);
        pt.p.y+=rise*(1-in);
        float local=co+.03f*lag;
        float pulling=gauss((h-278)/40);
        float tug=local+.012f*(h-248)-.57f-.125f*swing;
        float valley=gauss(tug/.086f)*pulling;
        float ridge=gauss((tug-.12f)/.083f)*pulling;
        // Diagonal fans pull away from the actual corner of the
        // armhole and tighten under the opposing shoulder.
        float x=pt.p.x-rig.pivot.x;
        float drop=-pt.p.y+rig.pivot.y;
        float pit=gauss((x+.49f*(drop-49)+5.f)/7.5f)*gauss((drop-57)/28);
        float pit2=gauss((x+.55f*(drop-50)+1.1f)/3.1f)*gauss((drop-55)/29);
        float across=drop-73+.22f*x+.0032f*x*x+2.1f*lag;
        // Two taut lines radiate across the pectoral from the lower
        // corner of the armhole. Their angles spread as the upper arm
        // retracts. Shorter secondary folds appear during compression.
        float depth=1-smooth(.09f,.53f,sleeve);
        float tensionShift=.5f+.5f*wave(.5f*(p.stride+p.step)+.18f*rig.roll+.036f*p.time);
        float feel=gauss((x-8)/15)*shoulderBack*depth*(.37f+.7f*tensionShift);
        float shift=.17f*rig.roll+1.83f*lag;
        float fit=drop-65+(.61f+.29f*pulse)*x-.0061f*x*x+shift+4.9f*pulse;
        float upper=gauss(fit/1.77f)*feel;
        float dorsal=gauss((fit-3.6f)/2.38f)*feel;
        float lower=gauss((across-1.2f+2*lag)/1.4f)*feel*(1.1f-tensionShift);
        float underarm=gauss((x+.49f*(drop-41)-2.1f)/3.05f)*gauss((drop-61)/19)*depth;
        float tension=gauss((x-14)/22)*gauss((across-1.1f)/1.23f);
        float arch=drop-106+.31f*x-.0012f*x*x-3.2f*lag-7*pulse;
        float diagonal=gauss(arch/1.48f)*gauss((x-23)/20);
        float radiate=drop-45+.47f*x-.0015f*x*x-2.24f*pulse;
        float fan=gauss((radiate+4.2f)/2.2f)*gauss((x-4)/22);
        float nip=-2.95f*gauss(across/2.8f)+1.6f*gauss((across-4.2f)/3.8f);
        float ripple=wave(.047f*radiate)*gauss((radiate-13)/23);
        float wrinkle=.45f*wave(.023f*y+.85f*co+.085f*lag+si*swing*.5f)*back;
        wrinkle+=.6f*wave(7*a/(2*pi)+.017f*h+.57f*wave(p.time*.019f))*
                 gauss((h-299)/57);
        wrinkle+=.14f*wave(.051f*h+3*co+si*.45f+.11f*lag)*side;
        wrinkle+=-.34f*gauss((h-324)/1.3f);
        wrinkle+=shoulderBack*side*(.43f*nip+.46f*ripple-.81f*tension-3.7f*pit-1.7f*pit2-1.66f*diagonal-1.32f*fan);
        wrinkle+=shoulderFront*side*(-2.29f*valley+1.09f*ridge);
        wrinkle-=2.4f*gauss((co-.76f+.003f*y)/.075f)*gauss((h-171)/53)*shoulderFront;
        float sleeveFold=.51f*wave(sleeve*3+pt.panel.x+.12f*lag)*gauss((sleeve-.55f)/.35f);
        float capTug=pt.panel.x-.7f*(sleeve-.62f)+.16f*lag;
        float pullLine=gauss((capTug-.32f)/.11f)*gauss((sleeve-.79f)/.24f);
        float pullRidge=gauss((capTug-.51f)/.14f)*gauss((sleeve-.72f)/.21f);
        sleeveFold+=(-1.87f*pullLine+1.16f*pullRidge)*shoulderBack;
        sleeveFold-=.43f*gauss((sleeve-.934f)/.011f);
        float taut=-3.95f*upper+1.9f*dorsal-1.95f*lower-5.67f*underarm*shoulderBack;
        float bias=x-43-.17f*(drop-63)-1.2f*swing;
        float pleat=gauss((bias+4*wave((drop-61)*.007f+.063f*lag))/3.78f)*gauss((drop-82)/33);
        float billow=gauss((bias+6+4*wave((drop-61)*.007f+.063f*lag))/4.2f)*gauss((drop-81)/35);
        float tuck=smooth(.01f,.36f,swing)*depth;
        taut+=(-5*pleat+2.3f*billow)*tuck;
        float span=drop-86+(.42f+.19f*pulse)*x+.68f*lag+.78f*pulse;
        span+=1.37f*wave(.017f*x+.33f*lag+.17f*pulse);
        float gather=.45f+.41f*wave((p.stride+p.step)*.5f+.07f*p.time);
        float rib=gauss((span+11.5f)/1.49f)*gauss((x-28)/8)*shoulderBack*depth*gather;
        float chest=gauss((span+6.1f)/1.68f)*gauss((x-34)/11)*shoulderBack*depth*gather;
        float seamMask=gauss((drop-63)/23)*gauss((x+5)/12)*shoulderBack*depth;
        float valley2=gauss((x+.51f*(drop-45)+1.2f)/2.64f)*seamMask;
        float branch=-3.07f*rib+2.05f*chest-4.12f*valley2;
        float ventral=x-20-.07f*(drop-126)-1.7f*lag;
        float strain=gauss((drop-131)/23)*smooth(.12f,-.27f,swing)*depth;
        float line=gauss((ventral+2.9f*wave(.011f*drop))/2.47f)*strain;
        float other=gauss((ventral+4.9f+2.3f*wave(.011f*drop))/2.83f)*strain;
        branch+=-3.4f*line+1.73f*other;
        // A fan of tensile folds starts at the moving point of the cuff.
        // Two edges compress toward the shoulder, making a small
        // triangular pocket, and two run forward across the chest.
        float dx=pt.p.x-pitCorner.x;
        float dy=pitCorner.y-pt.p.y;
        float apex=dx+.44f*dy-.31f*rig.roll+1.74f*lag;
        float tuckDepth=smooth(36,66,pt.p.z)*shoulderBack;
        float pinch=tuckDepth*gauss((dy+11)/23);
        float slit=gauss((apex-1.4f)/2.72f)*pinch;
        float rolled=gauss((apex+3.8f)/2.6f)*pinch;
        float corner=smooth(-36,-9,dy)*smooth(21,-2,dy);
        float pocket=gauss((apex-3.1f)/(3.86f+4.9f*corner))*pinch;
        float drapeLine=dy+.39f*dx+.0025f*dx*dx+3.6f*lag;
        float acrossChest=gauss((dx-29)/23)*tuckDepth*depth;
        float radiating=gauss(drapeLine/2.05f)*acrossChest;
        float ridging=gauss((drapeLine+4.7f)/3.2f)*acrossChest;
        float beneath=gauss((dy+.19f*dx-8.2f+1.6f*lag)/1.85f)*acrossChest;
        float newFold=-2.1f*slit+1.06f*rolled-2.58f*pocket;
        newFold+=-2.9f*radiating+1.52f*ridging-1.84f*beneath;
        pt.p=pt.p+normal*(newFold+mix(wrinkle*smooth(91,145,h),sleeveFold,in)+taut+branch);
        if(sleeve>.38f){
            const auto& a=rig.arms[pt.p.z>0?0:1];
            V delta=pt.p-a.cap;
            V across=delta-a.upper*delta.dot(a.upper);
            float inside=23.6f-across.len();
            float contact=.5f*(inside+sqrtf(inside*inside+.54f));
            pt.p=pt.p+across.unit()*(contact*smooth(.38f,.67f,sleeve));
        }
        float light=207+32*pt.seam;
        light-=(63*pit*shoulderBack+15*valley*shoulderFront+11*tension*shoulderBack)*(1-in);
        light-=(6*gauss(across/2.3f)+23*diagonal+21*fan+53*pit2)*shoulderBack*side*(1-in);
        light-=42*gauss((x+22)/10)*gauss((drop-77)/13)*shoulderBack*(1-in);
        light-=15*gauss((h-193)/59)*smooth(.84f,.99f,co)*shoulderBack;
        float threeQuarter=smooth(.32f,-.06f,swing)*smooth(-.9f,-.32f,swing);
        light-=11*gauss((co-.93f)/.14f)*gauss((h-278)/83)*shoulderBack;
        light-=39*gauss((co-.88f)/.21f)*gauss((h-242)/101)*threeQuarter;
        light-=24*gauss((x-9)/12)*gauss((drop-71)/27)*threeQuarter;
        light-=12*gauss((co-.76f)/.16f)*gauss((h-256)/33)*shoulderBack;
        light-=86*gauss((h-94)/13)*shoulderBack*smooth(.11f,.55f,co);
        float collar=smooth(86,94,h)*smooth(102,96,h)*smooth(-.76f,.05f,co);
        light-=31*collar*shoulderBack;
        light+=5*smooth(.57f,.21f,co)*shoulderBack;
        light-=60*gauss((co-.75f+.003f*y)/.068f)*gauss((h-171)/53)*shoulderFront*side;
        light-=11*gauss((h-325)/1.8f)*(1-in);
        light+=1.6f*wave(25*a/(2*pi)+h*.1f)*wave(.053f*h+a);
        light=mix(light,204+pt.seam*24,in);
        light+=(-15*pullLine+6*pullRidge)*shoulderBack*in;
        float weave=fiber({co*14,h*.25f,si*19});
        light+=4.2f*weave;
        float lowCrease=x-.41f*(drop-94)-17;
        float underhand=gauss(lowCrease/5.8f)*gauss((drop-126)/22);
        light-=33*underhand*shoulderBack*(1-in);
        float under=gauss((x+31)/13)*gauss((drop-72)/14);
        light*=1-.49f*under*shoulderBack*(1-in);
        float hollow=gauss((x+24)/9.4f)*gauss((drop-73)/14);
        light*=1-.53f*hollow*shoulderBack*(1-in);
        float sleeveShadow=gauss((dx+6)/13)*gauss((dy-17)/16);
        light*=1-.5f*sleeveShadow*tuckDepth*(1-in);
        light-=29*sat(pt.drape)+4*sat(-pt.drape);
        light+=14*dorsal-45*upper-24*lower-79*underarm*shoulderBack;
        light+=(-59*pleat+11*billow)*tuck;
        light-=28*gauss((x+9)/13)*gauss((drop-65)/12)*depth*shoulderBack;
        float neckline=gauss((h-94)/15)*smooth(.07f,.57f,co);
        float foldFront=gauss((x-42+.32f*(drop-75))/2.73f)*gauss((drop-78)/35);
        float frontFade=gauss((x-53)/9)*gauss((drop-81)/62);
        float biasShade=gauss((x-40)/12)*gauss((drop-114)/30);
        light-=(22*neckline*shoulderBack+29*frontFade+21*foldFront+36*biasShade*shoulderFront)*(1-in);
        float shiftChest=gauss((h-162)/66)*smooth(.71f,.99f,co);
        light-=16*shiftChest*shoulderBack;
        light-=26*gauss((x-31)/7)*gauss((drop-93)/24)*depth*shoulderFront;
        light-=43*gauss((x-35)/9)*gauss((drop-131)/14)*depth*shoulderBack;
        light+=8*gauss((x-4)/18)*gauss((drop-92)/64)*(1-in)*shoulderBack;
        light-=6*gauss((h-288)/51)*(1-in);
        light+=14.1f*gauss((h-184)/56)*shoulderBack*(1-in);
        light+=5*gauss((h-121)/46)*shoulderBack;
        light+=13*chest-38*rib-57*valley2-34*line+11*other;
        light-=(24*pit2+18*valley2+19*upper+14*line)*shoulderBack;
        light+=9*gauss((x-28)/18)*gauss((drop-66)/32)*shoulderBack;
        light+=23*gauss((co-.72f)/.21f)*gauss((h-171)/58)*shoulderFront;
        light+=7*gauss((co-.62f)/.19f)*gauss((h-206)/57)*shoulderBack;
        light-=19*gauss((h-163)/29)*gauss((co-.61f)/.11f)*shoulderFront;
        light+=2*gauss((h-159)/38)*shoulderBack;
        light+=11*rolled-58*slit-42*pocket;
        light+=7*ridging-39*radiating-23*beneath;
        return light;
    },3,&drape);
    for(int i=0;i<16;++i)hem[i]=cut.b[16*(shirtBands-1)+i].p;
    // Rib-knit binding. This open collar follows the settled neck opening,
    // independently of the sleeve and the arm contacting the side seam.
    auto neck=[&](int i){return cut.b[(i+16)%16].p;};
    s.grid(96,12,FABRIC,[&](float u,float v)->Surface{
        int i=int(u*16);
        float t=16*u-i;
        V a=neck(i-1),b=neck(i),c=neck(i+1),d=neck(i+2);
        V p0=mix(b,c,t*t*(3-2*t))+(c-a)*(.5f*t*sq(1-t))+(d-b)*(.5f*t*t*(t-1));
        V out=V{p0.x+19,0,p0.z}.unit();
        float co=cosf(v*2*pi),si=sinf(v*2*pi);
        V delta=out*(1.36f*co)+Y*(1.85f*si);
        return{p0+delta-Y*.61f,delta,184.f+12*si+8*wave(u*38)};
    });
}
