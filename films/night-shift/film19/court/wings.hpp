#pragma once
#include "actors.hpp"
namespace lapwing {
using namespace court;
// There are always a few flies along the line of a tusk. One dashes out
// ahead. Then the rest rise into the light and leave the crescent bare.
struct Rest {
    P p;
    double start,angle,scale;
};
constexpr std::array<Rest,19> shade{{
 {{140.12,61.74},78.561,-.64,.92},{{149.33,51.17},78.195, .11, .91},
 {{153.51,61.17},78.656,-1.83,.68},{{140.97,73.24},78.791, .71, .94},
 {{135.18,52.73},79.215, 1.21,.98},{{128.36,63.72},79.042,-.42,1.17},
 {{143.82,77.32},78.679, 2.21,.86},{{134.16,72.13},78.918,-.87,.86},
 {{146.67,56.37},78.604, .991,.77},{{137.45,64.12},79.363, .062, .71},
 {{128.25,72.36},79.566,-2.1, .94},{{141.81,51.32},78.877, .721,.83},
 {{151.27,66.16},78.749,-.31, .82},{{136.17,38.11},78.654, .84, .91},
 {{121.12,58.11},79.188, 1.21,.69},{{132.18,77.33},79.246,1.47, .83},
 {{122.87,74.18},79.842, .164,.95},{{147.08,68.56},78.716,-1.29,.72},
 {{150.42,59.21},78.891,-.56, .88}
}};
inline void midge(P p,double size,double angle,double now,double phase,double inAir){
    if(!visible(p,size*2.))return;
    const double oscillation=sin(77.39*now+phase*3.07);
    Place lit(p,size,angle);
    double wave=.062+.22*inAir;
    auto leg=[&](P a,P b,P c){
        Stroke h(a);h.L(b).L(c);pen(h,0x2a1c1b,.039);
    };
    {Opacity o(.361*step(.73,.04,inAir));
        P sh=spin({.121,.211+.27*inAir},-angle);
        ellipse(sh,.441,.235,0x28191a);
    }
    for(int j:{1,-1}){
        double k=j;
        leg({.11,.06*k},{.28,(.18+wave*.07)*k},{.403,(.334+wave*oscillation)*k});
        leg({-.021,.09*k},{-.12,.249*k},{-.06,.344*k});
        leg({-.127,.038*k},{-.34,.243*k},{-.437,(.331-wave*.37)*k});
    }
    ellipse({-.172,0},.27,.132,0x202828,0x261719,.043,.13);
    ellipse({-.023,-.01},.206,.163,0x16464b,0x201815,.065);
    blade({-.183,-.089},{-.03,-.184},{.067,-.081},.047,0xadc99b);
    disk({.148,.007},.129,0x201917);
    ellipse({.202,-.04},.058,.085,0x972e21);
    for(int j:{1,-1}){
        double sign=j;
        double spread=.153+.819*inAir+.024*oscillation;
        auto wing=[&](double turn,double alpha){
            Place fold({-.029,.073*sign},1.,-turn*sign);
            Stroke vein({0,0});vein.B({-.164,.113*sign},{-.614,.128*sign},{-.662,-.003},5)
             .Q({-.623,-.183*sign},{-.191,-.096*sign},5).Q({-.106,-.066*sign},{0,0},3);
            Opacity transparent(alpha);
            paint(vein,0xb9d1b2,0x2e2726,.037);
            blade({-.617,.01},{-.33,.112*sign},{-.153,.023*sign},.043,0xfff2cb);
        };
        if(inAir>.11)wing(spread+.145+.31*oscillation,.22*inAir);
        wing(spread+.17*oscillation*inAir,.776-.134*inAir);
    }
}
inline void rise(const View&v,const Pair& pair){
    if(v.shot!=Shot::distance||v.take!=1)return;
    int i=-1;
    for(auto rest:shade){
        ++i;
        Dice g(17u+37109u*i);double t=v.t;
        double phase=g.f(.0,tau),rate=g.f(.78,1.223),heading=g.f(-1.31,.158);
        double life=t-rest.start;
        double a=max(.0,life);
        double wing=step(-.053,.079,life);
        double walk=.462*(sin(4.376*t+phase)-sin(4.376*rest.start+phase))+.013*sin(47.61*t+phase);
        P on=rest.p+vec(rest.angle)*walk;
        auto p=pair.blue.world(pair.blue.face(on));
        // The fly leaves the skin at the place where the foot last rested.
        // Tipping the snout a fraction must not carry it along afterwards.
        if(life>0){
            auto release=giants::pose(rest.start,BLUE);
            p=release.world(release.face(rest.p));
        }
        P jump=vec(heading)*g.f(6.91,16.91);
        double u=a*rate;
        double scatter=g.f(.7,1.41);
        double flick=g.f(-17.,11.);
        auto flight=[&](double u){
            P spry=jump*(1.-exp(-13.41*max(.0,u)));
            P lift={u*(14.7+21.61*scatter)+33.7*sq(u),(-19.*u-14.8*sq(u))*scatter+flick*u};
            double jitter=step(.0,.17,u);
            P wander={3.731*sin(11.13*u+phase)+1.24*sin(29.67*u+31.03*phase),
                      5.211*cos(7.121*u+2.*phase)+.91*sin(17.81*u+.476*phase)};
            return p+P{-1.,0}*(spry.x+lift.x+wander.x*jitter)+P{0,spry.y+lift.y+wander.y*jitter};
        };
        P center=flight(u);
        P dir=flight(u+.013)-flight(u-.013);
        double angle=rest.angle+pi;
        if(wing>0.){
            double goal=atan2(dir.y,dir.x);
            angle+=atan2(sin(goal-angle),cos(goal-angle))*wing;
        }
        double s=1.267*rest.scale*(1.+g.f(-.213,.361)*step(.0,.873,u));
        if(!visible(center,1.74*s))continue;
        if(wing>.22){
            Opacity transparent(.192*wing);
            midge(flight(u-.005),s,angle,t-.005,phase,wing);
        }
        midge(center,s,angle,t,phase,wing);
    }
}
}
