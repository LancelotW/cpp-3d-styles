#pragma once
#include "instruments.hpp"
#include "timeline.hpp"
#include "contacts.hpp"

namespace ford_audio {

// The small head of the drum is stopped with the heel of the hand. A
// fingertip on the edge excites more of the wood and less of the skin.
inline void sideDrum(Mix&m,double at,bool blue,bool rim,double level,uint64_t seed){
 Random r(seed);
 double f=(blue?206.:181.)*r.range(.972,1.036);
 double decay=r.range(.077,.115)*(rim?.48:1.);
 double tonePhase=0.,lift=r.range(.107,.247);
 double lag=r.range(.004,.009);
 Mode wood(f*2.39,.046,.39),ring(f*2.88,.033,.21),rimshot(f*4.14,.024,.18);
 Band edge(1740,1.3),thumb(432,1.43);Low palm(4160);High dc(72);
 m.add(Bus::Orchestra,rim?"rim of the small drum":"finger and small drum",
       at,.54,blue?.53:-.53,level,.24,f,[&](double t){
  tonePhase+=DT*f*(1.+lift*std::exp(-t/.017)+.031*sm(t/.029));
  double impulse=std::exp(-sq((t-.00145)/.0006))*DT/.001064;
  double body=(.63*sine(tonePhase)+.28*sine(1.541*tonePhase))
             *std::exp(-t/decay)*sm(t/.0014);
  double frame=wood(impulse)+ring(impulse)+rimshot(impulse);
  double w=r.noise(),n=r.noise(),tip=std::exp(-t/(rim?.008:.011));
  double skin=(.54*edge(w)+.47*palm(n))*tip+.57*thumb(n)*std::exp(-sq((t-lag)/.011));
  return dc((rim?.26:.92)*body+(rim?1.:.39)*frame+skin*(rim?1.21:.88));
 });
}

inline void returningDrum(Mix&m){
 // First heard in the intervals between the long calls. The two skins
 // answer one another from opposite sides of the river.
 uint64_t seed=40000;
 for(auto time:{8.897,9.231,9.94,10.25,10.86,11.025,13.059,13.75,14.297,14.466,
                15.184,15.561,15.996,16.354,17.181,17.563,18.016,18.792,19.136}){
  bool blue=(time>11.12&&time<14.62)||time>16.7;
  bool rim=seed%3!=1;
  sideDrum(m,time,blue,rim,rim?.106:.153,seed++);
 }
 for(double t:{19.889,20.268,20.661,21.441,21.816,22.208,22.815,23.103,23.445,
               24.157,24.356,24.619,25.337,25.577,25.868,26.101,26.227}){
  bool blue=t>23.99&&t<25.53;
  bool rim=seed%3!=2;
  sideDrum(m,t,blue,rim,(rim?.134:.196)*(t<22.69?.79:1.),seed++);
 }
}

// Write a new performance in the time of the nearer leading foot. The
// forefeet close the gap from 638 to 458 ms, then begin to labour. The
// little drum splits the final steps, pushing past the actual animals.
inline std::array<double,17> strides(){
 std::array<double,17> beat{26.403};
 int n=1;
 for(auto& c:adultContacts){
  if(c.at<47.||c.at>=59.||std::string(c.pad).find("Fore")==std::string::npos)continue;
  bool heardBlue=(c.at>=49.25&&c.at<51.125)||(c.at>=53.75&&c.at<56.25);
  if((std::string(c.court)=="blue")!=heardBlue)continue;
  if(n>=int(beat.size())){
   std::fprintf(stderr,"More lead-foot beats than the score has notes\n");std::abort();
  }
  beat[n++]=releaseTime(c.at);
 }
 if(n!=int(beat.size())||std::abs(beat.back()-releaseTime(58.82))>.0001){
  std::fprintf(stderr,"Check the front-foot contacts against this cut\n");std::abort();
 }
 return beat;
}
inline void advance(Mix&m){
 const auto beat=strides();
 const double root[]={73.42,110.,73.42,110.,73.42,77.78,116.54,77.78,
                      116.54,77.78,82.41,92.50,98.,110.,116.54,110.,73.42};
 std::vector<BowNote> pulse;
 const int notes[]={50,57,54,57,52,51,58,55,58,53,52,54,55,57,58,61,64};
 for(int i=0;i<17;++i){
  double at=beat[i],length=i==16?.32:beat[i+1]-at;
  bool blue=(i>=5&&i<10)||(i>10&&i%2==1);
  uint64_t seed=40100+10*i;
  // The two hands of the drummer are independent of the downbeat.
  bool heavy=i%2==0||i==5||i==15;
  if(heavy){
   double level=.403+.077*(i>=10)+.032*(i>=14);
   kettle(m,at,root[i],level,blue?.34:-.34,.76,seed,Bus::Orchestra);
  }else sideDrum(m,at,blue,false,.231,seed);
  if(i<16){
   sideDrum(m,at+length*(i<5?.651:.519),!blue,true,.126+.0031*i,seed+1);
   if(i==4||i==9||i>=12)
    sideDrum(m,at+length*.761,blue,false,.128+.0045*i,seed+2);
   if(i>=13)sideDrum(m,at+length*.246,!blue,true,.131+.004*i,seed+3);
  }
  pulse.push_back({at,length*(i==16?1.08:.63),double(notes[i]),.84+.011*i,false});
 }
 stringSection(m,pulse,.129,-.27,1,40300);
 // A last racing double stroke hangs in the air at the denied cadence.
 sideDrum(m,beat.back()+.083,true,false,.217,40311);
}

inline void desperate(Mix&m){
 uint64_t seed=40400;
 for(double t:{92.086,92.273,92.462,92.848,93.046,93.238,93.657,93.834,93.998,
               94.286,94.383,94.498,94.599,94.711,94.815}){
  bool blue=seed%2,rim=seed%3!=0;
  sideDrum(m,t,blue,rim,rim?.137:.198,seed++);
 }
}

inline void playRhythm(Mix&m){
 // In the game and the final dance, the smaller drum remembers the
 // fingers between the beats. Give the big water arcs their own rests.
 uint64_t seed=40500;
 for(double t:{74.25,75.75,78.47,82.07,99.66,101.17,102.67,107.72,109.22,
               126.03,127.53,129.03,130.53,132.03}){
  bool dance=t>125.,blue=seed%2;
  double pressure=dance?.126:.088;
  sideDrum(m,t+.248,blue,true,pressure*.67,seed++);
  sideDrum(m,t+.493,!blue,false,pressure,seed++);
  if(t<132.){
   sideDrum(m,t+1.238,!blue,true,pressure*.81,seed++);
   if(dance)sideDrum(m,t+1.006,blue,true,pressure*.54,seed++);
  }
 }
}
}
