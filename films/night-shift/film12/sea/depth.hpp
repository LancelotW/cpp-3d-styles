#pragma once
#include "airlocks.hpp"
#include "seam.hpp"
#include "reef.hpp"
#include "sardines.hpp"
namespace tide {
inline void pool(const Lens&v){
 if(v.t<7.625||v.shore)return;
 save();basin(v);
 lightwell(v);skylights(v);plankton(v,0);
 shoal(v,0);garden(v);shoal(v,1);boiling(v);airUnder(v,false);
 restore();
}
inline void lowerPool(const Lens&v){
 if(v.t<7.625||v.shore)return;
 save();basin(v);
 plankton(v,1);airUnder(v,true);shoal(v,2);garden(v,true);
 restore();
}
} // tide
