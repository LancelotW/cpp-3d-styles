#pragma once
#include "field.hpp"
#include "linen.hpp"
namespace arras {
// A split weft mended with undyed flax. Every mark here is smaller than
// the crewel work. Most of these repairs are seen for only a few frames.
inline void darn(const Brush& ground,V at,float angle,float scale,unsigned key){
    auto b=ground.sub(at,scale,angle,1,key);
    if(!b.on(V{},158))return;
    const C shade=rgb(0xc9b58f);
    b.alpha=.17f;
    P cut=P{{-24,-1}}.q({-3,4},{33,2});
    b.stem(cut,peat,3.87f);
    for(int i=-6;i<=7;i++){
        int k=key+37*i;
        float x=i*4.2f+wig(k+457);
        float h=(1.f-sq((i-.3f)/8.2f))*15.f;
        V u{x-.44f,-4.f-h+2.3f*wig(k+200)};
        V v{x+1.35f,6.8f+h+2.7f*wig(k+146)};
        b.alpha=.31f+.12f*wig(k+9);
        b.hole(u,4.11f,.64f);b.hole(v,3.84f,.51f);
        V mid={x+1.33f*wig(k),2.4f};
        b.one(u,mid,i%4?pale:shade,3.76f,k+47);
        b.one(mid,v,i%4?cream:shade,3.5f,k+49);
        if(i%2){
            b.alpha=.22f;
            V u0=mid+V{-6.4f,-1.82f};
            b.stem({u0,mid+V{3.9f,-1.f},mid+V{8.f,1.9f}},pale,3.1f,5.97f,k);
        }
    }
    b.alpha=.3f;
    auto p=P{{32,1}}.q({38,-1},{42,4}).q({45,12},{59,5});
    b.stem(p,shade,2.53f,6,17);
    b.stem(P{{53,7}}.q({78,-4},{76,-9}),pale,1.46f,8);
}
inline void flaxEnds(const Brush& b){
    auto a=bounds(b);
    constexpr float cell=183;
    int x0=floorf(a.l/cell)-1,x1=floorf(a.r/cell)+1;
    int y0=floorf(a.top/cell)-1,y1=floorf(a.base/cell)+1;
    C spun=rgb(0xf7e9c6),russet=rgb(0xc0ab86),dusk=rgb(0x9d8259);
    for(int i=x0;i<=x1;i++)for(int j=y0;j<=y1;j++){
        unsigned key=hash(i*37u+j*17839u);
        int count=5+int(rnd(key+1317)*6.0f);
        for(int k=0;k<count;k++){
            unsigned u=key+4139*k;
            V p={(i+rnd(u+51))*cell,(j+rnd(u+117))*cell};
            if(!b.on(p,81))continue;
            bool weft=rnd(u)>.53f;float angle=.029f*wig(u+331)+(weft?0:pi*.5f);
            float length=6.8f+25.f*sq(rnd(u+48));
            C tint=rnd(u+644)>.34f?spun:russet;
            auto g=b.sub(p,1,angle,1,u);
            g.alpha=.126f+.195f*rnd(u+147);
            V v{length,wig(u+657)*2.3f};
            if(rnd(u+220)<.18f){
                // The occasional snag standing away from the ground.
                V q{length*1.41f,9.f*wig(u+829)};
                g.one({},q,dusk,1.18f,u,.37f);
                g.stem(P{{-.4f,-1.1f}}.q({length*.64f,-3.64f},q-V{0,1.3f}),pale,1.37f,7);
                g.hole({},4.15f,.58f);
            }else{
                float width=1.49f+1.47f*rnd(u+268);
                g.one({},v,tint,width,u+954);
                if(k%3==0){
                    g.alpha*=.62f;
                    g.one(v*.4f+V{0,2.3f},v+V{length*.37f,2.3f},dusk,width*.47f,u+732);
                }
            }
            if(k==4){
                V q={5.38f,4.43f};
                g.hole(q,4.81f,.8f);
                g.one(q,q+V{4.35f,-1.87f},dusk,2.45f,u+187,.83f);
                g.one(q+V{0,1.5f},q+V{4.89f,1.f},spun,2.26f,u+341,.86f);
            }
        }
    }
    darn(b,{880,-721},.071f,.96f,223);
    darn(b,{4761,-843},pi/2+.03f,1.52f,638);
    darn(b,{10368,-340},.012f,.72f,992);
    darn(b,{13895,854},.016f,.76f,89);
    darn(b,{16371,-126},pi/2-.04f,1.08f,300);
    darn(b,{21095,996},.031f,1.24f,818);
    darn(b,{22535,-707},pi/2+.028f,1.05f,771);
    darn(b,{24315,1163},.008f,1.9f,112);
    darn(b,{28470,-1211},-.003f,.72f,48);
    darn(b,{30243,-424},pi/2-.052f,1.04f,1042);
}
}
