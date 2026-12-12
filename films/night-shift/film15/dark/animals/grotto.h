#pragma once
#include "pleon.h"
#include "glimpse.h"
#include "trawl.h"
namespace animals::driftwood {
inline V dash(float t){return shrimpEye(t+141.f);}
inline Stroke caridean(float sec){
    float t=sec-141.f;
    float flex=.118f*gaussian((t-.623f)/.321f)+
        .879f*gaussian((t-1.112f)/.0807f)+.743f*gaussian((t-1.513f)/.078f)
        +.827f*gaussian((t-2.201f)/.126f);
    float recoil=.97f*gaussian((t-1.314f)/.108f)+.85f*gaussian((t-1.707f)/.107f)+.914f*gaussian((t-2.453f)/.183f);
    float w=.425f-.32f*ss(-.067f,.697f,t)+.241f*ss(.868f,1.389f,t)-.694f*ss(1.511f,2.47f,t);
    float y=.046f+.132f*ss(-.13f,.85f,t)+.212f*flex-.147f*recoil+.164f*ss(1.38f,1.923f,t);
    V dir=un(V(w,y,-1));
    V q=dash(t),v=(dash(t+.008f)-dash(t-.008f))*(.5f/.008f);
    Stroke e(1,sec,.0926f,q,dir,v,flex,recoil);
    Space b=e.base();
    e.p-=b.dir(-.011f,.023f+.0036f*sinf(e.tick-1.184f),-.0645f);
    return e;
}
inline void livingGlass(Scene&s){
    if(s.shot!=dark::PARISH||s.s>144.75f)return;
    Stroke e=caridean(s.s);
    if(s.visible(e.p,e.L*1.36f))Caridea(s,e).draw();
}
}
