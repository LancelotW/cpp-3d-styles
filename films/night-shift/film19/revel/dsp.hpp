#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <fstream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace ford_audio {
constexpr int SR=48000;
constexpr double PI=3.14159265358979323846,TAU=2*PI,DT=1./SR,FILM=144.;
inline double sq(double x){return x*x;}
inline double clamp(double x,double a=0.,double b=1.){return std::clamp(x,a,b);}
inline double sm(double x){x=clamp(x);return x*x*(3.-2.*x);}
inline double mix(double a,double b,double x){return a+(b-a)*x;}
inline double rise(double a,double b,double t){return sm((t-a)/(b-a));}
inline double envelope(double t,double duration,double attack=.02,double release=.12){return sm(t/attack)*sm((duration-t)/release);}
inline double gate(double t,double a,double b,double edge=.04){return rise(a-edge,a+edge,t)*(1.-rise(b-edge,b+edge,t));}
inline double db(double a){return 20.*std::log10(std::max(a,1.e-15));}
inline double gain(double d){return std::pow(10.,d/20.);}
inline int samples(double s){return int(std::llround(s*SR));}
inline double hz(double midi){return 440.*std::exp2((midi-69.)/12.);}
struct Random {
 uint64_t s;
 explicit Random(uint64_t seed):s(seed+0x9e3779b97f4a7c15ULL){}
 uint32_t bits(){s^=s>>12;s^=s<<25;s^=s>>27;return uint32_t((s*2685821657736338717ULL)>>32);}
 double unit(){return (bits()+.5)*0x1p-32;}
 double noise(){return int32_t(bits())*0x1p-31;}
 double range(double a,double b){return mix(a,b,unit());}
};
constexpr int NSINE=65536;
inline std::array<float,NSINE+1> sines;
inline void initialise(){for(int i=0;i<=NSINE;++i)sines[i]=float(std::sin(TAU*i/NSINE));}
inline double sine(double phase){phase-=std::floor(phase);double v=phase*NSINE;int i=int(v);return mix(sines[i],sines[i+1],v-i);}
struct Low {
 double a=0,y=0;
 explicit Low(double f=1000){set(f);}
 void set(double f){a=-std::expm1(-TAU*std::min(f,22000.)*DT);}
 double operator()(double x){y+=a*(x-y);return y;}
};
struct High {
 Low low;
 explicit High(double f):low(f){}
 double operator()(double x){return x-low(x);}
};
struct Band {
 double a,b,c,z1=0,z2=0;
 Band(double f,double q){set(f,q);}
 void set(double f,double q){double w=TAU*f*DT,k=std::sin(w)/(2*q);a=k/(1+k);b=2*std::cos(w)/(1+k);c=(1-k)/(1+k);}
 double operator()(double x){double y=a*x+z1;z1=z2+b*y;z2=-a*x-c*y;return y;}
};
struct Mode {
 double a,b,x=0,y=0,scale;
 Mode(double f,double decay,double amount):scale(amount){double r=std::exp(-DT/decay);a=r*std::cos(TAU*f*DT);b=r*std::sin(TAU*f*DT);}
 double operator()(double excitation=0){x+=excitation*scale;double old=x;x=a*x-b*y;y=b*old+a*y;return y;}
};
struct Table {
 static constexpr int N=4096;
 std::array<float,N+1> v{};
 template<class Spectrum> Table(double f,Spectrum spectrum){
  for(int h=1;h<=48&&h*f<18000.;++h){double a=spectrum(h,h*f);for(int j=0;j<N;++j)v[j]+=float(a*sine(double(h*j)/N));}
  double peak=0;for(int j=0;j<N;++j)peak=std::max(peak,double(std::abs(v[j])));
  for(int j=0;j<N;++j)v[j]/=float(std::max(peak,.1));
  v[N]=v[0];
 }
 double operator()(double phase)const{phase-=std::floor(phase);double a=phase*N;int j=int(a);return mix(v[j],v[j+1],a-j);}
};
struct FractionalLine {
 std::vector<double> buf;int head=0;
 explicit FractionalLine(int capacity):buf(capacity){}
 double read(double delay)const{double p=head-delay;while(p<0)p+=buf.size();int a=int(p),b=(a+1)%buf.size();return mix(buf[a],buf[b],p-a);}
 void put(double v){buf[head]=v;if(++head==int(buf.size()))head=0;}
};
struct Stereo {float l=0,r=0;void add(double a,double b){l+=float(a);r+=float(b);}};
static_assert(sizeof(Stereo)==8 && sizeof(float)==4 && std::numeric_limits<float>::is_iec559);
static_assert(std::endian::native==std::endian::little);
using Track=std::vector<Stereo>;
enum class Bus { Orchestra, Procession, Animals, Water, People, World, Count };
inline const char* busName(Bus b){switch(b){case Bus::Orchestra:return "orchestra";case Bus::Procession:return "procession";case Bus::Animals:return "animals";case Bus::Water:return "water";case Bus::People:return "people";case Bus::World:return "world";default:return "unknown";}}
struct Cue {double at,duration,pan,level,pitch;std::string name;Bus bus;double sourceAt=-1.;const char* shot="";};
struct Mix {
 double duration;int n;
 double sourceOrigin=-1.,releaseOrigin=0.,sourceRate=1.;const char* sourceShot="";
 std::array<Track,int(Bus::Count)> tracks;
 Track scoreSend,paradeSend;
 std::vector<Cue> cues;
 explicit Mix(double seconds):duration(seconds),n(samples(seconds)),scoreSend(n),paradeSend(n){for(auto& t:tracks)t.resize(n);}
 Track& track(Bus b){return tracks[int(b)];}
 template<class Voice> void add(Bus bus,const char* name,double at,double length,double pan,double level,double send,double pitch,Voice voice){
  cues.push_back({at,length,pan,level,pitch,name,bus,sourceOrigin<0?-1.:sourceOrigin+(at-releaseOrigin)/sourceRate,sourceShot});
  int start=samples(at),count=samples(length);pan=clamp(pan,-1.,1.);
  double L=std::sqrt(.5*(1.-.88*pan)),R=std::sqrt(.5*(1.+.88*pan));
  Low shadow(15000.-5500.*std::abs(pan));Track& out=track(bus);
  for(int j=0;j<count && start+j<n;++j){
   double edge=sm(j*DT/.0008)*sm((length-j*DT)/.002);
   double x=voice(j*DT)*level*edge,sh=shadow(x);int i=start+j;if(i<0)continue;
   double l=L*(pan>.1?sh:x),r=R*(pan<-.1?sh:x);out[i].add(l,r);
   if(bus==Bus::Orchestra)scoreSend[i].add(l*send,r*send);
   if(bus==Bus::Procession)paradeSend[i].add(l*send,r*send);
  }
 }
 void writeCues(const char* path)const {
  auto sorted=cues;std::stable_sort(sorted.begin(),sorted.end(),[](const Cue&a,const Cue&b){return a.at<b.at;});
  std::ofstream o(path);o<<"seconds,duration,bus,event,pan,level,pitch_hz,source_seconds,shot\n";o.precision(9);
  for(const auto&c:sorted)o<<c.at<<','<<c.duration<<','<<busName(c.bus)<<','<<c.name<<','<<c.pan<<','<<c.level<<','<<c.pitch<<','<<(c.sourceAt<0?std::string{}:std::to_string(c.sourceAt))<<','<<c.shot<<'\n';
 }
};
struct Line {
 std::vector<float> buf;int at=0;double feedback;Low low;
 Line(int n,double t60,double cutoff):buf(n),feedback(std::exp(-6.907755*n*DT/t60)),low(cutoff){}
 double read(){return low(buf[at]);}
 void put(double x){buf[at]=float(x);if(++at==int(buf.size()))at=0;}
};
inline void room(Track&out,const Track&input,double time,double amount){
 constexpr int lengths[8]={1129,1559,2087,2557,3163,3677,4219,4877};
 std::vector<Line>d;for(int i=0;i<8;++i)d.emplace_back(lengths[i],time-.013*i,5200.-190*i);
 Low lowL(6100),lowR(5800),bassL(170),bassR(170);constexpr double k=.3535533905932737622;
 for(int i=0;i<int(out.size());++i){
  double x[8];for(int j=0;j<8;++j)x[j]=d[j].read();
  double L=lowL(k*(x[0]+x[1]-x[2]+x[3]-x[4]-x[5]+x[6]-x[7]));
  double R=lowR(k*(x[0]-x[1]+x[2]+x[3]+x[4]-x[5]-x[6]-x[7]));
  out[i].add(amount*(L-.35*bassL(L)),amount*(R-.35*bassR(R)));
  for(int h=1;h<8;h*=2)for(int j=0;j<8;j+=h*2)for(int q=0;q<h;++q){double a=x[j+q],b=x[j+q+h];x[j+q]=a+b;x[j+q+h]=a-b;}
  Stereo in=i>=683?input[i-683]:Stereo{};
  double injection[8]={in.l,-in.r,in.l,-in.l,in.r,in.r,-in.l,-in.r};
  for(int j=0;j<8;++j)d[j].put(.32*injection[j]+k*x[j]*d[j].feedback);
 }
}
inline void banks(Track& out,const Track& in){
 Low l(3900),r(3500);int a=samples(.0937),b=samples(.1432);
 for(int i=b;i<int(out.size());++i){out[i].add(l(.19*in[i-a].r+.09*in[i-b].l),r(.16*in[i-a].l+.11*in[i-b].r));}
}
// First reflections across open water, deliberately short and diffuse.
// Work backwards so the three paths see the clean direct sound only.
inline void nearBank(Track& dry,double amount){
 for(int i=int(dry.size())-1;i>3500;--i){
  double l=.0,r=.0;
  for(int k:{0,3,8}){
   l+=.092*dry[i-789-k].l+.086*dry[i-2089-k].r+.042*dry[i-3311-k].r;
   r+=.086*dry[i-872-k].r+.089*dry[i-1907-k].l+.047*dry[i-3178-k].l;
  }
  dry[i].add(l*amount/3.,r*amount/3.);
 }
}
inline double orchestraGate(double t){
 double g=1.;
 // The promised cadence is cut by the animal, not politely faded away.
 g*=1.-rise(34.946,34.958,t)*(1.-rise(64.04,64.12,t));
 for(auto ab:std::array<std::array<double,2>,8>{{{68.95,70.95},{71.25,73.32},{94.875,98.81},{111.34,116.69},{118.19,120.93},{123.97,124.84},{133.97,136.17},{143.72,144.0}}})
  g*=1.-gate(t,ab[0],ab[1],ab[0]>110&&ab[0]<112?.010:.045);
 for(auto ab:std::array<std::array<double,2>,4>{{{77.71,78.40},{81.04,81.94},{99.43,100.18},{106.69,107.57}}})
  g*=1.-.46*gate(t,ab[0],ab[1],.10);
 g*=1.-.48*gate(t,110.669,111.38,.097);
 // The herald's first bare feet still own the instant before the dance.
 g*=1.-.52*gate(t,125.62,125.97,.065);
 return g;
}
inline Track finalMix(Mix&m,double level,const std::string&stem=""){
 room(m.track(Bus::Orchestra),m.scoreSend,.91,.31);
 banks(m.track(Bus::Procession),m.paradeSend);
 nearBank(m.track(Bus::Animals),.99);
 nearBank(m.track(Bus::People),.91);
 nearBank(m.track(Bus::Water),.72);
 Track out(m.n);High dcL(22),dcR(22);Low topL(18500),topR(18500);
 double peak=0;long double sum=0;
 for(int i=0;i<m.n;++i){double t=i*DT,l=0,r=0;
  for(int b=0;b<int(Bus::Count);++b){auto bus=Bus(b);bool music=(bus==Bus::Orchestra||bus==Bus::Procession);
   if(!stem.empty()&&stem!=busName(bus)&&!(stem=="music"&&music)&&!(stem=="effects"&&!music))continue;
   double g=bus==Bus::Orchestra?orchestraGate(t):1.;
   if(bus==Bus::Procession && t>34.946 && t<64.0)g*=1.-rise(34.946,34.958,t);
   if(bus==Bus::Procession && t>94.85 && t<98.81)g*=1.-rise(94.85,94.875,t);
   l+=m.tracks[b][i].l*g;r+=m.tracks[b][i].r*g;
  }
  double end=sm((m.duration-DT-t)/.20),start=sm(t/.005);
  l=topL(dcL(l))*level*start*end;r=topR(dcR(r))*level*start*end;
  peak=std::max({peak,std::abs(l),std::abs(r)});sum+=l*l+r*r;out[i]={float(l),float(r)};
 }
 // A linked 5 ms look-ahead safety limiter; it does nothing below -3.4 dBFS.
 const int ahead=240;const double ceiling=.6760829754,release=std::exp(-DT/.082);
 std::deque<int> q;double attenuation=1,minGain=1;
 for(int i=0;i<m.n+ahead;++i){
  if(i<m.n){double p=std::max(std::abs(out[i].l),std::abs(out[i].r));while(!q.empty()&&std::max(std::abs(out[q.back()].l),std::abs(out[q.back()].r))<=p)q.pop_back();q.push_back(i);}
  int j=i-ahead;if(j<0)continue;while(!q.empty()&&q.front()<j)q.pop_front();
  double p=q.empty()?0:std::max(std::abs(out[q.front()].l),std::abs(out[q.front()].r));
  double want=p>ceiling?ceiling/p:1.;attenuation=want<attenuation?want:1.-(1.-attenuation)*release;
  minGain=std::min(minGain,attenuation);out[j].l*=float(attenuation);out[j].r*=float(attenuation);
 }
 if(!out.empty())out.back()={0,0};
 std::fprintf(stderr,"duration %.9f; frames %d; pre-limit peak %.3f dBFS; RMS %.3f dBFS; maximum safety reduction %.3f dB\n",m.duration,m.n,db(peak),db(std::sqrt(double(sum/(2*m.n)))),db(minGain));
 return out;
}
}
