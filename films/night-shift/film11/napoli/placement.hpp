#pragma once
#include "gallery.hpp"
namespace salone::museum {
struct Pedestal {
    float x,z,angle,breadth;
    int collection;
    Basis pose()const{return moveTo({x,floorY,z})*yaw(angle);}
};
constexpr Pedestal displays[]={
    {-1934,3657,.224f,1534,0},
    {2152,3940,-.381f,1749,1},
    {2901,5940,-1.347f,1652,2},
    {-2940,5842,1.093f,1934,5},
    {3032,7909,-1.528f,1504,3},
    {-2391,-2990,.347f,1922,0},
    {2338,-2840,-2.581f,1397,1}
};
}
