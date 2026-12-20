#pragma once
// Three staggered lots between the track and the narrow shop lane.
// Coordinates in metres, with the crossing near the centre of the first shot.
void firstStreet(){
    auto& a=lot(-4.7f,12.6f);
    V gray(86,89,89),green(56,70,63),shade(36,38,36);
    V p(-7.58f,0,12.57f);
    a.cube(p,{5.84f,5.99f,4.38f},gray,.54f);
    a.cube(p+Y*4.83f+V(-.035f,0,-.07f),{5.93f,1.35f,.14f},gray);
    a.cube(p+Y*4.81f+V(-.068f,0,-.082f),{5.98f,.052f,.167f},shade*.69f);
    a.beam({-7.64f,4.94f,12.42f},{-1.72f,4.94f,12.42f},.026f,{78,84,84});
    // Thin projecting wooden hoods below a dark tiled, shallow pent roof.
    a.cube(p+V(.01f,5.96f,-.04f),{5.86f,.51f,.17f},V(39,41,41));
    V d(-7.77f,6.22f,12.16f),e(-1.63f,6.22f,12.18f),b(-1.67f,7.06f,13.51f);
    a.slope(d,e,b,d+V(.23f,.84f,1.29f),V(45,49,48));
    a.beam(d,e,.095f,V(26,26,27));
    a.beam(d-Y*.081f,e-Y*.081f,.041f,V(15,18,19));
    a.beam(d+Y*.029f,e+Y*.029f,.03f,V(49,56,56));
    a.window({-6.25f,5.26f,12.46f},1.14f,.63f,false,2,2);
    a.window({-4.37f,5.62f,12.46f},.46f,.41f,false,1,0);
    a.cube({-4.425f,5.59f,12.38f},{.56f,.052f,.12f},V(68,76,74));
    a.window({-3.12f,5.26f,12.46f},1.22f,.59f,false,2,0);
    a.cube({-3.03f,5.3f,12.37f},{.54f,.54f,.071f},V(91,97,93));
    a.cube({-2.38f,5.32f,12.37f},{.41f,.51f,.071f},V(68,71,66));
    a.cube({-3.2f,5.94f,12.29f},{1.47f,.054f,.22f},V(39,45,45));
    a.pipe({-1.795f,0,12.42f},6.37f,V(55,58,54));
    a.window({-1.74f,5.18f,13.14f},1.12f,.74f,true,2,0);
    V y(-6.74f,5.96f,13.66f);
    a.cube(y,{4.99f,1.21f,3.31f},V(61,61,57));
    a.cube(y+V(.57f,.34f,-.036f),{.42f,.48f,.047f},V(97,109,105));
    a.window(y+V(.42f,.19f,0),1.08f,.65f,false,2,3);
    V ridge(-4.72f,7.50f,13.24f),east(-1.47f,7.01f,13.20f);
    a.slope(ridge,east,east+Z*4.45f,ridge+Z*4.45f,green);
    a.m.tri(ridge+Z*.12f,east+Z*.12f,{-6.94f,7.01f,13.36f},{50,46,41});
    a.beam(ridge,east,.085f,V(41,46,46));
    a.beam(ridge+Y*.055f,east+Y*.055f,.046f,V(72,91,81));
    a.beam(east,east+Z*4.45f,.11f,V(45,50,49));
    a.cube({-8.28f,0,14.42f},{1.48f,6.26f,4.74f},V(81,83,79));
    a.cube({-8.38f,6.22f,14.25f},{1.64f,.12f,4.88f},V(49,52,53));
    a.cube({-8.49f,6.47f,14.29f},{1.84f,.087f,4.86f},V(41,44,46));
    a.window({-8.16f,5.37f,14.42f},.91f,.61f,false,2,1);
    a.aircon({-7.68f,6.75f,14.51f});
    a.cube({-8.39f,6.65f,14.29f},{1.77f,.071f,4.93f},V(32,49,55));
    // A dark foundation wall, plinth and a row of high window slats.
    a.cube({-7.59f,2.7f,12.49f},{5.99f,2.08f,.14f},V(24,28,27));
    for(int i=0;i<5;i++)
        a.cube({-6.94f+.91f*i,4.12f,12.44f},{.68f,.43f,.06f},V(17,19,21));
    a.cube({-7.68f,0,11.59f},{6.19f,3.55f,.14f},V(46,53,49));
    a.cube({-7.68f,3.55f,11.56f},{6.19f,.037f,.21f},V(84,89,86));
    // The low apartment directly opposite the very first pane has a blue
    // standing seam roof, a glazed washroom and a cloth-covered condenser.
    // Its roof clears the left seal before the tree reaches the reader.
    {
        V base(-10.24f,3.21f,12.09f),zinc(69,84,86),blue(45,58,65);
        a.cube(base,{3.16f,3.53f,.99f},V(81,82,77));
        V lip0(-10.49f,6.45f,11.87f),lip1(-7.19f,6.51f,11.89f);
        V lip2(-7.06f,7.11f,12.91f),lip3(-10.67f,7.07f,12.91f);
        a.tiles(lip0,lip1,lip2,lip3,blue,17);
        a.beam(lip0,lip1,.134f,blue*.46f);
        a.beam(lip0-Y*.066f,lip1-Y*.066f,.06f,zinc);
        a.beam(lip0+Y*.06f,lip1+Y*.06f,.037f,blue*1.32f);
        for(int j=0;j<11;j++){
            float u=(j+.32f)/11;
            V q=mix(lip0,lip1,u),r=mix(lip3,lip2,u);
            a.beam(q+Y*.014f,r+Y*.014f,.026f,zinc*.73f);
        }
        V rail(-10.64f,7.49f,13.15f);
        a.cube(rail-Y*.51f,{4.37f,.46f,1.71f},V(79,86,81));
        for(int k=0;k<4;k++){
            V u=rail+V(.13f+.96f*k,-.31f,-.23f);
            a.cube(u,{.78f,.31f,.22f},k%2?blue*.97f:zinc*.67f);
            a.beam(u,u+X*.78f,.061f,blue*.51f);
            a.beam(u+Y*.263f,u+V(.75f,.263f,0),.029f,zinc);
        }
        a.beam(rail,rail+X*4.26f,.083f,V(71,76,74));
        a.beam(rail+Y*.052f,rail+V(4.39f,.044f,0),.024f,V(136,142,134));
        V loft=base+V(.97f,2.23f,-.052f);
        a.casing(loft,1.13f,.68f,V(49,54,51),3);
        a.cube(loft+V(-.07f,-.074f,-.124f),{1.31f,.088f,.23f},V(28,31,29));
        a.window(base+V(2.54f,2.39f,0),.44f,.52f,false,1,4);
        a.pipe(base+V(2.32f,.37f,-.083f),2.83f,V(78,81,76));
        V unit(-7.97f,6.63f,11.47f);
        a.cube(unit+V(-.18f,-.091f,-.11f),{1.07f,.091f,.74f},V(24,28,27));
        a.aircon(unit);
        a.m.grid(39,23,[&](float u,float v){
            float t=(v-.27f)*PI*.68f;
            float fold=sin(15.72f*u+.53f*v)+.37f*cosf(44.3f*u-3*v);
            float edge=.41f*sq(sat(1.f-2.2f*u))+.27f*sq(sat(2.f*u-1));
            float y=.46f-.16f*sin(t)-.088f*fold-.27f*edge;
            float z=.024f-.179f*cosf(t)+.022f*fold;
            V q=unit+V(-.08f+.94f*u,y,z);
            float sun=.76f+.19f*cosf(t+.84f*fold);
            return Node{q,V(126,126,116)*sun};
        });
        a.bend(unit+V(.79f,.41f,.08f),unit+V(1.37f,.46f,.31f),unit+V(1.21f,-.71f,.76f),.031f,V(67,73,71));
        a.bend(unit+V(.68f,.12f,.08f),unit+V(.89f,-.069f,.16f),unit+V(.87f,-.31f,.43f),.046f,V(39,47,42));
        // Short parapet and maintenance panel around the adjacent rooftop.
        V access(-6.72f,6.78f,12.57f);
        a.cube(access,{1.13f,.89f,.39f},V(78,72,64));
        a.cube(access+V(-.061f,.86f,-.08f),{1.32f,.046f,.58f},V(46,49,48));
        a.cube(access+V(.24f,.084f,-.043f),{.43f,.33f,.056f},V(87,96,97));
        a.beam(access+V(.03f,.153f,-.12f),access+V(.86f,.153f,-.12f),.019f,V(37,36,34));
    }
    // The two-storey service wing in the gap behind the first tree.
    auto& l=lot(8.43f,16.84f);
    V o(7.03f,.01f,16.46f);
    l.cube(o,{3.16f,5.36f,4.27f},V(95,94,87));
    l.cube(o+V(-.14f,5.21f,-.13f),{3.41f,.132f,4.48f},V(29,35,35));
    l.cube(o+V(-.11f,5.34f,-.16f),{3.41f,.054f,4.51f},V(59,62,62));
    l.cube(o+V(.18f,3.88f,-.61f),{2.98f,.075f,.67f},V(68,71,71));
    l.cube(o+V(.18f,3.83f,-.62f),{3.02f,.075f,.16f},V(38,42,42));
    l.cube(o+V(.15f,3.68f,-.64f),{3.05f,.081f,.16f},V(31,36,35));
    l.cube(o+V(-.06f,4.08f,-.12f),{.28f,1.03f,.16f},V(49,47,41));
    l.window(o+V(.26f,4.22f,0),.48f,.82f,false,1,2);
    l.window(o+V(1.01f,4.23f,0),.74f,.73f,false,2,1);
    l.cube(o+V(1.61f,4.04f,-.07f),{.73f,.32f,.14f},V(74,79,75));
    l.pipe(o+V(.12f,0,-.15f),5.16f,V(67,62,53));
    l.aircon(o+V(2.31f,3.2f,-.28f));
    l.cube(o+V(.1f,0,-.13f),{1.04f,2.94f,.17f},V(34,34,34));
    l.cube(o+V(.96f,0,-.19f),{1.87f,2.06f,.23f},V(43,49,47));
    l.roof(o+V(-.11f,5.42f,-.11f),3.28f,4.42f,.65f,V(45,47,48),2);
    l.bush({9.11f,4.81f,14.52f},{.55f,1.13f,.73f},V(51,64,35),20);
    // The pale blue cap crossing the lower pane over only 20 frames. Its near
    // edge passes markedly faster than the annex standing behind it.
    auto& c=lot(15.85f,5.19f);
    V cap(15.49f,7.045f,3.25f),sz(.807f,.05f,2.18f);
    c.cube(cap+V(.02f,-3.2f,.03f),{.774f,3.17f,2.12f},V(72,92,101));
    c.cube(cap,sz,V(81,99,113));
    c.beam(cap+Z*sz.z+Y*.038f,cap+sz,.021f,V(87,113,133));
    c.beam(cap+X*.017f+Y*.05f,cap+V(.017f,.05f,2.18f),.017f,V(80,99,114));
    c.beam(cap+Y*.05f+X*.807f,cap+V(.807f,.05f,2.18f),.021f,V(68,81,95));
    c.cube({15.39f,4.31f,4.35f},{.952f,.145f,.21f},V(63,69,66));
    c.cube({15.31f,0,4.38f},{1.10f,4.33f,.16f},V(48,52,49));
    c.beam({10.51f,6.63f,5.53f},{19.3f,6.57f,5.61f},.013f,V(84,97,96));
    // The silver awning gliding just above the lower seal in the opening second.
    auto& ovr=lot(6.21f,6.33f);
    ovr.cube({5.85f,0,5.8f},{1.75f,5.87f,1.07f},V(80,91,95));
    ovr.cube({5.78f,5.82f,5.72f},{1.93f,.14f,1.27f},V(83,91,91));
    for(int k=0;k<7;k++)ovr.beam({5.77f,5.97f,5.82f+k*.18f},{7.74f,5.97f,5.82f+k*.18f},.013f,V(70,77,77));
}
