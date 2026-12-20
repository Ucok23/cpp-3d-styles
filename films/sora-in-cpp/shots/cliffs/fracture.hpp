#pragma once
// Bedding, conjugate joints and a low seam of dark iron oxide. Each set has
// its own orientation and strike. Adjacent shear planes offset one another.
struct Joint{
 float displacement,seam,cut,grain,flank;
};
inline float quartzZone(V p){
 return S(-17.f,-11.7f,p.x+.07f*(p.z-12)+.041f*(p.y-231))*S(29,19,p.x)*S(298,268,p.y);
}
inline Joint layeredRock(V p,float quartz,float scale=1){
 float x=p.x,y=p.y,z=p.z;
 float broad=fb(p*.071f+V(24.8f),3);
 float tilt=fb(p*.143f+V(10.7f),4);
 float chip=fb(p*.641f,3);
 float slip=.27f*atan_step(17*tilt);
 float a=mix(x+.37f*z+.092f*y,x-.30f*z-.064f*y,quartz);
 float b=mix(x-.76f*z-.16f*y,x+1.37f*z+.12f*y,quartz);
 float c=mix(z+.23f*x-.089f*y,.16f*x+.27f*y-.22f*z,quartz);
 float thin=mix(1.f,.33f,quartz);
 a+=.34f*atan_step(21.f*sinf(b*1.12f+.17f*tilt))+.12f*chip+(.93f*tilt+2.21f*broad+slip)*thin;
 b+=thin*(.46f*tilt+1.92f*broad)+.14f*chip;
 c+=(2.48f-1.86f*quartz)*broad+(.77f-.42f*quartz)*tilt+.19f*chip+.18f*slip;
 float bedding=.58f*quartz+.48f*S(-.16f,.87f,tilt+.19f*broad);
 float u=a*mix(.191f,.27f,quartz)/scale,v=b*.14f/scale,h=c*.276f/scale;
 float layer=frac(u+.5f)-.5f;
 float split=frac(v+.5f)-.5f;
 float ledge=frac(h+.5f)-.5f;
 float open=bell(layer*14)*(.52f+.48f*S(.28f,-.21f,tilt)+.26f*quartz);
 float crosscut=bell(split*16)*(.29f+.52f*S(-.34f,.49f,broad+.31f*chip));
 float bed=bell(ledge*13)*(.15f+.55f*S(-.34f,.34f,tilt));
 float joint=open+crosscut+bed*(.53f-.09f*quartz);
 float sheets=S(.14f,.73f,broad-.47f*tilt)*bell(10*ridges(u*1.76f+.056f*broad));
 float flake=.37f*atan_step(21*layer)+.26f*atan_step(29*split);
 flake+=.34f*atan_step(18*ledge)-.71f*layer-.49f*split-.64f*ledge;
 float rough=.39f*tilt+.26f*fabsf(tilt)+.16f*chip+.23f*slip+.16f*fabsf(chip);
 float uplift=rough+flake*(.58f+.52f*bedding)-.62f*joint-.23f*sheets;
 float shade=1-sat(.46f*joint+.25f*sheets);
 float vein=bell((layer-.094f)*12)*(.16f+.34f*bedding)+.16f*bell((split-.078f)*11.f);
 return {uplift,shade,joint,vein,flake};
}
