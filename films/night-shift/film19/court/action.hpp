#pragma once
#include "splash.hpp"
#include "shoal.hpp"
#include "impact.hpp"
#include "jewels.hpp"
#include "wings.hpp"
#include "dust.hpp"
#include "imprint.hpp"
#include "pollen.hpp"
#include "cassia.hpp"
namespace action {
using namespace court;
inline void far(const View&v,const Pair&){shower::rain(v,false);}
inline void stage(const View&v,const Pair&p){
    if(v.shot!=Shot::tremor&&v.shot!=Shot::regalia){
        auto wakes=current::records(v,p);
        march::rear(v,p);
        for(const auto* g:{&p.red,&p.blue}){
            march::impress(v,*g);
            current::shadeAt(*g);
            current::bowAtAnkle(*g);
        }
        current::ripples(v,wakes,1);
        liquid::sprayUnderfoot(v,wakes,true);
        play::attack(v,true);
        current::Bath water(v,p);players(p);water.close(v);
        march::footlights(v,p);
        current::ripples(v,wakes,0);
        liquid::sprayUnderfoot(v,wakes,false);
        play::attack(v,false);
        trifle::answer(v);
        trifle::division(v,p);
        for(const auto* g:{&p.red,&p.blue}){
            current::waterline(*g);
            current::sip(*g);
        }
    }
    treasury::paintWater(v,p);
    if(v.t>=163.38){
        skiff::heliograph(v);skiff::lostPetals(v);skiff::flight(v);
        crowns::plume(v.t);
    }
}
inline void near(const View& v,const Pair& p){
    march::front(v);lapwing::rise(v,p);
    if(v.calf){
        P bloom=v.shot==Shot::summer?cassia::Gift(v.t).bloom():P{-1.e5,0.};
        shower::Windows air{p.red.eye,p.blue.eye,bloom};
        shower::rain(v,true,&air);cassia::gust(v,air);cassia::flower(v);
    }
}
}
