#pragma once
// A little service yard comes into view behind the end of the apartment block.
// Corrugated screens, a line of service drops, condenser and stacked balconies.
void endYard(){
    {
        auto& l=lot(70.39f,19.1f,10);
        V plaster(101,94,81),metal(75,79,77),tile(54,51,48);
        V p(68.96f,2.22f,18.91f);
        l.cube(p,{2.38f,3.38f,2.35f},plaster,.77f);
        l.rooftop(p+Y*3.37f,2.38f,2.37f,.29f,tile,plaster);
        l.casing(p+V(.43f,1.66f,.01f),.68f,.91f,{54,57,48},2);
        l.window(p+V(2.38f,2.29f,.32f),.73f,.61f,true,2,3);
        l.cube(p+V(.13f,1.63f,-.56f),{2.13f,.12f,.57f},plaster*.74f);
        l.beam(p+V(.16f,2.06f,-.54f),p+V(1.63f,2.06f,-.54f),.042f,metal);
        l.cube(p+V(1.09f,1.71f,-.41f),{.073f,1.36f,.084f},metal*.84f);
        l.cube(p+V(1.04f,2.31f,-.52f),{1.1f,.058f,.61f},metal*.8f);
        l.pipe(p+V(.12f,1.31f,-.09f),2.02f,plaster*.66f);
        V q(68.04f,1.73f,22.27f);
        l.cube(q,{3.4f,4.63f,4.77f},V(114,103,92));
        l.roof(q+Y*4.63f,3.4f,4.77f,.43f,V(60,54,49),1);
        l.casing(q+V(.14f,3.66f,0),1.31f,.58f,V(66,67,61),2);
        l.casing(q+V(1.69f,3.71f,0),1.23f,.54f,V(52,48,47),3);
        l.transom(q+V(.21f,3.44f,-.01f),2.86f,.51f,{52,53,51});
        l.cube(q+V(.16f,3.16f,-.61f),{2.97f,.19f,.14f},V(92,83,75));
        l.window(q+V(3.4f,3.35f,.41f),1.31f,.64f,true,2,3);
        l.cube(q+V(2.98f,3.78f,-.21f),{.22f,.36f,.28f},metal);
        l.roof(q+V(2.01f,3.14f,-1.68f),1.47f,1.76f,.19f,{66,60,56},2);
        l.service({68.61f,1.91f,17.67f},5.12f,true);
        for(int j=0;j<5;j++){
            V a(68.64f,6.82f-.16f*j,17.65f);
            l.wire(a,V(74.61f,6.71f-.18f*j,21.08f),.51f,.021f);
            l.wire(a,V(67.12f,6.49f-.15f*j,12.8f),.54f,.021f);
        }
        l.cube({71.21f,3.1f,18.73f},{2.89f,.081f,7.11f},V(54,51,47));
        l.beam({71.57f,3.23f,18.73f},{71.57f,3.23f,24.77f},.049f,V(96,93,83));
        l.van({71.95f,3.18f,20.11f},.055f,{103,103,98});
        l.bush({70.66f,3.91f,15.47f},{.89f,.78f,.98f},V(27,35,18),26);
    }
    {
        auto& l=lot(73.25f,15.68f,11);
        V p(72.14f,1.51f,16.39f),wall(91,94,90),metal(64,71,68);
        l.cube(p,{1.51f,3.36f,2.52f},wall);
        l.casing(p+V(.47f,2.43f,-.036f),.68f,.62f,V(45,48,44),2);
        l.cube(p+V(.21f,2.25f,-.32f),{1.16f,.12f,.37f},wall*.79f);
        l.beam(p+V(.16f,2.61f,-.37f),p+V(1.43f,2.61f,-.37f),.041f,metal);
        for(float x=.23f;x<1.39f;x+=.13f){
            V q=p+V(x,2.34f,-.32f);
            l.beam(q,q+Y*.29f,.026f,iron);
        }
        l.casing(p+V(.51f,1.01f,0),.71f,.85f,V(46,49,46),1);
        l.pipe(p+V(.12f,.91f,-.12f),2.44f,metal);
        l.roof(p+Y*3.36f,1.51f,2.53f,.21f,V(38,43,43),1);
        l.cube(p+V(1.62f,.19f,.03f),{1.31f,3.93f,2.94f},wall*.97f);
        l.cube(p+V(1.58f,4.14f,.02f),{1.39f,.12f,3.03f},V(52,58,57));
        // The condenser sits well back from the street edge under a shade.
        l.aircon(p+V(1.94f,4.24f,1.73f));
        l.cube(p+V(1.68f,4.21f,.17f),{1.05f,.23f,.11f},V(39,44,42));
        for(int j=0;j<5;j++){
            V c=p+V(1.68f,4.25f+.037f*j,.137f);
            l.beam(c,c+X*.97f,.017f,V(76,79,74));
        }
        l.transom(p+V(1.59f,4.63f,1.64f),1.25f,1.03f,V(62,71,70));
        l.window(p+V(1.68f,3.16f,.03f),.94f,.37f,false,2,5);
        l.transom(p+V(1.49f,2.73f,-.07f),1.83f,.73f,metal);
        l.cube(p+V(1.49f,2.47f,-.66f),{1.79f,.21f,.57f},wall*.64f);
        l.cube(p+V(1.95f,1.81f,-.08f),{.57f,.52f,.12f},V(54,59,56));
        l.pipe(p+V(2.87f,.58f,-.11f),3.54f,wall*.59f);
        V upper(72.76f,2.46f,20.39f);
        l.cube(upper,{2.84f,3.87f,3.11f},wall);
        l.casing(upper+V(.38f,2.61f,0),1.11f,.72f,V(74,81,81),2);
        l.casing(upper+V(1.81f,2.59f,0),.76f,.71f,V(67,77,79),2);
        l.beam(upper+V(.07f,2.24f,-.16f),upper+V(2.76f,2.24f,-.16f),.064f,metal);
        l.pipe(upper+V(.25f,.04f,-.13f),3.8f,wall*.81f);
        l.roof(upper+Y*3.89f,2.84f,3.11f,.33f,V(62,66,63),0);
        l.service({74.51f,2.77f,18.94f},3.5f);
        l.cube({71.61f,.71f,13.59f},{2.71f,2.39f,2.47f},V(45,48,43));
        for(int i=0;i<7;i++){
            float x=71.71f+i*.46f;
            V a(x,3.11f,13.71f);
            l.beam(a,a+Y*1.12f,.052f,V(83,84,77));
            l.beam(a+Y*1.09f,a+Y*1.09f+Z*1.63f,.042f,V(89,83,65));
            l.beam(a+Y*.74f,a+Y*1.04f+Z*.41f,.026f,metal);
            if(i<6){
                l.wire(a+Y*1.11f,a+Y*1.11f+X*.46f,.024f,.016f,metal);
                l.cube(a+V(.06f,.14f,.21f),{.37f,.081f,1.11f},V(65,65,54));
                if(i%2)l.cube(a+V(.12f,.24f,.32f),{.29f,.51f,.47f},wall*.83f);
            }
        }
        l.beam({71.49f,4.19f,13.7f},{74.71f,4.19f,13.7f},.061f,V(103,100,84));
        l.beam({71.49f,3.77f,13.7f},{74.71f,3.77f,13.7f},.031f,V(93,87,66));
        l.bush({74.22f,3.48f,14.2f},{.46f,.51f,.61f},V(31,46,21),12);
        l.bush({71.19f,3.38f,13.45f},{.72f,.65f,.78f},V(36,44,23),18);
    }
    {
        // Off-white house and olive tree on the far right of the last view.
        auto& l=lot(85.1f,19.4f);
        V p(83.77f,1.08f,19.4f),paint(166,177,158),tile(54,69,78);
        l.cube(p,{4.33f,4.89f,3.16f},paint);
        l.cube(p+V(-.19f,4.81f,-.18f),{4.63f,.13f,3.48f},V(89,92,87));
        l.cube(p+V(-.19f,4.79f,-.21f),{4.76f,.07f,3.48f},iron);
        l.roof(p+Y*4.98f,4.33f,3.16f,.72f,tile,2);
        l.casing(p+V(.33f,3.54f,0),1.02f,.91f,V(78,95,94),2);
        l.cube(p+V(.32f,3.59f,-.15f),{1.03f,.34f,.12f},V(34,44,45));
        l.beam(p+V(.83f,3.54f,-.17f),p+V(.83f,4.45f,-.17f),.096f,V(28,34,36));
        l.casing(p+V(2.67f,3.34f,0),1.24f,1.23f,V(135,132,109),2);
        l.cube(p+V(2.57f,3.08f,-.5f),{1.64f,.18f,.51f},paint*.68f);
        l.beam(p+V(2.37f,3.56f,-.49f),p+V(4.21f,3.56f,-.49f),.043f,iron);
        l.pipe(p+V(.13f,.13f,-.11f),4.72f,paint*.66f);
        l.casing(p+V(.27f,2.04f,0),1.01f,.69f,V(89,93,83),2);
        l.move(p,p,{1,1,.74f},-.12f);
        l.bush({82.57f,4.42f,15.09f},{1.14f,1.01f,1.25f},V(53,68,30),39);
        l.bush({82.19f,3.73f,14.73f},{1.4f,.82f,1.41f},V(49,63,25),33);
        l.bush({81.85f,3.83f,14.99f},{1.11f,.89f,1.17f},V(48,57,22),29);
        l.bush({80.64f,4.25f,17.74f},{.67f,.77f,.92f},V(22,29,13),17);
        l.bush({81.97f,4.18f,19.45f},{.94f,1.18f,1.29f},V(27,37,17),24);
        l.wire({79.37f,4.18f,18.34f},{84.37f,4.31f,19.35f},.132f,.021f);
        l.service({80.45f,1.47f,20.18f},4.41f);
        l.van({80.04f,1.58f,23.46f},-.067f,V(63,73,70));
        l.cube({79.91f,1.22f,14.41f},{3.02f,.31f,20.17f},V(69,76,69));
        l.beam({80.17f,1.61f,14.56f},{80.17f,1.61f,31.29f},.047f,V(123,129,119));
        l.x=84.91f;l.z=19.1f;
    }
}
