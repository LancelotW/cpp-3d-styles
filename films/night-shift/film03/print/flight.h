#pragma once
#include "skein.h"
namespace edition::wood{
inline Pixels flying(const View& v){
 Layer l(v.w,v.h);auto c=l.cg;valley::Lens lens(v.t);
 push(c);v.project(c);valley::airSky(c,lens);valley::basin(c,lens);valley::walls(c,lens);valley::skein(c,lens);valley::shoulder(c,lens);valley::ridgeStart(c,lens);pop(c);
 snowfall(c,v,0);snowfall(c,v,1);actors(l,v);valley::nearRush(c,v);snowfall(c,v,2);strands(c,v);
 return surface(l,v);
}
}
