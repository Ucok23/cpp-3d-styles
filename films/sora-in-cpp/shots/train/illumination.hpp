#pragma once
// Irradiance on a deforming passenger. The principal sources span the two rows
// of windows, a fluorescent strip and the light reflected off the floor. Their
// visibility is integrated over each extended emitter in neutral head space.
// The resulting per-vertex coefficients can be reweighted as the train moves.
struct FaceLighting{
    struct Light{
        V n,skin,local;
        V direct;
        float surround=0,occlusion=0,spec=0;
    };
    struct Response {
        V red,green,blue,ambient,oil;
    };
    struct Exposure{
        float strip,side,fill,bounce,spec;
    };
    vector<Light> skin;
    vector<Response> baked;
    int nx=0,ny=0;
    static constexpr int K=880;
    void vertex(V normal,V local,V tint){
        skin.push_back({normal,tint,local,V(),0,0,0});
    }
    static float visibility(const Image<float>& depth,V p){
        if(p.x<2||p.y<2||p.x>K-3||p.y>K-3)return 1;
        // Around thin strands test depths separately before filtering, to keep
        // a few dark samples from blackening an entire shadow footprint.
        int x=p.x,y=p.y;
        float s=p.x-x,t=p.y-y;
        auto v=[&](int i,int j){return smooth(1.73f,.31f,depth(i,j)-p.z);};
        return mix(mix(v(x,y),v(x+1,y),s),mix(v(x,y+1),v(x+1,y+1),s),t);
    }
    void prepare(const Mesh& mesh,V pivot,int gx,int gy){
        nx=gx+1;ny=gy+1;
        if(skin.size()!=size_t(nx*ny))std::abort();
        // Fluorescent tube, cool right window, return from the left, low fill.
        static const V aims[]={V(-.13f,-.77f,-.58f),V(.77f,-.23f,-.67f),V(-.83f,-.24f,-.55f),V(.19f,.78f,-.62f)};
        Raster light(K,K);
        light.jitterX=light.jitterY=0;
        constexpr int samples=13;
        for(int src=0;src<4;++src){
            V aim=norm(aims[src]);
            V ex=norm(cross(aim,Y)),ey=norm(cross(ex,aim));
            for(int j=0;j<samples;++j){
                float radius=sqrtf((j+.5f)/samples);
                float theta=2.399963f*j+1.7f*src;
                float a=radius*cosf(theta),b=radius*sinf(theta);
                V l=norm(aim+ex*(a*(src==0?.86f:.63f))+ey*(b*(src==0?.13f:.54f)));
                V d=norm(cross(l,Y)),e=norm(cross(d,l));
                auto lightpos=[&](V p){
                    V q=p-pivot;
                    return V(K*.5f+dot(q,d)*2.77f,K*.5f+dot(q,e)*2.77f,650+dot(q,l));
                };
                light.invZ.fill(0);
                light.draw(mesh,[&](Node n){return Node{lightpos(n.p),V()};});
                for(size_t i=0;i<skin.size();++i){
                    auto& s=skin[i];
                    if(s.local.z>=2)continue;
                    V p=mesh.vertices[i].p;
                    V nd=norm(s.n);
                    float v=visibility(light.invZ,lightpos(p+nd*.26f));
                    float q=sat(dot(nd,l)*.83f+.17f);
                    float heat=q*sqrtf(v)*(.95f+.05f*v)/samples;
                    if(src==0)s.direct.x+=heat;
                    if(src==1)s.direct.y+=heat;
                    if(src==2)s.direct.z+=heat;
                    if(src==3)s.surround+=heat;
                    s.occlusion+=v*(.25f/samples);
                    V view=norm(-p);
                    float spec=sat(dot(nd,norm(view+l)));
                    float density=dot(l,nd);
                    float coat=std::pow(spec,36.f)*.52f+std::pow(spec,112.f)*.65f;
                    s.spec+=coat*v*sat(density)*(src==0?1.6f:src==3?.12f:.43f)/samples;
                }
            }
        }
        // A short diffusion approximation. Scatter in the vascular deeper layer
        // farther than in the epidermis. The two kernels share the mesh topology.
        auto scatter=[&](int r){
            vector<Light> a=skin,b=a;
            for(int pass=0;pass<2;++pass){
                for(int y=0;y<ny;++y)for(int x=0;x<nx;++x){
                    int at=x+y*nx;
                    if(skin[at].local.z>4)continue;
                    float sum=0,up=0,out=0;
                    V irradiance;
                    for(int i=-r;i<=r;i++){
                        int id=pass?x+nx*std::clamp(y+i,0,ny-1):std::clamp(x+i,0,nx-1)+y*nx;
                        V q=skin[id].local-skin[at].local;
                        float w=ga(float(i)/(r*.78f))*ga(len(q)/(r*1.56f));
                        irradiance+=a[id].direct*w;
                        sum+=w;up+=a[id].surround*w;out+=a[id].occlusion*w;
                    }
                    b[at].direct=irradiance/sum;b[at].surround=up/sum;b[at].occlusion=out/sum;
                }
                std::swap(a,b);
            }
            return a;
        };
        auto deep=scatter(6),fine=scatter(2);
        baked.resize(skin.size());
        for(size_t i=0;i<skin.size();++i){
            const auto& a=skin[i]; auto& dst=baked[i];
            V p=a.local;
            V z=a.skin;
            float oil=.41f+.61f*gxy(p.x,p.y,0,20,13,25)+.49f*gxy(fabsf(p.x),p.y,44,16,21,15);
            float occlusion=.33f*a.occlusion+.40f*fine[i].occlusion+.27f*deep[i].occlusion;
            V warm=mix(fine[i].direct,deep[i].direct,.76f);
            V green=mix(a.direct,fine[i].direct,.68f);
            V blue=mix(a.direct,fine[i].direct,.42f);
            dst.red=V(warm.x,green.x,blue.x)*z*V(.344f,.32f,.29f);
            dst.green=V(warm.y,green.y,blue.y)*z*V(.319f,.329f,.391f);
            dst.blue=V(warm.z,green.z,blue.z)*z*V(.239f,.251f,.281f);
            float low=.399f+.214f*occlusion;
            low*=.87f+.19f*smooth(-.12f,.73f,-a.n.z);
            dst.ambient=z*(low+.089f*fine[i].surround);
            dst.oil=V(14,10,7)*(oil*a.spec);
        }
        vector<Light>().swap(skin);
    }
    Exposure meter(float t,float yaw,float pitch)const{
        // The forward carriage window falls into shadow before the rear door.
        float wall=smooth(96,123,t)*smooth(157,136,t);
        float relight=smooth(123,136,t)*smooth(146,139,t);
        float crossing=smooth(116,127,t)*smooth(137,129,t);
        return {1+.05f*relight+.16f*pitch,
                1.09f-.21f*wall+.31f*relight-.54f*yaw,
                1.05f-.17f*wall+.20f*relight+.32f*yaw,
                1-.084f*crossing+.046f*relight,
                1-.16f*wall+.39f*relight};
    }
    V develop(size_t i,const Exposure& g)const{
        const auto& x=baked[i];
        return x.red*g.strip+x.green*g.side+x.blue*g.fill+x.ambient*g.bounce+x.oil*g.spec;
    }
};
