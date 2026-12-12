#pragma once
#include "pincer.h"
namespace animals::driftwood {
constexpr Parade shellbed[]={
    scout,
    {2,.0524f,-0.150826f,-0.750355f,0.139746f,0.219987f,.771f,.685f,142.391f,144.29f,145.07f,146.59f,3,3},
    {3,.0413f,0.431177f,-0.672624f,0.770974f,2.750638f,-.388f,.636f,143.498f,144.748f,146.29f,147.29f,2,2},
    {4,.0584f,1.470781f,-0.633323f,2.360567f,1.939495f,1.121f,.665f,145.829f,147.593f,148.23f,149.615f,3,2},
    {5,.044f,2.608352f,-0.617006f,2.985869f,-1.701129f,-.376f,.571f,148.027f,149.11f,149.538f,151.341f,2,4}
};
constexpr Parade arcade[]={
    {6,.0271f,0,0,3.114f,2.976f,.251f,.591f,100.317f,102.534f,103.036f,105.171f,4,4,10,.578f,1.329f},
    {7,.0184f,0,0,.083f,.271f,-.167f,.624f,100.607f,101.911f,102.671f,104.661f,2,4,5,.478f,.673f}
};
constexpr Parade gallery[]={
    {8,.0214f,0,0,.017f,.094f,.443f,.522f,141.519f,143.462f,144.10f,145.664f,3,3,10,.544f,-2.738f},
    {9,.0143f,0,0,3.248f,3.432f,-.327f,.676f,140.96f,141.92f,142.867f,144.531f,2,3,5,.678f,-2.196f},
    {10,.0236f,0,0,3.215f,3.056f,-.211f,.565f,149.448f,151.967f,152.272f,154.93f,3,5,7,.483f,1.219f}
};
inline void visit(Scene&s,const Parade&k){
    Terrace plan(k,s);
    V point=plan.court(k.cycle(s.s)).p;
    if(!s.visible(point,k.L*3.33f)||k.L*detail(s,point)<2.21f)return;
    Walker w(k,s);
    Miner(s,w).draw();
}
inline void parade(Scene&s){
    if(s.shot==dark::VAULT){
        for(auto&k:arcade)visit(s,k);
        return;
    }
    if(s.shot!=dark::PARISH&&s.shot!=dark::CITY)return;
    for(auto&k:gallery)visit(s,k);
    for(auto&k:shellbed)visit(s,k);
    float age=s.s-143.286f;
    if(s.shot==dark::PARISH&&age>0&&age<3.1f){
        Walker hand(scout,s,-age);
        Grip grip=arm(hand,1);
        V p=grip.pad.at(.566f,.012f,-.002f+.202f*grip.spread);
        float ground=dark::bed(p.x,p.z);
        if(reef::bedTop(p.x,p.z,s.s)-ground<.002f&&p.y-ground<.0046f){
            p.y=ground+.00083f;
            s.puff(p,V(-.016f,.045f,.012f),age,.0047f,.052f,key(76,319,481));
        }
    }
}
}
