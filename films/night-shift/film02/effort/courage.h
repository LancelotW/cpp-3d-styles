#pragma once
#include "last_try.h"
// For these four shots the hotel, the approaching lift and the world outside
// are still on the bellhop's first clock. The machine gets eight extra seconds
// to try one more time. Wheel odometers are integrated in real screen time.
namespace automatic64 {
inline double hotel(double t){
    if(t<=58.43)return t;
    if(t>=67.25)return t-8.;
    using namespace timing;
    return t-area(t,58.43,58.85)
            +.61*drive(t,59.75,60.3,66.7,67.25);
}
inline Pose pose(double t){
    using namespace timing;
    Pose p=libraryPose(hotel(t));
    if(t<57.245 || t>=72.05)return p;
    auto rise=[&](double a,double b){return ease(t,a,b);};
    auto hold=[&](double a,double b,double c,double d){return rise(a,b)-rise(c,d);};
    auto shove=[&](double a,double b,double c,double d){return drive(t,a,b,c,d);};
    // Wind up in reverse, gather speed, stop the housing against its springs.
    double wind=shove(59.675,59.805,60.115,60.302);
    double there=shove(60.373,60.684,61.492,61.679);
    double back=shove(61.954,62.187,62.784,63.134);
    double compress=rise(61.617,61.695)-rise(61.695,61.829);
    p.z+=.085*wind-1.118*there+1.033*back-.016*compress;
    p.z-=.011*hold(57.524,57.711,57.78,58.135)+.004*hold(58.413,58.463,58.489,58.59);
    double elbow=hold(59.69,60.145,61.734,62.01);
    double shake=kick(t,61.59,.197,3.14);
    p.reach+=.823*elbow+.311*hold(61.99,62.19,62.76,63.16);
    // The second little click is barely enough to turn the unloaded discs.
    double crank=0,spin=0;
    auto dc=[&](double w,double a,double b){
        crank+=w*rise(a,b); spin+=w*area(t,a,b);
    };
    dc(.097,58.398,58.462);dc(-.097,58.465,58.524);
    dc(1.09,60.04,60.333);dc(.093,60.43,60.74);dc(-1.183,61.516,61.714);
    dc(.687,61.954,62.218);dc(-.687,62.661,62.966);
    for(double hit:{60.75,61.083333,61.375}){
        dc(-.34,hit-.052,hit+.009);dc(.34,hit+.014,hit+.086);
        p.roll+=(hit==61.083333?-.022:.022)*kick(t,hit,.106,4.28);
    }
    p.brush+=std::max(0.,crank);
    p.spin+=spin*2*pi64*4.6-.09*kick(t,58.46,.089,6.01)-.23*shake;
    // Different rates on the lamp, the carriage and the little knurled ring.
    // The eye leads the turn, then the weight catches it.
    double flinch=kick(t,57.915,.159,3.93);
    double left=shove(58.609,58.659,58.769,58.831);
    double right=shove(59.028,59.106,59.267,59.339);
    double resolve=shove(59.554,59.638,59.755,59.843);
    double search=.576*left-1.041*right+.465*resolve;
    double look=hold(61.589,61.826,62.531,62.891);
    double survey=hold(62.88,63.13,63.18,63.655);
    double tick=kick(t,58.426,.088,5.91);
    double tighten=hold(59.69,59.97,60.36,60.665);
    p.turret=search-.045*flinch+.205*look-.202*survey
             -.029*kick(t,58.769,.071,5.5)+.038*kick(t,59.281,.124,4.7)+.029*shake;
    p.incline=.036+.059*rise(57.59,58.343)-.083*flinch+.044*tick-.072*resolve
             +.111*tighten+.077*elbow+.073*look+.067*survey;
    p.pitch+=.017*flinch-.009*tick-.036*tighten+.027*bump(t,60.541,.169)
            -.055*bump(t,61.645,.083)-.032*shake-.021*bump(t,62.084,.132)
            +.025*bump(t,62.896,.193)-.011*survey;
    p.heave+=-.005*tighten+.0033*elbow+.0022*crank*std::sin(p.spin)-.005*compress;
    p.roll+=.024*search+.012*survey;
    p.light=std::clamp(1.-.29*bump(t,57.603,.048)-.258*bump(t,57.987,.058)
          -.427*bump(t,58.442,.056)-.108*hold(58.287,58.465,59.687,60.02)-.167*crank,0.,1.);
    if(t<63.5)return p;

    // The flying maple interrupts the proud lift. Lead the weight with
    // the glass, catch the bounce with it, then let the brush start out
    // by habit. It cannot reach even halfway across the bare tile.
    using namespace last_try;
    double proud=hold(up,63.84,down,64.37);
    double see=hold(64.035,64.174,64.197,64.374);
    double check=hold(down,64.272,64.306,64.495);
    double fix=hold(64.30,64.64,65.641,66.012);
    double fetch=hold(feel,65.020,give,65.474);
    double fluster=kick(t,land,.137,4.38);
    double buckle=kick(t,give,.138,4.02);
    p.reach+=.496*fetch-.032*buckle*fetch;
    p.turret+=.172*see-.076*check+.131*fix+.019*fluster;
    p.pitch+=.032*proud-.016*fix-.013*fetch+.012*buckle;
    p.heave+=.0062*proud-.003*fetch;
    p.roll+=.019*see-.008*check+.011*fetch;

    // Two separate drops. He gets the spindle part of the way back up,
    // holds there, then the pawl gives way. Keep him folded through the
    // cut. He looks back at the leaf while the wheels start to turn.
    double brace=hold(catchAgain,65.964,lose,66.486);
    double lower=hold(lose,66.49,follow,68.444);
    double fall=hold(slip,bottom,67.938,69.144);
    double stop=kick(t,bottom-.022,.144,3.41);
    double late=hold(turn+.073,67.792,67.849,68.470);
    double depart=rise(release,coast);
    double downLook=rise(64.167,land+.026)*(1.-depart);
    p.turret+=.142*brace+.092*lower-.189*fall-.423*late
            +.048*kick(t,68.386,.239,2.48);
    p.incline+=-.124*proud-.092*see+.033*check+.499*downLook
             -.054*fluster-.164*brace+.036*lower+.212*fall+.046*stop
             -.075*rise(67.887,68.478)*(1.-depart)+.013*depart;
    p.pitch+=.014*brace-.020*lower-.037*fall-.016*stop;
    p.heave+=.002*brace-.0036*lower-.0093*fall-.0031*stop;
    p.roll+=-.014*lower-.015*fall-.032*late+.011*kick(t,68.591,.2,2.9);

    // Raise the barrel before looking down. A sliding forward yoke
    // keeps the lower rim clear of the stationary turntable at full bow.
    double out=rise(63.50,63.739)*(1.-rise(68.794,69.498));
    p.jack=.027*out+.009*proud+.037*downLook+.009*brace
           -.007*lower-.019*fall-.003*stop;
    p.overhang=.061*rise(64.197,64.612)*(1.-depart)+.009*fall;
    p.light=std::clamp(1.-.165*fix-.148*fetch-.24*rise(give,65.455)
           +.111*brace-.24*rise(lose,66.465)-.278*rise(slip,bottom)
           -.269*rise(dark-.022,dark+.051),0.,1.);
    return p;
}
}
