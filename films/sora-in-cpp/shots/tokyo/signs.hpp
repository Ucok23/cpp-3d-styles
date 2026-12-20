#pragma once
#include "optics.hpp"

#include <string_view>
// Hand-built kana and kanji for the electric lightboxes. The small paths below
// are brush strokes in a sixteen-unit square. No system text renderer is used.
struct Lettering {
    struct Sign {char32_t character;const char* strokes;};
    static constexpr Sign signs[]={
      {U'キ',"34b3 28c6 6289989d"},
      {U'前',"4264 c2a4 14e4 272d 27676e5d 2969 2b6b 989c c6cead"},
      {U'堂',"8184 3254 c3a4 2624d4d6 5558 55b5b8 68b8 888d 4bcb 2ede"},
      {U'館',"314143 314214 272d 27575a 2959 2a5a 2c5b6d 9183 7375 73d3d5 979d 97c7ca 9aca 9bdcdd 9ddd"},
      {U'町',"232c 23737c 2878 2c7c 535b 83e3 b3be9d"},
      {U'ッ',"3659 6789 c6b99c6e"},
      {U'東',"2383d3 818e 353a 35c5ca 37c7 3aca 782b1d 88bded"},
      {U'京',"7182 13e3 4548 45b5b8 48b8 888e6d 5a3d1d aaec"},
      {U'日',"333d 33c3cd 38c8 3ccc"},
      {U'本',"14e4 818e 842b1c 84cadd 5aba"},
      {U'大',"15e5 8286573b1d 87abcdee"},
      {U'中',"252b 25d5db 2ada 818f"},
      {U'田',"232d 23d3dd 28d8 838d 2ddd"},
      {U'山',"818d 252dcd d5dd"},
      {U'千',"c132 17e7 838e"},
      {U'光',"8187 2345 d3b5 17e7 677a4c1e 9a9deeea"},
      {U'三',"23d3 47b7 1ded"},
      {U'金',"81351a 81c5e6 45b5 27d7 858e 3a5c cabc 1ded"},
      {U'上',"728d 76c6 1ded"},
      {U'駅',"252d 23a3 26a6 29a9 2c9c8e 5a53 1d2c 4c4e 6c6e b2b8ad b2e2e8 b7e7 c8dbee"},
      {U'店',"7182 23e3 23291e 7689 76d6 595d 59c9cd 5dcd"},
      {U'屋',"23281d 23d3d6 26d6 38d8 68a8 786aba a8cc 8a8d 4bcb 3ece"},
      {U'食',"813517 81c5e7 7384 45b5b9 454e7c 47b7 49b9 799dce bdac"},
      {U'酒',"1333 1738 3a1e 53e3 666d 66d6dd 8a83 b3ba 66ba b8ca 69d9 6bdb 6ddd"},
      {U'米',"818f 2345 c3a5 17e7 872c1d 87cbed"},
      {U'花',"13e3 5155 a1a5 577716 4337 47e7 776f 989eedea d99c"},
      {U'茶',"13e3 5155 a1a5 853717 85b7e8 3aca 878e 6b3d 9bcd"},
      {U'夜',"7283 13e3 571a 464e 948869 87d7cabb9d 898bce aaab"},
      {U'木',"15e5 818e 853b1c 85cbed"},
      {U'天',"33c3 16e6 838a5c1e 87acee"},
      {U'北',"1656 1b5a 515e a1adfeea e5a8"},
      {U'南',"13e3 8186 262e 26d6debd 5779 a7a9 49b9 4bbb 898d"},
      {U'新',"4142 1252 2464 2537 5557 1767 494d 1969 3a1c 5a6c d283 838b7d 87e7 b7be"},
      {U'宿',"7282 2533d3d5 554a 454e 66d6 96a8 888d 88d8dd 8bdb 8ddd"},
      {U'和',"6213 451d 1466 434e 475a 9293 94d4dc 949d 9cdc"},
      {U'人',"8287583b1d 87abce"},
      {U'会',"813517 81b5e7 46b6 19e9 796b4dcd b9de"},
      {U'社',"2132 145412 2444 4619 454e 4659 818d 76e6 6ded"},
      {U'友',"1434d4 625817 6667b7ba7d4e 698cde"},
      {U'楽',"1335 1644 6454 548489 5484 5686 5888 7124 a3c5 d3b5 a6d8 1aea 898e 7a4d1e 8abdee"},
      {U'魚',"723617 53a391 454a 45c5ca 48c8 4aca 858a 3c2e 6b6e 9bae cbde"},
      {U'火',"8286583b1d 87abce 2347 d4a7"},
      {U'水',"818d6d 2676 674a1c 83b9ed d5a7"},
      {U'口',"232d 23d3dd 2cdc"},
      {U'小',"818d6e 563b2c b6dbe9"},
      {U'門',"222e 226267 2464 2767 9297 92d2dedd 94d4 97d7"},
      {U'広',"7182 33d3 33391e 856b4dcd aaee"},
      {U'月',"333a2e 33c3ceac 37c7 3aca"},
      {U'青',"13e3 8187 35c5 17e7 494e 49b9be 4bbb 4dbd"},
      {U'生',"445523 35c5 818d 38c8 1ded"},
      {U'原',"13e3 23291d 8565 55b5ba 555a 57b7 5aba 8a8e 6b3d abdd"},
      {U'ホ',"25d5 818e6d 573a1c a7cc"},
      {U'テ',"33c3 17e7 879a6d3e"},
      {U'ル',"535a3c1d 929dcae7"},
      {U'カ',"26d6ccbd9d 7176482c"},
      {U'メ',"c2a6743b1d 3678bd"},
      {U'ラ',"33c3 26d6ba9c6e"},
      {U'コ',"34c4cc 3ccc"},
      {U'ー',"27d7"},
      {U'ヒ',"333a4cbc 36b4d3"},
      {U'バ',"63491c a3b7dc c1d3 e1f3"},
      {U'パ',"63491c a3b7dc c2d1e2d3c2"},
      {U'ン',"2456 2c5c99d5"},
      {U'シ',"3254 1657 2c6b99d5"},
      {U'ネ',"6283 24c494697a2b 8a8e 9abd"},
      {U'マ',"24d4a888 587bbc"},
      {U'サ',"26d6 5259 a3a89b6e"},
      {U'ク',"644736 54c4b79b6d3e"},
      {U'ミ',"34b4 36c8 2acb"},
      {U'オ',"25d5 929e7d 95b5 954a2b"},
      {U'ス',"34b494794b2d 88cd"},
      {U'ト',"424e 456699"},
      {U'リ',"434a a2a99c7e"},
      {U'イ',"c2956628 868d"},
      {U'ア',"23d3b593 868b6d"},
      {U'ロ',"242c 24c4cc 2ccc"},
      {U'ド',"424e 456699 92a4 b1c3"},
      {U'ワ',"2427 24c4b9ac6e"},
      {U'ハ',"595b3d2d a5b8dd"},
      {U'タ',"645536 54d4b89b5d 6799"},
      {U'ナ',"26d6 82886b3d"},
      {U'エ',"34c4 848c 2cdc"},
      {U'き',"628496 3453b3 2696d5 36a6b8 285a3c9d"},
      {U'や',"425689cd 768475 1746b4d6c79a"},
      {U'す',"16e4 8289 9897796957698a8c6e"},
      {U'し',"32394b6dc9"},
      {U'お',"3338 1327 254657395c4d2b3987b7d9cc6d c2d3"},
      {U'の',"72532a4d6963 72635224583b6a9ad8d5c3a2"},
      {U'ら',"5283 353a7796c8babd6e"},
      {U'と',"533a ab7a5b4c5dcd"},
      {U'り',"3339 393653 c3cb8e"}
    };
    static constexpr int W=54,C=int(size(signs));
    array<array<unsigned char,W*W>,C> glyph{};
    array<unsigned short,65536> key{};
    static int digit(char c){return c>='a'?10+c-'a':c-'0';}
    Lettering(){
        for(int k=0;k<C;k++){
            key[unsigned(signs[k].character)]=k;
            const char* path=signs[k].strokes;
            int j=0;
            while(*path){
                if(*path==' '){++path;continue;}
                int x0=digit(path[0]),y0=digit(path[1]);
                path+=2;
                while(*path&&*path!=' '){
                    int x1=digit(path[0]),y1=digit(path[1]);path+=2;
                    float dx=x1-x0,dy=y1-y0;
                    float r=.54f+.23f*rnd(k*37+j*9);
                    if(abs(dx)<abs(dy))r+=.11f;
                    if(k>43)r*=1.13f;
                    int left=max(0,(min(x0,x1)-2)*W/16),right=min(W-1,(max(x0,x1)+2)*W/16);
                    int top=max(0,(min(y0,y1)-2)*W/16),bot=min(W-1,(max(y0,y1)+2)*W/16);
                    for(int y=top;y<=bot;y++)for(int x=left;x<=right;x++){
                        float a=(x+.5f)*(16.f/W)-x0,b=(y+.5f)*(16.f/W)-y0;
                        float t=clamp01((a*dx+b*dy)/(dx*dx+dy*dy+.00001f));
                        float envelope=r*(1.03f-.16f*t+.17f*smooth(.69f,1,t));
                        float d=sqrtf(sq(a-t*dx)+sq(b-t*dy));
                        float ink=smooth(envelope+.22f,envelope-.19f,d);
                        auto& pixel=glyph[k][x+y*W];
                        pixel=max(pixel,(unsigned char)(255*ink));
                    }
                    x0=x1;y0=y1;j++;
                }
            }
        }
    }
    float operator()(int index,float u,float v)const{
        if(u<0||v<0||u>.99999f||v>.99999f)return 0;
        auto& bitmap=glyph[(index%C+C)%C];
        float a=u*(W-1),b=v*(W-1);
        int x=int(a),y=int(b);
        return mix(mix(float(bitmap[y*W+x]),float(bitmap[y*W+x+1]),a-x),
                   mix(float(bitmap[(y+1)*W+x]),float(bitmap[(y+1)*W+x+1]),a-x),b-y)/255.f;
    }
    static std::u32string_view phrase(int seed){
        static constexpr std::u32string_view shops[]={
            U"東京",U"日本",U"三日月",U"光の町",U"北山",U"金の米",
            U"新宿",U"新宿駅",U"花屋",U"東京ホテル",U"食堂",U"酒の店",
            U"和食",U"米屋",U"山田",U"日本酒",U"夜の光",U"青山",
            U"魚屋",U"おすし",U"魚の店",U"新宿シネマ",U"ホタル",
            U"カメラ",U"ラーメン",U"バー",U"ホテル",U"コーヒー",U"シネマ",
            U"サクラ",U"オリオン",U"スナック",U"トキオ",U"ネオン",
            U"アート",U"ミナミ",U"ハナ",U"ロード",U"ワイン",U"新宿店",
            U"タワー",U"ミライ",U"駅前",U"やきとり",U"お茶",U"会館"};
        return shops[hash32(unsigned(seed)+1841u)%size(shops)];
    }
    float text(float u,float v,int count,int seed)const{
        if(u<0||u>=1||v<0||v>=1)return 0;
        auto board=phrase(seed);
        float t=u*count;
        int i=min(int(t),count-1);
        int id=key[unsigned(board[i%board.size()])];
        return (*this)(id,fract(t),v);
    }
    float row(float u,float v,int count,int seed)const{return text(u,v,count,seed);}
    float col(float u,float v,int count,int seed)const{
        if(u<0||u>=1||v<0||v>=1)return 0;
        auto board=phrase(seed);
        float t=v*count;
        int i=min(int(t),count-1);
        auto symbol=board[i%board.size()];
        return symbol==U'ー'?(*this)(key[unsigned(symbol)],fract(t),u):
                              (*this)(key[unsigned(symbol)],u,fract(t));
    }
};
inline Lettering glyph;

struct NightSigns {
    static constexpr V white{277,296,310},ice{198,227,267},ivory{293,285,247};
    static constexpr V amber{255,136,29}, gold{297,201,39}, rose{223,22,57}, red{218,11,35};
    static constexpr V blue{25,75,138},deep{5,11,22},grey{83,98,126}, aqua{42,224,207},jade{12,192,116};
    static V paint(int id){static constexpr V pal[]={white,ivory,ice,gold,aqua,red,amber,rose,blue,deep};return pal[(id%10+10)%10];}
    static V lit(int seed,float u,float v,int n,bool vertical=true){
        V panel=paint(seed),ink=(seed%10>=5?white:blue)*(seed%4==0?.67f:1.f);
        float inside=vertical?glyph.col((u-.07f)*1.16f,v,n,seed):glyph.row(u,(v-.04f)*1.1f,n,seed);
        return mix(panel,ink,inside)*(1+.05f*sinf(PI*v));
    }
    static V stack(float u,float v,int seed,int panels){
        float vf=v*panels;
        int index=seed+int(vf)*13;
        float h=fract(vf);
        V c=lit(index,u,h,2+index%3);
        if(h<.03f||h>.98f)c=V(33,32,36);
        return c;
    }
    static V avenue(float u,float v){
        float a=(u-.5f),b=(v-.5f);
        float k=0;
        if(v<.32f){
            k=glyph.row((u-.06f)*1.1f,(v-.06f)*4,4,612);
        }else if(v<.58f){
            k=glyph.row((u-.06f)*1.1f,(v-.33f)*4.6f,6,621);
        }else k=glyph.row((u-.06f)*1.1f,(v-.62f)*3.1f,5,401);
        V c=mix(V(29,73,141),V(179,206,243),k);
        if(abs(v-.32f)<.018f||abs(v-.595f)<.022f||abs(a)>.483f||abs(b)>.46f)c=ice;
        return c;
    }
    static float barInk(V q,V a,V b,float r){
        V e=b-a;float t=clamp01(dot(q-a,e)/max(.000001f,dot(e,e)));
        float d=length(q-a-e*t);
        return smooth(r+.007f,r-.004f,d);
    }
    static V arrows(float u,float v){
        float x=u-.5f,y=(v-.66f)*2.72f;
        V bg=V(189,221,244)*(1+.06f*u-.098f*v);
        if(v<.34f){
            float radius=sqrtf(sq(x)+sq((v-.13f)*2.72f));
            float dx=x,dy=(v-.116f)*3.61f;
            float spiral=g((hypotf(dx*1.18f,dy)-.324f)*16)*smooth(-.36f,-.07f,dx+dy);
            float core=g((hypotf((dx+.063f)*1.09f,dy)-.176f)*17)*smooth(.21f,.04f,dy);
            float tail=barInk(V(dx,dy),V(-.279f,.021f),V(.074f,.036f),.038f);
            float sign=max(spiral,max(core,tail));
            if(v>.316f)return V(148,169,183);
            if(u<.033f||u>.96f||v<.013f)return V(167,183,205);
            if(v>.212f)sign=glyph.row((u-.085f)*1.2f,(v-.22f)*12,3,11);
            return mix(V(177,6,34),white,sign);
        }
        if(v<.48f){
            V q(u,(v-.381f)*2.89f);
            float m=0;
            auto pen=[&](float x,float y,float x1,float y1,float r=.014f){
                m=max(m,barInk(q,V(x,y),V(x1,y1),r));
            };
            pen(.11f,.063f,.235f,.049f);pen(.099f,.168f,.131f,.203f);pen(.131f,.203f,.234f,.201f);
            pen(.27f,.224f,.367f,.034f);pen(.316f,.137f,.379f,.107f);pen(.379f,.107f,.391f,.19f);
            pen(.391f,.19f,.439f,.194f);pen(.439f,.194f,.48f,.13f);
            pen(.511f,.106f,.678f,.097f);pen(.61f,.012f,.616f,.231f);
            pen(.733f,.088f,.903f,.092f);pen(.79f,.013f,.791f,.205f);pen(.79f,.205f,.89f,.209f);
            return mix(bg,V(23,44,65),m);
        }
        if(v>.835f){
            V q(x,(v-.83f)*2.83f);
            float mark=barInk(q,V(-.031f,.053f),V(.025f,.091f),.022f);
            mark=max(mark,barInk(q,V(-.145f,.137f),V(.156f,.136f),.022f));
            mark=max(mark,barInk(q,V(-.07f,.212f),V(-.131f,.291f),.022f));
            mark=max(mark,barInk(q,V(.062f,.209f),V(.125f,.297f),.022f));
            return mix(bg,V(19,44,83),mark);
        }
        if(sq(x)+sq(y)<.395f*.395f){
            float xx=x<0?x+.135f:x-.145f;
            bool stem=abs(xx)<.043f&&y<.21f&&y>-.1f;
            bool tip=y<-.061f&&abs(xx)<.114f&&.96f*abs(xx)<y+.218f;
            if(x<0)return stem||tip?bg:V(17,50,141);
            V q(x,y);
            float ink=barInk(q,V(.174f,.173f),V(.174f,-.055f),.044f);
            ink=max(ink,barInk(q,V(.174f,-.057f),V(.091f,-.158f),.047f));
            ink=max(ink,barInk(q,V(.047f,-.143f),V(.081f,-.121f),.066f));
            ink=max(ink,barInk(q,V(.12f,.188f),V(.229f,.188f),.017f));
            return mix(V(15,46,129),bg,ink);
        }
        return bg;
    }
    static V emporium(float u,float v){
        float border=min(min(u,v),min(1-u,1-v));
        if(border<.026f)return V(40,38,43);
        float glow=g((u-.36f)*5)+g((v-.67f)*6);
        V bg=V(241,246,255)+V(13,16,21)*glow;
        float text=0;
        if(v<.42f)text=.63f*glyph.row(u,(v-.09f)*3.6f,10,261);
        else if(u<.36f)text=.24f*glyph.row(u,(v-.52f)*2.3f,8,121);
        else{
            static constexpr char digits[5]={2,1,2,9,0};
            float a=(u-.39f)*7.43f;
            int n=clamp(int(a),0,4),digit=digits[n];
            V q(fract(a)+.14f*(v-.69f),(v-.45f)*2.31f);
            auto stroke=[&](float x,float y,float x1,float y1){
                text=max(text,.83f*barInk(q,V(x,y),V(x1,y1),.081f));
            };
            if(digit==1){
                stroke(.27f,.29f,.51f,.091f);stroke(.51f,.09f,.49f,.89f);stroke(.26f,.91f,.76f,.91f);
            }else if(digit==2){
                stroke(.23f,.23f,.33f,.089f);stroke(.33f,.089f,.67f,.087f);
                stroke(.67f,.087f,.78f,.21f);stroke(.78f,.21f,.72f,.41f);
                stroke(.72f,.41f,.21f,.89f);stroke(.21f,.89f,.81f,.89f);
            }else if(digit==9){
                text=max(text,.83f*g((hypotf(q.x-.49f,(q.y-.3f)*1.27f)-.27f)*12));
                stroke(.74f,.29f,.62f,.73f);stroke(.62f,.73f,.37f,.93f);
            }
        }
        return mix(bg,V(190,36,75),text);
    }
};
