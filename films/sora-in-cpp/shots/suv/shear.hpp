#pragma once
#include "shot.hpp"

// The silt passing round the passenger wheel is stretched by the sharp
// pressure jump just outside the mud flap. A thin rolling sheet of fines
// forms adjacent to the wider turbulent plume. Its windward surface sees
// nearly the whole solar disc until it rolls into the wake.
struct FineSheet {
    float x,y,sx,sy,roll,charge,rag;
    float curtain=0.f,lip=0.f,splay=0.f,fold=0.f,slab=0.f;
    float turbulence=0.f;
    FineSheet(const Shot& sh,float d){
        float v=road.velocity(sh.t);
        float age=d/(.58f*v+1.48f+.37f*d);
        float release=sh.t-age,base=road.distance(release)+.785f;
        float full=step(.27f,1.56f,d);
        float stir=window(7.48f,7.95f,8.48f,8.91f,release)
                  +window(11.16f,11.68f,14.79f,15.47f,release);
        float thin=window(5.19f,5.91f,7.13f,7.89f,release);
        float last=window(15.09f,15.64f,16.35f,17.61f,release);
        float lateral=window(17.03f,17.69f,18.36f,19.02f,release);
        float gap=window(12.03f,12.61f,13.41f,14.31f,release);
        float wind=window(9.71f,10.31f,10.75f,11.34f,release);
        float flutter=noise(base*.21f,31.5f)+.38f*noise(base*.73f+13.1f,67.f);
        float whip=noise(base*.19f,143)+.31f*noise(base*.52f,117);
        float outer=step(1.33f,3.34f,d);
        float lane=step(19.79f,17.41f,release)*step(4.34f,5.11f,release);
        float impulse=.214f*v+1.29f+.57f*whip+.66f*gap;
        // Dust released with an upward impulse quickly settles to a
        // slower terminal speed as it loses contact with the tread.
        float drag=5.71f;
        float loft=(1.f-expf(-drag*age))/drag;
        float rise=impulse*loft+.94f*age-.76f*age*age;
        float yaw=road.angle(base+.28f)-road.angle(sh.s+.78f);
        float drift=.19f*d*yaw+age*(.29f*flutter-.37f*gap-.27f*thin+.34f*lateral);
        float wave=1.78f*d+3.38f*release;
        float shape=.81f+.47f*stir;
        x=.841f+drift+full*(.033f*whip+.019f*sinf(wave));
        x+=outer*(.069f-.12f*gap+.19f*lateral);
        y=.091f+rise*(.847f+.19f*stir)+full*(.086f*flutter-.083f*thin);
        sx=1.f/(.037f+.011f*d+.051f*outer+.033f*age*whip);
        sy=1.f/(.069f+.059f*d+.064f*outer+.032f*age*flutter);
        roll=.13f+.27f*cosf(wave)+.28f*whip;
        rag=.79f+.57f*outer+.33f*thin+.25f*lateral;
        float fuel=.151f+.41f*thin+.43f*stir+.31f*last+.18f*lateral+.42f*wind;
        fuel*=.91f+.51f*flutter+.35f*whip;
        charge=fuel*shape*lane*window(.17f,.42f,1.79f,2.96f,d)*5.79f;

        // On the hard section the outermost row of tread ejects a sheet
        // from the top of the rear quadrant. Shear bends the sheet inward.
        // A gust catches the thin edge first, then the thicker inboard side.
        curtain=window(11.18f,11.47f,14.59f,15.31f,sh.t-.21f*age);
        float lee=window(12.04f,12.78f,13.82f,14.52f,release);
        float dry=window(12.39f,12.58f,12.72f,12.82f,sh.t-.27f*age);
        float onset=window(11.07f,11.26f,11.72f,12.21f,sh.t);
        float beat=noise(release*7.21f,91.07f)+.43f*noise(release*13.87f,161);
        float twist=noise(release*4.75f,60.82f)+.27f*noise(release*19.3f,34);
        float inward=.083f+.054f*lee+.023f*step(13.5f,14.46f,release);
        float wake=step(.43f,1.64f,d);
        float lipDrift=(.041f+.081f*outer)*whip+.049f*twist*wake+.039f*beat*outer;
        lip=.951f-inward*d+lipDrift+.013f*flutter;
        float inject=.356f+.079f*flutter+.022f*beat;
        float up=.163f*v*(1.f-expf(-5.6f*age))/5.6f;
        float luff=inject+up+.193f*age+.04f*twist;
        float thickness=.064f+.048f*d+.019f*outer+.049f*beat;
        float depth=.064f+.022f*d+.017f*outer;
        splay=.12f+.14f*whip+.077f*beat;
        fold=.15f+.48f*outer+.26f*twist;
        slab=1.f/depth;
        turbulence=.271f+.372f*wake+.54f*outer;
        float weight=(.91f+.14f*twist+.19f*beat)*(1.f-.61f*dry+.41f*onset);
        float trail=window(.209f,.473f,3.25f,4.47f,d)*(6.43f-1.93f*wake)*weight;
        charge*=1.f-.59f*window(14.91f,15.31f,17.13f,17.63f,sh.t);
        x=mix(x,lip,curtain);
        y=mix(y,luff,curtain);
        sx=mix(sx,1.f/max(.04f,thickness),curtain);
        sy=mix(sy,slab,curtain);
        charge=mix(charge,trail,curtain);
    }
    float density(V p,float u,float v,float w)const{
        if(charge<.0001f)return 0;
        float a=(p.x-x)*sx,b=(p.y-y)*sy;
        if(fabsf(a)>3.2f||fabsf(b)>3.8f)return 0;
        float curve=roll*b-.21f*b*b;
        a-=curve+rag*(.93f*u+.64f*v);
        b+=rag*(.51f*w+v);
        float edge=step(2.91f,.02f,a*a+.64f*b*b);
        float ordinary=edge*max(.2f,1.f+rag*(u+v+.67f*w));
        if(curtain<.001f)return ordinary*charge;
        // The windward face is a thin, sharply lit curl. On its inner
        // face the entrained powder gradually joins the large vortex.
        float dz=(p.y-y)*sy;
        float wr=(p.x-x)*sx;
        float wall=wr-.049f*dz-turbulence*.183f*(u+.41f*v);
        float by=dz+splay*wr+fold*(.14f*wr*wr-.251f)+turbulence*(w+.29f*v);
        float side=step(.19f,-.184f,wall)*step(-2.93f,-1.01f,wall);
        float ridge=step(2.29f,.17f,by*by);
        float billow=max(.047f,1.f+turbulence*(1.36f*u+1.31f*v+1.76f*w));
        return charge*mix(ordinary,side*ridge*billow,curtain);
    }
};
