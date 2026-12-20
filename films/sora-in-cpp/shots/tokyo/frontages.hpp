    // Shop interiors and the glazed street elevation, repeated by frontage type.
    // The lights and mullions extend into the reflected camera as physical surfaces.
    static float stroke(float x,float w){return smooth(w,w*.41f,abs(x));}
    static V tint(int key){
        constexpr V colors[]={{255,236,202},{186,232,245},{199,205,201},{252,185,116},{227,102,51},{211,208,244}};
        return colors[(key%6+6)%6];
    }
    void window(float left,float top,float floor,float r,float right,float top1,float floor1,float r1,int seed,int style,int bays)const{
        if(left>965||right<-4||left>=right)return;
        face(left,top,floor,r,right,top1,floor1,r1,[&](float u,float v){
            float l=u*bays,index=floorf(l),x=fract(l);
            float key=rnd(seed+int(index)*711);
            float Y=v+.029f*sinf(index*3.4f);
            float shift=(Y-.5f)*.23f;
            float a=fract((l+shift)*1.96f);
            float k=fract((l-shift)*7.11f);
            float row=fract(Y*7);
            float odd=rnd(int(l*7)+seed*181);
            float ledge=g((row-.065f)*29);
            float ceiling=smooth(.23f,.01f,v);
            float edge=g((x-.97f)*32)+g((x-.03f)*48);
            float interior=smooth(.087f,.26f,v)*smooth(.96f,.78f,v);
            float floorLight=g((v-.91f)*21);
            float downlight=g((v-.151f)*58)*smooth(.07f,.12f,x)*smooth(.98f,.87f,x);
            float trim=.54f+.18f*(key-.5f)+.14f*sn(l*3.5f,v*4.2f);
            V shell=V(21,28,37)*(1+.61f*sn(l*11,v*19));
            V color=tint(seed+int(index))*.47f;
            V glass=V(19,32,42)*(1+.3f*sn(l*5.3f,v*6));
            V contents=V(18,24,31);
            if(style==0){
                // Cold counters, brushed lift doors and soft fluorescent strips.
                contents=mix(V(107,144,166),V(228,246,251),.53f+.26f*key+.16f*sn(l*9,v*6));
                contents*=.67f+.37f*v;
                contents-=V(41,47,48)*(stroke(a-.1f,.049f)+.41f*stroke(k-.8f,.062f));
                if(v>.53f&&v<.89f&&key>.34f){
                    contents+=V(46,54,52)*ledge;
                    float box=smooth(.1f,.25f,k)*smooth(.98f,.84f,k)*smooth(.19f,.48f,row);
                    contents=mix(contents,tint(int(l*7)+int(Y*7)*9+seed)*(.48f+.54f*odd),box*.64f);
                }
                contents+=V(95,107,115)*g((v-.39f)*26);
            }else if(style==1){
                // Warm open shop. Shelves step back behind a dark glass frame.
                V plaster=V(173,134,101)*(trim+.21f);
                contents=mix(plaster,V(48,39,45),.16f+.31f*smooth(.11f,.32f,x));
                contents+=V(37,32,26)*sn(l*8,v*13);
                if(v>.29f&&v<.83f){
                    float product=fract(l*11.61f+floorf(Y*7)*.33f);
                    float bottle=smooth(.09f,.22f,product)*smooth(.96f,.84f,product)*smooth(.11f,.36f+.4f*odd,row);
                    contents=mix(contents,tint(int(l*11.61f)+int(Y*7)*13+seed)*(.29f+.66f*odd),bottle*.89f);
                    contents+=V(61,50,42)*ledge;
                }
                contents+=V(156,122,82)*g((v-.347f)*117);
                contents+=V(114,83,59)*g((x-.7f)*5)*g((v-.54f)*4);
                contents+=V(147,111,75)*g((v-.87f)*81);
                contents*=1-.66f*g((x-.324f)*63);
                contents+=V(29,43,72)*g((x-.328f)*25);
            }else if(style==2){
                // Closed shutter. Wet metal, vents, security frame and side latch.
                float ridge=fract(v*52.4f);
                float slat=.23f*smooth(.37f,.9f,ridge)-.37f*g((ridge-.16f)*5.1f);
                contents=V(33,47,66)*(.89f+slat+.14f*sn(l*5,v*8));
                contents+=V(45,51,53)*g((x-.27f)*4)*smooth(.4f,.83f,v);
                contents*=1-.55f*g((x-.93f)*31);
                contents+=V(31,44,64)*g((x-.945f)*51);
                interior=1;
            }else{
                // Bright windows in the amber corner building under the cinema sign.
                V warm=mix(V(231,99,19),V(321,247,112),key);
                float rail=fract(v*10+shift*.14f);
                float cross=smooth(.06f,.19f,a)*smooth(.96f,.87f,a);
                contents=warm*(.71f+.36f*trim+.2f*sn(l*8,v*18));
                contents+=V(54,66,72)*cross*ledge;
                contents*=1-.61f*g((rail-.37f)*18);
                contents*=1-.24f*smooth(.63f,.94f,a)*smooth(.31f,.87f,row);
                if(v<.32f)contents=mix(contents,tint(seed+int(index))*1.04f,.73f);
                interior=1;
            }
            float flash=stroke(k-.45f,.07f)+stroke(a-.76f,.026f);
            contents+=V(31,48,67)*flash*smooth(.14f,.79f,v);
            V c=mix(shell,contents,interior);
            float mirrorSign=g((a-.25f)*15)*smooth(.65f,.31f,v);
            c+=tint(seed+7)*mirrorSign*trim*.28f;
            if(style!=2)c+=V(201,181,152)*(floorLight*.43f+downlight);
            if(style<2){
                if(v<.095f)c=shell+V(56,57,53)*ceiling;
                float fixture=smooth(.16f,.24f,x)*smooth(.87f,.77f,x);
                c+=V(215,212,197)*g((v-.08f)*152)*fixture;
            }
            c=mix(c,glass,edge*.93f);
            if(x<.016f||x>.969f)c=V(11,18,27);
            if(x>.942f&&x<.965f)c+=V(72,77,79);
            if(v>.978f)c=V(13,18,26)+V(19,22,24)*sn(l*19,v*9);
            return c;
        });
        bar(left,top,right,top1,2.2f,min(r,r1)+.3f,V(32,37,43));
    }
    void lattice(float x,float y,float w,float h,float r,int code,int rows,V bg,V ink,float glow=1)const{
        if(x>961||x+w<-1||y>540||y+h<-20)return;
        rect(x-1.7f,y-1.8f,w+3.4f,h+2.6f,r-.02f,V(21,23,27));
        wall(x+w,y,y+h,r-.03f,x+w+max(1.1f,w*.19f),y-1,y+h-2,r-.08f,V(49,58,73));
        poster(x,y,w,h,r,[&](float u,float v){
            float a=smooth(.025f,.096f,min(u,1-u));
            float b=smooth(.019f,.044f,min(v,1-v));
            float light=(.93f+.14f*g((u-.5f)*2.1f))*(.96f+.08f*sn(u*3,v*7));
            float mark=glyph.col((u-.055f)*1.12f,(v-.036f)*1.08f,rows,code);
            if(code%4==1&&v<.165f){
                float ring=hypotf(u-.49f,(v-.085f)*h/w);
                mark=clamp01(g((ring-.31f)*17)+g((ring-.19f)*17));
            }
            V sign=mix(bg,ink,mark);
            return mix(V(72,79,88),sign*light*glow,.67f+.33f*a*b);
        });
        rect(x-.66f,y,.77f,h,r+.038f,V(163,168,176));
    }
    void radiance(float x,float y,float size,float z,V tint)const{
        if(x<-15||x>975||y>548||y<-97)return;
        float radius=size;
        disc(x,y,radius*1.41f,z,tint*.47f);
        disc(x,y,radius,z+.03f,tint);
        disc(x,y,radius*.49f,z+.05f,tint*1.4f);
    }
    void farLights(float center,int id)const{
        Dice R{unsigned(id)};
        for(int side:{-1,1}){
            for(int j=0;j<20;j++){
                float q=(j+1)*.049f;
                float x=center+side*W*(8+94*q+13.f*(R()-.5f));
                float r=(6.7f+12.1f*q)*W;
                float y=S-(13+(70+85*R())*q)*W;
                float w=(2.1f+8.61f*q)*W;
                float h=(12+76*q)*W;
                int key=(id+41*j+side*3);
                V bg=R()>.52f?white:R()>.58f?rose:blue;
                V ink=bg.x>255?mix(midnight(),V(75,112,147),R()):ivory;
                lattice(x,y,w,h,r+.64f,key,3+key%3,bg,ink,.88f+.43f*R());
                float loY=S-W*(8+47*q);
                float height=25*W*q;
                rect(x-1.1f,loY,w*1.24f,height,r+.88f,V(23,32,42));
                for(int i=0;i<6;i++){
                    float fx=x+side*R()*w*1.37f,fy=loY+R()*height;
                    V color=(R()>.33f?ice:ivory)*(.64f+R()*.96f);
                    radiance(fx,fy,(.61f+R()*(.67f+1.41f*q))*W,r+.9f+.19f*R(),color);
                }
            }
        }
        // Small overhead sign and the distant cool arcade.
        for(int i=0;i<24;i++){
            float x=center+(R()-.5f)*67*W;
            float y=S-(7+26*R())*W;
            radiance(x,y,(.57f+.97f*R())*W,11.47f*W,tint(id+i)*1.37f);
        }
        float k=id==1902?1.f:.68f;
        float mid=S-49*W*k;
        rect(center-23*W*k,mid,46*W*k,9.7f*W*k,15.41f*W,blue);
        for(int j=0;j<9;j++){
            float a=center+(-21+j*4.8f)*W*k;
            rect(a,mid+1.1f,2.96f*W*k,6.21f*W*k,15.49f*W,j%5?ice*1.32f:rose);
        }
    }
    static constexpr V midnight(){return {8,19,35};}
#include "northfront.hpp"
    void cinema()const{
        float x=L.corner,k=W,r=39*W;
        float y=S+1.11f*r;
        window(x-99*k,S-57*k,y-13*k,r*.76f+1,x-4*k,S-43*k,y,r+.72f,411,1,5);
        window(x-3*k,S-56*k,y,r+.73f,x+53*k,S-50*k,y-1,r*.98f+.82f,163,1,4);
        window(x+53*k,S-53*k,y-1,r*.98f+.77f,x+151*k,S-41*k,S+31*k,r*.71f+.9f,156,0,5);
        window(x+49*k,S-317*k,S-64*k,r*.98f+.18f,x+145*k,S-242*k,S-42*k,r*.69f+.19f,91,3,5);
        for(int i=0;i<6;i++){
            float dx=(54+17*i)*k;
            float h=(32+7*i)*k;
            float rr=r*(.97f-.051f*i)+.74f;
            bar(x+dx,S-366*k+h,x+dx,S-46*k,1.21f*k,rr,V(61,42,33));
            bar(x+dx+1.72f*k,S-284*k+h,x+dx+1.72f*k,S-53*k,.9f*k,rr+.15f,V(255,219,178));
        }
        for(int j=0;j<9;j++){
            float yy=S-279*k+j*25*k;
            float width=98*k;
            bar(x+49*k,yy,x+146*k,yy+(61-4*j)*k,2.5f*k,r+.68f,V(70,56,48));
            for(int i=0;i<5;i++){
                float u=(.5f+i)/5;
                radiance(x+49*k+width*u,yy+(8+u*(61-4*j))*k,(1.89f+.61f*rnd(j*37+i))*k,r+.74f,j%3?ivory*1.09f:V(219,137,55));
            }
        }
        // Window rails run behind the slab billboard.
        float left=x-104*k;
        for(int z=0;z<6;z++){
            float yy=S-(293-28*z)*k;
            bar(left,yy+38*k,x-49*k,yy+5*k,1.7f*k,r*.78f,V(26,38,57));
            for(int i=0;i<3;i++){
                float xx=left+(i*16+2)*k;
                rect(xx,yy+(21-i*9)*k,13*k,13*k,r*.79f,V(32,50,71));
                rect(xx+3,yy+(23-i*9)*k,6*k,7*k,r*.8f,V(103,135,161)*(.47f+.51f*rnd(i*6+z)));
            }
        }
        // Lit shallow counter and tenant placards.
        for(int j=0;j<9;j++){
            float dx=(j-4)*18*k;
            float top=S-(65-abs(j-4)*1.91f)*k;
            float rr=r+1.04f+.1f*j;
            rect(x+dx-6*k,top,17*k,4*k,rr,V(14,26,37));
            radiance(x+dx,top+3.7f*k,1.91f*k,rr+.08f,ivory);
            if(j%3==1)rect(x+dx,top+4*k,2.6f*k,90*k,rr,V(31,34,39));
        }
        lattice(x-125*k,S-223*k,12*k,135*k,r*.84f+.41f,953,5,V(231,238,238),V(93,135,137));
        lattice(x-109*k,S-237*k,15*k,176*k,r*.91f+.5f,233,6,V(182,216,218),white);
        lattice(x-82*k,S-190*k,11*k,86*k,r+.6f,482,4,V(18,27,35),white);
        lattice(x+52*k,S-324*k,14*k,193*k,r+2.f,651,7,V(199,31,12),white);
        lattice(x+69*k,S-152*k,14*k,96*k,r+2.5f,418,4,V(246,254,261),V(163,57,52));
        lattice(x+119*k,S-255*k,18*k,141*k,r+2.2f,342,5,V(247,151,53),ivory);
        lattice(x+121*k,S-114*k,12*k,83*k,r+2.2f,572,4,V(24,35,43),white);
        // Vertical bulb tree and circular shop emblem, with a jointed bracket.
        for(int j=0;j<4;j++)radiance(x+76*k,S-(152-14*j)*k,(j==3?9:6.2f)*k,r+4,ivory);
        for(float side:{-1.f,1.f}){
            float xx=x+(34+side*18)*k;
            bar(x+34*k,S-250*k,xx,S-272*k,2.6f*k,r+1.75f,grey);
            radiance(xx,S-272*k,3.21f*k,r+1.82f,ice);
        }
        // Lightbox lettering at the base and side of the white wall.
        face(x-54*k,S-163*k,S-130*k,r+.16f,x-1*k,S-190*k,S-132*k,r+.41f,[&](float u,float v){
            float ink=glyph.row(u,v,3,62);
            return mix(V(232,240,243),V(211,137,143),.77f*ink);
        });
        rect(x+1*k,S-84*k,52*k,17*k,r+1.f,V(15,29,35));
        poster(x+4*k,S-83*k,45*k,13*k,r+1.2f,[&](float u,float v){
            return mix(V(16,31,41),V(113,145,159),glyph.row(u,v,4,521));
        });
        window(x-24*k,S-42*k,S+39*k,r+1.67f,x+17*k,S-41*k,S+39*k,r+1.68f,712,0,3);
    }
    void bicycle(float x,float y,float s,float ratio,int seed)const{
        V wheel=V(7,12,18),spoke=V(89,96,108),frame=seed%3?V(139,71,62):V(135,131,122);
        for(int side:{-1,1}){
            float cx=x+s*side*9.8f,cy=y-8*s;
            float lx=cx+5.3f*s,ly=cy;
            for(int j=1;j<=19;j++){
                float a=TAU*j/19;
                float tx=cx+5.3f*s*cosf(a),ty=cy+8.1f*s*sinf(a);
                if(j%2)bar(cx,cy,tx,ty,.41f*s,ratio,spoke);
                bar(lx,ly,tx,ty,1.72f*s,ratio+.17f,wheel);
                bar(lx,ly+1,tx,ty+1,.39f*s,ratio+.26f,spoke);
                lx=tx;ly=ty;
            }
            disc(cx,cy,1.1f*s,ratio+.28f,spoke);
            bar(cx,cy,x-2*s,y-18*s,1.37f*s,ratio+.31f,frame);
            bar(cx,cy,x+1*s,y-9*s,1.16f*s,ratio+.32f,frame);
        }
        bar(x-3*s,y-19*s,x+7*s,y-16*s,1.8f*s,ratio+.33f,frame);
        bar(x+10*s,y-8*s,x+7*s,y-24*s,1.1f*s,ratio+.42f,spoke);
        bar(x+3*s,y-25*s,x+14*s,y-23*s,1.8f*s,ratio+.55f,wheel);
        rect(x-7*s,y-21*s,7*s,2*s,ratio+.62f,wheel);
        rect(x+5*s,y-19*s,10*s,6*s,ratio+.63f,V(35,39,47));
        rect(x+6*s,y-17*s,8*s,.61f*s,ratio+.79f,spoke);
        disc(x-10*s,y-15*s,1.26f*s,ratio+.78f,rose);
    }
    void eastSide()const{
        float x=L.shop,k=W,r=53*W;
        float left=L.other+37*k;
        float landing=S+1.11f*r;
        if(left>968||x<-101)return;
        float edge=x-16*k;
        window(left+59*k,S-76*k,S+45*k,r*.79f+.6f,edge,S-103*k,landing,r+.01f,361,2,2);
        float door=x+3*k;
        if(!L.close)window(door,S-109*k,landing,r+1.1f,door+174*k,S-157*k,landing+23*k,r*1.54f,263,1,4);
        else{
            float lead=L.banner-95;
            float access=lead-75;
            float depthDoor=28,base=S+1.11f*depthDoor;
            face(door,S-271,landing,r,lead,S-396,base,depthDoor,[&](float u,float v){
                float n=sn(17*u,27*v);
                float bay=fract(u*3.1f);
                float line=fract(v*14);
                V front=V(20,32,47)*(.93f+.19f*n);
                if(v<.51f)front+=V(18,37,52)*pow4(pos(sn(u*16,v*7)));
                if(bay<.17f)front*=.47f;
                if(line<.071f)front*=.61f;
                if(v>.71f)front=V(21,36,51)*(.81f+.11f*sinf(v*1231));
                return front;
            });
            lattice(lead-17,S-343,19,212,depthDoor+16,42,7,ice*1.71f,deep,.97f);
            lattice(lead-21,S-159,19,192,depthDoor+16.1f,44,9,deep,ivory,.81f);
            for(int h=0;h<7;h++)
                radiance(lead+4,S+17-13*h,2.56f+1.87f*rnd(817+h),depthDoor+17.1f,ivory*1.61f);
        }
        for(int i=0;i<6;i++){
            float a=(i+.3f)/6.f;
            float xx=mix(left+36*k,edge,a);
            float yy=S-k*(95+39*a);
            float rr=r*(.78f+.19f*a)+.73f;
            rect(xx,yy,1.37f*k,120*k,rr,V(86,92,96));
            if(i%2==0)rect(xx-1.4f,yy-42*k,2.8f*k,51*k,rr,V(41,54,64));
        }
        bar(left+33*k,S-83*k,edge,S-123*k,9*k,r+.8f,V(29,38,48));
        bar(left+33*k,S-80*k,edge,S-120*k,1.87f*k,r+.92f,V(128,134,139));
        rect(left+51*k,S-86*k,8*k,129*k,r+.99f,V(16,26,41));
        rect(left+52*k,S-86*k,1.67f*k,129*k,r+1.09f,V(85,99,111));
        // Overhanging ironwork, red lamps and shop placards.
        lattice(left+1*k,S-304*k,21*k,165*k,r+.71f,452,5,V(202,19,32),ivory);
        lattice(left+6*k,S-124*k,16*k,79*k,r+.78f,72,4,V(254,239,205),deep);
        lattice(left+34*k,S-225*k,11*k,73*k,r+.84f,265,4,V(14,28,39),white);
        lattice(left+32*k,S-111*k,17*k,118*k,r+.87f,615,6,V(28,39,52),white);
        bar(left-4*k,S-160*k,left+67*k,S-173*k,2.61f*k,r+1.6f,V(69,85,97));
        for(int j=0;j<6;j++){
            float yy=S-(159+2*j)*k;
            float xx=left+(8+j*11)*k;
            radiance(xx,yy,1.74f*k,r+2.2f,j%4?ivory:rose);
        }
        for(int j=0;j<2;j++)bicycle(left+(28+17*j)*k,S+(45+2*j)*k,k*(1.07f+.14f*j),r+1.43f+j*.91f,j+3);
        // Hinges and overhead conduits of the warm side entrance.
        for(int j=0;j<4;j++){
            float xx=door+43*k*j;
            float top=S-(108+11*j)*k;
            bar(xx,top,xx,landing+6*j,2.38f*k,r+1.94f+j*.1f,V(56,51,53));
            rect(xx+4*k,landing-(36+j*3)*k,1.3f*k,17*k,r+3,V(194,183,169));
            radiance(xx+14*k,top+12*k,2.94f*k,r+3.1f,ivory);
        }
    }
    void signalPoles()const{
        float x=L.lantern,k=W,y=L.bulb,r=43*k;
        // The central hanging lamp has a curved brass cantilever rather than a mast through it.
        for(int j=0;j<17;j++){
            auto cantilever=[&](float v){
                return bez(V(x-23*k,y-14*k),V(x-24*k,y+26*k),
                           V(x-8*k,y+42*k),V(x-1.f*k,y+12*k),v);
            };
            V a=cantilever(j/17.f),b=cantilever((j+1)/17.f);
            bar(a.x,a.y,b.x,b.y,4.8f*k,r+1.38f,V(62,36,27));
            bar(a.x-.64f,a.y,b.x-.64f,b.y,1.51f*k,r+1.51f,V(235,163,99));
        }
        for(int j=0;j<4;j++){
            float a=x+(-11+j*7)*k;
            radiance(a,y-3.2f*k,1.6f*k,r+1.72f,V(254,118,37));
        }
        for(int j=0;j<12;j++){
            float xx=x+(11+5*j)*k;
            float yy=y-66*k;
            rect(xx,yy,3.8f*k,12.9f*k,r+3.3f,ice*(.91f+.31f*rnd(83+j)));
            radiance(xx,yy+6*k,1.14f*k,r+3.4f,ivory);
        }
        float y2=S-132*k;
        float gate=L.lane;
        for(float side:{-1.f,1.f}){
            float post=gate+side*71*k;
            rect(post-2.5f*k,y2-18*k,5*k,173*k,r*.66f,V(53,63,68));
            rect(post-1*k,y2-18*k,1*k,168*k,r*.68f,V(132,152,154));
            disc(gate+side*34*k,y2+6*k,9.4f*k,r*.74f,V(78,89,96));
            disc(gate+side*34*k,y2+6*k,7.1f*k,r*.77f,V(244,236,216));
            radiance(gate+side*34*k-2.1f,y2+2*k,2.42f*k,r*.79f,ivory);
        }
        // Small white exit boards caught high against the sky.
        float high=S-440*k;
        float u=gate+128*k;
        bar(gate-19*k,high+40*k,u,high+54*k,5*k,r*.52f,V(43,62,81));
        rect(u-34*k,high+35*k,61*k,39*k,r*.58f,V(21,31,44));
        poster(u-32*k,high+38*k,57*k,34*k,r*.61f,[&](float a,float b){return mix(deep,white*1.17f,glyph.row(a,b,2,49));});
    }
