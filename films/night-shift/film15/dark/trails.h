#pragma once
#include "plate.h"
#include <deque>
namespace dark {
// Radiance outside the central silhouette has a small footprint in the
// aperture. Allocate those portions of the plate in 16 x 16 optical cells.
struct Traces {
    struct Fragment{
        V color=0;float alpha=0,parallax=0;
    };
    struct Tile{
        int offset;
        Fragment px[256];
        explicit Tile(int k):offset(k){}
    };
    int width,blocks;
    vector<int> index;
    std::deque<Tile> grid;
    Traces(int w,int h):width(w),blocks((w+15)/16),index(blocks*((h+15)/16),-1){}
    inline Fragment& get(int x,int y){
        int& pos=index[(x>>4)+(y>>4)*blocks];
        if(pos<0){pos=int(grid.size());grid.emplace_back((x&~15)+(y&~15)*width);}
        return grid[pos].px[(x&15)+16*(y&15)];
    }
    template<class F>void each(F f)const{
        for(auto& tile:grid)for(int i=0;i<256;i++){
            auto& px=tile.px[i];
            if(px.alpha>1.e-6f)f(tile.offset+(i&15)+(i>>4)*width,px);
        }
    }
};
// Retain contact grains while recovering the substrate under every
// moving tip. The bed and larger fish can then pass the gate independently.
inline void uncover(Gate& s,Pic& color){
    for(auto& f:s.view.fine.shuttle){
        int k=f.k;
        color[k]+=f.floor*f.alpha-f.light;
        s.plate.z[k]=f.bed;
        s.data[k].velocity=f.drift;s.data[k].object=f.under;
    }
}
// Each fractional sample carries its own light, opacity and parallax.
// Reproject across the actual opening and closing camera poses. Deposits
// behind the bed or another animal are occluded in three dimensions.
inline void weave(Gate& s,Pic& film,Pic& move){
    const auto& samples=s.view.fine.shuttle;
    if(samples.empty())return;
    const int width=s.w,height=s.h;
    Traces grid(width,height);
    const auto& cam=s.cam;
    float dt=12.f*s.lens.shutter/(lengths[s.shot]-1);
    Camera opening=dive(s.shot,width,height,s.t-dt).c;
    Camera closing=dive(s.shot,width,height,s.t+dt).c;
    for(const auto& f:samples){
        int y=f.k/width,x=f.k-y*width;
        V world=cam.p+cam.ray(x+.5f,y+.5f)*f.z;
        V bend=f.curve<0?V(0):s.facets[f.curve].centre;
        V shift=f.velocity*(s.lens.shutter*.5f);
        V start=opening.project(world+bend-shift),end=closing.project(world+bend+shift);
        float dx=end.x-start.x,dy=end.y-start.y;
        float ax=4.f*((start.x+end.x)*.5f-x-.5f),ay=4.f*((start.y+end.y)*.5f-y-.5f);
        if(start.z<.001f||end.z<.001f)dx=dy=ax=ay=0;
        float mag=sqrtf(dx*dx+dy*dy),limit=.037f*width;
        if(mag>limit){dx*=limit/mag;dy*=limit/mag;mag=limit;}
        int count=mag<.31f?1:std::clamp(1+int(1.63f*mag),3,93);
        float mass=1.f/count;
        for(int step=0;step<count;step++){
            float u=(step+.5f)*mass-.5f;
            float fx=x+u*(dx+u*ax),fy=y+u*(dy+u*ay);
            int a=floorf(fx),b=floorf(fy);
            float rx=fx-a,ry=fy-b;
            for(int t=0;t<2;t++)for(int h=0;h<2;h++){
                int i=a+h,j=b+t;
                if(unsigned(i)>=unsigned(width)||unsigned(j)>=unsigned(height))continue;
                float w=(h?rx:1-rx)*(t?ry:1-ry)*mass;
                if(w<1.e-7f||s.plate.z[i+j*width]<f.z*.995f)continue;
                auto& cell=grid.get(i,j);
                cell.color+=f.light*w;
                cell.alpha+=f.alpha*w;
                cell.parallax+=f.alpha*w/f.z;
            }
        }
    }
    float radius=min(52.f,.036f*width+1.7f);
    grid.each([&](int k,const Traces::Fragment& px){
        film[k]=film[k]*max(0.f,1.f-px.alpha)+px.color/max(1.f,px.alpha);
        if(px.alpha>.331f){
            float iz=px.parallax/px.alpha;
            s.plate.z[k]=1.f/iz;
            move[k].z=clip(.5f*cam.F*cam.iris*(iz-1.f/cam.focus),-radius,radius);
        }
    });
}
}
