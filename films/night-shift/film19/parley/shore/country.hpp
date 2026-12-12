#pragma once
#include "riverside.hpp"
#include "roads.hpp"
#include "town_support.hpp"
#include "grovefront.hpp"
namespace shore {
inline void country(const View&v){
    if(insidePool(v,47.)) {
        rect(v.left()-2,v.top()-2,v.span+4,v.height()+4,ripple);return;
    }
    air::Vault t(v);
    C land=v.calf?0x82aa71:0xafbb72;
    double h=max(t.horizon-6.,v.top()-2.);
    if(v.bottom()>h)rect(v.left()-2,h,v.span+4,v.bottom()-h+4,land);
    air::height(v,t);air::clouds(v,t);
    countrySide::fields(v);countrySide::distant(v);countrySide::foldedLand(v,[&](const auto& ridge){weald::Hill(v,ridge).marks();});
    if(!v.calf){
        meadow::pastures(v);
        for(int side:{RED,BLUE}){roadArt::Plain a{v,side};a.land();a.tread();}
    }
    if(!v.calf){
       ridgeRoad::beyond(v);
       courtArt::upperWest(v);
       ridgeRoad::upperRoad(v);
       ridgeRoad::verge(v);
       courtArt::highFort(v);
    }
    ribbonOfWater(v);
    banks::shores(v,true);
    if(!v.calf){
       courtArt::summerPalace(v);
       courtArt::westTown(v);
       courtArt::eastTown(v);
       courtArt::curtain(v);
       meadow::roadside(v);
       roadArt::ascent(v);
       ridgeRoad::sentry(v);
       courtArt::easternFront(v);
       meadow::orchards(v);
    }
}
}
