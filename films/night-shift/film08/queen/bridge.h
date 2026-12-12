#pragma once
#include "../stage/puppet.h"
#include <array>

// This is the joint between the two cameras. The insert is measured in
// millimetres looking down at the Queen's hands. The box camera faces her.
// Each cut cuff carries its last ring of silk and the direction of its warp.
namespace loge {
using stage::V;
enum class Clip { Chance, Who, Solo };
struct Mount {
    V centre,right,up,front;
    V p(V v)const{return centre+right*v.x+up*v.y+front*v.z;}
    V dir(V v)const{return right*v.x+up*v.y+front*v.z;}
};
struct Wrist {
    V centre,axis,across;
    std::array<V,26> hem;
};
struct Gloves {
    Wrist arm[2];
    V jewel,nip[2];
};
Gloves playHands(const Mount& box,const Mount& instrument,float frame,Clip clip);
}
