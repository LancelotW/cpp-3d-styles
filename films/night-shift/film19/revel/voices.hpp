#pragma once
#include "animals.hpp"

namespace ford_audio {
// A voiced expiration through an opening jaw. Each syllable has its own
// catch, vowel and tail of air. The faltering orders and the eventual
// laughter come from the same two throats.
inline void utter(Mix&m,double at,double duration,bool blue,double level,double pan,
                  uint64_t seed,int mood,const char* name){
 bool laugh=mood>0,restrained=mood==1;
 Random r(seed);
 bool soldier=mood==3;
 double centre=(laugh?(soldier?151.:blue?216.:181.):blue?139.:167.)*r.range(.93,1.061);
 double phase=r.unit(),period=1.,impact=1.,prev=0.,opening=r.range(.53,.61);
 double reach=r.range(.78,1.24),height=r.range(.79,1.15),turn=r.range(.161,.374);
 Band first(716,4.1),second(1270,5.76),third(2410,6.14),head(3640,4.12);
 Band puff(1370,.913);Low drift(16.),air(4980),top(5450);High dc(120);int tick=0;
 m.add(Bus::People,name,at,duration,pan,level,0,centre,[&](double t){
  double u=t/duration;
  double mouth=rise(.017,.25,u)*(1.-rise(.46,.99,u))*(restrained?.54:1.);
  double onset=std::exp(-sq((u-.173)/.146));
  double release=std::exp(-sq((u-.63)/.217));
  double effort=rise(.071,.318,u)*(1.-rise(.42,.894,u));
  double airFlow=.42*onset+.29*release+.13*effort+.12;
  double fall=rise(turn,.925,u);
  double arc=.88+height*((laugh?.488:.29)*rise(.035,turn,u)-(laugh?.596:.39)*fall);
  if(!laugh)arc+=.082*rise(.49,.81,u);
  double f=centre*period*(arc+.024*sine(5.1*t)+.39*drift(r.noise()));
  phase+=f*DT;
  if(phase>=1.){phase-=1.;period=r.range(.98,1.021);impact=r.range(.83,1.17);opening=r.range(.53,.629);}
  double p=phase/opening;
  double flow=p<.64?.5-.5*std::cos(PI*p/.64):p<1.?std::cos((p-.64)*PI/.72):0.;
  double d=(flow-prev)/(f*DT*8.1);prev=flow;
  double wind=air(r.noise()),asp=puff(wind);
  double q=impact*effort*(d*.72+.107*sine(phase+.071))*(restrained?.66:1.);
  double voice=q+wind*airFlow*(laugh?.993:.78);
  if((tick++&31)==0){
   double aperture=mouth*reach;
   first.set((blue?493.:543.)+(laugh?338.:221.)*aperture+59.*u,4.01);
   second.set((blue?1420.:1234.)+(laugh?81.:-157.)*aperture-139.*u,5.22);
   third.set((blue?2450.:2320.)+248.*mouth,6.94);
  }
  // Breath precedes voicing. The individual resonances follow the jaw
  // back to its closed position before the last air escapes.
  double vowel=1.11*first(voice)+.74*second(voice)+.29*third(voice)+.171*head(voice);
  double vocal=dc(top(1.68*vowel+.31*asp*airFlow));
  return vocal*envelope(t,duration,.016,.045);
 });
}
inline void royalCall(Mix&m,double at,double duration,bool blue,double level,double pan,uint64_t seed,const char* name){
 utter(m,at,duration,blue,level,pan,seed,0,name);
}
inline void royalLaugh(Mix&m,double at,double duration,bool blue,double level,double pan,uint64_t seed,bool restrained=false){
 utter(m,at,duration,blue,level,pan,seed,restrained?1:2,
       restrained?"stifled chuckle":"the kings give in to laughter");
}
}
