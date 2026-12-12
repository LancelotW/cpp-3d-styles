#pragma once
#include "instruments.hpp"

enum class Instrument{Bow,Flute,Wood};
struct Note{double at,key,length,velocity,pan;Instrument instrument;const char*phrase;};
struct Score{
 std::vector<Note>notes;
 void b(double t,double key,double length,double v=.48,const char*phrase="bow support",double pan=-.19){notes.push_back({t,key,length,v,pan,Instrument::Bow,phrase});}
 void f(double t,double key,double length,double v=.47,const char*phrase="wind",double pan=.16){notes.push_back({t,key,length,v,pan,Instrument::Flute,phrase});}
 void w(double t,double key,double v=.42,const char*phrase="wood",double pan=.02){notes.push_back({t,key,0,v,pan,Instrument::Wood,phrase});}
};

// One five-note seed: C, B-flat, G ... A, D. Descent, a real absence, then
// an unexpected rise. Life discovers its retrograde: D, A ... G, B-flat, C.
// The major sixth E enters the later harmony without changing G into a major
// key. The two shapes coexist at the living mother and calf, then the seed is
// small enough to fit in a single hand at the end.
inline Score composition(){
 Score s;
 constexpr int seed[]{60,58,55,57,62};
 constexpr int life[]{62,57,55,58,60};

 // An unhurried first descent. Leave the end of the glide empty so the
 // single G in the eye insert can come from a great distance.
 s.b(.34,31,5.81,.224,"under the fin",-.145);
 s.b(.81,38,4.59,.176,"under the fin",.17);
 s.b(1.10,48,3.48,.55,"seed / first descent");
 s.b(4.96,46,2.83,.484,"seed / first descent");
 s.b(8.49,43,2.28,.44,"seed / first descent");
 s.b(18.08,31,6.13,.244,"eclipse ground");
 s.b(18.23,45,2.49,.453,"seed / first rise");
 s.b(21.26,50,3.91,.525,"seed / first rise");
 s.b(21.85,58,2.44,.182,"edge of light",.207);

 // The same shape an octave lower. The fourth and fifth pitches are
 // carried through the current by the medusa and out of hearing.
 s.b(29.71,39,5.39,.205,"descending gulf",.137);
 s.b(30.25,36,2.99,.508,"seed / deep descent");
 s.b(33.69,34,2.544,.469,"seed / deep descent");
 s.b(37.36,31,2.61,.459,"seed / deep descent");
 s.f(43.32,57,1.78,.288,"seed / last light",-.096);
 s.b(46.22,43,2.63,.239,"last light ground");
 s.f(46.93,62,2.28,.261,"seed / last light",.189);

 // The body meets the seabed alone. A visitor tests the water in long
 // arcs. A few individual articulations belong to those who arrive.
 s.b(62.4,48,2.29,.348,"first guest");
 s.w(65.71,50,.267,"first articulation",-.217);
 s.w(68.33,45,.317,"first articulation",.061);
 s.f(69.58,55,2.25,.318,"watchful");
 s.b(71.29,46,1.46,.288,"watchful");
 s.w(77.26,55,.307,"after the close passage",-.12);

 // D, A, G ... B-flat, C. The first reversal grows out of small feeding
 // movements in the cleft. It hesitates before the whole body is seen.
 const double firstLife[]{79.42,80.69,82.21,83.10,84.50};
 for(int i=0;i<5;i++)s.w(firstLife[i],life[i],.307+.018*i,"life / first retrograde",-.21+.09*i);
 s.w(83.81,50,.191,"life / root",-.24);
 s.w(86.16,64,.309,"the sixth opens");
 s.b(80.10,43,3.51,.321,"life ground");
 s.b(84.39,50,2.10,.267,"life ground",.136);

 // Let the former ground come forward while the visitor's phrase moves
 // between instruments. All three stop to hear the two near arches land.
 s.b(87.12,43,4.08,.383,"months ground");
 s.b(91.74,48,2.82,.339,"months ground");
 s.f(87.95,62,1.53,.355,"life / months");
 s.f(89.61,57,1.31,.332,"life / months");
 s.w(91.39,55,.359,"life / months",-.211);
 s.w(92.38,58,.331,"life / months",-.061);
 s.w(93.61,60,.346,"life / months",.054);

 // The lens enters the space left by the fallen bone. Low fingers on
 // the strings open into one connected breath, then leave the red tips
 // of the colony to a single high string.
 s.b(99.07,43,3.48,.343,"vault ground");
 s.w(99.83,50,.335,"life / inside the ribs",-.225);
 s.w(101.38,57,.328,"life / inside the ribs",.006);
 s.w(102.15,62,.302,"life / inside the ribs",.139);
 s.b(103.51,52,3.98,.311,"vault ground",-.148);
 s.f(103.97,55,1.56,.326,"life / vault");
 s.f(105.73,58,1.14,.369,"life / vault");
 s.f(106.96,60,1.79,.393,"life / vault");
 s.w(108.57,64,.273,"first red",-.05);

 const double bloomAt[]{110.30,112.04,114.82,116.99,119.06};
 for(int i=0;i<5;i++)s.w(bloomAt[i],life[i]+12,.324-.014*i,"life / bloom",-.113+.052*i);
 s.b(110.79,43,3.86,.271,"bloom ground");
 s.w(112.11,55,.228,"bloom / lower reply",-.241);
 s.b(114.87,50,2.61,.287,"bloom ground");
 s.f(111.07,60,2.61,.375,"seed / inside the colony");
 s.f(115.01,58,2.36,.312,"seed / inside the colony");

 // In the macro shot, the old pitch and bow gesture are recognisable
 // again. A harmonic answers the glint. The current stops, then returns
 // with the two pitches which had to wait for the eye to close.
 s.b(120.52,43,5.37,.219,"the eye remembered",-.10);
 s.w(120.58,67,.233,"first flecks",.149);
 s.w(123.02,74,.224,"last flecks",.049);
 s.w(124.82,69,.191,"last flecks",-.10);
 s.f(128.19,57,1.50,.369,"seed / current returns");
 s.f(129.79,62,1.83,.413,"seed / current returns");
 s.w(128.51,55,.268,"after stillness",-.177);
 s.w(130.47,64,.306,"after stillness",.158);

 // The shrimp tests the ground twice. Save the silence between the
 // poised tail and the recoil, then let the small feet come to rest.
 s.w(132.43,62,.276,"life / drift",-.113);
 s.w(134.67,55,.318,"life / drift",.049);
 s.b(132.79,48,3.54,.279,"drift ground");
 s.w(136.72,64,.249,"life / drift",.104);
 s.w(139.83,62,.317,"life / drift",-.068);

 // A place with several lives going on at once. Let the foreground
 // string move, then hand its line to the wind on the way back out.
 s.b(141.09,43,3.15,.362,"parish ground");
 s.b(144.67,48,2.77,.332,"parish ground");
 s.b(147.81,52,2.73,.313,"parish ground");
 const double weaveAt[]{141.12,142.15,143.69,144.76,145.51,146.91,148.18,149.21,150.35};
 const int weaveKey[]{67,70,74,72,69,67,64,69,74};
 for(int i=0;i<9;i++)s.w(weaveAt[i],weaveKey[i],.347+.047*sin(i*1.28),"parish / upper line",-.212+.046*i);
 s.w(142.44,50,.214,"parish / roots",-.249);
 s.w(146.07,55,.267,"parish / roots",-.193);
 s.w(149.58,57,.213,"parish / roots",-.171);
 const double parishAt[]{144.18,145.72,146.98,147.97,149.18};
 const double parishLen[]{1.31,1.03,.846,1.061,1.34};
 for(int i=0;i<5;i++)s.f(parishAt[i],life[i],parishLen[i],.371+.04*wave(i*.277),"life / parish",.175);
 s.b(151.13,62,3.59,.374,"city / bowed harmonic",-.144);
 s.b(155.23,60,2.73,.352,"city / bowed harmonic",-.144);
 s.b(157.91,55,1.81,.269,"city / bowed harmonic",-.144);
 s.f(151.81,69,1.88,.361,"city / rise",.125);
 s.w(151.48,55,.357,"city / falling light",-.17);
 s.w(153.61,62,.377,"city / falling light",.071);
 s.w(154.13,74,.393,"city / rise",.143);
 s.w(155.43,58,.345,"city / falling light",-.093);
 s.w(157.08,57,.318,"city / falling light",.037);

 // The living wing opens over us in the clear. A little later a second
 // whale is revealed by a faster gesture high in the same register.
 const double motherAt[]{162.09,164.42,166.76,170.22,172.67};
 const double motherLen[]{1.97,1.76,1.67,1.71,1.29};
 for(int i=0;i<5;i++)s.f(motherAt[i],seed[i],motherLen[i],i==4?.402:.379,"seed / living water",.134);
 s.b(161.77,55,4.63,.329,"living water / open ground",-.177);
 s.b(166.41,52,1.81,.297,"living water / open ground",-.144);
 s.b(170.49,60,2.92,.307,"living water / open ground",-.156);
 s.w(163.01,55,.249,"living water / inner wood",-.124);
 s.w(165.18,62,.281,"living water / inner wood",.042);
 const double childAt[]{169.34,170.22,171.37,172.33,173.13};
 for(int i=0;i<5;i++)s.w(childAt[i],life[i]+12,.305+.017*i,"life / the calf",-.117+.059*i);
 s.w(176.51,62,.298,"after the two breaths",-.064);

 // The seed closes in one hand. The last water remains.
 const double codaAt[]{178.23,179.03,179.81,181.17,181.99};
 for(int i=0;i<5;i++)s.w(codaAt[i],seed[i]+12,.32-.017*i,"seed / a handful of light",-.094+.041*i);
 s.b(178.43,52,2.28,.251,"last light",.133);
 s.w(178.49,48,.223,"last ground",-.199);
 s.w(182.24,55,.182,"last ground",-.11);
 return s;
}

struct Players{
 Mix&m;
 explicit Players(Mix&mix):m(mix){}
 void bow(const Note&n,uint64_t seed){
  BowedString string(seed);double length=n.length;
  Random gesture(seed+0x15b07);
  double lead=gesture.between(.24,.56),lift=gesture.between(.53,.91);
  double weight=gesture.between(.60,1.31),turn=gesture.between(.47,.73);
  double settle=gesture.between(-.102,.049),release=gesture.between(-.079,.022);
  double pull=gesture.between(.004,.022),centre=gesture.unit();
  Low mute(gesture.between(1690.,3220.)),body(804.);
  m.source(m.at(n.at),m.at(length),n.pan,.065*pow(n.velocity,.90),Bus::Bow,.774,[&](double actual){
   double t=m.nominal(actual),u=t/length;
   double e=window(t,length,std::min(lead,length*.251),std::min(lift,length*.312));
   e*=.575+.425*sin(PI*pow(u,weight));
   e*=1.-.167*exp(-sq((u-turn)/.095));
   double hand=settle*exp(-t/.272)+release*rise(.75,1.,u);
   hand+=pull*wave(.91*t+centre);
   if(n.at>120.4&&n.at<120.6){
    e*=1.-.297*rise(2.91,3.39,t)*(1.-rise(3.87,4.23,t));
    e*=1.-.416*rise(4.01,5.25,t);
   }
   double playing=string.tick(pitch(n.key+hand),e,n.velocity);
   double warm=.167*playing+.664*mute(playing)+.22*body(playing);
   return warm*smooth((length-t)/.02);
  });
 }
 void wood(const Note&n,uint64_t seed){
  PluckedGut string(n.key,n.velocity,seed);double length=5.4*pow(220./pitch(n.key),.36);
  m.source(m.at(n.at),m.at(length),n.pan,.19*pow(n.velocity,.95),Bus::Wood,.945,[&](double actual){double t=m.nominal(actual);return string.tick(t)*smooth((length-t)/.045);});
 }
 void flute(const std::vector<const Note*>&notes,uint64_t seed){
  WoodenFlute pipe(seed);Low fingers(48.),strength(7.5);fingers.y=pitch(notes.front()->key);strength.y=notes.front()->velocity;
  double start=notes.front()->at,length=notes.back()->at+notes.back()->length-start;int current=0;
  m.source(m.at(start),m.at(length),notes.front()->pan,.12,Bus::Flute,.765,[&](double actual){
   double t=m.nominal(actual),absolute=start+t;while(current+1<int(notes.size())&&absolute>=notes[current+1]->at)current++;
   double v=strength(notes[current]->velocity),e=window(t,length,std::min(.216,length*.246),std::min(.48,length*.32))*(.552+.448*sin(PI*pow(t/length,.83)));
   // A light tongue and a finite finger crossing give connected notes their
   // own touch without cutting the player's breath into a row of samples.
   for(int k=std::max(1,current);k<std::min(int(notes.size()),current+2);k++){double d=absolute-notes[k]->at;if(std::abs(d)<.112)e*=1-(.24+.19*wave(k*.317))*exp(-sq((d+.021)/.041));}
   return pipe.tick(fingers(pitch(notes[current]->key)),e,v)*v*smooth((length-t)/.024);
  });
 }
};
inline void score(Mix&m,const Score&s){
 Players players(m);uint64_t seed=1500001;std::vector<const Note*>winds;
 for(const auto&n:s.notes){if(n.instrument==Instrument::Bow)players.bow(n,seed++);else if(n.instrument==Instrument::Wood)players.wood(n,seed++);else winds.push_back(&n);}
 std::sort(winds.begin(),winds.end(),[](auto*a,auto*b){return a->at<b->at;});std::vector<const Note*>phrase;
 for(const Note*n:winds){if(!phrase.empty()){auto*last=phrase.back();if(n->at-last->at-last->length>.38||std::string(n->phrase)!=last->phrase){players.flute(phrase,seed++);phrase.clear();}}phrase.push_back(n);}
 if(!phrase.empty())players.flute(phrase,seed++);
}
inline void printScore(const Score&s){
 std::puts("time_seconds,instrument,midi,nominal_hz,source_length_seconds,velocity,pan,phrase");
 for(const auto&n:s.notes)std::printf("%.6f,%s,%.3f,%.9f,%.6f,%.6f,%.6f,%s\n",n.at,n.instrument==Instrument::Bow?"bow":n.instrument==Instrument::Flute?"flute":"wood",n.key,pitch(n.key),n.instrument==Instrument::Wood?5.4*pow(220./pitch(n.key),.36):n.length,n.velocity,n.pan,n.phrase);
}
