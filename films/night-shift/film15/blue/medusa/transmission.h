#pragma once
#include "animal.h"

// Occlusion at the muzzle of the starboard inspection lamp. Most of the
// umbrella transmits the light. The pigmented canal walls, stomach and
// folds of gonadal tissue intercept a substantial part of it.
namespace blue::glass {
struct Transmission {
    static constexpr int size=192;
    struct Grain{float z=-1,a=0;};
    Image<Grain> stop{size,size};
    V axis,right,up;
    float dist=0,fl=0;
    void setup(V source,V u){
        axis=un(source);right=un(cross(u,axis));up=un(cross(axis,right));
        dist=len(source);fl=size*dist/.051f;
    }
    V project(V p)const{
        float z=dot(p,axis),s=fl/(dist-z);
        return V(dot(p,right)*s+size*.5f,dot(p,up)*s+size*.5f,z);
    }
    void occluder(V p,float radius,float density){
        V q=project(p);
        float r=fl*radius/(dist-q.z),inv=1/(r*r);
        int x0=max(0,int(q.x-r)),x1=min(size-1,int(q.x+r+1));
        int y0=max(0,int(q.y-r)),y1=min(size-1,int(q.y+r+1));
        for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
            float t=(sq(x-q.x)+sq(y-q.y))*inv;
            if(t>1)continue;
            float h=sqrtf(1-t);auto& a=stop(x,y);
            float z=q.z+h*radius*.63f;
            if(z<a.z)continue;
            a={z,density*h};
        }
    }
    float attenuation(V p)const{
        V q=project(p);
        if(q.x<1||q.x>=size-2||q.y<1||q.y>=size-2)return 1;
        auto gain=[&](int x,int y){
            auto s=stop.at(x,y);
            return s.a*ss(.000747f,.00229f,s.z-q.z);
        };
        auto cone=[&](float x,float y){
            int i=int(floorf(x)),j=int(floorf(y));
            float u=x-i,v=y-j;
            return mix(mix(gain(i,j),gain(i+1,j),u),mix(gain(i,j+1),gain(i+1,j+1),u),v);
        };
        float mid=cone(q.x,q.y);
        float penumbra=2.06f;
        float sample=cone(q.x-penumbra,q.y)+cone(q.x,q.y-penumbra)+cone(q.x+penumbra,q.y)+cone(q.x,q.y+penumbra);
        return 1-.33f*mid-.1675f*sample;
    }
};
}
