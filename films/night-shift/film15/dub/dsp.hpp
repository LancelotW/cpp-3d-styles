#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <string>
#include <vector>

constexpr int SR=48000;
constexpr double PI=3.14159265358979323846, TAU=2*PI, DT=1./SR, FILM=186.;
inline int frames(double t){return int(std::llround(t*SR));}
inline double clamp(double x,double lo=0.,double hi=1.){return std::clamp(x,lo,hi);}
inline double sq(double x){return x*x;}
inline double smooth(double x){x=clamp(x);return x*x*(3-2*x);}
inline double rise(double a,double b,double t){return smooth((t-a)/(b-a));}
inline double window(double t,double n,double attack,double release){return smooth(t/attack)*smooth((n-t)/release);}
inline double gain(double db){return std::pow(10.,db/20.);}
inline double decibels(double x){return 20*std::log10(std::max(1e-15,x));}
inline double pitch(double midi){return 440*std::exp2((midi-69)/12.);}
inline double interval(double t,double from,double to,double edge=.035){return rise(from-edge,from+edge,t)*(1-rise(to-edge,to+edge,t));}
struct Random{
 uint64_t state;
 explicit Random(uint64_t seed):state(seed+0x9e3779b97f4a7c15ULL){}
 uint32_t bits(){state^=state>>12;state^=state<<25;state^=state>>27;return uint32_t((state*2685821657736338717ULL)>>32);}
 double unit(){return (bits()+.5)*0x1p-32;}
 double noise(){return int32_t(bits())*0x1p-31;}
 double between(double a,double b){return a+(b-a)*unit();}
};
struct Low{
 double a,y=0;
 explicit Low(double f){set(f);}
 void set(double f){a=-std::expm1(-TAU*std::min(f,22000.)*DT);}
 double operator()(double x){return y+=a*(x-y);}
};
struct Band{
 double a,b,c,z1=0,z2=0;
 Band(double f,double q){double w=TAU*f*DT,k=sin(w)/(2*q);a=k/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);}
 double operator()(double x){double y=a*x+z1;z1=z2+b*y;z2=-a*x-c*y;return y;}
};
struct Mode{
 double a,b,x,y;
 Mode(double f,double decay,double amount,double phase=0){double r=std::exp(-DT/decay);a=r*cos(TAU*f*DT);b=r*sin(TAU*f*DT);x=amount*cos(phase);y=amount*sin(phase);}
 double operator()(){if(std::abs(x)+std::abs(y)<1e-28){x=y=0;return 0;}double old=x;x=a*x-b*y;y=b*old+a*y;return y;}
};
constexpr int SIN_SIZE=65536;
inline std::array<float,SIN_SIZE+1>sine;
inline void initialise(){for(int i=0;i<=SIN_SIZE;i++)sine[i]=float(sin(TAU*i/SIN_SIZE));}
inline double wave(double phase){double f=(phase-floor(phase))*SIN_SIZE;int i=int(f);return sine[i]+(sine[i+1]-sine[i])*(f-i);}

struct Stereo{float l=0,r=0;void add(double a,double b){l+=float(a);r+=float(b);}};
static_assert(sizeof(Stereo)==8&&sizeof(float)==4&&std::numeric_limits<float>::is_iec559,"float32 stereo contract");
using Track=std::vector<Stereo>;
enum class Bus{Bow,Flute,Wood,Water,Weight,Life};
struct Mix{
 double duration;
 int count;
 Track bow,flute,wood,water,weight,life,bowSend,fluteSend,woodSend;
 std::string stem;
 explicit Mix(double d):duration(d),count(frames(d)),bow(count),flute(count),wood(count),water(count),weight(count),life(count),bowSend(count),fluteSend(count),woodSend(count){if(const char*s=getenv("SCORE_STEM"))stem=s;}
 double at(double t)const{return t*duration/FILM;}
 double nominal(double t)const{return t*FILM/duration;}
 Track& track(Bus b){switch(b){case Bus::Bow:return bow;case Bus::Flute:return flute;case Bus::Wood:return wood;case Bus::Water:return water;case Bus::Weight:return weight;case Bus::Life:return life;}return life;}
 bool use(const char*name)const{return stem.empty()||stem==name||(stem=="music"&&(std::string(name)=="bow"||std::string(name)=="flute"||std::string(name)=="wood"))||(stem=="effects"&&std::string(name)!="bow"&&std::string(name)!="flute"&&std::string(name)!="wood");}
 template<class F>void source(double at,double len,double pan,double level,Bus bus,double send,F voice){
  int first=frames(at),n=frames(len);pan=clamp(pan,-1.,1.);double L=sqrt(1.-.82*pan),R=sqrt(1.+.82*pan);Low shadow(13500.-4500*std::abs(pan));Track&out=track(bus);
  for(int j=0;j<n&&first+j<count;j++){
   double x=voice(j*DT)*level,shaded=shadow(x);int i=first+j;if(i<0)continue;
   double l=L*(pan>0?shaded:x),r=R*(pan<0?shaded:x);out[i].add(l,r);
   if(bus==Bus::Bow)bowSend[i].add(l*send,r*send);
   if(bus==Bus::Flute)fluteSend[i].add(l*send,r*send);
   if(bus==Bus::Wood)woodSend[i].add(l*send,r*send);
  }
 }
};

struct Delay{
 std::vector<float>buffer;
 int index=0;
 double feedback;
 Low shade;
 Delay(int n,double t60,double cutoff):buffer(n),feedback(exp(-6.907755*n*DT/t60)),shade(cutoff){}
 double read(){return shade(buffer[index]);}
 void write(double x){buffer[index]=float(x);if(++index==int(buffer.size()))index=0;}
};
inline void room(Track&out,const Track&send,double t60,double level,bool coach=false){
 constexpr int chamber[]={1427,1973,2539,3067,3701,4337,4931,5701};
 constexpr int compartment[]={307,487,719,977,1223,1499,1787,2137};
 std::vector<Delay>lines;for(int j=0;j<8;j++)lines.emplace_back(coach?compartment[j]:chamber[j],t60-.011*j,(coach?2850.:6700.)-220*j);
 constexpr double k=1./2.8284271247461903;
 Low trebleL(coach?3400.:7300.),trebleR(coach?3250.:7000.),bassL(135.),bassR(135.);
 int earlyDelay=coach?367:827;
 for(int i=0;i<int(out.size());i++){
  double v[8];for(int j=0;j<8;j++)v[j]=lines[j].read();
  double l=trebleL(k*(v[0]+v[1]-v[2]+v[3]-v[4]-v[5]+v[6]-v[7]));
  double r=trebleR(k*(v[0]-v[1]+v[2]+v[3]+v[4]-v[5]-v[6]-v[7]));
  l-=.52*bassL(l);r-=.52*bassR(r);out[i].add(l*level,r*level);
  for(int h=1;h<8;h*=2)for(int j=0;j<8;j+=2*h)for(int z=0;z<h;z++){double a=v[j+z],b=v[j+z+h];v[j+z]=a+b;v[j+z+h]=a-b;}
  Stereo input=i>=earlyDelay?send[i-earlyDelay]:Stereo{};
  double injection[]={input.l,-input.r,input.l,-input.l,input.r,input.r,-input.l,-input.r};
  for(int j=0;j<8;j++)lines[j].write(.34*injection[j]+k*v[j]*lines[j].feedback);
  if(i>=earlyDelay)out[i].add(.13*level*input.r,.12*level*input.l);
  if(i>=earlyDelay*2+137){Stereo q=send[i-earlyDelay*2-137];out[i].add(.08*level*q.l,.07*level*q.r);}
 }
}
