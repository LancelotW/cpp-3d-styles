#pragma once
#include "../reef/arcade.h"
namespace animals::driftwood {
// The smooth quarter-turn of a rib is useful for posing the body. Each
// planted claw then catches on the rough triangles of the actual loft.
struct Railing:dark::Scene {
    struct Plane{V a,e,f;};
    static constexpr int count=53;
    std::array<std::array<vector<Plane>,count>,14> steps;
    static int bin(float y){return std::clamp(int((y+.251f)*26.f),0,count-1);}
    explicit Railing(int take):Scene(Camera(36,24,V(0,1.25f,-10),V(0,.6f,0),.511f),dark::starts[take],take,0){
        reef::ribs(*this);
    }
    void triangle(const dark::Vertex&a,const dark::Vertex&b,const dark::Vertex&c,const dark::Mat&m)override{
        if(reef::kind(m.tag)!=reef::arch)return;
        for(int rank:{4,5,6,7,9,10,12,13}){
            if(m.tag!=reef::code(reef::arch,129+rank))continue;
            int lo=bin(min(a.p.y,min(b.p.y,c.p.y))-.011f),hi=bin(max(a.p.y,max(b.p.y,c.p.y))+.011f);
            for(int j=lo;j<=hi;j++)steps[rank][j].push_back({a.p,b.p-a.p,c.p-a.p});
            return;
        }
    }
    V seat(int rank,V p,V n)const{
        float bound=.011f,distance=0;
        for(auto&face:steps[rank][bin(p.y)]){
            V q=cross(n,face.f);
            float det=dot(face.e,q);if(abs(det)<1.e-10f)continue;
            V a=p-face.a;
            float u=dot(a,q)/det;
            if(u<-.00001f||u>1.00001f)continue;
            V b=cross(a,face.e);
            float v=dot(n,b)/det;
            if(v<-.00001f||v+u>1.00001f)continue;
            float d=dot(face.f,b)/det;
            if(abs(d)<bound){bound=abs(d);distance=d;}
        }
        return p+n*distance;
    }
};
inline const Railing& holds(int take){
    if(take==dark::VAULT){static const Railing first(take);return first;}
    if(take==dark::CITY){static const Railing last(take);return last;}
    static const Railing inner(dark::PARISH);return inner;
}
}
