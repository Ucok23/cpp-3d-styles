#pragma once
// A shallow solid with radiused corners and a polished lip above the glass.
// The phone has a single rigid frame. Both index fingertips rest against it.
void handset(){
    const V a=anchor(569,467.1f,1079),b=anchor(655.6f,473.98f,1084);
    const V c=anchor(631.7f,563.6f,1052),d=anchor(523.8f,553.5f,1048);
    V normal=norm(cross(b-a,d-a));
    if(normal.z<0)normal=-normal;
    auto surface=[&](float u,float v,float inset){
        return mix(mix(a,b,u),mix(d,c,u),v)+normal*inset;
    };
    auto arc=[&](int k,float t,float inset,float depth){
        float ru=.071f,rv=.067f;
        float theta=(k+t)*PI*.5f;
        float u=.5f+(k==1||k==2?-1:1)*(.5f-ru);
        float v=.5f+(k>=2?-1:1)*(.5f-rv);
        return surface(u+(ru-inset)*cosf(theta),v+(rv-inset)*sinf(theta),depth);
    };
    auto rim=[&](float inset,float depth){
        vector<V> list;
        for(int k=0;k<4;k++){
            for(int j=0;j<14;j++)list.push_back(arc(k,j/14.f,inset,depth));
            V e=arc(k,1,inset,depth),f=arc((k+1)%4,0,inset,depth);
            for(int j=0;j<58;j++)list.push_back(mix(e,f,j/58.f));
        }
        return list;
    };
    V center=surface(.5f,.5f,0);
    auto rim0=rim(.015f,0);
    for(int j=0;j<(int)rim0.size();j++){
        int k=(j+1)%rim0.size();
        m.tri(center,rim0[j],rim0[k],V(.93f,.61f,.87f));
    }
    // Black glass picks up a very dark reflection of ceiling and camera.
    m.grid(64,76,[&](float u,float v){
        float offU=sat((.052f-u)/.052f)+sat((u-.948f)/.052f);
        float offV=sat((.057f-v)/.057f)+sat((v-.943f)/.057f);
        float shade=.61f+.32f*cosf(PI*v);
        float ring=.53f*ga((v-.113f+.02f*u)/.041f)+.21f*ga((u-.233f+.41f*v)/.17f);
        V ink=V(.91f,.66f,1.27f)+V(1.67f,1.19f,2.04f)*shade+V(1,2,3)*ring;
        ink+=V(2.14f,1.78f,1.46f)*sq(noise(53*u,71*v));
        V p=surface(.019f+.962f*u,.019f+.962f*v,-.081f+.13f*sq(offU*offV));
        return Node{p,ink*.18f};
    });
    const int strata=10;
    const float insets[strata]={.017f,.012f,.008f,.004f,.001f,0,.001f,.003f,.006f,.011f};
    const float offsets[strata]={-.01f,-.11f,-.18f,-.11f,.13f,.61f,3.67f,4.48f,4.68f,4.79f};
    const float value[strata]={3,7,14,19,11,6,3,7,14,5};
    auto last=rim(insets[0],offsets[0]);
    for(int i=1;i<strata;i++){
        auto next=rim(insets[i],offsets[i]);
        for(int j=0;j<(int)last.size();j++){
            int k=(j+1)%last.size();
            V q=last[k]-last[j],n=norm(cross(q,next[j]-last[j]));
            float light=sat(dot(n,V(.08f,-.87f,-.43f)));
            float s=1.f+.21f*cosf(j*.027f)+.15f*cosf(j*.098f);
            V hue(1.05f,1.f,.94f);
            V c0=hue*(value[i-1]*(.08f+.72f*light)*s);
            V c1=hue*(value[i]*(.08f+.72f*light)*s);
            m.shade(last[j],last[k],next[k],next[j],c0,c0,c1,c1);
        }
        last.swap(next);
    }
    V front(.95f,.88f,.78f);
    line(surface(.052f,.045f,-.29f),surface(.94f,.045f,-.29f),.81f,front*53.f);
    line(surface(.061f,.051f,-.31f),surface(.927f,.051f,-.31f),.53f,front*61.f);
    line(surface(.07f,.019f,-.29f),surface(.93f,.019f,-.29f),.57f,front*17.f);
    line(surface(.079f,.072f,-.29f),surface(.888f,.072f,-.29f),.31f,front*7.7f);
    line(surface(.053f,.042f,-.23f),surface(.038f,.057f,-.24f),.5f,front*32.f);
    line(surface(.04f,.059f,-.26f),surface(.035f,.107f,-.21f),.48f,front*25.f);
    line(surface(.46f,.049f,-.31f),surface(.61f,.049f,-.31f),.52f,front*26.f);
    line(surface(.015f,.21f,.04f),surface(.015f,.38f,.04f),.95f,front*12.f);
    bulb(640,475,1057,1.21,.83,.71,{37,40,41});
    bulb(640.3f,474.7f,1054,.46,.37,.27,{71,76,77});
}
