#pragma once
#include "animals.hpp"
#include "materials.hpp"
#include "contacts.hpp"
#include "source_foley.hpp"
#include "acting.hpp"
#include "load.hpp"
namespace ford_audio {

inline double footDistance(double t,bool blue){
 if(t<3.06)return 0.;
 if(t<7.)return .012*rise(3.06,5.7,t);
 if(t<16.)return blue?.023:.14;
 if(t<25.)return blue?.094:.021;
 if(t<29.625)return blue?.027:.100;
 if(t<35.)return blue?.098:.024;
 if(t<46.)return .038;
 if(t<49.25)return blue?.075:.235;
 if(t<51.125)return blue?.240:.090;
 if(t<53.75)return blue?.106:.218;
 if(t<56.25)return blue?.192:.112;
 if(t<61.)return .178;
 return .125;
}

inline void feet(Mix&m){
 int index=0;
 for(const auto&c:adultContacts){
  const double at=c.at,bed=c.bed,stride=c.stride;const std::string court=c.court,pad=c.pad;
  bool blue=court=="blue";double pan=blue?.39:-.39;pan+=pad.find("far")!=std::string::npos?(blue?-.04:.04):0.;
  double level=footDistance(at,blue),motion=std::sqrt(clamp(stride/160.,.012,1.5));
  if(level<=0){++index;continue;}
  level*=motion;
  if(at>59. && pad.find("Rear")!=std::string::npos)level*=.77;
  if(bed>0.){
   bool lead=std::abs(at-48.2)<.001||std::abs(at-50.)<.001;
   bool last=std::abs(at-93.5)<.002;
   double water=level*(lead?2.41:last?.61:1.31);
   sourceSplash(m,at,lead?.92:last?1.24:.64,water,pan,lead?1.07:last?.66:.61,5100+index,"elephant pad meets the ford",true);
   sourceEarthFoot(m,at,level*(last?.31:lead?1.32:.94),pan,1.3,6100+index);
   if(at>51.125&&at<58.35&&pad=="nearFore"){
    SourceEvent e(m,at);
    if(e)harness(m,e.at+.046,pan,level*.76,6200+index,false);
   }
  }else sourceEarthFoot(m,at,level*(at>45.?1.38:1.16),pan,1.6,5100+index);
  if(at>7.&&at<60.8&&stride>15.){
   Random r(7100+index);sourceMetal(m,at+r.range(.04,.12),r.range(560.,910.),level*.13,pan,true,8100+index);
   if(pad=="nearFore")sourceMetal(m,at+.22,r.range(850.,1370.),level*.077,pan,true,9100+index);
  }
  ++index;
 }
 std::fprintf(stderr,"read %d original adult contacts from embedded contact source\n",index);
}

inline void openingHorse(Mix&m){
 // The named bay's six exact contacts, from the original remaining-distance
 // gait (160.79 cm stride, final phase .082, four supported feet). The camera
 // rises from those feet; background horses must not double these contacts.
 for(auto n:std::initializer_list<Note>{{7.485180927353,1,0,.093},{7.851938368396,1,3,.055},{8.229336546615,1,1,.061},{8.599524341404,1,2,.078},{8.980539213042,1,0,.087},{9.354362162527,1,3,.053}}){
  SourceEvent e(m,n.t);if(!e)continue;
  hoof(m,e.at,n.a,-.48+(int(n.p)%2?.035:0.),25000+int(n.t*1000),"the bay horse plants a hoof");
  if(n.p==0)metal(m,e.at+.038,713,.010,-.46,true,26000+int(n.t*1000));
 }
}
inline void armies(Mix&m){
 Random r(12001);
 // A few actual near bodies supply the scale of the many. They never march
 // in perfectly quantised unison and there is no looped crowd-noise bed.
 for(int side=0;side<2;++side){
  double beginning=side?16.:7.,ending=side?41.5:40.2,pan=side?.65:-.65;
  for(int person=0;person<5;++person){
   double pace=r.range(.594,.682),offset=r.range(0,.45);
   for(double t=beginning+offset;t<ending;t+=pace){
    double close=side?(t<25?.72:t<35?.36:.15):(t<16?1.:t<25?.19:t<35?.38:.15);
    double a=r.range(.035,.058)*close/(1.+.35*person);double p=pan+r.range(-.14,.14);
    sourceTread(m,t+r.range(-.013,.013),a,p,uint64_t(t*10000)+person*19);
    if(r.unit()<.42)sourceMetal(m,t+r.range(.07,.19),r.range(480.,1700.),a*r.range(.21,.45),p,r.unit()<.58,uint64_t(t*10001)+person*31);
   }
  }
  for(int horse=0;horse<2;++horse){
   double start=beginning+r.range(.2,1.2),stop=std::min(ending,beginning+8.6);
   for(double t=start;t<stop;t+=r.range(.76,.84)){
    double a=side?.039:.065,p=pan+r.range(-.08,.08);
    sourceHoof(m,t,a,p,uint64_t(t*1111));sourceHoof(m,t+.137,a*.62,p,uint64_t(t*1111)+1);sourceHoof(m,t+.438,a*.79,p,uint64_t(t*1111)+2);sourceHoof(m,t+.587,a*.53,p,uint64_t(t*1111)+3);
   }
  }
  for(double t=beginning+.38;t<beginning+8.5;t+=r.range(1.3,2.6))sourceCloth(m,t,r.range(.37,.81),side?.025:.039,pan,uint64_t(t*2000),"a heavy ceremonial banner passes");
 }
 // Personal fittings: a gold chain and a tiny creak of burdened joinery.
 for(auto n:std::initializer_list<Note>{{25.72,.4,780,.032},{27.89,.4,1050,.021},{30.36,.4,970,.027},{32.74,.4,1310,.019}})
  sourceMetal(m,n.t,n.p,n.a,n.t<29.625?-.32:.34,true,uint64_t(n.t*100));
 sourceCloth(m,26.25,.52,.025,-.23,12300,"a king tightens his hand on the seat");
 sourceCloth(m,30.87,.61,.023,.22,12301,"a royal sleeve and heavy chain shift");
 // The signals themselves are the movement of an arm, a bright loose fitting.
 sourceCloth(m,42.20,.42,.022,-.30,12302);sourceMetal(m,42.26,1090,.009,-.31,true,12303);
 sourceCloth(m,44.00,.44,.020,.31,12304);sourceMetal(m,44.07,1220,.009,.32,true,12305);
}

inline void youngFeet(Mix&m){
 int count=0,heard=0;
 for(const auto&c:calfContacts){
  const double at=c.at,stride=c.stride,lift=c.lift;const std::string court=c.court;
  ++count;if(lift<3.)continue;bool blue=court=="blue";
  double level=.017+.039*std::sqrt(clamp(stride/70.,0.,1.4)),pan=blue?.26:-.26;
  // Do not crowd the two water attacks with little feet underneath them.
  level*=1.-.65*gate(at,121.70,122.72,.12);level*=1.-.65*gate(at,126.35,127.60,.12);
  sourceSplash(m,at,.33,level,pan,.20,17000+count,"a calf pad touches the river",true);
  sourceEarthFoot(m,at,level*.22,pan,.55,18000+count);++heard;
 }
 std::fprintf(stderr,"read %d original calf contacts; %d with at least 3 cm lift are audible\n",count,heard);
}

inline void recognition(Mix&m){
 // The last wave continues after both immense bodies stop. Regalia arrives
 // later than the feet, just as the drawing does.
 rush(m);
 Random r(13002);
 for(int side=0;side<2;++side){double at=side?60.2:59.0,pan=side?.31:-.31;
  sourceCloth(m,at+.06,.63,.058,pan,13003+side,"a sovereign loses balance");
  for(int j=0;j<6;++j)sourceMetal(m,at+.08+r.range(0,.38),r.range(450,1420),r.range(.014,.035),pan,j%3!=0,13100+side*10+j);
  sourceWood(m,at+.21,side?203:232,.059,pan,13200+side,Bus::People);
 }
 sourceExhale(m,61.82,1.29,.119,-.29,13300);sourceExhale(m,63.14,.97,.103,.27,13301);
 sourceCloth(m,67.65,.54,.032,-.28,13400,"the red king recovers his dignity");
 sourceCloth(m,68.91,.43,.028,.28,13401,"the blue king recovers his dignity");
 sourceCloth(m,70.27,.39,.034,-.29,13402,"a command from one thin arm");
 // The two new acted commands replace the old undifferentiated shout here.
 royalBreath(m,releaseTime(70.418),.322,.124,-.25,13403,"the driver hesitates");
 sourcePat(m,71.55,.168,-.20,13404);sourcePat(m,71.98,.134,-.20,13405);
 sourceHideContact(m,72.566,.431,.089,-.23,13407);
 sourceHideContact(m,72.897,.572,.099,.25,13408);
 sourceExhale(m,73.43,.76,.055,.22,13409);
 sourceCloth(m,73.10,.30,.013,.21,13406,"the other driver takes his hand away");
 // The lifted cut shows only the approach to the ear flap at 77.61.
 sourceHideContact(m,77.18,.47,.107,-.27,13500,true);
 sourceHideContact(m,80.69,.81,.114,.27,13501,true);sourceFly(m,81.06,.83,.061,.27,false,13502);
 sourceExhale(m,84.78,.88,.084,-.25,13503);
 sourceMurmur(m,86.20,false,false,2.72,.48,13504);
 sourceMurmur(m,90.00,true,false,2.44,.46,13505);
 sourceHideContact(m,88.02,.40,.019,.28,13506,true);sourceHideContact(m,91.31,.36,.019,-.28,13507,true);
 sourceExhale(m,94.61,.77,.027,.23,13508);
 sourceHideContact(m,97.55,.44,.148,0,13600);
 sourceExhale(m,96.75,.72,.073,-.17,13606);
 sourceExhale(m,99.83,1.37,.059,.13,13607);
 sourceHideContact(m,98.26,.34,.030,-.04,13601);sourceHideContact(m,99.20,.60,.029,.04,13602);
 sourceHideContact(m,100.47,.39,.024,-.02,13603);sourceHideContact(m,102.53,.51,.022,.03,13604);
 sourceDrop(m,102.00,493,.108,0,13605,true);
}

inline void childhood(Mix&m){
 sourceMurmur(m,109.32,false,true,1.61,.49,14000);sourceMurmur(m,112.28,true,true,1.62,.47,14001);
 sourceHideContact(m,116.83,1.20,.026,0,14002);sourceExhale(m,118.83,.62,.044,-.27,14003,true);
 sourceSip(m,120.16,.92,.205,-.30,true,14004);sourceJet(m,121.75,122.29,.53,true,1,14005);
 sourceExhale(m,122.59,.44,.067,.29,14006,true);
 sourceSip(m,124.85,.92,.255,.30,true,14007);sourceJet(m,126.40,127.03,.71,true,-1,14008);
 sourceExhale(m,127.43,.59,.073,-.27,14009,true);
 sourceHideContact(m,132.35,.57,.043,0,14100);sourceHideContact(m,133.93,.61,.031,.08,14101);
 sourceHideContact(m,135.31,.52,.033,-.08,14102);sourceHideContact(m,137.30,.50,.030,.04,14103);
 sourceHideContact(m,139.20,.49,.032,-.05,14104);
 sourceExhale(m,137.96,.75,.042,.16,14105,true);sourceExhale(m,140.53,.91,.045,-.23,14106,false);
}

inline void play(Mix&m){
 // The actual sword and shield, then the private choice of the elephant.
 sourceMetal(m,141.54,663,.035,-.40,false,15000);sourceMetal(m,142.375,719,.032,.40,false,15001);
 sourceCloth(m,144.50,.41,.035,-.29,15002,"simultaneous royal command left");
 sourceCloth(m,144.50,.43,.033,.29,15003,"simultaneous royal command right");
 sourceMetal(m,144.54,927,.019,-.31,true,15004);sourceMetal(m,144.56,1110,.019,.31,true,15005);
 sourceSip(m,146.25,1.14,.221,-.30,false,15006);
 sourceJet(m,151.25,152.08,.78,false,1,15007);
 sourceCloth(m,152.14,.77,.042,.27,15008,"wet silk collapses against the blue king");
 sourceMetal(m,152.30,580,.025,.29,true,15009);sourceMetal(m,153.34,717,.016,.29,true,15010);
 sourceSip(m,156.03,1.31,.260,.30,false,15011);
 sourceJet(m,162.50,163.38,.94,false,-1,15012);
 sourceCloth(m,163.45,.83,.046,-.28,15013,"wet silk collapses against the red king");
 sourceMetal(m,163.40,1260,.022,-.31,true,15014);sourceMetal(m,164.01,591,.019,-.29,true,15015);
 sourceDrop(m,155.037,852,.039,.33,15016);
 sourceDrop(m,156.265,576,.065,.29,15017,true);
 // The jet, failed commands and shield live together in hornDrench.
 Random r(15103); for(int j=0;j<23;++j){double at=r.range(175.86,179.48),p=r.range(-.79,.79);sourceMetal(m,at,r.range(420.,1560.),r.range(.008,.026),p,false,15200+j);sourceCloth(m,at+.06,r.range(.21,.49),r.range(.007,.017),p,15300+j,"arms are lowered in the ranks");}
 // The close-up is so quiet that a damp fingertip can own the screen.
 sourceDrop(m,182.70,920,.043,-.21,15400,false);
 sourceDrop(m,183.89,523,.046,.25,15405,true);
 sourceCloth(m,186.88,.37,.012,-.22,15401,"the red king slowly raises a finger");
 sourceHideContact(m,187.09,.112,.096,-.20,15402);
 sourceDrop(m,187.28,1275,.022,-.19,15406,false);
 sourceDrop(m,188.30,1120,.038,-.14,15407,false);
 sourceCloth(m,188.30,.16,.038,-.20,15403,"a fingertip flicks one drop");
 sourceDrop(m,189.00,1040,.067,.25,15404,false);
 sourceDrop(m,189.039,617,.039,.27,15408,true);
 sourceSplash(m,190.65,.86,.234,-.58,.58,15500,"the herald puts his feet in the river");
}

inline void riverPlace(Mix&m){
 // Quiet patches of the same shallow water at the beginning and end.
 shallows(m,.05,3.78,.092,37500);shallows(m,34.82,64.33,.087,37501);
 shallows(m,68.91,73.40,.053,37502);shallows(m,94.77,99.03,.088,37503);
 shallows(m,111.57,125.59,.062,37504);shallows(m,133.54,140.66,.063,37505);
 sourceDrop(m,4.19,1180,.011,-.16,16000,false);
 sourceFly(m,5.25,.71,.034,-.11,true,16001);
 sourceCloth(m,5.29,.16,.012,-.08,16002,"the freed stalk gives once");
 sourceBird(m,6.21,.009,.48,.3,16003);
 for(auto n:std::initializer_list<Note>{{34.62,.3,.8,.009},{37.10,.3,.1,.007},{78.45,.3,.5,.006},{107.39,.3,.2,.010},{108.02,.3,.4,.008},{115.96,.3,.3,.009},{133.13,.3,.6,.007},{136.92,.3,.3,.008},{194.07,.3,.4,.009},{197.18,.3,.1,.010},{201.48,.3,.3,.007}})
  sourceBird(m,n.t,n.a,n.t<100?-.56:.56,n.p,uint64_t(n.t*100));
 Random r(16100);
 for(int j=0;j<12;++j){double t=191.45+r.range(0,8.8),p=r.range(-.77,.77);sourceSplash(m,t,r.range(.29,.51),r.range(.018,.039),p,.22,16101+j,"a soldier puts bare feet in the ford");}
 sourceSmallArc(m,195.62,196.27,196.33,-1,.062,16200);
 sourceSmallArc(m,197.14,197.63,197.83,1,.056,16202);
 // The young greeting in the reflection at 200.65 remains silent.
 sourceDrop(m,203.11,1060,.006,.19,16300,false);
 sourceFly(m,204.20,.47,.028,.11,true,16301);
 sourceHideContact(m,204.67,.08,.019,.11,16302);
 sourceDrop(m,207.70,870,.006,-.17,16303,false);
}

inline void world(Mix&m){feet(m);youngFeet(m);openingHorse(m);armies(m);recognition(m);childhood(m);play(m);riverPlace(m);royalPerformance(m);hornDrench(m);}
}
