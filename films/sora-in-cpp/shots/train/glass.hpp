#pragma once
// A tempered double window held between elastic rubber beads. Units are mm.
// The central flex is below a millimetre but specular rays see twice the angle.
// Normal gradients, camera translation and the four interfaces jointly move
// the principal and ghost returns across the reflected scene.
struct Pane{
    struct Ray{
        float x,y,outerX,outerY,flare;
    };
    float dx,dy,depth,bow,tilt;
    explicit Pane(const Shot& s){
        float span=s.right-s.left;
        depth=469.f*1260.f/max(1090.f,span);
        dx=.5f*(s.left+s.right)-579;
        dy=.5f*(s.top+s.bottom)-314;
        tilt=s.tilt-.059f;
        bow=.92f+.068f*sinf(s.f*.193f)+.071f*sinf(s.f*.081f)+.097f*ga((s.f-122)/7);
    }
    Ray reflected(float u,float v,float inverse)const{
        float ku=u-dx,kv=v-dy;
        float scale=depth/F;
        float x=(ku+kv*tilt)*scale,y=(kv-ku*tilt)*scale;
        float tx=x/251,ty=y/136;
        float r2=tx*tx+ty*ty;
        // Derivative of the broad polish, with the oblique residual from the
        // rollers. The clear field has different curvatures along the two axes.
        float wx=.000714f*tx*(1-.69f*ty*ty);
        float wy=.00129f*ty*(1-.86f*tx*tx);
        float a=sinf(.0257f*x+.0094f*y+.72f);
        float b=cosf(.013f*x-.028f*y+1.27f);
        float c=sinf(.083f*x+.0391f*y+2.76f);
        float ox=.00064f*a+.00039f*b+.00019f*c;
        float oy=.00023f*a-.00067f*b+.00011f*c;
        float pressure=bow*sat(.07f+.48f*r2);
        float nx=wx*pressure+ox*.36f;
        float ny=wy*pressure+oy*.29f;
        float parallax=1-std::clamp(depth*inverse,0.f,.97f);
        float q=2.f*F*parallax;
        float oblique=1+sq(u/F)+sq(v/F);
        float z=q*oblique;
        float second=.94f+bow*(.24f+.38f*r2);
        float x0=nx*z,y0=ny*z;
        float x1=x0+z*second*(ox-.41f*wx+.00042f);
        float y1=y0+z*second*(oy-.67f*wy-.00032f);
        return {x0,y0,x1,y1,.91f+.07f*a+.033f*b};
    }
};
