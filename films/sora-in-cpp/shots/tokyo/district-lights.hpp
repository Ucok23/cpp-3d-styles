// Further along each branch a string of light boxes drops in and out of view.
// Depth determines the height, line widths, scale and lamp blur of every store.
void farArcade(float center,int avenue)const{
    if(center<-159||center>1134)return;
    float recede=smooth(6,25,t);
    unsigned seed=48371u+unsigned(avenue)*317u;
    Dice rand{seed};
    float k=.91f+.09f*W;
    float h=S-78*k;
    float level=1.f+recede*.23f;
    for(int side:{-1,1}){
        // Rooftop parapets and staggered façades break up the rectangular sky.
        for(int i=0;i<9;i++){
            float q=(i+rand()*.81f)/9.f;
            float h=rand.between(82,221)*k;
            float x=center+side*k*(18+53*q-3*tanhf(.046f*t)*q);
            float r=7.11f+q*11.2f;
            float span=side*(12+18*q);
            float top=S-h*(.47f+q*.75f);
            float end=S+1.11f*r;
            int id=avenue*57+i;
            face(x,top,end,r,x+span,top-21*q,end+1,r+.53f,[&](float u,float v){
                float a=fract(u*4.1f),b=fract(v*11.4f);
                V c=V(15,24,35)*(.47f+.51f*sn(7*u,23*v,id));
                if(a>.13f&&a<.81f&&b>.31f&&b<.63f)c+=V(87,97,117)*pow8(noise(floorf(u*4.1f),floorf(v*11.4f),id));
                if(v>.61f)c+=V(16,14,15)*pow4(pos(sinf(u*12.2f)));
                return c;
            });
            bar(x,top,x+span,top-21*q,1.21f,r+.55f,V(41,56,77));
            if(id%3==1)bar(x+span*.67f,top-12*q,x+span*.67f,top-31*q,.68f,r+.71f,V(67,73,94));
        }
        for(int i=0;i<18;i++){
            float q=(i+rand()*.63f)/18.f;
            float x=center+side*k*(9+69*q+11*(rand()-.5f));
            float z=10+14.31f*q;
            float d=.54f+q*.87f;
            float w=rand.between(4,11)*k*d;
            float ht=rand.between(29,147)*k*d;
            float bot=S-k*(3+rand.between(6,33)*d);
            V hue=rand()>.18f?mix(ice,ivory,rand()):rand()>.35f?rose:blue;
            if(i%4==0)hue=V(27,39,51);
            V ink=hue.x>120?V(146,134,141):white;
            lattice(x-w*.5f,bot-ht,w,ht,z,483+i*43+side,3+i%4,hue,ink,rand.between(.9f,1.47f)*level);
            float twinkle=.83f+.13f*sinf(7.16f*t+i*9.31f);
            for(int j=0;j<9;j++){
                float a=rand(),b=rand();
                V bulb=rand()>.61f?ivory:ice;
                if(rand()>.91f)bulb=rose;
                radiance(x+side*(a-.27f)*w*2,bot+6+31*(b-.38f),(.8f+1.8f*rand())*d,
                    z+.21f+.12f*a,bulb*twinkle*1.72f);
            }
            float dist=z+.37f;
            float lens=x-side*w*.56f;
            if(i%3==0)bar(lens,bot,lens,S+1.11f*dist,1.36f*d,dist,V(41,45,55));
        }
        float start=center+side*22;
        float gx=start+side*34;
        for(int i=0;i<5;i++){
            float a=i/4.f;
            float x=mix(start,gx,a);
            float z=8+a*12;
            float line=S-k*(43+a*48);
            bar(x+side*7,line,x,line-2,1.27f,z+.51f,V(104,119,128));
            radiance(x,line,1.1f+1.96f*a,z+.57f,ice*1.63f);
        }
    }
    // Distinct gate at the far intersection with a second, illuminated opening.
    float gateW=(28+2*avenue)*k;
    float z=13.1f;
    float top=S-(avenue==0?51:56)*k;
    bar(center-gateW-7,top-4,center+gateW+9,top-6,3.21f*k,z+.1f,V(64,81,103));
    face(center-gateW,top,top+9*k,z+.48f,center+gateW,top-2,top+7*k,z+.48f,[&](float u,float v){
        float ink=glyph.row(u,(v-.12f)*1.32f,7,822+avenue);
        return mix(ice*.81f,V(77,92,111),ink*.64f);
    });
    for(int j=0;j<7;j++){
        float a=j/6.f;
        float x=center+gateW*(a*1.9f-.95f);
        float y=S-(14+18*rnd(731+j+avenue))*k;
        V c=j==3?rose:ice;
        radiance(x,y,1.33f+1.28f*rnd(27+j+avenue),z+1.11f,c*1.87f);
    }
    for(int j=0;j<14;j++){
        float r=9.81f+11.26f*rand();
        float x=center+(rand()-.5f)*43;
        float y=S+1.11f*r;
        float height=r*rand.between(1.49f,1.72f);
        float bob=.71f*sinf(t*3.14f+j);
        x+=3.18f*sinf(t*.51f+j);
        V coat=mix(V(9,14,25),V(146,119,107),pow4(rand()));
        disc(x,y-height+bob,r*.126f,r,V(37,27,28));
        wall(x-.147f*r,y-height+.147f*r+bob,y-r*.47f,r,x+.144f*r,
            y-height+.144f*r+bob,y-.51f*r,r,coat);
        for(int o:{-1,1})bar(x+o*.062f*r,y-r*.63f,x+o*(.071f*r+bob),y,.1f*r,r,V(21,24,29));
    }
}
void bladeSigns()const{
    float x=L.corner,k=W,r=39*W,late=smooth(5,27,t);
    if(x<-202)return;
    float top=S-(298+174*late)*k;
    float wall=x+49*k,far=x+136*k;
    float roof=S-(304+197*late)*k;
    float bottom=S-64*k;
    // Tall upper stories with incandescent screens, storeys and the blades
    // at right angles to their planes. Structure remains legible behind glass.
    face(wall,roof,bottom,r*.974f,far,roof+108*k,bottom+24*k,r*.817f,[&](float u,float v){
        float pane=fract(u*4.5f),bay=fract(v*11);
        float frame=smooth(.035f,.061f,pane)*smooth(.97f,.936f,pane)*smooth(.045f,.08f,bay);
        V c=V(115,74,54)*(.78f+.23f*sn(u*15,v*24));
        V light=V(305,181,34)*(.93f+.14f*sn(u*15,v*17));
        if(v<.46f)light=mix(V(71,47,51),V(218,195,182),.63f+.44f*sn(u*11,v*24));
        light+=V(65,61,71)*pow4(pos(sinf(u*51+v*14)));
        c=mix(c,light,frame);
        if(bay>.85f||bay<.07f)c*=.49f;
        if(pane<.071f)c*=.22f;
        return c;
    });
    float col=x+(71+2*late)*k;
    float w=(24+15*late)*k;
    float depth=r+3.26f;
    float base=S-(174+37*late)*k;
    if(late>.001f){
        // Red and white channel sign mounted over an illuminated diagonal return.
        float signH=186*k*late;
        float y=base-signH;
        if(signH>1){
            rect(col-3*k,y-4*k,w+6*k,signH+8*k,depth,V(106,31,34));
            poster(col,y,w,signH,depth+.1f,[&](float u,float v){
                float cut=fract(v*3);
                V bg=v<.337f?V(106,18,28):V(224,13,29);
                float text=glyph.col((u-.093f)*1.24f,v,3,38);
                text=max(text,.51f*glyph.col((u-.121f)*1.28f,v,3,38));
                if(cut<.034f)bg=deep;
                return mix(bg,white*1.8f,text);
            });
        }
        float half=x+33*k;
        face(half,top,base-42*k,depth-.46f,col,top+37*k,base+9*k,depth-.13f,[&](float u,float v){
            float edge=fract(u*3.62f);
            V c=V(116,41,42)*(.86f+.33f*sn(u*13,v*5));
            c+=ivory*(.76f*glyph.col(u,v,5,121));
            if(edge<.09f)c*=.48f;
            return c;
        });
        face(half,base-56*k,base-24*k,depth+.36f,col+w,base+4*k,base+28*k,depth+.62f,[&](float u,float v){
            float ink=glyph.row(u,(v-.11f)*1.26f,5,923);
            return mix(V(95,111,119),ice*1.78f,ink);
        });
    }
    float amberX=x+(111+5*late)*k;
    lattice(amberX,top+18*k,(17+6*late)*k,S-top-(136+17*late)*k,depth+1.02f,
        741,7,V(239,157,28),white*1.47f,.89f+.14f*late);
    lattice(amberX,S-(117+21*late)*k,16*k,(65+12*late)*k,depth+1.13f,716,4,ice*1.3f,V(39,68,92),1.f);
    // A little more than the top third of the old round sign is visible edge-on.
    float xx=x+26*k,yy=S-210*k;
    rect(xx-17*k,yy-35*k,36*k,69*k,depth+.18f,V(159,155,148));
    disc(xx,yy-4*k,17*k,depth+.31f,V(34,52,73));
    disc(xx-1*k,yy-4*k,15*k,depth+.35f,V(239,183,49));
    rect(xx-3*k,yy-20*k,16*k,32*k,depth+.42f,V(57,89,151));
    bar(xx,yy+10*k,xx+18*k,yy+27*k,2*k,depth+.43f,V(35,36,48));
    for(int j=0;j<2;j++){
        float xx=x+(-4+32*j)*k;
        bar(xx-2*k,yy-26*k,xx-9*k,yy-39*k,2.21f*k,depth+.61f,grey);
        radiance(xx-8*k,yy-39*k,3.34f*k,depth+.67f,ice*1.61f);
    }
    // Cyan backlit panel with rounded lettering and shop symbols.
    float fx=x+2*k,fy=S-171*k;
    poster(fx,fy,47*k,78*k,r+3.68f,[&](float u,float v){
        V paper=V(242,279,286);
        float glow=g((v-.27f)*4.f);
        paper+=V(35,54,61)*glow;
        if(v<.29f){
            V ink=u<.48f?V(218,82,148):V(25,148,106);
            float h=hypotf(fract(u*2)-.49f,(v-.14f)*3.37f);
            return mix(paper,ink,g((h-.29f)*14.f)*.73f);
        }
        if(v<.55f)return mix(V(23,174,139),paper,glyph.row(u,(v-.29f)*4.1f,3,403));
        if(v<.73f)return mix(paper,V(41,74,108),glyph.row(u,(v-.54f)*5.21f,4,182));
        return mix(paper,V(16,46,98),glyph.row((u-.05f)*1.12f,(v-.76f)*5.1f,3,733));
    });
    for(int j=0;j<9;j++){
        float px=x+(46+12*j)*k,py=S-(64-2.1f*j)*k;
        radiance(px,py,(2.61f+1.52f*rnd(j*33))*k,r+4.12f,j%2?ivory*1.31f:ice*1.45f);
    }
    // Decorative light frame on the column by the tree.
    float cx=x-82*k,cy=S-117*k;
    for(int j=0;j<4;j++){
        float a=j*1.71f;
        float ax=cx+cosf(a)*9*k,ay=cy+sinf(a)*13*k;
        disc(ax,ay,7.33f*k,r+5,ivory*.68f);
        disc(ax,ay,5.81f*k,r+5.1f,mix(V(93,139,149),V(153,78,114),rnd(j*911)));
    }
    bar(cx-4*k,cy-16*k,cx+7*k,cy+21*k,1.42f*k,r+5.22f,ice);
    // A broad metal canopy and clustered illuminated ticket boxes by the entrance.
    float baseY=S-41*k;
    for(int i=0;i<7;i++){
        float xx=x+(-56+17.5f*i)*k;
        float h=(26+11*rnd(i+133))*k;
        poster(xx,baseY,13*k,h,r+2.18f,[&](float u,float v){
            float tone=glyph.col(u,v,3,i*181);
            return mix(V(271,254,241),V(176,93,85),tone*.73f);
        });
    }
}
