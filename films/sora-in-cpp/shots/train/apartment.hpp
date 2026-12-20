#pragma once
// Last pass. A shallow concrete apartment block with an asymmetrical grid of
// punched openings. It enters end-on and is nearly square to camera at frame 225.
void apartment(){
    auto& l=lot(64.1f,10.2f);
    V wall(84,81,76),iron(40,43,44),stone(92,89,86);
    float width=8.44f,height=9.49f,depth=5.41f;
    // x, lower sill, width, height, setback and glazing treatment.
    struct Opening{float x,y,w,h,z;int kind;};
    vector<Opening> holes{
        {.19f,6.98f,1.64f,2.12f,.48f,1},{.13f,5.29f,1.65f,1.18f,.42f,2},{.16f,3.22f,1.57f,1.88f,.52f,0},
        {2.43f,7.77f,1.31f,1.07f,.28f,3},{4.21f,8.73f,.31f,.15f,.17f,0},
        {5.08f,7.91f,.89f,.93f,.12f,3},{6.33f,7.64f,1.52f,1.29f,.18f,1},
        {2.07f,6.06f,.89f,.37f,.19f,0},{3.23f,5.54f,1.68f,.82f,.28f,4},
        {4.99f,6.32f,.73f,.42f,.20f,0},{5.04f,6.02f,.34f,.19f,.14f,0},
        {6.16f,6.14f,.97f,.32f,.23f,0},{2.11f,5.12f,.43f,.22f,.18f,0},
        {3.17f,3.56f,1.89f,1.55f,.19f,2},{5.96f,4.97f,.63f,.27f,.16f,0},
        {.16f,.39f,1.57f,2.22f,.52f,2},{2.16f,.96f,1.89f,.87f,.25f,0},
        {5.86f,.38f,1.96f,2.77f,.32f,2}
    };
    vector<float> cuts{0,width};
    for(auto r:holes){cuts.push_back(r.x);cuts.push_back(r.x+r.w);}
    std::sort(cuts.begin(),cuts.end());
    auto plaster=[&](float x,float y){
        float shade=.805f+.211f*smooth(.7f,9.7f,y)-.032f*ga((x-1.8f)/.32f);
        return wall*shade;
    };
    for(size_t j=1;j<cuts.size();++j){
        float a=cuts[j-1],b=cuts[j];
        if(b-a<.0001f)continue;
        vector<float> spans{0,height};
        for(auto r:holes)if((a+b)*.5f>r.x&&(a+b)*.5f<r.x+r.w){
            spans.push_back(r.y);spans.push_back(r.y+r.h);
        }
        std::sort(spans.begin(),spans.end());
        for(size_t k=0;k<spans.size();k+=2){
            float f=spans[k],g=spans[k+1];
            l.panel({a,f,0},{b,f,0},{b,g,0},{a,g,0},plaster(a,f),plaster(b,f),plaster(b,g),plaster(a,g));
        }
    }
    for(auto r:holes){
        V a(r.x,r.y,0),b=a+X*r.w,c=b+Y*r.h,d=a+Y*r.h,dz=Z*r.z;
        l.m.shade(a,b,b+dz,a+dz,wall*1.08f,wall*1.06f,wall*.63f,wall*.54f);
        l.m.shade(a,d,d+dz,a+dz,wall*.67f,wall*.51f,wall*.26f,wall*.39f);
        l.m.shade(b,c,c+dz,b+dz,wall*.57f,wall*.44f,wall*.25f,wall*.29f);
        l.m.quad(c,c+dz,d+dz,d,wall*.31f);
        V hi=r.kind==0?V(25,27,26):r.kind==1?V(105,121,117):r.kind==2?V(54,58,55):r.kind==3?V(68,69,66):V(67,62,54);
        if(r.x<1&&r.y>6)hi=V(86,96,91);
        if(r.x>5&&r.x<6&&r.y>7)hi=V(90,96,92);
        l.m.shade(a+dz,b+dz,c+dz,d+dz,hi*.73f,hi*.92f,hi*.51f,hi*.47f);
        if(r.kind>0){
            // Drapes, trim and the narrow dark gap below the rolled shade.
            int folds=max(3,int(r.w*11));
            for(int k=0;k<folds;++k){
                float dx=k*r.w/folds;
                V x0=a+dz+X*dx-Z*.01f,x1=x0+X*(r.w/folds);
                float yscale=l.rng(.86f,1.08f);
                if(k==folds/2)yscale=.59f;
                if(r.x<1&&r.y>6&&k<5)yscale=1.41f;
                l.m.shade(x0,x1,x1+Y*r.h,x0+Y*r.h,hi*yscale,hi*(yscale+.08f),hi*(.58f*yscale),hi*(.62f*yscale));
            }
            l.beam(a+dz+X*(r.w*.51f)-Z*.04f,d+dz+X*(r.w*.51f)-Z*.04f,.05f,iron*.61f);
            l.beam(a+dz-Z*.02f,b+dz-Z*.02f,.025f,stone*.75f);
            l.cube(d-Y*.11f-Z*.037f,{r.w,.11f,.05f},wall*.61f);
            l.beam(a-Z*.02f,b-Z*.02f,.035f,stone*1.19f);
            l.beam(a-Y*.052f,b-Y*.052f,.04f,iron*.85f);
            l.beam(a-Y*.081f,b-Y*.081f,.018f,stone*.87f);
            if(r.y>6.66f){
                V x=a+dz-Z*.071f;
                l.beam(x,x+Y*r.h,.062f,iron*.8f);
                l.beam(x+X*(r.w-.036f),x+X*(r.w-.036f)+Y*r.h,.049f,iron*.84f);
                if(r.x>5.5f){
                    l.cube(d-Y*.073f-Z*.051f,{r.w,.113f,.082f},stone*.73f);
                    l.beam(d-Y*.083f-Z*.064f,c-Y*.083f-Z*.064f,.017f,stone*1.14f);
                    l.cube(a+X*(r.w*.164f)+dz-Z*.031f,{.127f,r.h,.011f},V(69,72,71));
                }
            }
        }else{
            // In each shallow vent a second sheet catches light from the
            // passing sky. Recessed slats hide part of it on the oblique view.
            float wide=smooth(.42f,.92f,r.w);
            V p=a+dz-Z*.019f;
            int panels=r.w>.61f?3:2;
            float bay=r.w/panels;
            for(int j=0;j<panels;j++){
                V low=p+X*(bay*j+.012f)+Y*.015f;
                V dx=X*(bay-.021f),dy=Y*(r.h-.028f);
                V glass=V(48,53,50)*(1+.13f*j-.12f*wide);
                if(j==1&&r.x<4.9f)glass*=.66f;
                l.m.shade(low,low+dx,low+dx+dy,low+dy,
                          glass*1.21f,glass*.93f,glass*.67f,glass*.56f);
                for(int i=1;i<=4;i++)l.m.vertices[l.m.vertices.size()-i].finish=-1.f;
                l.beam(low-Z*.02f,low+dy-Z*.02f,.014f,stone*.58f);
                if(r.h>.22f&&j==1){
                    for(int fold=0;fold<5;++fold){
                        V q=low-Z*.037f+Y*(r.h*.161f*fold);
                        l.beam(q,q+dx,.0092f,stone*(fold%2?.67f:.48f));
                    }
                }
            }
            l.beam(a+Y*.012f,b+Y*.012f,.025f,stone*.76f);
            l.beam(d-Y*.019f,c-Y*.019f,.026f,iron*.66f);
        }
    }
    // Thick left gallery embedded in the side wall, a smaller projecting rail
    // on the centre bay, and a recessed condenser screen.
    l.cube({-.07f,6.66f,-.35f},{1.98f,.18f,.48f},stone*.94f);
    l.cube({-.061f,6.66f,-.32f},{.32f,2.65f,.65f},wall*.93f);
    l.cube({1.74f,6.68f,-.32f},{.17f,2.63f,.56f},wall*.89f);
    l.cube({-.05f,9.14f,-.36f},{2.03f,.19f,.58f},wall*1.11f);
    l.cube({.21f,9.02f,-.27f},{1.58f,.115f,.58f},V(41,42,42));
    // Fine tubular rail, kick plate, runoff channels and a rolled bamboo
    // screen. The flank is visible first and the long balcony follows it.
    for(int j=0;j<11;++j){
        V p(.26f+.145f*j,6.84f,-.31f);
        l.beam(p,p+Y*1.08f,j%5?.014f:.031f,iron*.87f);
    }
    l.beam({.21f,7.93f,-.33f},{1.75f,7.93f,-.33f},.042f,iron*.92f);
    l.beam({.21f,7.95f,-.33f},{1.75f,7.95f,-.33f},.012f,stone*1.21f);
    l.beam({.21f,6.93f,-.33f},{1.75f,6.93f,-.33f},.022f,stone);
    l.beam({.21f,6.87f,-.33f},{1.75f,6.87f,-.33f},.043f,iron);
    l.beam({.21f,6.95f,-.34f},{1.75f,6.95f,-.34f},.019f,stone*1.27f);
    l.cube({.31f,6.85f,.14f},{.47f,.67f,.07f},V(66,69,64));
    for(int j=0;j<17;j++)l.beam({.32f,6.87f+.037f*j,.13f},{.77f,6.87f+.037f*j,.13f},.013f,iron);
    l.cube({.98f,6.87f,.21f},{.26f,1.48f,.09f},wall*.58f);
    l.cube({1.24f,6.87f,.27f},{.26f,1.98f,.013f},stone*.59f);
    l.cube({.27f,8.88f,-.15f},{1.45f,.129f,.25f},iron*.63f);
    for(int j=0;j<3;j++)
        l.beam({.81f+j*.12f,6.87f,.021f},{.81f+j*.12f,8.89f,.021f},.024f,iron*.83f);
    l.cube({.062f,6.48f,-.14f},{1.72f,.15f,.24f},iron*.94f);
    l.cube({.05f,6.64f,-.356f},{1.86f,.053f,.16f},wall*.78f);
    l.pipe({.076f,5.05f,-.33f},3.91f,iron*1.27f);
    l.cube({1.77f,6.49f,-.041f},{.17f,.193f,.056f},stone*.74f);
    l.cube({-.06f,5.23f,-.19f},{1.94f,.14f,.49f},wall);
    l.cube({.04f,5.39f,-.12f},{1.77f,.27f,.13f},wall*.78f);
    for(float x:{.08f,.43f,.84f,1.26f,1.73f})l.beam({x,5.44f,-.12f},{x,5.91f,-.12f},.029f,iron);
    l.beam({.01f,5.94f,-.12f},{1.77f,5.94f,-.12f},.032f,iron*.78f);
    l.cube({2.13f,7.25f,-.18f},{1.88f,.08f,.42f},wall*1.12f);
    for(int i=0;i<5;++i)l.beam({2.19f+.441f*i,7.33f,-.22f},{2.19f+.441f*i,7.97f,-.22f},.026f,iron);
    l.beam({2.12f,7.97f,-.22f},{3.99f,7.97f,-.22f},.042f,iron);
    l.cube({2.27f,7.32f,-.14f},{.61f,.37f,.21f},wall*.76f);
    l.exhaust({2.47f,7.48f,-.17f},.123f,.119f,wall*.83f);
    l.beam({2.85f,7.41f,-.143f},{2.95f,7.68f,-.02f},.027f,stone);
    l.cube({3.02f,5.09f,-.068f},{2.04f,.087f,.11f},wall*.81f);
    for(float dx:{2.71f,5.29f,6.94f}){
        float h=dx<3?5.87f:5.08f;
        l.cube({dx,h,-.09f},{.31f,.14f,.21f},V(91,90,83));
        l.cube({dx,h,-.14f},{.27f,.035f,.07f},V(37,36,34));
    }
    // End walls with their own small reveals. The final camera sees the right
    // side of this block as the yellow house comes clear behind it.
    for(int s=0;s<2;++s){
        V q(width*s,0,0);
        l.m.shade(q,q+Z*depth,q+Z*depth+Y*height,q+Y*height,wall*.63f,wall*.53f,wall*.9f,wall*.82f);
        for(int i=0;i<3;++i){
            float y=3.37f+i*2.12f;
            l.window(q+V(0,y+.28f,.67f),1.29f,1.08f,true,s?1:-2,s?0:1);
            l.window(q+V(0,y+.36f,3.26f),1.59f,.89f,true,s?2:-2,5);
        }
    }
    // Near end bay and its three slender balconies are seen obliquely on
    // the approach. The far end has a continuous horizontal pair of openings.
    auto flank=[&](int sign,V p,float w,float h,V col,int panes){
        V outer=X*float(sign);
        V q=p+outer*.19f,r=q+Z*w;
        l.m.shade(q,r,r+Y*h,q+Y*h,col*.81f,col*.92f,col*.55f,col*.62f);
        for(int i=1;i<=4;i++)l.m.vertices[l.m.vertices.size()-i].finish=-2.f;
        for(int k=0;k<=panes;k++){
            V a=q+Z*(w*k/panes)+outer*.025f;
            l.beam(a,a+Y*h,.061f,iron*.76f);
            if(k==panes)continue;
            l.beam(a+Z*.04f,a+Z*.04f+Y*h,.024f,col*1.24f);
        }
        l.beam(q,r,.076f,iron);
        l.beam(q+Y*h,r+Y*h,.099f,iron*.83f);
        l.beam(q-Y*.081f,r-Y*.081f,.061f,stone);
        l.beam(q+Y*(h+.09f),r+Y*(h+.09f),.043f,stone*1.13f);
    };
    flank(-1,{0,7.83f,.05f},1.73f,1.00f,V(138,173,164),2);
    l.cube({-.25f,7.87f,.13f},{.069f,.91f,.6f},V(39,49,47));
    for(int j=0;j<4;++j){
        V p(-.27f,8.87f+.033f*j,.02f);
        l.beam(p,p+Z*1.91f,.024f,stone*(j%2?.56f:1.13f));
    }
    l.beam({-.24f,7.78f,.013f},{-.24f,7.78f,1.98f},.066f,stone*1.12f);
    l.cube({-.31f,7.83f,.02f},{.11f,.93f,.19f},iron*.55f);
    l.cube({-.15f,6.61f,.24f},{.21f,1.07f,1.92f},wall*.93f);
    l.cube({-.168f,7.68f,.19f},{.24f,.12f,2.03f},stone);
    l.cube({-.21f,8.93f,.16f},{.34f,.13f,2.07f},stone*1.21f);
    l.cube({-.18f,6.17f,.21f},{.21f,.45f,1.98f},wall*.88f);
    l.cube({-.14f,6.19f,2.29f},{.24f,.86f,1.92f},wall*.93f);
    flank(-1,{0,7.67f,2.49f},1.97f,.72f,V(69,76,70),3);
    l.cube({-.26f,7.11f,2.44f},{.26f,.58f,2.21f},wall*.79f);
    l.cube({-.3f,7.64f,2.41f},{.31f,.06f,2.23f},stone);
    for(int k=0;k<10;k++)l.beam({-.28f,7.67f,2.37f+.21f*k},{-.28f,8.05f,2.37f+.21f*k},.029f,iron);
    l.beam({-.28f,8.04f,2.35f},{-.28f,8.04f,4.49f},.04f,iron);
    l.cube({-.29f,6.03f,2.33f},{.34f,.32f,.66f},stone*.73f);
    l.cube({-.32f,6.12f,2.49f},{.09f,.17f,.27f},iron*.87f);
    l.bend({-.28f,6.16f,2.77f},{-.32f,6.6f,3.01f},{-.23f,6.39f,3.37f},.044f,iron);
    // Narrow paired side lights emerge beyond the rightmost front room.
    flank(1,{width,7.51f,.33f},.58f,1.37f,V(47,53,52),1);
    flank(1,{width,7.49f,1.19f},.52f,1.34f,V(50,58,59),1);
    flank(1,{width,7.59f,2.61f},.62f,1.13f,V(69,78,77),1);
    flank(1,{width,7.54f,3.48f},.71f,1.18f,V(71,76,73),1);
    l.beam({width+.11f,7.36f,.09f},{width+.11f,7.36f,4.66f},.04f,stone*.75f);
    flank(1,{width,5.44f,.18f},4.12f,.66f,V(44,56,54),5);
    flank(1,{width,3.48f,1.13f},3.47f,.74f,V(41,49,46),5);
    l.cube({width+.12f,5.29f,.13f},{.14f,.19f,4.26f},wall*.83f);
    l.cube({width+.09f,4.19f,1.07f},{.14f,.19f,3.59f},wall*.76f);

    l.cube({-.28f,4.46f,3.17f},{.28f,.38f,.55f},stone*.89f);
    l.beam({-.04f,6.39f,.22f},{-.04f,6.39f,4.95f},.043f,iron);
    l.cube({-.09f,height,-.07f},{width+.16f,.085f,depth+.12f},wall*.94f);
    l.cube({-.02f,height+.09f,.04f},{width-.21f,.041f,depth-.13f},V(73,78,76));
    l.cube({5.72f,height+.13f,.72f},{1.65f,.21f,.87f},V(119,124,117));
    l.cube({.93f,height+.13f,.53f},{.61f,.22f,.91f},V(102,108,107));
    // Two clumsy guard rails on the flat roof with braces, small tanks,
    // conduit and an angled post. These break the skyline near the end.
    for(int i=0;i<9;++i){
        V q(.14f+i*.443f,height+.12f,.17f);
        l.pole(q,q+Y*.391f,.022f,iron*1.31f);
        if(i<8)l.beam(q+Y*.391f,q+V(.443f,.391f,0),.019f,stone*.83f);
        if(i%3==0)l.beam(q+Z*.21f,q+Y*.31f,.027f,stone);
    }
    for(float x:{.22f,1.83f,2.77f,3.67f}){
        V a(x,height+.52f,.14f);
        l.beam(a,a+Z*1.33f,.024f,stone*.84f);
        l.pole(a+Z*1.3f-Y*.40f,a+Z*1.3f,.021f,iron);
    }
    l.cube({.84f,height+.17f,.39f},{1.6f,.09f,.046f},V(72,71,66));
    l.cube({2.71f,height+.13f,.31f},{.63f,.16f,.96f},stone*.89f);
    l.cube({3.24f,height+.13f,.43f},{.24f,.32f,.76f},iron*1.4f);
    l.bend({2.31f,height+.13f,.31f},{2.45f,height+.35f,.31f},{2.74f,height+.19f,.31f},.04f,iron*.84f);
    l.cube({5.91f,height+.34f,.84f},{1.29f,.044f,.31f},stone*.85f);
    l.antenna({2.17f,height+.1f,2.67f},.57f,false);
    l.cube({-.31f,9.11f,.24f},{.38f,.11f,5.31f},V(63,65,63));
    l.beam({-.36f,9.24f,.14f},{-.36f,9.24f,5.49f},.16f,stone*.94f);
    l.cube({-.49f,7.31f,4.48f},{.53f,2.1f,.17f},wall*1.11f);
    l.cube({-.39f,6.08f,4.71f},{.44f,3.37f,.74f},wall*1.07f);
    l.cube({-.71f,9.36f,2.22f},{.79f,.146f,3.63f},stone*.91f);
    l.cube({-.68f,9.23f,2.32f},{.75f,.128f,3.39f},iron*.77f);
    l.beam({-.71f,9.48f,2.23f},{-.71f,9.48f,5.62f},.054f,stone*1.24f);
    for(auto& n:l.m.vertices){
        float y=n.p.y;
        n.p.x+=.032f*(y-8.6f);
        n.p.y+=.052f*(8-y)+.093f*smooth(7.2f,9.5f,y);
        float side=smooth(2.3f,-.1f,n.p.x)*smooth(0.25f,5.13f,n.p.z);
        n.p.y-=side*.69f*smooth(6.2f,9.44f,y);
        float end=smooth(6.5f,8.51f,n.p.x)*smooth(.3f,5.05f,n.p.z);
        n.p.y+=.061f*smooth(5.8f,8.37f,n.p.x)*smooth(5.3f,8.91f,y);
        n.p.y+=.043f*(3.92f-n.p.x)*smooth(7.01f,9.49f,y);
        n.p.y-=end*.32f*smooth(7.41f,9.58f,y);
    }
    l.move({0,0,0},{59.83f,0,10.07f},{1,1,1},.049f);
    l.x=64.1f;l.z=10.24f;
}
