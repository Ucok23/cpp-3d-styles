#pragma once
// Near properties built from the measured corners of the street. These are
// separate from the procedural fill lots on the slope behind the railway.
void gableHouse(){
    auto& l=lot(.73f,13.92f);
    V p(-1.71f,0,14.05f),cream(119,111,100),roof(49,58,57);
    float width=5.51f;
    l.cube(p,{width,6.23f,5.43f},cream,.51f);
    V a=p+V(-.23f,6.23f,-.29f),b=p+V(width+.31f,6.23f,-.34f);
    V ridge(.71f,7.41f,13.69f),back=Z*6.16f;
    l.m.tri(a+Z*.23f,b+Z*.23f,ridge+Z*.23f,cream*.83f);
    l.slope(a,a+back,ridge+back,ridge,roof*.69f);
    l.slope(b,b+back,ridge+back,ridge,roof*.92f);
    for(int k=0;k<3;++k){
        V q=b-Y*(.056f*k)+X*.047f;
        l.beam(q,q+back,.064f,V(26,31,31)*(k==0?2.6f:1.f));
    }
    for(float z=.11f;z<5.95f;z+=.22f){
        V q=b+Z*z+X*.082f-Y*.038f;
        l.beam(q,q+Z*.121f,.032f,V(33,41,42));
    }
    l.beam(b+Y*.12f+Z*1.16f,ridge+Y*.034f+Z*1.16f,.086f,{54,67,65});
    l.beam(b+Y*.091f+Z*1.12f,ridge+Y*.012f+Z*1.12f,.034f,{31,39,42});
    for(V edge:{a,b}){
        l.beam(edge-Y*.081f,ridge-Y*.081f,.156f,{28,28,29});
        l.beam(edge-Z*.053f,ridge-Z*.053f,.052f,{64,78,73});
    }
    // The narrow louvred loft vent projects forward of the pitched top wall.
    V vent(.51f,6.51f,13.63f);
    l.cube(vent,{.5f,.61f,.43f},V(97,101,92));
    l.cube(vent+V(.054f,.083f,-.024f),{.39f,.41f,.14f},V(47,58,57));
    for(int i=0;i<5;++i)l.cube(vent+V(.063f,.11f+.077f*i,-.052f),{.38f,.018f,.05f},V(75,85,86));
    l.cube(vent+V(-.06f,-.044f,-.080f),{.63f,.055f,.44f},V(114,124,121));
    l.cube(vent+V(-.03f,.58f,-.076f),{.58f,.039f,.33f},V(99,105,107));
    l.cube({-.14f,6.14f,13.86f},{.22f,.39f,.19f},V(72,70,59));
    l.beam({-.12f,6.15f,13.85f},{.24f,6.15f,13.85f},.061f,V(137,124,93));
    l.pipe(p+V(.059f,0,-.13f),6.23f,{89,82,74});
    l.pipe(p+V(width-.086f,0,-.11f),6.07f,{68,64,58});
    l.cube(p+V(width-.08f,4.05f,3.71f),{.19f,1.19f,.091f},V(33,33,26));
    l.cube(p+V(width+.057f,5.18f,.04f),{.099f,.067f,4.25f},V(65,61,50));
    l.cube(p+V(width-.02f,5.27f,.09f),{.19f,.038f,4.28f},V(109,101,87));
    l.cube(p+V(.03f,5.6f,-.09f),{width-.06f,.103f,.17f},V(58,61,55));
    l.cube(p+V(.04f,5.65f,-.29f),{width-.07f,.066f,.37f},V(82,88,86));
    l.cube(p+V(.05f,5.44f,-.21f),{width-.15f,.112f,.25f},V(33,34,33));
    l.window(p+V(.52f,4.72f,0),.71f,.62f,false,1,4);
    l.window(p+V(2.59f,4.29f,0),1.72f,.95f,false,2,0);
    l.aircon(p+V(3.78f,3.25f,-.36f));
    for(int s:{0,1})l.window(p+V(width*s,4.3f,1.43f),1.33f,.76f,true,s?2:-2,3);
    // Front portico is narrow, with a deep right-hand return. Its roof falls
    // away from the tracks behind the upper-storey louvres.
    for(auto& n:l.m.vertices){
        auto& q=n.p;
        float dz=q.z-13.82f;
        float side=q.x-.70f;
        q.x=.7f+side*mix(1.f,side>0?.388f:.66f,smooth(.3f,1.65f,abs(side)))+.451f*dz;
        q.y-=.10f+.158f*max(0.f,dz);
        float crest=smooth(5.745f,6.055f,q.y+.16f*dz);
        q.y+=smooth(.51f,2.7f,side)*crest*(.683f-.179f*max(0.f,dz));
        q.y+=.034f*crest;
        q.y+=crest*smooth(-.43f,-2.f,side)*.493f;
        q.z+=side*.196f+.19f-.226f*max(0.f,dz);
    }
    l.pipe({.05f,.01f,13.69f},6.27f,{73,68,58});
    l.beam({-.95f,5.89f,13.47f},{1.65f,5.76f,14.07f},.053f,V(128,133,130));
    l.beam({-.94f,5.83f,13.44f},{1.66f,5.70f,14.04f},.071f,V(44,43,42));
    l.beam({-.92f,5.79f,13.43f},{1.65f,5.66f,14.03f},.033f,V(79,83,80));
    l.cube({.32f,6.41f,13.53f},{.585f,.041f,.27f},V(125,116,97));
    l.cube({.37f,6.45f,13.579f},{.484f,.031f,.21f},V(44,43,39));
    l.beam({-.16f,6.07f,13.54f},{.17f,6.08f,13.63f},.068f,{128,122,108});
    l.beam({.15f,6.83f,13.66f},{.15f,6.05f,13.54f},.067f,{69,65,54});
    l.bush({2.18f,4.98f,12.57f},{1.15f,1.02f,1.19f},V(16,22,13),63);
    l.bush({1.24f,4.31f,12.25f},{.92f,.89f,.94f},V(19,27,16),33);
    l.bush({1.84f,3.84f,12.69f},{1.45f,1.19f,1.31f},V(21,29,16),41);
    l.beam({1.79f,0,12.81f},{1.8f,5.65f,12.81f},.22f,{24,20,14});
    l.bush({5.96f,4.98f,12.42f},{1.11f,1.06f,1.21f},V(40,51,24),68);
    l.bush({5.94f,4.41f,12.43f},{1.22f,1.04f,1.11f},V(28,35,16),45);
    l.bush({5.95f,3.58f,12.52f},{.89f,.78f,.91f},V(23,30,14),34);
    l.beam({5.91f,0,12.38f},{5.97f,5.6f,12.42f},.27f,{25,19,14});
    l.cube({3.46f,0,11.47f},{1.73f,4.73f,1.42f},V(83,85,77));
    l.cube({3.43f,4.01f,11.41f},{.711f,.69f,.16f},V(34,38,39));
    l.cube({3.94f,4.11f,11.42f},{.82f,.47f,.17f},V(131,133,117));
    l.cube({3.46f,4.66f,11.30f},{1.78f,.08f,1.41f},V(27,31,29));
    l.cube({3.41f,4.81f,11.21f},{1.89f,.08f,1.74f},V(74,88,103));
    for(int i=0;i<8;++i)l.beam({3.41f,4.89f,11.28f+i*.19f},{5.31f,4.89f,11.28f+i*.19f},.02f,V(47,58,70));
    l.cube({2.55f,0,12.71f},{3.15f,3.65f,1.22f},V(57,65,63));
    l.cube({2.37f,3.66f,12.56f},{3.44f,.09f,1.51f},V(55,77,94));
    l.cube({2.35f,3.63f,12.49f},{3.5f,.08f,.11f},V(29,38,41));
    l.cube({2.35f,3.58f,12.5f},{3.5f,.048f,.11f},V(12,15,17));
    l.cube({2.58f,3.17f,12.58f},{1.36f,.37f,.18f},V(109,121,116));
    for(float x=-1;x<7;x+=.86f)l.beam({x,0,10.52f},{x,4.3f,10.52f},.074f,{51,58,52});
    l.cube({-1,0,10.5f},{8.61f,4.19f,.24f},V(58,67,64));
    l.cube({-1.1f,4.19f,10.38f},{8.71f,.08f,.42f},V(91,97,93));
    // The pitched galvanized awning rushes through the lower left of the first view.
    V k(-5.97f,5.10f,8.41f);
    l.cube(k-V(0,4.98f,0),{3.27f,5.18f,2.43f},V(59,64,62));
    l.slope(k+V(-1.f,.7f,-.27f),k+V(3.42f,.7f,-.27f),k+V(3.42f,.42f,2.61f),k+V(-1.f,.42f,2.61f),V(88,94,95),false);
    l.cube(k+V(1.63f,.59f,.24f),{1.58f,.11f,1.12f},V(85,89,87));
    l.cube(k+V(1.47f,.48f,.28f),{1.64f,.18f,2.03f},V(77,79,77));
    l.cube(k+V(1.83f,-.34f,-.75f),{.15f,1.02f,1.03f},V(35,39,41));
    l.slope(k+V(-1.16f,-.1f,-1.04f),k+V(1.71f,-.06f,-.99f),
            k+V(2.03f,.68f,.48f),k+V(-1.03f,.69f,.51f),V(99,104,104),false);
    l.cube(k+V(.18f,.22f,.09f),{3.35f,.42f,1.09f},V(68,78,76));
    l.cube(k+V(2.1f,-1.03f,-.38f),{.36f,1.52f,.43f},V(18,23,23));
    l.beam(k+V(2.35f,-1.19f,-.41f),k+V(3.08f,.58f,-.38f),.087f,{34,39,39});
    l.cube(k+V(2.84f,-1.11f,-.41f),{.49f,1.59f,.43f},V(74,79,79));
}
void blueAnnex(){
    auto& l=lot(11.72f,10.48f);
    V o(10.16f,0,9.34f),tint(115,117,107),cap(111,125,126),steel(58,64,61);
    float h=6.45f;
    l.cube(o,{3.57f,h,5.17f},tint,.87f);
    // The masonry of the stairwell is continuous around the little semi-
    // detached room, interrupted by a single recessed sash and an open hopper.
    l.cube(o+V(.39f,0,-.84f),{1.63f,6.54f,.89f},V(98,104,96),.78f);
    V sash=o+V(.98f,5.811f,-.87f);
    l.cube(sash,{.67f,.62f,.074f},V(80,85,76));
    l.cube(sash+V(.025f,.12f,-.037f),{.59f,.44f,.043f},V(24,34,29));
    l.cube(sash+V(.015f,.014f,-.062f),{.63f,.116f,.073f},V(67,71,61));
    l.cube(sash+V(.023f,.34f,-.09f),{.61f,.026f,.04f},V(45,50,46));
    l.cube(sash+V(-.025f,-.03f,-.063f),{.71f,.022f,.092f},V(40,47,40));
    l.cube(sash+V(-.063f,.592f,-.085f),{.79f,.031f,.09f},V(43,48,42));
    l.cube(sash+V(-.061f,.623f,-.08f),{.75f,.031f,.12f},V(119,127,113));
    l.cube(sash+V(-.074f,.79f,-.088f),{1.19f,.065f,.08f},V(128,129,122));
    l.window(o+V(.78f,4.11f,-.86f),.66f,.63f,false,1,0);
    l.cube(o+V(.39f,5.54f,-.86f),{1.68f,.014f,.028f},V(66,72,66));
    l.cube(o+V(.38f,4.99f,-.88f),{1.7f,.52f,.054f},V(69,80,78));
    l.cube(o+V(-.02f,4.65f,-.08f),{.43f,1.53f,.09f},V(96,104,99));
    l.pipe(o+V(.21f,0,-.13f),6.51f,tint);
    // A long, pale west return catches light from the sky over the tracks.
    l.cube(o+V(-.046f,.15f,.03f),{.057f,6.23f,5.11f},V(148,151,146));
    l.window(o+V(-.05f,5.51f,1.18f),1.27f,.57f,true,-1,2);
    l.window(o+V(-.05f,5.50f,3.13f),1.19f,.61f,true,-1,3);
    for(int i=0;i<2;++i){
        V a=o+V(-.077f,5.41f,1.08f+1.98f*i);
        l.cube(a,{.09f,.053f,1.44f},V(110,111,101));
        l.cube(a+V(-.071f,.78f,0),{.17f,.058f,1.44f},V(116,118,110));
        l.cube(a+V(-.032f,.82f,-.03f),{.11f,.028f,1.54f},V(76,84,78));
    }
    l.pipe(o+V(-.18f,0,4.68f),6.4f,{112,126,118});
    l.cube(o+V(-.17f,4.81f,.08f),{.21f,.13f,5.03f},V(123,122,111));
    l.window(o+V(3.57f,4.12f,2.36f),1.53f,.72f,true,2,0);
    l.cube(o+V(-.071f,h,-.06f),{3.69f,.036f,5.26f},V(92,97,94));
    l.cube(o+V(.06f,h+.035f,.06f),{3.45f,.006f,4.91f},V(97,99,91));
    for(int k=0;k<2;k++){
        l.cube(o+V(-.011f+3.51f*k,h,0),{.076f,.17f,5.14f},V(74,86,89));
        l.cube(o+V(-.03f+3.51f*k,h+.17f,.0f),{.11f,.038f,5.26f},V(115,126,124));
        l.beam(o+V(-.04f+3.51f*k,h+.14f,.01f),o+V(-.04f+3.51f*k,h+.14f,5.24f),.041f,V(46,53,50));
    }
    l.cube(o+V(-.021f,h+.12f,5.01f),{3.59f,.131f,.16f},V(65,72,72));
    l.beam(o+V(.091f,h+.12f,4.57f),o+V(3.44f,h+.12f,4.57f),.04f,V(43,53,54));
    l.beam(o+V(.19f,h+.165f,4.73f),o+V(3.44f,h+.165f,4.73f),.04f,V(83,91,90));
    for(int i=0;i<3;i++){
        V p=o+V(.21f+.33f*i,h+.073f,.71f);
        l.cube(p,{.09f,.17f,1.11f},V(69,75,74));
        l.cube(p+V(.013f,.16f,.01f),{.064f,.042f,1.23f},cap);
        l.beam(p+Y*.172f,p+Y*.19f-Z*.71f,.032f,V(129,129,122));
    }
    // The folded standing seams cast a sliver of blue shade on each course.
    auto deck=[&](V p,float w,float d,float rise,V col,int folds){
        V a=p,b=p+X*w,c=b+Z*d+Y*rise,e=a+Z*d+Y*rise;
        l.m.shade(a,b,c,e,col*.76f,col,col*.92f,col*.86f);
        l.beam(a,b,.047f,cap); l.beam(a,e,.039f,cap); l.beam(b,c,.035f,cap);
        l.beam(a-Y*.039f,b-Y*.039f,.033f,V(29,41,48));
        l.beam(a-Y*.078f,b-Y*.078f,.046f,V(119,121,110));
        l.beam(e,c,.042f,V(56,73,79));
        for(int k=0;k<folds;++k){
            float u=(k+.53f)/folds;
            V left=mix(a,e,u),right=mix(b,c,u);
            l.beam(left,right,.022f,col*.78f);
            l.beam(left+Y*.011f,right+Y*.011f,.012f,col*l.rng(1.11f,1.29f));
        }
    };
    deck({10.97f,6.626f,8.71f},2.57f,1.35f,.129f,{94,106,111},16);
    l.cube({10.95f,6.33f,8.69f},{2.63f,.247f,1.11f},V(104,109,100));
    l.cube({10.93f,6.5f,8.58f},{2.68f,.036f,.16f},V(74,82,77));
    l.cube({13.16f,5.54f,8.55f},{.45f,.73f,.92f},V(91,88,71));
    l.pipe({13.66f,0,8.62f},6.54f,tint*.91f);
    l.cube({13.28f,5.62f,8.52f},{.197f,.61f,.062f},V(52,51,39));
    // The lower metal awning on the front bay is independent of the
    // rear pane. Its true depth is only a metre. A badly recessed fascia
    // causes the shadowed crease across the lower third of the corner.
    V bay(11.61f,0,5.72f);
    l.cube(bay,{1.39f,7.01f,1.21f},V(101,107,98),.86f);
    l.cube(bay+V(.087f,0,1.16f),{1.24f,6.53f,1.88f},V(115,121,110));
    l.cube(bay+V(-.011f,6.31f,-.056f),{1.41f,.713f,.066f},V(96,102,95));
    deck(bay+V(-.052f,7.09f,-.081f),1.51f,1.12f,-.023f,{87,98,106},14);
    l.cube(bay+V(-.013f,7.018f,-.105f),{1.411f,.056f,.16f},V(52,62,67));
    l.cube(bay+V(.651f,6.69f,-.101f),{.176f,.163f,.07f},V(83,87,80));
    l.cube(bay+V(.671f,6.73f,-.119f),{.137f,.083f,.043f},V(68,77,72));
    l.cube(bay+V(.681f,6.82f,-.136f),{.125f,.029f,.079f},V(54,68,61));
    l.cube(bay+V(.641f,6.65f,-.13f),{.23f,.028f,.091f},V(127,130,116));
    l.cube(bay+V(-.018f,0,-.067f),{1.43f,6.622f,.078f},V(62,68,64));
    l.cube(bay+V(.164f,6.22f,-.106f),{.352f,.233f,.047f},V(38,48,48));
    l.cube(bay+V(.138f,6.45f,-.112f),{.392f,.02f,.06f},V(48,55,50));
    l.cube(bay+V(.147f,6.472f,-.123f),{.37f,.021f,.052f},V(91,100,89));
    l.cube(bay+V(1.389f,6.31f,.024f),{.014f,.73f,1.19f},V(128,128,105));
    for(float z:{.31f,.81f}){
        V p=bay+V(1.404f,6.81f,z);
        l.cube(p,{.034f,.097f,.13f},steel);
        l.cube(p+V(.002f,.097f,-.031f),{.047f,.026f,.19f},cap*.78f);
        l.beam(p+V(.03f,.047f,.023f),p+V(.03f,.047f,.11f),.018f,V(40,50,47));
    }
    l.pipe(bay+V(1.412f,0,1.11f),6.67f,V(106,102,85));
    l.cube(o+V(.04f,6.51f,1.22f),{.923f,.125f,.51f},V(68,71,70));
    l.cube(o+V(.08f,6.635f,1.22f),{.616f,.328f,.29f},V(107,118,112));
    for(int i=0;i<8;++i)
        l.cube(o+V(.146f+.061f*i,6.69f,1.192f),{.031f,.216f,.048f},V(64,70,69));
    l.beam(o+V(.014f,h-.01f,.14f),o+V(.043f,h+.29f,.77f),.053f,cap*.8f);
    l.beam(o+V(.044f,h+.29f,.77f),o+V(.39f,h+.28f,1.31f),.036f,cap);
    l.bush({9.49f,4.32f,11.49f},{.72f,1.47f,.69f},V(49,60,39),27);
    l.bush({9.36f,5.17f,11.41f},{.41f,.74f,.39f},V(51,67,46),11);
    l.cube({9.14f,.08f,12.86f},{.96f,4.93f,1.11f},V(107,114,103));
    l.cube({9.16f,4.98f,12.76f},{1.01f,.08f,1.14f},V(130,131,115));
}
void peachHouse(){
    auto& l=lot(31.2f,24.5f);
    V paint(132,118,100),deck(53,57,54);
    V p(0,0,0);
    float w=10.32f;
    l.cube(p,{w,6.27f,5.73f},paint,.68f);
    // Shallow parapet with an open laundry rail and a flat side awning.
    l.cube({-.08f,6.18f,-.16f},{w+.15f,.09f,6.01f},V(94,89,83));
    l.beam({-.14f,6.30f,-.25f},{w+.23f,6.30f,-.25f},.119f,{57,58,53});
    l.beam({-.16f,6.36f,-.26f},{w+.21f,6.36f,-.26f},.03f,{135,137,127});
    l.beam({-.11f,6.22f,-.23f},{w+.1f,6.22f,-.23f},.072f,{38,40,37});
    l.cube({-.13f,6.29f,-.27f},{.16f,.12f,6},V(51,58,54));
    for(int j=0;j<4;j++){
        V a(.31f,6.415f+.042f*j,.38f+.083f*j);
        l.beam(a,a+X*(w-.68f),.021f,j%2?V(118,114,106):V(64,61,57));
        l.beam(a,a+Z*4.22f,.027f,j%2?deck*1.51f:deck);
    }
    for(int j=0;j<15;j++){
        V a(.33f+j*.68f,6.39f,.41f);
        l.beam(a,a+Y*.17f,.019f,iron);
    }
    for(int rail=0;rail<2;rail++){
        V a(.65f,6.34f+rail*.24f,.68f),b(w-.57f,a.y,.68f);
        l.beam(a,b,.038f,deck*1.31f);
        l.beam(a,a+Z*2.96f,.026f,deck);
    }
    for(int j=0;j<24;j++){
        V a(.63f+j*.39f,6.33f,.68f);
        l.beam(a,a+Y*.29f,j%3?.017f:.031f,deck);
    }
    // White blind beside a dark sliding window. Exposed roller box and frame.
    l.cube({1.31f,4.35f,-.03f},{1.09f,1.08f,.036f},V(45,46,42));
    l.cube({1.37f,4.39f,-.07f},{.98f,1.01f,.049f},V(126,132,120));
    l.cube({2.57f,4.28f,-.048f},{1.98f,1.17f,.065f},V(28,31,27));
    l.cube({2.66f,4.41f,-.086f},{1.32f,.96f,.067f},V(43,49,47));
    for(int j=0;j<11;++j)l.cube({2.69f+.12f*j,4.43f,-.097f},{.034f,.92f,.021f},V(43,52,52)*l.rng(.7f,1.17f));
    l.cube({4.02f,4.34f,-.09f},{.48f,1.08f,.06f},paint*.89f);
    l.beam({1.28f,5.46f,-.073f},{4.6f,5.46f,-.073f},.035f,{76,73,71});
    l.beam({2.58f,4.24f,-.071f},{4.53f,4.24f,-.071f},.068f,{47,45,42});
    l.cube({5.24f,3.19f,-.034f},{1.43f,3.03f,.06f},V(85,67,54));
    for(int i=0;i<12;++i)l.beam({5.25f,3.2f+.25f*i,-.04f},{6.66f,3.2f+.25f*i,-.04f},.012f,{67,55,42});
    l.cube({6.63f,3.83f,-.066f},{1.18f,1.61f,.084f},V(86,76,65));
    l.cube({6.69f,3.89f,-.09f},{1.03f,1.10f,.052f},V(46,43,39));
    l.cube({6.69f,3.93f,-.12f},{.97f,.42f,.054f},V(31,33,31));
    l.cube({6.708f,4.59f,-.14f},{.912f,.366f,.067f},V(67,60,50));
    l.cube({6.687f,4.41f,-.21f},{.317f,.29f,.143f},V(123,111,93));
    for(int j=0;j<6;j++){
        V q(6.731f+j*.041f,4.46f,-.229f);
        l.cube(q,{.011f,.167f,.031f},V(51,49,42));
    }
    l.beam({6.628f,4.33f,-.25f},{7.784f,4.33f,-.25f},.028f,V(42,43,38));
    l.beam({6.615f,3.784f,-.16f},{7.82f,3.784f,-.16f},.038f,deck);
    l.cube({6.72f,4.46f,-.13f},{.99f,.107f,.079f},V(92,89,73));
    l.cube({6.67f,5.27f,-.21f},{1.2f,.144f,.21f},V(75,65,54));
    l.cube({6.7f,4.98f,-.123f},{1.06f,.31f,.13f},V(117,103,84));
    l.cube({6.32f,5.43f,-.21f},{1.7f,.084f,.25f},V(92,82,73));
    l.window({8.95f,4.28f,0},.93f,.74f,false,1,5);
    l.cube({-.05f,3.f,-.21f},{w+.16f,.13f,.24f},V(114,120,111));
    l.cube({-.11f,3.15f,-.25f},{w+.21f,.052f,.27f},V(74,79,73));
    l.cube({-.11f,2.96f,-.22f},{w+.21f,.074f,.23f},V(37,40,37));
    l.pipe({.13f,0,-.11f},6.16f,{98,97,88});l.pipe({10.14f,0,-.09f},5.88f,{87,87,80});
    l.window({2.91f,.61f,0},1.33f,1.41f,false,2,1);
    l.window({4.03f,.94f,0},2.4f,1.64f,false,2,3);
    for(int k=0;k<2;k++)for(int b=0;b<2;b++)l.window({k*w,4.07f,.95f+b*2.55f},1.01f,1.13f,true,k?2:-2,3);
    l.aircon({1.68f,1.86f,-.45f});
    l.cube({-.27f,2.88f,0},{.29f,.118f,5.98f},V(101,98,93));
    l.transom({3.72f,2.78f,-.05f},2.6f,.68f,{79,68,57});
    l.cube({2.33f,2.04f,-.14f},{.71f,.55f,.13f},V(127,118,102));
    l.exhaust({2.68f,2.39f,-.15f},.097f,.06f,V(110,101,86));
    l.cube({-.14f,4.88f,-.21f},{.24f,.91f,.23f},V(116,103,90));
    l.cube({.05f,3.34f,-.073f},{.043f,2.71f,.087f},V(53,49,42));
    l.cube({-.27f,2.55f,-.48f},{.48f,.31f,.53f},V(77,72,59));
    l.cube({-.29f,2.82f,-.52f},{.52f,.06f,.56f},V(108,99,81));
    l.cube({2.141f,1.481f,-.253f},{.761f,.662f,.247f},V(122,108,87));
    l.cube({2.351f,1.79f,-.318f},{.28f,.088f,.071f},V(83,75,62));
    for(int j=0;j<9;j++){
        V q(2.27f+j*.063f,1.58f,-.27f);
        l.beam(q,q+Y*.12f,.019f,V(65,64,58));
    }
    for(int j=0;j<12;j++){
        V q(3.63f+j*.26f,2.72f,-.72f);
        l.beam(q,q-Z*.09f-Y*.092f,.041f,V(53,46,40));
        l.beam(q+Y*.19f+Z*.434f,q-.38f*Z,.023f,V(72,67,55));
    }
    l.wire({-.17f,3.17f,-.24f},{9.57f,3.11f,-.18f},.053f,.015f,V(43,39,33));
    l.beam({-.27f,4.95f,-.32f},{-.27f,5.12f,-.09f},.045f,iron);
    l.beam({-.27f,5.12f,-.09f},{.11f,5.12f,.22f},.045f,iron);
    l.move(p,{26.33f,0,24.39f},{1,1,1},.267f);
    l.x=31.2f;l.z=24.4f;
    l.hydrantPole({25.85f,0,27.2f},6.62f);
    l.cube({23.6f,0,14.73f},{9.6f,2.81f,.37f},V(63,70,65));
    l.cube({23.56f,2.81f,14.69f},{9.68f,.056f,.45f},V(91,94,87));
    l.cube({24.07f,2.81f,15.9f},{8.52f,.73f,1.11f},V(21,26,16));
    for(float x=24.3f;x<31.4f;x+=.23f){
        float k=l.rng(2.53f,3.81f);
        V a(x,k,15.58f);
        l.beam(a,a-Y*(k-2.29f),.022f,V(41,36,24));
        l.beam(a-Y*.52f,a+V(l.rng(-.37f,.57f),.07f,l.rng(-.44f,-.11f)),.018f,V(45,38,25));
    }
    for(int k=0;k<8;++k)l.bush({24.55f+1.09f*k,3.47f,16.12f},{.89f,l.rng(.36f,.54f),.78f},V(34,45,20)*l.rng(.69f,1.22f),22);
    l.bush({28.11f,3.91f,16.23f},{.87f,.51f,.73f},V(47,60,18),23);
    l.bush({29.89f,3.56f,15.22f},{.87f,.51f,.73f},V(36,47,18),23);
    l.bush({27.62f,2.58f,15.07f},{1.42f,.67f,.86f},V(32,39,19),21);
    l.bush({25.16f,2.44f,15.23f},{1.22f,.69f,.67f},V(19,29,15),26);
}
void nearSlate(){
    auto& l=lot(35.1f,13.35f);
    V slate(32,37,43);
    V a(31.26f,4.21f,13.08f),b(39.76f,4.18f,13.37f),
      c(36.84f,5.07f,16.61f),d(33.02f,5.13f,15.88f);
    l.cube({31.54f,0,13.39f},{7.88f,4.16f,6.4f},V(51,60,54));
    // Single continuous run of blue glazed clay, 45 overlapping courses.
    l.tiles(a,b,c,d,slate,45,0,true);
    l.beam(a,b,.081f,slate*.71f);
    l.beam(c,d,.099f,slate*1.12f);
    l.beam(a,d,.092f,slate*1.12f);l.beam(b,c,.092f,slate*.91f);
    l.slope(a+Z*6.3f,b+Z*6.3f,c,d,slate*.89f);
    l.tiles(a,a+Z*6.3f,d+Z*.041f,d,slate*.73f,29,0,true);
    l.tiles(b,b+Z*6.3f,c+Z*.042f,c,slate*.81f,33,0,true);
    l.beam(a,d,.079f,slate*.52f);
    l.beam(b,c,.091f,slate*.67f);
    l.beam(c,d,.078f,V(44,48,49));
    l.beam(c+Y*.081f,d+Y*.081f,.033f,V(61,63,64));
    for(float t=.06f;t<1;t+=.044f){
        V q=mix(c,d,t);
        l.beam(q+Y*.052f,q+Y*.061f-Z*.074f,.039f,slate*.92f);
    }
    l.beam(a-Y*.08f,b-Y*.08f,.13f,V(15,18,19));
    l.beam(a-Y*.21f,b-Y*.21f,.07f,V(39,41,40));
    l.window({32.24f,3.29f,13.39f},1.31f,.69f,false,2,0);
    l.window({35.71f,3.45f,13.39f},.9f,.56f,false,2,0);
    // Little pent roof set into the main slope. Its front edge projects
    // well past the gutter so that a sharp notch remains on the approach.
    V left(30.84f,4.34f,12.46f),right(34.14f,4.32f,12.58f);
    V high(32.91f,4.73f,14.93f),far(31.59f,4.667f,14.74f);
    l.tiles(left,right,high,far,slate*.88f,26,0,true);
    l.tiles(right,right+Z*1.84f,high+Z*.041f,high,slate*.71f,23,0,true);
    l.beam(left,right,.118f,slate*.4f);
    l.beam(left-Y*.113f,right-Y*.113f,.057f,slate*.71f);
    l.beam(left,far,.086f,slate*.81f);
    l.beam(right,high,.093f,slate*.91f);
    l.beam(far,high,.117f,slate*.68f);
    l.beam(high,d,.097f,slate*.66f);
    l.beam(high+Z*.07f,d+Z*.07f,.053f,slate*.81f);
    l.cube(left+V(.13f,-.65f,.12f),{3.13f,.61f,1.38f},V(68,72,60));
    l.cube(left+V(.13f,-.34f,.09f),{2.87f,.25f,.33f},V(13,15,11));
    l.beam(left-Y*.12f,right-Y*.12f,.064f,V(14,17,15));
    l.beam(left-Y*.189f,right-Y*.189f,.038f,V(63,69,62));
    // The small galvanized hatch actually overhangs the gutter. A vent
    // sits under its hinge and throws a short shadow toward the seal.
    V sh(33.51f,4.396f,12.235f),hinge(.032f,.244f,1.031f);
    l.m.shade(sh,sh+X*.477f,sh+X*.477f+hinge,sh+hinge,
        {75,78,79},{69,72,73},{53,55,59},{63,69,73});
    l.beam(sh,sh+hinge,.029f,{41,44,46});
    l.beam(sh+X*.477f,sh+X*.477f+hinge,.027f,{41,46,52});
    l.beam(sh,sh+X*.477f,.031f,{63,68,69});
    for(float t:{.17f,.38f,.61f,.87f}){
        V u=sh+hinge*.14f+X*(t*.46f)+Y*.013f;
        l.beam(u,u+hinge*.53f,.009f,{93,101,104});
    }
    V vent=sh+V(.083f,.197f,.69f);
    l.cube(vent,{.267f,.029f,.22f},V(43,45,41));
    l.cube(vent+V(.058f,.029f,.021f),{.14f,.041f,.13f},V(34,38,39));
    l.beam(a-Z*.051f,b-Z*.051f,.064f,{18,21,20});
    l.beam(a-Y*.08f+Z*.013f,b-Y*.08f+Z*.013f,.11f,{39,43,38});
    l.cube({31.29f,.05f,13.21f},{8.14f,3.84f,.18f},V(82,88,78));
    l.casing({32.28f,3.59f,13.12f},1.08f,.35f,V(21,24,23),2);
    l.casing({35.64f,3.54f,13.13f},1.18f,.34f,V(21,24,23),2);
    l.pipe({32.01f,0,13.02f},3.98f,{57,66,59});
    l.cube({31.13f,0,16.38f},{2.11f,3.62f,3.17f},V(56,63,56));
    l.transom({30.91f,3.68f,16.47f},2.64f,1.66f,{51,59,57});
    l.beam(sh+hinge,sh+hinge+X*.48f,.052f,{41,42,46});
    l.bush({40.6f,2.71f,16.37f},{1.06f,1.11f,1.04f},V(31,46,27),24);
}
