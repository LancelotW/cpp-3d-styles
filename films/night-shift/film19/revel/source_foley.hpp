#pragma once
#include "timeline.hpp"
#include "animals.hpp"
#include "materials.hpp"
namespace ford_audio {

// Move causes onto the new picture clock, then synthesize them at 48 kHz.
// Oscillators, resonant cavities and sample rate never run faster. Long
// gestures get newly performed envelopes; impacts retain their natural decay.
struct SourceEvent {
 Mix& m; const CutSlice* shot; double at;
 double oldSource,oldRelease,oldRate; const char* oldShot;
 SourceEvent(Mix& mix,double source):m(mix),shot(sourceSlice(source)),at(shot?onRelease(*shot,source):-1.),
  oldSource(m.sourceOrigin),oldRelease(m.releaseOrigin),oldRate(m.sourceRate),oldShot(m.sourceShot) {
  if(shot){m.sourceOrigin=source;m.releaseOrigin=at;m.sourceRate=shot->rate();m.sourceShot=shot->name;}
 }
 ~SourceEvent(){m.sourceOrigin=oldSource;m.releaseOrigin=oldRelease;m.sourceRate=oldRate;m.sourceShot=oldShot;}
 explicit operator bool()const{return shot!=nullptr;}
 double length(double d)const{return releaseLength(*shot,d);}
};
inline void sourceSplash(Mix&m,double at,double duration,double level,double pan,double scale=1.,uint64_t seed=53,const char* name="water displaced",bool soft=false){
 SourceEvent e(m,at);if(e)splash(m,e.at,e.length(duration),level,pan,scale,seed,name,soft);
}
inline void sourceEarthFoot(Mix&m,double at,double level,double pan,double weight,uint64_t seed=61){
 SourceEvent e(m,at);if(e)earthFoot(m,e.at,level,pan,weight,seed);
}
inline void sourceMetal(Mix&m,double at,double f,double level,double pan,bool gold,uint64_t seed=17,Bus bus=Bus::People){
 SourceEvent e(m,at);if(e)metal(m,e.at,f,level,pan,gold,seed,bus);
}
inline void sourceTread(Mix&m,double at,double level,double pan,uint64_t seed=65){
 SourceEvent e(m,at);if(e)tread(m,e.at,level*(e.at>=3.5&&e.at<5.?.35:1.),pan,seed);
}
inline void sourceHoof(Mix&m,double at,double level,double pan,uint64_t seed=63){
 SourceEvent e(m,at);if(e && e.shot->name!=std::string("hoof"))hoof(m,e.at,level,pan,seed);
}
inline void sourceCloth(Mix&m,double at,double duration,double level,double pan,uint64_t seed=67,const char*name="fine cloth shifts"){
 SourceEvent e(m,at);if(e)cloth(m,e.at,e.length(duration),level*.78,pan,seed,name);
}
inline void sourceExhale(Mix&m,double at,double duration,double level,double pan,uint64_t seed=33,bool calf=false){
 SourceEvent e(m,at);if(e)exhale(m,e.at,e.length(duration),level*.84,pan,seed,calf);
}
inline void sourceWood(Mix&m,double at,double f,double level,double pan,uint64_t seed=13,Bus bus=Bus::Orchestra){
 SourceEvent e(m,at);if(e)wood(m,e.at,f,level,pan,seed,bus);
}
inline void sourceHuman(Mix&m,double at,double duration,double f,double level,double pan,int manner,uint64_t seed=41){
 SourceEvent e(m,at);if(e)human(m,e.at,manner==1?duration:e.length(duration),f,level,pan,manner,seed);
}
inline void sourcePat(Mix&m,double at,double level,double pan,uint64_t seed=43){
 SourceEvent e(m,at);if(e)pat(m,e.at,level,pan,seed);
}
inline void sourceHideContact(Mix&m,double at,double duration,double level,double pan,uint64_t seed=35,bool flap=false){
 SourceEvent e(m,at);if(e)hideContact(m,e.at,e.length(duration),level*.88,pan,seed,flap);
}
inline void sourceFly(Mix&m,double at,double duration,double level,double pan,bool tiny,uint64_t seed=37){
 SourceEvent e(m,at);if(e)fly(m,e.at,e.length(duration),level*.78,pan,tiny,seed);
}
inline void sourceMurmur(Mix&m,double at,bool blue,bool calf,double duration,double level,uint64_t seed=31){
 SourceEvent e(m,at);if(e)murmur(m,e.at,blue,calf,duration,level,seed);
}
inline void sourceDrop(Mix&m,double at,double f,double level,double pan,uint64_t seed=51,bool hollow=false){
 SourceEvent e(m,at);if(e)drop(m,e.at,f,level,pan,seed,hollow);
}
inline void sourceSip(Mix&m,double at,double duration,double level,double pan,bool calf,uint64_t seed=57){
 SourceEvent e(m,at);if(e)sip(m,e.at,e.length(duration),level,pan,calf,seed);
}
inline void sourceJet(Mix&m,double at,double hit,double strength,bool calf,int side,uint64_t seed=59){
 SourceEvent e(m,at);double landed=releaseTime(hit);
 if(e && landed>e.at)jet(m,e.at,landed,strength,calf,side,seed,e.shot->rate());
}
inline void sourceSmallArc(Mix&m,double at,double releaseEnd,double hit,int side,double level,uint64_t seed){
 SourceEvent e(m,at);double end=releaseTime(releaseEnd),landed=releaseTime(hit);
 if(e && end>e.at && landed>=end)smallArc(m,e.at,end,landed,side,level,seed);
}
inline void sourceBird(Mix&m,double at,double level,double pan,double type,uint64_t seed=71){
 SourceEvent e(m,at);if(e)bird(m,e.at,level,pan,type,seed);
}
}
