#pragma once
#include "autumn_leaf.h"

namespace tessera {
// Close insert of the very same specimen. Retain the passenger's exact
// broken edge, its three bites, crumple, freckling, petiole and asymmetry.
// In this lens it spans roughly 1,000 pixels, enough to resolve the
// individual raised ribs and the fine secondary network between them.
struct Specimen {
    using UV=october::UV;
    october::Blade& b;
    static float mag(UV a){return sqrtf(a.x*a.x+a.y*a.y);}
    static UV unit(UV a){return a*(1/std::max(mag(a),.00001f));}
    static UV crossway(UV a){return {-a.y,a.x};}
    static constexpr UV root{0,-.623f};
    static constexpr UV edge[]={
        {0,1.111f},{.081f,.812f},{.158f,.875f},{.137f,.659f},{.267f,.717f},{.205f,.464f},
        {.301f,.501f},{.231f,.186f},{.387f,.306f},{.44f,.491f},{.498f,.442f},
        {.712f,.696f},{.695f,.431f},{.841f,.474f},{.718f,.266f},{.912f,.272f},
        {.61f,.072f},{.50f,-.088f},{.696f,-.042f},{.749f,.049f},{.823f,-.069f},
        {1.012f,-.075f},{.841f,-.193f},{.935f,-.252f},{.728f,-.315f},{.797f,-.396f},
        {.509f,-.442f},{.259f,-.458f},{.405f,-.551f},{.466f,-.541f},{.476f,-.62f},
        {.603f,-.727f},{.361f,-.741f},{.288f,-.791f},{.172f,-.706f},{0,-.623f}
    };
    static constexpr int breaks[]={0,7,17,27,35},tips[]={0,11,21,31};
    static constexpr UV hubs[]={{0,.346f},{.423f,.166f},{.567f,-.283f},{.27f,-.624f}};
    bool within(UV q) const {
        if(mag(q-UV{-.104f+.025f*b.asym,.413f})<.025f||
           mag(q-UV{.568f,-.196f+.018f*b.asym})<.033f||
           mag(q-UV{.718f,.437f})<.054f)return false;
        q.x=std::abs(q.x);
        bool in=false;
        for(int i=0;i<35;i++){
            UV a=edge[i],p=edge[i+1];
            if((a.y>q.y)!=(p.y>q.y)&&q.x<a.x+(p.x-a.x)*(q.y-a.y)/(p.y-a.y))in=!in;
        }
        return in;
    }
    struct Strip{V a,m,c,na,n,nc;};
    template<class Arc> void rib(Arc arc,float begin,float end,float tint,int count){
        Strip last{};
        bool have=false;
        int straw=october::blend(b.colour,0xffdb82,tint);
        for(int i=0;i<=count;i++){
            float f=float(i)/count;
            UV q=arc(f);
            if(i>0&&(!within(q)||!within(arc(f-.49f/count))))break;
            UV axis=unit(arc(std::min(1.f,f+.003f))-arc(std::max(.0f,f-.003f)));
            V n=b.surfaceNormal(q);
            V across=norm(b.along*axis.x-b.across*axis.y);
            float k=october::lerp(begin,end,f);
            float w=k*b.r;
            V m=b.point(q,.0067f+.052f*k);
            Strip g{m-across*w,m+n*(.355f*w),m+across*w,norm(n-across*.29f),n,norm(n+across*.29f)};
            if(have){
                const auto& d=last;
                int pigment=october::tint(straw,.967f+.068f*sinf(f*3.71f+.16f));
                Mat hi(pigment,.57f,0,0,LEAF);
                Mat low(october::tint(pigment,.919f),.61f,0,0,LEAF);
                b.s.smooth(d.a,d.m,g.m,d.na,d.n,g.n,hi);
                b.s.smooth(d.a,g.m,g.a,d.na,g.n,g.na,hi);
                b.s.smooth(d.m,d.c,g.c,d.n,d.nc,g.nc,low);
                b.s.smooth(d.m,g.c,g.m,d.n,g.nc,g.n,low);
            }
            have=true;last=g;
        }
    }
    // C1 at the hub, with gentle irregularity in the thinner veins.
    static UV bow(UV a,UV z,float t,float u){
        return october::tween(a,z,t)+crossway(z-a)*(u*t*(1-t));
    }
    void draw(){
        using namespace october;
        for(int h:{-1,1}){
            auto mirror=[&](UV p){return UV{p.x*h,p.y};};
            for(int lobe=0;lobe<4;lobe++){
                UV hub=mirror(hubs[lobe]);int first=breaks[lobe],last=breaks[lobe+1];
                int pigment=tint(b.colour,1+.035f*std::cos(b.phase+1.45f*lobe+1.21f*h));
                if(lobe>0)b.panel(root,mirror(edge[first]),hub,tint(pigment,.89f));
                if(lobe<3)b.panel(root,hub,mirror(edge[last]),tint(pigment,.956f));
                for(int i=first;i<last;i++)
                    b.panel(hub,mirror(edge[i]),mirror(edge[i+1]),tint(pigment,1+b.random.pm()*.035f));
            }
        }
        for(int side:{-1,1}){
            auto mirror=[&](UV p){return UV{p.x*side,p.y};};
            for(int lobe=0;lobe<4;lobe++){
                UV hub=mirror(hubs[lobe]),tip=mirror(edge[tips[lobe]]);
                int first=breaks[lobe],last=breaks[lobe+1];
                auto trunk=[&](float u){
                    UV a=u<.5f?root:hub,z=u<.5f?hub:tip;
                    float t=u<.5f?u*2:u*2-1;
                    UV d=unit(tip-root)*(.8f*std::min(mag(tip-hub),mag(hub-root)));
                    UV tang=u<.5f?d-(z-a):(z-a)-d;
                    UV p=bow(a,z,t,.028f*sinf(2.34f*lobe+b.phase));
                    return p-tang*((u<.5f?t:1-t)*t*(1-t));
                };
                if(lobe||side==1)rib([&](float f){return trunk(f*.982f);},
                    lobe?.0108f:.0133f,.00127f,lobe?.581f:.677f,lobe==3?18:38);
                // Capillaries start on a trunk and end inside the actual
                // tooth. Cut them at bites and sinuses before extrusion.
                for(int i=first+1;i<last;i++){
                    if(i==tips[lobe])continue;
                    UV v=mirror(edge[i]);
                    float radius=mag(v-hub);
                    if(radius<mag(mirror(edge[i-1])-hub)||radius<mag(mirror(edge[i+1])-hub))continue;
                    UV toward=unit(tip-hub);
                    float f=(v.x-hub.x)*toward.x+(v.y-hub.y)*toward.y;
                    float u=.48f+.29f*std::clamp(f/std::max(.1f,mag(tip-hub)),-.5f,.954f);
                    UV start=trunk(u),end=tween(v,hub,.085f);
                    auto branch=[&](float t){return bow(start,end,t,.307f*std::sin(b.phase+2.31f*i));};
                    rib(branch,.0041f,.00063f,.427f,12);
                    for(int k:{-1,1}){
                        float g=k>0?.681f:.438f;
                        UV a=branch(g),z=tween(v,mirror(edge[i+k]),.607f);
                        rib([&](float t){return bow(a,tween(z,hub,.136f),t,.12f*k);},.00179f,.00035f,.321f,6);
                    }
                }
                if(lobe<3){
                    UV valley=mirror(edge[last]);
                    for(int j=0;j<3;j++){
                        UV a=trunk(.167f+.105f*j);
                        UV z=tween(valley,hub,.473f-.154f*j);
                        rib([&](float t){return bow(a,z,t,-.244f*side);},.00243f,.00052f,.296f,11);
                    }
                }
            }
        }
        b.stem(root,{-.092f*b.asym,-1.23f});
        float k=std::exp(-std::max(0.f,b.origin.y-b.r*.06f)*15.f);
        float size=b.r*1.23f+.33f*b.origin.y;
        b.s.shadow(b.origin,size,size*.91f,.54f*k);
        b.s.shadow(b.origin,b.r*.62f,b.r*.67f,k*.22f);
    }
};
}
