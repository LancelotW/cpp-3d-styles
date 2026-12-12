#pragma once
#include <algorithm>
#include <cmath>

// AUTOMATIC, in metres, radians and seconds of the finished film.
// yaw zero looks at the park. Right and forward give the floor's two axes.
// Signal turret angle is *relative* to the body. Spin is accumulated radians.
namespace automatic64 {
struct Pose {
    double x=0, z=0, yaw=0;
    double pitch=0, roll=0, heave=0, turret=0, light=0, brush=0, spin=0;
    double incline=.036;
    // The same travelling saddle seen in the lift. Home is flush
    // with the collar. Motion is measured along the two guide axes.
    double jack=0, overhang=0;
    double reach=0; // fraction of the additional 18 cm of feeler travel
};
struct Point { double x,y,z; };
constexpr double pi64=3.14159265358979323846;
namespace timing {
inline double sat(double u) {return std::max(0.,std::min(1.,u));}
inline double ease(double t,double a,double b) {
    double q=sat((t-a)/(b-a)); return q*q*(3.-2.*q);
}
// Integral of ease. Joining two of these gives acceleration, cruise, braking
// with no discontinuities, and wheel / belt phase survives arbitrary seeks.
inline double area(double t,double a,double b) {
    const double q=sat((t-a)/(b-a));
    return (b-a)*q*q*q*(1.-.5*q)+std::max(0.,t-b);
}
inline double drive(double t,double a,double b,double c,double d) {
    if(t<=a)return 0.;
    if(t>=d)return 1.;
    return sat((area(t,a,b)-area(t,c,d))/(.5*(c+d-a-b)));
}
inline double kick(double t,double cue,double width=.15,double hz=3.84) {
    const double u=t-cue;
    return u<0?0.:std::exp(-u/width)*std::sin(2*pi64*hz*u);
}
inline double bump(double t,double cue,double width) {
    const double q=(t-cue)/width; return std::exp(-q*q);
}
struct Value { double p,v; };
inline Value curve(double t,double a,double b,double A,double B,double va,double vb) {
    const double q=sat((t-a)/(b-a)), d=b-a;
    return {A+(B-A)*q*q*(3.-2.*q)+d*q*(1.-q)*(va*(1.-q)-vb*q),
        6.*(B-A)*q*(1.-q)/d+va*(1.-q)*(1.-3.*q)+vb*q*(3.*q-2.)};
}
// The centre-line tangent is the steering angle throughout the slalom.
// The leading edge of the brush assembly is 34 cm ahead of the centre.
// Position, velocity and curvature are shared across the capture marks.
// Preserving the second derivative here keeps steering continuous as a
// rear wheel briefly reverses to thread back around the next leaf.
inline Value rollCurve(double t,double a,double b,double A,double B,
                       double va,double vb,double aa,double ab) {
    const double d=b-a,u=sat((t-a)/d);
    const double off=B-A-va*d-.5*aa*d*d;
    const double dv=d*(vb-va)-aa*d*d,da=d*d*(ab-aa);
    const double c3=10*off-4*dv+.5*da,c4=-15*off+7*dv-da,c5=6*off-3*dv+.5*da;
    double z=A+u*(d*va+u*(.5*aa*d*d+u*(c3+u*(c4+c5*u))));
    double v=va+u*(aa*d+u*(3*c3+u*(4*c4+5*c5*u))/d);
    return {z,v};
}
struct Mark { double t,x,z,vx,vz,ax,az; };
constexpr Mark marks[]={
    {26.72,.28,.815,0.,0.,-1.45,1.85},
    {28.20,-.420,2.08-.34*.866025403784439,-.345,.69*.866025403784439,1.03,-.76},
    {30.15,.150,2.472,.516,.387,-.51,.046},
    {32.25,.076,3.58-.34*.916515138991168,-.252,.63*.916515138991168,.31,.48},
    {33.43,0.,3.86,0.,0.,0.,-1.57}
};
inline void arc(double t,Pose& p) {
    int i=0;while(i<3&&t>marks[i+1].t)++i;
    const Mark &a=marks[i],&b=marks[i+1];
    double tx=std::max(marks[0].t+.00001,std::min(marks[4].t-.00001,t));
    Value x=rollCurve(tx,a.t,b.t,a.x,b.x,a.vx,b.vx,a.ax,b.ax);
    Value z=rollCurve(tx,a.t,b.t,a.z,b.z,a.vz,b.vz,a.az,b.az);
    p.x=x.p;p.z=z.p;
    p.yaw=-pi64-std::atan2(x.v,z.v);
    if(i==3) p.yaw+=( -pi64-p.yaw)*ease(t,33.02,33.43);
}
inline double startArc() {Pose p;arc(26.72,p);return p.yaw;}
} // namespace timing

inline double entry(double t) {
    using timing::drive;
    return 1.-drive(t,8.025,8.44,9.29,9.7)
            +drive(t,20.4,20.76,21.24,21.6)-drive(t,29.3,29.61,30.27,30.6)
            +drive(t,46.1,46.54,47.21,47.65)-drive(t,52.6,52.93,53.57,53.9);
}
inline double lift(double t) {
    using timing::drive;
    return drive(t,62.8,63.14,64.07,64.43)-drive(t,67.7,68.23,68.96,69.45);
}

inline Pose libraryPose(double t) {
    using namespace timing;
    Pose p;
    constexpr double inAngle=.6107259643892087;
    constexpr double depart=61.30, up=62.25, stop=66.565;
    constexpr double goSpeed=5.6/(65.5-(depart+up)*.5);
    constexpr double brake=2*(65.5+1.02/goSpeed)-stop;
    if(t<17.15){
        double d=sat((t-area(t,5.61,6.05))/5.83);
        p.x=-2.03+2.31*d;p.z=7.4-3.30*d;
        p.yaw=inAngle*(1.-drive(t,15.56,15.86,16.09,16.35))-.038*kick(t,16.28,.185,3.06);
    } else if(t<26.72) {
        p.x=.28;
        if(t<=20.10) {
            constexpr double speed=(2.65-.16*.55)/(20.1-17.15-.255-.16);
            p.z=4.10-speed*area(t,17.15,17.66)+(speed-.55)*area(t,19.78,20.10);
        } else if(t<20.57) p.z=curve(t,20.1,20.57,1.45,1.24,-.55,-.245).p;
        else if(t<21.35) p.z=curve(t,20.57,21.35,1.24,1.10,-.245,-.145).p;
        else p.z=curve(t,21.35,22.4,1.10,.815,-.145,0.).p;
        p.yaw=startArc()*drive(t,25.68,26.03,26.39,26.72);
    } else if(t<33.43) {
        arc(t,p);
    } else if(t<48.30) {
        p.yaw=-pi64+1.42*drive(t,34.10,34.38,34.69,34.95)
              +(pi64-1.42)*drive(t,36.20,36.46,36.74,36.98)
              +.022*kick(t,34.90,.138,3.20)+.035*kick(t,36.94,.178,2.8);
        p.z=3.86-2.19*drive(t,38.,38.86,40.10,41.05);
        // The machine is trying to land just outside the sensor's 1.45 m line.
        p.z-=.112*ease(t,41.09,41.75)-.049*ease(t,41.86,42.23);
        p.z-=.087*ease(t,42.40,43.06)-.038*ease(t,43.22,43.59);
        p.z-=.075*ease(t,43.86,44.46)-.024*ease(t,44.58,44.87);
        if(t>=45.15)
            p.z=t<=45.75?curve(t,45.15,45.75,1.507,1.45,0.,-.14).p:
                          curve(t,45.75,46.07,1.45,1.385,-.14,0.).p;
    } else if(t<depart) {
        p.z=1.385+.178*ease(t,48.30,48.81)+1.837*drive(t,49.01,49.63,51.28,52.15);
        p.yaw=pi64*drive(t,59.25,59.78,60.48,60.85)+.039*kick(t,60.715,.112,3.7)*(1.-ease(t,60.775,60.85));
    } else {
        p.z=3.4+goSpeed*(area(t,depart,up)-area(t,brake,stop));
        p.yaw=pi64*(1.-drive(t,66.23,66.53,66.97,67.20))-.026*kick(t,67.07,.125,3.9)*(1.-ease(t,67.14,67.2))
                +pi64*.1*drive(t,72.60,72.83,73.03,73.25)+.010*kick(t,73.13,.16,3.8)*(1.-ease(t,73.20,73.25));
    }
    // The brass scanner leads the cast body. No servos move during the holds.
    p.turret=-inAngle*(drive(t,13.44,13.69,14.075,14.255)-
                      drive(t,15.56,15.86,16.09,16.35))
             -.037*kick(t,14.208,.127,4.6)
             -.41*(ease(t,25.19,25.66)-ease(t,25.69,26.3))
             +.70*(ease(t,35.5,36.14)-ease(t,36.2,36.88))
             +.05*(ease(t,72.54,72.78)-ease(t,72.78,73.2));
    p.light=ease(t,14.273,14.337)-ease(t,59.05,59.22)+ease(t,74.129,74.19);
    // Counter-rotating polishing discs, slowed by loads. The last unproductive
    // pulse is exactly half a revolution with a small elastic recoil.
    p.brush=1.; double phase=t;
    auto motor = [&](double change,double a,double b){
        p.brush+=change*ease(t,a,b); phase+=change*area(t,a,b);
    };
    motor(-.78,5.61,6.28);motor(-.22,10.73,11.49);motor(1.,16.67,17.45);
    motor(-.69,22.40,23.03);motor(.69,25.68,26.53);
    motor(-.80,32.97,33.69); motor(.80,37.97,39.04);
    motor(-.39,40.63,41.23);motor(.21,45.34,46.1);
    motor(-.82,50.30,52.15);
    constexpr double pulse=.5/(4.6*.325);
    motor(pulse,57.55,57.69);motor(-pulse,57.74,58.15);
    for(double when:{4.65,22.40,28.20,30.15,32.25}) {
        motor(-.27,when-.060,when+.005);motor(.27,when+.017,when+.177);
    }
    p.brush=std::max(0.,p.brush);
    p.spin=2*pi64*4.6*phase-.074*kick(t,58.08,.11,4.1);
    // Two telescopic guides carry a fan of flexible edge whiskers.
    p.reach=(ease(t,19.94,20.51)-ease(t,20.63,21.18))*.82+
           .12*(ease(t,40.36,41.05)-ease(t,46.19,46.72))+
           .41*(ease(t,41.09,41.64)-ease(t,41.88,42.33))+
           .59*(ease(t,42.40,42.97)-ease(t,43.13,43.57))+
           .78*(ease(t,43.86,44.38)-ease(t,44.59,44.95))+
           .88*(ease(t,45.13,45.75)-ease(t,46.19,46.72))+
           .18*(ease(t,57.55,57.73)-ease(t,57.80,58.15));
    // Sprung upper housing. The driven wheels and brush rings stay grounded.
    p.pitch=.0020*p.brush*std::sin(1.013*p.spin)+.038*kick(t,4.606,.177,4.3)
         -.018*bump(t,5.95,.132)+.014*kick(t,6.019,.20,3.35)
         +.013*bump(t,17.43,.18)-.013*bump(t,19.99,.155)
         -.016*bump(t,22.41,.105)+.016*kick(t,22.41,.177,3.7)
         -.021*bump(t,45.83,.137)+.027*kick(t,45.85,.183,3.7)
         -.022*kick(t,48.31,.28,2.45)+.025*kick(t,52.022,.24,2.8)
         -.016*kick(t,57.53,.210,3.65)+.011*bump(t,61.72,.235)
         +.026*kick(t,65.39,.13,4.5)-.027*kick(t,65.53,.145,4.)
         -.014*bump(t,66.15,.25);
    p.heave=.00053*p.brush*std::sin(p.spin*.77)+.0055*bump(t,4.66,.051)
         +.0042*kick(t,4.684,.125,4.88)+.0056*bump(t,65.47,.047)
         +.0031*bump(t,65.59,.047)+.0027*kick(t,65.59,.147,4.1);
    p.roll=.011*kick(t,4.634,.142,4.1)-.017*kick(t,16.276,.22,3.3)
         -.015*bump(t,28.53,.265)+.014*bump(t,30.65,.48)
         -.008*bump(t,32.45,.276)-.018*kick(t,36.94,.215,3.5)
         +.038*kick(t,48.13,.50,1.84)+.025*kick(t,60.774,.223,3.)
         -.024*kick(t,67.10,.204,2.94);
    return p;
}

inline Point mount(const Pose& p,double right,double height,double forward) {
    double c=std::cos(p.roll),s=std::sin(p.roll);
    double x=c*right-s*(height-.105),y=s*right+c*(height-.105);
    c=std::cos(p.pitch);s=std::sin(p.pitch);
    double f=c*forward-s*y;
    return {p.x+x*std::cos(p.yaw)+f*std::sin(p.yaw),
            .105+p.heave+c*y+s*forward,
            p.z+x*std::sin(p.yaw)-f*std::cos(p.yaw)};
}
// Incident point for the focus rack, suspended & revolving with the head.
inline Point glass(const Pose& p) {
    double forward=.025+p.overhang+.0818*std::cos(p.incline);
    return mount(p,-.045+forward*std::sin(p.turret),.4247+p.jack-.0818*std::sin(p.incline),.035+forward*std::cos(p.turret));
}
} // namespace automatic64
#include "courage.h"
