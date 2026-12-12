#pragma once
#include "anatomy.h"
namespace wire::artist {
// Proxy for casting on the chock and cable. No bird or camera dependencies.
// call feet(frame, 1) for the near (right) shoe on the first mounting.
struct SoleShadow {
 V heel,heart,ball,toe,ankle;
};
inline SoleShadow feet(const Frame& frame,int side){
   Beat motion(frame.t);
   Foot q;q.fit(frame,motion,side);
   return {q.at(-.121,.029),q.at(-.039,.031),q.at(.066,.018),q.at(.121,.022),q.ankle};
}
}
