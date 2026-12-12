#pragma once
#include "coronula.h"

inline void drawWhale(Frame&frame,const Stage&stage){
    if(stage.whales.empty())return;
    cetus::Plate plate(stage,frame);
    for(size_t i=0;i<stage.whales.size();i++){
        plate.slot=U(i);
        cetus::Coronula<cetus::Plate>(plate,stage,stage.whales[i]).all();
    }
    plate.flush();
}
inline void whaleShadow(const Stage&stage,vector<ShadowTri>&out){
    cetus::ShadeMap shadows{out};
    for(const auto&p:stage.whales)cetus::Coronula<cetus::ShadeMap>(shadows,stage,p).all();
}
