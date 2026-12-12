#pragma once
#include "loaf.h"
namespace pompeii {
// A scale model of the pared blade. The solver and the carpenter see
// the same eighty-eight cuts in the leading edge, down to the small nicks.
constexpr int cutsInEdge=88;
constexpr float halfBlade=12.3f,thinEnd=.042f,taper=.036f;
inline float bladeWidth(int i){return 2*halfBlade*i/cutsInEdge-halfBlade;}
inline float carveEdge(float x){
    float v=abs(x)/halfBlade;
    return .073f*sq(v)+3.71f*sq(fourth(v))+.091f*noise(8*x,2.1f);
}
inline float cutBack(float x){
    struct Edge{
        float z[cutsInEdge+1];
        Edge(){for(int i=0;i<=cutsInEdge;i++)z[i]=carveEdge(bladeWidth(i));}
    };
    static const Edge e;
    float q=std::clamp((x+halfBlade)*(cutsInEdge/(2*halfBlade)),0.f,cutsInEdge-.0001f);
    int j=int(q);
    return lerp(e.z[j],e.z[j+1],q-j);
}
inline float upperDeck(float z){return thinEnd+taper*z;}
inline bool aboard(V q){
    if(q.z<0||q.z>36||abs(q.x)>halfBlade||q.z<cutBack(q.x))return false;
    if(q.z>23.51f){
        float w=q.z<29.54f?lerp(1,.87f,(q.z-23.51f)/(29.54f-23.51f)):lerp(.87f,.186f,(q.z-29.54f)/(36.f-29.54f));
        if(abs(q.x)>halfBlade*w)return false;
    }
    return true;
}
struct Load {float gap=999,ground=999;int touch=0;};
inline Load spacing(const Beat&a,const Mesh&b){
    Load rest;
    T base{a.paddle.local(a.loaf.p),a.paddle.localDir(a.loaf.x),a.paddle.localDir(a.loaf.y),a.paddle.localDir(a.loaf.z)};
    for(auto&v:b.verts){
        if(v.p.y>2.35f)continue;
        V q=base(v.p);
        float h=a.loaf.p.y+v.p.x*a.loaf.x.y+v.p.y*a.loaf.y.y+v.p.z*a.loaf.z.y;
        rest.ground=min(rest.ground,h);
        if(aboard(q)){
            float height=q.y-upperDeck(q.z);
            rest.gap=min(rest.gap,height);
            if(abs(height)<.001f)rest.touch++;
        }
    }
    rest.gap/=a.paddle.y.y-taper*a.paddle.z.y;
    return rest;
}
// At every exposure the rough bottom has competing support candidates at
// the hearth and the peel. The tilt is blocked in the shot. The amount of
// lift comes entirely from finding the first real contact on either plane.
inline void seat(Beat&a,const Mesh&m){
    auto d=spacing(a,m);
    float up=-min(d.ground,d.gap);
    a.loaf.p.y+=up;
    if(a.t<34.68&&d.ground<999&&abs(up)>.0002f){
        auto check=spacing(a,m);
        a.loaf.p.y-=min(check.ground,check.gap);
    }
}
}
