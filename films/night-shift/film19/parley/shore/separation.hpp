#pragma once
#include "stone.hpp"
namespace shore {
inline void silverAir(const View&v){
    if(v.calf||v.shot==Shot::regalia||v.shot==Shot::tremor)return;
    double w=courtArt::portrait(v);
    if(w<.01)return;
    double horizon=v.waterY(2650.),lace=v.waterY(3670.);
    if(v.top()>=horizon)return;
    double a=max(v.top()-1.,min(lace,v.bottom()+1.));
    C c=tint(0xc3cc9e,0xd6cf9b,.39*sun(v.t));
    if(a>v.top()){
       Opacity heat(w*.441);rect(v.left()-1,v.top()-1,v.span+2,a-v.top()+1,c);
    }
    if(v.bottom()<=a)return;
    double f=min(v.bottom()+1.,horizon);
    for(int j=0;j<36;j++){
        double y=mix(a,f,j/36.),z=mix(a,f,(j+1.)/36.);
        Opacity heat(w*.441*step(horizon,lace,(y+z)*.5));
        rect(v.left()-1,y,v.span+2,z-y,c);
    }
}
}
