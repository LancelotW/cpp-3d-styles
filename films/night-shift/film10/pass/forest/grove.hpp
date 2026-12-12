#pragma once
#include "shoulder.hpp"
#include "sugi.hpp"
#include "viaduct.hpp"
#include "hollow.hpp"
#include "bank.hpp"
#include "wild.hpp"
#include "seep.hpp"
namespace forest {
inline void land(Scene&s){
    float station=s.car[0].station;
    if(s.shot=="pines")station=route::white(17.68f);
    if(s.shot=="bridges")station=route::white(8.5f);
    if(s.shot=="bend")station=route::white(31.5f);
    if(s.shot=="outside")station=route::white(47.19f);
    if(between(station,-1730,-983))abutments(s);
    ravine(s);
    spur(s);
    int start=int(floorf(station/2));
    for(int i=0;i<=334;i++){
        int sta=(start+(i%2?-(i+1)/2:i/2))*2;
        if(viaduct(sta))deckSpan(s,sta);
        else for(int side:{-1,1})shoulderSpan(s,sta,side);
    }
    cutBanks(s);
    crag(s);
    hollow::build(s);
    if(station> -226.f){wild::culvert(s);wild::spring(s);}
    int base=int(floorf(station/3));
    for(int i=0;i<=185;i++){
        int sta=(base+(i%2?-(i+1)/2:i/2))*3;
        if(viaduct(sta))continue;
        for(int side:{-1,1})stand(s,sta,side);
    }
}
} // namespace forest
