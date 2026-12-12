#pragma once
#include "preserved_audio.hpp"

// A small invented instrumentarium, not a claim to recovered Roman music.
// A low gut string and one worn reed carry the morning. They stop before the
// eruption has taken over. No music enters the museum or the name's silence.
struct Music{
 Mix&m;explicit Music(Mix&mix):m(mix){}
 void gut(double at,double frequency,double length,double level,uint64_t seed){
  Random hand(seed);double ideal=SR/frequency-.5;int n=int(floor(ideal));double fraction=ideal-n,a=(1.-fraction)/(1.+fraction);
  vector<double>line(n),pluck(n);Low pick(1750.);double where=hand.between(.21,.25),energy=0,mean=0;
  for(int i=0;i<n;i++)pluck[i]=pick(hand.noise());
  int notch=int(where*n);
  for(int i=0;i<n;i++){double x=i/double(n);double triangular=x<where?x/where:(1.-x)/(1.-where);line[i]=.42*(triangular-.5)+.54*(pluck[i]-.76*pluck[(i+notch)%n]);mean+=line[i];}
  mean/=n;for(auto&x:line){x-=mean;energy+=x*x;}double normal=.31/sqrt(energy/n);for(auto&x:line)x*=normal;
  double lastX=0,lastY=0;int index=0;double loss=exp(-6.907755/(frequency*2.8));
  Low warmth(3800.),finger(1150.);Band bowl(173.,1.2),wood(429.,.95),rim(811.,.7);
  m.source(m.at(at),m.at(length),-.18,level,Bus::Score,.26,[&](double actual){
   double t=m.nominal(actual);int next=index+1==n?0:index+1;double x=line[index],average=.5*(x+line[next]);double y=a*(average-lastY)+lastX;lastX=average;lastY=y;line[index]=y*loss;index=next;
   double contact=.075*finger(hand.noise())*exp(-t/.013);
   double body=.28*bowl(x)+.10*wood(x)+.055*rim(x);
   return warmth(x+body+contact)*window(t,length,.0009,.34);
  });
 }
 void reed(double at,double frequency,double length,double level,uint64_t seed){
  Random hand(seed);Low breath(2350.),bottom(180.),wander(4.0),grain(24.);Band mouth(780.,.8),tube(1360.,1.1);double phase=0,extra=hand.unit();
  m.source(m.at(at),m.at(length),.10,level,Bus::Score,.31,[&](double actual){
   double t=m.nominal(actual);double pressure=window(t,length,.15,.27)*(.92+.045*sin(t*2.61)+.035*sin(t*5.14+.8));
   double loose=wander(hand.noise()),vibrato=wave(t*4.61)*rise(.38,1.2,t);
   phase+=frequency*dt*(1.+.0014*vibrato+.21*loose-.0030*exp(-t/.09));extra+=(frequency*3.013+1.8)*dt;
   double v=.75*wave(phase)+.14*wave(2*phase+.07)+.21*wave(3*phase+.03)+.035*wave(4*phase+.13)+.060*wave(5*phase+.06)+.021*wave(7*phase+.2)+.021*wave(extra);
   double n=hand.noise(),air=breath(n)-.8*bottom(n),scrape=grain(n);
   double reedTexture=.13*mouth(air)+.065*tube(air);
   double blown=.45+.55*(1-rise(.02,.28,t))+.35*rise(length-.4,length,t);
   return pressure*(.95+4.1*loose)*(.72*v+reedTexture+.21*air*blown*(.7+3*std::abs(scrape)));
  });
 }
};
inline void compose(Mix&m){
 Music music(m);constexpr double C=130.8127826502993;
 // Open intervals in a deliberately simple local tuning.
 music.gut(8.06,C,3.3,.047,1101);
 music.reed(9.15,C*1.5,2.73,.027,1102);
 music.gut(12.73,C*.75,3.2,.043,1105);
 music.reed(13.78,C*1.125,1.30,.024,1106);

 music.gut(16.38,C,3.9,.044,1111);
 music.gut(20.58,C*1.25,3.3,.039,1114);

 music.gut(25.05,C*2./3.,3.8,.041,1121);
 music.reed(28.43,C*5./3.,1.16,.024,1122);
 music.gut(29.80,C,3.5,.039,1125);
 music.reed(30.05,C*1.25,1.09,.022,1126);

 // The peel can be heard under a single held phrase. No ceremonial cadence.
 music.reed(34.78,C*1.5,1.20,.022,1131);
 music.gut(35.04,C*.75,3.5,.035,1132);
 music.reed(36.26,C*1.25,1.23,.020,1133);
 music.reed(37.88,C*1.125,1.06,.018,1134);
}
