#pragma once
#include "preserved_bread.hpp"

struct World{
 Mix&m;uint64_t serial=0x11b000;explicit World(Mix&mix):m(mix){}
 void cloth(double at,double len,double strength,double pan,bool taut=false){
  Random hand(serial++);Low top(taut?1050.:1490.),low(66.);Band belly(taut?92.:179.,.65),edge(490.,.75);double flutter=0;
  Mode weight(taut?61.:104.,.018,.33),fold(taut?127.:251.,.011,.18);
  m.source(m.at(at),m.at(len),pan,strength,Bus::World,0,[&](double actual){
   double t=m.nominal(actual),n=hand.noise();flutter=.987*flutter+(hand.unit()<.0015?hand.noise():0);
   double x=top(n),motion=.15+.57*sq(sin(pi*t/len))+.23*sq(sin(t*34.7+.8));
   return window(t,len,.0028,taut?.18:.09)*(.31*motion*(x-.86*low(x))+.48*belly(flutter)+.06*edge(n)+weight()+fold());
  });
 }
 void shutter(double at,double strength){
  Random hand(serial++);Low edge(2400.);Mode board(186.,.016,.32),slat(472.,.010,.14),bolt(1371.,.0037,.035);
  m.source(m.at(at),m.at(.14),-.48,strength,Bus::World,0,[&](double actual){double t=m.nominal(actual);return (board()+slat()+bolt()+.13*edge(hand.noise())*exp(-t/.0038))*smooth(t/.0006)*smooth((.14-t)/.02);});
 }
 void rope(double at,double len,double strength,double pan){
  Random hand(serial++);Low pressure(21.),top(1410.),hair(2180.);Band wood(313.,.9),fibre(923.,1.1);double slip=0,tension=0,threshold=.76;
  m.source(m.at(at),m.at(len),pan,strength,Bus::World,0,[&](double actual){
   double t=m.nominal(actual);tension+=.0037+.0024*sq(sin(t*11.7))+max(-.0017,min(.0017,.013*pressure(hand.noise())));
   double release=0;if(tension>threshold){release=hand.between(.45,1.);tension*=hand.between(.10,.31);threshold=hand.between(.61,.98);}
   slip=.80*slip+release;double n=hand.noise();
   return window(t,len,.07,.15)*(hair(top(n))*(.045+.10*slip)+.84*wood(slip)+.24*fibre(slip));
  });
 }
 void ring(double at){
  Mode rim(1483.,.029,.20),oval(2791.,.017,.073),edge(4319.,.008,.029);Random touch(0x11021a);Low tip(5100.);
  m.source(m.at(at),m.at(.23),.39,.0017,Bus::World,0,[&](double actual){double t=m.nominal(actual);return (rim()+oval()+edge()+.12*tip(touch.noise())*exp(-t/.0017))*smooth(t/.0005)*smooth((.23-t)/.018);});
 }
 void water(double at,double len,double strength,double pan,uint64_t seed,bool push=false){
  Random hand(seed),cavities(seed+0x318);Low low(push?870.:1050.),bottom(65.),motion(9.);Band body(239.,.65);vector<float>bubbles(samples(len));
  int count=int(len*(push?91:42));
  for(int k=0;k<count;k++){
   double q=cavities.unit(),start=len*(push?std::pow(q,1.75):q),frequency=exp(cavities.between(log(push?210.:310.),log(2650.)));
   double life=4.1/frequency,decay=1.02/frequency,amount=cavities.between(.18,.65)*pow(640./frequency,.33);
   int first=samples(start),n=samples(life);double shift=cavities.between(.03,.21);
   for(int j=0;j<n&&first+j<int(bubbles.size());j++){double t=j*dt;double phase=frequency*t*(1.+shift*t/life);double x=sin(tau*phase)*exp(-t/decay)*smooth(t/.00024);bubbles[first+j]+=float(x*amount);}
  }
  m.source(m.at(at),m.at(len),pan,strength,Bus::World,0,[&](double actual){double t=m.nominal(actual),n=hand.noise();double flow=.2+.8*sq(sin(pi*t/len)),swell=motion(n);double x=low(n)-.88*bottom(n);int i=min(int(bubbles.size())-1,max(0,samples(t)));return window(t,len,push?.018:.19,push?.17:.28)*(flow*(x*(.23+1.7*std::abs(swell))+.10*body(n))+.46*bubbles[i]);});
 }
 void shore(double at,double len,double strength,bool near){
  Random schedule(serial++);for(double t=0;t<len-.4;t+=schedule.between(.61,1.15))water(at+t,min(len-t,schedule.between(.65,1.34)),strength*schedule.between(.65,1.2),near?schedule.between(.28,.74):schedule.between(-.6,.5),schedule.bits());
 }
 void wing(double at,double amount,double pan,uint64_t seed){
  Random hand(seed);Low pressure(250.),edge(2300.),smoothEdge(3100.),bottom(43.);Band feather(1270.,.65);
  m.source(m.at(at),m.at(.105),pan,amount,Bus::World,0,[&](double actual){double t=m.nominal(actual),n=hand.noise();double e=window(t,.105,.005,.027);double p=pressure(n)-.7*bottom(n),whip=smoothEdge(edge(n));return e*(1.15*p+.067*whip+.065*feather(n))*sin(pi*t/.105);});
 }
 void flock(double start,double finish,double amount,bool near){
  Random hand(serial++);for(int bird=0;bird<(near?4:7);bird++){
   double first=start+hand.between(0,.24),interval=hand.between(.125,.17),pan=near?.65:hand.between(-.5,.6);
   for(double t=first;t<finish;t+=interval){double q=(t-start)/(finish-start);wing(t,amount*hand.between(.72,1.18)*(1-.6*q),pan-(near?.8:.3)*q,hand.bits());}
  }
 }
 void ancientStep(double at,double strength,double pan){
  Random hand(serial++);Low leather(1900.),stone(4700.);Mode weight(113.,.019,.23),sole(377.,.009,.08);
  m.source(m.at(at),m.at(.17),pan,strength,Bus::World,0,[&](double actual){double t=m.nominal(actual),n=hand.noise();return (weight()+sole()+.37*leather(n)*exp(-t/.007)+.08*stone(n)*exp(-t/.002))*smooth(t/.0008)*smooth((.17-t)/.012);});
 }
 void dog(double at){
  Random hand(0x110d09);Low far(1720.),bass(115.);Band chest(471.,.75),throat(1037.,.95);double phase=0,cycle=0;
  m.source(m.at(at),m.at(.225),-.70,.0022,Bus::World,0,[&](double actual){double t=m.nominal(actual);double prior=phase;phase+=(176.-64*rise(.0,.15,t))*(1.+cycle)*dt;if(std::floor(prior)!=std::floor(phase))cycle=hand.between(-.13,.13);double p=phase-std::floor(phase);double glottal=p<.42?sq(sin(pi*p/.42)):0.;double n=hand.noise();double voice=(glottal-.21)*exp(-t/.075)+.61*n;double e=window(t,.225,.006,.089)*exp(-t/.18);double x=far(.31*voice+.61*chest(voice)+.37*throat(voice));return e*(x-.62*bass(x));});
 }
 void fly(double at){
  Random hand(0x11f17);Low wing(2700.);double phase=0;int first=samples(m.at(at)),count=samples(m.at(.30));
  for(int j=0;j<count&&first+j<m.n;j++){
   double t=m.nominal(j*dt),q=t/.30;phase+=(232.-37*smooth(q)+3.5*sin(t*57))*dt;
   double voice=wave(phase)+.35*wave(2*phase+.4)+.16*wave(3*phase+.2)+.065*wing(hand.noise());
   double e=window(t,.30,.05,.07)*(.25+.75*exp(-sq((q-.55)/.23))),pan=-.62+1.30*q;double x=voice*e*.00042;
   m.world[first+j].add(x*sqrt(1-.84*pan),x*sqrt(1+.84*pan));
  }
 }
 void museumStep(double at,double strength,double pan,uint64_t seed){
  Random hand(seed);Low sole(2950.),floor(5500.);Mode heel(91.,.032,.34),arch(214.,.019,.16),marble(731.,.007,.058);
  m.source(m.at(at),m.at(.22),pan,strength,Bus::Museum,.66,[&](double actual){double t=m.nominal(actual),n=hand.noise();return (heel()+arch()+marble()+.24*sole(n)*exp(-t/.006)+.045*floor(n)*exp(-t/.002))*smooth(t/.0007)*smooth((.22-t)/.016);});
 }
 void squeak(){
  Random hand(0x11c41d);Low top(3300.),pressure(340.);Band rubber(1780.,1.3);double phase=0,rough=0;
  m.source(m.at(cues::shoeSqueak),m.at(.121),.13,.0017,Bus::Museum,.56,[&](double actual){
   double t=m.nominal(actual),q=t/.121,jitter=pressure(hand.noise());
   double pitch=1230.-110*smooth(q)+810*jitter+91*sin(t*347);phase+=pitch*dt;
   rough=.38*rough+.62*hand.noise();
   double traction=.33+.67*sq(sin(t*193+.6));
   double slip=.54*wave(phase)+.23*wave(2*phase+.3)+.06*wave(3*phase)+.48*rough;
   return window(t,.121,.0027,.023)*traction*(top(slip)+.38*rubber(rough));
  });
 }
 void museumAir(){
  for(int side=0;side<2;side++){
   Random hand(0x11c001+side);Low top(480.),ceiling(780.),bottom(45.),move(1.4);Band duct(139.+side*41,.6);double drift=0;
   m.source(m.at(89.66),m.at(28.34),side?-.65:.65,.00052,Bus::Museum,0,[&](double actual){double t=m.nominal(actual),n=hand.noise();drift=move(n);double x=ceiling(top(n))-.82*bottom(n);return window(t,28.34,1.15,1.2)*(x+.17*duct(n))*(.47+.1*sin(t*.31+side)+2.0*std::abs(drift));});
  }
 }
};

inline void ordinaryWorld(Mix&m){
 World w(m);
 // Work just outside the opening frame, very far behind the dough.
 w.ancientStep(1.20,.0014,-.54);w.ancientStep(1.91,.0012,-.62);
 w.rope(7.58,1.08,.013,-.38);w.cloth(7.04,.67,.004,-.40);
 w.cloth(8.16,.24,.010,-.25);w.cloth(8.91,.31,.008,-.11);w.shore(7.,8.,.0082,true);
 w.rope(10.61,.64,.0025,.31);w.rope(13.72,.49,.0022,.43);
 w.shore(24.,7.,.0017,false);
 w.ancientStep(24.31,.0026,-.61);w.ancientStep(24.93,.0022,-.50);w.ancientStep(25.53,.0019,-.40);
 w.shutter(24.58,.0055);w.shutter(24.82,.0042);
 w.cloth(25.71,.38,.018,-.25);w.ring(26.90);w.flock(26.92,28.03,.011,true);w.wing(29.68,.0010,-.34,0x11b12d);
 w.fly(cues::fly);w.dog(45.86);
 w.cloth(47.34,.79,.0026,-.51);w.cloth(48.87,.36,.034,-.14,true);w.flock(49.53,51.91,.0017,false);
 w.shore(57.,8.,.0089,true);
 for(int j=0;j<3;j++){
  double at=57.43+1.25*j,pan=-.12+.35*j;
  w.water(at,.66,.028,pan,0x110a200+j,true);w.water(at+.61,.28,.007,pan+.08,0x110a300+j,true);
  w.rope(at+.09,.31,.011,pan);w.ancientStep(at+.11,.005,pan);
 }
 w.cloth(60.60,.27,.040,.15,true);w.cloth(60.94,.39,.031,.27,true);w.rope(60.98,2.12,.009,.34);
 w.cloth(61.54,1.53,.008,.42,true);w.cloth(63.42,1.23,.006,.65,true);
 // Cold modern space begins to be apparent without sounding a reflection.
 w.museumAir();Random feet(0x11c410);
 for(int child=0;child<3;child++){
  double first=child==0?94.62:child==1?95.02:95.28,interval=child==0?.57:child==1?.63:.49;
  for(int step=0;step<(child==0?9:child==1?10:14);step++){
   double at=first+step*interval;if(child==2&&step==3)at=96.76;
   double distance=clamp((at-94.6)/7.7),strength=feet.between(.0040,.0073)*(1.-.72*distance);
   w.museumStep(at,strength,-.53+1.08*distance+child*.06,feet.bits());
  }
 }
 w.squeak();
}
