#pragma once
#include "colony.h"
namespace reef {
inline void build(Scene&s){
    if(s.shot<dark::WINTER)return;
    if(s.shot==dark::WINTER){anatomy(s);return;}
    Habitat h(s);anatomy(h);h.inhabitants();
}
}
