#pragma once
#include "dsp.hpp"
namespace ford_audio {
struct BowNote {double at,length,midi,velocity;bool connected=true;};

// A bow remains on a string between adjacent notes. The delay length changes
// under a moving finger; restarting an independent oscillator at each note
// would erase precisely the physical continuity wanted in the tender phrases.
inline void stringSection(Mix&m,const std::vector<BowNote>& notes,double level,double pan,int colour,uint64_t seed){
 if(notes.empty())return;
 double at=notes.front().at,end=notes.back().at+notes.back().length;
 double lowest=notes.front().midi;for(const auto&n:notes)lowest=std::min(lowest,n.midi);
 int capacity=int(SR/hz(lowest)*1.13)+48;Random rng(seed);
 std::array<FractionalLine,5> bridge{FractionalLine(capacity),FractionalLine(capacity),FractionalLine(capacity),FractionalLine(capacity),FractionalLine(capacity)};
 std::array<FractionalLine,5> neck{FractionalLine(capacity),FractionalLine(capacity),FractionalLine(capacity),FractionalLine(capacity),FractionalLine(capacity)};
 std::array<Low,5> losses{Low(6500),Low(6110),Low(6840),Low(6290),Low(5980)};
 double cents[5]={-8.2,-3.1,1.4,6.8,10.1},positions[5]={.143,.172,.191,.126,.216};
 double vibRate[5]={4.73,5.19,4.48,5.63,4.91},vibPhase[5],starts[5],bowLength[5];
 for(int j=0;j<5;++j){vibPhase[j]=rng.unit();starts[j]=rng.range(.002,.066);bowLength[j]=rng.range(1.4,2.1);for(auto&v:bridge[j].buf)v=rng.noise()*.00008;for(auto&v:neck[j].buf)v=rng.noise()*.00008;}
 Low pressure(31),hair(5600),bodyTop(colour==0?5400:8300);High radiation(colour==0?58:colour==1?105:155);
 Band airBody(colour==0?111:colour==1?213:279,5.2);
 Band wood1(colour==0?218:colour==1?382:458,6.1);
 Band wood2(colour==0?421:colour==1?529:561,5.4);
 Band bridgeHill(colour==0?1730:colour==1?2230:2670,1.35);
 size_t ni=0;double logPitch=notes.front().midi,amp=0;Low pitchHand(42),amplitudeHand(24);
 pitchHand.y=logPitch;
 for(const auto&n:notes)m.cues.push_back({n.at,n.length,pan,level*n.velocity,hz(n.midi),"bowed phrase written note",Bus::Orchestra});
 m.add(Bus::Orchestra,colour==0?"continuous low string section":colour==2?"continuous upper string section":"continuous middle string section",at,end-at,pan,level,.44,hz(notes.front().midi),[&](double t){
  double absolute=at+t;while(ni+1<notes.size()&&absolute>=notes[ni+1].at)++ni;
  const auto& n=notes[ni];double local=absolute-n.at;
  bool joinedBefore=n.connected&&ni>0&&notes[ni-1].connected&&n.at-(notes[ni-1].at+notes[ni-1].length)<.18;
  bool joinedAfter=n.connected&&ni+1<notes.size()&&notes[ni+1].connected&&notes[ni+1].at-(n.at+n.length)<.18;
  double noteEnv=joinedBefore?1.:sm(local/(n.connected?(colour==0?.135:.105):.036));
  if(!joinedAfter)noteEnv*=sm((n.length-local)/(n.connected?.18:.073));
  noteEnv*=sm(t/.16)*sm((end-absolute)/.20);
  double desired=n.midi;
  if(joinedBefore){
   // A player crosses to the next string for a large interval. Take the
   // weight off the bow and shorten the slide across the fingerboard.
   double distance=std::abs(n.midi-notes[ni-1].midi);
   double cross=rise(2.1,5.8,distance);
   double slide=mix(.040,.012,cross);
   if(local<slide)desired=mix(notes[ni-1].midi,n.midi,sm(local/slide));
   noteEnv*=1.-(.096+.33*cross)*std::exp(-sq(local/.034));
  }
  logPitch=pitchHand(desired);amp=amplitudeHand(n.velocity*noteEnv);
  double f=hz(logPitch),hand=pressure(rng.noise()),surface=hair(rng.noise())*.0015;
  double swell=.86+.105*sine(t/3.81-.11)+.035*sine(t*.73+.31);
  double v=0;
  for(int k=0;k<5;++k){
   double vibrato=(colour==0?.0042:.0064)*rise(.18,.79,t)*sine(vibRate[k]*t+vibPhase[k]);
   double wandered=.0011*sine(.51*t+k*.37)+.0007*sine(1.13*t+k*.72);
   double period=SR/(f*std::exp2(cents[k]/1200.)*(1.+vibrato+wandered))-.6;
   double towardBridge=bridge[k].read(period*positions[k]),towardNut=neck[k].read(period*(1.-positions[k]));
   double rb=-.9958*losses[k](towardBridge),rn=-.9990*towardNut;
   double bowTurn=std::fmod(t+starts[k]*8.,bowLength[k]);
   double change=1.-.32*std::exp(-sq((bowTurn-bowLength[k]*.92)/.026));
   double velocity=.182*amp*swell*change*sm((t-starts[k])/.11)*(1.+.10*hand+.06*sine(t*1.91+k*.3));
   double delta=velocity-(rb+rn),friction=std::min(1.,std::pow(std::abs(delta)*(3.65+.17*k+.17*sine(.43*t+k*.4))+.75,-4.));
   double injection=delta*friction+surface*amp;
   neck[k].put(clamp(rb+injection,-1.5,1.5));bridge[k].put(clamp(rn+injection,-1.5,1.5));v+=towardBridge;
  }
  v=radiation(v);
  double bowGrain=hair(rng.noise())*(.012+.026*std::exp(-local/.075))*amp;
  double body=.091*v+1.04*airBody(v)+1.07*wood1(v)+.96*wood2(v)+.733*bridgeHill(v)+bowGrain;
  return bodyTop(body)*1.19*sm((end-absolute)/.10);
 });
}
}
