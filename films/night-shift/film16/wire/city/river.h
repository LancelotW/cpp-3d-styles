#pragma once
#include "light.h"
#include "map.h"
namespace wire::town {
// A series of broken sweeps across the copper. The same field is used at
// several scales. The phase drifts with the tide under a standing wave.
// Spatial frequencies are reduced with the grazing angle of the lens.
struct Current {
    static constexpr int side=384,repeat=512;
    array<float,repeat*repeat> waves;
    Current(){
        auto cyc=[](double x,double y,int p,U key){
            int i=(int)std::floor(x),j=(int)std::floor(y);double u=x-i,v=y-j;
            u=u*u*(3-2*u);v=v*v*(3-2*v);
            auto rnd=[&](int a,int b){return nrand((a+32*p)%p,(b+32*p)%p,key)-.5;};
            return mix(mix(rnd(i,j),rnd(i+1,j),u),mix(rnd(i,j+1),rnd(i+1,j+1),u),v);
        };
        for(int j=0;j<repeat;j++)for(int i=0;i<repeat;i++){
            double u=(double)i/repeat,v=(double)j/repeat;
            double bend=.078*cyc(u*8,v*8,8,21)+.021*cyc(u*22,v*22,22,604);
            double a=cyc((u+bend*.71)*17,v*17,17,81);
            double d=cyc(u*42,(v+.019*a)*42,42,237);
            double t=cyc((u+.033*d)*89,(v+.041*a)*89,89,738);
            double grit=cyc(u*166,v*166,166,53);
            waves[i+j*repeat]=float(a+.59*d+.36*t+.14*grit);
        }
    }
    inline float at(float u,float v)const{
        int i=(int)std::floor(u),j=(int)std::floor(v);
        float a=u-i,b=v-j;int x=i&511,y=j&511,h=(i+1)&511,k=(j+1)&511;
        float l=waves[x+y*512],r=waves[h+y*512],m=waves[x+k*512],n=waves[h+k*512];
        return (l+a*(r-l))*(1-b)+(m+a*(n-m))*b;
    }
};
inline const Current& current(){static const Current c;return c;}
struct Tidal {
    const Brush& s;
    const Current& w;
    double t;
    P sun;
    explicit Tidal(const Brush& brush):s(brush),w(current()),t(s.f.t),sun(brush.light.to){}
    static C read(V pos,double footprint,const void* data){
        const Tidal& a=*static_cast<const Tidal*>(data);
        P u=G(pos);float x=u.x,y=u.y,t=a.t;
        float along=.71f*x+.71f*y,cross=y*.71f-.71f*x;
        float cloud=a.w.at(.071f*along+19.77f,.045f*cross+137.22f);
        float murk=a.w.at(x*.153f+y*.078f+3,y*.326f-x*.029f+t*.06f);
        float haze=clamp(float(1.5-.145*footprint),0.f,1.f);
        float shadow=0.f;
        if(x>-1860&&x<160&&y>-1570&&y<350)shadow=a.s.light.query(u,water);
        // Edges of reflected daylight appear as broken, long elliptical sweeps.
        float shaft=along*.0023f-cross*.00077f+.21f*cloud;
        float beam=1.f/(1.f+sq(shaft+1.11f));
        float wake=0.f,spangle=0.f;
        if(haze>.0f){
            float swing=a.w.at(.783f*along+6.4f*cloud+t*.152f,3.49f*cross+2.71f*cloud-.311f*t);
            float fine=clamp(float(1.26-footprint*.42),0.f,1.f);
            float r=swing*.58f+.34f*a.w.at(1.32f*along+2.28f*cross-.42f*t,8.7f*cross+swing*8.f+1.7f*t);
            if(fine>0){
                float k=a.w.at(3.88f*along+t*.983f,21.71f*cross+murk*7.f-2.1f*t);
                r+=fine*.25f*k;
            }
            wake=r*haze;
            spangle=clamp((r+.23f*cloud+.05f*murk-.224f)*10.172f,0.f,1.f)*haze;
        }
        float light=clamp(.265f+.414f*cloud+.182f*murk+.317f*beam+.26f*wake,0.f,1.f);
        C k=mix(C(0x426779),C(0xa3b7b6),light);
        k=mix(k,C(0xe2cc9c),(.084+.136*beam)*light);
        k=tint(k,(.79*cloud+.63*murk+1.1*wake)*9.3);
        k=mix(k,C(0xffecc2),spangle*(.31+.49*beam));
        if(shadow>0)k=mix(k,C(0x314e62),.42*shadow);
        return k;
    }
};
struct Terrain {
    const Brush& s;
    const Current& w;
    Terrain(const Brush& a):s(a),w(current()){}
    static C urban(V pos,double footprint,const void* ptr){
        auto& a=*static_cast<const Terrain*>(ptr);
        P p=G(pos);
        double h=pos.y-concourse;
        double stain=a.w.at(.41*p.x,.562*p.y);
        double hatch=a.w.at(2.07*p.x+.82*p.y,4.262*p.y);
        double ash=a.w.at(p.x*18.153+p.y*4.09,p.y*14.7);
        C c=mix(C(0x937f77),C(0xc4b187),sat(.52+.38*stain+.31*hatch));
        c=tint(c,ash*12.);
        return darken(c,a.s.light.query(p,h));
    }
    // The Jersey waterfront. Dark sidings cross tufts of marsh grass,
    // patches of reclaimed mud and chalk-coloured cinders. All the grain
    // here is fixed to the ground. Only the broken tide below it moves.
    static C meadow(V pos,double footprint,const void* ptr){
        auto& a=*static_cast<const Terrain*>(ptr);
        P p=G(pos);
        float x=p.x,y=p.y;
        float u=.98f*x-.20f*y,v=.2f*x+.98f*y;
        float ebb=a.w.at(u*.053f+39.f,v*.136f+27.2f);
        float swamp=a.w.at(.214f*u+7.27f*ebb,.383f*v+.71f*ebb);
        float grit=a.w.at(.524f*u+52.f,v*1.497f-.637f*u+2.43f*swamp);
        float burn=a.w.at(.187f*u+.48f*ebb,1.78f*v+7.93f*swamp);
        float xray=.528f*ebb+.38f*swamp+.259f*grit+.219f*burn;
        C wash=mix(C(0x65545a),C(0xc69e70),sat(.587+1.23*xray));
        double wet=smooth(.29,.71,ebb-.65*swamp-.259*grit+.14*burn);
        wash=mix(wash,C(0x5f7567),.67*wet);
        double green=smooth(-.11,.46,burn-.517*grit+.384*ebb);
        wash=mix(wash,C(0x8b874c),.29*green);
        double grain=std::min(1.,8./std::max(.1,footprint));
        return tint(wash,(21.27*burn+10.47*grit)*grain);
    }
    static C sand(V pos,double footprint,const void* ptr){
        auto& a=*static_cast<const Terrain*>(ptr);
        P p=G(pos);
        double x=p.x,y=p.y;
        double spread=a.w.at(.151*x+.032*y+.77,.17*y+282.);
        double dune=a.w.at(.72*x+.12*y,.61*y+21.93);
        double brush=a.w.at(x*7.21+.312*y,.48*x+.99*y+7.54);
        double salt=a.w.at(16.473*x,15.578*y);
        double dust=.478+.31*spread+.24*dune+.22*brush+.145*salt;
        C c=mix(C(0xb87556),C(0xf1d799),sat(dust));
        double rift=smooth(.22,.64,.54*spread-dune-.264*brush);
        c=mix(c,C(0x8a7870),.51*rift);
        c=tint(c,9.4*salt+8.2*brush);
        return darken(c,a.s.light.query(p,.014)*.83);
    }
};
template<size_t n> void coast(Brush& s,const Row (&r)[n],C sand,C edge,C sides,double h,bool detail=false,const Terrain* yard=nullptr){
    for(size_t j=1;j<n;j++){
        auto a=r[j-1],b=r[j];P l{a.w,a.v},d{a.e,a.v},q{b.e,b.v},b0{b.w,b.v};
        C c=detail?tint(sand,1.7*noise(a.v*.003,.1,9)):sand;
        if(yard&&a.v<6000.&&b.v>-6000.){
            P w{-7500.,l.y},t{-7500.,b0.y};
            s.p.quad(W(l,h),W(w,h),W(t,h),W(b0,h),c);
            s.p.surface(W(w,h),W(d,h),W(q,h),W(t,h),Terrain::meadow,yard);
        }else s.p.quad(W(l,h),W(d,h),W(q,h),W(b0,h),c);
        for(int k:{0,1}){
            P m=k?d:l,u=k?q:b0;
            if(std::abs(m.x)>13900)continue;
            s.edge(m,u,water-.37,h,sides);
            s.pen(m,u,h,.72,edge,.12);
            s.pen(m,u,water+.12,.84,C(0xd9d3b1,.75),.44);
        }
    }
}
inline void ground(Brush& s){
    Terrain paint(s);
    coast(s,jersey,0x968274,0x4b505a,0x4b4955,-.41,true,&paint);
    coast(s,brooklyn,0x998576,0x353b4c,0x485361,-.31);
    coast(s,staten,0x6d7863,0x344953,0x495355,-.39);
    coast(s,governors,0x899668,0x373e47,0x3c4647,-.12);
    coast(s,liberty,0xb1b174,0x414f4e,0x373e49,-.21);
    coast(s,island,0xac937a,0x3d3643,0x534c51,-.313,true);
    auto closer=[&](const Row& a,const Row& b){
        s.p.surface(W({a.w,a.v},-.28),W({min(1457.,a.e),a.v},-.28),
                    W({min(1457.,b.e),b.v},-.28),W({b.w,b.v},-.28),Terrain::urban,&paint);
    };
    for(size_t j=1;j<std::size(island)&&island[j-1].v<1844;j++)closer(island[j-1],island[j]);
    for(size_t j=1;j<std::size(fill);j++){
        auto a=fill[j-1],b=fill[j];
        P l{a.w,a.v},d{a.e,a.v},q{b.e,b.v},t{b.w,b.v};
        s.p.surface(W(l,-.117),W(d,-.117),W(q,-.117),W(t,-.117),Terrain::sand,&paint);
        s.edge(l,t,water-.3,-.117,0x53424a);
        s.pen(l,t,-.084,1.147,0x4a3843);
        s.pen(l,t,water+.085,1.45,0xffe2ad,.45);
    }
}
inline void sound(Brush& s){
    Tidal painter(s);
    constexpr double h=water;
    s.p.surface(W({-38510,-37500},h),W({38490,-37500},h),W({38490,39500},h),W({-38510,39500},h),Tidal::read,&painter);
}
}
