#pragma once
#include "../api.hpp"
namespace muster {
using namespace ford;

// The front rank keeps the same ground throughout. A little compression travels
// up each file as it nears the bank. Distances below are cm still to cover.
inline double herm(double a,double b,double da,double db,double u,double len) {
    double v=1-u;
    return mix(a,b,u*u*(3-2*u)) + u*v*len*(da*v-db*u);
}
inline double toGo(int side,double t) {
    const bool redcourt=side==RED;
    double start=redcourt?2625.:2955., pace=redcourt?109.:118.;
    const double middle=redcourt?925.:1010., end=redcourt?40.2:41.5, speed=redcourt?77.:84.;
    if(t<7)return start+pace*(7-t);
    if(t<25)return herm(start,middle,-pace,-speed,(t-7)/18.,18);
    if(t>=end)return 0;
    double a=end-3.5, stop=3.5*speed*.406;
    if(t<a)return herm(middle,stop,-speed,-speed*.815,(t-25)/(a-25),a-25);
    return herm(stop,0,-speed*.815,0,(t-a)/3.5,3.5);
}
struct Seat {
    int side;
    double x,z,delay=0;
    double travel(double t)const {return toGo(side,t-delay);}
    double X(double t)const {return x-side*travel(t);}
    P feet(const View& v)const {return v.ground(X(v.t),z);}
    P mark(const View& v,double across,double up)const {return feet(v)+P{side*across,-up}*v.scale(z);}
};
constexpr Seat bugler{RED,-2175,-285}, stallion{RED,-2656,-818,.125}, nagara{BLUE,2580,-653,.38};
inline void look(View& v,const Seat& seat,double front,double height,double span,double pitch,double f=12300) {
    // Choose a centre that places this actor exactly on the optical axis.
    const double x=seat.X(v.t);
    v.lens({x+seat.side*front,(bed(x,seat.z)-height-pitch*seat.z)*f/(f+seat.z)},span*f/(f+seat.z),pitch,f);
}
constexpr Seat veteran{BLUE,2118.53,-266.8,-.009};
// A single upturned ear catches the order after the steel has rung.
inline void shieldLens(View& v) {
    v.take=3;
    double up=step(142.53,143.47,v.t);
    look(v,veteran,mix(21.4,8.8,up),mix(128.4,143.1,up),mix(159.,122.,up),.326,10310.);
}
inline void lens(View& v) {
    double t=v.t;
    if(v.shot==Shot::madder) {
        if(t<9.5) {
            v.take=0; double u=(t-7)/2.5, rise=step(.14,.77,u);
            double narrow=step(.67,1.09,u),gait=tau*(.082-stallion.travel(t)/160.79);
            look(v,stallion,mix(68,117.3,rise)+4.73*(1-narrow)*rise+1.96*sin(2*gait+.81)*rise,
                 mix(34,178.14,rise)+6.97*narrow-2.03*cos(2*gait-.31)*rise,
                 mix(156,139,rise)-51*narrow,mix(.315,.211,rise),8800.);
        } else if(t<12.5) {
            v.take=1; double u=step(9.95,12.89,t);
            look(v,bugler, mix(43.,6.,u),mix(154,160,u),mix(168,475,u),.415,9200.);
        } else {
            v.take=2; double u=(t-12.5)/3.5, s=step(-.045,1.22,u);
            look(v,bugler, mix(-334,-902,s),mix(202,496,s),mix(820,3380,s),mix(.255,.426,s));
        }
    }
    if(v.shot==Shot::indigo) {
        if(t<18.75) {
            v.take=0; double u=step(16.13,19.42,t);
            look(v,nagara,mix(38,2,u),mix(146,114,u),mix(149,522,u),mix(.32,.41,u),9700.);
        } else {
            v.take=1; double s=step(18.48,25.8,t);
            v.lens(mix(P{4930,-427},P{6260,-1880},s),mix(3490,11700,s),mix(.414,.59,s),mix(12300,16400,s));
        }
    }
    if(v.shot==Shot::trumpet) {
        if(t<173.375) {
            v.take=0; double u=step(171.2,172.87,t);
            look(v,bugler,mix(40,44,u),mix(153,156,u),mix(159,147,u),.394,11200.);
        } else if(t<176.625) {
            v.take=1; double u=step(173.28,174.84,t);
            look(v,bugler,mix(47,54,u),mix(135,122,u),mix(209,226,u),.407,11200.);
        } else {
            v.take=2; double s=step(176.38,180.44,t);
            look(v,bugler,mix(-13,-701,s),mix(122,329,s),mix(416,2416,s),mix(.407,.463,s),11200.);
        }
    }
}
} // namespace muster
