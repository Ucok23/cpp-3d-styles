#pragma once
void dormer(){
    auto& l=lot(50.2f,8.74f);
    V slate(44,45,46),lead(58,62,61),ridge(94,94,89),shadow(12,15,15);
    // This house meets the track obliquely. Opposite corners therefore cross
    // at visibly different speeds. The west eave sits closest to the camera.
    V a(47.08f,5.67f,6.98f),b(54.66f,5.45f,8.03f);
    V d(48.24f,6.51f,10.05f),c(52.26f,6.27f,11.63f);
    float low=.221f,high=.607f,rows=59;
    V u=mix(a,d,low),v=mix(b,c,low),r=mix(a,d,high),s=mix(b,c,high);
    V e=mix(u,v,.238f),f=mix(u,v,.667f),g=mix(r,s,.205f),h=mix(r,s,.717f);
    auto section=[&](V x0,V x1,V x2,V x3,float start,float end){
        l.tiles(x0,x1,x2,x3,slate,(end-start)*rows,start*rows,true);
    };
    // All four sides of the aperture continue the same tile courses.
    section(a,b,v,u,0,low);
    section(u,e,g,r,low,high);
    section(f,v,s,h,low,high);
    section(r,s,c,d,high,1);
    V rear=Z*4.41f-Y*.83f;
    l.tiles(a+rear,b+rear,c,d,slate*.76f,43);
    l.m.tri(a,a+rear,d,slate*.74f);
    l.tiles(b,b+rear,c-Z*.013f,c+Z*.013f,slate*.79f,48,0,true);
    // A second, offset hip on the lane side. It runs underneath the main
    // ridge. The capping and edge flashing belong to this shorter wing.
    V west(45.93f,5.75f,8.17f),left(46.79f,6.15f,9.60f);
    V westBack(45.77f,5.62f,11.71f),joint(47.57f,6.355f,9.91f);
    l.tiles(west,a,joint,left,slate*.95f,34,0,true);
    l.tiles(west,westBack,left+Z*.12f,left,slate*.97f,31);
    l.tiles(westBack,a+rear,joint,left,slate*.7f,25);
    l.tiles(a,a+Z*.086f,d,joint,slate*.76f,18);
    l.beam(west,a,.107f,shadow);
    l.beam(west+Y*.053f,a+Y*.053f,.049f,lead);
    l.beam(west-Y*.093f,a-Y*.093f,.062f,lead*.8f);
    l.beam(west-Y*.136f,a-Y*.136f,.071f,shadow*.76f);
    l.beam(west,left,.071f,lead*.86f);
    l.beam(left,joint,.086f,lead);
    l.beam(joint,d,.077f,shadow);
    l.beam(west,westBack,.076f,shadow);
    l.beam(west+Y*.046f,westBack+Y*.046f,.035f,lead);
    l.cube({46.04f,3.55f,8.44f},{1.75f,1.98f,3.18f},V(67,72,69));
    l.transom({45.9f,5.43f,8.38f},1.24f,.66f,{40,47,47});
    l.beam(c,b+rear,.066f,slate);
    for(int i=1;i<15;i++){
        float u=i/15.f;
        V here=mix(c,b,u),there=mix(c,b+rear,u);
        l.beam(here,there,.021f,slate*.69f);
    }
    l.cube({47.09f,.01f,7.89f},{7.33f,5.33f,4.13f},V(63,66,63));
    l.cube({47.18f,4.91f,7.34f},{2.75f,.66f,.58f},V(32,38,37));
    l.beam(a,d,.101f,ridge);l.beam(b,c,.089f,ridge*.95f);
    l.beam(c,d,.077f,lead);l.beam(c+Y*.041f,d+Y*.041f,.024f,ridge);
    for(V t:{a,b}){
        V top=t.x<50?d:c;
        float k=t.x<50?1.f:-1.f;
        l.beam(t+X*.062f*k,top+X*.062f*k,.034f,slate*.65f);
        l.beam(t+X*.093f*k,top+X*.093f*k,.024f,slate*1.45f);
    }
    l.beam(a,b,.117f,lead*.68f);
    l.beam(a-Y*.067f,b-Y*.067f,.081f,shadow);
    l.beam(a+Y*.061f,b+Y*.061f,.042f,ridge);
    for(int k=0;k<26;k++){
        V q=mix(a,b,(k+.29f)/26.f)-Z*.032f-Y*.089f;
        l.beam(q,q-Z*.13f-Y*.009f,.019f,shadow);
        if(k%3==0)l.beam(q,q+Y*.107f,.026f,ridge*.64f);
    }
    l.beam(a-Z*.105f-Y*.084f,b-Z*.105f-Y*.084f,.039f,V(69,71,69));
    l.beam(a-Z*.122f-Y*.12f,b-Z*.122f-Y*.12f,.046f,V(15,17,16));
    for(float t:{.153f,.238f,.772f,.905f}){
        V p=mix(a,b,t),q=mix(d,c,t);
        for(float v=.116f;v<.962f;v+=.078f){
            V r=mix(p,q,v)+Y*.015f;
            l.beam(r,r+X*(t<.5f?.085f:-.117f),.014f,ridge*.79f);
        }
    }
    // Open the recess in the slope and return the side cheeks to a dark surround.
    V lowGlass(g.x-.01f,e.y-.17f,g.z+.049f),rightGlass(h.x+.02f,f.y-.17f,h.z+.046f);
    l.m.quad(e,f,rightGlass,lowGlass,V(17,23,23));
    l.m.tri(e,g,lowGlass,V(25,33,32));l.m.tri(f,h,rightGlass,V(24,31,30));
    l.m.shade(lowGlass,rightGlass,h,g,shadow,shadow,lead*.65f,lead*.64f);
    l.beam(e,g,.056f,ridge*.93f);l.beam(f,h,.047f,ridge*.87f);
    l.beam(e,f,.063f,V(75,76,72));
    l.beam(e+Y*.051f,f+Y*.051f,.028f,V(23,29,29));
    l.beam(e+Y*.072f,f+Y*.072f,.019f,V(112,111,103));
    l.beam(e+Z*.24f,f+Z*.24f,.058f,V(15,20,19));
    l.beam(g,h,.038f,lead);
    l.beam(g-Y*.037f,h-Y*.037f,.036f,V(27,30,30));
    // The glazed return is parallel with the pitched ridge. Assemble the
    // joinery along a local axis and then seat it in the inclined aperture.
    size_t sashStart=l.m.vertices.size();
    float opening=rightGlass.x-lowGlass.x;
    // The stairwell has wired opal glass along three walls. The bowed
    // curtains sit a few centimetres behind the treads of that glass.
    auto clerestory=[&](V p,float w,float high,V tint,int panes){
        V rim(61,63,53);
        l.cube(p+V(-.034f,-.033f,.011f),{w+.07f,high+.064f,.021f},shadow);
        l.beam(p-Y*.026f,p+X*w-Y*.026f,.063f,shadow);
        l.beam(p+Y*high,p+X*w+Y*high,.044f,rim);
        for(float x:{0.f,w}){
            V a=p+X*x-Z*.033f;
            l.beam(a,a+Y*high,.033f,rim*.51f);
            l.beam(a+X*.014f,a+X*.014f+Y*high,.007f,rim*1.24f);
        }
        l.m.grid(58,11,[&](float u,float v){
            V q=p+X*(w*u)+Y*(v*high)-Z*.015f;
            float slit=min(min(v,1-v),min(u,1-u));
            float folds=cosf(22.4f*u+.59f*v)+.81f*cosf(57*u+.79f*v);
            float light=(.86f+.14f*u-.019f*folds)*(.54f+.46f*smooth(.012f,.127f,slit));
            light*=1-.16f*smooth(.81f,1,v);
            float join=ga((u-.496f)/.019f);
            V pigment=tint*(light*(1-(panes>1?.13f:.0f)*join));
            return Node{q,pigment,-3.f};
        });
        if(panes>1){
            V q=p+X*(w*.5f)-Z*.027f;
            l.beam(q,q+Y*high,.014f,rim);
        }
    };
    clerestory(lowGlass+V(.016f,.054f,-.071f),1.042f,.417f,V(87,127,118),2);
    clerestory(lowGlass+V(opening-.925f,.067f,-.082f),.865f,.418f,V(82,127,119),1);
    V center=lowGlass+X*(opening*.5f-.235f)-Z*.11f;
    clerestory(center+Y*.059f,.481f,.273f,V(85,123,115),1);
    l.cube(center+V(-.089f,.349f,-.129f),{.718f,.146f,.201f},V(22,26,22));
    l.cube(center+V(-.073f,.314f,-.138f),{.717f,.032f,.26f},V(74,74,67));
    l.beam(center+V(-.096f,.347f,-.247f),center+V(.619f,.347f,-.247f),.019f,V(89,93,87));
    for(int k=0;k<4;k++){
        V a=center+V(-.071f,.362f+.027f*k,-.147f);
        l.beam(a,a+X*.67f,.017f,shadow);
        l.beam(a+Y*.011f,a+Y*.011f+X*.66f,.008f,ridge*.68f);
    }
    l.beam(center+V(-.11f,.34f,-.107f),center+V(-.11f,.18f,-.093f),.037f,lead);
    l.beam(center+V(.62f,.32f,-.129f),center+V(.62f,.17f,-.083f),.028f,lead);
    for(size_t i=sashStart;i<l.m.vertices.size();++i){
        V& p=l.m.vertices[i].p;
        float along=(p.x-lowGlass.x)/opening;
        p.y+=(rightGlass.y-lowGlass.y)*along;
        p.z+=(rightGlass.z-lowGlass.z)*along;
    }
    for(float t:{.12f,.31f,.77f}){
        V p=mix(e,lowGlass,t),q=mix(f,rightGlass,t);
        l.beam(p+Y*.059f,q+Y*.059f,.041f,V(36,42,40));
        l.beam(p+Y*.088f,q+Y*.088f,.017f,lead);
    }
    for(int k=0;k<5;k++){
        V v=mix(e,f,.032f+.213f*k)+V(0,.11f,-.02f);
        l.beam(v,v-Y*.13f,.023f,V(89,91,89));
    }
    // Strip of hatches and the small pale skylight on the west hip.
    for(int k=0;k<3;k++){
        V p=mix(a,b,.335f+.097f*k)+Y*.012f,q=p+X*.76f;
        V dy=V(0,.18f,.38f);
        l.m.shade(p,q,q+dy,p+dy,slate*.76f,slate*.68f,slate*.81f,slate*.92f);
        l.beam(p,q,.051f,shadow);l.beam(p,p+dy,.031f,lead*.87f);
        l.beam(q,q+dy,.029f,lead*.81f);
        for(int j=0;j<5;j++)l.beam(p+dy*(j*.2f),q+dy*(j*.2f),.013f,slate*.61f);
    }
    V sh(47.102f,6.062f,7.73f),x(.361f,0,.021f),dy(.059f,.148f,.227f);
    l.cube(sh+V(-.09f,-.21f,-.08f),{.58f,.13f,.51f},V(47,47,45));
    l.cube(sh+V(-.04f,-.111f,-.04f),{.45f,.061f,.41f},V(38,38,38));
    l.m.shade(sh,sh+x,sh+x+dy,sh+dy,V(132,149,164),V(138,153,169),V(116,131,143),V(125,146,161));
    l.beam(sh,sh+x,.049f,lead*.73f);l.beam(sh+dy,sh+dy+x,.031f,lead*.91f);
    l.beam(sh,sh+dy,.027f,lead);l.beam(sh+x,sh+x+dy,.028f,lead);
    l.beam(sh+X*.18f,sh+dy+X*.18f,.009f,V(109,127,129));
    l.beam(sh-Y*.08f,sh+dy-Y*.079f,.083f,V(49,53,57));
    l.beam(sh+x+dy,sh+x-Y*.111f,.042f,V(39,41,42));
    l.beam(sh+dy,sh-Y*.095f,.04f,V(43,44,45));
    l.beam(sh+x+dy,sh+dy,.057f,lead);
    l.beam(sh+dy+Z*.038f,sh+dy+Z*.71f+Y*.026f,.048f,shadow);
    l.beam(sh+x+dy+Z*.038f,sh+x+dy+Z*.61f+Y*.019f,.037f,shadow);
    l.cube({46.68f,4.7f,7.54f},{7.04f,.42f,.37f},V(61,71,64));
    // A lower return catches metal-blue light just over the passing sill.
    l.cube({46.51f,4.43f,7.12f},{7.7f,.26f,1.37f},V(63,78,78));
}
