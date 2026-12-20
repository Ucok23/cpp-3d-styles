#pragma once
// Mid-distance apartment buildings interrupt the pitched roofs with long sliding
// windows, laundry balconies, external stairs and rails on the flat roofs.
void tenement(V o,float width,float depth,int bays,int floors,V wall,int shape,float yaw,U seed){
    auto& l=lot(o.x,o.z,13.f);
    RNG rng(seed);
    V a{0,0,0},b=wall*.87f,metal=V(77,82,81);
    float storey=rng(2.12f,2.64f),high=storey*floors;
    float bay=width/bays;
    l.cube(a,{width,high,depth},wall,.56f);
    int finish=rng.pick(3);
    for(int k=0;k<floors;k++){
        float h=k*storey;
        V q{.07f,h,-.56f};
        l.cube(q+V(0,.04f,0),{width-.14f,.13f,.66f},wall*.83f);
        l.beam(q+V(0,.025f,-.017f),q+V(width-.15f,.025f,-.017f),.052f,wall*.67f);
        l.beam(q+V(0,.126f,-.029f),q+V(width-.15f,.126f,-.029f),.086f,wall*1.16f);
        for(int j=0;j<bays;j++){
            float span=bay*rng(.56f,.83f);
            V p{j*bay,h,0};
            l.window(p+V((bay-span)*.48f,.22f,0),span,storey*.72f,false,rng.chance(.76f)?2:3,rng.pick(7));
            if(rng.chance(.33f)){
                V t=p+V(.11f,.28f,-.47f);
                l.cube(t,{.48f,.35f,.26f},V(118,117,113));
                l.cube(t+V(.048f,.056f,-.03f),{.217f,.231f,.06f},metal*.58f);
            }
            if(rng.chance(.31f)){
                float len=rng(.41f,.86f);
                V t=p+V(bay*.42f,.81f,-.56f);
                V cloth=rng.chance(.73f)?V(126,132,125):V(56,74,83);
                l.m.shade(t,t+X*len,t+X*len+Y*.57f,t+Y*.57f,cloth*.76f,cloth*.95f,cloth*.87f,cloth);
                l.beam(t+Y*.57f,t+X*len+Y*.57f,.021f,iron);
            }
            V c=p+V(.04f,.13f,-.57f);
            l.beam(c,c+Y*(storey-.18f),.09f,b);
            l.beam(c+Y*.82f,c+V(bay-.1f,.82f,0),.057f,metal);
            if(finish==0)l.cube(c,{bay-.11f,.69f,.079f},wall*.89f);
            else{
                l.beam(c+Y*.11f,c+V(bay-.1f,.11f,0),.052f,iron);
                for(int i=0;i<7;++i){
                    V p0=c+X*(bay*(i+1)/8);
                    l.beam(p0+Y*.11f,p0+Y*.82f,.022f,finish==2?metal:iron);
                }
            }
        }
        for(int side:{-1,1})for(int j=0;j<2;j++){
            V p(side<0?0:width,h+.76f,depth*(.14f+.42f*j));
            l.window(p,depth*.24f,1.12f,true,side*2,rng.pick(5));
        }
    }
    for(int side:{-1,1}){
        V p(side<0?.03f:width-.06f,0,-.14f);
        l.pipe(p,high,wall*.71f);
        l.beam(p+Z*.051f,p+Z*.051f+Y*high,.043f,iron);
    }
    if(shape==3){
        l.cube({-.13f,high,-.63f},{width+.24f,.11f,depth+.74f},b);
        l.cube({.11f,high+.11f,.43f},{width*.29f,.97f,depth*.47f},wall);
        l.cube({.04f,high+1.06f,.37f},{width*.29f+.17f,.12f,depth*.47f+.13f},metal);
        V p{.15f,high+.12f,-.49f};
        for(float x=0;x<width;x+=.75f)l.pole(p+X*x,p+X*x+Y*.66f,.025f,iron);
        for(float h:{.22f,.63f})l.beam(p+Y*h,p+Y*h+X*(width-.33f),.028f,iron);
        if(rng.chance(.73f))l.antenna(p+X*(width*.8f),rng(1.15f,1.69f));
    }else{
        V color=roofing[rng.pick(10)]*rng(.86f,1.22f);
        l.roof({0,high,-.28f},width,depth+.31f,rng(.83f,1.24f),color,shape);
    }
    o.y-=.33f+.023f*max(0.f,o.z-36);
    l.move({width*.5f,high,0},o,{.78f,.62f,.75f},yaw);
    l.x=o.x;l.z=o.z;l.r=width;
}
void highside(){
    // A small number of independently modelled taller properties on sloping
    // ground give stable focal points as the near eaves and antennae sweep by.
    tenement({-8.4f,6.12f,59},8.61f,4.19f,3,3,{116,116,112},2,-.28f,14);
    tenement({-2.4f,6.23f,41},6.15f,5.07f,2,2,{103,95,88},1,.31f,42);
    tenement({6.4f,6.81f,62},7.9f,6.12f,3,2,{129,117,107},3,.12f,940);
    tenement({16.6f,6.44f,40},8.11f,5.89f,3,2,{101,92,84},3,-.27f,7);
    tenement({17.6f,7.26f,74},11.19f,6.04f,4,2,{132,129,121},0,.15f,17);
    tenement({20.74f,6.68f,54},7.58f,5.27f,3,3,{116,122,117},2,-.29f,585);
    tenement({25.27f,6.87f,48},9.17f,5.46f,4,3,{107,111,112},2,.02f,927);
    tenement({28.98f,7.27f,91},9.02f,6.41f,3,2,{99,109,109},1,.49f,61);
    tenement({32.19f,6.11f,38.7f},5.87f,5.04f,2,3,{131,121,108},2,-.4f,53);
    tenement({36.31f,7.25f,74.3f},7.42f,4.76f,3,2,{111,112,117},1,.27f,914);
    tenement({39.25f,5.99f,42.3f},5.37f,4.8f,2,3,{118,117,111},3,.16f,319);
    tenement({42.9f,6.5f,35.77f},6.61f,4.51f,2,3,{115,98,92},2,-.21f,155);
    tenement({46.2f,6.4f,47.57f},6.12f,5.7f,2,3,{144,125,112},0,.31f,518);
    tenement({53.6f,7.03f,70},10.68f,4.83f,4,3,{121,120,118},1,-.34f,773);
    tenement({59.31f,6.74f,48.7f},6.89f,5.03f,2,3,{103,108,105},2,.03f,712);
    tenement({71.49f,6.81f,49},9.44f,5.33f,3,2,{137,123,108},3,-.13f,103);
    tenement({79.3f,6.65f,33},7.91f,5.2f,3,3,{126,123,118},2,.2f,327);
    tenement({85.93f,6.78f,49},10.4f,5.34f,4,3,{117,115,109},2,-.14f,141);
    tenement({93.53f,6.42f,41.5f},8.57f,5.69f,3,3,{123,130,128},0,-.4f,249);
}
void localLines(){
    // Service drops split off beneath the insulated distribution lines.
    RNG r(7076931);
    for(int group=0;group<4;group++){
        float z=27.1f+group*11.7f;
        auto& l=lot(37,z,130);
        V from(-36,6.13f,z);
        for(int k=0;k<12;++k){
            V to=V(from.x+r(10.6f,17.f),r(5.88f,7.55f),z+r(-2.1f,1.1f));
            V base(from.x,0,from.z);
            float sag=r(.23f,.96f);
            l.pole(base,from,.094f,V(59,64,62));
            l.beam(from-X*.43f+Y*.02f,from+X*.43f+Y*.02f,.081f,iron);
            for(int t=0;t<4;++t){
                V p=from-Y*(.13f+.19f*t),q=to-Y*(.13f+.19f*t);
                p.z+=.18f*t;q.z+=.18f*t;
                V mid=(p+q)*.5f-Y*(sag*.9f+.044f*t);
                V prev=p;
                for(int j=1;j<=11;++j){
                    V next=bez(p,mid,q,float(j)/11);
                    l.beam(prev,next,t==0?.022f:.013f,V(43,48,47));prev=next;
                }
            }
            if(r.chance(.58f))l.cube(from+V(-.36f,-1.06f,-.19f),{.28f,.51f,.28f},V(88,93,91));
            for(int i=0;i<4;i++){
                V v=from+X*(-.39f+.24f*i);
                l.cube(v,{.062f,.16f,.062f},V(47,53,52));
            }
            from=to;
        }
    }
}
void backLanes(){
    // A second sunken road behind the end block, under the pylon.
    {
        auto& l=lot(73,23);
        l.cube({70.83f,.14f,15.5f},{3.94f,.13f,36},V(46,49,47));
        for(float x:{70.71f,74.56f}){
            l.cube({x,0,16.2f},{.15f,1.24f,29},V(65,66,64));
            l.beam({x,1.27f,16},{x,1.27f,42},.12f,V(98,99,89));
        }
        for(int i=0;i<6;++i){
            V p(70.9f,.28f,19.61f+i*4.21f);
            l.beam(p,p+X*3.68f,.05f,V(108,108,97));
        }
        l.hydrantPole({70.97f,0,32.1f},7.12f);
    }
}
