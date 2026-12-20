#pragma once
// A second ridge stands well beyond the tiled houses. Survey positions are
// measured at the roof crown, or at the top rail for the flat terraces.
// Details are sized in the same local coordinates as their host building.
void crown(V origin,float width,float depth,float yaw,int bays,int roof,int rail,
           V render,V tile,U seed,float storey=1.39f){
    RNG r(seed);
    auto& l=lot(origin.x,origin.z,13);
    V wall=render,frame=render*.44f,coping=render*1.18f;
    V sill=V(16,18,19),shade=V(13,16,17);
    const float rise=roof==3?.69f:r(.148f,.229f)*width;
    const int count=origin.z<48?3:2;
    float h=count*storey;
    l.cube({0,0,0},{width,h,depth},wall,.63f);
    auto face=[&](V p,V u,V v,V lower,V upper){
        l.m.shade(p,p+u,p+u+v,p+v,lower,lower*.89f,upper,upper*1.06f);
    };
    auto railings=[&](V p,float span,float high,int num,float top){
        l.beam(p+Y*high,p+Y*high+X*span,.056f,sill);
        l.beam(p+Y*(high+.033f),p+Y*(high+.033f)+X*span,.019f,coping*top);
        l.beam(p+Y*.125f,p+Y*.125f+X*span,.038f,sill);
        for(int k=0;k<=num;k++){
            V q=p+X*(k*span/num);
            l.beam(q,q+Y*high,k%4?.024f:.055f,k%4?sill*.74f:sill);
        }
    };
    auto sash=[&](V o,V along,V normal,float span,float high,int panes,bool blinds){
        V a=o+normal*.022f;
        face(a,along*span,Y*high,sill,shade);
        V ambient=r.chance(.32f)?V(68,74,72):V(37,44,43);
        for(int j=0;j<panes;j++){
            float w=span/panes;
            V p=a+along*(.031f+w*j)+normal*.025f+Y*.037f;
            V q=ambient*r(.55f,1.27f);
            if(blinds&&j==panes-1)q=wall*.87f;
            V u=along*(w-.07f),v=Y*(high-.081f);
            face(p,u,v,q*.8f,q*.41f);
            for(int i=1;i<=4;i++)l.m.vertices[l.m.vertices.size()-i].finish=normal.z<0?-1.f:-2.f;
            if(r.chance(.58f)){
                V a0=p+normal*.016f;
                face(a0,u*r(.11f,.53f),v,q*.91f,q*1.23f);
            }
            if(blinds)for(float y=.082f;y<high-.075f;y+=.128f)
                face(p+Y*y+normal*.027f,u,Y*.028f,frame,sill);
        }
        V lip=o+normal*.078f-Y*.019f;
        l.beam(lip,lip+along*span,.049f,coping);
        l.beam(lip+Y*high,lip+Y*high+along*span,.056f,sill);
        l.beam(lip+Y*(high+.051f),lip+Y*(high+.051f)+along*span,.038f,coping);
    };
    float pitch=width/bays;
    for(int k=0;k<count;k++){
        V line=Y*(storey*k);
        float projection=rail==0?.22f:rail==1?.36f:.47f;
        V curb=line-Z*projection-X*.031f;
        l.cube(curb,{width+.062f,.084f,projection+.047f},wall*.84f);
        l.beam(curb+Y*.054f,curb+Y*.054f+X*(width+.062f),.035f,coping);
        l.beam(curb-Y*.036f,curb-Y*.036f+X*(width+.062f),.054f,shade);
        for(int j=0;j<bays;j++){
            float w=r(.61f,.81f)*pitch;
            V bay=line+X*(j*pitch);
            V frameOrigin=bay+X*((pitch-w)*.48f)+Y*(storey*.16f);
            sash(frameOrigin,X,-Z,w,.67f*storey,w>1.49f?3:2,r.chance(.21f));
            V edge=curb+X*(j*pitch+.019f)+Y*.084f;
            if(rail==2){
                l.cube(edge,{pitch-.015f,.24f,.09f},wall*.76f);
                l.beam(edge+Y*.25f,edge+Y*.25f+X*(pitch-.015f),.033f,coping);
            }
            if(rail){
                int posts=max(4,int(pitch/.112f));
                railings(edge,pitch,.41f,posts,1);
                if(j==0||r.chance(.44f)){
                    l.cube(edge,{.049f,storey-.119f,projection+.06f},frame);
                    l.beam(edge,edge+Y*(storey-.119f),.025f,coping);
                }
                if(r.chance(.29f)){
                    V towel=edge+X*.17f+Y*.037f-Z*.045f;
                    V fabric=r.chance(.41f)?V(113,112,102):V(49,61,65);
                    face(towel,X*r(.19f,.57f),Y*.373f,fabric*.68f,fabric);
                }
            }
            if(r.chance(.37f)){
                V p=bay+V(pitch-.49f,.092f,-projection+.031f);
                l.cube(p,{.37f,.29f,.23f},render*1.22f);
                for(int row=0;row<3;row++)
                    face(p+V(.044f,.037f+.072f*row,-.009f),X*.169f,Y*.047f,frame,sill);
                l.beam(p+X*.32f+Y*.17f,p+X*.44f+Y*.21f,.034f,sill);
            }
            if(r.chance(.27f)){
                V q=frameOrigin+Y*(storey*.74f)-Z*.19f-X*.037f;
                l.cube(q,{w+.079f,.06f,.22f},wall*.66f);
                l.beam(q+Y*.039f,q+Y*.039f+X*(w+.079f),.034f,coping);
            }
        }
        for(int side:{-1,1}){
            V q=line+X*(side==-1?0:width);
            V n=X*float(side);
            sash(q+V(0,.29f,.38f),Z,n,.32f*depth,.59f*storey,2,r.chance(.42f));
            sash(q+V(0,.42f,.54f*depth),Z,n,.24f*depth,.49f*storey,2,false);
            l.beam(q+n*.031f,q+n*.031f+Z*depth,.048f,frame);
        }
    }
    V base=Y*h;
    V corner=base-Z*.48f-X*.19f;
    l.cube(corner-Y*.057f,{width+.38f,.096f,depth+.49f},render*.74f);
    l.beam(corner+Y*.031f,corner+Y*.031f+X*(width+.38f),.044f,coping);
    l.beam(corner-Y*.061f,corner-Y*.061f+X*(width+.38f),.067f,shade);
    if(roof==3){
        V foot=corner+V(.039f,.062f,.059f);
        railings(foot,width+.29f,.62f,max(10,int(width/.37f)),.61f);
        for(int i:{0,1})for(float y:{.16f,.39f,.62f}){
            V q=foot+V((width+.29f)*i,y,0);
            l.beam(q,q+Z*(depth+.16f),.044f,sill);
        }
        for(float y:{.16f,.38f,.62f}){
            V q=foot+Z*(depth+.16f)+Y*y;
            l.beam(q,q+X*(width+.29f),.041f,shade);
        }
        V deck=base+V(width*.08f,.071f,.56f);
        l.cube(deck,{width*.35f,.37f,depth*.39f},wall*.68f);
        l.cube(deck+V(-.041f,.36f,-.029f),{width*.35f+.08f,.043f,depth*.39f+.06f},coping);
        l.cube(deck+V(.11f,.064f,-.058f),{width*.27f,.21f,.033f},shade);
        for(int j=0;j<3;j++){
            V box=base+V(width*.51f+j*width*.11f,.04f,.25f);
            l.cube(box,{width*.089f,.23f,.32f},wall*.96f);
            l.cube(box+V(.051f,.041f,-.024f),{width*.061f,.15f,.03f},sill);
        }
    }else{
        l.roof(base+V(0,.044f,-.18f),width,depth+.11f,rise,tile,roof);
        if(roof==0){
            V left=base+V(-.18f,.074f,-.41f),right=left+X*(width+.36f);
            V gable=(left+right)*.5f+Y*(rise-.121f);
            l.m.tri(left,right,gable,render*.92f);
            l.beam(left,gable,.061f,tile*.71f);
            l.beam(right,gable,.061f,tile*.71f);
            V vent=base+V(width*.42f,rise*.23f,-.426f);
            l.cube(vent,{width*.16f,rise*.26f,.025f},frame*.71f);
            for(int j=0;j<3;j++){
                V p=vent+Y*(.044f+j*.054f)-Z*.023f;
                l.beam(p,p+X*(width*.16f),.026f,coping);
            }
        }
        if(r.chance(.49f)){
            V flue=base+V(width*.76f,rise*.71f,depth*.51f);
            l.cube(flue,{.171f,.33f,.21f},render*.78f);
            l.cube(flue+V(-.027f,.31f,-.024f),{.225f,.061f,.26f},shade);
        }
    }
    l.pipe(V(.057f,.073f,-.103f),h-.14f,render*.58f);
    l.pipe(V(width-.079f,.11f,-.109f),h-.16f,render*.47f);
    l.move(V(width*.5f,h+rise,-.12f),origin,V(1.f),yaw);
    l.x=origin.x;l.z=origin.z;
}

// Both far clusters and the service terrace below them are visible
// simultaneously. Their horizontal separation changes with the camera.
void crestLine(){
    // Double ridge low behind the blue annex.
    crown({-11.51f,8.78f,126.34f},7.94f,5.32f,-.173f,3,0,1,
        {54,58,62},{14,19,23},3235,1.76f);
    crown({-4.16f,8.43f,127.33f},5.36f,5.73f,.26f,2,0,0,
        {48,51,50},{13,18,21},3244,1.92f);
    crown({-17.08f,7.74f,109.38f},7.74f,6.78f,.059f,3,1,2,
        {57,58,56},{23,28,29},165,1.75f);
    crown({2.18f,7.81f,117.44f},6.29f,5.79f,.21f,3,2,1,
        {49,52,52},{23,24,23},869,1.97f);
    crown({-6.06f,7.66f,86.13f},6.74f,5.89f,-.092f,3,1,1,
        {53,53,51},{22,26,27},17,1.94f);
    crown({-2.16f,7.52f,76.53f},4.99f,4.64f,.17f,2,2,0,
        {69,69,61},{38,41,38},291);
    crown({5.17f,7.29f,68.73f},5.14f,3.26f,-.27f,2,1,2,
        {59,59,57},{23,25,25},74);
    crown({8.69f,8.01f,71.16f},5.77f,3.76f,.19f,3,3,1,
        {63,61,58},{18,22,22},991);
    crown({11.22f,7.26f,60.88f},4.47f,4.54f,.23f,2,2,1,
        {84,74,65},{47,44,38},546);
    crown({14.38f,7.23f,62.17f},3.77f,3.84f,-.24f,2,0,2,
        {89,76,70},{39,34,33},261);
    crown({17.72f,6.91f,53.04f},4.82f,4.24f,-.042f,2,1,2,
        {92,84,76},{33,33,31},23);
    // Projecting corner buildings above the lower gables.
    crown({-13.97f,7.83f,47.04f},4.27f,3.61f,.16f,2,0,1,
        {83,81,72},{36,38,37},333);
    crown({-9.49f,7.46f,46.51f},4.16f,3.74f,.027f,2,1,1,
        {86,81,71},{49,46,39},58);
    crown({-4.91f,7.69f,77.96f},5.93f,4.13f,.31f,3,0,2,
        {61,63,64},{24,24,25},36);
    crown({-7.22f,7.61f,53.81f},4.68f,4.01f,-.27f,2,2,2,
        {92,81,72},{51,44,41},973);
    crown({-1.33f,7.01f,47.44f},5.81f,3.08f,-.14f,2,2,1,
        {81,81,72},{36,36,33},167);
    crown({6.37f,6.98f,46.53f},4.68f,3.61f,.12f,2,3,2,
        {76,77,73},{41,43,38},625);
    crown({11.96f,6.81f,42.98f},4.72f,3.62f,-.17f,2,0,0,
        {91,81,77},{44,39,35},18);
    // The lower hill becomes visible in the first gap to the right,
    // then disappears altogether as the concrete pier obscures it.
    crown({37.31f,6.68f,83.33f},6.77f,5.44f,-.26f,3,1,2,
        {59,54,51},{18,22,21},76);
    crown({44.71f,6.85f,96.44f},7.31f,5.31f,.014f,3,2,0,
        {52,56,51},{13,21,22},78,1.7f);
    crown({51.36f,7.42f,95.97f},6.43f,6.38f,.26f,2,0,1,
        {66,57,51},{56,39,32},535,1.73f);
    crown({47.66f,6.68f,79.31f},6.38f,4.68f,-.23f,2,2,1,
        {59,56,54},{24,27,26},141);
    crown({54.11f,6.86f,81.9f},7.11f,5.51f,.17f,3,2,0,
        {66,61,54},{24,28,28},361);
    crown({60.21f,6.29f,86.16f},5.72f,4.98f,.16f,3,1,1,
        {57,55,50},{16,24,25},61);
    crown({42.14f,6.96f,62.42f},6.18f,5.44f,-.066f,2,2,2,
        {69,59,52},{33,27,29},850);
    crown({38.19f,6.69f,61.19f},4.29f,3.54f,.24f,2,1,0,
        {77,71,65},{34,35,37},219);
    // Rust-colored row and the little lift shaft beside the street opening.
    crown({44.46f,8.03f,32.75f},2.33f,2.36f,-.26f,2,0,2,
        {106,98,94},{59,54,58},933,1.01f);
    crown({45.75f,8.12f,33.66f},2.51f,2.61f,.27f,1,0,1,
        {114,101,96},{65,57,54},43,1.16f);
    crown({46.97f,7.87f,36.93f},3.08f,3.29f,.34f,2,2,1,
        {117,99,88},{68,57,55},182,1.14f);
    {
        auto& l=lot(46.92f,36.36f);
        V a(46.73f,7.46f,36.51f);
        l.cube(a,{.39f,.78f,.51f},V(81,71,66));
        l.cube(a+V(.061f,.54f,-.018f),{.27f,.133f,.019f},V(23,26,27));
        l.cube(a+V(-.067f,.74f,-.046f),{.52f,.063f,.61f},V(46,44,41));
        l.beam(a+V(.19f,.728f,.26f),a+V(.187f,.91f,.27f),.049f,V(41,39,35));
    }
    crown({49.73f,7.69f,35.86f},3.32f,3.11f,-.37f,2,2,0,
        {112,102,91},{49,48,47},174,1.27f);
    crown({52.33f,7.76f,39.04f},3.42f,3.72f,.144f,2,0,2,
        {109,108,98},{54,51,49},97,1.27f);
    crown({58.11f,7.11f,42.73f},4.51f,4.05f,-.26f,2,2,1,
        {104,102,96},{41,44,42},89);
    crown({67.38f,6.98f,44.63f},4.11f,4.04f,.27f,2,0,1,
        {98,97,93},{43,43,42},388);
    crown({74.17f,7.06f,43.37f},3.94f,3.78f,.17f,2,2,1,
        {97,98,89},{46,46,43},913);
}
