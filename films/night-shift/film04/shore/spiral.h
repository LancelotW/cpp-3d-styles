#pragma once
#include "stage.h"
#include "spiralCoat.h"
#include "spiralBlue.h"
#include "spiralShore.h"
#include "spiralDetail.h"
inline void spiral(Stage&g,const ShellPose& s){
    using namespace shellwork;
    if(!s.visible)return;
    V center=shellCenter(s);
    float projected=s.D*g.cam.F/max(.02f,dot(center-g.cam.p,g.cam.f));
    int level=resolution(g,s,projected);
    if(!g.visible(center,.91f*s.D)){
        if(!g.visible(center,2.15f*s.D))return;
        level=0;
    }
    Mount a(s);
    if(s.id==0){cap(g,a,level,s.wet);return;}
    M outside(rgb(232,204,164),SHELL,s.id,.39f,s.wet,paintShell);outside.b=s.D;
    M inside(rgb(219,180,150),NACRE,s.id,.23f,s.wet,paintShell);inside.b=s.D;
    gastropod(g,a,s.id,level,outside,inside);
    deposit(g,a,s.id,level,s.wet,g.s);
}
