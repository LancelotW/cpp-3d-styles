#pragma once
#include "dsp.hpp"

namespace ford_audio {

inline void liquidCavity(Mix&m,double at,double f,double level,double pan,uint64_t seed){
 Random rng(seed);double phase=rng.unit(),slide=rng.range(-.066,.49);
 double decay=rng.range(.005,.020)*std::pow(1000./f,.31),duration=decay*7.;
 m.add(Bus::Water,"a short-lived liquid cavity",at,duration,pan,level,0,f,[&](double t){
  phase+=f*(1.+slide*(1.-std::exp(-t/(decay*1.36))))*DT;
  return (.89*sine(phase)+.11*sine(2.11*phase))*std::exp(-t/decay)*sm(t/.0011)*sm((duration-t)/.004);
 });
}

// Breakup travels along an arc. The dense core leaves first, then the
// airborne spray spreads laterally and brightens as the jet fragments.
inline void flight(Mix& m,double at,double hit,double from,double to,double strength,
                   bool calf,uint64_t seed,const char* name){
 const double span=hit-at;
 if(span<=0.)return;
 for(int k=0;k<4;++k){
  double u=(k+.18)/3.36,begin=at+span*.206*k,length=span*(.57-.041*k);
  double weight=(k==0?1.:k==1?.72:k==2?.58:.66);
  double scale=calf?1.42:1.;
  Random r(seed+13*k);
  Low froth(4420),grain(31);High dc(87);
  Band stream(scale*(510.+570.*u),.79),spray(1790.+920.*u,1.25);
  Band pressure(scale*(221.+170.*u),1.56);
  m.add(Bus::Water,name,begin,length,mix(from,to,u),strength*weight*.69,0,0,[&](double t){
   double x=t/length;
   double h=r.unit()<.115?r.noise()*2.72:0.;
   double w=froth(r.noise());
   double pulse=clamp(.68+4.3*grain(r.noise()),.27,1.11);
   double e=envelope(t,length,std::min(length*.31,k==0?.021:.087),length*.61);
   double body=pressure(h)*(.72-.44*u)+stream(h)*(.39-.09*x);
   return dc((body+(.049+.162*u)*spray(w))*e*pulse);
  });
  // A few aerated slugs of water trail the leading jet. They break up
  // into faster, smaller bubbles nearer the receiving bank.
  for(int j=0;j<28;++j){
   double x=r.unit(),arrival=begin+length*x,angle=mix(from,to,u)+r.range(-.08,.08);
   double f=scale*(r.range(223.,552.)+1081.*u*u*r.unit());
   liquidCavity(m,arrival,f,strength*r.range(.005,.023)*sm((1.-x)*3.1),angle,seed*81+28*k+j);
  }
 }
}

// The shallow river is audible in patches between the feet. Slow swells
// excite small pockets of air among stones on different parts of each bank.
inline void shallows(Mix&m,double start,double end,double level,uint64_t seed){
 Random dice(seed);
 for(int side:{-1,1}){
  double at=start+dice.range(-.25,.21);
  while(at<end-.19){
   double length=std::min(end-at,dice.range(1.23,3.17));
   double pan=side*dice.range(.19,.76);
   Random r(dice.bits());Low dark(2910),drift(3.4);High current(147);
   Band stone(dice.range(294.,649.),2.7),lip(dice.range(830.,1700.),2.4);
   double peak=dice.range(.56,1.),curl=dice.range(.19,.64);
   m.add(Bus::World,"a small eddy crosses the shallows",at,length,pan,level*peak,0,0,[&](double t){
    double u=t/length,e=envelope(t,length,.33,.39);
    double swell=.18+.66*std::exp(-sq((u-curl)/.23))+.25*std::exp(-sq((u-curl-.26)/.104));
    double air=r.unit()<.027?3.89*r.noise():0.;
    double spit=clamp(.67+8.77*drift(r.noise()),.29,1.);
    double x=.094*dark(r.noise())+.42*stone(air)+.178*lip(air);
    return e*swell*spit*current(x);
   });
   for(int j=0;j<9;++j){
    double time=at+clamp(curl+r.range(-.21,.34),.096,.89)*length;
    liquidCavity(m,time,r.range(462.,1275.),level*r.range(.008,.033),pan,r.bits());
   }
   at+=length*dice.range(.74,1.10);
  }
 }
}

}
