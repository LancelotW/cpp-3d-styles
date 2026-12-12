#pragma once
#include "lorgnette.h"
#include "glass.h"
#include "coiffure.h"
#include "ermine.h"
#include "velvet.h"
namespace loge {
inline void eraseMiniature(){
    mesh.erase(std::remove_if(mesh.begin(),mesh.end(),[](const Face& t){return t.layer==SOLOIST;}),mesh.end());
}
inline void dressing(const Act& f){
    layer=HALL;
    float full=2*sqrtf(sq(6.6f)+sq(8.25f))*tanf(.144f);
    balconette(f.space.p,f.space.x,f.space.z,full,0,true);
    eraseMiniature();layer=HALL;
    upholstery(f);
}
inline void Maker::queen(const Gloves& gloves)const{
    layer=f.far?FACES:STAR;
    size_t gownAt=mesh.size();
    neck();gown();
    size_t faceAt=mesh.size();
    visage();coif();
    if(f.far){
        // The bounced light from the footlights reaches the upper box.
        for(size_t i=gownAt;i<mesh.size();i++){
            auto& m=mesh[i].mat;
            float k=i>=faceAt?(m.kind==SKIN?1.43f:1.24f):1.149f;
            m.rgb=m.rgb*V(k,k+.061f,k+.096f);
        }
    }
    if(f.far)layer=SOLOIST;
    diadem();
    for(int s:{-1,1})arm(s,gloves.arm[s>0]);
}
inline Gloves perform(Act& f){
    layer=f.far?SOLOIST:STAR;
    auto gloves=playHands(mount(f.space),mount(f.offer),f.macro,f.clip);
    f.focus(gloves.jewel);
    Maker(f).queen(gloves);
    return gloves;
}
}
