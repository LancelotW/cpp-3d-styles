#pragma once
#include "glaze.hpp"
#include "limbs.hpp"

namespace pond {
// A single close performer can occupy the macro lens at a time. Keep its
// skin coordinates and matching triangle vertices at the shutter's two
// endpoints. The same anatomical mesh is exposed from either side of the
// cut, independently of which frame is asked for first.
inline void closePerformer(Scene& scene,const Life& a,const Life& before,const Life& rest,int id){
    auto assemble=[&](Scene& s,const Life& pose,int pass){
        Sculpt toad{s,pose,id,2};
        toad.tracing=pass;
        body::sculpt(toad);limbs::sculpt(toad);glaze::dress(toad);
    };
    Scene record;
    skinBinding.prepare(id);
    if(skinBinding.neutral.empty())assemble(record,rest,1);
    assemble(record,before,2);
    assemble(scene,a,3);
    assert(skinBinding.current.size()==skinBinding.previous.size()&&skinBinding.current.size()==skinBinding.neutral.size());
}
}
