#pragma once
#include "dsp.hpp"
#include "instruments.hpp"
#include "moving_water.hpp"
namespace ford_audio {

inline void drop(Mix&m,double at,double f,double level,double pan,uint64_t seed=51,bool hollow=false){
 Random rng(seed);double phase=rng.unit(),slide=rng.range(-.19,.31);Low contact(hollow?1900:4700);Mode body(hollow?180:330,hollow?.027:.009,.27);int i=0;
 double decay=hollow?.031:rng.range(.006,.018),length=hollow?.23:.13;
 m.add(Bus::Water,hollow?"hollow water bead":"water droplet",at,length,pan,level,0,f,[&](double t){
  phase+=f*(1.+slide*(1.-std::exp(-t/.025)))*DT;
  double v=sine(phase)*std::exp(-t/decay)*sm(t/.0013);
  double hit=body(i++==0?1.:0.)+contact(rng.noise())*.18*std::exp(-t/.004);
  return .66*v+.42*hit;
 });
}

inline void splash(Mix&m,double at,double duration,double level,double pan,double scale=1.,uint64_t seed=53,const char* name="water displaced",bool soft=false){
 Random rng(seed);
 double size=std::sqrt(scale),weight=rng.range(.80,1.19),slap=rng.range(.031,.064);
 Low mass(390./size),edge(4680),pulse(48);High dc(48);
 Band sheet(929./size,.86),cavity(284./size,.96),spray(1980.,1.16);
 Band hollow(141./size,2.23),swash(645.,1.83),lace(1570.,1.46);
 // A pressure front, a thinner folding sheet and a separate returning wash.
 // The rising side of the splash lasts longer when a foot enters gradually.
 m.add(Bus::Water,name,at,duration,pan,level*(soft?.44:.42),0,0,[&](double t){
  double u=t/duration;
  double pressure=sm(t/(soft?.049:.008))*std::exp(-t/(.103*size));
  double body=std::exp(-sq((t-slap)/(.058*size)));
  double fold=.72*std::exp(-sq((u-.104*weight)/.105))+.49*std::exp(-sq((u-.29)/.143));
  double wash=.41*std::exp(-sq((u-.41*weight)/.147))+.23*std::exp(-sq((u-.685)/.186));
  double a=rng.noise(),b=rng.unit()<.088?rng.noise()*3.27:0.;
  double lumps=clamp(.87+3.85*pulse(rng.noise()),.34,1.28);
  double deep=(mass(b)*2.08+.95*cavity(a)+hollow(b))*pressure;
  double slapSound=(.48*sheet(b)+.173*spray(a)+.104*edge(a))*(.26*body+fold);
  double tail=(.66*swash(b)+.14*lace(b))*wash;
  return dc((deep*.82+(slapSound+tail)*lumps)*envelope(t,duration,soft?.026:.003,.091));
 });
 Random grains(seed+8191);int count=int(120+130*scale);
 for(int j=0;j<count;++j){double u=std::pow(grains.unit(),1.69),t=at+.012+u*(duration-.035);double a=grains.range(.012,.046)*(1.-.55*u)*level;
  liquidCavity(m,t,(263.+1860.*std::pow(grains.unit(),1.62))/std::sqrt(scale),a,clamp(pan+grains.range(-.19,.19),-.9,.9),seed*977+j);
 }
}

inline void sip(Mix&m,double at,double duration,double level,double pan,bool calf,uint64_t seed=57){
 Random rng(seed);Band fluid(calf?453:207,1.29),tube(calf?952:512,2.87),mouth(1450,1.68);
 Low dark(2390),swirl(13.);High dc(77);
 int tick=0;double swirlPhase=rng.unit(),fill=calf?1.61:1.;
 m.add(Bus::Water,calf?"calf takes river water":"great trunk quietly fills",at,duration,pan,level,0,0,[&](double t){
  double u=t/duration;
  double e=envelope(t,duration,.076,.117),wobble=swirl(rng.noise());
  swirlPhase+=DT*((calf?6.7:4.8)-2.3*u+12.*wobble);
  double suction=.41+.59*sm(.56+.55*sine(swirlPhase));
  if((tick++&63)==0){
   fluid.set((207.+119.*u+36.*suction)*fill,1.85);
   tube.set((495.+321.*u+71.*suction)*fill,2.87);
  }
  double n=rng.noise(),g=rng.unit()<.095?3.14*rng.noise():0.;
  double throat=fluid(g)*1.63+tube(n)*1.01;
  double hiss=(mouth(n)*.24+.079*n)*rise(.39,.92,u);
  return e*(.71+.48*u)*dc(dark(throat+hiss))*suction;
 });
 Random g(seed+211);
 for(int j=0;j<17;++j){
  double u=(j+g.unit()*.78)/17.;
  double freq=fill*g.range(231.,513.)*(.81+.47*u);
  drop(m,at+.018+u*(duration-.068),freq,level*g.range(.069,.191),pan,seed*11+j,true);
 }

}

inline void jet(Mix&m,double at,double hit,double strength,bool calf,int side,uint64_t seed=59,double motion=1.){
 double pan=side>0?-.34:.34,target=-pan;
 flight(m,at,hit,pan,target,strength*.86,calf,seed,calf?"calf blows a water arc":"adult water arc crosses the ford");
 splash(m,hit,(calf?(side>0?1.03:1.47):(side>0?1.70:2.2))*motion,strength,target,calf?(side>0?.63:.98):(side>0?1.5:2.15),seed+23,calf?"water strikes a calf":"water strikes a sovereign");
 if(!calf){splash(m,hit+.13*motion,1.2*motion,strength*.25,target,1.05,seed+31,"water spills from wet regalia");}
}

inline void smallArc(Mix&m,double at,double releaseEnd,double hit,int side,double level,uint64_t seed){
 Random rng(seed);Band flow(690,.72);Low soften(2100);double duration=releaseEnd-at,pan=side>0?-.25:.25;
 m.add(Bus::Water,"a little continuing water arc",at,duration,pan,level*.42,0,0,[&](double t){double v=rng.unit()<.05?rng.noise()*2.9:0.;return soften(flow(v))*envelope(t,duration,.035,.07);});
 splash(m,hit,.46,level,0,.27,seed+1,"little play arc lands between the elephants",true);
}

inline void earthFoot(Mix&m,double at,double level,double pan,double weight,uint64_t seed=61){
 Random r(seed);Low ground(355),grit(2890),dirt(815);High dc(29);
 Band palm(r.range(161.,213.),1.14),rub(707,1.56),sand(1874,1.48);
 const double f=r.range(54.,69.)/std::sqrt(weight);
 double phase=0.,heel=r.range(.012,.026),spread=r.range(.83,1.16);
 Mode floor(f*2.12,.057,.25),bed(f*3.19,.031,.17);
 m.add(Bus::Animals,"toe lands and pad takes the weight",at,.51,pan,level,0,f,[&](double t){
  double load=sm(t/.004)*std::exp(-t/(.091*spread));
  double crush=std::exp(-sq((t-heel)/.018));
  double settle=std::exp(-sq((t-heel-.034)/.043));
  phase+=DT*f*(1.+.71*std::exp(-t/.029));
  double impulse=std::exp(-sq((t-.0047)/.0023))*DT/.004076;
  double w=r.noise(),n=r.unit()<.073?r.noise()*3.16:0.;
  double rumble=(.467*sine(phase)+.246*sine(phase*1.93)+.91*ground(n))*load;
  double impact=floor(impulse)+bed(impulse)+(.69*palm(w)+.41*dirt(n))*crush;
  double press=(.21*rub(n)+.091*grit(w)+.083*sand(w))*settle;
  return dc(rumble+impact+press);
 });
}

inline void hoof(Mix&m,double at,double level,double pan,uint64_t seed=63,const char* name="horse hoof on hard road"){
 Random rng(seed);Mode a(311,.022,.65),b(783,.013,.5),c(1535,.006,.25);Low tap(5600);int i=0;
 m.add(Bus::People,name,at,.18,pan,level,0,0,[&](double t){double pulse=i++==0?1.:0.;return .64*(a(pulse)+b(pulse)+c(pulse))+tap(rng.noise())*.15*std::exp(-t/.005);});
}

inline void tread(Mix&m,double at,double level,double pan,uint64_t seed=65){
 Random rng(seed);Low sole(470),grit(3600);High grain(850);Mode earth(132,.025,.22);int i=0;
 m.add(Bus::People,"a marching sandal",at,.23,pan,level,0,0,[&](double t){double n=rng.noise(),imp=i++==0?1.:0.;return sole(n)*1.25*envelope(t,.17,.003,.04)*std::exp(-t/.04)+grain(grit(n))*.22*std::exp(-t/.023)+earth(imp);});
}

inline void cloth(Mix&m,double at,double duration,double level,double pan,uint64_t seed=67,const char*name="fine cloth shifts"){
 Random rng(seed);Low fiber(2300),slow(25);High high(330);
 m.add(Bus::People,name,at,duration,pan,level,0,0,[&](double t){double n=rng.noise();return high(fiber(n))*(.13+.60*std::abs(slow(rng.noise())))*envelope(t,duration,.018,.05);});
}

inline void bird(Mix&m,double at,double level,double pan,double type,uint64_t seed=71){
 Random rng(seed);double phase=0;double duration=.15+.08*type;Low air(6100);
 m.add(Bus::World,"a distant swift",at,duration,pan,level,0,0,[&](double t){double u=t/duration,f=3400.+900.*std::sin(PI*u)+type*410.;phase+=f*DT;return envelope(t,duration,.025,.045)*(sine(phase)+.17*sine(2*phase))*.6+.014*air(rng.noise())*envelope(t,duration,.025,.045);});
}
}
