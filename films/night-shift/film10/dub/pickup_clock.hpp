#pragma once
#include "pickup_choice.hpp"
namespace choice {
enum Shot { PRIZE, DISCOVER, PIN, WARN, BLIND, GLASS, TARGET, BARRAGE,
            DOORWAY, BROADSIDE, SPACE, SHELTER, REVERSE, JUMP, GATE,
            PILGRIMS, GOODNIGHT, SENTINEL };
struct Moment {const char *id;int first;float road;const char *setup;float supersample;};
// Exposure time and diegetic time are intentionally independent. The pin
// and the mirror spend the extra time on a consequence, not a repeated event.
inline constexpr Moment cuts[]={
 {"prize",1200,50.f,"skid",1.158f},
 {"discover",1224,51.055f,"slit",1.133f},
 {"pin",1248,51.58f,"jump",1.24f},
 {"warn",1278,52.04f,"scarlet",1.16f},
 {"blind",1296,52.52f,"slit",1.155f},
 {"glass",1320,52.89f,"door",1.175f},
 {"target",1344,53.265f,"jump",1.212f},
 {"barrage",1362,53.788f,"skid",1.16f},
 {"doorway",1416,55.695f,"slit",1.15f},
 {"broadside",1440,56.60f,"skid",1.183f},
 {"space",1464,57.38f,"inches",1.22f},
 {"shelter",1488,58.f,"visitor",1.215f},
 {"reverse",1584,62.f,"skid",1.158f},
 {"jump",1656,65.f,"jump",1.17f},
 {"gate",1752,69.f,"skid",1.165f},
 {"pilgrims",1872,74.f,"pilgrims",1.167f},
 {"goodnight",2064,82.f,"goodnight",1.189f},
 {"",2304,92.f,"",1.f}
};
inline int which(float screen){for(int i=1;i<=SENTINEL;i++)if(screen<cuts[i].first/24.f)return i-1;return GOODNIGHT;}
inline int count(int i){return cuts[i+1].first-cuts[i].first;}
inline float duration(int i){return count(i)/24.f;}
inline float factor(int i){return (cuts[i+1].road-cuts[i].road)/duration(i);}
inline float roadTime(int i,float screen){
 if(i>=SHELTER)return screen-4;
 return cuts[i].road+factor(i)*(screen-cuts[i].first/24.f);
}
inline float roadTime(float screen){return screen<=50.f?screen:roadTime(which(screen),screen);}
inline float fraction(int i,float screen){return (24.f*screen-cuts[i].first)/count(i);}
inline int indexOf(const std::string& name){for(int i=0;i<SENTINEL;i++)if(cuts[i].id==name)return i;return -1;}
}
