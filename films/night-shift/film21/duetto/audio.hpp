#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
using std::min; using std::max; using std::vector;
constexpr int SR=48000;
constexpr double pi=3.14159265358979323846,tau=2*pi,dt=1./SR;
inline int samples(double t){return int(std::llround(t*SR));}
inline double sq(double x){return x*x;}
inline double clamp(double x,double a=0.,double b=1.){return std::clamp(x,a,b);}
inline double smooth(double x){x=clamp(x);return x*x*(3.-2.*x);}
inline double rise(double a,double b,double t){return smooth((t-a)/(b-a));}
inline double window(double t,double len,double a,double b){return smooth(t/a)*smooth((len-t)/b);}
inline double hz(double n){return 440.*std::exp2((n-69.)/12.);}
inline double cents(double n){return std::exp2(n/1200.);}
inline double gain(double n){return std::pow(10.,n/20.);}
inline double db(double x){return 20.*std::log10(max(1e-14,x));}
struct Random {
    uint64_t state;
    explicit Random(uint64_t seed):state(seed+0x9e3779b97f4a7c15ULL){}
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
inline double norm(Band& b,double x){return b(x)*sqrt(3./b.a);}
struct Mode {
    double a,b,x,y;
    Mode(double f,double decay,double amp,double phase=0){double r=exp(-dt/decay);a=r*cos(tau*f*dt);b=r*sin(tau*f*dt);x=amp*cos(phase);y=amp*sin(phase);}
    double operator()(){double old=x;x=a*x-b*y;y=b*old+a*y;return y;}
};
constexpr int LUT=65536;
inline std::array<float,LUT+1> sine;
inline void setup(){for(int i=0;i<=LUT;i++)sine[i]=float(sin(tau*i/LUT));}
inline double wave(double phase){double p=(phase-floor(phase))*LUT;int n=int(p);return sine[n]+(sine[n+1]-sine[n])*(p-n);}
struct Stereo{float l=0,r=0;void add(double a,double b){l+=float(a);r+=float(b);}};
static_assert(sizeof(float)==4&&sizeof(Stereo)==8,"The PCM stream requires adjacent 32-bit floats.");
using Track=vector<Stereo>;
enum class Bus{Music,Foley,World};
// The camera races along the tiles. On the bandstand straight it passes
// the stationary players one by one, with the clarinet on the outer end.
inline double acrossBandstand(double pan,double t){
    double camera=rise(68.16,68.32,t)*(1.-rise(71.25,71.46,t));
    double offset=-.91+.49*(t-68.25);
    return clamp(pan+camera*(offset+.28*pan),-.91,.91);
}
struct Mix {
    int n;Track music,foley,world,musicSend,foleySend,worldSend;std::string stem;
    explicit Mix(double len):n(samples(len)),music(n),foley(n),world(n),musicSend(n),foleySend(n),worldSend(n){if(const char* v=getenv("SCORE_STEM"))stem=v;}
    template<class F> void source(double at,double len,double pan,double level,Bus bus,double send,F f){
        int first=samples(at),count=samples(len);pan=clamp(pan,-1.,1.);
        double left=sqrt(1.-.76*pan),right=sqrt(1.+.76*pan);Low far(10500.-3200.*abs(pan));
        bool moving=bus==Bus::Music&&at+len>68.16&&at<71.46;
        Track& target=bus==Bus::Music?music:bus==Bus::Foley?foley:world;
        Track& reflection=bus==Bus::Music?musicSend:bus==Bus::Foley?foleySend:worldSend;
        for(int j=0;j<count&&first+j<n;j++){
            double y=f(j*dt)*level,z=far(y);int i=first+j;if(i<0)continue;
            double seat=moving?acrossBandstand(pan,i*dt):pan;
            if(moving){left=sqrt(1.-.76*seat);right=sqrt(1.+.76*seat);}
            double a=left*(seat>0?z:y),b=right*(seat<0?z:y);
            target[i].add(a,b);reflection[i].add(a*send,b*send);
        }
    }
};
struct Delay {
    vector<float> data;int at=0;double feedback;Low shade;
    Delay(int n,double decay,double top):data(n),feedback(exp(-6.907755*n*dt/decay)),shade(top){}
    double read(){return shade(data[at]);}
    void write(double y){data[at]=float(y);if(++at==int(data.size()))at=0;}
};
// Small tiled colonnade: the band lives outdoors; no synthetic concert-hall wash.
inline void colonnade(Track& output,const Track& send,double decay,double level){
    const int lengths[]={1471,1901,2389,2767};vector<Delay> d;
    for(int i=0;i<4;i++)d.emplace_back(lengths[i],decay-.018*i,4500.-340*i);
    Low l(5600.),r(5300.),bl(220.),br(220.),tilesL(5600.),tilesR(5100.);
    for(size_t i=0;i<output.size();i++){
        double a=d[0].read(),b=d[1].read(),c=d[2].read(),e=d[3].read();
        double x=l(.5*(a+b-c-e)),y=r(.5*(a-b+c-e));x-=.75*bl(x);y-=.75*br(y);
        output[i].add(level*x,level*y);
        // The near colonnade and opposite changing cabins answer first.
        // Unequal distances separate the two arrivals from the diffuse tail.
        if(i>=1511){
            double pl=.29*send[i-647].r+.14*send[i-1266].l;
            double pr=.25*send[i-853].l+.17*send[i-1511].r;
            output[i].add(level*tilesL(pl),level*tilesR(pr));
        }
        Stereo s=i>=523?send[i-523]:Stereo{};
        d[0].write(.35*s.l+.5*(a+b+c+e)*d[0].feedback);
        d[1].write(.35*s.r+.5*(a-b+c-e)*d[1].feedback);
        d[2].write(-.35*s.r+.5*(a+b-c-e)*d[2].feedback);
        d[3].write(.35*s.l+.5*(a-b-c+e)*d[3].feedback);
    }
}
