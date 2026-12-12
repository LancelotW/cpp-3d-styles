#pragma once
// FIFTY-SEVENTH. The pace is authored in real film seconds. A contact is
// the first brush of the sole against ground, not the bottom of the pelvis.
// The middle column of the doublets is the quicker, guarded right-to-left
// transfer. One complete step on the left is often very much longer.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
namespace actor {
struct Pt {
    double x=0,y=0;
    Pt operator+(Pt b) const {return {x+b.x,y+b.y};}
    Pt operator-(Pt b) const {return {x-b.x,y-b.y};}
    Pt operator*(double b) const {return {x*b,y*b};}
    Pt operator/(double b) const {return *this*(1./b);}
    double length()const{return std::hypot(x,y);}
    Pt unit()const{return *this/std::max(1.e-8,length());}
    Pt perp()const{return {-y,x};}
};
namespace motion {
constexpr double pi=3.14159265358979323846;
inline double cap(double x,double l=0.,double h=1.){return std::min(h,std::max(l,x));}
inline double mix(double a,double b,double t){return a+(b-a)*t;}
inline Pt mix(Pt a,Pt b,double t){return a+(b-a)*t;}
inline double step(double a,double b,double x){double u=cap((x-a)/(b-a));return u*u*(3-2*u);}
inline double seq(double t,double a,double b,double c,double d){return step(a,b,t)*(1-step(c,d,t));}
inline double bump(double t,double a,double b){double u=cap((t-a)/(b-a));return 4*u*(1.-u);}
inline Pt rot(Pt p,double a){double co=std::cos(a),si=std::sin(a);return {co*p.x-si*p.y,si*p.x+co*p.y};}
inline Pt down(double a,double len){return {std::sin(a)*len,std::cos(a)*len};}
inline double tangent(Pt v){return std::atan2(v.x,v.y);}
inline double sq(double x){return x*x;}
struct Tempo {double t,v;};
struct Contact {double t,off,plant,force;int foot;};
struct Pair {double right,left;};
inline constexpr Tempo effort[]={
    {18.,1.94},{22.,1.89},{23.84,2.12},{26.27,2.25},{28.53,1.84},
    {29.79,2.01},{31.81,1.73},{33.12,2.05},{35.21,1.91},{36.17,1.81},
    {37.72,1.98},{40.21,2.14},{42.95,2.02},{44.67,2.30},{45.89,2.10},
    {47.43,1.89},{48.26,1.67},{48.49,.46},{48.93,.067},{49.53,.34},
    {50.51,1.19},{51.12,1.43},{52.28,1.32},{52.92,.64},{53.16,.19},
    {53.58,.032},{54.13,.15},{54.74,1.15},{56.7,1.58},{58.03,1.68},
    {59.98,1.80},{61.28,1.69},{63.54,1.85},{65.75,1.79},{67.74,1.96},
    {69.78,1.88},{71.36,1.94},{72.48,2.03},{74.71,2.20},{76.13,2.23},
    {77.61,2.29},{79.69,2.33},{81.49,2.23},{82.19,2.21},{82.79,2.03},
    {83.55,1.55},{84.62,1.19},{85.38,1.02},{88.,.74}
};
inline constexpr Tempo surge[]={{-2.,5.24},{.93,5.31},{1.41,5.57},{2.41,4.91},{4.86,3.82},{7.,3.49}};
inline constexpr Pair victorBeats[]={
    {-1.28,-.98},{-.67,-.36},{-.055,.254},{.556,.865},{1.155,1.457},
    {1.754,2.059},{2.383,2.702},{3.039,3.369},{3.714,4.056},{4.408,4.765},{5.14,5.52},{5.89,6.28},{6.69,7.05}
};
inline constexpr Pair beats[]={
    {19.34,19.685},{20.18,20.515},{21.01,21.35},{21.86,22.207},
    {22.709,23.051},{23.504,23.831},{24.297,24.617},{25.078,25.406},
    {25.861,26.179},{26.615,26.94},{27.409,27.76},{28.245,28.603},
    {29.101,29.455},{29.946,30.273},{30.746,31.079},{31.579,31.946},
    {32.466,32.797},{33.258,33.57},{34.013,34.35},{34.805,35.152},
    {35.652,36.009},{36.521,36.857},{37.33,37.662},{38.124,38.46},
    {38.925,39.239},{39.692,40.009},{40.449,40.79},{41.264,41.591},
    {42.067,42.403},{42.869,43.214},{43.665,43.967},{44.404,44.709},
    {45.133,45.462},{45.91,46.236},{46.674,47.006},{47.454,47.819},
    {48.300,48.567},{49.114,49.746},{50.273,50.659},{51.183,51.594},
    {52.073,52.479},{52.965,53.231},{54.263,54.712},{55.242,55.629},
    {56.161,56.549},{57.077,57.443},{57.954,58.312},{58.831,59.201},
    {59.703,60.075},{60.566,60.944},{61.447,61.81},{62.29,62.637},
    {63.123,63.482},{63.951,64.331},{64.808,65.175},{65.668,66.015},
    {66.486,66.84},{67.301,67.659},{68.122,68.46},{68.92,69.279},
    {69.754,70.091},{70.569,70.914},{71.393,71.736},{72.21,72.543},
    {73.005,73.336},{73.787,74.115},{74.552,74.878},{75.315,75.644},
    {76.073,76.404},{76.837,77.157},{77.592,77.917},{78.34,78.657},
    {79.093,79.421},{79.866,80.191},{80.616,80.937},{81.393,81.721},
    {82.16666666666667,82.507},{82.958,83.327},{83.806,84.214},
    {84.751,85.196},{85.794,86.27},{86.915,87.44},{88.046,88.651},{89.28,89.89}
};
inline double clockStart(const std::string& s){
    if(s=="full")return 0;if(s=="road")return 22;if(s=="gauze")return 30;
    if(s=="wall")return 36;if(s=="climb")return 43;if(s=="gate")return 51;
    if(s=="far")return 58;if(s=="lift")return 68;if(s=="finish")return 76;
    return 0.;
}
template<size_t N>inline double integrate(const Tempo(&table)[N],double t,bool velocity=false){
    double d=0;
    if(t<table[0].t)return velocity?table[0].v:table[0].v*(t-table[0].t);
    for(size_t i=1;i<N;++i){
        auto a=table[i-1],b=table[i];double h=b.t-a.t;
        if(t<=b.t){
            double u=cap((t-a.t)/h);
            return velocity?mix(a.v,b.v,u*u*(3-2*u)):d+h*(u*a.v+(b.v-a.v)*u*u*u*(1.-.5*u));
        }
        d+=.5*(a.v+b.v)*h;
    }
    return velocity?table[N-1].v:d+(t-table[N-1].t)*table[N-1].v;
}
inline double pos(double t,bool fast=false){return fast?integrate(surge,t):integrate(effort,t);}
inline double velocity(double t,bool fast=false){return fast?integrate(surge,t,true):integrate(effort,t,true);}
inline double reach(double t,int leg,bool fast){
    double v=velocity(t,fast);
    if(fast)return .325+.013*std::sin(7.71*t);
    double reach=leg?.301:.226;
    reach*=.47+.53*step(.16,1.92,v);
    reach+=.016*std::sin(4.38*t+.7*leg)-.009*std::sin(11.3*t);
    if(std::abs(t-48.30)<.005)reach=.231;
    if(std::abs(t-48.567)<.005)reach=.223;
    if(std::abs(t-49.114)<.005)reach=-.134;
    if(std::abs(t-49.746)<.005)reach=.231;
    if(std::abs(t-53.231)<.005)reach=.095;
    return reach;
}
template<size_t N>inline std::vector<Contact> choreograph(const Pair(&pairs)[N],bool fast){
    std::vector<Contact> v;
    for(size_t i=0;i+1<N;i++){
        for(int j=0;j<2;j++){
            double t=j?pairs[i].left:pairs[i].right;
            double next=j?pairs[i+1].right:pairs[i].left;
            double locomotion=velocity(t,fast);
            double walk=step(1.93,1.1,locomotion);
            double fraction=fast?.588:(j?.881:.827);
            fraction+=fast?.014*std::cos(t*5.):walk*(j?.178:.188)+.018*std::sin(t*2.);
            double duration=fraction*(next-t);
            double force=fast?1.14:(j?.971:.72)+.047*std::sin(9.23*t)+.023*std::sin(2.46*t);
            if(!fast){
                if(t==48.30){duration=.236;force=.906;}
                if(t==48.567){duration=.729;force=1.24;}
                if(t==49.114){duration=.474;force=.48;}
                if(t==52.965){duration=.326;force=.421;}
                if(t==53.231){duration=1.126;force=.79;}
                if(t==54.263){duration=.431;force=.53;}
                force*=.63+.37*step(.13,1.72,locomotion);
            }
            v.push_back({t,t+duration,pos(t,fast)+reach(t,j,fast),force,j});
        }
    }
    return v;
}
inline const std::vector<Contact>& contacts(bool victor=false){
    static const auto walk=choreograph(beats,false),run=choreograph(victorBeats,true);return victor?run:walk;
}
} }
