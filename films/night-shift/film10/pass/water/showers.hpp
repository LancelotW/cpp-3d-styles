#pragma once
#include "mist.hpp"
namespace water {

// Advect a stratified population in world space. Enumerate the cells through
// frustum slabs, including the cells that straddle the lens. No frame seed.
inline void rain(Air &air){
    Scene &s=air.s;
    const Camera &c=s.cam;
    float scale=air.unit;
    bool distant=s.shot=="bridges"||s.shot=="bend";
    float farZ=std::clamp(.016f*c.focal/scale,10.f,65.f);
    if(paving.macro)farZ=4.8f;
    if(distant)farZ=18;
    if(s.shot=="outside"||s.shot=="pines")farZ=std::min(farZ,std::max(20.f,c.focus+11.f));
    float density=distant?.27f:1.f;
    constexpr float B=2.20f;
    for(int layer=0;layer<2;layer++){
        V wind=layer?V(.51f,-3.64f,.24f):V(.622f,-5.46f,.145f);
        V origin=wind*s.time+V(2.13f,1.19f,-3.618f)*float(layer);
        for(float start=-2;start<farZ+1.95f;start+=7.f){
            float end=start+7.f;
            V anchor=c.p+c.f*(start+3.5f);
            V size=abs3(c.f)*3.5f+abs3(c.r)*(end*.52f*s.w/c.focal)+abs3(c.u)*(end*.52f*s.h/c.focal)+V(2.3f);
            V lo=(anchor-size-origin)/B,hi=(anchor+size-origin)/B;
            int xmin=int(std::floor(lo.x)),ymin=int(std::floor(lo.y)),zmin=int(std::floor(lo.z));
            int xmax=int(std::ceil(hi.x)),ymax=int(std::ceil(hi.y)),zmax=int(std::ceil(hi.z));
            for(int j=ymin;j<=ymax;j++)for(int k=zmin;k<=zmax;k++)for(int i=xmin;i<=xmax;i++){
                V block=origin+V(i+.5f,j+.5f,k+.5f)*B;
                float d=dot(block-c.p,c.f);
                if(d<start||d>=end||!s.visible(block,1.94f))continue;
                uint32_t h=cell(i,k,uint32_t(j)*0x91e10da5u+91712*layer+84);
                float lod=std::clamp(1.f-sq(d/farZ)*.87f,.14f,1.f);
                int count=int((layer?73:19)*density*lod+.5f);
                for(int n=0;n<count;n++){
                    uint32_t seed=scramble(h+uint32_t(n)*19173u);
                    V p=block+V(unorm(seed)-.5f,roll(seed+9)-.5f,roll(seed+53)-.5f)*B;
                    V a=c.local(p);
                    if(a.z<.086f||a.z>farZ||std::abs(a.x)*c.focal>a.z*s.w*.518f||std::abs(a.y)*c.focal>a.z*s.h*.52f)continue;
                    float focus=ramp(.13f,.79f,a.z)*(1-ramp(farZ*.65f,farZ,a.z));
                    if(paving.macro)focus*=ramp(.13f,.41f,a.z)*.72f;
                    if(focus<.001f)continue;
                    float diameter=(layer?.00072f:.00152f)*(.70f+.65f*roll(seed+8));
                    float projected=diameter*c.focal/a.z;
                    if(projected<.052f*scale)continue;
                    V ray=norm(c.p-p);
                    V light=air.scatter(p,ray);
                    float glint=roll(seed+37);
                    float bright=(.58f+sq(glint)*3.1f+11.4f*fifth(sq(glint)))*focus;
                    float blur=std::min(3.4f*scale,.0021f*c.focal*std::abs(1/a.z-1/c.focus));
                    V L=light*((layer?4.4f:3.5f)*bright);
                    float shutter=.52f+.21f*roll(seed+87);
                    air.streak(p,wind,diameter*.5f,L,shutter,blur);
                }
            }
        }
    }
}

inline void splash(Air &air){
    Scene &s=air.s;
    // Big drop, then the little beads carried up by the frog's toes.
    for(const auto &i:impulses){
        float t=s.time-i.t;
        if(t<-.16f||t>.148f)continue;
        bool drop=std::abs(i.t-59.91f)<.003f;
        if(t<0){
            if(drop){
                V velocity(.031f,-3.4f,.017f);
                V p=i.p+velocity*t;
                V light=air.scatter(p,norm(s.cam.p-p));
                air.streak(p,velocity,.00147f,V(1.11f,1.35f,1.57f)+light*7,.26f);
            }
            continue;
        }
        if(drop)continue; // these droplets were already submitted to the mirror pass
        eject(i,t,[&](V p,V velocity,float radius,float radiance){
            V light=air.scatter(p,norm(s.cam.p-p));
            air.streak(p,velocity,radius,(V(.49f,.648f,.749f)+light*3.8f)*radiance,.51f);
        });
    }
    if(paving.macro||s.shot=="bridges"||s.shot=="bend")return;
    // Backlit grains that leap a few millimetres above the asphalt in the
    // headlamp cones. Their motion is tied to world space, independent of cars.
    float center=.5f*(s.car[0].station+s.car[1].station);
    int near=int(std::floor(center))-9,far=near+33;
    for(int m=near;m<far;m++){
        if(!s.visible(track(m+.5f),4.43f))continue;
        for(int j=0;j<46;j++){
            uint32_t h=cell(m,j,7128);
            float st=s.time*1.96f+unorm(h),age=frac(st)/1.96f;
            if(age>.099f)continue;
            h=scramble(h+uint32_t(std::floor(st)));
            float x=(roll(h+2)-.5f)*7.86f;
            V p=track(m+roll(h+8),x);
            if(!s.visible(p,.10f))continue;
            V light=air.scatter(p,norm(s.cam.p-p));
            if(max3(light)<.083f)continue;
            for(int k=0;k<4;k++){
                uint32_t r=scramble(h+k*3482u);
                V v((roll(r+3)-.5f)*.53f,.153f+.32f*roll(r+9),(unorm(r)-.5f)*.53f);
                V q=p+v*age-V(0,4.9f*age*age,0);
                if(q.y<p.y)continue;
                air.streak(q,v-V(0,9.8f*age,0),.00035f+.00056f*roll(r+12),light*(7.f+19.f*roll(r+17)),.52f);
            }
        }
    }
}
}
