#pragma once
#include "../api.hpp"

namespace shore {
using namespace ford;
struct Post {
    P foot;                     // anchor in the picture
    double scale, x,z,rise;     // scale for the figure, world x,z and lift above ground
};
namespace track {
struct Knot {P p,d; double s;};
inline const vector<Knot>& route(){
    static const auto arc=[](){
        vector<Knot> r={{{4600,0},{1,0},0.}};
        auto turn=[&](P a,P b,P c){
           P o=r.back().p;
           for(int i=1;i<=160;i++){
              double t=i/160.;
              P p=bez(o,a,b,c,t);
              P d=quad(a-o,b-a,c-b,t).unit();
              r.push_back({p,d,r.back().s+(p-r.back().p).len()});
           }
        };
        // The first gate opens onto the river, the second onto the high road.
        turn({6270,0},{8330,342},{8330,1730});
        turn({8330,2720},{6340,3070},{6340,3910});
        turn({6340,5410},{10980,4260},{10980,6000});
        turn({10980,7320},{8310,6950},{8310,7930});
        turn({8310,8880},{12860,8010},{12860,9690});
        turn({12860,10630},{10370,10870},{10110,11810});
        return r;
    }();
    return arc;
}
inline double reach(int n){return route()[160*n].s;}
inline Knot sample(double d) {
    auto& table=route();
    if(d<=0)return {{4600+d,0},{1,0},d};
    if(d>=table.back().s) {
        Knot k=table.back();k.p+=k.d*(d-k.s);k.s=d;return k;
    }
    auto i=std::lower_bound(table.begin()+1,table.end(),d,[](auto& f,double d){return f.s<d;});
    const Knot &p=*(i-1),&q=*i;
    double u=(d-p.s)/(q.s-p.s);
    return {mix(p.p,q.p,u),mix(p.d,q.d,u).unit(),d};
}
inline double reduce(double d) {return 1.-.51*step(1250.,13000.,d)-.309*step(7500.,22600.,d);}
inline double climb(double d) {return 47.*step(150.,2850.,d)+424.*step(2400.,7750.,d)+363.*step(6400.,11800.,d)+1105.*step(11050.,20500.,d)+610.*step(19600.,25000.,d);}
}
inline double roadLength(){return track::route().back().s;}
inline double gateA(){return track::reach(1);}
inline double gateB(){return track::reach(2);}
inline Post post(const View&v,double distance,double lane=0) {
    auto k=track::sample(distance);
    double size=track::reduce(distance);
    P p=k.p+k.d.perp()*(lane*size);
    double lift=track::climb(distance);
    return {v.project(p.x,bed(p.x,p.y)-lift,p.y),v.scale(p.y)*size,p.x,p.y,lift};
}
}
