#pragma once
#include "stage.h"
#include "surf_water.h"
#include "surf_coast.h"
inline void surfGeometry(Stage&g,const Blocking&b){
    wash::tide.build(g.s);
    wash::foliage.build(g.s);
    wash::shoreline(g,b);
}
