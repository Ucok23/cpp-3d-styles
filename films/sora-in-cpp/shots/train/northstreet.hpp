#pragma once
// An alley running beneath the viaduct, with utility lines feeding each side.
// Split terraces on this side of the track sit several metres above the town.
void northStreet(){
    {
        auto& l=lot(44.f,17.31f,22);
        V curbing(73,72,69),paint(142,144,140),asphalt(35,50,55);
        V a(42.89f,3.97f,12.7f),b(45.72f,3.97f,12.7f);
        V c(45.02f,1.2f,34.8f),d(42.24f,1.2f,34.8f);
        // Downhill driveway. Both curbs, drain grates and the white fog line
        // descend with it and disappear just beyond the second wire crossing.
        l.panel(a,b,c,d,asphalt*.74f,asphalt*.83f,asphalt*.97f,asphalt);
        // The uphill lane changes from old asphalt to a patched threshold.
        // Narrow rain channels run lengthwise to an iron grating at the bend.
        for(int i=0;i<2;i++){
            float w=i==0?.117f:.88f;
            V p=mix(a,b,w)+Y*.009f,q=mix(d,c,w)+Y*.009f;
            l.beam(p,q,.064f,asphalt*.49f);
            l.beam(p+X*.043f,q+X*.043f,.019f,curbing*1.37f);
            for(int j=0;j<13;j++){
                V here=mix(p,q,j/13.f);
                l.beam(here,here+X*.113f,.025f,asphalt*.43f);
            }
        }
        V throat=mix(a,d,.197f)+Y*.019f;
        for(int i=0;i<11;i++){
            V t=throat+V(-.0021f*i,-.005f*i,.042f*i);
            l.beam(t,t+X*.81f,.031f,i%2?asphalt*.47f:curbing);
        }
        for(int wing=0;wing<2;wing++){
            V begin=wing?b:a,end=wing?c:d;
            V inset=X*(wing?-.22f:.22f);
            l.beam(begin,end,.17f,curbing*.84f);
            l.beam(begin+Y*.094f,end+Y*.094f,.042f,curbing*1.33f);
            l.beam(begin+inset+Y*.025f,end+inset+Y*.025f,.042f,paint);
            V high=Y*(wing?.43f:.82f);
            l.panel(begin,end,end+high,begin+high,curbing*.54f,curbing*.44f,curbing*.78f,curbing*.71f);
            l.beam(begin+high,end+high,.087f,curbing);
            l.beam(begin+high+Y*.083f,end+high+Y*.083f,.026f,paint);
            for(int j=0;j<10;j++){
                V p=mix(begin,end,(j+.3f)/10.f);
                l.beam(p,p+high+Y*.17f,.156f,curbing*.77f);
                l.cube(p+high-Y*.09f-V(.11f,0,.11f),{.22f,.083f,.22f},curbing*1.17f);
                if(j%3==1){
                    V o=p+inset+Y*.03f;
                    l.cube(o-X*.043f,{.16f,.053f,.34f},V(24,28,28));
                    for(int k=0;k<5;k++)l.beam(o+Y*.065f+Z*(k*.06f),o+X*.16f+Y*.065f+Z*(k*.06f),.016f,curbing);
                }
            }
        }
        for(int k=0;k<12;k++){
            float t=(k+.4f)/12;
            V p=mix(a,d,t),q=mix(b,c,t);
            l.beam(p,q,.036f,V(27,32,32));
            if(k==4||k==7||k==11)l.beam(p+Z*.042f,q+Z*.042f,.061f,paint*.79f);
        }
        for(int k=0;k<14;k++){
            V p=mix(a,d,(k+.8f)/21)-X*.35f;
            l.cube(p-Y*.4f-Z*.19f,{.296f,1.84f,1.28f},V(25,35,16));
            l.bush(p+Y*1.43f+Z*.16f,{.27f,.199f,.51f},V(28,46,19)*l.rng(.73f,1.11f),8);
        }
        l.van({43.72f,1.81f,30.1f},.09f,{78,78,75});
        // A gated drive and its opposing boundary wall. The thin bars cross
        // at different speeds because both are set at an angle to the rail.
        for(int j=0;j<7;j++){
            float d=.012f+.039f*j;
            V p=mix(a,b,d)+Y*.11f+Z*.83f;
            l.cube(p,{.071f,.93f,.086f},V(49,47,41));
            l.cube(p+Y*.93f-X*.007f,{.09f,.042f,.107f},V(114,113,97));
        }
        l.beam(a+V(.01f,.97f,.87f),a+V(.82f,.99f,.87f),.043f,V(33,36,31));
        l.cube(a+V(-.24f,.12f,.39f),{.23f,1.41f,.29f},V(87,85,73));
        l.cube(a+V(-.26f,1.53f,.36f),{.28f,.047f,.33f},V(113,109,100));
        l.cube(a+V(-.22f,1.27f,.36f),{.17f,.104f,.27f},V(38,39,37));
        for(int i=0;i<4;i++){
            V post=mix(b,c,.108f*i)+X*.053f;
            l.cube(post+V(0,.39f,0),{.28f,.53f,1.87f},V(63,58,53));
            l.beam(post+Y*.95f,post+V(-.044f,.76f,1.87f),.073f,paint*.81f);
            V mast=post+Y*.98f;
            l.pole(mast,mast+Y*.72f,.039f,V(58,55,49));
            for(int k=0;k<5;k++){
                V p=mast+Y*(.18f+.136f*k);
                l.beam(p,p+V(-.047f,-.21f,1.94f),.024f,k==4?paint:iron);
            }
        }
        l.cube({42.69f,4.51f,14.21f},{.33f,.63f,.43f},V(101,87,71));
        l.cube({42.76f,4.77f,14.13f},{.15f,.23f,.14f},iron);
        l.bend({42.84f,4.77f,14.16f},{42.79f,4.53f,14.1f},{42.88f,4.05f,14.28f},.045f,V(77,72,65));
        // Fence and a small bank of mechanical meters under the bushes.
        for(int j=0;j<11;j++){
            float u=.12f+j*.041f;
            V low=mix(a,d,u)+X*.085f,high=low+Y*l.rng(.95f,1.28f);
            l.beam(low,high,.046f,V(45,41,37));
            l.beam(low+Y*.65f,low+Y*.67f+Z*.94f,.028f,V(72,74,71));
        }
        V meter=mix(b,c,.167f)+Y*.57f-X*.24f;
        l.cube(meter,{.37f,.58f,.15f},V(91,94,85));
        for(int i=0;i<3;i++){
            V p=meter+V(.039f,.083f+.158f*i,-.033f);
            l.cube(p,{.28f,.112f,.049f},V(48,52,52));
            l.cube(p+V(.05f,.046f,-.014f),{.157f,.035f,.021f},V(94,107,108));
            l.bend(p+Y*.111f,p-X*.27f,p-X*.12f-Y*.108f,.017f,iron);
        }
        V pole(44.96f,3.08f,19.36f);
        l.pole(pole,pole+Y*2.51f,.086f,V(69,65,56));
        l.cube(pole+V(-.086f,1.68f,-.076f),{.21f,.45f,.213f},V(77,72,64));
        l.beam(pole+V(-.39f,2.31f,0),pole+V(.36f,2.31f,0),.047f,iron);
        for(int k=0;k<3;k++){
            V q=pole+V(-.21f+.19f*k,2.33f,.05f);
            l.cube(q,{.061f,.111f,.059f},V(122,113,101));
            l.wire(q+Y*.12f,{45.63f,5.76f+k*.087f,13.76f},.37f,.017f);
            l.wire(q+Y*.11f,{44.83f,5.69f+k*.121f,27.25f},.52f,.018f);
        }
        l.cube({42.41f,4.17f,14.08f},{.44f,1.14f,.31f},V(70,65,58));
        l.cube({42.36f,5.27f,14.02f},{.51f,.08f,.39f},V(93,86,81));
        l.cube({42.44f,4.86f,14.01f},{.32f,.24f,.17f},V(42,40,39));
        l.bush({42.69f,4.94f,13.61f},{.44f,.71f,.55f},V(29,36,16),23);
        l.bush({42.47f,4.23f,12.91f},{.72f,.68f,.71f},V(21,23,15),27);
        l.bush({41.22f,4.68f,12.86f},{.96f,.85f,.56f},V(24,29,14),26);
        l.cube({41.21f,4.63f,15.4f},{1.57f,.061f,2.51f},V(58,62,59));
        l.cube({41.19f,4.55f,15.37f},{1.61f,.091f,2.58f},V(23,26,22));
        l.pipe({41.28f,.32f,15.21f},4.38f,{45,45,36});
        l.service({45.19f,3.42f,17.9f},2.6f,true);
        l.service({42.63f,2.72f,22.7f},3.73f);
        l.service({44.98f,2.1f,27.46f},4.71f,true);
        for(float k=0;k<4;k++){
            V x0(45.22f,5.98f-k*.12f,17.93f),x1(44.91f,6.71f-k*.13f,27.5f),x2(42.63f,6.44f-k*.14f,22.7f);
            l.wire(x0,x1,.49f);l.wire(x0,x2,.38f);
            l.wire(x1,x2,.39f,.014f);
            l.wire(x1,V(52.71f,5.81f-.16f*k,24.9f),.47f,.017f);
            l.wire(x2,V(36.8f,5.61f-.15f*k,22.7f),.37f,.016f);
        }
        // Short hilltop homes on the far side. Their staggered stepped eaves
        // leave narrow strips of the driveway visible through the lamp poles.
        V p(38.93f,1.03f,20.f),wall(119,113,107);
        l.cube(p,{3.04f,4.76f,4.74f},wall);
        l.roof(p+Y*4.76f,3.04f,4.73f,.42f,V(44,49,48),2);
        l.casing(p+V(.12f,3.94f,0),1.08f,.53f,V(102,111,106),2);
        l.casing(p+V(1.69f,3.92f,0),.92f,.55f,V(50,49,46),2);
        l.cube(p+V(.09f,3.38f,-.26f),{2.86f,.41f,.32f},V(83,77,74));
        l.beam(p+V(.08f,3.78f,-.3f),p+V(2.97f,3.78f,-.3f),.053f,iron);
        l.pipe(p+V(2.86f,1.01f,-.15f),3.67f,wall*.66f);
        l.window(p+V(3.04f,3.73f,.64f),1.23f,.83f,true,2,5);
        l.window(p+V(3.04f,3.77f,2.79f),1.18f,.71f,true,2,3);
        l.cube(p+V(.66f,1.43f,-2.33f),{2.74f,2.57f,2.47f},V(73,78,75));
        l.roof(p+V(.66f,4.02f,-2.33f),2.74f,2.47f,.4f,V(39,47,46),1);
        l.transom(p+V(.62f,3.74f,-2.33f),2.84f,.48f,{43,42,43});
        l.casing(p+V(.97f,3.04f,-2.33f),2.02f,.57f,{26,29,24},4);
        V left(38.46f,1.05f,24.91f);
        l.cube(left,{3.24f,4.27f,4.23f},V(124,126,118));
        l.rooftop(left+Y*4.27f,3.24f,4.23f,.79f,{46,50,54},{99,94,89},1);
        l.casing(left+V(.51f,2.62f,0),1.11f,1.16f,V(62,71,71),2);
        l.transom(left+V(.13f,2.36f,-.13f),2.42f,.61f,V(47,54,57));
        l.window(left+V(3.24f,3.43f,.58f),.83f,.52f,true,1,0);
        l.pipe(left+V(2.85f,0,-.13f),4.32f,{71,69,65});
        l.exhaust(left+V(2.53f,3.64f,-.08f),.14f,.11f,V(72,70,61));
        // Sheared hedge, a low block fence and the cream gas enclosure in
        // front of it. Leaves on the trench side catch a thin strip of sky.
        for(int j=0;j<7;j++){
            V t=mix(a,d,.042f+.052f*j)+V(-.157f,.016f,0);
            V dim(12,15,12),cap(87,93,86),shrub(29,40,13);
            l.cube(t,{.37f,.88f,1.21f},dim);
            l.cube(t+V(-.061f,.77f,0),{.45f,.26f,1.23f},dim*.77f);
            l.cube(t+V(-.066f,1.02f,0),{.42f,.024f,1.21f},cap*.48f);
            l.cube(t+V(-.14f,1.03f,0),{.52f,.80f,1.21f},shrub);
            for(int k=0;k<141;k++){
                float z=l.rng(.01f,1.21f),h=l.rng(1.047f,1.86f)-.104f*z;
                V base=t+V(l.rng(.356f,.419f),h,z);
                V b=base+V(l.rng(-.037f,.072f),l.rng(.018f,.081f),l.rng(-.09f,.12f));
                V c=base+V(l.rng(-.011f,.048f),-.052f,.079f);
                l.m.tri(base,b,c,shrub*l.rng(.57f,1.67f));
            }
        }
        V cupboard=mix(a,d,.108f)+V(.24f,.19f,-.054f);
        l.cube(cupboard,{.15f,1.03f,.32f},V(109,108,84));
        l.cube(cupboard+V(-.03f,1.02f,-.05f),{.219f,.047f,.41f},V(128,126,109));
        l.cube(cupboard+V(.15f,.51f,.029f),{.037f,.33f,.23f},V(81,85,70));
        l.beam(cupboard+X*.14f,cupboard+X*.14f+Y*.97f,.017f,iron);
        for(int j=0;j<2;j++){
            V t=cupboard+V(.056f*j,-.02f,.13f);
            l.bend(t,t-Y*.14f,t+V(-.11f,-.14f,.069f),.034f,V(53,55,42));
        }
        // A dark garage mouth under a broad lean-to, overhung by one
        // projecting gable. Its side return is visible down the alley.
        V carport(41.01f,3.35f,18.04f),bay(12,13,13),stucco(134,131,119);
        l.cube(carport,{1.28f,1.79f,1.77f},bay);
        l.cube(carport+V(0,1.32f,-.37f),{1.43f,.067f,1.85f},bay);
        l.cube(carport+V(-.04f,1.43f,-.41f),{1.51f,.073f,1.92f},V(48,58,53));
        l.beam(carport+V(-.03f,1.52f,-.41f),carport+V(1.47f,1.52f,-.41f),.039f,V(107,116,114));
        for(float x:{.041f,1.32f}){
            V post=carport+V(x,0,-.294f);
            l.beam(post,post+Y*1.39f,.071f,bay*.69f);
            l.beam(post-X*.039f,post+Y*1.31f-X*.039f,.017f,stucco*.61f);
        }
        V attic=carport+V(-.04f,1.54f,.07f);
        l.cube(attic,{1.34f,.81f,2.26f},stucco);
        l.rooftop(attic+Y*.84f,1.34f,2.26f,.41f,{43,48,52},stucco,1);
        l.casing(attic+V(.67f,.18f,0),.49f,.41f,V(34,35,33),1);
        l.transom(attic+V(.66f,.57f,-.016f),.59f,.19f,V(33,34,31));
        l.exhaust(attic+V(.29f,.51f,-.041f),.076f,.079f,V(60,67,67));
        l.window(attic+V(1.34f,.26f,.28f),.78f,.36f,true,2,1);
        l.pipe(carport+V(1.33f,.41f,-.11f),1.89f,V(53,56,53));
        V condenser=carport+V(1.14f,.75f,-.83f);
        l.cube(condenser+V(-.09f,-.078f,-.12f),{.89f,.08f,.63f},zinc*.8f);
        l.aircon(condenser);
        l.bend(condenser+V(.78f,.41f,.11f),condenser+V(1.18f,.47f,.18f),condenser+V(.74f,.56f,.89f),.052f,V(45,43,38));
        // A bicycle gate and the corner of a raised front yard in the
        // near foreground. Between the supports the shadow remains open.
        V gate(40.57f,3.18f,10.67f);
        l.cube(gate,{1.871f,.24f,2.27f},V(32,40,35));
        for(float x:{.021f,1.73f}){
            V t=gate+X*x;
            l.cube(t,{.13f,1.84f,.159f},V(110,103,91));
            l.cube(t+Y*1.81f,{.149f,.059f,.193f},V(124,125,108));
            l.beam(t+Y*1.74f,t+V(.03f,1.89f,2.21f),.057f,zinc*.69f);
        }
        l.beam(gate+Y*1.75f,gate+Y*1.75f+X*1.86f,.139f,V(85,88,74));
        l.bush(gate+V(.63f,1.92f,.73f),{.81f,.31f,1.14f},V(35,48,17),21);
        for(int j=0;j<5;j++){
            V u0(32.61f,5.207f-.11f*j,8.92f),u1(52.1f,5.79f-.121f*j,11.93f);
            l.wire(u0,u1,.45f+.018f*j,j%2?.016f:.012f,V(32,37,36));
            if(j%2==0)l.wire(u0+Y*.021f,u1+Y*.018f,.453f+.018f*j,.007f,V(149,152,144));
        }
    }
    {
        // A small hipped house. Distinct vent, louvred box and two-tone shutters.
        auto& l=lot(46.82f,14.1f);
        V p(45.65f,3.15f,14.12f),wall(119,102,91),paint(105,101,92);
        float h=3.11f,w=2.08f;
        l.cube(p,{w,h,3.39f},wall,.73f);
        l.cube(p+V(-.02f,2.28f,-.043f),{2.13f,.051f,.11f},wall*.71f);
        l.cube(p+V(-.04f,2.27f,-.059f),{2.17f,.027f,.11f},wall*1.21f);
        l.casing(p+V(1.01f,2.40f,0),.63f,.419f,V(109,98,84),2);
        l.cube(p+V(1.02f,2.42f,-.096f),{.63f,.153f,.029f},V(52,48,43));
        l.beam(p+V(1.33f,2.39f,-.12f),p+V(1.33f,2.88f,-.12f),.034f,iron);
        l.cube(p+V(1.18f,.44f,-.092f),{.71f,1.25f,.108f},V(68,67,59));
        l.cube(p+V(.665f,2.65f,-.079f),{.209f,.132f,.091f},V(62,60,54));
        l.cube(p+V(.669f,2.79f,-.084f),{.224f,.043f,.109f},V(90,79,67));
        l.exhaust(p+V(.422f,2.79f,-.048f),.14f,.074f,V(75,66,60));
        l.cube(p+V(.16f,2.39f,-.079f),{.52f,.24f,.092f},V(74,65,58));
        for(int i=0;i<7;i++)l.cube(p+V(.18f,2.41f+i*.029f,-.084f),{.48f,.009f,.014f},V(103,94,88));
        l.window(p+V(0,2.39f,.71f),.75f,.45f,true,-2,3);
        l.window(p+V(w,2.36f,1.69f),.81f,.51f,true,2,5);
        l.pipe(p+V(.052f,.33f,-.131f),2.71f,{73,67,58});
        l.pipe(p+V(1.97f,.18f,-.11f),2.83f,{89,78,66});
        l.aircon(p+V(.37f,1.25f,-.45f));
        for(int j=0;j<9;j++){
            V strip=p+V(.99f,2.46f+j*.041f,-.149f);
            l.beam(strip,strip+X*.66f,.013f,j%2?V(57,46,41):V(98,83,72));
        }
        l.pipe(p+V(.81f,.72f,-.094f),1.59f,V(61,52,47));
        l.bend(p+V(.88f,2.4f,-.14f),p+V(.83f,2.31f,-.16f),p+V(.81f,2.2f,-.16f),.018f,V(88,79,68));
        l.transom(p+V(.13f,1.88f,0),1.88f,.56f,{58,59,56});
        V a=p+V(-.14f,h,-.18f),b=a+X*(w+.28f),c=b+V(-.61f,.28f,1.65f),d=a+V(.61f,.28f,1.65f),rear=Z*3.66f;
        V tile(54,53,51),cap(75,71,65);
        l.tiles(a,b,c,d,tile,15);l.tiles(a+rear,b+rear,c,d,tile*.87f,14);
        l.m.tri(a,a+rear,d,tile*.81f);l.m.tri(b,b+rear,c,tile*.77f);
        l.beam(a,b,.084f,cap); l.beam(a+Y*.043f,b+Y*.043f,.024f,cap*1.38f);
        l.beam(a-Y*.083f,b-Y*.083f,.099f,cap*.48f);
        l.beam(a-Y*.142f,b-Y*.142f,.073f,cap*.82f);
        l.beam(a-Y*.197f,b-Y*.197f,.031f,cap*.37f);
        for(int j=0;j<9;j++){
            V u=mix(a,b,(j+.21f)*.105f);
            l.beam(u-Z*.031f,u+Z*.153f-Y*.156f,.032f,cap*.69f);
        }
        for(int k=0;k<4;k++){
            V w=p+V(.065f,2.363f-.028f*k,-.163f);
            l.beam(w,w+X*1.959f,.012f,wall*(k%2?.75f:.55f));
        }
        l.beam(a,d,.057f,cap);l.beam(b,c,.056f,cap);l.beam(d,c,.061f,cap);
        l.beam(a,a+rear,.12f,cap*.79f);l.beam(b,b+rear,.12f,cap*.72f);
        l.cube(p+V(.09f,.27f,-1.7f),{3.21f,1.72f,2.4f},V(91,90,88));
        l.cube(p+V(.03f,1.98f,-1.79f),{3.32f,.069f,2.49f},V(71,75,77));
        l.cube(p+V(-.016f,1.89f,-1.89f),{3.38f,.111f,.15f},V(29,32,32));
        l.beam(p+V(-.04f,2.03f,-1.91f),p+V(3.39f,2.03f,-1.91f),.044f,V(74,78,80));
        for(float x:{.61f,1.55f,2.21f,2.68f}){
            V t=p+V(x,2.06f,-1.68f);
            l.beam(t,t+Z*1.63f,.017f,V(49,54,54));
        }
        l.cube(p+V(.04f,2.07f,-1.79f),{.12f,.091f,2.49f},V(104,102,101));
        // Paired vent boxes on a narrow adjoining rooftop.
        V vent(47.94f,5.31f,14.57f);
        l.cube(vent+V(-.12f,-.34f,-.18f),{.85f,.34f,1.29f},V(74,77,76));
        l.cube(vent+V(-.09f,-.05f,-.19f),{.85f,.07f,1.29f},V(109,112,106));
        for(int k=0;k<2;k++){
            V o=vent+V(.19f*k,.14f*k,.39f*k);
            l.cube(o,{.37f,.18f,.42f},V(136,144,141));
            l.cube(o+V(.038f,.182f,.042f),{.28f,.067f,.33f},paint*1.37f);
            l.cube(o+V(-.021f,.19f,.01f),{.41f,.024f,.41f},paint*1.56f);
            l.exhaust(o+V(.133f,.086f,-.01f),.071f,.06f,paint);
            l.cube(o+V(.28f,.032f,-.033f),{.066f,.094f,.072f},paint*.73f);
        }
        for(int i=0;i<2;i++){
            l.wire({42.92f,4.96f+i*.11f,13.1f},{47.92f,5.37f+i*.11f,12.31f},.12f,.015f);
            l.wire({45.7f,5.85f+i*.16f,13.56f},{44.65f,4.4f,12.81f},.16f,.021f);
            l.wire({40.95f,5.66f+i*.11f,10.96f},{48.1f,5.69f+i*.13f,11.91f},.42f,.014f,V(37,38,38));
        }
        // Partial exposure of an external stair behind the pole.
        for(int i=0;i<9;i++){
            V o(45.13f,4.23f+.153f*i,13.92f+.17f*i);
            l.cube(o,{.49f,.048f,.18f},paint*.86f);
            l.beam(o,o+Y*.48f,.024f,iron);
        }
        l.beam({45.13f,4.71f,13.92f},{45.13f,5.94f,15.29f},.041f,iron);
    }
    {
        auto& l=lot(47.1f,20.4f);
        V p(45.13f,1.62f,19.69f),wall(124,110,94),cap(53,51,52);
        l.cube(p,{3.95f,4.22f,4.91f},wall);
        l.casing(p+V(.22f,3.08f,0),1.24f,.82f,V(95,83,75),3);
        l.casing(p+V(1.86f,3.09f,0),1.06f,.87f,V(63,65,63),2);
        l.casing(p+V(3.17f,3.1f,0),.56f,.59f,V(102,106,98),2);
        l.transom(p+V(1.61f,3.56f,.01f),1.32f,.23f,cap);
        l.window(p+V(3.95f,3.17f,1.39f),1.36f,.62f,true,2,3);
        l.cube(p+V(-.07f,2.71f,-.39f),{4.18f,.14f,.48f},wall*.71f);
        l.cube(p+V(-.09f,2.82f,-.44f),{4.21f,.051f,.52f},wall*1.05f);
        l.beam(p+V(-.07f,2.96f,-.41f),p+V(4.08f,2.96f,-.41f),.045f,iron);
        l.casing(p+V(2.31f,1.03f,0),1.21f,1.46f,V(43,46,43),2);
        l.pipe(p+V(3.83f,.83f,-.136f),3.31f,{75,67,63});
        l.pipe(p+V(.23f,.26f,-.11f),3.88f,{72,65,60});
        l.roof(p+Y*4.27f,3.95f,4.91f,.56f,cap,2);
        l.beam(p+V(-.17f,4.18f,-.27f),p+V(4.13f,4.18f,-.27f),.09f,V(23,22,21));
        for(float x:{.43f,1.45f,2.32f,3.31f}){
            V q=p+V(x,2.748f,-.329f);
            l.beam(q,q+Y*.53f,.035f,iron);
            l.beam(q+Y*.51f,q+Y*.51f+X*.61f,.024f,zinc);
        }
        l.cube(p+V(2.08f,2.99f,-.149f),{1.42f,.077f,.16f},V(74,67,57));
        l.cube(p+V(.64f,4.74f,2.16f),{2.43f,.096f,.12f},V(83,78,77));
        l.cube(p+V(.64f,4.83f,2.18f),{2.43f,.053f,.14f},V(125,121,117));
        l.cube(p+V(3.39f,4.48f,2.11f),{.16f,.58f,.15f},V(46,46,45));
    }
    {
        auto& l=lot(51.94f,19.8f);
        V p(50.17f,1.64f,20.15f),wall(136,132,123),light(154,152,143);
        l.cube(p,{3.64f,4.85f,4.19f},wall*1.18f);
        l.casing(p+V(.18f,3.49f,0),1.07f,1.09f,V(107,101,94),2);
        l.casing(p+V(1.58f,3.54f,0),1.14f,1.12f,V(85,83,79),3);
        l.casing(p+V(2.91f,3.56f,0),.57f,1.09f,V(127,119,102),1);
        l.window(p+V(0,3.41f,.22f),.81f,1.14f,true,-2,5);
        l.window(p+V(0,3.41f,1.31f),1.04f,1.16f,true,-2,2);
        l.casing(p+V(.19f,1.97f,0),.64f,.71f,V(77,75,72),2);
        l.casing(p+V(1.61f,1.4f,0),1.03f,1.62f,V(48,50,48),2);
        l.roof(p+Y*4.93f,3.64f,4.19f,.42f,V(44,44,45),2);
        l.cube(p+V(-.04f,4.63f,-.041f),{3.71f,.238f,.071f},wall*1.18f);
        l.cube(p+V(-.14f,4.79f,-.227f),{3.91f,.079f,.26f},wall*.87f);
        l.cube(p+V(-.16f,4.88f,-.244f),{3.94f,.036f,.28f},wall*1.08f);
        l.beam(p+V(-.14f,3.211f,-.717f),p+V(-.14f,4.92f,-.717f),.047f,wall);
        l.beam(p+V(1.34f,3.27f,-.739f),p+V(1.34f,4.13f,-.739f),.053f,wall*.82f);
        l.beam(p+V(1.31f,3.682f,-.721f),p+V(3.46f,3.682f,-.721f),.043f,iron*.91f);
        for(int k=0;k<7;k++){
            V q=p+V(1.45f+k*.271f,3.87f,-.71f);
            l.beam(q,q+Y*.23f,.019f,iron);
        }
        // Balcony niches and pale translucent privacy screens.
        l.cube(p+V(-.14f,3.16f,-.66f),{3.92f,.16f,.74f},wall);
        l.beam(p+V(-.17f,3.17f,-.68f),p+V(3.79f,3.17f,-.68f),.047f,iron);
        l.beam(p+V(-.18f,3.32f,-.69f),p+V(3.85f,3.32f,-.69f),.053f,light);
        l.cube(p+V(.03f,3.33f,-.59f),{1.31f,.81f,.081f},light*.78f);
        for(int j=0;j<6;j++){
            V o=p+V(.032f+j*.26f,3.32f,-.62f);
            l.beam(o,o+Y*.86f,.024f,j%3?wall*.74f:wall*.58f);
        }
        l.cube(p+V(1.34f,3.31f,-.58f),{2.16f,.35f,.09f},wall*.96f);
        l.cube(p+V(1.33f,3.66f,-.59f),{2.16f,.24f,.07f},V(61,63,61));
        l.beam(p+V(1.31f,3.93f,-.63f),p+V(3.51f,3.93f,-.63f),.042f,V(117,121,116));
        l.pipe(p+V(.07f,1.03f,-.119f),3.81f,{99,96,85});
        l.cube(p+V(1.01f,2.22f,-.15f),{.37f,.63f,.16f},wall*.87f);
        l.cube(p+V(1.07f,2.63f,-.175f),{.26f,.125f,.03f},V(82,81,76));
        l.cube(p+V(1.07f,2.29f,-.18f),{.27f,.16f,.03f},light);
        l.exhaust(p+V(.16f,2.34f,-.11f),.12f,.10f,V(76,65,51));
        l.cube(p+V(.07f,1.36f,-.66f),{3.54f,.108f,.71f},wall*.88f);
        l.van({50.27f,1.72f,18.6f},-.08f,{116,122,123});
        l.move(p,p+V(.21f,.185f,.07f),{1,1,1},.104f);
    }
}
void boilerHouse(){
    auto& l=lot(55.7f,15.5f,12);
    V p(52.71f,1.41f,15.31f),wall(128,131,128),cap(123,126,123),zinc(82,88,86);
    // Vertical separation seam between the white stucco and the red-tiled wing.
    float w=3.18f;
    l.cube(p,{w,5.014f,3.29f},wall,.91f);
    l.cube(p+V(-.025f,5.012f,-.021f),{w+.05f,.16f,.141f},wall);
    l.cube(p+V(.014f,5.016f,.09f),{.12f,.058f,3.19f},wall*.76f);
    l.cube(p+V(w-.14f,5.016f,.09f),{.13f,.084f,3.19f},wall*.71f);
    l.cube(p+V(.11f,5.016f,.17f),{w-.24f,.014f,3.01f},V(73,81,79));
    l.beam(p+V(.11f,5.053f,2.48f),p+V(1.28f,5.053f,2.79f),.037f,zinc*.83f);
    l.cube(p+V(-.02f,5.18f,-.03f),{w+.04f,.039f,.17f},cap);
    l.cube(p+V(w-.074f,1.12f,-.09f),{.061f,4.1f,.12f},V(80,82,79));
    l.cube(p+V(w-.014f,1.15f,-.01f),{.41f,3.97f,.43f},wall*.97f);
    l.cube(p+V(w+.07f,2.22f,-.12f),{.25f,.29f,.18f},V(69,73,70));
    for(int k=0;k<4;k++)l.cube(p+V(w+.09f,2.23f+k*.06f,-.13f),{.23f,.019f,.018f},V(46,49,47));
    l.casing(p+V(1.63f,4.09f,.021f),.83f,.57f,V(103,114,107),2);
    l.cube(p+V(1.67f,4.12f,-.103f),{.37f,.519f,.017f},V(85,93,88));
    l.cube(p+V(2.08f,4.12f,-.11f),{.35f,.527f,.019f},V(98,109,102));
    l.cube(p+V(1.65f,4.66f,-.091f),{.84f,.066f,.12f},wall*.84f);
    l.casing(p+V(1.45f,2.89f,0),1.01f,.52f,V(47,63,57),2);
    l.cube(p+V(1.35f,3.45f,-.25f),{1.23f,.087f,.26f},V(96,99,94));
    l.beam(p+V(1.32f,3.432f,-.26f),p+V(2.63f,3.432f,-.26f),.059f,V(41,45,45));
    l.beam(p+V(.11f,3.59f,-.041f),p+V(w-.13f,3.59f,-.041f),.021f,zinc);
    l.cube(p+V(2.63f,3.37f,-.15f),{.092f,.15f,.15f},wall*.71f);
    l.casing(p+V(1.01f,.42f,0),1.76f,1.47f,V(48,50,48),3);
    l.transom(p+V(.81f,1.99f,0),2.12f,.32f,{69,72,69});
    l.cube(p+V(.50f,.04f,-.32f),{.23f,4.42f,.39f},wall*.94f);
    l.window(p+V(0,3.75f,.29f),.62f,.64f,true,-2,2);
    l.window(p+V(0,3.77f,1.97f),1.07f,.59f,true,-2,4);
    l.window(p+V(0,2.48f,1.37f),.72f,.81f,true,-1,3);
    l.cube(p+V(-.37f,1.68f,.56f),{.43f,2.76f,2.67f},wall*.93f);
    l.cube(p+V(-.41f,4.41f,.51f),{.52f,.12f,2.73f},cap);
    l.cube(p+V(-.34f,4.51f,.58f),{.43f,.021f,2.39f},V(55,65,64));
    l.casing(p+V(-.31f,3.66f,.56f),.25f,.54f,V(92,97,92),1);
    // Condensing unit with copper-coloured side grille. Light catches a
    // small breaker panel, the push-fit elbow and two separate flexible hoses.
    V a=p+V(.71f,3.98f,-.32f),warm(105,65,44);
    l.cube(a+V(-.18f,-.16f,-.12f),{.73f,.11f,.52f},zinc*.87f);
    l.cube(a+V(-.14f,-.08f,-.07f),{.65f,.067f,.47f},zinc);
    l.cube(a,{.34f,.45f,.31f},V(129,102,82));
    l.cube(a+V(.077f,.036f,-.07f),{.21f,.37f,.081f},warm*.86f);
    l.cube(a+V(-.014f,.021f,-.021f),{.094f,.43f,.26f},V(161,126,96));
    for(int k=0;k<14;k++){
        l.cube(a+V(.081f,.041f+k*.026f,-.081f),{.18f,.008f,.02f},warm*.7f);
    }
    l.cube(a+V(-.047f,.455f,-.074f),{.45f,.047f,.42f},V(131,129,122));
    l.cube(a+V(.307f,.024f,-.059f),{.041f,.38f,.12f},V(72,59,51));
    l.cube(a+V(.112f,-.081f,-.127f),{.351f,.061f,.125f},V(69,62,58));
    l.beam(a+V(-.116f,-.147f,-.083f),a+V(.521f,-.145f,-.083f),.029f,V(65,68,61));
    for(float x:{.054f,.364f}){
        V u=a+V(x,-.13f,-.057f);
        l.beam(u,u+V(0,-.228f,.148f),.041f,zinc*.81f);
        l.beam(u-Y*.131f,u-Y*.378f,.033f,zinc*.63f);
    }
    l.cube(a+V(.42f,.021f,.079f),{.15f,.29f,.24f},zinc);
    l.cube(a+V(.43f,.116f,.031f),{.12f,.095f,.05f},wall*.83f);
    l.beam(a+V(.51f,.01f,.091f),a+V(.51f,-.26f,.091f),.03f,zinc);
    l.bend(a+V(.51f,-.21f,.09f),a+V(.51f,-.48f,.08f),a+V(.19f,-.48f,.08f),.035f,zinc);
    for(int j=0;j<2;j++){
        float f=.053f*j;
        l.beam(a+V(.04f+f,-.26f,.094f),a+V(.04f+f,-1.14f,.094f),.043f,cap*.81f);
        l.bend(a+V(.04f+f,-.26f,.094f),a+V(.04f+f,-.21f,-.18f),a+V(.26f+f,.1f,.047f),.037f,zinc*.86f);
        l.bend(a+V(.3f,.36f,.09f),a+V(.49f,.34f,.16f),a+V(.47f,.19f,.23f),.027f,zinc);
    }
    l.exhaust(p+V(.93f,4.59f,-.1f),.07f,.059f,V(109,107,95));
    l.beam(p+V(.97f,4.57f,-.11f),p+V(.97f,4.41f,-.12f),.037f,zinc);
    l.pipe(p+V(.18f,.92f,-.14f),3.46f,{101,105,103});
    l.cube(p+V(-.08f,4.57f,-.24f),{.48f,.086f,.34f},wall*.81f);
    l.cube(p+V(.17f,3.66f,-.31f),{.37f,.73f,.31f},V(96,99,98));
    l.cube(p+V(.23f,3.7f,-.33f),{.29f,.58f,.063f},V(105,109,108));
    // The adjoining red roof falls sharply to the right of its ridge.
    V r=p+V(3.55f,.01f,.45f),tile(66,52,51);
    l.cube(r,{1.98f,4.06f,3.24f},wall*.98f);
    l.cube(r+V(-.01f,2.98f,-.16f),{2.11f,.075f,.19f},wall*.96f);
    l.casing(r+V(.21f,3.32f,-.08f),1.12f,.52f,{26,34,35},2);
    l.cube(r+V(.79f,3.34f,-.23f),{.51f,.46f,.041f},V(40,48,47));
    l.casing(r+V(.12f,2.13f,-.04f),1.32f,.61f,{83,92,91},2);
    l.cube(r+V(-.24f,1.75f,-.54f),{2.31f,.35f,.54f},wall*.86f);
    l.cube(r+V(-.29f,2.12f,-.61f),{2.39f,.054f,.57f},V(94,95,89));
    l.casing(r+V(.14f,.14f,0),1.42f,1.31f,{52,58,55},2);
    l.window(r+V(1.98f,3.28f,.69f),.85f,.52f,true,2,2);
    l.pipe(r+V(1.91f,1.13f,-.11f),2.87f,{93,94,88});
    l.exhaust(r+V(1.58f,3.9f,-.17f),.04f,.044f,zinc);
    V front=r+V(-.23f,4.16f,-.56f),east=front+X*2.27f;
    V rear=front+V(0,.62f,1.73f),edge=rear+X*1.83f;
    l.tiles(front,east,edge,rear,tile,17);
    l.tiles(front+Z*4.06f,east+Z*4.06f,edge,rear,tile*.91f,19);
    l.m.tri(east,east+Z*4.06f,edge,wall*.86f);
    l.beam(front,east,.09f,tile*.72f);
    l.beam(front+Y*.053f,east+Y*.053f,.022f,tile*1.58f);
    l.beam(east,edge,.085f,tile*1.61f);
    l.beam(rear,edge,.08f,tile*1.51f);
    l.beam(front-Y*.09f,east-Y*.09f,.034f,V(29,33,32));
    l.cube(r+V(1.93f,3.36f,.93f),{.28f,.38f,.49f},wall*.83f);
    // The sunken footway separates this lot from the apartment block.
    l.cube({58.57f,1.46f,13.66f},{1.42f,.12f,14.1f},V(43,45,43));
    l.beam({58.72f,1.62f,13.91f},{58.72f,1.62f,26.11f},.041f,cap);
    l.service({58.82f,1.62f,19.41f},4.34f,true);
    l.bush({58.42f,3.61f,12.51f},{.63f,.79f,.72f},V(34,45,19),21);
    for(int k=0;k<3;k++)l.wire({58.85f,5.92f-.12f*k,19.4f},{59.78f,6.04f-.13f*k,12.18f},.51f,.021f);
    // Small corrugated zinc awning passing in front of the red roof.
    auto& near=lot(56.58f,6.82f);
    V st(56.28f,3.91f,6.14f),teal(67,78,77);
    near.cube(st,{2.34f,2.45f,2.81f},V(80,88,83));
    near.cube(st+V(-.03f,2.42f,-.14f),{2.46f,.13f,3.11f},V(60,70,70));
    near.cube(st+V(.13f,2.57f,-.11f),{2.21f,.06f,3.04f},V(78,88,88));
    V x0=st+V(.13f,2.6f,.29f),x1=x0+X*1.88f,x2=x1+V(.13f,.17f,1.46f),x3=x0+V(.13f,.17f,1.46f);
    near.tiles(x0,x1,x2,x3,V(79,85,92),26);
    near.beam(x0,x1,.054f,teal*.61f);
    near.beam(x0,x3,.031f,zinc);near.beam(x1,x2,.042f,zinc);
    near.beam(x3,x2,.038f,cap);
    for(int k=0;k<6;k++){
        V q=st+V(k*.42f,2.49f,-.31f);
        near.beam(q,q+Z*.71f,.052f,teal*.67f);
        near.beam(q,q+Y*.14f+Z*.13f,.037f,teal*.74f);
    }
    near.cube(st+V(.21f,1.41f,-.09f),{.13f,1.29f,.17f},V(61,71,67));
    near.casing(st+V(.72f,1.51f,-.06f),1.13f,.44f,V(47,60,57),2);
    near.window(st+V(0,1.41f,.42f),.77f,.71f,true,-1,4);
    near.cube(st+V(.33f,2.71f,-.29f),{.49f,.07f,.97f},teal*.63f);
    near.cube(st+V(.41f,2.68f,-.23f),{.17f,.093f,.87f},teal*.89f);
    near.beam(st+V(.25f,2.71f,-.19f),st+V(1.14f,2.7f,.4f),.023f,teal*.55f);
    near.beam(st+V(-.04f,2.52f,-.21f),st+V(2.41f,2.52f,-.21f),.087f,teal*.59f);
    V q0=st+V(-.24f,2.66f,-.25f),q1=st+V(1.92f,2.64f,-.26f);
    near.beam(q0,q1,.041f,V(44,49,48));
    for(int j=0;j<6;j++){
        V x=q0-Y*(j*.023f)+Z*(j*.074f),y=q1-Y*(j*.034f)+Z*(j*.061f);
        near.wire(x,y,.041f+.011f*j,.019f,V(29,35,35));
        near.wire(y,y+V(.48f,-.12f,.71f),.061f,.029f,V(42,50,50));
    }
    near.beam(q0,q0+V(.59f,-.77f,.98f),.053f,iron);
    near.beam(q0+V(.12f,.013f,0),q0+V(.67f,-.73f,.94f),.031f,iron);
    near.cube(st+V(.36f,2.4f,-.39f),{.34f,.18f,.33f},V(49,64,68));
    near.cube(st+V(.29f,2.6f,-.37f),{.47f,.037f,.32f},V(43,54,62));
    near.move(st,st,{1.029f,.982f,.968f},.364f);
}
