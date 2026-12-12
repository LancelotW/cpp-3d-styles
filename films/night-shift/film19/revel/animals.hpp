#pragma once
#include "dsp.hpp"
namespace ford_audio {

inline double foldFlow(double p){
 if(p<.39)return .5*(1.-std::cos(PI*p/.39));
 if(p<.64)return std::cos(.5*PI*(p-.39)/.25);
 return 0.;
}
inline void murmur(Mix&m,double at,bool blue,bool calf,double duration,double level,uint64_t seed=31){
 // A rising question and an answer which relaxes into a lower register.
 // The short, open-ended trumpet of a calf rides on its softer throat tone.
 // The adult's response rolls up through the chest before the mouth opens.
 Random r(seed);
 double phase=r.unit(),lipPhase=r.unit(),period=1.,cycle=1.,tongue=.56;
 double base=calf?(blue?74.:68.):(blue?24.:26.);
 Band head(calf?351.:131.,1.81),trunk(calf?791.:233.,2.35);
 Band mouth(calf?1350.:464.,1.86),chest(calf?167.:78.,1.47);
 Low air(calf?2850.:1160.),slow(6.7),pink(629.),roll(calf?2930.:1290.);
 High dc(calf?63.:33.);
 int tick=0;
 m.add(Bus::Animals,calf?(blue?"young answer":"young question"):(blue?"blue's answering rumble":"red's questioning rumble"),
       at,duration,blue?.28:-.29,level,0,base,[&](double t){
  double u=t/duration,wind=slow(r.noise());
  double arc=blue?.89*rise(.005,.184,u)-.47*rise(.205,.55,u)+.21*rise(.61,.69,u)-.62*rise(.69,.96,u)
                 :.63*rise(.016,.285,u)-.31*rise(.29,.48,u)+.78*rise(.44,.733,u)-.42*rise(.77,.98,u);
  double pressure=blue?.44+.61*std::exp(-sq((u-.307)/.235))+.24*std::exp(-sq((u-.713)/.123))
                      :.39+.41*std::exp(-sq((u-.239)/.135))+.67*std::exp(-sq((u-.68)/.206));
  double wobble=.018*sine(3.67*t+.21)+.014*sine(6.43*t+.14)+.41*wind;
  double ratio=.896+.318*arc+wobble;
  double f=base*ratio*period;
  phase+=f*DT;
  if(phase>=1.){phase-=1.;period=r.range(.958,1.043);cycle=r.range(.78,1.16);tongue=r.range(.45,.58);}
  double opening=rise(.035,.37,u)*(1.-rise(.69,.97,u));
  // A rounded pulse with a short closing edge excites a changing tube.
  double valve=phase<tongue?std::pow(std::sin(PI*phase/tongue),1.76):0.;
  double closing=std::exp(-sq((phase-tongue+.04)/.04));
  double w=air(r.noise()),aspirated=pink(r.noise());
  double exc=cycle*(.46*valve-.32*closing-.09)+(.19+.27*valve)*aspirated;
  if((tick++&63)==0){
   head.set((calf?322.:118.)*(.91+.21*arc+.12*opening),1.93);
   trunk.set((calf?762.:212.)*(.97+.26*arc+.06*wobble),2.17);
   mouth.set((calf?1430.:472.)*(1.12-.31*opening),1.71);
  }
  double deep=chest(exc),face=head(exc),upper=trunk(exc),larynx=mouth(exc+.18*w);
  double voice=(.96*deep+.86*face+.64*upper+.36*larynx)*.92;
  if(!calf){
   // A second air column becomes audible at the crest of a rumble.
   // It loses pitch as the animal closes its mouth.
   double breathCrest=blue?std::exp(-sq((u-.321)/.227)):std::exp(-sq((u-.637)/.178));
   double flare=(blue?.68:.79)*opening*(.39+.71*breathCrest);
   double pitch=(blue?79.:86.)*(.82+.59*arc+.81*wind+.016*sine(t*5.36)+.033*sine(t*9.7+.51));
   lipPhase+=pitch*DT*(.75+.25*period);
   double p=lipPhase+.023*w;
   double v=.133*sine(p)+.116*sine(2.*p+.21)+.061*sine(3.*p)+.032*sine(4.*p+.19);
   voice+=flare*(v+.147*w);
  }
  if(calf){
   // A little rasp before the pitch catches. The two calves have
   // different lengths of trunk and bend their lips in opposite directions.
   double lift=blue?rise(.059,.249,u)*(1.-rise(.47,.78,u)):rise(.18,.342,u)*(1.-rise(.70,.89,u));
   double pitch=(blue?205.:192.)*(.78+.61*arc+.058*opening+.037*sine(t*8.41)+.73*wind);
   lipPhase+=DT*pitch*(.61+.39*period);
   double p=lipPhase+.009*w;
   double whine=.38*sine(p)+.27*sine(2.*p+.081)+.16*sine(3.*p)+.105*sine(4.*p-.17)+.075*sine(5.*p);
   voice=voice*.62+.54*lift*(whine+.15*w);
  }
  double e=envelope(t,duration,calf?.10:.22,calf?.24:.39);
  double breath=.041+.072*std::exp(-sq((u-.096)/.087))+.087*rise(.61,.92,u);
  return dc(roll(std::tanh(1.47*(voice*pressure+breath*w))*e));
 });
}

inline void exhale(Mix&m,double at,double duration,double level,double pan,uint64_t seed=33,bool calf=false){
 Random rng(seed);Low low(calf?1200:760);Band nose(calf?470:210,.86);High high(65);
 m.add(Bus::Animals,"trunk breath",at,duration,pan,level,0,0,[&](double t){
  double e=envelope(t,duration,.17,.22),shaped=std::pow(std::sin(PI*clamp(t/duration)),.8);
  double w=rng.noise();return e*shaped*(high(low(w))+.36*nose(w))*.84;
 });
}

inline void hideContact(Mix&m,double at,double duration,double level,double pan,uint64_t seed=35,bool flap=false){
 Random rng(seed);Low lo(flap?380:210);Band skin(flap?180:270,.62);double phase=0;
 m.add(Bus::Animals,flap?"ear leather moves":"soft hide contact",at,duration,pan,level,0,0,[&](double t){
  phase+=(flap?37.:79.)*(1.+.17*sine(t*13.))*DT;
  double e=envelope(t,duration,.025,.045),friction=.28+.72*sq(sine(phase));
  double n=rng.noise();return e*(lo(n)*.72+skin(n)*.34)*friction;
 });
}

inline void fly(Mix&m,double at,double duration,double level,double pan,bool tiny,uint64_t seed=37){
 Random rng(seed);Band wings(tiny?2900:1950,.7);High high(700);double phase=0;
 m.add(Bus::World,tiny?"damselfly four wings":"flies lift from the cheek",at,duration,pan,level,0,0,[&](double t){
  double rate=tiny?39.:181.;phase+=rate*(1.+.08*sine(t*6.1)+.027*sine(t*11.7))*DT;
  double pulse=std::pow(std::max(0.,sine(phase)),4)+.65*std::pow(std::max(0.,sine(phase+.43)),5);
  return envelope(t,duration,.035,.19)*std::exp(-t/(duration*.47))*high(wings(rng.noise()))*pulse;
 });
}

inline void human(Mix&m,double at,double duration,double f,double level,double pan,int manner,uint64_t seed=41){
 Random rng(seed);double phase=0,previous=0;Band vowel1(manner==0?490:710,3.1),vowel2(manner==0?1350:1190,4.7),vowel3(2400,5.2);Low rough(9),air(2200);
 m.add(Bus::People,manner==0?"driver clears his throat":manner==1?"a soldier laughs":"small human breath",at,duration,pan,level,0,f,[&](double t){
  double e=envelope(t,duration,.018,.035),pulses=1.;
  if(manner==0){pulses=.55+.45*sq(sine(t*9.2));e*=1.-.65*gate(t,.14,.20,.018);}
  double pitchFall=1.;
  if(manner==1){pulses=0.;double centers[]={.071,.263,.514,.797};for(double c:centers){double p=std::exp(-sq((t-c)/.049));pulses+=p;pitchFall+=p*(.12-.25*clamp((t-c+.05)/.10));}}
  phase+=f*pitchFall*(1.+.024*sine(4.6*t)+.07*rough(rng.noise()))*DT;phase-=std::floor(phase);
  double flow=foldFlow(phase),d=(flow-previous)/(f*DT*8.);previous=flow;
  double breath=air(rng.noise()),source=manner==1?d*.14+breath*.96:manner==0?d*.018+breath*1.15:d*.05+breath*.96;
  double voiced=vowel1(source)*1.1+vowel2(source)*.55+vowel3(source)*.18;
  return e*pulses*(voiced*3.2+breath*(manner==1?.20:.075));
 });
}

inline void pat(Mix&m,double at,double level,double pan,uint64_t seed=43){
 Random r(seed);Low body(780),top(5370);High dc(74);
 Band palm(238,1.21),skin(837,1.48),finger(2110,1.19);
 double follow=r.range(.006,.012);
 m.add(Bus::Animals,"heel of palm then fingers meet the hide",at,.184,pan,level,0,0,[&](double t){
  double palmHit=sm(t/.0016)*std::exp(-t/.022),tip=std::exp(-sq((t-follow)/.0059));
  double n=r.noise(),w=r.noise();
  double press=palmHit*(2.44*body(n)+1.59*palm(n)+.49*skin(w));
  double slap=tip*(.97*finger(n)+.42*top(w));
  return dc(press+slap);
 });
}
}
