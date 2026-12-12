#pragma once
#include "materials.hpp"
#include "timeline.hpp"

namespace ford_audio {

// Two heavy wooden seats pitch on their straps as the riders keep going.
// The first strain, the rattle and the wood settling have different clocks.
inline void harness(Mix&m,double at,double pan,double level,uint64_t seed,bool brake){
 Random r(seed);Band timber(r.range(194.,256.),3.97),strap(653,2.71),grain(1440,3.71);
 Low dark(2860),catching(14);High dc(92);
 double length=brake?.424:.215,cycle=0.;int tick=0;
 m.add(Bus::People,brake?"the seat heaves forward against its straps":"saddle wood takes the load",
       at,length,pan,level,0,0,[&](double t){
  double u=t/length,h=catching(r.noise());
  cycle+=DT*((brake?81.:102.)+69.*std::sin(PI*u)+193.*h);
  if((tick++&63)==0)strap.set(591.+283.*std::sin(PI*u),2.71);
  double grab=sm((sine(cycle)+.37)*2.7);
  double burst=r.unit()<.064?3.7*r.noise():0.;
  double w=(.39+.61*grab)*burst;
  double dry=.94*timber(w)+.57*strap(w)+.22*grain(w);
  return dc(dark(dry))*envelope(t,length,.018,.088)*(.31+.73*std::sin(PI*u));
 });
}
// At arrest, impact at the toe has already happened. The body keeps
// driving forward as the foot broadens and the pad, silt and chest
// compress. This low sound travels past the sudden cut in the brass.
inline void checkWeight(Mix&m,double at,bool blue,double pan,uint64_t seed){
 Random r(seed);
 double p=0.,q=0.;
 Band chest(blue?142.:124.,1.42),silt(blue?267.:244.,1.21);
 Low earth(290);High dc(28);
 m.add(Bus::Animals,"the body settles over the forefeet",at,.667,pan,
       blue?.414:.512,0,0,[&](double t){
  double push=sm(t/.023)*std::exp(-t/.133);
  double foot=sm(t/.007)*std::exp(-t/.064);
  p+=DT*((blue?51.:47.)+35.*std::exp(-t/.084));
  q+=DT*((blue?102.:93.)+49.*std::exp(-t/.06));
  double n=r.noise(),gravel=r.unit()<.097?2.53*r.noise():0.;
  double load=.59*sine(p)+.31*sine(q)+.87*earth(n);
  return dc(load*push+(1.39*chest(n)+.81*silt(gravel))*foot);
 });
}
inline void rush(Mix&m){
 for(auto side:{-1,1}){
  bool blue=side>0;
  double pan=side*.34,at=releaseTime(blue?60.2:59.);
  uint64_t seed=blue?38100:38000;
  // Two final forefeet push each riverbed. The wakes cross the planted
  // feet about a sixth of a second later, followed by the trailing foam.
  earthFoot(m,releaseTime(blue?60.02:58.82),blue?.356:.336,pan,1.98,seed);
  checkWeight(m,at-.017,blue,pan,seed+7);
  splash(m,at,blue?.991:.89,blue?.561:.612,pan,1.74,seed+1,
         blue?"blue's wake runs on":"red's wake outruns his feet");
  splash(m,at+.182,blue?1.25:1.10,blue?.352:.31,pan*.51,1.29,seed+2,
         "foam falls behind the planted toes",true);
  harness(m,at+.043,pan,blue?.314:.341,seed+3,true);
  metal(m,at+.169,blue?537.:624.,.067,pan,true,seed+4);
  metal(m,at+.196,blue?948.:811.,.049,pan*.78,true,seed+5);
  metal(m,at+.399,blue?670.:721.,.041,pan*.93,true,seed+6);
 }
}

}
