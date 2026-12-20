#pragma once
#include "truck.hpp"
#include "fault.hpp"

// Two overlapping beds catch the morning sun obliquely. The weathered
// upper face carries loose soil, the polished shale below is very dark.
struct EasternRib {
    static float bed(float s,float d,float station,float width,float tilt,float power){
        float offset=s-station+d*tilt;
        return step(width,width*.27f,fabsf(offset))*power;
    }
    static V shade(V c,float x,float s,float d,float incidence,float exposure,int mat){
        float area=window(216.f,240.f,314.f,346.f,s)*step(.56f,4.37f,d);
        if(area<.001f)return c;
        float dip=fbm(s*.13f+.073f*d,d*.069f,4,.58f);
        float angle=d+.42f*noise(d*.62f,s*.27f);
        float slope=s+.147f*d+.61f*dip;
        float twist=.29f*noise(d*.13f,s*.51f)+.082f*noise(d*.64f,s*1.13f);
        float strain=slope+twist;
        float grain=fbm(.7f*angle+.29f*strain,1.13f*strain-.17f*angle,4,.57f);
        float shaft=fbm(.15f*angle,2.72f*strain,5,.55f);
        float streak=fbm(.61f*angle,6.72f*strain+.47f*shaft,3,.67f);
        float cracks=step(.134f,.026f,fabsf(frac(1.27f*strain+.23f*shaft)-.47f));
        float bare=bed(strain,d,295.14f,8.32f,-.14f,.83f)
           +bed(strain,d,278.54f,6.54f,-.23f,.97f)
           +bed(strain,d,254.19f,7.41f,-.14f,.69f)
           +bed(strain,d,239.91f,10.2f,.21f,.92f);
        float fissure=bed(strain,d,288.16f,4.47f,-.26f,.98f)
           +bed(strain,d,266.2f,4.62f,-.23f,.91f)
           +bed(strain,d,249.11f,4.27f,-.091f,.92f);
        float rind=step(-.21f,.19f,.47f*grain+.29f*streak+.31f*shaft+.43f*dip);
        float age=step(.24f,-.23f,sinf(x*.21f+s*.19f)+.61f*grain);
        V slab=mix(V(102,93,87),V(163,152,125),rind);
        V wash=mix(V(122,100,86),V(182,136,84),age);
        V soil=mix(slab,wash,.61f*step(.27f,.64f,incidence));
        float mineral=mat==EARTH?.46f:(mat==GRANITE?.21f:.11f);
        float eroded=step(.18f,.43f,grain+.64f*dip);
        V stone=mix(slab,soil,mineral);
        stone+=V(1,.981f,.907f)*(27*grain+31*shaft+21*streak-16*cracks);
        stone=mix(stone,V(91,105,68),.48f*eroded);
        float sun=(.61f+.39f*exposure)*step(-.16f,.94f,incidence);
        float light=sat(.127f+.61f*sun+.14f*exposure+.21f*bare-.21f*fissure);
        float warmth=step(22.f,9.6f,d);
        float strength=.24f+.32f*bare+.16f*warmth;
        if(mat==SCHIST)strength*=.36f;
        V color=mix(c,stone*light,sat(strength)*area);
        float wedge=step(.09f,.82f,fissure+.24f*shaft);
        color*=1.f-area*(.61f*wedge+.19f*cracks);
        float contour=Fault::reach(s,d);
        if(contour>.0001f){
            Fault::Cross line(d,s);
            float slope=step(.04f,.83f,incidence);
            float crease=step(.13f,.83f,line.bed+.29f*line.wear+.34f*dip+.21f*streak);
            float seam=step(.39f,.75f,line.face+.44f*line.wear+.22f*grain);
            float warm=step(-.163f,.41f,noise(.089f*s,.23f*d)+.49f*dip);
            float lichen=step(-.24f,.37f,grain+.31f*dip+.171f*shaft+.15f*streak);
            float field=window(264.f,278.f,293.f,307.f,s)*step(11.f,16.f,d);
            V soil=mix(V(113,94,88),V(184,145,96),warm);
            V growth=mix(V(85,89,46),V(165,168,95),warm);
            V gravel=mix(soil,growth,lichen*.61f);
            float sun=.334f+.46f*exposure+.21f*slope;
            float mica=step(-.31f,.43f,.4f*line.wear+.26f*grain+.28f*streak+.18f*shaft);
            V bank=gravel*sun*(.77f+.31f*mica+.14f*field);
            V polished=mix(V(4,3,11),V(61,48,46),mica*mica)*(.81f+.13f*slope+.21f*exposure);
            float erosion=fbm(rind*1.38f+s*.37f,d*.14f,4,.63f);
            float spill=step(.12f,.469f,.62f*grain+.42f*dip+.47f*erosion+.31f*streak);
            crease*=1.f-.71f*spill;
            bank+=V(1.f,.97f,.88f)*(37*shaft+32*streak+21*erosion+19*grain);
            bank*=.84f+.31f*slope-.31f*step(.25f,.52f,-erosion-.5f*grain);
            float highlight=step(.23f,.59f,.56f*shaft+.44f*line.wear+.37f*streak+.17f*grain);
            polished+=V(61,54,49)*(highlight*sun);
            polished*=1.f-.56f*seam;
            float composite=sat(.44f*contour+.23f*field+.12f*lichen);
            color=mix(color,bank,composite*contour);
            color=mix(color,polished,sat(.93f*crease+.73f*seam)*contour);
            float shadow=window(226.f,237.f,249.f,257.f,s+d*.209f+dip);
            color*=1.f-.37f*shadow*(1.f-exposure);
            float rib=window(217.f,229.f,242.f,253.f,s)*step(17.f,9.f,d);
            float dark=step(.17f,.47f,.63f*erosion+.21f*streak+.43f*grain);
            color*=1.f-.37f*dark*contour-.31f*rib;
            float breakage=window(238.f,256.f,295.f,312.f,s)*step(12.f,6.f,d);
            color*=1.f-.43f*breakage*step(.54f,.07f,incidence);
            // Below the fin, the resistant seams are almost black in
            // grazing light. Between them lies a smoother ochre apron.
            float exposed=window(244.f,263.f,301.f,322.f,s)*step(4.f,11.f,d);
            float fault=s-.12f*d+.93f*dip+.21f*grain;
            float joint=window(283.f,285.f,287.2f,291.f,fault)
                       +window(267.f,271.f,273.f,276.f,fault)
                       +window(254.f,256.f,258.f,261.f,fault);
            float ledge=step(11.f,6.f,d)+.52f*step(11.f,19.f,d);
            float scarp=step(.18f,.76f,joint+.29f*line.wear+.19f*erosion);
            float sunbleach=window(282.f,289.f,299.f,311.f,s)*step(16.f,29.f,d);
            color=mix(color,V(69,62,63)*(.52f+.21f*streak+.31f*shaft),exposed*.44f*scarp*ledge);
            color+=V(23,24,29)*exposed*(.52f*slope+.84f*sunbleach)*step(.12f,.63f,incidence);
            float scale=1.f+.28f*grain+.18f*erosion;
            color*=mix(1.f,scale,.76f*exposed);
        }
        return color;
    }
};
