#pragma once
// Cross-street between the tan house and the long peach one. A succession of
// shallow elevations, each on its own parcel, is visible through the laundry lane.
void gableLane(){
    {
        auto& l=lot(14.76f,16.9f);
        V p(9.48f,.37f,16.81f),ochre(103,91,76),tile(59,56,54);
        float w=8.88f;
        l.wall(p,w,5.7f,4.94f,ochre);
        l.rooftop(p+Y*4.94f,w,5.7f,1.47f,tile,ochre,1);
        l.beam(p+V(.02f,5.38f,-.19f),p+V(w-.08f,5.38f,-.19f),.067f,V(65,60,50));
        l.beam(p+V(.31f,5.47f,-.19f),p+V(w-.91f,5.47f,-.19f),.029f,V(143,126,105));
        l.casing(p+V(4.72f,4.52f,-.051f),1.49f,.18f,{34,32,31},3);
        for(int k=0;k<6;k++){
            V a=p+V(4.41f,4.419f-k*.034f,-.071f);
            l.beam(a,a+X*2.16f,.018f,k%2?V(94,84,74):V(63,54,45));
        }
        V h=p+V(4.18f,4.095f,-.34f);
        l.beam(h,h+X*2.66f,.06f,V(81,73,63));
        l.beam(h-Y*.092f,h-Y*.092f+X*2.66f,.052f,V(39,39,35));
        l.transom(p+V(4.54f,4.84f,-.12f),1.81f,.29f,{47,46,46});
        l.casing(p+V(4.07f,3.08f,0),1.18f,.65f,{116,109,100},2);
        l.casing(p+V(5.62f,3.13f,0),1.51f,.66f,{72,75,73},3);
        l.window(p+V(7.81f,3.4f,0),.39f,1.16f,false,1,5);
        l.window(p+V(w,3.29f,.66f),1.21f,.91f,true,2,1);
        l.window(p+V(w,3.32f,2.24f),1.36f,.87f,true,2,5);
        l.window(p+V(w,3.02f,4.41f),.77f,1.16f,true,1,0);
        l.pipe(p+V(w+.07f,.23f,.38f),4.54f,{72,66,51});
        l.cube(p+V(w,2.81f,0),{.21f,.12f,5.61f},V(63,61,54));
        l.cube(p+V(w,2.92f,0),{.23f,.052f,5.61f},V(105,102,95));
        l.aircon(p+V(7.54f,2.31f,-.41f));
        // Small projecting rooms just below the wide gable.
        l.cube(p+V(3.1f,0,-1.21f),{2.61f,4.06f,1.37f},V(90,85,77));
        l.transom(p+V(2.93f,4.01f,-.18f),2.95f,1.20f,{51,55,56});
        l.casing(p+V(3.43f,3.31f,-1.25f),1.81f,.53f,{87,87,80},2);
        l.cube(p+V(5.64f,0,-1.14f),{1.96f,4.06f,1.32f},V(92,74,66));
        l.rooftop(p+V(5.64f,4.09f,-1.14f),1.96f,1.32f,.32f,V(61,50,47),V(103,87,78));
        l.cube(p+V(4.83f,.2f,-2.35f),{2.81f,3.31f,1.46f},V(80,74,68));
        l.transom(p+V(4.72f,3.47f,-1.07f),3.14f,1.51f,{47,48,50});
        l.casing(p+V(5.31f,2.14f,-2.36f),1.12f,.8f,{37,41,40},3);
        l.pipe(p+V(7.44f,0,-2.47f),3.27f,{69,61,55});
        l.cube(p+V(4.06f,.02f,-3.73f),{4.76f,2.76f,1.67f},V(65,70,70));
        l.roof(p+V(4.06f,2.78f,-3.73f),4.76f,1.67f,.19f,{44,54,53},1);
        // Tall ridge with a projecting cap. Its height and the skew of
        // the ridge relative to the wall are visible as the train passes.
        V q=p+V(4.44f,6.42f,-.25f);
        l.beam(q-Z*.04f,q+Z*5.87f,.134f,{66,63,58});
        l.beam(q+Y*.08f,q+Y*.08f+Z*5.87f,.056f,{99,92,85});
        l.exhaust(q+V(.04f,-.51f,.017f),.067f,.049f,{97,88,75});
        for(int k=0;k<7;k++){
            V a=q+V(-.91f-.081f*k,-.58f-.067f*k,.043f);
            l.beam(a,a+X*(1.82f+.145f*k),.019f,V(74,66,60));
        }
        l.move(p+V(4.44f,5.34f,-.2f),{13.46f,6.27f,16.52f},{1.047f,1.05f,1},-.041f);
        l.cube({13.29f,.43f,14.95f},{2.98f,3.71f,.77f},V(79,72,64));
        l.casing({13.98f,3.42f,14.93f},.79f,.65f,V(98,94,84),1);
        l.casing({15.16f,3.28f,14.91f},.52f,.68f,V(67,61,51),2);
        l.transom({13.16f,4.09f,14.94f},3.16f,.74f,V(55,54,53));
        l.transom({13.31f,2.89f,14.88f},2.91f,.63f,V(43,41,37));
        l.beam({13.37f,2.74f,14.19f},{16.12f,2.74f,14.19f},.066f,iron);
        for(int k=0;k<4;k++){
            V v(13.44f+k*.787f,1.57f,14.23f);
            l.cube(v,{.132f,1.21f,.15f},V(54,47,38));
            l.beam(v+Y*.82f,v+Y*.82f+X*.73f,.041f,iron);
        }
        l.wire({12.04f,4.96f,14.69f},{19.14f,4.63f,15.25f},.27f,.018f,V(34,34,32));
    }
    {
        auto& l=lot(21.36f,22.8f,13);
        V shade(48,46,42),wall(114,102,87),paint(161,162,157);
        V p(19.91f,-.39f,22.82f);
        l.cube(p,{2.94f,4.02f,3.02f},wall,.61f);
        l.rooftop(p+Y*4.03f,2.94f,3.05f,.71f,shade,wall);
        l.casing(p+V(.96f,3.07f,-.05f),.99f,.70f,paint,1);
        l.cube(p+V(.19f,2.52f,-.18f),{2.55f,.49f,.21f},V(88,86,75));
        l.beam(p+V(.15f,3.01f,-.2f),p+V(2.74f,3.01f,-.2f),.042f,V(71,69,63));
        l.beam(p+V(.15f,2.94f,-.2f),p+V(2.74f,2.94f,-.2f),.021f,V(126,123,112));
        l.transom(p+V(-.09f,2.37f,0),3.12f,1.1f,{41,50,49});
        l.casing(p+V(.62f,.46f,0),1.88f,1.42f,V(78,71,64),3);
        for(int i=0;i<2;i++){
            l.window(p+V(i*2.94f,3.11f,.64f),.94f,.64f,true,i?2:-2,3);
            l.window(p+V(i*2.94f,.77f,.22f),1.32f,.87f,true,i?2:-2,5);
            l.transom(p+V(2.78f*i,2.65f,-.14f),.36f,.33f,iron*.66f);
        }
        for(float x:{.13f,2.81f})l.pipe(p+V(x,.08f,-.11f),3.94f,{55,47,44});
        for(float y=4.11f;y<4.72f;y+=.06f){
            float w=(4.76f-y)*1.98f;
            l.beam(p+V(1.47f-w,y,-.09f),p+V(1.47f+w,y,-.09f),.018f,{54,53,50});
        }
        l.exhaust(p+V(.58f,3.51f,-.03f),.093f,.053f,{75,69,64});
        V q(18.97f,-.24f,25.33f);
        l.cube(q,{4.31f,4.16f,4.11f},V(91,77,64));
        l.rooftop(q+Y*4.16f,4.31f,4.13f,.95f,V(39,44,44),V(97,83,68));
        l.exhaust(q+V(1.95f,4.49f,-.06f),.12f,.055f,V(67,59,48));
        l.window(q+V(4.31f,2.53f,.44f),1.3f,.91f,true,1,4);
        l.casing(q+V(.21f,2.74f,0),1.14f,.82f,V(52,47,38),2);
        l.aircon(q+V(3.29f,1.34f,-.41f));
        l.transom(q+V(.1f,1.84f,0),4.13f,.47f,iron);
        V r(19.51f,.03f,29.31f);
        l.cube(r,{3.29f,4.76f,3.57f},V(141,127,120));
        l.rooftop(r+Y*4.76f,3.29f,3.57f,.63f,V(69,59,56),V(138,120,112));
        l.window(r+V(1.10f,3.57f,0),.30f,.97f,false,1,3);
        l.window(r+V(2.22f,3.46f,0),.21f,.62f,false,1,1);
        l.window(r+V(3.29f,3.17f,.63f),1.16f,1.02f,true,2,0);
        l.cube(r+V(3.24f,2.91f,.12f),{.18f,.11f,3.13f},V(91,77,67));
        l.pipe(r+V(3.32f,.2f,.063f),4.56f,V(96,86,74));
        l.cube(q+V(-.42f,.02f,-4.23f),{.39f,2.02f,7.2f},V(49,43,36));
        l.bush({19.31f,1.58f,20.42f},{.56f,1.44f,.68f},V(29,32,17),18);
        l.bush({19.54f,3.15f,20.45f},{.72f,.32f,.48f},V(36,32,18),9);
        l.bush({19.67f,3.53f,20.44f},{.47f,.26f,.44f},V(48,41,23),7);
        l.cube(p+V(1.19f,2.93f,-.151f),{.83f,.091f,.18f},V(66,66,65));
        l.cube(p+V(.28f,2.39f,-.134f),{2.53f,.164f,.153f},V(85,82,70));
        l.beam(p+V(0,2.55f,-.17f),p+V(2.91f,2.55f,-.17f),.024f,V(59,57,52));
        l.cube(p+V(2.91f,2.27f,.021f),{.13f,.13f,2.98f},V(47,44,39));
        l.cube(p+V(2.97f,2.437f,.037f),{.09f,.043f,2.91f},V(96,83,67));
        l.move(p,p+V(.31f,.025f,.39f),{1.025f,1,1},.08f);
        // Utility lines stretching across the narrow passage below the verandas.
        for(int j=0;j<4;j++){
            V a(18.31f,3.56f+j*.093f,16.93f),b(22.96f,2.7f+j*.121f,22.31f);
            l.wire(a,b,.42f,.022f,V(25,25,24));
            l.wire(b,{25.98f,3.16f+j*.164f,23.41f},.27f,.018f,V(33,33,30));
        }
        l.cube({20.07f,.13f,19.71f},{2.81f,1.41f,.17f},V(46,48,42));
        l.cube({20.04f,1.54f,19.67f},{2.92f,.082f,.26f},V(79,74,68));
        for(int j=0;j<3;j++){
            V b(20.31f+j*.95f,1.31f,19.46f);
            l.bush(b,{.61f,.42f,.53f},V(29,37,19),9);
            l.pole(b-X*.21f-Y*.61f,b-X*.21f+Y*.34f,.055f,iron);
        }
    }
    {
        auto& l=lot(24.38f,24.51f,18);
        V street(39,42,44),mark(103,109,110),cement(60,57,54);
        l.cube({23.26f,.12f,19.93f},{2.74f,.21f,21.4f},street);
        for(float x:{23.25f,25.86f}){
            l.cube({x,.34f,19.84f},{.11f,.66f,19.4f},cement);
            l.cube({x-.02f,1,19.84f},{.15f,.055f,19.4f},mark);
            for(int j=0;j<8;j++){
                float z=20.2f+j*2.16f;
                V q(x-.04f,.36f,z);
                l.cube(q,{.18f,1.02f,.168f},cement*.88f);
                l.cube(q+Y*1.02f,{.19f,.056f,.17f},mark*.8f);
            }
            l.beam({x+.01f,1.21f,20.11f},{x+.01f,1.21f,40.21f},.052f,V(89,88,83));
        }
        for(int j=0;j<6;j++){
            float z=20.89f+j*2.7f;
            l.cube({23.54f,.332f,z},{.051f,.021f,2.11f},mark);
            l.cube({25.5f,.332f,z},{.04f,.022f,2.11f},mark);
            l.beam({23.58f,.343f,z},{25.41f,.343f,z},.018f,V(25,28,26));
        }
        l.van({24.65f,.38f,29.85f},.037f,{61,72,77});
        l.van({24.53f,.38f,37.11f},-.056f,{96,102,103});
        l.service({23.41f,.34f,21.79f},4.69f,true);
        l.service({25.79f,.34f,25.4f},5.88f);
        l.service({23.47f,.34f,32.48f},6.07f,true);
        l.cube({23.23f,2.46f,21.58f},{.31f,.21f,.087f},V(187,139,69));
        l.cube({23.29f,2.49f,21.49f},{.17f,.053f,.19f},V(119,84,42));
        for(float k=0;k<5;k++){
            V a(23.41f,4.92f-k*.18f,21.79f),b(23.47f,6.38f-k*.19f,32.48f);
            l.wire(a,b,.81f-k*.066f,.019f);
            l.wire(b,V(25.78f,6.07f-k*.19f,25.4f),.35f,.021f);
            l.wire(b,V(29.71f,5.84f-k*.16f,37.13f),.41f,.025f);
            l.wire(a,V(13.4f,5.29f-k*.18f,20.1f),.49f,.016f,V(34,34,32));
        }
        l.cube({22.63f,.34f,20.14f},{.47f,1.63f,1.12f},V(74,69,58));
        l.cube({22.61f,1.98f,20.12f},{.52f,.061f,1.13f},V(93,91,84));
        l.bush({22.98f,2.03f,21.38f},{.43f,.88f,.71f},V(27,37,14),17);
        l.bush({25.83f,1.92f,21.9f},{.66f,.86f,1.13f},V(43,54,27),17);
    }
    // Gray-tiled near corner. Its crest is so close that the train crosses the
    // entire property in one second. Small lean-tos remain behind it.
    {
        auto& l=lot(18.72f,7.21f);
        V a(15.37f,5.02f,5.24f),b(21.67f,5.27f,5.45f),d(19.29f,7.14f,6.54f),c=d+V(.13f,0,.092f),v(0,0,3.24f);
        V paint(65,72,75),wall(74,76,75);
        l.cube({15.89f,.06f,5.57f},{4.92f,5.03f,3.39f},wall);
        l.tiles(a,b,c,d,paint,111);
        l.tiles(a,a+v,d+Z*.51f,d,paint*.68f,74);
        l.tiles(b,b+v,c+Z*.47f,c,paint*.82f,71);
        l.m.tri(a+v,b+v,d,paint*.69f);
        l.beam(a,d,.069f,paint*1.04f);l.beam(b,c,.072f,paint*.98f);
        l.beam(c,c+Z*.46f,.098f,paint*.96f);
        l.beam(c+Y*.047f,c+Z*.53f+Y*.047f,.033f,paint*1.24f);
        l.beam(d+Y*.022f,d+V(-.29f,.13f,.53f),.079f,V(44,44,43));
        l.beam(d+Y*.081f,d+V(-.29f,.189f,.53f),.034f,V(65,67,69));
        V p(19.67f,-1.42f,10.91f);
        l.cube(p,{2.64f,4.6f,4.23f},V(68,77,76));
        l.roof(p+Y*4.61f,2.64f,4.24f,.24f,V(48,57,58),1);
        l.cube(p+V(.17f,4.81f,.33f),{1.75f,.19f,1.32f},V(53,56,53));
        l.transom(p+V(-.16f,4.22f,0),3.03f,.84f,{39,53,53});
        l.window(p+V(.61f,2.53f,0),1.24f,1.03f,false,2,5);
        l.aircon(p+V(1.79f,3.54f,-.4f));
        for(float x:{16.22f,18.24f}){
            l.cube({x,0,10.32f},{.11f,5.14f,.11f},V(43,65,65));
            l.cube({x,5.05f,10.32f},{.11f,.096f,2.44f},V(27,39,36));
        }
        l.cube({15.78f,4.82f,10.11f},{3.03f,.19f,2.87f},V(75,97,96));
        l.cube({16.08f,0,11.52f},{2.51f,4.91f,1.79f},V(64,81,80));
        V q(17.06f,.31f,10.87f),warm(100,83,68);
        l.cube(q,{2.17f,5.32f,3.21f},warm);
        l.roof(q+Y*5.31f,2.17f,3.25f,.64f,V(57,51,49),2);
        l.cube(q+V(-.11f,5.28f,-.44f),{2.42f,.081f,.43f},V(149,142,131));
        l.cube(q+V(-.14f,5.17f,-.51f),{2.46f,.067f,.58f},V(58,62,62));
        l.casing(q+V(.37f,4.33f,0),.89f,.64f,V(69,75,73),2);
        l.window(q+V(2.17f,4.1f,.381f),.94f,.84f,true,2,5);
        l.transom(q+V(-.33f,4.38f,.06f),2.68f,.82f,V(43,51,52));
        l.pipe(q+V(.11f,1.01f,-.134f),4.11f,V(56,60,57));
    }
}
