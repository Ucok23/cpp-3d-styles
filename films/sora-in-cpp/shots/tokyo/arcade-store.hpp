    // The narrow displays on this side are seen at a grazing angle. Along
    // each casing sit two rows of lower lamps, a glazed sill and a deeper
    // ceiling strip. The moving reflection of the building opposite obscures
    // the upper part of the display.
    void displayCase(const Arcade& room,int n)const{
        float x=room.at(n)+room.width(n)*.89f,x1=room.at(n+1)+1;
        if(x>965||x1<-7||x1<x+1)return;
        float a=x,b=x1;
        float z=room.z(a)-4,z1=room.z(b)-4;
        float high=room.canopy(a),high1=room.canopy(b);
        float low=room.floor(a),low1=room.floor(b);
        float release=smooth(51.9f,53.64f,t);
        float beyond=n==5?1.f:0.f;
        float near=n==1?1.f:0.f;
        float bright=n==4?1.16f:n==1?1.31f:.63f;
        float ray=.074f*(room.x-120.f)+1.1f*sinf(t*.91f);
        float shift=.04f*ray;
        float width=b-a;
        float extent=147.f-34.f*near+4*release;
        float inset=n==1?.13f:n==4?.14f:.31f;
        float stop=n==5?.87f:.998f;
        float range=stop-inset;
        auto window=[&](float l,float r,float upper,float lower,float bias,auto material){
            float c=mix(a,b,l),e=mix(a,b,r);
            float y=mix(low,low1,l),y1=mix(low,low1,r);
            face(c,y-upper,y-lower,mix(z,z1,l)+bias,e,y1-upper,y1-lower,mix(z,z1,r)+bias,material);
        };
        face(a,high,low,z,b,high1,low1,z1,[&](float u,float v){
            float vertical=.71f+.34f*sn(u*7.41f,v*13.7f,71);
            float beam=g((u-.341f-.06f*shift)*8.7f);
            V c=V(23,42,61)+V(34,45,54)*beam*vertical;
            c+=V(26,44,56)*g((u-.71f)*14);
            c+=V(31,24,21)*beyond*sqrtf(v);
            return c*(.37f+.67f*smooth(.07f,.37f,v));
        });
        window(inset,stop,extent,2,.7f,[&](float u,float v){
            float grain=.91f+.094f*sn(u*4.1f,v*5.7f,33);
            float strip=.83f+.17f*sqrtf(u);
            float frame=g((v-.6f)*16)+.71f*g((v-.806f)*19);
            V honey=mix(V(211,159,136),V(242,187,151),1-v);
            V old=V(84,98,117)+V(58,39,33)*smooth(.38f,.73f,v);
            V diffuse=mix(honey,old,beyond*.84f);
            diffuse*=strip*grain*bright*(1-.34f*smooth(.12f,.001f,u));
            diffuse*=1.f-.56f*smooth(.59f,.74f,v);
            diffuse+=V(92,77,53)*frame;
            diffuse+=V(67,91,132)*g((u-.41f+.07f*shift+.13f*v)*13.f)*smooth(.03f,.43f,v);
            diffuse+=V(44,33,21)*g((u-.78f-.07f*shift)*17.f);
            return diffuse*(1-.81f*smooth(.873f,.99f,v));
        });
        V amber(416,331,251),hot(487,415,367),cool(329,411,489);
        float nearScale=1-.13f*near;
        for(int i=0;i<2;i++){
            float h=(i?31.f:59.f)*nearScale;
            float p=1.36f+.33f*i;
            float dusk=n==5?.39f:1.31f;
            window(inset+.08f,stop-.04f,h+4.7f,h-2.1f,p,[&](float u,float v){
                float rim=g((v-.19f)*4.86f);
                float focus=g((u-.47f)*1.86f);
                return V(79,61,57)+amber*((.23f+.49f*focus+.44f*rim)*dusk);
            });
            float rad=i?4.3f:5.2f;
            int count=n==1?5:n==4?3:1;
            for(int j=0;j<count;j++){
                float u=inset+range*(.17f+.67f*(j+.5f)/count)+.025f*ray;
                u=clamp(u,inset,stop);
                float y=mix(low,low1,u)-h+(i?2.1f:4.1f)*sinf((j+1)*3.71f+.91f*n);
                V tint=mix(amber,hot,rnd(n*77+j*81+i));
                float q=rad*(.6f+.51f*rnd(971+n*13+j*7+i));
                float r=mix(z,z1,u)+p+.17f+.013f*j;
                disc(mix(a,b,u),y,q+1,r,tint*(.73f*dusk));
                disc(mix(a,b,u),y,q,r+.01f,tint*dusk);
            }
        }
        if(n!=5){
            float foot=(low+low1)*.5f;
            float u=inset+range*(.36f+.027f*ray);
            float cx=mix(a,b,u);
            float depth=mix(z,z1,u)+2.41f;
            disc(cx,foot-16.4f,5.6f,depth,hot);
            disc(cx-2,foot-22.f,3.f,depth+.1f,amber);
            bar(cx-4,foot-14,cx+3,foot-15,3.27f,depth+.31f,V(431,409,338));
            bar(cx+1,foot-87,cx+2,foot-65,2.71f,depth+.24f,hot*.87f);
            bar(cx+7,foot-76,cx+8,foot-65,2.41f,depth+.28f,cool*.89f);
        }else{
            float cx=mix(a,b,.58f);
            float depth=mix(z,z1,.58f)+2.6f;
            disc(cx,low-56,4.11f,depth,V(462,501,527));
            disc(cx+1.4f,low-87,3.31f,depth+.11f,V(153,177,201));
            disc(cx-3,low-41,2.61f,depth+.13f,V(223,123,87));
        }
        window(0,inset,extent+18,1,3.4f,[&](float u,float v){
            return V(14,23,37)+V(71,74,68)*g((u-.86f)*14);
        });
        window(stop,1,extent+18,1,3.41f,[&](float u,float v){
            return V(14,23,37)+V(38,54,58)*g((u-.31f)*14);
        });
    }
    // A shop is built in layers, with illuminated shelving, an opaque back wall,
    // polished brass fixtures, an etched glass door and an unlit threshold.
    void boutique(const Arcade& room,int n)const{
        if(room.close&&(n==1||n==4||n==5)){displayCase(room,n);return;}
        float x=room.at(n)+room.width(n)*.87f,x1=room.at(n+1)+2;
        if(x>971||x1<-5||x1<=x)return;
        float low=room.floor(x),low1=room.floor(x1);
        float z=room.z(x)-7,z1=room.z(x1)-7;
        float y=room.canopy(x),y1=room.canopy(x1);
        float w=x1-x;
        bool hot=n==4||n==3;
        bool entry=(n==6||n==8)&&!room.close;
        bool sliver=n==9||n==10;
        if(room.close)hot=n==1||n==2||n==4||n==5;
        float lit=hot?(n==4?.93f:n==2?.81f:.77f):entry?.02f:sliver?.57f:.021f;
        float glow=room.close?(n==5?.77f:n==4?.97f:1.25f):1.f;
        float angle=float(n)*.42f;
        float dist=room.z(x);
        int identity=hash32(n*89+421)%128;
        float speed=(room.x-370.f)*.00074f;
        auto surface=[&](float a,float b,float v0,float v1,float lift,auto shader){
            float xa=mix(x,x1,a),xb=mix(x,x1,b);
            float fa=mix(low,low1,a),fb=mix(low,low1,b);
            face(xa,fa-v0,fa-v1,mix(z,z1,a)+lift,
                xb,fb-v0,fb-v1,mix(z,z1,b)+lift,shader);
        };
        face(x,y,low,z,x1,y1,low1,z1,[&](float u,float v){
            float patch=sn(3*u,7*v,identity);
            float light=smooth(.91f,.26f,v)*(.37f+.47f*g((u-.52f)*2.4f));
            V cool=V(11,19,33)*(.94f+.17f*patch);
            float glass=sn(13*u+.2f*speed,v*21,identity);
            float w=fract(3*u+.051f*v+angle+speed);
            cool+=V(16,22,31)*pow4(pos(glass));
            cool+=V(70,82,101)*g((w-.49f)*117)*smooth(.96f,.67f,v);
            V ceiling=V(84,69,67)*(.86f+.094f*sn(4*u,63*v));
            ceiling*=1-.51f*smooth(.037f,.004f,fract(v*19.64f));
            V inside=V(218,168,129)*(.81f+.17f*patch)+V(51,69,78)*light;
            inside+=V(72,54,36)*smooth(.4f,.72f,v);
            if(v<.19f)inside=ceiling;
            if(n==2&&room.close)inside=mix(inside,ice,.69f);
            if(sliver)inside*=.16f;
            if(v>.82f)inside*=1-.64f*smooth(.8f,1,v);
            return mix(cool,inside,lit);
        });
        float k=clamp(dist/91.f,.51f,1.37f);
        if(hot||sliver){
            float high=(201.f+21.f*sinf(n*1.7f))*k;
            surface(.01f,.979f,high+18*k,high,1,[&](float u,float v){
                V c=V(63,53,49);
                if(v>.61f)c=V(15,16,19);
                if(v<.128f)c=V(107,92,79);
                if(fract(u*11)>.91f)c*=.58f;
                return c;
            });
            surface(.17f,.71f,high+8*k,high+3*k,1.1f,[&](float u,float v){return ivory*(1+.42f*g((u-.4f)*2));});
            // At the far end of the arcade, light bounces between the shop's
            // diffuse wall and a low display cabinet with four glass shelves.
            surface(0,1,(109+11*sinf(n*.91f))*k,1,1.2f,[&](float u,float v){
                float h=fract(v*3+u*.043f);
                float rank=floorf(v*3);
                float label=floorf((u+speed)*4.8f+rank*.71f);
                float pane=fract(4.8f*(u+speed)+rank*.71f);
                float bulb=.61f+.67f*noise(label,rank,identity);
                float local=smooth(0,.23f,pane)*smooth(1,.86f,pane)*smooth(.23f,.49f,h);
                V c=mix(V(36,30,31),V(118,106,93),bulb*.59f);
                c+=V(172,136,96)*(local*bulb);
                c+=V(151,143,117)*g((h-.91f)*19.f)*pow4(pos(sinf(21*u+rank)));
                c+=V(76,77,57)*g((pane-.31f)*16)*smooth(.47f,.72f,h);
                c*=1-.6f*g((h-.162f)*12);
                if(rank<1)c=mix(c,V(165,156,138),.33f);
                return c*(sliver?.23f:glow);
            });
            for(int e=0;e<5;e++){
                float top=(7+22*e+3.4f*sinf(n*.91f+3.1f*e))*k;
                surface(.006f,.997f,top+3.71f*k,top,1.4f,[&](float u,float v){
                    float n=.61f+.29f*sinf(21*u+e*.81f)+.23f*sn(16*u,4*v);
                    return mix(V(69,49,34),ivory*glow,(v<.68f?.42f+.46f*n:.27f));
                });
                surface(.061f,.864f,top+3.51f*k,top+2.51f*k,1.45f,
                    [&](float u,float v){return V(481,391,281)*(.21f+.86f*pow4(pos(sinf(11*u+e))));});
            }
            Dice rng{u32(1201+n)};
            int count=8+int(min(w,62.f)*.39f);
            for(int i=0;i<count;i++){
                float u=rng();
                float px=x+u*w;
                float floor=mix(low,low1,u);
                float y=floor-k*(12+rng()*121);
                float r=mix(z,z1,u)+1.8f;
                float s=.58f+2.33f*sq(rng());
                V hue=mix(ivory,amber,rng()*.63f);
                if(i%3==0)bar(px,y,px+rng()*11*k,y,s,r,hue*(.82f+1.1f*rng()));
                else radiance(px,y,s*k,r,hue*(.81f+1.41f*rng()));
            }
            float pct=.35f+.19f*sinf(speed+angle);
            surface(pct,pct+.018f,187*k,0,2,[&](float u,float v){return V(123,111,97);});
            // Interior partitions obscure different parts of each shop. Reflections
            // from the opposite buildings meet the bright glass at grazing angles.
            float share=room.close?(n==1?.36f:n==2?.08f:n==4?.14f:.68f):
                n==3?.69f:n==4?.16f:sliver?.36f:.21f;
            if(n==3&&!room.close)share+=.23f*smooth(28,21,t);
            float end=mix(x,x1,share);
            face(x,y,low,z+2.21f,end,mix(y,y1,share),mix(low,low1,share),mix(z,z1,share)+2.21f,
                [&](float u,float v){
                    V c=V(14,21,34)*(.88f+.17f*sn(8*u,43*v));
                    c+=V(44,42,43)*g((u-.92f)*58.f)+V(22,29,37)*g((v-.71f)*3.4f);
                    return c;
                });
            if(n==2&&room.close){
                surface(.24f,.89f,316*k,12*k,2.51f,[&](float u,float v){
                    float row=fract(v*13.2f);
                    float ink=glyph.row(u,(row-.06f)*1.13f,3,identity+int(v*13.2f));
                    return mix(ice*.94f,V(51,68,92),ink*.54f);
                });
            }
        }
        if(entry){
            // Door recessed into a dark unglazed reveal.
            float a=room.handle(n+1)-3;
            float floor=room.floor(a);
            float depth=room.z(a)+2;
            float hgt=(n==6?91.f:121.f)*(room.close?.81f:room.scale);
            bar(a,floor,a,floor-hgt,2.83f,depth,V(147,183,219));
            bar(a-.67f,floor-1,a-.67f,floor-hgt,1.36f,depth+.02f,V(244,247,248));
            bar(a+1.3f,floor,a+1.3f,floor-hgt,1.24f,depth+.07f,V(39,58,91));
            for(int j=0;j<10;j++){
                float s=j*.15708f,t=s+.15708f;
                bar(a+7*(1-cosf(s)),floor-hgt-7*sinf(s),a+7*(1-cosf(t)),floor-hgt-7*sinf(t),2.47f,depth+.07f,ice);
            }
            bar(a+6,floor-hgt-7,a+20,floor-hgt-7,2.2f,depth+.08f,V(163,191,219));
            float back=.33f*w;
            float r=z+.39f*(z1-z);
            bar(x+back,y+19,x+back,low,3.f,r,V(8,9,18));
            bar(x+back+1.8f,y+21,x+back+1.8f,low,1.1f,r+.08f,V(91,106,129));
            bar(x+back+2,y+136,x+back+2,low-116,1.12f,r+.1f,V(178,211,234));
        }
    }
    // The portrait angle reveals the edge of a second building and a recessed
    // sliding door. Keep its lamps and glass in the reflected camera as well.
    void vestibule(const Arcade& room)const{
        float x=room.x,post=L.exit;
        float leaving=smooth(51.83f,53.19f,t);
        float ratio=room.z(x)+10;
        float floor=room.floor(x);
        float cross=x-114.f;
        V steel(35,51,68),rope(14,19,31);
        // Wires and bracket partly silhouette the lit blade signs in the lane.
        face(x-213,-144,floor-28,ratio-18,x+17,-244,floor+4,ratio+7,[&](float u,float v){
            V rim=V(33,56,78)*(.76f+.29f*sn(10*u,37*v));
            V slate=V(7,13,26)+V(29,42,58)*smooth(.89f,.026f,v);
            float edge=fract(u*7.61f+v*.33f);
            float sill=fract(v*5.11f+.18f*u);
            float reflect=sn(u*17+2.1f*v,v*5);
            V glass=slate+V(71,101,121)*pow4(pos(reflect));
            glass+=V(81,127,149)*g((edge-.93f)*37.f);
            return mix(rim,glass,smooth(.02f,.11f,min(sill,edge)));
        });
        // Projecting blade signs and fluorescent posts carry the eye up
        // through the near edge of the colonnade. Their rear supports and
        // conduit remain visible between the strips.
        float weight=.13f*(x-131.f)+.9f*sinf(2.1f*t);
        float blade=cross+weight;
        float ceiling=room.h-61.f;
        rect(blade-25,ceiling-177,21,183,ratio+11,V(13,24,43));
        rect(blade-23,ceiling-174,19,176,ratio+12,V(117,145,171));
        rect(blade-21,ceiling-166,13,169,ratio+12.1f,V(249,296,339));
        rect(blade-19,ceiling-174,6,166,ratio+12.13f,V(328,399,461));
        for(int j=0;j<6;j++){
            float a=blade+2.31f*j;
            float y=ceiling-26+14*sinf(1.16f*j);
            bar(a,y,a+2,y+39,1.89f,ratio+12.5f,V(256,288,306));
        }
        bar(cross-2,-38,cross-7,floor,3,ratio+13,steel);
        bar(cross+23,2,x-1,34,3.7f,ratio+15,V(49,74,98));
        bar(x-27,3,x-27,floor,6.8f,ratio+11,V(17,26,38));
        bar(x-32,0,x-31,floor,3.49f,ratio+11,V(73,42,38));
        for(int j=0;j<3;j++){
            float a=x-83+12*j;
            bar(a,0,a+2,floor,1.1f,ratio+9,j==1?rope:steel);
        }
        auto lamp=[&](float x,float y,float z,V c,float r){
            disc(x,y,r+1.47f,z,c*.32f);
            disc(x,y,r,z+.03f,c);
        };
        for(int i=0;i<5;i++){
            float x0=blade-38.f+i*11.41f;
            float height=61+41*rnd(i*74);
            float y=floor-67.f+11.4f*sinf(i*11.3f);
            float z=ratio+11.f+.41f*i;
            float width=i==4?10.1f:4.57f;
            if(i==3)continue;
            V reed=mix(V(228,257,287),V(307,337,381),rnd(i*9));
            rect(x0-1.77f,y-height-2,width+3.54f,height+6,z,V(37,49,65));
            rect(x0,y-height,width,height,z+.17f,reed);
            rect(x0+1.1f,y-height+3,1.34f,height-8,z+.191f,reed*1.4f);
            if(i==4){
                rect(x0,y-height*.49f,width,16.43f,z+.81f,V(217,57,11));
                rect(x0+3,y-height*.49f,2.4f,17.f,z+.82f,V(326,113,61));
                rect(x0-2,y+4,width+6,61,z+.7f,V(9,18,31));
                for(int j=0;j<8;j++){
                    float h=y+9+6.71f*j;
                    V tint=j==3?V(247,243,123):V(146,187,211);
                    float w=4.11f+4.1f*rnd(j*318);
                    bar(x0+2,h,x0+w,h+1,2.11f,z+1,tint);
                    if(j%3==0)lamp(x0+3,h,z+1.2f,tint*1.81f,2.37f);
                }
            }
        }
        // A brass trim around the visible opening reflects the opposite
        // storefront, with a raised row of bulbs and a glass counter.
        float door=x-89.f-4.7f*leaving;
        float foot0=floor-4;
        float fixture=ratio+12.67f;
        face(door,foot0-92,foot0,fixture,door+29,foot0-131,foot0+1,fixture+1,[&](float u,float v){
            float reflected=g((u-.11f)*8.01f)+g((u-.96f)*16);
            float band=g((v-.31f+.17f*u)*21);
            return V(91,68,58)+V(67,81,109)*reflected+V(71,91,88)*band+V(51,57,74)*sn(7*u,4*v,11);
        });
        bar(door-2,foot0-92,door+28,foot0-132,5.1f,fixture+1.1f,steel);
        bar(door+27,foot0-126,door+28,foot0-3,4.6f,fixture+2.1f,V(291,227,166));
        bar(door+2,foot0-41,door+28,foot0-47,7.31f,fixture+2.3f,V(443,348,277));
        for(int j=0;j<13;j++){
            V c=V(416,324,253)*(.8f+.39f*rnd(812*j));
            float y=foot0-8.f-j*8.87f;
            float x=door+26.1f+1.37f*rnd(39*j);
            lamp(x,y,fixture+2.7f,c,2.36f+1.99f*rnd(j*41));
        }
        for(int j=0;j<22;j++){
            float x=door+3+21*rnd(j*871);
            float y=foot0-8.f-rnd(88*j)*19.f;
            if(j%3==0)y-=63;
            V c=mix(V(223,186,151),V(452,337,291),rnd(j*611));
            lamp(x,y,fixture+2.61f+.013f*j,c,2.1f+2.51f*rnd(j*11));
        }
        float sign=x-111;
        float z=ratio+15;
        rect(sign-16,18-62*leaving,44,76,z,steel);
        poster(sign-14,21-62*leaving,39,69,z+.06f,[&](float u,float v){
            float a=hypotf((u-.39f)*1.31f,(v-.33f)*2.02f);
            float b=hypotf((u-.61f)*1.31f,(v-.33f)*2.02f);
            float mark=max(g((a-.246f)*32),g((b-.246f)*32));
            mark+=g((v-.63f)*59.f)+g((v-.71f)*61.f)+g((u-.51f)*32.f)*smooth(.33f,.48f,v);
            return mix(V(126,165,193),V(12,20,36),clamp01(mark));
        });
        bar(cross+14,208,cross+39,164,4,ratio+17,steel);
        bar(cross+21,198,cross+37,169,3,ratio+17.1f,ice);
        lamp(cross+38,168,ratio+18,ice*1.6f,2.3f);
        float directory=x-21;
        float foot=floor-6;
        int rows=16;
        float gap=(foot-room.h-9)/rows;
        face(directory-6,room.h+4,foot,ratio+14,directory+21,room.h-3,foot+4,ratio+15,[&](float u,float v){
            float q=fract(v*rows);
            float wash=smooth(.03f,.19f,min(u,1-u));
            float mark=glyph.row(u,(q-.02f)*1.06f,3,91+int(v*rows));
            V sign=mix(V(223,234,252),V(128,151,184),mark*.53f);
            V c=mix(V(94,132,174),sign,wash);
            if(q>.86f)c+=V(31,21,21);
            return c;
        });
        bar(directory+23,room.h-4,directory+23,foot,3.6f,ratio+15.31f,V(35,47,65));
        bar(directory-5,room.h+9,directory-5,foot,1.3f,ratio+15.37f,V(251,165,129));
        for(int i=0;i<17;i++){
            float y=foot-9-9.17f*i;
            float bx=x-31+3.1f*sinf(i*5.52f);
            V c=mix(V(183,112,94),V(292,247,183),rnd(i+671));
            lamp(bx,y,ratio+14.7f,c,1.8f+3*rnd(i+117));
            if(i%4==0||i==11)lamp(directory+18,y,ratio+16.31f,ice*1.51f,2.1f+3.43f*rnd(131*i));
        }
        for(int i=0;i<9;i++)lamp(directory-6+3.4f*i,foot-4.6f+2.73f*rnd(i*911),
            ratio+16.6f,V(227,176,153)*(.54f+.81f*rnd(i*3)),2.1f+2.6f*rnd(31*i));
        // A second line of small lamps, recessed on either side of the opening.
        for(int k:{1,4,5}){
            float a=room.at(k+1)-7;
            float depth=room.z(a)+3;
            for(int i=0;i<7;i++){
                V c=mix(V(221,159,127),V(324,281,247),rnd(i*9+k));
                float y=room.floor(a)-9-rnd(i*11+k)*82;
                float x=a+5.71f*rnd(81*i+k);
                lamp(x,y,depth+.01f*i,c*(1.2f+.71f*rnd(k+i)),1.21f+3.18f*rnd(i+153));
            }
        }
        // The far doorway sinks into a nearly unlit recess behind four
        // fluorescent strips and a low circular door knob.
        // The narrow vertical at the corner and the bright bank on the other
        // side of the recess are different lights, separated in depth. The
        // first passes behind her hair as the door on the right comes in.
        float turn=smooth(48.31f,49.03f,t)*smooth(54.53f,54.08f,t);
        float emerging=smooth(50.48f,52.14f,t);
        float nearPost=post+turn*(221+149*(1-emerging)+2.4f*g((t-51.13f)/.73f));
        float pz=room.z(post)+57+49*leaving;
        if(turn>.01f){
            float lamp=post-6.1f;
            float z=pz-22;
            float foot=S+1.11f*z;
            float granite=128+22*leaving;
            face(post-3,-73,foot-7,z-3,post+granite,-154,foot+24,z-2,[&](float u,float v){
                float grit=.31f*sn(34*u,129*v)+.44f*sn(79*u,347*v)+.49f*sn(134*u,471*v);
                V tint=mix(V(33,62,94),V(19,34,54),smooth(.31f,.59f,u));
                float corner=smooth(.19f,.08f,u);
                return tint*(.92f+grit-.54f*corner);
            });
            float clear=turn*smooth(50.89f,50.36f,t);
            rect(lamp,-132,8,foot+132,z+2,mix(V(13,21,35),V(169,201,231),clear));
            rect(lamp+1.3f,-132,3.4f,foot+132,z+3,mix(V(17,29,41),V(226,243,255),clear));
            float head=-2+31*g((t-50.17f)/.74f);
            rect(lamp-11,-68,22,head+76,z+4,V(16,23,36));
            rect(lamp-8,-66,17,head+66,z+5,mix(V(9,19,24),V(226,161,74),clear));
        }
        post=nearPost;
        float floorPost=S+1.11f*pz;
        float width=129.f+17*leaving;
        if(post-width-127<960){
            face(post-width-119,-361,floorPost-66,pz-35,post-width,-362,floorPost-17,pz-9,[&](float u,float v){
                float a=sn(149*u,482*v),b=sn(37*u,87*v);
                V granite=V(19,34,51)+V(17,38,48)*smooth(.41f,.024f,u);
                return granite*(.79f+.47f*a+.23f*b)+V(6,8,11)*g((u-.063f)*47);
            });
            wall(post-width,-141,floorPost-33,pz-7,post+122,-288,floorPost+27,pz-3,V(4,7,12));
            face(post-width+7,-25,floorPost-21,pz-6,post+17,-63,floorPost+12,pz-2,[&](float u,float v){
                float panel=smooth(.53f,.56f,v);
                float skim=g((.42f-u*.29f-v)*18)*smooth(.69f,.38f,u);
                V glass=V(3,6,11)+V(8,13,21)*smooth(.01f,.97f,u);
                glass+=V(12,17,24)*panel;
                glass+=V(38,24,19)*pow8(pos(sn(5*u,10*v)));
                glass+=V(13,24,31)*skim;
                return glass;
            });
            wall(post-width-2,5,floorPost-17,pz,post-width+16,0,floorPost-22,pz+1,V(5,9,16));
            float reveal=smooth(51.8f,52.9f,t);
            for(int i=0;i<4;i++){
                float a=post+12.f*i;
                float w=i==3?6:9;
                float b=floorPost+i*7;
                V ivory=i==1?V(179,213,244):V(139,186,222);
                if(i>1)ivory*=.057f+.943f*leaving;
                rect(a-2,-91,w+3,b+94,pz+3,steel);
                rect(a,-93,w,b+93,pz+3.2f,ivory*.99f);
                rect(a+.71f,-94,1.38f,b+94,pz+3.51f,ivory*1.34f);
                bar(a+w*.67f,b-7,a+w*.67f,b+7,2,pz+4,steel);
            }
            float knob=S+2-58*leaving;
            disc(post-2,knob,7.2f,pz+6,ice*1.1f);
            disc(post-4,knob,3.8f,pz+6.21f,ivory*.73f);
            float rise=-128+153*leaving;
            rect(post-5,rise-48,61,50,pz+7,V(17,19,28));
            poster(post-2,rise-46,54,44,pz+7.3f,[&](float u,float v){
                return mix(V(216,147,73),V(27,17,22),glyph.row(u,v,1,291));
            });
        }
        // Black parking marker on the pavement. Its moving contact and dark
        // specular reflection remain independent of the posts behind it.
        float xx=x+256+9*leaving;
        float base=room.floor(xx)+31-12*leaving;
        float r=(base-S)/1.11f;
        V center=place(xx,base,r);
        float h=1.04f-.19f*leaving;
        d.patch(18,10,[&](float u,float v){
            float a=TAU*u,rad=.207f*(1-v)+.057f*v;
            return center+V(rad*cosf(a),v*h,rad*sinf(a));
        },[&](V p,V n,float u,float v){
            return V(5,8,17)+V(13,18,23)*pow4(pos(n.x))*(.41f+.53f*v);
        },Gouraud{},true);
        d.orb(Mat().at(center+Y*h),V(.061f,.068f,.061f),12,8,flat(V(9,13,20)));
        d.orb(Mat().at(center+Y*.016f),V(.253f,.05f,.232f),17,8,flat(V(7,10,18)));
    }
    void colonnade()const{
        Arcade room(L);
        float x=room.x,h=room.h,post=L.exit;
        float far=room.at(0),right=1374;
        if(far>1024)return;
        auto depth=[&](float v){return room.z(v);};
        auto height=[&](float v){return room.canopy(v);};
        float size=room.scale,ratio=room.z(x);
        // Recesses have their own backplanes, not a single tiled surface.
        wall(far,-720,room.floor(far),depth(far)-13,right,-1440,room.floor(right),depth(right)-13,V(9,15,26));
        for(int n=0;n<13;n++)boutique(room,n);
        for(int i=0;i<13;i++){
            float a=room.at(i),w=room.width(i);
            float b=a+w*(i==9?.263f:.347f),c=a+w;
            if(a>1008||c<-31)continue;
            float z=depth(a),z1=depth(b),z2=depth(c);
            // Hand-cut granite. Flakes of quartz are picked up against dark
            // basalt, interrupted by honed edges and the occasional seam.
            auto block=[&](float a,float b,float lift,bool side){
                float top=height(a),foot=room.floor(a);
                float span=max(7.f,b-a),vertical=max(35.f,foot-top);
                face(a,top,foot,depth(a)+lift,b,height(b),room.floor(b),depth(b)+lift,[&](float u,float v){
                    float x=u*span*.74f,y=v*vertical*.83f;
                    float s=sn(x*1.51f,y*1.71f,i+27);
                    float mica=noise(x*.45f,y*.51f,i+14);
                    float p=sn(x*.24f,y*.19f,i+32);
                    float pebbles=pow4(mica)*(.33f+1.21f*pos(s));
                    float d=sn(x*.023f,y*.0131f,i+47);
                    V stone=side?V(51,68,91):V(17,26,42);
                    float bnc=smooth(.01f,.72f,u)*(i<6?.51f:.21f);
                    float reflection=smooth(.54f,.81f,mica)*smooth(.02f,.91f,v);
                    V tint=V(46,58,77)*(pebbles+.13f*reflection);
                    tint+=V(17,25,32)*(s*.49f+p*.14f+d*.16f);
                    stone*=.84f+.11f*d+(side?.17f:bnc)+.21f*sn(x*.16f,y*.17f,i+92);
                    stone+=tint*(side?.81f:.67f);
                    stone+=V(39,30,27)*g((u-1)*28)*smooth(.28f,.69f,v);
                    stone+=V(81,61,42)*g((v-.86f)*6)*g((u-.83f)*4)*(i<5?.28f:.08f);
                    stone*=1-.42f*smooth(.91f,1,v);
                    float lintel=smooth(1.9f,9,v*vertical);
                    float edge=g((u-.033f)*span*.51f);
                    return stone*(.48f+.52f*lintel)+V(29,36,47)*(side?edge:.41f*edge);
                });
            };
            block(a,b,.07f,true);block(b,c,.08f,false);
            bar(b,height(b),b,room.floor(b),.69f,z1+.22f,V(59,77,99));
            bar(c-.51f,height(c),c-.51f,room.floor(c),1.33f,z2+.23f,V(9,12,21));
            float ra=room.floor(a),rc=room.floor(c);
            wall(a,ra-6,ra+1,z+.11f,c,rc-7,rc+1,z2+.14f,V(11,18,31));
            bar(a,ra-6,c,rc-7,.84f,z2+.17f,V(41,52,65));
        }
        // Continuous street-level cornice, plate-glass fascia and frame.
        float start=x+14;
        face(start,height(start)-103*size,height(start)+4,depth(start)+4,
            right,height(right)-211*size,height(right)+4,depth(right)+4,[&](float u,float v){
            float shade=.84f+.1f*sn(9*u,4*v);
            V c=V(147,181,207)*shade;
            float code=fract(u*16.75f);
            float g=glyph.row(u,(v-.24f)*2.01f,17,1743);
            if(v>.21f&&v<.71f)c+=V(26,24,29)*g+V(44,42,51)*(u>.093f);
            if(u>.11f)c+=V(41,44,51);
            if(L.close&&u<.21f){
                float frost=.91f+.11f*sn(19*u,3*v,715);
                float board=smooth(.083f,.091f,u);
                float words=glyph.row((u-.015f)*13.71f,(v-.21f)*1.93f,3,991);
                V painted=V(157,191,224)*frost-V(67,56,39)*words;
                V lit=V(211,238,262)*frost+V(11,13,23)*g;
                c=mix(painted,lit,board);
            }
            if(code<.017f)c*=.61f;
            if(v>.92f)c*=.61f;
            if(v>.973f)c=V(12,21,32);
            return c;
        });
        float l0=room.at(6)+.47f*room.width(6),l1=room.at(7)+4;
        float hh=height(l0)+18;
        face(l0,hh,hh+63*size,depth(l0)+3.1f,l1,hh+1,hh+67*size,depth(l1)+3.1f,[&](float u,float v){
            V c=V(157,191,222)*(.87f+.2f*sn(3*u,4*v));
            float a=hypotf((u-.41f)*1.5f,(v-.28f)*2.5f);
            float b=hypotf((u-.26f)*1.92f,(v-.71f)*2.6f);
            float loop=max(g((a-.206f)*23),g((b-.214f)*21));
            float link=g((.91f*u+.54f*v-.63f)*27)*smooth(.22f,.36f,v)*smooth(.8f,.61f,v);
            float dot=g((u-.61f)*29)*g((v-.69f)*41);
            return mix(c,deep,clamp01(loop+link+dot))*smooth(1,.53f,u);
        });
        float rx=room.at(7)+.71f*room.width(7);
        float width=(room.at(9)-rx)*.91f;
        float low=h-68*size;
        float rtop=low-69*size;
        float delta=.37f*width;
        face(rx-6,rtop-6,low+11,depth(rx)+6,rx+width+8,rtop-delta-15,low-delta+8,depth(rx+width)+6,
            [&](float u,float v){return mix(V(12,18,31),V(103,89,85),g((v-.953f)*37));});
        face(rx,rtop,low,depth(rx)+7,rx+width,rtop-delta-7,low-delta,depth(rx+width)+7,[&](float u,float v){return emporium(u,v);});
        if(post<1040&&!L.close){
            float z=depth(post)+13;
            float foot=room.floor(post)+14;
            rect(post-6,-125,10,foot+128,z,V(37,55,78));
            rect(post-4,-126,6,foot+126,z+.03f,V(226,237,251));
            rect(post-2,-126,2,foot+125,z+.07f,V(271,293,333));
            rect(post-6,foot-31,9,30,z+.08f,V(82,104,124));
            bar(post-8,foot,post+8,foot,4,z+.13f,V(35,46,63));
            if(L.close)billboard(post-11,height(post)+39,20,53,z+.13f,3);
        }
        if(L.close)vestibule(room);
        float w=51*(L.close?size:1+.036f*(33-t));
        float up=h-w*2.96f;
        rect(x-w*.56f,up,w*1.13f,w*3.01f,ratio+26,V(95,111,133));
        poster(x-w*.5f,up+2,w,w*2.89f,ratio+27,arrows);
        rect(x-.55f*w,up+1,w*.056f,w*2.71f,ratio+28,V(217,136,131));
        rect(x-.48f*w,up+1,w*.013f,w*2.72f,ratio+28,ivory*.71f);
        if(!L.close){
            float amberX=x-72*size;
            lattice(amberX,up-72*size,23*size,108*size,ratio+27,25,5,V(202,135,34),V(33,15,21),1.f);
        }
    }
