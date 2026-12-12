#pragma once
#include <algorithm>
#include <cmath>

// The two low cameras and the mix use the same clock. Distances are metres,
// times are seconds in the shot, and shaft angles below are in turns.
namespace Rescue {
constexpr int mains=56, nose=78;
constexpr int thanks(int i){return i?109:82;}
constexpr double axle(int i){return (i?nose:mains)/24.;}
constexpr double rollStart=157.;  // first view is just past the 67 m cockpit cut
constexpr double rollIn=37.7;
inline double downstrip(double t){
    double q=std::max(t-axle(0),0.),brake=std::max(0.,q-1.401);
    return rollStart+rollIn*(t-axle(0))-1.71*q*q-.873*brake*brake;
}
inline double speed(double t){
    double q=std::max(t-axle(0),0.);
    return rollIn-3.42*q-1.746*std::max(0.,q-1.401);
}
inline double smooth(double x){
    x=std::clamp(x,0.,1.);return x*x*(3.-2.*x);
}
inline double integratedSmooth(double x){
    double u=std::clamp(x,0.,1.);
    return u*u*u*(1.-.5*u)+std::max(0.,x-1.);
}
inline double rollRPS(double t,int side){
    return (27.53+.094*side)*(1.-.296*smooth((t-axle(0)-.24)/5.1));
}
inline double rollTurns(double t,int side){
    return (27.53+.094*side)*(t-.296*5.1*integratedSmooth((t-axle(0)-.24)/5.1));
}
// Cutting the fuel on one engine just ahead of the other is visible even
// with the score down. At rest the angles remain constant across frames.
inline double runout(int side){return side>0?4.87:5.65;}
inline double idleRPS(double t,int side){
    return (17.17+.172*side)*(1.-smooth(t/runout(side)));
}
inline double idleTurns(double t,int side){
    const double stop=runout(side),u=std::min(t,stop);
    return (17.17+.172*side)*(u-stop*integratedSmooth(u/stop))+.095*side;
}
inline double vanRemaining(double t){
    return 1.-smooth((t*24./143.+.26)/1.06);
}
inline double vanZ(double t){return 395.6+24.4*vanRemaining(t);}
inline double vanX(double t){
    const double q=vanRemaining(t);
    return 28.35+q*(1.1+q*(2.7+3.4*q*q));
}
inline double vanDx(double q){return 1.1+q*(5.4+13.6*q*q);}
inline double vanYaw(double t){return std::atan(vanDx(vanRemaining(t))/24.4);}
inline double vanTravel(double t){
    const double q=vanRemaining(t),step=(vanRemaining(0.)-q)/24.;
    double length=0;
    for(int j=0;j<24;++j)length+=std::hypot(24.4,vanDx(q+step*(j+.5)));
    return length*step;
}
}
