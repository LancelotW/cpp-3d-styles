#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include "timeline.hpp"
using std::min;
using std::max;
using std::vector;
constexpr int SR=48000;
constexpr double pi=3.14159265358979323846,tau=2*pi,dt=1./SR;
inline int samples(double t){return int(std::llround(t*SR));}
inline double sq(double a){return a*a;}
inline double clamp(double x,double a=0.,double b=1.){return std::clamp(x,a,b);}
inline double smooth(double a){a=clamp(a);return a*a*(3-2*a);}
inline double rise(double a,double b,double t){return smooth((t-a)/(b-a));}
inline double window(double t,double len,double in,double out){return smooth(t/in)*smooth((len-t)/out);}
inline double hz(int note){return 440.*std::exp2((note-69.)/12.);}
inline double gain(double db){return std::pow(10.,db/20.);}
inline double decibel(double a){return 20.*std::log10(max(1e-12,a));}
struct Random {
    uint64_t state;
    Random(uint64_t seed):state(seed+0x9e3779b97f4a7c15ULL){}
    uint32_t bits(){state^=state>>12;state^=state<<25;state^=state>>27;return uint32_t((state*2685821657736338717ULL)>>32);}
    double unit(){return (bits()+.5)*0x1p-32;}
    double noise(){return int32_t(bits())*0x1p-31;}
    double between(double a,double b){return a+(b-a)*unit();}
};
struct Low {
    double a,y=0;
    explicit Low(double f){set(f);}
    void set(double f){a=-std::expm1(-tau*min(21000.,f)*dt);}
    double operator()(double x){return y+=a*(x-y);}
};
struct Band {
    double a,b,c,z1=0,z2=0;
    Band(double f,double q){double w=tau*f*dt,k=sin(w)/(2*q);a=k/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);}
    double operator()(double x){double y=a*x+z1;z1=z2+b*y;z2=-a*x-c*y;return y;}
};
struct Mode {
    double a,b,x,y;
    Mode(double f,double decay,double level,double phase=0){double r=std::exp(-dt/decay);a=r*cos(tau*f*dt);b=r*sin(tau*f*dt);x=level*cos(phase);y=level*sin(phase);}
    double operator()(){double old=x;x=a*x-b*y;y=b*old+a*y;return y;}
};
constexpr int LUT=65536;
inline std::array<float,LUT+1> sine;
inline void setup(){for(int i=0;i<=LUT;i++)sine[i]=float(sin(tau*i/LUT));}
inline double wave(double phase){double p=(phase-floor(phase))*LUT;int n=int(p);return sine[n]+(sine[n+1]-sine[n])*(p-n);}
struct Stereo {float l=0,r=0;void add(double a,double b){l+=float(a);r+=float(b);}};
using Track=vector<Stereo>;

struct Mix {
    Picture picture;
    int n;
    Track music,room,effects;
    std::string stem;
    explicit Mix(double duration):picture{duration},n(samples(duration)),music(n),room(n),effects(n){if(const char *v=getenv("SCORE_STEM"))stem=v;}
    bool use(const char* name)const{return stem.empty() || stem==name || (stem=="effects" && std::string(name)!="music");}
    template<class F> void source(double at,double length,double pan,double level,bool score,double send,F f){
        int start=samples(at),count=samples(length);
        double L=sqrt(1.-.83*clamp(pan,-1.,1.)),R=sqrt(1.+.83*clamp(pan,-1.,1.));
        Low far(13000.-6000.*std::abs(pan));
        for(int j=0;j<count && start+j<n;j++){
            double y=f(j*dt)*level,shade=far(y);int i=start+j;if(i<0)continue;
            double a=L*(pan>0?shade:y),b=R*(pan<0?shade:y);
            if(score){music[i].add(a,b);room[i].add(a*send,b*send);}else {
                effects[i].add(a,b);
                // Small, clear terrazzo/glass returns. No accumulating FX bed.
                if(send>0){
                    if(i+631<n)effects[i+631].add(b*send*.23,a*send*.19);
                    if(i+1481<n)effects[i+1481].add(-a*send*.13,-b*send*.16);
                    if(i+2939<n)effects[i+2939].add(b*send*.071,a*send*.069);
                }
            }
        }
    }
};

struct Path {
    vector<float> data;int at=0;double feedback;Low shade;
    Path(int size,double t60,double cutoff):data(size),feedback(std::exp(-6.907755*size*dt/t60)),shade(cutoff){}
    double read(){return shade(data[at]);}
    void write(double y){data[at]=float(y);if(++at==int(data.size()))at=0;}
};
inline void acousticRoom(Mix &m){
    // The little band sits in a bright, short lobby room. The comedy
    // needs its rests, so the room has no lingering ambient wash.
    const int delay[]={937,1223,1451,1873,2179,2531,2963,3469};
    vector<Path> line;
    for(int j=0;j<8;j++)line.emplace_back(delay[j],1.13-.027*j,6100.-210*j);
    const double k=1./sqrt(8.);
    Low outL(7800.),outR(7500.);
    for(int i=0;i<m.n;i++){
        double v[8];for(int j=0;j<8;j++)v[j]=line[j].read();
        double l=k*(v[0]+v[1]-v[2]+v[3]-v[4]-v[5]+v[6]-v[7]);
        double r=k*(v[0]-v[1]+v[2]+v[3]+v[4]-v[5]-v[6]-v[7]);
        m.music[i].add(outL(l),outR(r));
        for(int h=1;h<8;h*=2)for(int j=0;j<8;j+=h*2)for(int z=0;z<h;z++){double a=v[j+z],b=v[j+z+h];v[j+z]=a+b;v[j+z+h]=a-b;}
        Stereo s=i>=601?m.room[i-601]:Stereo{};
        double inject[]={s.l,-s.r,s.l,-s.l,s.r,s.r,-s.l,-s.r};
        for(int j=0;j<8;j++)line[j].write(.39*inject[j]+k*v[j]*line[j].feedback);
    }
}
