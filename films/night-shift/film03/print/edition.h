#pragma once
#include "weather.h"
// Public interface. The woodblock is 1800 by 1200 design units, with the
// margin inside the rectangle. RGB24 bytes are in scanline order, top first.
namespace edition {
namespace wood {
inline Pixels impress(const View&v){
 Layer l(v.w,v.h);auto c=l.cg;
 fill(c,0xf3e7cf);rect(c,0,0,1800,1200);
 push(c);if(v.print)clip(c,31,31,1738,1138);
 sky(c,v);mountain(c,v);snowfall(c,v,0);
 lake(c,v);shoals(c,v);windbank(c,v);snowfall(c,v,1);
 actors(l,v);shore(c,v);snowfall(c,v,2);
 if(v.sealed)sealmark(c);
 pop(c);if(v.print){fill(c,0xf3e7cf);rect(c,0,0,1800,31);rect(c,0,1169,1800,31);rect(c,0,31,31,1138);rect(c,1769,31,31,1138);}strands(c,v);
 return surface(l,v);
}
}
inline std::vector<unsigned char> make(int width,int height,char stage,bool seal=false){
 char label[2]={stage,0};auto v=wood::plan(label,0,1,width,height);v.sealed=seal;return wood::impress(v);
}
inline std::vector<unsigned char> match(int width,int height,char stage){
 char label[2]={stage,0};auto v=wood::plan(label,0,1,width,height);v.print=false;v.z=wood::bridge;return wood::impress(v);
}
}
