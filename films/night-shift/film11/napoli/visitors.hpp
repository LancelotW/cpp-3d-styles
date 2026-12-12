#pragma once
#include "belongings.hpp"
namespace salone {
inline void visitor(Scene& s,int i){
    using namespace visitors;
    Acting a=play(i,s.time);Suit suit(i);
    s.object=1+i;
    s.velocity={};
    Brush w{s,a.world};
    for(int j=0;j<2;j++){
        auto b=w.over(a.foot[j]);
        for(float z:{-24,104}){
            V sole=b(0,0,z);
            float dark=(z<0?.615f:.529f)/(1+sq((sole.y-floorY)/72.f));
            s.contact(sole,129*a.height,141*a.height,dark);
        }
        shoe(b,suit,j?1:-1,a.role);
        trouser(w,a,suit,j);
    }
    jacket(w,a,suit);likeness(w,a,suit);
    if(a.role==TOTE)canvas(w,a,suit);
    if(a.role==GIRL||a.i==8||a.i==11)pack(w,a,suit);
    if(a.role==READER)map(w,a,suit);
    if(a.i==4||a.i==7||a.i==14)caseStrap(w,a,suit);
    for(int j=0;j<2;j++){
        sleeve(w,a,suit,j);
    }
}
inline void tour(Scene& s){
    using namespace visitors;
    if(s.time<89.3f)return;
    Scene previous;
    previous.time=s.time-exposure;
    previous.tris.reserve(37500);
    for(int i=0;i<crowd;i++){
        auto path=paths[i];
        if(!inHall(i,station(path,s.time)))continue;
        size_t first=s.tris.size();
        visitor(s,i);
        previous.tris.clear();
        previous.contacts.clear();
        visitor(previous,i);
        // The silhouette travels one half-frame from its own previous
        // pose, including the planted toe, a loose cuff and both bag straps.
        if(previous.tris.size()!=s.tris.size()-first)std::abort();
        for(size_t j=0;j<previous.tris.size();j++){
            auto& p=s.tris[first+j];
            const auto& h=previous.tris[j];
            p.velocity=((p.a-h.a)+(p.b-h.b)+(p.c-h.c))*(1/(3*exposure));
        }
    }
}
}
