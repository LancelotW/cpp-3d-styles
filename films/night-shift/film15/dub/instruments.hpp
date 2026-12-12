#pragma once
#include "dsp.hpp"

struct FractionalLine{
 std::array<double,4096>data{};int at=0;
 double read(double delay)const{double p=at-delay;while(p<0)p+=data.size();int i=int(p);double f=p-i;return data[i]*(1-f)+data[(i+1)%data.size()]*f;}
 void put(double x){data[at]=x;if(++at==int(data.size()))at=0;}
};

// A moving bow drives two returning waves meeting at the bow point. The
// friction is strongest at sticking and weakens with relative sliding speed.
// Body radiation is separate from the string, and is never an animal voice.
struct Dispersion{double z=0;double operator()(double x){constexpr double a=-.58;double y=a*x+z;z=x-a*y;return y;}};
struct BowedString{
 FractionalLine bridge,neck;Random hand;Dispersion bend1,bend2;
 Low bridgeLoss{7400.},neckLoss{12500.},rosin{2700.},rosinLow{950.},wander{2.1},speed{9.},pressure{5.4},colour{7900.},dc{24.};
 std::array<Band,17>bodyModes={Band(96.,2.1),Band(181.,6.4),Band(247.,7.1),Band(318.,5.7),Band(402.,7.2),Band(489.,8.1),Band(584.,6.4),Band(692.,9.5),Band(827.,8.1),Band(1003.,9.2),Band(1217.,7.1),Band(1473.,8.6),Band(1759.,6.7),Band(2137.,5.9),Band(2693.,5.1),Band(3389.,4.6),Band(4297.,4.1)};
 double seconds=0,gesturePhase;int variant;
 explicit BowedString(uint64_t seed,int testVariant=1):hand(seed),gesturePhase(TAU*hand.unit()),variant(testVariant){}
 double tick(double f,double envelope,double intensity=.5){
  double n=hand.noise(),rough=wander(n);
  double vibrato=(.0048+.0060*intensity)*sin(TAU*(4.63+.18*intensity)*seconds+gesturePhase)*rise(.38,1.4,seconds);
  double frequency=f*(1+vibrato+.052*rough),period=SR/frequency-8.97;
  double beta=.164+.006*sin(seconds*1.17);
  double back=-.994*bridgeLoss(bend2(bend1(bridge.read(std::max(2.,period*beta)))));
  double front=-.997*neckLoss(neck.read(std::max(2.,period*(1-beta))));
  double motion=(.075+.10*intensity)*(variant?sqrt(envelope):envelope)*(.93+.07*sin(seconds*1.9+gesturePhase)+1.8*speed(n));
  double relative=motion-back-front;
  double contact=4.1+1.5*intensity+18*pressure(n);
  double friction=std::min(1.,1./pow(.76+std::abs(relative)*contact,4));
  double drive=relative*friction+.00012*envelope*hand.noise();
  bridge.put(clamp(front+drive,-2.,2.));neck.put(clamp(back+drive,-2.,2.));
  double body=variant?back:back+.45*front,radiated=.085*body;
  constexpr double weight[]={.50,.71,.95,.64,.49,.83,.63,.55,.43,.52,.39,.29,.23,.21,.13,.08,.05};
  for(int i=0;i<17;i++)radiated+=weight[i]*bodyModes[i](body);
  double hair=.061*(rosin(n)-.83*rosinLow(n))*envelope*(.24+.76*exp(-seconds/.18));
  double x=colour(radiated+hair);x-=dc(x);seconds+=DT;
  return x*(variant?pow(envelope,1.15):sqrt(envelope));
 }
};

// The air reaches the lip before a clear pitch forms. As the player draws
// back, the open bore outlives the uneven pressure of the jet. Colour,
// attack, vibrato and the turn down at release belong to each breath.
struct WoodenFlute{
 FractionalLine bore;
 Random hand;
 Low reflection{5600.},jetLow{3400.},airLow{315.},wander{3.1},pressure{9.},radiation{5300.},dc{27.};
 Band lip{1428.,1.27},bottle{602.,1.25};
 double phase=0,seconds=0,speed,delay,colour,lilt,offset,stress;
 explicit WoodenFlute(uint64_t seed):hand(seed){
  speed=hand.between(4.12,5.23);delay=hand.between(.41,.79);
  colour=hand.between(.77,1.16);lilt=hand.unit();offset=hand.between(-.002,.002);
  stress=hand.between(.70,1.13);
 }
 double tick(double f,double envelope,double intensity){
  double random=hand.noise(),rough=wander(random);
  double body=rise(delay,delay+.72,seconds);
  double vib=wave(speed*seconds+.115*wave(.59*seconds+lilt)+lilt);
  double drift=stress*(.0041*body*vib+.00145*wave(.84*seconds+lilt)+.076*rough);
  double frequency=f*(1.+offset+drift-.011*exp(-seconds/.062)-.005*sq(1-envelope));
  double period=SR/frequency-.93;phase+=frequency*DT;
  double air=clamp(.87+.114*wave(.51*seconds+lilt)+.059*body*vib+1.41*pressure(random),.52,1.14);
  double flux=air*envelope,edge=.17*exp(-seconds/.089);
  double open=colour*(.10+(.17+.25*intensity)*sq(flux)+edge);
  double ex=wave(phase)+open*wave(2*phase+.09+.04*flux)+
        (.043+.122*sq(flux))*wave(3*phase+.227)+.052*flux*wave(4*phase+.18);
  double hiss=jetLow(random)-airLow(random);
  double airTone=.44*hiss+.38*lip(hiss)+.38*bottle(hiss);
  double warm=rise(.024,.21,seconds);
  double jet=flux*((.66+.34*warm)*ex+airTone*(.231+.92*edge+.103*(1-warm)));
  double returning=reflection(bore.read(std::max(2.,period)));
  bore.put(.933*returning+.067*jet);
  double x=radiation(.49*jet+.51*returning);x-=dc(x);seconds+=DT;
  return .317*x;
 }
};

// A pluck starts with a fingertip brushing the wound string. Tension
// relaxes as the finger rolls off. The two planes of vibration have
// different losses, so both timbre and pitch settle after the attack.
// The bridge then drives the same finite wooden box on every pitch.
struct PluckedGut{
 Random hand;
 std::vector<Mode>partials,board;
 std::array<Band,12>body={Band(111.,4.1),Band(159.,6.7),Band(217.,3.9),Band(292.,5.1),
  Band(331.,7.3),Band(452.,5.3),Band(598.,6.8),Band(797.,7.1),Band(953.,4.9),
  Band(1402.,6.2),Band(1804.,5.6),Band(2460.,7.7)};
 Low felt{3760.},damp{5116.},thumb{692.},dc{47.};
 Band winding{986.,.93},fibre{1553.,1.42};
 FractionalLine line;
 double roll,stroke,brightness,pull;
 PluckedGut(double key,double v,uint64_t seed):hand(seed){
  double f=pitch(key)*hand.between(.9987,1.0013);
  double place=hand.between(.146,.309),split=hand.between(.0015,.0046);
  double t60=hand.between(4.94,6.31)*pow(210./f,.22);
  double b=hand.between(.000068,.000188);
  roll=hand.between(.012,.025);
  stroke=hand.between(.152,.266)+.186*v;
  brightness=hand.between(.94,1.19)*(.76+v);
  pull=hand.between(.004,.009)*(.56+v);
  for(int n=1;n<=29;n++){
   double hz=n*f*sqrt((1.+b*n*n)/(1.+b));if(hz>10500)break;
   double shape=sin(PI*n*place)/sin(PI*place);
   double size=.312*shape*pow(n,-1.128)*exp(-.067*(n-1)/brightness);
   double life=t60/6.908/(1.+.061*sq(n-1)+.306*(n-1));
   double phase=.49*PI+hand.between(-.18,.18)*sqrt(n);
   partials.emplace_back(hz,life*hand.between(.79,1.06),.82*size,phase);
   if(n<8)partials.emplace_back(hz*(1.-split),life*hand.between(1.06,1.34),.326*size,phase-.45*n);
  }
  for(double hz:{111.,159.,217.,292.,331.,452.,598.,797.,953.,1402.}){
   double share=1./(1.+sq((hz-f)/(.67*f)));
   double level=hand.between(.016,.062)*(.27+.73*share);
   board.emplace_back(hz,hand.between(.028,.090),level,hand.between(-PI,PI));
  }
 }
 double tick(double t){
  double raw=hand.noise(),brush=felt(raw)-thumb(raw);
  double q=t-roll;
  double scrape=stroke*(.35*brush+.46*winding(brush)+.39*fibre(brush));
  double finger=scrape*(.49*exp(-sq((q+.008)/.011))+exp(-sq((q-.001)/.0037)));
  double force=0,touch=0;
  if(q>=0.){
   for(auto &m:partials)force+=m();
   for(auto &m:board)touch+=m();
   // Vary the propagation time of the very first returning waves.
   line.put(force);
   force=line.read(2.+SR*pull*.034*exp(-q/.034))*smooth(q/.0038);
   touch*=smooth(q/.0032);
  }
  double bridge=force+finger+touch;
  double box=0;
  constexpr double weight[]{.52,.68,.417,.49,.38,.403,.388,.421,.358,.359,.29,.143};
  for(int i=0;i<12;i++)box+=weight[i]*body[i](bridge);
  double x=damp(.504*bridge+.691*box+.53*touch+.37*finger);
  return (x-.62*dc(x))*smooth(t/.003);
 }
};
