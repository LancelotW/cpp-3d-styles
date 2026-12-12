#pragma once
#include "geometry.h"
struct RoverPose{
    V yellow=V(.66,.36,.051), roof=V(.728,.664,.499);
    float power=0;   // 0..1 incandescent lamps
    float rotation=0,steer=0; // forward distance / .381 m, front wheel yaw in radians
    float pitch=0,roll=0,lift=0; // sprung body motion around axles
    float wheelLift[4]={}; // back left, back right, front left, front right
    float gesture=0,shake=0,wiper=0; // turn to key, engine rattle
    int lod=0;       // 0 hero, 1 nearby, 2 town, 3 aerial
    int id=0;
    bool driver=true,glass=true,hood=true;
};
void rover(Set&s,const RoverPose&pose);
