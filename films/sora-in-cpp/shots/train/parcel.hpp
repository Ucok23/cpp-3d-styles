#pragma once
// Small construction details common to several homes. Dimensions are metres.
void bend(V a,V b,V c,float r,V pigment,int steps=10){
    V last=a;
    for(int j=1;j<=steps;j++){
        V next=bez(a,b,c,j/float(steps));
        beam(last,next,r,pigment);
        last=next;
    }
}
void exhaust(V p,float rx,float ry,V col){
    // Grille inside a rolled lip and a dark interior. The lit side of the trim
    // is thin enough for the shutter integration to be visible on it.
    for(int j=0;j<24;j++){
        float t=j*PI/12,u=t+PI/12;
        V a(cosf(t)*rx,sinf(t)*ry,0),b(cosf(u)*rx,sinf(u)*ry,0);
        V c=col*(.59f+.27f*sinf(t));
        m.tri(p,p+a,p+b,col*.27f);
        m.quad(p+a,p+b,p+b-Z*.041f,p+a-Z*.041f,col*.48f);
        m.quad(p+a-Z*.041f,p+b-Z*.041f,p+b*1.16f-Z*.041f,p+a*1.16f-Z*.041f,c);
    }
    for(int k=-2;k<=2;k++){
        float v=k*.33f,span=sqrtf(1-v*v)*rx;
        V a=p+V(-span,v*ry,-.022f);
        beam(a,a+X*(span*2),ry*.091f,col*.49f);
    }
}
void casing(V p,float w,float h,V paint,int count=1,float reflection=1){
    cube(p+V(-.05f,-.041f,-.06f),{w+.10f,h+.082f,.063f},paint*.42f);
    for(int i=0;i<count;i++){
        float q=w/count;
        V a=p+X*(q*i)-Z*.073f,b=a+X*q;
        V c=paint*rng(.91f,1.067f);
        m.shade(a,b,b+Y*h,a+Y*h,c*.75f,c,c*.92f,c*.82f);
        for(int j=1;j<=4;j++)m.vertices[m.vertices.size()-j].finish=-reflection;
        beam(a,a+Y*h,.032f,iron*.72f);
        beam(a+X*.026f,a+X*.026f+Y*h,.014f,paint*.83f);
        beam(a+X*(q-.014f),b-X*.014f+Y*h,.029f,iron*.62f);
        for(float x=.076f;x<q-.05f;x+=.082f){
            V v=a+X*x-Z*.007f;
            m.quad(v,v+X*.024f,v+X*.024f+Y*h,v+Y*h,c*rng(.74f,1.04f));
            for(int j=1;j<=4;j++)m.vertices[m.vertices.size()-j].finish=-reflection;
        }
    }
    beam(p+V(-.08f,-.048f,-.096f),p+V(w+.08f,-.048f,-.096f),.034f,V(48,45,43));
    beam(p+V(-.06f,-.014f,-.111f),p+V(w+.06f,-.014f,-.111f),.012f,paint*1.38f);
    beam(p+V(-.05f,h+.025f,-.08f),p+V(w+.05f,h+.025f,-.08f),.033f,V(42,44,40));
}
void rooftop(V p,float w,float d,float rise,V roof,V wall,int type=0){
    // Depth runs along the ridge. Under the verge the fascia and a secondary
    // batten return above the plaster, projecting just beyond the shadow.
    V a=p+V(-.23f,0,-.34f),b=p+V(w+.23f,0,-.34f),r=p+V(w*.5f,rise,-.34f),v=Z*(d+.62f);
    m.tri(a+Z*.29f,b+Z*.29f,r+Z*.29f,wall*.91f);
    m.tri(a+v,b+v,r+v,wall*.77f);
    for(V e:{a,b}){
        tiles(e,e+v,r+v,r,roof*(e.x>p.x?.94f:.88f),max(11.f,w/.21f));
        beam(e,r,.126f,roof*.61f);
        beam(e-Y*.085f+Z*.040f,r-Y*.085f+Z*.040f,.084f,roof*.73f);
        beam(e-Y*.109f+Z*.105f,r-Y*.109f+Z*.105f,.052f,wall*.34f);
        beam(e-Y*.032f-Z*.091f,r-Y*.032f-Z*.091f,.048f,roof*1.49f);
        beam(e+Y*.041f-Z*.09f,r+Y*.041f-Z*.09f,.029f,roof*1.92f);
        beam(e-Y*.13f,e+v-Y*.13f,.124f,roof*.58f);
        beam(e-Y*.032f,e+v-Y*.032f,.069f,roof*1.14f);
        if(type==1){
            for(int k=0;k<18;k++){
                V q=mix(e,r,(k+.17f)/18.f);
                beam(q,q+v,.023f,roof*rng(.76f,1.13f));
            }
        }
    }
    beam(r-Z*.044f,r+v,.126f,roof*1.18f);
    for(int s=0;s<2;s++)pipe(p+V(s?(w-.04f):.03f,-2.3f,-.11f),2.22f,wall*.67f);
    if(!type)beam(a+Z*.16f-Y*.046f,b+Z*.16f-Y*.046f,.061f,wall*.64f);
}
void transom(V p,float w,float depth,V color){
    V a=p-Z*depth,b=a+X*w,c=b+Z*depth+Y*.134f,d=a+Z*depth+Y*.134f;
    m.shade(a,b,c,d,color*.87f,color,color*1.18f,color);
    beam(a,b,.09f,color*.57f);
    beam(a+Y*.04f,b+Y*.04f,.039f,color*1.16f);
    beam(a-Y*.067f,b-Y*.067f,.049f,color*.36f);
    beam(a,d,.051f,color*.91f);beam(b,c,.051f,color*.91f);
    for(float t=.19f;t<w-.14f;t+=.59f){
        V e=p+X*t;
        beam(e-Z*depth,e+Y*.134f,.024f,color*1.28f);
        beam(e-Y*.27f,e-Z*(depth*.82f),.036f,color*.53f);
    }
}
void service(V p,float w=1.f,bool transformers=false){
    V metal(67,72,70),paint(115,120,115);
    V top=p+Y*w;
    pole(p,top,.111f,metal);
    beam(top-X*.39f,top+X*.36f,.062f,metal*.8f);
    for(int k=0;k<3;k++){
        V t=top-X*.29f+X*(k*.271f);
        cube(t,{.051f,.097f,.052f},paint);
        beam(t+Y*.10f-X*.043f,t+Y*.10f+X*.075f,.054f,iron);
    }
    if(transformers){
        cube(top+V(-.221f,-.79f,-.08f),{.176f,.54f,.22f},paint*.81f);
        cube(top+V(-.24f,-.26f,-.13f),{.234f,.033f,.28f},metal);
        cube(top+V(-.22f,-.79f,-.16f),{.25f,.067f,.34f},metal*.73f);
        bend(top+V(-.14f,-.23f,-.04f),top+V(-.19f,.38f,-.03f),top+V(-.32f,.09f,.02f),.021f,iron);
        bend(top+V(-.14f,-.75f,-.14f),top+V(.23f,-1.59f,.03f),top+V(.067f,-.32f,.04f),.022f,iron);
    }
    for(int k=0;k<6;k++){
        V o=top-Y*(.32f+.23f*k);
        beam(o-X*.12f,o+X*.12f,.031f,metal*.92f);
        beam(o-Z*.12f,o+Z*.12f,.033f,metal*.81f);
    }
    beam(p+X*.089f,p+X*.089f+Y*(w-.23f),.039f,iron*.93f);
    for(float y=.51f;y<w-.32f;y+=.66f){
        cube(p+V(-.06f,y,-.075f),{.132f,.026f,.151f},paint*.81f);
    }
}
void wire(V a,V b,float sag,float radius=.019f,V col=V(17,22,22)){
    bend(a,(a+b)*.5f-Y*(sag*2),b,radius,col,16);
}
