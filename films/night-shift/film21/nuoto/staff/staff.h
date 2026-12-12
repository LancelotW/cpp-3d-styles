#pragma once
#include "guard.h"
#include "parade.h"
#include "grandstand.h"

namespace staff {
inline void draw(const stage::Cue& c){
    if(c.shot==PROGRAMME||c.shot==LAST||c.shot==FINE)return;
    tribuna::publicGallery(c);
    parade(c);
    int level=c.shot==RULES?3:c.shot==RUN||c.shot==GAIT?2:0;
    if(seen(c,RulesPanel::centre,.99f,.18f))RulesPanel{{level}}.draw(c.eye.z<9.2f);
    if(seen(c,{3.85f,1.11f,9.19f},1.08f,.18f))Vigil(c,{level}).draw();
}
} // namespace staff
