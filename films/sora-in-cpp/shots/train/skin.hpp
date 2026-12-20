#pragma once
// Compact implicit skin modeller. Sweep tapered volumes along each articulated
// digit and fuse the fields at the metacarpals. Surface nets let the fingers meet
// with narrow soft occlusion creases instead of hard primitive intersections.
struct SkinSculpt{
    struct Cell {float d=70; V color;};
    struct Ball { V p; float r; };
    struct Bone { float x,y,z,r; };
    V low;
    int nx,ny,nz;
    float step,z0;
    vector<Cell> field;
    SkinSculpt(V corner,V ext,float zbase,float dx=.88f):low(corner),
      nx(int(ext.x/dx)+1),ny(int(ext.y/dx)+1),nz(int(ext.z/dx)+1),
      step(dx),z0(zbase),field(nx*ny*nz){}
    int index(int x,int y,int z)const{return x+nx*(y+ny*z);}
    V point(int x,int y,int z)const{return low+V(x,y,z)*step;}
    void volume(std::initializer_list<Bone> knots,float vertical,V color,float fusion,float nail=.0f,bool pads=true){
        vector<Ball> b;
        for(auto& a:knots)b.push_back({{a.x,a.y,a.z},a.r});
        struct Span{
            V a,tan;
            float length,r,dr,at,freq;
        };
        vector<Span> seg;
        V lo=V(1e5f),hi=V(-1e5f);
        int count=static_cast<int>(b.size());
        int steps=5;
        V prev;float last=0;
        for(int j=0;j<count-1;++j)for(int k=0;k<=steps;++k){
            if(j&&k==0)continue;
            float a=float(k)/steps;
            auto d=b[max(0,j-1)],e=b[j],f=b[j+1],g=b[min(count-1,j+2)];
            V p=bez(e.p,e.p+(f.p-d.p)/6,f.p-(g.p-e.p)/6,f.p,a);
            p.z/=vertical;
            float r=mix(e.r,f.r,fade(a));
            if(k||j){
                V delta=p-prev;
                seg.push_back({prev,delta,1.f/max(.001f,dot(delta,delta)),last,r-last,
                    float(j*steps+k-1)/((count-1)*steps),1.f/((count-1)*steps)});
            }
            V pos(p.x,p.y,p.z*vertical);
            lo=vmin(lo,pos-V(r+fusion+6));hi=vmax(hi,pos+V(r+fusion+6));
            prev=p;last=r;
        }
        V iLo=(lo-low)/step,iHi=(hi-low)/step;
        for(int iz=max(0,int(iLo.z));iz<=min(nz-1,int(iHi.z+1));iz++)
         for(int iy=max(0,int(iLo.y));iy<=min(ny-1,int(iHi.y+1));iy++)
          for(int ix=max(0,int(iLo.x));ix<=min(nx-1,int(iHi.x+1));ix++){
            V p=point(ix,iy,iz);p.z/=vertical;
            float dist=1000,t=0,side=0;
            for(auto h:seg){
                V v=p-h.a;
                float u=sat(dot(h.tan,v)*h.length);
                V d=v-h.tan*u;
                float r=h.r+h.dr*u;
                float nd=sqrtf(dot(d,d))-r;
                if(nd<dist){
                    dist=nd;t=h.at+h.freq*u;
                    side=(d.x*h.tan.y-d.y*h.tan.x)*sqrtf(h.length)/r;
                }
            }
            if(dist>fusion+10)continue;
            Cell& old=field[index(ix,iy,iz)];
            float melt=pads?fusion*mix(1.f,.24f,smooth(.25f,.72f,t)):fusion;
            if(dist>old.d+melt)continue;
            V tone=color;
            if(pads&&fabsf(dist)<fusion+9){
                float crease=ga((t-.408f-.013f*side)/.014f)+.58f*ga((t-.436f-.015f*side)/.009f)+.54f*ga((t-.751f-.013f*side)/.014f);
                tone*=.95f-.093f*crease+.08f*ga((t-.8f)/.22f);
                float plate=smooth(1.23f,.69f,sq((t-.94f)/.093f)+sq((side-.09f)/.76f))*nail;
                tone+=V(8,1.6f,3.2f)*plate;
                tone+=V(11,8,6)*(ga((t-.977f)/.017f)*plate);
                tone+=V(8,8,6)*(ga((t-.912f)/.047f,(side-.19f)/.27f)*plate);
            }
            float w=sat(.5f+.5f*(old.d-dist)/melt);
            float web=smooth(.05f,.44f,t)*smooth(1.f,.78f,t);
            float contact=pads?ga((old.d-dist)/(1.12f+.49f*melt))*.47f*web:0;
            old.d=mix(old.d,dist,w)-melt*w*(1-w);
            old.color=mix(old.color,tone,w)*(1-contact);
          }
    }
    float dist(V v)const{
        V q=(v-low)/step;
        int x=int(q.x),y=int(q.y),z=int(q.z);
        if(x<0||y<0||z<0||x>=nx-1||y>=ny-1||z>=nz-1)return 11;
        int i=index(x,y,z),j=i+nx*ny;
        float a=q.x-x,b=q.y-y;
        auto at=[&](int k){
            return mix(mix(field[k].d,field[k+1].d,a),mix(field[k+nx].d,field[k+nx+1].d,a),b);
        };
        return mix(at(i),at(j),q.z-z);
    }
    // Localized keratin plate conforming to the extracted pad. Find the front
    // intersection in the same implicit volume used to generate the digit.
    void nail(Mesh& out,V xy,float ru,float rv,float theta,V colour,float gloss=1){
        float c=cosf(theta),s=sinf(theta);
        auto project=[&](float u,float v){
            float x=xy.x+ru*c*u-rv*s*v,y=xy.y+ru*s*u+rv*c*v;
            V p(x,y,low.z+step);
            float maxZ=low.z+(nz-2)*step;
            while(p.z<maxZ){
                float d=dist(p);
                if(d<.019f)break;
                p.z+=std::clamp(d*.69f,.063f,3.6f);
            }
            float d=dist(p);
            p.z+=std::clamp(d,-.21f,.31f);
            float bulge=sat(1-sq(u)-sq(v));
            p.z-=.18f+.41f*bulge;
            return anchor(x,y,z0+p.z*z0/F);
        };
        out.grid(42,15,[&](float t,float v){
            float a=2*PI*t;
            float u=cosf(a),w=sinf(a);
            u=u*v/std::pow(abs(u)+.01f,.17f);
            w=w*v/std::pow(abs(w)+.01f,.24f);
            w*=.83f-.15f*u;
            V q=project(u,w);
            float cut=ga((u+.61f)/.18f,w/.51f);
            float wet=ga((w+.29f+.27f*u)/.19f,(u-.14f)/.63f);
            float tip=ga((u-.81f+.21f*w*w)/.1f,w/.71f);
            float striae=(noise(u*2.1f,w*13)-.46f);
            V tone=colour*(.93f-.15f*u+.08f*striae-.31f*smooth(.76f,1,v));
            tone+=V(5,4,8)*cut+V(13,9,7)*(gloss*wet)+V(9,6,3)*tip;
            return Node{q,tone};
        });
    }
    void extract(Mesh& out,V light=V(-.32f,-.61f,-.72f)){
        vector<U> cells(field.size(),~0u);
        int offsets[8]={0,1,nx,1+nx,nx*ny,nx*ny+1,nx*ny+nx,nx*ny+nx+1};
        for(int iz=0;iz<nz-1;++iz)for(int iy=0;iy<ny-1;++iy)for(int ix=0;ix<nx-1;++ix){
            int id=index(ix,iy,iz);
            int mask=0;
            for(int k=0;k<8;++k)mask|=(field[id+offsets[k]].d<0)<<k;
            if(mask==0||mask==255)continue;
            V sum,color;int qty=0;
            for(int k=0;k<8;++k)for(int a:{1,2,4})if(!(k&a)){
                Cell p=field[id+offsets[k]],q=field[id+offsets[k+a]];
                if((p.d<0)==(q.d<0))continue;
                float t=p.d/(p.d-q.d);
                sum+=V((k&1)+(a==1?t:0),(k>>1&1)+(a==2?t:0),(k>>2&1)+(a==4?t:0));
                color+=mix(p.color,q.color,t);++qty;
            }
            V p=point(ix,iy,iz)+sum*(step/qty);
            auto deriv=[&](V u){return dist(p+u)-dist(p-u);};
            V n=norm(V(deriv(X*.92f),deriv(Y*.92f),deriv(Z*.92f)));
            float diffuse=sat(dot(n,light));
            V half=norm(light-Z);
            float spec=std::pow(sat(dot(n,half)),28.f);
            float ao=0;
            for(V dir:{n,n+.55f*X,n-.55f*X,n+.55f*Y,n-.55f*Y}){
                float v=dist(p+dir*4.f)/4.f;
                float w=dist(p+dir*9.f)/9.f;
                ao+=.2f*sat(v*.65f+w*.35f);
            }
            // A broad overhead source is partly blocked by the neighboring finger
            // at a joint. Its warmer fill survives in the creases.
            V axis=norm(light);
            float occl=0;
            for(V ray:{axis,axis+.49f*X,axis-.53f*X,axis+.26f*Y}){
                float d1=dist(p+n*.4f+ray*2.4f);
                float d2=dist(p+n*.4f+ray*6.1f);
                float d3=dist(p+n*.4f+ray*12.2f);
                occl+=.25f*smooth(-1.41f,1.04f,min(d1,min(d2,d3)));
            }
            float energy=(.46f+.51f*diffuse)*(.36f+.69f*ao)*(.66f+.34f*occl);
            V c=color*(energy/qty)+V(5.9f,4.3f,3.7f)*spec;
            c+=V(3.21f,.57f,.14f)*(1-occl)*ao;
            float pore=noise(p.x*.57f+p.z*.11f,p.y*.53f)-.52f;
            float mottling=noise(p.x*.096f,p.y*.13f+p.z*.04f)-.46f;
            c+=V(8.4f,4.3f,2.85f)*pore+V(7.8f,3.f,2.1f)*mottling;
            V world=anchor(p.x,p.y,z0+p.z*z0/F);
            cells[id]=out.add(world,c);
            auto emit=[&](int a,int b){
                if(cells[id-a]!=~0u&&cells[id-b]!=~0u&&cells[id-a-b]!=~0u)
                    out.quad(cells[id],cells[id-a],cells[id-a-b],cells[id-b]);
            };
            if(ix&&iy&&iz){
                if(((mask>>1)^mask)&1)emit(nx,nx*ny);
                if(((mask>>2)^mask)&1)emit(1,nx*ny);
                if(((mask>>4)^mask)&1)emit(1,nx);
            }
        }
    }
};
