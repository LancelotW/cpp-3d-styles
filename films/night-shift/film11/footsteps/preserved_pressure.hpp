#pragma once
#include "preserved_audio.hpp"

// The field combines finite turbulent billows with very low pressure cells.
// Its scale, spectrum, arrival directions and surface grain change with range.
// There is no percussion sequence, stock blast, sustained synth chord or
// full-length noise track underneath it.
struct Pressure{
 Mix&m;explicit Pressure(Mix&mix):m(mix){}
 void roar(double at,double len,double strength,double near,uint64_t seed){
  Random centre(seed),left(seed+7123),right(seed+17231);
  Low floor(11.),body(58.+near*25),chest(185.+near*90);
  Low lowL(140.),midL(260.+near*near*920.),topL(550.+near*near*2350.);
  Low lowR(147.),midR(277.+near*near*870.),topR(570.+near*near*2230.);
  double phase=centre.between(0,tau);int first=samples(m.at(at)),count=samples(m.at(len));
  for(int j=0;j<count&&first+j<m.n;j++){
   double t=m.nominal(j*dt),n=centre.noise(),a=floor(n),b=body(n),c=chest(n);
   double core=2.7*(b-a)+1.05*(c-b),nl=left.noise(),nr=right.noise();
   double la=lowL(nl),lb=midL(nl),lc=topL(nl),ra=lowR(nr),rb=midR(nr),rc=topR(nr);
   double sl=1.05*(lb-la)+(.075+.08*near)*(lc-lb),sr=1.05*(rb-ra)+(.075+.08*near)*(rc-rb);
   double roll=.57+.24*sin(t*1.43+phase)+.15*sin(t*3.17+phase*.37);
   double envelope=window(t,len,min(.23,len*.22),min(.56,len*.28))*roll*strength*1.13;
   double side=.20+.47*near;
   m.pressure[first+j].add(envelope*(.77*core+side*sl),envelope*(.77*core+side*sr));
  }
 }
 void cell(double at,double frequency,double strength,double pan,double skew=.0){
  double length=3.0/frequency,centre=1.27/frequency;
  m.source(m.at(at),m.at(length),pan,strength,Bus::Pressure,0,[&](double actual){
   double t=m.nominal(actual),u=pi*frequency*(t-centre),g=exp(-u*u);
   double compression=(1-2*u*u)*g,rolling=skew*u*g;
   return (compression+rolling)*window(t,length,.0015,.003);
  });
 }
 void grit(double at,double len,double strength,double near,uint64_t seed){
  Random schedule(seed);int count=int(len*(34.+near*near*305.));
  for(int j=0;j<count;j++){
   double q=schedule.unit(),time=at+q*len,duration=schedule.between(.002,.012)*(1.35-.55*near);
   double contour=pow(sin(pi*q),.65),amount=strength*schedule.between(.03,.19)*contour;
   Random grain(schedule.bits());double cutoff=schedule.between(850.,3200.)*(.5+.5*near);Low top(cutoff),bottom(130.);Band tearing(schedule.between(360.,1700.),.7);double slip=0;
   double pan=schedule.between(-.74,.74)*(.5+.5*near);
   m.source(m.at(time),m.at(duration),pan,amount,Bus::Pressure,0,[&](double actual){double t=m.nominal(actual),n=grain.noise();slip=.61*slip+.39*n;double x=top(slip)-.83*bottom(slip)+.21*tearing(slip);return x*window(t,duration,.00025,.0012)*exp(-t/(duration*.39));});
  }
 }
 void mass(double at,double len,double strength,double near,uint64_t seed){
  Random schedule(seed);double density=16.+near*51.;int count=int(len*density);
  for(int j=0;j<count;j++){
   double q=schedule.unit(),time=at+q*len;
   double swell=pow(sin(pi*q),.58)*(.74+.26*sq(sin(q*13.8+.7)));
   double frequency=exp(schedule.between(log(8.+near*3.),log(24.+near*16.)));
   double amount=strength*.010*swell*schedule.between(.24,1.);
   double pan=schedule.between(-.62,.62)*(.35+.65*near),skew=schedule.between(-.28,.28);
   cell(time,frequency,amount,pan,skew);
   // Landscape reflections have lost their hard edges and arrive irregularly.
   if(j%3==0)cell(time+schedule.between(.18,.56),frequency*.67,amount*.22,-pan*.7,skew*.4);
   if(j%11==0)cell(time+schedule.between(.62,1.13),frequency*.45,amount*.095,pan*.35,skew*.2);
  }
  roar(at,len,strength,near,seed+0x51a7);
 }
 void firstBoom(){
  // A distant, startling but still small interruption of an ordinary meal.
  cell(39.50,42.0,.037,-.19,.11);
  cell(39.535,29.1,.024,.08,-.06);
  cell(39.67,57.8,.012,.18,.15);
  cell(39.89,23.9,.015,-.12,-.08);
  mass(39.54,1.36,.035,.06,0x110e001);
 }
};

inline void eruption(Mix&m){
 Pressure p(m);p.firstBoom();
 // The pressure is distant while the little leaves and birds remain close.
 p.mass(47.72,4.78,.043,.16,0x110e002);
 p.mass(51.72,6.13,.053,.20,0x110e003);
 p.mass(57.43,4.29,.061,.27,0x110e004);
 p.mass(61.93,3.54,.068,.32,0x110e005);
 // Indoors again: irregular ground motion, filtered by the room at the mix.
 p.mass(65.06,5.73,.101,.39,0x110e006);
 p.cell(67.57,32.4,.038,.04,.14);
 p.cell(68.92,43.1,.031,-.17,-.2);
 // Ground-hugging front: back of town, roofs, arcades, then the water.
 p.mass(71.03,3.68,.100,.46,0x110e007);
 p.mass(73.10,4.09,.139,.62,0x110e008);
 p.mass(76.60,3.20,.209,.88,0x110e009);
 p.mass(78.30,1.77,.248,1.00,0x110e00a);
 p.mass(79.64,.91,.163,.94,0x110e00b);
 // The room has one last interval of recognisable objects, then the front.
 p.mass(80.31,2.58,.163,.70,0x110e00c);
 p.mass(81.84,2.40,.242,.97,0x110e00d);
 p.cell(82.19,36.2,.033,.09,.15);
 p.cell(82.30,61.7,.022,-.23,-.1);
 p.mass(83.33,2.26,.149,.82,0x110e00e);
 p.mass(85.18,2.78,.067,.47,0x110e00f);
 p.mass(87.32,1.93,.027,.19,0x110e010);
}
