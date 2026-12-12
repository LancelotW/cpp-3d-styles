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
using std::min; using std::max; using std::vector;
constexpr int SR=48000;
constexpr double pi=3.14159265358979323846,tau=2*pi,dt=1./SR;
inline int samples(double t){return int(std::llround(t*SR));}
inline double sq(double a){return a*a;}
inline double clamp(double x,double a=0.,double b=1.){return std::clamp(x,a,b);}
inline double smooth(double a){a=clamp(a);return a*a*(3-2*a);}
inline double rise(double a,double b,double t){return smooth((t-a)/(b-a));}
inline double window(double t,double len,double in,double out){return smooth(t/in)*smooth((len-t)/out);}
inline double hz(double note){return 440.*std::exp2((note-69.)/12.);}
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
    Band(double f,double q){set(f,q);}
    void set(double f,double q){double w=tau*f*dt,k=sin(w)/(2*q);a=k/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);}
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
struct Stereo{float l=0,r=0;void add(double a,double b){l+=float(a);r+=float(b);}};
using Track=vector<Stereo>;
enum class Bus{Music,Studio,World};
struct Mix {
    Picture picture;int n;Track music,studio,world,musicSend,worldSend,foleySend;std::string stem;
    explicit Mix(double duration):picture{duration},n(samples(duration)),music(n),studio(n),world(n),musicSend(n),worldSend(n),foleySend(n){if(const char*v=getenv("SCORE_STEM"))stem=v;}
    bool use(const char* name)const{
        std::string s(name);bool music=s=="music",world=s=="sea"||s=="wind";
        return stem.empty()||stem==s||(stem=="effects"&&!music)||(stem=="foley"&&!music&&!world)||(stem=="world"&&world);
    }
    template<class F> void source(double at,double len,double pan,double level,Bus bus,double send,F f){
        const int start=samples(at),count=samples(len);pan=clamp((bus==Bus::Music?1.31:1.)*pan,-1.,1.);
        const double L=sqrt(1.-.78*pan),R=sqrt(1.+.78*pan);
        Low far(11000.-5000.*std::abs(pan));
        Track &target=bus==Bus::Music?music:bus==Bus::Studio?studio:world;
        for(int j=0;j<count&&start+j<n;j++){
            double y=f(j*dt)*level,shade=far(y);int i=start+j;if(i<0)continue;
            double a=L*(pan>0?shade:y),b=R*(pan<0?shade:y);target[i].add(a,b);
            if(bus==Bus::Music)musicSend[i].add(a*send,b*send);
            else if(bus==Bus::World)worldSend[i].add(a*send,b*send);
            else if(send>0)foleySend[i].add(a*send,b*send);
        }
    }
};
struct Path {
    vector<float> data;int at=0;double feedback;Low shade;
    Path(int size,double t60,double cutoff):data(size),feedback(std::exp(-6.907755*size*dt/t60)),shade(cutoff){}
    double read(){return shade(data[at]);}
    void write(double y){data[at]=float(y);if(++at==int(data.size()))at=0;}
};
inline void room(Track &out,const Track &send,double t60,double level,bool landscape=false,double from=0,double until=-1){
    const int delay[]={1117,1453,1973,2377,2731,3259,3671,4211};vector<Path> line;
    for(int j=0;j<8;j++)line.emplace_back(delay[j],max(.055,t60-.037*j),4400.-180*j);
    const double k=1./sqrt(8.);Low outL(5500.),outR(5200.),bassL(190.),bassR(190.);
    // The source leaves this room at the cut. Its existing reflections
    // die away through the next shot instead of being cut mid-sample.
    int begin=max(0,samples(from)),cut=until<0?int(out.size()):min(int(out.size()),samples(until));
    int end=min(int(out.size()),cut+samples(t60+.17));
    Low nearL(4400.),nearR(4160.),footL(161.),footR(161.);
    int d0=samples(.0068+.0061*t60),d1=samples(.0132+.0056*t60);
    int d2=samples(.0227+.0073*t60),d3=samples(.0283+.0071*t60);
    auto delayed=[&](int i){return i>=begin&&i<cut?send[i]:Stereo{};};
    for(int i=begin;i<end;i++){
        if(!landscape){
            // Two wall returns. Cross the far wall and roll off its bass
            // so the centre stays clear on a small mono speaker.
            auto a=delayed(i-d0),b=delayed(i-d1),c=delayed(i-d2),d=delayed(i-d3);
            double x=nearL(1.84*a.r+1.15*c.l),y=nearR(1.84*b.l+1.15*d.r);
            out[i].add(level*(x-.84*footL(x)),level*(y-.84*footR(y)));
        }
        double v[8];for(int j=0;j<8;j++)v[j]=line[j].read();
        double l=k*(v[0]+v[1]-v[2]+v[3]-v[4]-v[5]+v[6]-v[7]);
        double r=k*(v[0]-v[1]+v[2]+v[3]+v[4]-v[5]-v[6]-v[7]);
        l=outL(l);r=outR(r);l-=.65*bassL(l);r-=.65*bassR(r);
        out[i].add(l*level,r*level);
        for(int h=1;h<8;h*=2)for(int j=0;j<8;j+=h*2)for(int z=0;z<h;z++){double a=v[j+z],b=v[j+z+h];v[j+z]=a+b;v[j+z+h]=a-b;}
        const int pre=landscape?2071:857;Stereo s=delayed(i-pre);
        double inject[]={s.l,-s.r,s.l,-s.l,s.r,s.r,-s.l,-s.r};
        for(int j=0;j<8;j++)line[j].write(.35*inject[j]+k*v[j]*line[j].feedback);
    }
}
