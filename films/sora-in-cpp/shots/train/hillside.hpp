#pragma once
// The higher terraces face across the railway. Building rows on the two
// sides of the crest use different slopes and different roof colours.
void terrace(V site,float width,float depth,float yaw,V wall,V tile,int style,U seed){
    auto& l=lot(site.x,site.z,8);
    RNG r(seed);
    V front(0,0,0),rail=wall*r(.48f,.86f),jamb=wall*.59f;
    float floor=r(.91f,1.39f),rise=r(.29f,.52f),height=floor*3;
    l.cube(front,{width,height,depth},wall,.69f);
    for(int k=0;k<3;k++){
        float y=floor*k;
        V p=Y*y;
        float d=style==3?.36f:style==1?.25f:.14f;
        int bays=style==3?3:2;
        float bay=width/bays;
        for(int j=0;j<bays;j++){
            float w=bay*r(.55f,.81f);
            V start=p+X*(j*bay+.5f*(bay-w));
            V pane=V(77,80,78)*r(.47f,1.24f);
            if(r.chance(.19f))pane=V(121,122,115);
            if(j==1&&k==0)pane=V(51,55,54);
            l.casing(start+Y*(.21f*floor),w,.61f*floor,pane,2);
            if(r.chance(.47f)){
                V c=start+Y*(.74f*floor)-Z*.14f;
                l.cube(c,{w,.15f*floor,.16f},wall*.93f);
                l.beam(c,c+X*w,.031f,iron*.77f);
            }
            if(r.chance(.49f)){
                V c=start+V(.07f,.13f,-d*.84f);
                l.cube(c,{.36f,.21f,.22f},V(134,131,118));
                l.cube(c+V(.047f,.044f,-.02f),{.141f,.13f,.021f},V(75,75,68));
                l.bend(c+V(.27f,.18f,.04f),c+V(.53f,.32f,.07f),c+V(.47f,.41f,.21f),.018f,iron);
            }
        }
        if(k>0||style==3){
            V gallery=p+V(-.041f,.015f,-d);
            l.cube(gallery,{width+.08f,.074f,d+.03f},wall*.81f);
            l.beam(gallery+Y*.083f,gallery+X*(width+.08f)+Y*.083f,.038f,wall*1.17f);
            l.beam(gallery-Y*.039f,gallery+X*(width+.08f)-Y*.039f,.048f,iron*.73f);
            l.beam(gallery+Y*.41f,gallery+X*(width+.079f)+Y*.41f,.037f,rail);
            l.beam(gallery+Y*.44f,gallery+X*(width+.079f)+Y*.44f,.019f,wall);
            if(style==3)l.cube(gallery+Y*.11f,{width+.05f,.23f,.081f},wall*.86f);
            float phase=r(.04f,.35f);
            for(float x=phase;x<width-.089f;x+=.12f){
                V b=gallery+X*x+Y*.09f;
                l.beam(b,b+Y*.32f,.017f,r.chance(.11f)?wall:rail);
            }
            for(int j=0;j<=bays;j++){
                V b=gallery+X*(bay*j);
                l.cube(b,{.057f,floor-.09f,d-.047f},jamb*.95f);
                l.beam(b+Y*.39f,b+Y*.39f+Z*d,.041f,r.chance(.33f)?wall:iron);
            }
            if(r.chance(.7f)){
                V b=gallery+V(r(.04f,.41f),.11f,-.021f);
                float w=r(.27f,.68f),h=r(.29f,.49f);
                V laundry=V(122,136,135)*r(.59f,1.17f);
                l.m.shade(b,b+X*w,b+V(w-.04f,h,.015f),b+Y*h,laundry*.82f,laundry*.89f,laundry,laundry*.92f);
            }
        }
        for(int side=0;side<2;side++){
            V b=p+V(side*width,.34f*floor,.34f);
            l.window(b,.61f,.42f*floor,true,side?2:-2,r.pick(6));
            l.window(b+Z*(depth*.46f),.51f,.42f*floor,true,side?1:-1,r.pick(6));
            if(k)l.beam(b+V(0,-.24f,-.31f),b+V(0,-.24f,depth-.36f),.037f,jamb);
        }
    }
    l.cube({-.091f,height-.051f,-.43f},{width+.182f,.117f,depth+.44f},wall*.91f);
    l.beam({-.10f,height-.071f,-.44f},{width+.11f,height-.071f,-.44f},.044f,iron*.71f);
    l.beam({-.09f,height+.053f,-.46f},{width+.09f,height+.053f,-.46f},.037f,wall*1.11f);
    if(style<3){
        l.roof({0,height+.066f,-.17f},width,depth+.15f,rise,tile,style);
        if(style==0){
            l.cube({width*.5f-.13f,height+.11f,-.43f},{.26f,.16f,.24f},iron*.81f);
            l.cube({width*.5f-.11f,height+.15f,-.46f},{.22f,.033f,.14f},rail);
        }
        if(r.chance(.63f)){
            V p(width*.7f,height+rise*.59f,depth*.53f);
            l.cube(p,{.23f,.36f,.19f},wall*.74f);
            l.cube(p+V(-.024f,.31f,-.03f),{.29f,.054f,.24f},iron);
        }
    }else{
        V p(.25f,height+.04f,.062f);
        l.cube(p,{width*.33f,.42f,depth*.51f},wall);
        l.cube(p+V(-.041f,.41f,-.058f),{width*.33f+.11f,.079f,depth*.51f+.11f},tile);
        l.cube(p+V(width*.31f+.33f,0,depth*.41f),{.75f,.22f,.41f},wall*.81f);
        for(int j=0;j<6;j++){
            V q=V(width*(j/5.f),height+.08f,-.20f);
            l.beam(q,q+Y*.34f,.031f,iron);
            if(j<5)for(int h=0;h<2;h++)l.beam(q+Y*(.14f+.18f*h),q+Y*(.14f+.18f*h)+X*(width/5),.027f,iron);
        }
        l.antenna({width*.67f,height,.62f},r(.71f,1.11f),false);
    }
    l.pipe({.15f,.22f,-.11f},height-.29f,wall*.67f);
    l.pipe({width-.11f,.07f,-.12f},height-.15f,wall*.75f);
    l.move({width*.5f,height+rise,0},site,{1,1,1},yaw);
    l.x=site.x;l.z=site.z;l.r=width+depth;
}
void ridgeLine(){
    terrace({-22.05f,6.68f,51.2f},4.62f,3.83f,.17f,{96,102,103},{106,46,55},2,253);
    terrace({-11.1f,6.49f,59.8f},5.94f,3.47f,-.31f,{131,133,124},{58,65,61},3,773);
    terrace({-8.14f,6.29f,32.5f},3.75f,3.26f,.42f,{108,111,109},{42,53,57},2,168);
    terrace({-.34f,6.54f,40.7f},3.88f,3.11f,.31f,{141,131,124},{61,59,55},1,797);
    terrace({4.13f,6.71f,36.8f},4.03f,3.64f,-.17f,{129,122,116},{69,63,62},3,931);
    terrace({8.69f,6.19f,33.9f},4.36f,3.52f,.19f,{112,117,112},{49,55,55},1,853);
    terrace({15.83f,6.4f,32.7f},3.53f,2.97f,-.21f,{116,114,99},{70,69,65},2,37);
    terrace({18.41f,6.79f,33.9f},3.21f,3.33f,.44f,{125,125,120},{52,61,64},3,841);
    terrace({21.56f,6.6f,35.4f},3.17f,3.03f,.11f,{123,109,99},{51,54,53},2,726);
    terrace({24.53f,6.46f,33.19f},2.94f,3.23f,-.39f,{116,105,98},{65,58,51},0,834);
    terrace({29.11f,6.34f,33.87f},4.45f,3.61f,.22f,{129,117,99},{66,71,70},2,645);
    terrace({36.f,5.92f,31.39f},3.97f,2.43f,-.24f,{136,138,125},{51,59,60},2,732);
    terrace({40.46f,6.76f,32.31f},3.25f,2.96f,-.27f,{124,115,102},{64,71,67},0,53);
    terrace({42.99f,7.3f,29.99f},3.06f,2.88f,.28f,{122,108,95},{57,56,52},2,811);
    terrace({45.24f,7.50f,28.61f},3.24f,2.74f,-.28f,{138,114,96},{85,68,62},2,773);
    terrace({47.18f,7.41f,31.68f},3.18f,2.94f,.34f,{119,107,97},{62,56,56},0,331);
    terrace({50.22f,6.85f,29.89f},3.14f,3.05f,.45f,{136,123,106},{57,60,58},2,959);
    terrace({54.93f,6.37f,32.81f},3.29f,2.57f,-.16f,{123,114,103},{54,61,60},1,719);
    terrace({61.03f,6.61f,32.67f},5.29f,3.48f,.23f,{124,130,131},{51,55,58},2,140);
    terrace({68.96f,6.55f,32.04f},3.24f,3.71f,-.26f,{149,141,128},{84,65,63},2,179);
    terrace({74.61f,6.89f,35.47f},4.04f,3.01f,-.14f,{135,125,116},{62,60,57},3,832);
    terrace({84.47f,7.75f,31.44f},3.97f,4.31f,.23f,{131,134,124},{55,58,57},2,839);
    terrace({89.38f,7.98f,33.29f},3.76f,3.81f,-.17f,{129,132,123},{63,66,61},1,381);
    // Narrow transmission tower in front of the far hills and a line of trees
    // seen through roof gaps around its base.
    auto& l=lot(71.05f,81.91f,12);
    V a(71.05f,3.42f,81.91f);
    for(int j=0;j<9;j++){
        float y=.55f*j,w=.82f-j*.067f;
        for(int s:{-1,1}){
            V p=a+V(s*w,y,0),q=a+V(s*(w-.067f),y+.55f,0);
            l.beam(p,q,.049f,iron);l.beam(p,q-X*(s*(w-.067f)*2),.034f,iron);
            if(j%2==0)l.beam(p,p-X*(s*w*2),.051f,iron);
            if(j==7)l.beam(p,p+X*(s*.51f),.037f,iron);
        }
    }
    for(float x:{-27.f,-21.f,1.f,3.f,12.f,23.f,29.f,43.f,56.f,72.f,82.f,91.f}){
        auto& b=lot(x,61.f);
        for(int k=0;k<6;k++){
            float h=b.rng(5.17f,6.44f);
            V p(x+b.rng(-3,3),h,62.f+b.rng(-3,4));
            b.bush(p,{.56f,b.rng(.44f,.86f),.74f},V(41,54,46),7);
        }
    }
}
