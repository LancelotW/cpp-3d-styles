#pragma once
#include "brush.hpp"
namespace shore {
// Cooler mineral lights and a little iron in the half-tone.
constexpr C ripple=0x428b85,  thinWater=0x96b99e, poolShade=0x155657;
constexpr C greengold=0x97b462,grassLight=0xd4d881,deepLeaf=0x1c5147;
constexpr C fineGold=0x9cc58d38, glisterGold=0xdff4d982,glisterWhite=0x8cfff7ce;
constexpr C seed=0x953d29, stalkInk=0x314632, stalkGold=0xa8bd58;
inline void underWater(const View&v){
    Stroke coat;
    for(int side:{RED,BLUE}){
        for(int i=0;i<=288;i++) {
            double d=mix(-4800.,6400.,(side==RED?i:288-i)/288.);
            coat.L(v.bank(side,d));
        }
    }
    paint(coat,v.calf?0x60a791:ripple);
}
}
