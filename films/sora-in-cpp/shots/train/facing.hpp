#pragma once
// Low houses whose gable ends face the tracks. The view under each eave
// exposes a small, irregular amount of the interior. Sites are ridge points.
void sunroom(V site,float w,float depth,float rise,float yaw,V paint,V tile,int type){
    auto& l=lot(site.x,site.z,9);
    // Adjacent streets follow different alignments. Their high points
    // alternate between gables, stair heads, a hipped roof and a parapet.
    const bool remote=site.z>34;
    bool deck=remote&&(type==0||(type==3&&site.x<0));
    bool hip=remote&&(type==2||site.x<-9.f||site.x>75.f);
    if(remote){
        paint*=V(.812f,.827f,.829f);
        tile*=V(.87f,.84f,.81f);
    }
    float story=l.rng(1.19f,1.58f),height=story*2.0f;
    V wall(0,0,0),jamb=paint*.56f,trim=paint*.81f;
    l.cube(wall,{w,height,depth},paint,.71f);
    for(int k=0;k<2;k++){
        V q=Y*(k*story);
        float width=w*l.rng(.34f,.55f);
        V glass=V(73,78,76)*l.rng(.59f,1.31f);
        if(k==1&&type%2==0)glass=V(105,113,107);
        if(k==1&&type==3)glass=V(51,57,57);
        V a=q+V(.24f,.17f,0),b=q+V(w-.73f,.39f,.015f);
        l.casing(a,width,.66f*story,glass,type==2?3:2);
        l.casing(b,.47f,.46f*story,glass*l.rng(.71f,1.16f),1);
        l.beam(a+V(-.086f,.71f*story,-.112f),a+V(width+.11f,.71f*story,-.112f),.05f,trim);
        if(k||type==3){
            V c=q+V(-.041f,.03f,-.27f);
            l.cube(c,{w+.09f,.053f,.27f},trim);
            l.beam(c,c+X*(w+.078f),.046f,jamb*.8f);
            l.beam(c+Y*.13f,c+X*(w+.078f)+Y*.13f,.032f,jamb);
            if(type<2){
                l.beam(c+Y*.39f,c+X*(w+.078f)+Y*.39f,.031f,jamb*.85f);
                for(float x=.031f;x<w;x+=.11f){
                    V o=c+X*x;
                    l.beam(o+Y*.11f,o+Y*.39f,.019f,iron);
                }
                if(type==1){
                    V cloth=c+V(.43f,.127f,-.061f);
                    l.m.quad(cloth,cloth+X*.61f,cloth+V(.59f,.31f,.049f),cloth+Y*.31f,V(112,121,124));
                }
            }
        }
        for(float x:{0.f,w}){
            V side=q+V(x,.34f,.43f);
            l.window(side,depth*.32f,.59f*story,true,x>0?2:-2,l.rng.pick(6));
            if(depth>2.2f)l.window(side+Z*(depth*.44f),depth*.23f,.44f*story,true,x>0?1:-1,3);
            V sill=side+V((x>0?.04f:-.051f),-.25f,-.37f);
            l.beam(sill,sill+Z*(depth-.16f),.061f,trim);
        }
        V box=q+V(w-.59f,.14f,-.18f);
        l.cube(box,{.412f,.25f,.21f},paint*.97f);
        for(int j=0;j<4;j++){
            V opening=box+V(.081f,.043f+j*.057f,-.022f);
            l.cube(opening,{.171f,.018f,.042f},V(49,55,54));
        }
        l.bend(box+X*.38f,box+V(.67f,.19f,-.048f),box+X*.53f+Z*.18f,.023f,iron);
    }
    V top=Y*height;
    if(deck){
        V lip=top+V(-.061f,.023f,-.20f);
        l.cube(lip,{w+.12f,.097f,depth+.24f},paint*.89f);
        l.beam(lip,lip+X*(w+.11f),.052f,tile*.53f);
        V stair=top+V(w*l.rng(.08f,.48f),.11f,.1f);
        float width=w*l.rng(.24f,.42f);
        l.cube(stair,{width,rise-.11f,depth*.53f},paint*.81f);
        l.cube(stair+V(-.09f,rise-.15f,-.094f),{width+.18f,.067f,depth*.59f},tile*.9f);
        l.casing(stair+V(.103f,.09f,0),width*.51f,rise*.32f,V(37,42,41),2);
        for(float x=0;x<w;x+=.27f){
            V q=lip+V(x,.13f,0);
            l.beam(q,q+Y*.247f,.027f,soot);
        }
        l.beam(lip+Y*.377f,lip+V(w+.1f,.377f,0),.029f,iron*.73f);
        l.beam(lip+Y*.413f,lip+V(w+.1f,.413f,0),.027f,paint*1.16f);
        l.cube(lip+V(.21f,.125f,.17f),{.49f,.29f,.34f},iron);
        l.cube(lip+V(.19f,.39f,.148f),{.55f,.069f,.36f},paint*.9f);
    } else if(hip){
        l.roof(top,w,depth,rise,tile,2);
        l.beam(top+V(-.34f,-.11f,-.36f),top+V(w+.34f,-.11f,-.36f),.092f,soot);
        l.beam(top+V(-.34f,.01f,-.38f),top+V(w+.34f,.01f,-.38f),.034f,paint*1.07f);
        l.pipe(V(.03f,story,-.23f),story-.11f,iron);
    }else{
        l.rooftop(top,w,depth,rise,tile,paint*(remote?.81f:.93f));
        for(int j=0;j<4;j++){
            float t=(j+1)/5.f;
            V a=top+V(.045f+w*t*.5f,rise*t,-.053f),b=top+V(w*(1-t*.5f)-.045f,rise*t,-.053f);
            l.beam(a,b,.024f,j%2?jamb:paint*.91f);
        }
    }
    if(!deck&&!hip&&(type==2||type==3)){
        V q=top+V(.45f*w,rise*.28f,-.093f);
        l.cube(q,{.32f,.18f,.11f},jamb);
        for(int i=0;i<3;i++)l.cube(q+V(.04f,.048f*(i+1),-.02f),{.25f,.021f,.033f},trim);
    }
    if(type==1||type==3){
        V wing(w-.52f,.02f,.62f);
        l.cube(wing,{1.62f,height-.053f,depth*.75f},paint*.91f);
        l.roof(wing+Y*(height-.039f),1.62f,depth*.75f,rise*.73f,tile*.84f,1);
        l.casing(wing+V(.59f,story+.23f,0),.86f,.75f,paint*.58f,2);
        l.transom(wing+V(.46f,story+.14f,-.04f),1.22f,.29f,tile);
    }
    if(type==2){
        V aerial=top+V(w*.28f,rise*.63f,.64f);
        l.antenna(aerial,rise+.34f,false);
    }
    if(remote){
        // Thin balcony returns break up the dark opening directly below
        // each eave. Some screens are open and some have been pulled shut.
        V front=Y*story+V(-.093f,-.008f,-.57f);
        float width=w+.185f;
        l.cube(front,{width,.092f,.599f},paint*.92f);
        l.beam(front-Y*.037f,front+X*width-Y*.037f,.064f,soot);
        l.beam(front+Y*.378f,front+X*width+Y*.378f,.044f,jamb*.65f);
        l.beam(front+Y*.441f,front+X*width+Y*.441f,.026f,paint*1.31f);
        for(int wing=0;wing<2;wing++){
            V h=front+X*(wing?width-.071f:.021f);
            l.cube(h+Y*.08f,{.061f,.41f,.61f},jamb);
            l.beam(h,h+Y*story,.043f,iron*.74f);
            l.beam(h+Y*story,h+Y*story+Z*.62f,.082f,trim);
        }
        l.transom(top+V(-.06f,-.16f,-.11f),width,.53f,tile*.79f);
        int bays=l.rng.chance(.54f)?3:4;
        for(int i=0;i<bays;i++){
            V q=front+X*(i*width/bays)+Y*.106f;
            l.beam(q,q+Y*(story-.21f),.041f,iron*.71f);
            if(l.rng.chance(.5f)){
                V u=X*(width/bays-.023f),v=Y*l.rng(.23f,.35f);
                l.m.shade(q,q+u,q+u+v,q+v,trim*.53f,trim*.62f,trim*.75f,trim*.88f);
                l.beam(q+v,q+u+v,.024f,paint);
            }else{
                for(int j=1;j<=6;j++){
                    V t=q+X*(width*(j/7.f)/bays);
                    l.beam(t,t+Y*.32f,.021f,soot);
                }
            }
            if(l.rng.chance(.36f)){
                V q0=q+V(.04f,.39f,.16f);
                V u=X*(width*l.rng(.46f,.93f)/bays);
                V v=Y*l.rng(.41f,.79f);
                V c=paint*l.rng(.52f,1.08f);
                l.m.shade(q0,q0+u,q0+u+v,q0+v,c,c*.89f,c*.75f,c*.79f);
                l.beam(q0,q0+u,.028f,jamb);
                for(int k=1;k<6;k++)l.beam(q0+v*(k/6.f),q0+u+v*(k/6.f),.017f,c*.64f);
            }
        }
        V down=front+V(width-.019f,-.82f,-.037f);
        l.pipe(down,story+.78f,paint*.77f);
        if(hip||deck)l.aircon(front+V(width-.91f,.11f,-.059f));
        if(!deck&&!hip){
            V bar=top+V(.14f,.049f,-.31f);
            l.beam(bar,bar+X*(w-.27f),.056f,iron*.61f);
            l.exhaust(bar+V(.38f*w,.16f,-.027f),.143f,.074f,paint*.78f);
        }
    }
    l.move(top+V(w*.5f,rise,-.34f),site,{1,1,1},yaw);
    l.x=site.x;l.z=site.z;
}
void skyline(){
    // The broad black ridge and a lighter streak of copper behind it.
    {
        auto& l=lot(88.4f,74.1f,18);
        V st(84.74f,3.09f,74.1f),wall(109,112,109),roof(37,44,45),trim(63,66,64);
        l.cube(st,{8.14f,3.76f,4.73f},wall);
        l.roof(st+Y*3.76f,8.14f,4.73f,.91f,roof,2);
        l.beam(st+V(-.29f,3.61f,-.39f),st+V(8.37f,3.61f,-.39f),.12f,trim);
        l.beam(st+V(-.26f,3.57f,-.28f),st+V(8.39f,3.57f,-.28f),.083f,roof);
        for(int i=0;i<4;i++){
            V a=st+V(.29f+i*1.95f,2.17f,0);
            l.casing(a,1.41f,1.17f,V(69,74,71)*l.rng(.58f,1.09f),3);
            l.beam(a+V(-.08f,1.24f,-.19f),a+V(1.48f,1.24f,-.19f),.081f,trim);
        }
        l.cube(st+V(-.13f,1.82f,-.46f),{8.32f,.16f,.48f},V(92,92,88));
        l.beam(st+V(-.1f,2.32f,-.46f),st+V(8.26f,2.32f,-.46f),.043f,iron);
        for(float x=.13f;x<8.1f;x+=.29f)l.beam(st+V(x,1.94f,-.46f),st+V(x,2.32f,-.46f),.035f,iron);
        l.cube(st+V(.11f,3.81f,1.67f),{.25f,.67f,.29f},trim);
        l.pipe(st+V(.16f,.41f,-.16f),3.29f,iron);
    }
    // Vary the setbacks as the row climbs towards the pylon.
    sunroom({59.86f,6.62f,21.86f},2.36f,2.42f,.48f,.063f,{124,128,119},{57,60,61},2);
    sunroom({62.47f,6.77f,25.13f},2.85f,2.73f,.66f,-.18f,{146,147,140},{52,58,56},1);
    sunroom({64.26f,6.79f,29.72f},2.63f,2.77f,.61f,.28f,{137,135,130},{57,63,64},0);
    sunroom({66.51f,6.46f,27.03f},3.14f,3.04f,.52f,-.37f,{114,122,123},{47,55,61},3);
    sunroom({68.37f,6.79f,25.62f},2.48f,2.31f,.52f,.18f,{115,120,118},{39,48,52},2);
    sunroom({65.12f,7.74f,46.91f},3.71f,3.88f,.68f,.11f,{113,117,118},{43,55,54},1);
    sunroom({72.47f,7.17f,47.33f},3.79f,3.97f,.57f,-.16f,{136,137,127},{50,55,55},0);
    sunroom({77.89f,7.27f,50.17f},3.28f,3.43f,.63f,.27f,{124,124,114},{58,60,58},3);
    sunroom({76.19f,6.61f,37.35f},3.81f,2.73f,.63f,-.21f,{119,122,119},{52,56,57},2);
    sunroom({81.81f,7.24f,58.09f},3.77f,4.14f,.67f,-.08f,{121,121,116},{59,61,62},0);
    sunroom({58.47f,7.51f,53.09f},3.93f,3.53f,.67f,.17f,{117,124,125},{48,56,58},1);
    sunroom({53.23f,7.84f,45.27f},3.41f,3.14f,.63f,.38f,{116,115,108},{49,51,50},2);
    sunroom({50.21f,7.56f,36.27f},2.67f,2.56f,.61f,.29f,{129,119,109},{70,58,57},1);
    sunroom({44.74f,7.97f,34.11f},2.83f,2.72f,.57f,-.077f,{124,111,97},{58,55,53},0);
    sunroom({32.58f,7.37f,46.57f},3.17f,3.03f,.62f,.19f,{123,125,116},{49,52,49},1);
    sunroom({23.11f,6.58f,37.41f},3.26f,3.08f,.61f,.11f,{121,116,109},{67,59,56},3);
    sunroom({19.32f,7.39f,47.38f},3.69f,2.96f,.63f,-.28f,{133,129,121},{57,60,59},0);
    sunroom({12.72f,7.11f,43.46f},2.88f,3.49f,.55f,.03f,{118,110,101},{67,62,58},1);
    sunroom({6.62f,6.98f,44.16f},3.36f,2.74f,.69f,.21f,{122,112,111},{59,55,56},2);
    sunroom({-.98f,7.41f,39.91f},2.76f,2.53f,.61f,.13f,{113,116,116},{47,56,59},0);
    sunroom({-5.21f,7.53f,48.91f},3.22f,3.22f,.58f,-.17f,{123,122,124},{53,57,55},1);
    sunroom({-9.48f,7.32f,51.24f},3.46f,3.21f,.58f,.26f,{129,129,122},{69,63,60},1);
    sunroom({-16.49f,7.04f,40.78f},4.19f,3.67f,.79f,-.26f,{112,118,116},{53,54,55},3);
    sunroom({-22.11f,7.18f,44.21f},3.39f,3.79f,.63f,.16f,{114,116,109},{46,56,57},0);
    terrace({96.31f,6.99f,74.08f},8.06f,3.87f,.013f,{114,113,105},{91,50,54},2,802);
}
