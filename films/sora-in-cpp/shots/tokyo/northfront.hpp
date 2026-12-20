    // Street frontage opposite the arcade. Lighting is behind the glass layers.
    // Changes in perspective come from triangulated shop bays at different depths.
    float alongGlass()const{
        static const float west[][2]={{0,107},{3,56},{6,13},{8,7},{10,32},
            {12,98},{14,162},{16,201},{17,212},{18,208},{20,134},{22,28},
            {23,-36},{24,-81},{26,-146},{29,-239},{33,-337},{36.6f,-359}};
        return track(t,west)[0];
    }
    void northBlock()const{
        float x=alongGlass();
        if(L.close||x<-251)return;
        float k=W,r=42*k;
        float reach=smooth(9,17,t);
        float height=S-(87-22*reach)*k;
        float z=1.23f*r;
        float depthSpeed=.205f+.043f*reach;
        float slope=.29f+.024f*reach;
        float span=361*k;
        auto distance=[&](float px){return z+(x-px)*depthSpeed;};
        auto edge=[&](float px){return height+(px-x)*slope;};
        auto floorLine=[&](float px){return S+1.11f*distance(px);};
        float a=x-span;
        auto panel=[&](float l,float b,float high,float low,float dz,auto shader){
            float x0=x+l*k,x1=x+b*k;
            face(x0,edge(x0)-high*k,edge(x0)-low*k,distance(x0)+dz,
                 x1,edge(x1)-high*k,edge(x1)-low*k,distance(x1)+dz,shader);
        };
        face(a,-231,floorLine(a),distance(a),x,-61,floorLine(x),z,[&](float u,float v){
            V hue=V(5,13,24)+V(12,15,19)*(.57f+.43f*sn(13*u,24*v));
            return hue;
        });
        // Blue spandrel glass, a reflected blade sign and the metal bird grille.
        panel(-361,-2,401,68,.11f,[&](float u,float v){
            float h=fract(u*9.96f),bay=floorf(u*9.96f);
            float variation=rnd(117+int(bay));
            float flicker=sn(41*u,57*v);
            float sill=fract(v*23.3f-.73f*u);
            float shimmer=sn(36*u,23*v);
            float wave=.136f*shimmer+.109f*flicker;
            float line=fract(13.5f*u+.041f*sin(v*14));
            float board=g((line-.31f)*3.67f);
            float reflected=glyph.col(line,v*1.08f,6,int(bay)+89);
            float sheet=smooth(.13f,.6f,variation+.14f*wave);
            V c=V(11,22,38)*(.83f+.41f*variation+.31f*shimmer);
            c+=V(16,44,66)*sheet*(.71f+.31f*wave);
            c+=tint(int(bay)+3)*(board*(.12f+.19f*flicker+.33f*reflected));
            c+=V(42,67,91)*smooth(.091f,.016f,sill)*(.33f+.61f*sheet);
            c*=1-.73f*stroke(h-.064f,.029f);
            c+=V(39,57,67)*stroke(h-.102f,.013f);
            c*=.91f+.31f*flicker;
            return c;
        });
        panel(-361,-2,144,72,.31f,[&](float u,float v){
            float bay=fract(u*10);
            float pane=fract(v*9.2f);
            V metal=V(21,49,74)*(.96f+.46f*sn(u*57,v*11));
            metal+=V(13,22,39)*sin(PI*u*12);
            metal+=V(48,62,93)*stroke(bay-.081f,.013f);
            metal+=V(63,91,103)*g((pane-.57f)*12);
            metal*=1-.61f*stroke(bay-.038f,.037f);
            return metal;
        });
        panel(-361,-2,75,5,.54f,[&](float u,float v){
            float bay=fract(u*9);
            float line=fract(v*3.81f);
            V tile=V(55,76,99)*(.87f+.14f*u-.11f*v+.073f*sn(18*u,4*v));
            tile+=V(26,32,38)*g((u-.5f)*4.81f)*smooth(.14f,.91f,v);
            tile*=1-.66f*stroke(bay-.046f,.016f);
            tile+=V(64,73,78)*stroke(bay-.063f,.011f);
            if(u>.79f&&u<.85f&&v>.46f&&v<.68f){
                float m=glyph.row((u-.79f)/.06f,(v-.46f)/.22f,3,41);
                tile=mix(V(129,150,173),V(211,226,229),m);
            }
            if(v>.97f)tile*=.66f;
            return tile;
        });
        panel(-361,-2,6,-2,.72f,[&](float u,float v){
            return V(61,71,77)*(.21f+.91f*g((v-.16f)*11)+.77f*g((v-.69f)*13));
        });
        auto bay=[&](float l,float b,int kind,float amount){
            float a=x+l*k,c=x+b*k,A=distance(a)+amount,B=distance(c)+amount;
            face(a,edge(a),floorLine(a),A,c,edge(c),floorLine(c),B,[&](float u,float v){
                float grain=sn(u*36,v*57);
                float lamp=sn(u*17,v*16);
                float roll=fract(v*58);
                float bar=fract(u*2.6f);
                float safety=stroke(bar-.16f,.011f);
                V c(6,11,21);
                if(kind==0){
                    c=V(15,27,43)*(.97f+.19f*lamp+.06f*grain);
                    c+=V(17,29,37)*g((u-.29f)*1.8f)*(.31f+.41f*smooth(.21f,.86f,roll));
                    c*=1-.41f*stroke(roll-.03f,.25f);
                    if(u>.08f&&u<.29f&&v>.21f&&v<.33f)c=mix(V(168,54,73),V(247,229,221),
                        glyph.row((u-.08f)*4.76f,(v-.21f)*8.33f,2,24));
                }else if(kind==1){
                    float sheet=g((u-.41f)*1.37f);
                    c=V(46,54,67)+V(133,155,164)*(.68f+.32f*sheet);
                    c*=.88f+.19f*u+.081f*lamp;
                    if(v<.081f)c=V(91,103,108)+V(73,79,72)*g((v-.023f)*24);
                    if(v>.083f&&v<.22f)c+=V(53,56,56);
                    if(v>.19f&&v<.26f)c=V(43,51,62)*(.61f+.19f*lamp);
                    if(v>.22f&&v<.24f)c+=V(61,77,91);
                    if(v>.68f)c*=1-.41f*smooth(.68f,.95f,v);
                    if(v>.85f)c*=.66f+.26f*g((roll-.47f)*4);
                    c+=V(43,61,77)*safety;
                    c*=1-.71f*stroke(bar-.13f,.026f);
                    if(u>.16f&&u<.37f&&v>.51f&&v<.74f)
                        c=mix(c,V(19,48,78),glyph.col((u-.16f)*4.76f,(v-.51f)*4.35f,2,91));
                    c+=V(73,87,97)*g((v-.43f)*38);
                }else{
                    c=V(12,21,31)*(.87f+.43f*lamp+.19f*grain);
                    c+=V(42,54,67)*g((u-.81f)*14)*smooth(.81f,.17f,v);
                    c+=V(63,69,81)*g((v-.13f)*31)*g((u-.28f)*3);
                    c*=1-.56f*stroke(bar-.53f,.012f);
                }
                c*=1-.81f*smooth(.955f,.991f,v);
                return c;
            });
            for(float u:{a,c}){
                float ratio=distance(u)+amount+.19f;
                float top=edge(u)+2*k,bottom=floorLine(u);
                rect(u-2.3f*k,top,4.6f*k,bottom-top,ratio,V(7,12,21));
                rect(u-.77f*k,top,.97f*k,bottom-top,ratio+.11f,V(64,78,89));
            }
        };
        bay(-361,-251,2,.42f);bay(-251,-157,0,.51f);bay(-157,-53,1,.56f);bay(-53,-2,2,.72f);
        rect(x-8*k,-83,12*k,S+1.11f*z+83,z+2.1f,V(9,19,30));
        rect(x-8*k,-71,2*k,S+1.11f*z+71,z+2.3f,V(78,91,103));
        float next=x+101*k;
        float high=height+17*k;
        float low=S+39*k;
        face(x+7*k,high,low,r+.59f,next,high+28*k,S+28*k,r*.69f+.84f,[&](float u,float v){
            float line=fract(u*7.2f);
            float v1=v-.016f*sin(7*u);
            float ledge=fract(v1*6.1f);
            float shadow=smooth(.64f,.88f,v);
            V store=V(167,188,205)*(.87f+.14f*sn(u*12,v*14));
            store+=V(61,69,77)*g((v-.43f)*3.8f);
            store+=V(24,31,36)*stroke(ledge-.18f,.15f);
            store*=1-.61f*shadow;
            if(v<.092f)store=V(38,45,58);
            if(line<.079f||line>.946f)store*=.27f;
            if(line>.4f&&line<.77f&&v>.49f&&v<.65f)store*=.61f;
            return store;
        });
        for(int j=0;j<11;j++){
            float v=j/11.f;
            radiance(x+(8+97*v)*k,high+(6+27*v)*k,1.49f*k,r+1.21f,ivory);
        }
        float sign=L.lane-73*k;
        lattice(sign-79*k,S-278*k,14*k,136*k,r+11,154,5,V(16,42,61),white);
        lattice(sign-53*k,S-311*k,19*k,88*k,r+12,250,4,V(17,33,51),white*1.09f);
        lattice(sign-53*k,S-221*k,19*k,62*k,r+12,143,3,V(198,28,43),white);
        lattice(sign-53*k,S-157*k,19*k,93*k,r+12,244,4,V(20,32,41),ivory);
        lattice(sign-7*k,S-328*k,21*k,109*k,r+12.1f,43,4,V(178,24,57),white);
        lattice(sign-7*k,S-216*k,21*k,58*k,r+12.1f,367,2,V(29,174,107),ivory);
        lattice(sign-7*k,S-156*k,21*k,46*k,r+12.1f,368,3,V(238,104,46),white);
        poster(sign-33*k,S-82*k,36*k,35*k,r+13.6f,[&](float u,float v){
            return mix(white,V(249,77,82),glyph.row((u-.07f)*1.17f,v,2,91));
        });
        for(int i=0;i<6;i++){
            float a=sign+(-66+i*14)*k;
            float b=S-(111+4*i)*k;
            rect(a,b,4*k,5*k,r+13.7f,V(57,49,47));
            radiance(a+1.36f*k,b+5.61f*k,1.77f*k,r+13.8f,ivory);
        }
        float gate=S-139*k;
        bar(L.lane-69*k,gate,L.lane+79*k,gate+3,6*k,27*k,V(72,84,98));
        bar(L.lane-69*k,gate+24*k,L.lane+79*k,gate+25*k,4*k,27*k,V(89,101,113));
        for(float side:{-1.f,1.f}){
            float x0=L.lane+side*34*k;
            rect(x0-1,gate,3,11*k,28*k,V(111,117,124));
            disc(x0,gate+14*k,11*k,28.1f*k,V(158,157,153));
            disc(x0,gate+14*k,8*k,28.2f*k,ivory*1.1f);
        }
    }
