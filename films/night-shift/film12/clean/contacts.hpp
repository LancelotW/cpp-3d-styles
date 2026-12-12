#pragma once
#include "objects.hpp"
#include "garden_contacts.hpp"
#include "../sea/footfalls.hpp"

namespace contact {
inline Surface returningSurface(const tide::Step& step){
    double x=tide::portraitX(step.x);
    return x>=tide::sandEdge?Sand:x<=tide::rugEdge?Rug:Parquet;
}
inline double advance(double t,double a,double b){
    if(t<a)return 0;if(t>=b)return t-.5*(a+b);
    double u=(t-a)/(b-a);return (b-a)*u*u*u*(1-.5*u);
}
// Local snapshots of the actors' actual stride clocks, with no external
// geometry or framework dependency. Phase zero is extended suspension.
inline double wovenPhase(double local){
    struct Tempo{double a,b,rate;};
    const Tempo times[]={{.28,1.4,1.42},{2.4,3.12,1.7},{3.97,4.75,1.31},{4.85,5.83,.73},
        {6.53,7.1,.66},{7.04,8.25,1.68},{8.66,9.83,2.08},{10.32,11.26,1.48},
        {11.64,12.28,1.76},{12.36,13.42,2.02},{13.8,14.79,2.36},{15.1,15.63,2.25}};
    if(local<.3||local>15.625)return local*2.25;
    double prior=2.25,q=local*prior;
    for(auto x:times){q+=(x.rate-prior)*advance(local,x.a,x.b);prior=x.rate;}
    return q-.3068*rise(7.47,15.35,local);
}
inline double brake(double a,double b,double t){double u=clamp((t-a)/(b-a));return min(t,a)+(b-a)*u*(1-u*u*(1-.5*u));}
inline double scroll(double t){return 2754.*(brake(2.42,3.23,t)+t-brake(6.52,7.28,t));}
inline double graphicPhase(double t){
    double q=t-50;
    if(q<2.62)return scroll(q)/(4.25*288)+72.;
    return (q-16)*2.25+108.-(q<7.28?(q-6.9-(scroll(q)-scroll(4.))/2754.)*2.25:0.);
}
template<class F>inline void stride(Objects&o,double from,double until,Surface surface,double v,F phase){
    constexpr double f[]={.205,.085,.644,.525};
    for(int foot=0;foot<4;foot++){
        double old=phase(from)-f[foot];
        for(double t=from+1./2400;t<until;t+=1./2400){
            double next=phase(t)-f[foot];
            if(floor(next)>floor(old)&&next-old<.03){
                double at=t-(next-floor(next))/(next-old)/2400.;
                o.paw(at,foot,surface,v,foot%2?.045:-.045);
            }
            old=next;
        }
    }
}
inline void all(Objects&o){
    // The gather, pivot and bow have separate foot windows in the
    // revision rig. The two fronts are briefly down together at the turn.
    constexpr double stand[]={.971,.699,.418,.752};
    constexpr double pivot[]={.458,.458,.534,.338},finish[]={.656,.656,.976,.934};
    for(int i=0;i<4;i++){
        double side=i%2?.046:-.046;
        o.paw(12.374+.356*stand[i],i,Rug,i==0?.48:.33,-.14+side);
        if(i!=1)o.paw(12.73+.53*pivot[i],pivot[i]<.5?i:i^1,Rug,.34,-.10+side);
        if(i!=0)o.paw(12.73+.53*finish[i],i^1,Rug,.32,-.07+side);
    }
    o.paw(13.589,1,Rug,.47,-.04);o.paw(13.645,0,Rug,.41,.02);
    o.paw(14.657,2,Rug,.68,-.04);
    const double first[][7]={{14.980,15.424,15.869,16.313,16.758,17.202,17.647},
        {14.926,15.371,15.816,16.260,16.704,17.149,17.593},
        {15.175,15.620,16.064,16.508,16.953,17.397,17.842},
        {15.122,15.567,16.011,16.456,16.900,17.344,17.789}};
    for(int i=0;i<4;i++)for(double t:first[i])o.paw(t,i,Rug,.73,i%2?.045:-.045);
    stride(o,18,34,Wool,.72,[](double t){return wovenPhase(t-18);});
    for(auto c:gardenPaws)o.paw(c.time,c.paw,c.surface==2?Cloud:Tile,c.surface==2?.57:.60,c.paw%2?.045:-.045);
    o.paw(56.629,3,Print,.62,-.14);o.paw(56.857,2,Print,.68,-.09);
    for(auto q:{std::array<double,2>{50,52.62},{56.95,58.03},{59.23,66}})stride(o,q[0],q[1],Print,.68,graphicPhase);
    o.paw(58.16,2,Print,.78);o.paw(58.18,3,Print,.67);o.paw(59.10,1,Print,.82);o.paw(59.147,0,Print,.72);
    stride(o,66,67.25,Rock,.64,[](double t){return (t-18)*2.25;});
    stride(o,68.704444,71.253333,Water,.64,[](double t){return (t-18)*2.25;});
    stride(o,72.26,73.475556,Water,.67,[](double t){return (t-18)*2.25;});
    o.paw(67.25,2,Rock,.92);o.paw(67.274,3,Rock,.74);
    o.paw(68.704444,1,Water,1.);o.paw(68.751,0,Water,.87);
    o.paw(71.253333,2,Water,.81);o.paw(71.276,3,Water,.65);
    o.paw(72.26,1,Water,.91);o.paw(72.306,0,Water,.81);
    o.paw(73.475556,2,Water,.78);o.paw(73.493,3,Water,.68);
    // Cast the *same planted ground mark* used by the crossing, rather
    // than testing the dog's centre against the border. A wet rear pad
    // can still be in its reflection while a forepad touches the carpet.
    for(int foot=0;foot<4;foot++)for(const tide::Step& step:tide::prints().path[foot]){
        double t=step.a;
        if(t<tide::home||t>=20.)continue;
        Surface floor=returningSurface(step);
        double level=.20+.61*rise(15.57,18.13,t);
        double pan=.74-.93*rise(15.57,17.62,t)+.22*rise(17.66,19.62,t)+(foot>=2?.13:-.08);
        o.paw(66.+t,foot,floor,level,pan,1.-.78*rise(17.93,19.82,t));
    }
    constexpr double home[]={92.36,92.77,93.04,93.27};
    constexpr int leg[]={3,0,2,1};
    for(int i=0;i<4;i++)o.paw(home[i],leg[i],Rug,.64,-.07+i*.035,.29-.05*i);
}
} // namespace contact
