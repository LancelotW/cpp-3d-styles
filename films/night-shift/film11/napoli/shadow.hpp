#pragma once
#include "camera.hpp"
#include "raster.hpp"


namespace salone {

struct Beam {
    Plate map;
    int tiles=0;
    std::vector<float> closest,furthest;
    V dir;
    void sundial(V centre,V towards,float width,int size){
        dir=norm(towards);
        Camera c=axes(centre+dir*9400,-dir,V(0,1,0),size/width,size);
        map.start(c,Pass::Shadow);
    }
    void add(const Tri& t,int id){map.raster<Pass::Shadow>(t,id);}
    void focus(){
        // The search for a possible caster stops sixteen samples from
        // its centre. A clear 3 by 3 neighbourhood of 16-pixel tiles
        // guarantees the same result as checking all the taps.
        int rows=(map.h+15)/16;tiles=(map.w+15)/16;
        std::vector<float> core(rows*tiles),bottom(rows*tiles);
        for(int y=0;y<rows;y++)for(int x=0;x<tiles;x++){
            float near=-1.e12f,far=1.e12f;
            for(int j=16*y;j<std::min(map.h,16*y+16);j++){
                const float* p=map.shadow.data()+j*map.w;
                for(int i=16*x;i<std::min(map.w,16*x+16);i++){
                    near=std::max(near,p[i]);far=std::min(far,p[i]);
                }
            }
            core[y*tiles+x]=near;bottom[y*tiles+x]=far;
        }
        closest.resize(core.size());furthest.resize(core.size());
        for(int y=0;y<rows;y++)for(int x=0;x<tiles;x++){
            float near=-1.e12f,far=1.e12f;
            for(int j=std::max(0,y-1);j<=std::min(rows-1,y+1);j++)
                for(int i=std::max(0,x-1);i<=std::min(tiles-1,x+1);i++){
                    near=std::max(near,core[j*tiles+i]);far=std::min(far,bottom[j*tiles+i]);
                }
            closest[y*tiles+x]=near;furthest[y*tiles+x]=far;
        }
    }
    // Estimate penumbra from the blocker distance. The projection is in
    // millimetres, so it is natural for a bracket to cast a broad soft shape
    // and a filament to cast a mark as fine as a hair.
    inline float sample(V p,float nl,bool soft=false,V N=V(0,1,0),float angle=.036f)const{
        const Camera& c=map.c;V q=c.local(p);
        float scale=c.focal;
        float x=(c.w-1)*.5f+q.x*scale,y=(c.h-1)*.5f-q.y*scale;
        float b=std::min({x,y,c.w-1-x,c.h-1-y});
        if(b<.01f)return 1;
        const float step=1/scale;
        float bias=.058f+step*(.39f+.34f/std::max(.135f,nl));
        float scaleD=1/(step*.81f+.3f);
        int i=int(y)*map.w+int(x);float u=x-int(x),v=y-int(y);
        float d=q.z-bias;
        float originZ=65536.f;
        int tile=(int(y)>>4)*tiles+(int(x)>>4);
        if(closest[tile]<originZ-d-.03f)return 1;
        if(b>25.f&&furthest[tile]>originZ-d+std::max(1.01f/scaleD,1.01f)&&!soft)return 0.f;
        auto at=[&](int k){return sat((map.shadow[k]-(originZ-d))*scaleD);};
        float shade=mix(mix(at(i),at(i+1),u),mix(at(i+map.w),at(i+map.w+1),u),v);
        if(soft&&b>3.f){
            int stride=map.w;
            float occlusion=0,weight=0;
            auto gap=[&](int k){return std::max(0.f,map.shadow[k]-(originZ-d));};
            int r=std::clamp(int(scale*8.7f),1,std::min(16,int(b)-2));
            float here=mix(mix(gap(i),gap(i+1),u),mix(gap(i+stride),gap(i+stride+1),u),v);
            occlusion=here*3;weight=3*sat(here*scaleD);
            for(int j:{-1,1})for(int h:{-1,1}){
                float q=gap(i+j*r+h*stride*r);
                float ok=smooth(1.36f*step,r*step*1.36f+step,q);
                occlusion+=ok*q;weight+=ok;
            }
            if(weight>1.e-4f||shade>.001f){
                float separation=occlusion/(weight+.11f);
                float radius=std::min({b-1.33f,scale*25.f,.96f+scale*angle*separation});
                if(b>25.f&&radius<15.01f&&shade>.999f&&
                   furthest[tile]>originZ-d+1.01f/scaleD+step*(2.37f*radius+3.31f))return 0.f;
                if(radius>1.13f&&(shade<.999f||radius>2.26f)){
                    constexpr float pattern[][2]={{.114f,.141f},{-.31f,.073f},{.15f,-.32f},{-.21f,-.305f},
                        {.471f,-.021f},{-.187f,.45f},{.291f,.426f},{-.527f,-.233f},
                        {.489f,-.478f},{-.13f,-.661f},{.692f,.278f},{-.662f,.318f},
                        {.077f,.76f},{.781f,-.251f},{-.498f,.68f},{-.558f,-.621f},
                        {.267f,-.889f},{.569f,.73f},{-.929f,.023f},{-.294f,.923f}};
                    float sampleCount=0,total=0;float invL=1/std::max(.247f,nl);
                    float A=std::clamp(dot(N,c.r)*invL,-1.64f,1.64f)*step;
                    float B=-std::clamp(dot(N,c.u)*invL,-1.64f,1.64f)*step;
                    auto threshold=[&](int pixel,float reference){
                        return sat((map.shadow[pixel]-(originZ-reference))*scaleD);
                    };
                    bool fine=radius<6.3f;
                    // Continue the local receiving plane through the filter.
                    // Interpolate visibilities instead of the stored distance,
                    // to keep tiny details and the hairline fissures from shadow acne.
                    for(auto& q:pattern){
                        float sx=q[0]*radius,sy=q[1]*radius;
                        float a=x+sx,b=y+sy;int i=int(a),j=int(b);
                        int m=j*stride+i;
                        float caster;
                        if(fine){
                            float dx=a-i,dy=b-j;
                            float z=d+A*(sx-dx)+B*(sy-dy);
                            caster=mix(mix(threshold(m,z),threshold(m+1,z+A),dx),
                                       mix(threshold(m+stride,z+B),threshold(m+stride+1,z+A+B),dx),dy);
                        }else{
                            caster=threshold(m,d+A*(i-x)+B*(j-y));
                        }
                        total+=caster;++sampleCount;
                    }
                    float s=total/sampleCount;
                    shade=mix(shade,s,.973f*smooth(.94f,2.014f,radius));
                }else{
                    float a=at(i-stride-1)+at(i+2-stride)+at(i+2*stride-1)+at(i+2*stride+2);
                    shade=shade*.79f+a*.0525f;
                }
            }
        }
        return 1-shade*sat(b/25);
    }
};
// Screen-space horizon samples under the rims of bowls and between chipped edges.
inline float ambientShadow(const Plate& plate,const Hit& h){
    float reach=h.object==51?5.1f:h.object<40?110.f:h.object>=60?96.f:14.f;
    float pixels=std::min(37.f,reach/std::max(.001f,h.pixel));
    if(pixels<1.9f)return 1;
    float fade=smooth(1.9f,3.74f,pixels);
    int b=plate.density,px=h.px*b+b/2,py=h.py*b+b/2;
    int k=py*plate.w+px;pixels*=b;
    V n=plate.c.localDir(h.n);
    float xz=(px+.5f-.5f*plate.w)/plate.c.focal,yz=(.5f*plate.h-.5f-py)/plate.c.focal;
    constexpr float points[][2]={{.18f,.102f},{-.11f,.199f},{-.17f,-.128f},{.136f,-.21f},
        {.73f,.316f},{-.37f,.91f},{-.87f,-.36f},{.34f,-.88f}};
    float sum=0;
    for(auto& q:points){
        int x=int(pixels*q[0]),y=int(pixels*q[1]);
        if(unsigned(px+x)>=unsigned(plate.w)||unsigned(py+y)>=unsigned(plate.h))continue;
        float iz=plate.opaque[k+x+plate.w*y].iz;if(iz<=0)continue;
        float z=1/iz,d=z-h.depth;if(std::abs(d)>1.7f*reach)continue;
        V diff{d*xz+z*x/plate.c.focal,d*yz-z*y/plate.c.focal,d};
        float dist=sqrtf(sqrlen(diff)+.00001f);
        sum+=std::max(0.f,dot(n,diff)/dist-.063f)*sat(1-dist/(1.83f*reach));
    }
    return std::max(.19f,1-.221f*sum*fade);
}
}
