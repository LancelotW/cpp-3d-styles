#pragma once
#include "stage.h"
namespace shellwork {
// Largest useful projected diameter of each object in a cut, referred to the native
// frame. Keep tessellation and the population of adherent grains constant as the
// camera moves. The distant row in hello is deliberately far out of focus.
inline int resolution(const Stage&g,const ShellPose&s,float projected){
    static constexpr float boundary[]={8,14,20,28,34,41,48,58,64,72,79,88};
    static constexpr unsigned short diameter[12][6]={
       {963,0,0,0,0,0},
       {308,0,0,0,0,155},
       {178,0,0,0,0,827},
       {538,0,0,0,737,1279},
       {827,0,0,0,960,994},
       {234,230,296,355,481,554},
       {0,0,340,575,684,910},
       {504,571,806,890,946,0},
       {659,822,0,0,0,0},
       {574,884,0,0,0,0},
       {178,1017,82,82,82,82},
       {347,372,362,359,366,371}
    };
    int shot=0;
    while(shot<11&&g.s>=boundary[shot])++shot;
    float hint=diameter[shot][s.id];
    if(hint&&g.w>1.67f*g.h){
        float reference=hint*(g.w/2016.f);
        projected=reference;
    }
    return projected>720?4:projected>405?3:projected>187?2:projected>86?1:0;
}
}
