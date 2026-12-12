#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
using std::min;using std::max;using std::vector;
constexpr int SR=48000;constexpr double pi=3.14159265358979323846,tau=2*pi,dt=1./SR;
inline int samples(double t){return int(std::llround(t*SR));}
inline double sq(double x){return x*x;}
inline double clamp(double x,double a=0.,double b=1.){return std::clamp(x,a,b);}
inline double smooth(double x){x=clamp(x);return x*x*(3-2*x);}
inline double rise(double a,double b,double t){return smooth((t-a)/(b-a));}
inline double window(double t,double len,double a,double b){return smooth(t/a)*smooth((len-t)/b);}
inline double gain(double d){return std::pow(10.,d/20.);}
inline double db(double x){return 20*std::log10(max(1e-15,x));}
inline double hz(double midi){return 440.*std::exp2((midi-69.)/12.);}
struct Random{
 uint64_t state;explicit Random(uint64_t seed):state(seed+0x9e3779b97f4a7c15ULL){}
 uint32_t bits(){state^=state>>12;state^=state<<25;state^=state>>27;return uint32_t((state*2685821657736338717ULL)>>32);}
 double unit(){return(bits()+.5)*0x1p-32;}double noise(){return int32_t(bits())*0x1p-31;}
 double between(double a,double b){return a+(b-a)*unit();}
};
struct Low{double a,y=0;explicit Low(double f){set(f);}void set(double f){a=-std::expm1(-tau*min(21000.,f)*dt);}double operator()(double x){return y+=a*(x-y);}};
struct Band{double a,b,c,z1=0,z2=0;Band(double f,double q){double w=tau*f*dt,k=sin(w)/(2*q);a=k/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);}double operator()(double x){double y=a*x+z1;z1=z2+b*y;z2=-a*x-c*y;return y;}};
struct Mode{double a,b,x,y;Mode(double f,double decay,double level,double phase=0){double r=std::exp(-dt/decay);a=r*cos(tau*f*dt);b=r*sin(tau*f*dt);x=level*cos(phase);y=level*sin(phase);}double operator()(){double old=x;x=a*x-b*y;y=b*old+a*y;return y;}};
constexpr int LUT=65536;inline std::array<float,LUT+1>sine;
inline void setup(){for(int i=0;i<=LUT;i++)sine[i]=float(sin(tau*i/LUT));}
inline double wave(double p){double v=(p-floor(p))*LUT;int i=int(v);return sine[i]+(sine[i+1]-sine[i])*(v-i);}
struct Stereo{float l=0,r=0;void add(double a,double b){l+=float(a);r+=float(b);}};
static_assert(sizeof(Stereo)==8,"Stereo PCM must contain exactly two 32-bit floats");
using Track=vector<Stereo>;
enum class Bus{Score,Close,World,Pressure,Museum,Memory};
struct Mix{
 int n;double duration,timeline;Track score,close,world,pressure,museum,memory,scoreSend,closeSend,museumSend;std::string stem;
 explicit Mix(double d,double nominalLength=144.):n(samples(d)),duration(d),timeline(nominalLength),score(n),close(n),world(n),pressure(n),museum(n),memory(n),scoreSend(n),closeSend(n),museumSend(n){if(const char*v=getenv("SCORE_STEM"))stem=v;}
 double at(double t)const{return t*duration/timeline;}
 double nominal(double t)const{return t*timeline/duration;}
 bool use(const char*name)const{return stem.empty()||stem==name||(stem=="effects"&&std::string(name)!="score");}
 Track&track(Bus b){return b==Bus::Score?score:b==Bus::Close?close:b==Bus::World?world:b==Bus::Pressure?pressure:b==Bus::Museum?museum:memory;}
 template<class F>void source(double at,double len,double pan,double level,Bus bus,double send,F f){
  int first=samples(at),count=samples(len);pan=clamp(pan,-1.,1.);const double L=sqrt(1.-.84*pan),R=sqrt(1.+.84*pan);Low shade(12500.-4200*std::abs(pan));Track&out=track(bus);
  for(int j=0;j<count&&first+j<n;j++){
   double x=f(j*dt)*level,s=shade(x);int i=first+j;if(i<0)continue;
   double l=L*(pan>0?s:x),r=R*(pan<0?s:x);out[i].add(l,r);
   if(bus==Bus::Score)scoreSend[i].add(l*send,r*send);
   if(bus==Bus::Close)closeSend[i].add(l*send,r*send);
   if(bus==Bus::Museum)museumSend[i].add(l*send,r*send);
  }
 }
 void place(const Track&source,double at,double level,Bus bus){int first=samples(at);Track&out=track(bus);for(int j=0;j<int(source.size())&&first+j<n;j++)if(first+j>=0)out[first+j].add(source[j].l*level,source[j].r*level);}
};
struct Delay{vector<float>v;int i=0;double feedback;Low shade;Delay(int n,double t60,double f):v(n),feedback(exp(-6.907755*n*dt/t60)),shade(f){}double read(){return shade(v[i]);}void write(double x){v[i]=float(x);if(++i==int(v.size()))i=0;}};
inline void space(Track&out,const Track&send,double t60,double level,bool stone=false){
 const int small[]={911,1291,1693,2137,2671,3253,3821,4481};const int hall[]={1951,2671,3491,4261,5179,6011,7057,7907};vector<Delay>lines;
 for(int j=0;j<8;j++)lines.emplace_back(stone?hall[j]:small[j],t60-.018*j,(stone?6800.:3300.)-170*j);
 const double k=1./sqrt(8.);Low topL(stone?7600.:4700.),topR(stone?7200.:4500.),bassL(stone?120.:210.),bassR(stone?120.:210.);
 for(int i=0;i<int(out.size());i++){
  double v[8];for(int j=0;j<8;j++)v[j]=lines[j].read();
  double l=k*(v[0]+v[1]-v[2]+v[3]-v[4]-v[5]+v[6]-v[7]),r=k*(v[0]-v[1]+v[2]+v[3]+v[4]-v[5]-v[6]-v[7]);
  l=topL(l);r=topR(r);l-=.5*bassL(l);r-=.5*bassR(r);out[i].add(l*level,r*level);
  for(int h=1;h<8;h*=2)for(int j=0;j<8;j+=h*2)for(int z=0;z<h;z++){double a=v[j+z],b=v[j+z+h];v[j+z]=a+b;v[j+z+h]=a-b;}
  int predelay=stone?1651:721;Stereo s=i>=predelay?send[i-predelay]:Stereo{};double inject[]={s.l,-s.r,s.l,-s.l,s.r,s.r,-s.l,-s.r};
  for(int j=0;j<8;j++)lines[j].write(.35*inject[j]+k*v[j]*lines[j].feedback);
 }
}
inline void early(Track&out,const Track&send,double level,bool stone=false){
 const int oldDelay[]={613,1193,1747,2389};const int newDelay[]={1261,2399,3971,5879};const double a[]={.25,.17,.11,.06};
 for(int i=0;i<int(out.size());i++)for(int j=0;j<4;j++){int delay=stone?newDelay[j]:oldDelay[j];if(i>=delay){Stereo s=send[i-delay];out[i].add(level*a[j]*(j%2?s.r:s.l),level*a[j]*(j%2?s.l:s.r));}}
}
