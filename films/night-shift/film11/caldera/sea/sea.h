#pragma once
#include "../api.h"
#include "ocean.h"
#include "hands.h"
#include "sailmotion.h"

inline void seaGeometry(Stage&g){littoral::craft(g);}
inline void seaLayer(Frame&frame,const Stage&g,const Weather&weather){
    littoral::expose(frame,g,weather);
}
