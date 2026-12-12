#pragma once
#include <cmath>
constexpr double FILM=98.;
struct Picture {
 double duration=FILM;
 // Fixed new film clock: source durations and transients are never stretched.
 double at(double t)const{return t;}
 double hit(double t)const{return t;}
};
struct Edit{const char*name;double start,end;};
inline constexpr Edit edits[]={
 {"naked",0.00000000,5.00000000},
 {"scramble",5.00000000,11.00000000},
 {"found",11.00000000,16.00000000},
 {"beach",16.00000000,22.00000000},
 {"windfall",22.00000000,28.00000000},
 {"tooBig",28.00000000,36.00000000},
 {"landlord",36.00000000,42.00000000},
 {"queue",42.00000000,49.00000000},
 {"first",49.00000000,56.00000000},
 {"chain",56.00000000,66.00000000},
 {"fits",66.00000000,72.00000000},
 {"notice",72.00000000,76.50000000},
 {"return",76.50000000,79.50000000},
 {"heave",79.50000000,82.25000000},
 {"shield",82.25000000,84.25000000},
 {"listen",84.25000000,88.25000000},
 {"touch",88.25000000,92.00000000},
 {"together",92.00000000,98.00000000},
 };
namespace cue {
constexpr double firstPeck=65./24.,leafFree=183./24.,emptyTap=207./24.;
constexpr double capHook=290./24.,capClamp=323./24.,capLever=359./24.;
constexpr double wetHeel=24.4455,wetLip=26.1498;
constexpr double tinyArrives=73.+14./24.,heroStops=75.75;
constexpr double shade=77.+8./24.,decision=77.75;
constexpr double hook=80.+4./24.,skid=80.+20./24.,dig=81.+10./24.;
constexpr double flipStart=82.+10./24.,flipEnd=83.+8./24.,shieldHit=83.+11./24.;
constexpr double feeler=85.+16./24.,eye=86.,secondEye=86.+5./24.,safeLever=86.50;
constexpr double feelerTouch1=89.625,feelerTouch2=90.+5./24.;
constexpr double heroWait=93.+20./24.,caughtUp=95.75;
}
