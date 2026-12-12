#pragma once
#include <array>
#include <string_view>

namespace wire {
struct Region {const char*name;int begin,end;};
constexpr Region reels[]={
    {"shoes",0,12},{"place",12,24},{"plaza",24,36},{"harbour",36,50},
    {"pause",50,62},{"bow",62,76},{"meeting",76,88},{"north",88,102},
    {"corner",102,114},{"turn",114,126},{"second",126,139},{"air",139,152}
};
constexpr int frameRate=24;
constexpr int reelFrames=frameRate*reels[std::size(reels)-1].end;
inline int startFrame(int index){return frameRate*reels[index].begin;}
inline double exposure(int index,int frame){
    return (startFrame(index)+frame+.5)/frameRate;
}
}
