#pragma once
#include "stage.h"
#include "polisher.h"
#include "autumn_leaf.h"

namespace tessera {
// Measured in metres on the terrazzo. The horizontal axis in the final
// plan is -Z, vertical down the frame is +X. The centre is the middle
// clock over the key rack. The cabinet, carpet and camera share this mark.
constexpr float axis=4.524f;
constexpr float repeat=.536f, fringe=1.409f, jewel=3*repeat;
constexpr float head=-1.994f, park=-2.064f;
constexpr float redSize=.104f, lastSize=.140f;
constexpr float halfpi=solaire::pi*.5f;
inline V floorAt(float u,float v,float y=0){return {v,y,axis-u};}

struct Position{V p; float yaw,curl,pitch,roll;};
inline Position placement(double t){
    using namespace automatic64::timing;
    double f=(t-78)*24;
    double slide=drive(f,20,24,36,42), turn=drive(f,21,27,35,42);
    double tap=ease(f,78,81),tip=kick(f,80.7,2.31,1./5.2);
    float twist=-.460*(1-turn)+.129*(1-tap)-.020*tip;
    // The stalk lags the two outer lobes. A final correction a fraction
    // of a tooth in length makes the tip point exactly at the normal.
    return {floorAt(jewel-.009*(1-turn)+.003*(1-tap),-fringe-.050*(1-slide)-.007*(1-tap)),
        -halfpi+twist,float(.137+.026*std::sin(slide*solaire::pi)+.039*tip),
        float(.022+.032*std::sin(turn*solaire::pi)+.024*tip),float(-.021+.010*tip)};
}

// The exact serration that the fan touches, including the specimen's
// asymmetry, tilt and camber. A separate drawing of the whole blade is
// unnecessary. Blade::point is also the vertex used by the renderer.
inline V tooth(float t){
    Scene jig;
    Position q=placement(t);
    october::Blade b(jig,q.p,redSize,q.yaw,q.pitch,q.roll,q.curl,0xf1330a,519,3,0,.00016f);
    return b.point({0,1.111f});
}
inline float pressure(float f){
    using automatic64::timing::ease;
    return (ease(f,19.7,21.6)-ease(f,42.2,44.1))+.94*(ease(f,77.75,78.64)-ease(f,81.03,82.6));
}
inline automatic64::Pose machine(double t){
    using namespace automatic64;
    using namespace automatic64::timing;
    Pose p;
    double f=(t-78)*24, g=f-96, h=g-168;
    double back=drive(f,87,91,99,102),along=drive(g,34,47,121,135);
    double a=drive(g,7,15,27,34),b=drive(g,136,142,150,155);
    p.x=head+(park-head)*back;
    p.z=axis-jewel+(jewel+1.388)*along;
    p.yaw=(1+a-b)*pi64*.5+.011*kick(g,33.6,3.45,1./8.)
        -.013*kick(g,154.8,3.45,.126);
    p.pitch=-.0054*bump(f,20.3,4.1)+.0042*kick(f,43,3.31,1./8.1)
       -.0036*kick(f,79,3.61,.149)+.006*bump(f,94,3.4)+.011*bump(g,40,5.2)
       -.013*bump(g,131,5.76)+.0074*kick(g,135,4.61,1./9.4);
    p.roll=-.008*bump(g,14,4)+.006*kick(g,32,4.4,1./9.)
           +.007*bump(g,142,4)-.007*kick(g,155,4.1,.108);
    p.heave=.0017*kick(f,21,4.4,1./7.)+.0012*kick(f,79,3.6,.113)
           +along*(1-along)*.0028*std::sin(p.z*31);
    // First the telescoping feeler, then the two heavy drive wheels.
    double deployed=drive(f,10,14,17,20)-drive(f,43,46,51,54)
           +drive(f,72,74.3,77,78)-drive(f,82,84,88,92);
    p.reach=.030;
    if(deployed>0){
        V tip=tooth(float(t));
        // Two straight sections of the brass fan. The first tooth is
        // 25 mm above the floor, so contact is on a filament, not its foot.
        double rake=tip.y>=.025?.0025*(.049-tip.y)/.024:.0025+.0115*(.025-tip.y)/.015;
        double stroke=(tip.x-p.x-.346-rake-.00121+.0025*pressure(f))/.180;
        p.reach+=deployed*(stroke-p.reach);
    }
    p.brush=0;p.spin=.363;
    // While the chassis is travelling, the signal stays trained on the
    // selvedge. At the click it faces the drifting leaf, independent of yaw.
    p.turret=-.49*drive(g,16,23,30,41)-.36*ease(g,41,68)+.304*ease(g,78,108)
        -.377*ease(g,110,134)+.827*ease(g,136,155)
        -.250*drive(h,28,31,38,43)+.276*ease(h,50,65)-.31*ease(h,65,84);
    p.light=1.-ease(g,154.12,155.04)+ease(h,35.23,35.98)-ease(h,99.17,100.018);
    return p;
}

inline Position descent(double t){
    using october::spline;
    float f=(t-89)*24.f;
    // Air pockets and small reversals, each with a separately timed pitch.
    V q=spline(f,{{0,{-.74,3.28,1.14}},{11,{-.51,2.460,1.22}},
        {22,{-.087,2.112,1.34}},{34,{.405,1.948,1.44}},{40,{.460,1.781,1.5}},
        {54,{-.089,1.124,1.535}},{62,{-.321,.924,1.486}},{68,{-.301,.738,1.622}},
        {74,{-.115,.404,1.794}},{79,{.034,.195,1.570}},
        {82,{.012,.049,1.421}},{84,{0,.004,fringe}},{87,{.003,.002,fringe}},{90,{0,0,fringe}}});
    V a=spline(f,{{0,{-2.75,.89,.39}},{14,{-1.94,-.55,.7}},
        {24,{-1.09,-.84,-.16}},{35,{-.664,-.16,-.43}},{42,{.313,.81,.48}},
        {55,{1.352,-.43,.98}},{61,{1.82,-.78,.233}},{69,{2.19,-.475,-.57}},
        {75,{1.958,-1.137,-.19}},{79,{1.693,-.947,.097}},
        {82,{1.551,-.298,.096}},{83,{1.539,-.122,.055}},{84,{1.578,-.044,.028}},
        {86,{1.566,.060,-.013}},{88,{1.574,-.012,.009}},{91,{halfpi,.016,0}}});
    return {floorAt(q.x,q.z,q.y),a.x,float(.135+.068*std::sin(.428*f)*october::ease(f,87,77)),a.y,a.z};
}
// After contact the petiole comes down three frames later. Use its
// real end point to seat it. Only the free part below the sinuses bends.
inline void seatStem(october::Blade& b,size_t start,float t){
    if(t<92.19f)return;
    float f=(t-89)*24;
    float flex=october::ease(f,84,87);
    float tip=b.point({-.092f*b.asym,-1.23f}).y;
    float depth=(.00185f-tip)*flex;
    depth+=.0062f*(october::ease(f,87,88.5f)-october::ease(f,88.5f,92.5f));
    auto stem=[&](V& p){
        float v=-dot(p-b.origin,b.along)/b.r;
        p.y=std::max(.00025f,p.y+depth*solaire::step(.794f,1.232f,v));
    };
    for(size_t i=start;i<b.s.faces.size();i++){
        Facet& g=b.s.faces[i];stem(g.a);stem(g.b);stem(g.c);
    }
}
void garden(Scene&s,float t);
}
