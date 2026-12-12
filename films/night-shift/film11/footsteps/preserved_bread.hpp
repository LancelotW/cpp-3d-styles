#pragma once
#include "preserved_audio.hpp"

namespace cues{
constexpr double torque=2.20,separate=2.28,tug=2.64,clear=3.03,out=4.65;
constexpr double peelIn=31.90,scrape=32.75,scrapeEnd=34.12,jolt=34.15,flour=34.27,lift=34.68;
constexpr double boom=39.50,ripples=43.25,fly=44.81,wine=67.65,sherd=69.28,grit=69.46,gritEnd=70.33;
constexpr double cupSlide=81.61,flameOut=82.05,obscured=83.40,opticalReflection=90.;
constexpr double shoeSqueak=96.80,silence=118.,name=123.45,memory=128.40;
}

// Porous material is made of finite ruptures and grain contacts, not a noise
// track with a gain envelope. The same grain family becomes flour, then ash.
struct Texture{
 Mix&m;uint64_t serial=11000;explicit Texture(Mix&mix):m(mix){}
 void fibre(double at,double len,double level,double pan,Bus bus,bool wet=false,double send=.16,uint64_t chosen=0){
  Random hand(chosen?chosen:serial++);Low top(wet?1250.:2450.),smoothTop(wet?1650.:3800.),bottom(wet?90.:170.),pressure(13.);Band skin(wet?430.:1100.,.60);double rupture=0,drift=0;
  m.source(m.at(at),m.at(len),pan,level,bus,send,[&](double actual){
   double t=m.nominal(actual),n=hand.noise();
   double event=hand.unit()<.00032?hand.noise():0;rupture=.91*rupture+event*.14;
   drift=pressure(hand.noise());double grain=smoothTop(top(n))-.87*bottom(n);
   double tension=.41+.32*sq(sin(pi*t/len))+2.8*std::abs(drift);
   return window(t,len,wet?.010:.025,wet?.065:.08)*(grain+.19*skin(n)+.12*rupture)*tension;
  });
 }
 void grains(double at,double len,double level,double pan,Bus bus,uint64_t seed,double coarseness=1.,double send=.12){
  Random schedule(seed);int count=int(14+len*55/coarseness);
  for(int j=0;j<count;j++){
   double position=schedule.unit();double time=at+len*std::pow(position,1.23),duration=schedule.between(.0026,.010)*coarseness;
   double strength=level*.30*schedule.between(.18,1.)*std::pow(1.-position,.42);
   Random grain(seed*1009+j*17);Low filter(schedule.between(1500.,4100.)/sqrt(coarseness)),bottom(380./coarseness);Band scratch(schedule.between(1100.,2900.)/sqrt(coarseness),.58);
   m.source(m.at(time),m.at(duration),pan+schedule.between(-.16,.16),strength,bus,send,[&](double actual){double t=m.nominal(actual);double x=grain.noise()*exp(-t/(duration*.19));return (filter(x)-.72*bottom(x)+.19*scratch(x))*smooth(t/.00018)*smooth((duration-t)/.0007);});
  }
 }
 void wood(double at,double level,double pan,bool dull=false){
  Random hand(serial++);Low edge(dull?1900.:4700.);Mode low(103.,.043,.38),rib(231.,.028,.27),rim(489.,.013,.14),split(1207.,.007,.065);
  m.source(m.at(at),m.at(.25),pan,level,Bus::Close,.26,[&](double actual){double t=m.nominal(actual);return (low()+rib()+rim()+split()+.23*edge(hand.noise())*exp(-t/.004))*smooth(t/.00065)*smooth((.25-t)/.017);});
 }
 void clay(double at,double level,double pan,bool broken=false){
  Random hand(serial++);vector<Mode>modes;const double f[]={173,431,1837,2791,3697,4933,6271,7837,9173};for(int j=0;j<9;j++)modes.emplace_back(f[j]*hand.between(.91,1.07),(broken?.008:.012)/(1+.21*j),j<2?.09:.047,hand.between(-pi,pi));Low edge(7600.),low(420.);
  m.source(m.at(at),m.at(.20),pan,level,Bus::Close,.29,[&](double actual){double t=m.nominal(actual),x=0;for(auto&v:modes)x+=v();double n=hand.noise();double fracture=edge(n)-.8*low(n);return (x+.61*fracture*exp(-t/(broken?.0038:.0024)))*smooth(t/.00025)*smooth((.20-t)/.019);});
 }
 void linen(double at,double len,double level,double pan,Bus bus=Bus::Close){
  Random hand(serial++);Low top(1900.),bottom(90.);Band weave(540.,.8);double grip=0;
  m.source(m.at(at),m.at(len),pan,level,bus,bus==Bus::Close?.17:0,[&](double actual){double t=m.nominal(actual);double event=hand.unit()<.0012?hand.noise():0;grip=.994*grip+event*.24;double x=top(hand.noise());return window(t,len,.11,.20)*(.26+.74*sq(sin(pi*t/len)))*(x-.85*bottom(x)+.23*weave(grip));});
 }
 void room(double at,double len,uint64_t seed){
  // A courtyard heard through thick masonry. It is below the small hand
  // sounds, and keeps their pauses distinct from the final true silence.
  for(int side=0;side<2;side++){
   Random air(seed+side*173);Low edge(310.),wall(610.),bass(39.),movement(1.8);
   m.source(m.at(at),m.at(len),side?-.54:.43,.00068,Bus::Close,.06,[&](double actual){double t=m.nominal(actual),n=air.noise();double v=wall(edge(n))-.83*bass(n);return v*window(t,len,.14,.19)*(.42+.16*sq(sin(t*.61+side)) +1.3*std::abs(movement(n)));});
  }
 }
 void fire(double at,double len,double level,uint64_t seed){
  Random hand(seed);Low low(630.),roof(1150.),floor(57.),breath(8.);Band chamber(173.,.7);double motion=0;
  m.source(m.at(at),m.at(len),-.17,level,Bus::Close,.19,[&](double actual){double t=m.nominal(actual),n=hand.noise();motion=breath(n);double x=roof(low(n))-.86*floor(n);double flicker=.28+.32*sq(sin(t*1.29+.3))+.22*sq(sin(t*4.91))+min(.18,5*std::abs(motion));return window(t,len,.55,.72)*(x+.13*chamber(n))*flicker;});
  Random events(seed+0x1111);for(double t=.2;t<len-.25;t+=events.between(.39,1.19))grains(at+t,.06,level*events.between(.9,2.4),-.15,Bus::Close,events.bits(),1.4,.15);
 }
 void crust(double at,double level,uint64_t seed){
  Random hand(seed);int breaks=5+int(hand.unit()*7);
  for(int j=0;j<breaks;j++){
   double when=at+hand.between(0.,.052),factor=hand.between(.73,1.28);Mode a(1687.*factor,.0028,.13),b(2731.*factor,.0018,.08),c(4397.*factor,.0012,.05);Low edge(4700.);
   m.source(m.at(when),m.at(.027),hand.between(-.10,.14),level*hand.between(.4,1.),Bus::Close,.16,[&](double actual){double t=m.nominal(actual);return (a()+b()+c()+.24*edge(hand.noise())*exp(-t/.0012))*smooth(t/.00011)*smooth((.027-t)/.004);});
  }
 }
 void wine(){
  Random hand(0x110c1a7);Low liquid(920.),bottom(88.),motion(18.);Band cup(313.,.60);
  m.source(m.at(cues::wine),m.at(.83),.28,.012,Bus::Close,.19,[&](double actual){double t=m.nominal(actual),n=hand.noise();double x=liquid(n)-.82*bottom(n),flow=.38+.62*sq(sin(pi*t/.83));return window(t,.83,.026,.24)*flow*(x+.16*cup(n))*(.6+3*std::abs(motion(n)));});
  grains(cues::wine+.12,.40,.0039,.26,Bus::Close,0x110cab,1.25,.13);
 }
 void peel(){
  constexpr double len=cues::scrapeEnd-cues::scrape;
  Random hand(0x1100e);Low rubbing(1180.),bottom(83.),load(19.);Band brick(538.,.82),wood(183.,.68);double friction=0;
  m.source(m.at(cues::scrape),m.at(len),-.08,.022,Bus::Close,.25,[&](double actual){
   double t=m.nominal(actual),n=hand.noise(),slip=load(n);
   double effort=.27+.40*sq(sin(t*8.4+.3))+.16*sq(sin(t*21.7));
   // Grain sticks under the flat edge, then lets go. The slow coarse
   // contacts carry its weight; the powder is only the uppermost surface.
   friction=.86*friction+(hand.unit()<.006?hand.between(-.7,.7):0.);
   double x=.53*(rubbing(n)-.82*bottom(n))+.58*brick(friction)+.76*wood(friction);
   return window(t,len,.031,.083)*effort*(.69+4.2*std::abs(slip))*x;
  });
 }
};

inline Track stampGesture(){
 // A compact little world, constructed once. Both appearances contain the
 // same wet separation, small second tug and falling flour, at identical
 // relative times. The recalled gesture is a memory, not a historical record.
 constexpr double length=2.06;Track out(samples(length));
 auto put=[&](double at,double len,double amount,uint64_t seed,bool wet){
  Random hand(seed),pockets(seed+419);Low top(wet?710.:1720.),smoothTop(wet?1080.:2600.),bottom(wet?125.:330.),pressure(31.);Band surface(wet?330.:970.,.58);
  Mode yielding(137.,.008,wet?.16:0.),skin(274.,.004,wet?.045:0.),bronze(1843.,.018,.0065),rim(3371.,.009,.0027);
  int first=samples(at),count=samples(len);
  vector<double>contact(count);int releases=wet?29:13;
  for(int k=0;k<releases;k++){
   double position=k==0?.005:pockets.between(.010,len-.022),f=pockets.between(wet?310.:810.,wet?1700.:3100.),life=pockets.between(.0013,.0036),strength=pockets.between(.07,.26)*(k==0?1.2:1.);
   int begin=samples(position),n=samples(life*5.0);Random grain(pockets.bits());Low edge(f),bass(90.);Band contactBody(f*.53,.49);
   for(int j=0;j<n&&begin+j<count;j++){
    double t=j*dt,z=grain.noise();
    contact[begin+j]+=strength*(edge(z)-.8*bass(z)+.33*contactBody(z))*exp(-t/life)*smooth(t/.00022);
   }
  }
  for(int j=0;j<count&&first+j<int(out.size());j++){
   double t=j*dt,n=hand.noise(),movement=.12+.19*sq(sin(t*43.7+.3))+.14*sq(sin(t*97.4))+2.1*std::abs(pressure(n));
   double dry=.31*(smoothTop(top(n))-.88*bottom(n))+.09*surface(n);
   // The soft body yields back under the release. Its single damped
   // movement gives the dry tear a material body without a liquid chirp.
   double body=yielding()+skin()+bronze()+rim();
   double x=(dry*movement+.8*contact[j]+body)*window(t,len,.0028,.041)*amount;
   out[first+j].add(x*.96,x*1.04);
  }
 };
 put(0,.25,.037,0x11ce1e2,true);
 put(.36,.18,.023,0x11ce1e3,true);
 put(.75,.13,.006,0x11ce1e4,false);
 Random schedule(0x11f10a);for(int k=0;k<68;k++){
  double at=.78+std::pow(schedule.unit(),1.28)*.91,len=schedule.between(.0027,.0071),amount=schedule.between(.00008,.00052);Random dust(schedule.bits());Low top(schedule.between(1800,4100)),bottom(450.);int first=samples(at),count=samples(len);
  double pan=schedule.between(-.23,.23);for(int j=0;j<count&&first+j<int(out.size());j++){double t=j*dt,n=dust.noise()*exp(-t/(len*.20)),x=(top(n)-.78*bottom(n))*amount*smooth(t/.00018)*smooth((len-t)/.0006);out[first+j].add(x*(1-pan*.4),x*(1+pan*.4));}
 }
 // Only two very small reflections, retained in the recalled gesture.
 Track dry=out;for(int i=0;i<int(out.size());i++){
  if(i>=761)out[i].add(dry[i-761].r*.073,dry[i-761].l*.056);
  if(i>=1387)out[i].add(dry[i-1387].l*.033,dry[i-1387].r*.039);
 }
 return out;
}

inline void bread(Mix&m){
 Texture f(m);
 f.linen(.06,.82,.0012,-.20);f.fibre(.64,.29,.0017,.05,Bus::Close,true);
 f.fibre(cues::torque,.14,.011,.03,Bus::Close,true,.10,0x1100a);
 f.room(0.,7.,0x110001);f.room(40.,7.,0x110002);
 Track gesture=stampGesture();m.place(gesture,m.at(cues::separate),2.51,Bus::Memory);m.place(gesture,m.at(cues::memory),2.51*.66,Bus::Memory);
 f.linen(5.12,.49,.00075,-.42);
 f.fire(15.,9.,.0025,0x1100b);
 f.crust(17.12,.0041,0x110c001);f.crust(17.81,.0019,0x110c002);f.crust(18.54,.0047,0x110c003);
 f.crust(19.43,.0027,0x110c004);f.crust(20.86,.0051,0x110c005);f.crust(22.66,.0034,0x110c006);
 f.fire(31.,6.75,.0021,0x1100d);f.linen(cues::peelIn,.49,.0020,-.33);
 f.peel();
 f.wood(cues::jolt,.044,.02,false);f.grains(cues::flour,1.07,.0074,.03,Bus::Close,0x11f10a,.83,.20);
 f.fibre(cues::lift,.30,.0061,.08,Bus::Close,true,.16);f.linen(35.10,.75,.0016,.11);
 // Small tremors are heard in wood and crockery, never as electronic ripples.
 f.fibre(cues::ripples,.62,.0019,.16,Bus::Close,true,.16);
 f.wood(66.26,.018,-.06,true);f.fibre(66.63,.61,.007,.11,Bus::Close,true);
 f.wine();f.clay(cues::sherd,.115,-.43,true);f.grains(cues::grit,cues::gritEnd-cues::grit,.012,-.28,Bus::Close,0x110a5a,2.2,.22);
 f.fibre(cues::cupSlide,.39,.027,.28,Bus::Close,false,.24,0x110b1a5);f.clay(cues::cupSlide+.20,.016,.30,false);
 f.fibre(cues::flameOut,.13,.014,-.14,Bus::Close,true,.10,0x110b1a6);
 // Flour's grain family comes back, slowed and darkened, as settling ash.
 f.grains(cues::obscured,2.42,.013,-.02,Bus::Close,0x11f10a,1.72,.15);
 f.grains(85.60,2.95,.0067,.10,Bus::Close,0x11f10a,2.10,.09);
 f.grains(88.20,1.44,.0026,-.08,Bus::Close,0x11f10a,2.65,.04);
}
