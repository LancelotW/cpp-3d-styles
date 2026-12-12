#pragma once

// The walk chart contains exact times of first ground contact. A foot can
// be stationary while the heel, shoulder, litter and head are still settling.
// Both the close bank drawings and the wide river drawings use this response.
namespace giants {
inline double weightPulse(double age) {
    if(age<=0. || age>.54)return 0.;
    double load=step(.0,.095,age)*step(.331,.128,age);
    double rebound=step(.201,.338,age)*step(.54,.352,age);
    return load-.254*rebound;
}
inline double chargeLoad(const Pose& g) {
    return g.calf ? 0. : window(g.s,46.5,46.972,60.55,61.);
}
inline void takeWeight(Pose& g) {
    double inShot=chargeLoad(g);
    if(inShot<=0.)return;
    double fore=0.,hind=0.,nod=0.;
    for(int i=0;i<4;++i){
        double age=g.s-g.gait[i].down;
        if(i<2){
            fore+=weightPulse(age);
            nod+=weightPulse(age-.077);
        }else hind+=weightPulse(age);
    }
    double drive=inShot*(.73+.27*step(118.,204.,g.velocity));
    // Rear thrust tips the howdah forward, then the forelegs take the
    // load. The near and far feet keep their original world coordinates.
    g.shoulder.y+=g.scale*drive*(3.9*fore+.84*hind);
    g.shoulder.x+=g.side*g.scale*drive*(1.37*hind-.81*fore);
    g.pitch+=drive*(.0122*fore-.014*hind);
    g.headMove.y+=drive*(2.93*nod-1.023*fore);
    g.headAngle+=drive*(.016*nod-.011*hind);
    g.ear+=drive*(.126*nod-.087*fore);
    // The two animals stop separately. The head passes the planted pad
    // and rises before the brass rail has finished rocking.
    double u=g.s-arrest(g.side);
    double check=window(u,-.148,.103,.167,.514)-.32*window(u,.284,.534,.581,.899);
    g.shoulder.y+=inShot*g.scale*5.37*check;
    g.pitch+=inShot*.023*check;
    g.headMove+=P{3.9,5.7}*(inShot*check);
    g.headAngle+=inShot*.042*check;
    g.ear+=inShot*.24*window(u,-.05,.24,.4,.86);
}
}
