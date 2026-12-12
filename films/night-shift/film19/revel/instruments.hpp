#pragma once
#include "dsp.hpp"
#include "bowed.hpp"
#include "brass.hpp"
namespace ford_audio {

// Every vibrating source below is evaluated here. No sample library, impulse
// response, synthesiser dependency, recording, or model-generated sound.
inline void bow(Mix&m,double at,double duration,double midi,double level,double pan,int colour=1,uint64_t seed=1){
 double f=hz(midi);Random rng(seed);
 double starts[5]={rng.range(0,.030),rng.range(0,.045),rng.range(0,.067),rng.range(.012,.075),rng.range(.023,.084)};
 double detunes[5]={std::exp2(-9.3/1200.),std::exp2(-3.9/1200.),std::exp2(2.1/1200.),std::exp2(7.3/1200.),std::exp2(11.1/1200.)};
 double vibRates[5]={4.73,5.19,4.48,5.63,4.91},vibPhases[5]={rng.unit(),rng.unit(),rng.unit(),rng.unit(),rng.unit()},positions[5]={.143,.172,.191,.126,.216};
 int capacity=int(SR/f*1.1)+40;
 std::array<FractionalLine,5> bridge{FractionalLine(capacity),FractionalLine(capacity),FractionalLine(capacity),FractionalLine(capacity),FractionalLine(capacity)};
 std::array<FractionalLine,5> neck{FractionalLine(capacity),FractionalLine(capacity),FractionalLine(capacity),FractionalLine(capacity),FractionalLine(capacity)};
 std::array<Low,5> losses{Low(5100),Low(4830),Low(5470),Low(5200),Low(4980)};
 for(auto& line:bridge)for(auto&v:line.buf)v=rng.noise()*.0001;
 for(auto& line:neck)for(auto&v:line.buf)v=rng.noise()*.0001;
 Low pressure(27),hair(4700),bodyTop(colour==0?4300:6400);High bodyDC(colour==0?70:120);
 Band body1(colour==0?195:390,1.45),body2(colour==0?470:690,1.7),body3(2080,1.1);
 double vibratoDepth=colour==0?.0091:.0128;
 m.add(Bus::Orchestra,colour==0?"low bowed strings":colour==2?"upper bowed strings":"middle bowed strings",at,duration,pan,level,.44,f,[&](double t){
  double swell=.83+.12*sine(t/(duration+.7)-.16)+.045*sine(.71*t+.3);
  double env=envelope(t,duration,colour==0?.19:.16,.24),vibIn=rise(.17,.73,t);
  double hand=pressure(rng.noise()),surface=hair(rng.noise())*.0017;
  double v=0;
  for(int k=0;k<5;++k){
   double vibrato=vibratoDepth*vibIn*sine(vibRates[k]*t+vibPhases[k]);
   double wandering=.0009*sine(.51*t+k*.37)+.0005*sine(1.13*t+k*.72);
   double period=SR/(f*detunes[k]*(1.+vibrato+wandering))-.8;
   double towardBridge=bridge[k].read(period*positions[k]),towardNut=neck[k].read(period*(1.-positions[k]));
   double reflectedBridge=-.996*losses[k](towardBridge),reflectedNut=-.9991*towardNut;
   double velocity=.178*env*swell*sm((t-starts[k])/.11)*(1.+.10*hand+.06*sine(t*1.91+k*.3));
   double delta=velocity-(reflectedBridge+reflectedNut),friction=std::min(1.,std::pow(std::abs(delta)*(3.75+.15*k+.18*sine(.43*t+k*.4))+.75,-4.));
   double injection=delta*friction+surface*env;
   neck[k].put(clamp(reflectedBridge+injection,-1.5,1.5));bridge[k].put(clamp(reflectedNut+injection,-1.5,1.5));
   v+=towardBridge;
  }
  v=bodyDC(v);
  double bowgrain=hair(rng.noise())*(.014+.026*std::exp(-t/.09))*env;
  double wooden=.24*v+.48*body1(v)+.59*body2(v)+.64*body3(v)+bowgrain;
  return bodyTop(wooden)*1.19*sm((duration-t)/.13);
 });
}

inline void reed(Mix&m,double at,double duration,double midi,double level,double pan,bool bass=false,uint64_t seed=3,Bus bus=Bus::Orchestra){
 double f=hz(midi),phase=0;Random rng(seed);Low breath(3100),wandering(6);
 Table table(f,[&](int h,double p){double cavity=.28+.9*std::exp(-sq((p-(bass?520.:810.))/(bass?310.:420.)))+.48*std::exp(-sq((p-1650.)/510.));return cavity*std::pow(double(h),-1.15)*std::exp(-h*.054)*(h%2?1.:.64);});
 m.add(bus,bass?"low double reed":"double reed",at,duration,pan,level,.27,f,[&](double t){
  double env=envelope(t,duration,.047,.13),bend=-.006*std::exp(-t/.045),vib=.0032*rise(.27,.6,t)*sine(5.38*t+.2);
  phase+=f*(1.+bend+vib+.002*wandering(rng.noise()))*DT;
  return env*(table(phase)*(.91+.08*sine(.63*t))+.011*breath(rng.noise())*std::exp(-t/.15));
 });
}

inline void flute(Mix&m,double at,double duration,double midi,double level,double pan,uint64_t seed=5){
 double f=hz(midi),phase=0;Random rng(seed);
 Low air(5100),breath(17),warm(2730);Band edge(2170,1.17),tube(f*1.97,3.3);
 double rate=rng.range(4.36,5.52),vib=rng.unit(),tongue=rng.range(.019,.031);
 m.add(Bus::Orchestra,"open wooden flute",at,duration,pan,level,.42,f,[&](double t){
  double u=t/duration,release=sm((duration-t)/std::min(.146,.29*duration));
  double lip=rise(.005,.047,t)*release,hand=breath(rng.noise());
  double pressure=(.784+.181*std::sin(PI*u)+.037*sine(2.95*t+vib)+.61*hand)*lip;
  double quiver=.0038*rise(.13,.51,t)*sine(rate*t+vib);
  double attack=-.024*std::exp(-t/tongue)+.0051*std::exp(-sq((t-.053)/.021));
  phase+=f*(1.+quiver+attack+.032*hand-.012*(1.-release))*DT;
  double w=air(rng.noise()),jet=edge(w);
  double chiff=.26*std::exp(-t/.044)+.037+.036*(1.-release);
  double mouth=(.49*jet+.91*tube(w))*chiff*envelope(t,duration,.012,.049);
  double p=phase+.0017*jet;
  double note=.81*sine(p)+(.082+.161*pressure)*sine(2.*p+.019)
              +(.055+.061*pressure)*sine(3.*p)+.036*sine(4.*p-.11);
  return warm(note*pressure)+mouth;
 });
}

inline void pluck(Mix&m,double at,double duration,double midi,double level,double pan,bool round=true,uint64_t seed=9){
 double f=hz(midi),delay=SR/f-.5;int n=int(std::ceil(delay))+5,head=0;std::vector<double>line(n);Random rng(seed);Low excitation(round?2200:5200);
 for(int i=0;i<n;++i){double p=double(i)/n,knot=.219+.054*sine(seed*.317);double displacement=p<knot?p/knot:(1.-p)/(1.-knot);line[i]=round?(displacement-.5)*.54+excitation(rng.noise())*.143:excitation(rng.noise())*.65;}
 double prior=0;double loop=std::exp(-6.907755/(f*(round?2.6:3.4)));Low body(round?3910:5000);High dc(35);
 Band bridge(813,2.1),plate(221.,3.14),oak(428.,2.6),finger(2184,1.4);
 Low soft(3270);
 m.add(Bus::Orchestra,round?"plucked cello":"plucked high string",at,duration,pan,level,.43,f,[&](double t){
  double p=head-delay;while(p<0)p+=n;int a=int(p),b=(a+1)%n;double wave=mix(line[a],line[b],p-a);
  line[head]=loop*.5*(wave+prior);prior=wave;if(++head==n)head=0;
  double thrum=dc(body(wave)),sound=.62*thrum+.52*plate(thrum)+.42*oak(thrum)+.37*bridge(thrum);
  double stop=finger(soft(rng.noise()))*.208*std::exp(-t/.018);
  return (sound*2.68+stop)*envelope(t,duration,.002,.106);
 });
}

inline void kettle(Mix&m,double at,double frequency,double level,double pan,double size=1.,uint64_t seed=11,Bus bus=Bus::Procession){
 constexpr double ratios[]={1.,1.5933,2.1355,2.2954,2.6531,2.9173,3.5001,3.5992,4.0607,4.3294,4.7717,5.1356};
 std::vector<Mode>modes;Random rng(seed);
 for(int i=0;i<12;++i){double a=(i==0?1.:i==1?.50:.42/std::sqrt(double(i)))*rng.range(.90,1.10);modes.emplace_back(frequency*ratios[i]*rng.range(.9985,1.0015),(.446*size)/(1.+.18*i),a);}
 Low mallet(3940),leather(1420);
 Band stick(1880,1.1),skin(427,1.6);double length=2.5*size;
 m.add(bus,size>.8?"large kettle skin":"small skin drum",at,length,pan,level,.17,frequency,[&](double t){
  double contact=t<.004?std::sin(PI*t/.004)*DT/.002:0.;double v=0;for(auto& mode:modes)v+=mode(contact);
  double strike=rng.noise();
  double tip=(.398*stick(strike)+.298*mallet(strike))*std::exp(-t/.011);
  double hide=(.39*skin(strike)+.27*leather(strike))*std::exp(-t/.042);
  return (v*.535+tip+hide)*sm((length-t)/.10);
 });
}

inline void wood(Mix&m,double at,double f,double level,double pan,uint64_t seed=13,Bus bus=Bus::Orchestra){
 Random rng(seed);Mode a(f,.12,1),b(f*2.71,.067,.54),c(f*5.08,.028,.19);Low strike(2700);int i=0;
 m.add(bus,"hollow wood",at,.68,pan,level,.16,f,[&](double t){double impulse=i++==0?1.:0.;return (a(impulse)+b(impulse)+c(impulse))*.49+strike(rng.noise())*.04*std::exp(-t/.006);});
}

inline void metal(Mix&m,double at,double f,double level,double pan,bool gold,uint64_t seed=17,Bus bus=Bus::People){
 Random rng(seed);std::vector<Mode>modes;double goldRatios[7]={1.,1.463,2.071,2.619,3.798,4.917,6.153},plateRatios[7]={1.,1.173,1.618,2.257,3.149,4.108,5.777};
 for(int k=0;k<7;++k)modes.emplace_back(f*(gold?goldRatios[k]:plateRatios[k])*rng.range(gold?.994:.949,gold?1.006:1.051),(gold?.16:.058)/(1.+.22*k),(gold?.75:.48)/std::pow(k+1.,gold?.85:.39));
 Low tap(6500);High contact(1000);int i=0;double length=gold?.76:.39;
 m.add(bus,gold?"moving gold fitting":"armour and steel",at,length,pan,level,0,f,[&](double t){double impulse=i++==0?1.:0.,v=0;for(auto&mode:modes)v+=mode(impulse);return .55*v+contact(tap(rng.noise()))*(gold?.034:.18)*std::exp(-t/(gold?.004:.011));});
}
}
