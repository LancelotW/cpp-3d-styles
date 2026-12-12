#pragma once
#include "instruments.hpp"
#include "timeline.hpp"
#include "rhythm.hpp"
namespace ford_audio {
struct Note {double t,d,p,a=1.;};
inline void bowedLine(Mix&m,std::initializer_list<Note> notes,double level,double pan,int colour,uint64_t seed){
 std::vector<BowNote> phrase;for(const auto&n:notes)phrase.push_back({n.t,n.d,n.p,n.a});stringSection(m,phrase,level,pan,colour,seed);
}
inline void reedLine(Mix&m,std::initializer_list<Note> notes,double level,double pan,bool low,uint64_t seed){
 for(const auto&n:notes)reed(m,n.t,n.d,n.p,level*n.a,pan,low,seed++);
}
inline void fluteLine(Mix&m,std::initializer_list<Note> notes,double level,double pan,uint64_t seed){
 for(const auto&n:notes)flute(m,n.t,n.d,n.p,level*n.a,pan,seed++);
}
inline void pluckedLine(Mix&m,std::initializer_list<Note> notes,double level,double pan,uint64_t seed){
 for(const auto&n:notes)pluck(m,n.t,n.d,n.p,level*n.a,pan,true,seed++);
}

// Public brass has three separately breathed players. Its melodic identity
// survives the change from a square, commanding march to a compound dance.
inline void copperLine(Mix&m,std::initializer_list<Note> notes,double level,double pan,uint64_t seed,double force=.86){
 for(const auto&n:notes){
  const double detune[3]={-.065,.018,.079},delay[3]={0.,.011,.020},weight[3]={.48,.31,.21};
  for(int k=0;k<3;++k)horn(m,n.t+delay[k],std::max(.15,n.d-delay[k]),n.p+detune[k],level*n.a*weight[k],pan+(k-1)*.065,force-.025*k,seed++,Bus::Orchestra);
 }
}
inline void copperSupport(Mix&m,double t,double d,std::initializer_list<double> pitches,double level,double pan,uint64_t seed){
 int k=0;
 for(double p:pitches){
  horn(m,t+.009*k,d-.009*k,p+.023*(k-1),level/std::sqrt(double(pitches.size())),pan+.065*(k-1),.66,seed+k,Bus::Orchestra);
  ++k;
 }
}
inline void articulatedLine(Mix&m,std::initializer_list<Note> notes,double level,double pan,int colour,uint64_t seed){
 std::vector<BowNote> phrase;for(const auto&n:notes)phrase.push_back({n.t,n.d,n.p,n.a,false});stringSection(m,phrase,level,pan,colour,seed);
}

inline void procession(Mix&m){
 // Three quick looks: a hoof, a skin, a bell. Their sounds introduce the
 // moving bodies before the public tune; the drums have actual weight.
 bowedLine(m,{{3.62,.87,38,.81},{4.57,.47,45,.59}},.112,-.28,0,21000);
 bowedLine(m,{{5.09,.87,39,.81},{6.03,.68,46,.57}},.112,.20,0,21010);
 kettle(m,3.61,73.42,.30,-.53,.98,21020);
 kettle(m,4.53,110,.24,-.48,.82,21021);
 // Hero drummer 32: exact painted contacts from naqqara.hpp. The big and
 // small skins alternate every half-cycle; frame 413 is his light answer.
 for(auto n:std::initializer_list<Note>{{16.125,1,77.78,.64},{16.4375,1,116.54,.31},{16.75,1,77.78,.43},{17.0625,1,116.54,.26},{413./24.,1,116.54,.18},{17.375,1,77.78,.49},{17.6875,1,116.54,.29},{18.0,1,77.78,.57},{18.3125,1,116.54,.27},{18.625,1,77.78,.40}})
  kettle(m,releaseTime(n.t),n.p,n.a,n.p<100?.45:.49,n.p<100?.87:.63,uint64_t(n.t*10000));

 // Red's four-note call is played again with shorter breaths, never sped up.
 for(auto n:std::initializer_list<Note>{{6.96,.34,62,1.},{7.36,.27,62,.83},{7.70,.37,69,.94},{8.14,.59,66,.91}})
  horn(m,n.t,n.d,n.p,.191*n.a,-.64,.91,uint64_t(n.t*10000));
 bowedLine(m,{{6.96,1.37,38,.76},{8.43,1.10,42,.70},{9.61,1.40,40,.71}},.121,-.25,0,21040);
 reedLine(m,{{8.87,.52,52,.70},{9.58,.44,53,.55},{10.18,.79,50,.76}},.097,-.25,true,21050);
 for(auto n:std::initializer_list<Note>{{7.03,1,73.42,.69},{8.49,1,98,.52},{9.58,1,73.42,.83},{10.43,1,110,.43}})
  kettle(m,n.t,n.p,.65*n.a,-.53,.91,uint64_t(n.t*10000));

 // Blue's answer keeps the semitone disagreement, with more space between
 // horn attacks than the cutting rhythm might tempt us to allow.
 for(auto n:std::initializer_list<Note>{{11.47,.44,63,.81},{12.02,.42,70,.91},{12.59,.82,67,.98}})
  horn(m,n.t,n.d,n.p,.151*n.a,.59,.80,uint64_t(n.t*10000));
 bowedLine(m,{{11.19,1.18,39,.84},{12.45,.91,46,.62},{13.45,1.01,43,.72}},.119,.20,0,21100);
 reedLine(m,{{11.24,.55,58,.53},{13.60,.65,53,.75}},.087,.29,true,21110);
 for(auto n:std::initializer_list<Note>{{11.18,1,77.78,.83},{12.31,1,103.82,.48},{13.36,1,77.78,.72},{14.12,1,116.54,.35}})
  kettle(m,n.t,n.p,.65*n.a,.54,.96,uint64_t(n.t*10000));

 // Both kings believe in this. The rising arpeggios have no apologetic
 // softness: each portrait carries the public theme in its own tonal court.
 copperLine(m,{{14.70,.38,62,.80},{15.13,.28,62,.70},{15.46,.50,69,.91},{16.02,.53,66,.83}},.141,-.36,33000,.80);
 bowedLine(m,{{14.69,.58,50,.81},{15.31,.58,54,.84},{15.93,.67,57,.89}},.128,-.29,1,33010);
 pluckedLine(m,{{14.71,1.64,38,.86},{15.74,1.17,45,.65}},.300,.12,33020);
 copperLine(m,{{16.75,.40,63,.83},{17.20,.28,63,.73},{17.54,.55,70,.93},{18.17,1.01,67,.89}},.144,.36,33030,.81);
 bowedLine(m,{{16.77,.68,51,.84},{17.52,.69,55,.86},{18.28,1.02,58,.91}},.128,.27,1,33040);
 pluckedLine(m,{{16.79,1.91,39,.84},{18.01,1.27,46,.65}},.299,-.12,33050);
 kettle(m,14.71,73.42,.40,-.32,.94,33060);kettle(m,16.79,77.78,.41,.33,.96,33061);

 // The country opens beneath a widening orchestra. The true command peaks
 // are the actors' hands: 23.750 red, 24.931818 blue. Brass is the public
 // continuation of the wordless cries, not a replacement for the actors.
 bowedLine(m,{{19.43,1.46,38,.83},{20.96,1.39,43,.84},{22.43,.94,45,.91},{23.44,1.18,45,.93},{24.70,1.58,46,.96}},.151,-.27,0,33100);
 bowedLine(m,{{19.57,1.38,54,.75},{21.02,1.32,55,.78},{22.42,1.19,57,.84},{23.69,1.10,61,.89},{24.88,1.37,62,.91}},.119,.20,1,33110);
 bowedLine(m,{{19.71,1.32,62,.72},{21.10,1.29,66,.77},{22.46,1.10,67,.83},{23.64,1.15,69,.91},{24.88,1.34,70,.93}},.102,-.12,2,33120);
 copperLine(m,{{19.52,.54,62,.68},{20.16,.35,62,.61},{20.62,.79,69,.78},{21.51,.74,66,.71}},.120,-.13,33130,.77);
 copperSupport(m,21.98,1.21,{43,55,62},.089,.18,33150);
 kettle(m,19.46,73.42,.50,-.34,1.08,33160);kettle(m,21.05,110,.33,-.29,.88,33161);
 kettle(m,22.45,77.78,.47,.35,1.00,33162);
 horn(m,releaseTime(42.20),.49,69,.166,-.48,.94,33170);
 horn(m,releaseTime(44.00),.53,70,.166,.48,.94,33171);
 copperSupport(m,23.750,.61,{50,54,62},.124,-.20,33180);
 copperSupport(m,releaseTime(44.00),.66,{51,55,63},.126,.20,33190);
 kettle(m,23.750,73.42,.57,-.31,.93,33200,Bus::Orchestra);
 kettle(m,releaseTime(44.00),77.78,.58,.31,.93,33201,Bus::Orchestra);
 articulatedLine(m,{{25.52,.27,50,.72},{25.88,.28,57,.80}},.124,-.22,1,33210);
 copperLine(m,{{25.53,.31,69,.80},{25.92,.37,70,.87}},.123,0,33220,.90);

 returningDrum(m);
 advance(m);
 // The opening fanfare is now played against the shortening footsteps.
 // First it comes over the red shoulder, then across from the blue one.
 auto b=strides();
 copperLine(m,{{b[0],.227,62,.96},{b[0]+.274,.178,62,.78},{b[1],.547,69,1.04},
               {b[2],.49,66,.97},{b[3],.442,64,.88},{b[4],.433,62,.89}},
               .213,-.37,33300,.986);
 copperLine(m,{{b[5],.242,63,.97},{b[5]+.28,.172,63,.81},{b[6],.449,70,1.06},
               {b[7],.46,67,.98},{b[8],.392,65,.92},{b[9],.36,63,.98}},
               .219,.37,33330,.992);
 copperLine(m,{{b[10],.35,64,.91},{b[11],.336,66,.94},{b[12],.377,67,.99},
               {b[13],.196,69,1.04},{b[13]+.239,.21,70,.93},{b[14],.201,73,.97},
               {b[14]+.25,.222,76,.97},{b[15],.85,69,1.07}},
               .208,-.13,33360,.986);
 // Two lower, answering bells supply a rising fifth and a last dissonance.
 horn(m,b[11],.386,54,.097,.49,.87,33391,Bus::Orchestra);
 horn(m,b[12],.363,55,.103,-.49,.91,33392,Bus::Orchestra);
 horn(m,b[13],.428,57,.131,.47,.94,33393,Bus::Orchestra);
 horn(m,b[14],.431,61,.124,-.43,.96,33394,Bus::Orchestra);
 bowedLine(m,{{b[0],1.07,38,.90},{b[2],1.16,45,.85},{b[4],1.02,39,.92},
               {b[6],.98,46,.89},{b[8],.98,40,.92},{b[10],.85,42,.98},
               {b[12],.87,43,1.01},{b[14],1.34,45,1.04}},.155,.23,0,33410);
 bowedLine(m,{{b[1],1.18,66,.67},{b[3],1.083,64,.65},{b[5],1.02,67,.73},
               {b[7],.92,65,.70},{b[9],.91,67,.78},{b[11],.87,70,.84},
               {b[13],.86,73,.89},{b[15],.99,76,.88}},.102,.17,2,33420);
 copperSupport(m,b[0],1.10,{50,57},.074,.23,33430);
 copperSupport(m,b[5],1.05,{51,58},.081,-.24,33440);
 copperSupport(m,b[15],1.12,{45,61,67},.107,.24,33450);

}

inline void recognitionScore(Mix&m){
 // The full orchestra is physically cut at 34.958. Commands then face an
 // unscored animal world. No reassuring chord tells the viewer how to feel.
 // Only after the knot and bead do the march's intervals acquire tenderness.
 bowedLine(m,{{64.16,1.22,50,.61},{65.46,1.27,57,.56},{66.82,.84,54,.54},{67.75,.85,52,.49}},.097,-.21,1,34000);
 fluteLine(m,{{67.18,1.32,74,.38}},.067,.29,34010);
 pluckedLine(m,{{66.18,2.05,50,.56},{67.44,1.08,57,.42},{73.43,1.53,50,.57}},.238,.12,34020);
 bowedLine(m,{{66.26,2.29,38,.41},{73.43,1.77,54,.49}},.086,-.28,0,34030);
}

inline void children(Mix&m){
 playRhythm(m);
 // Little upper strings answer, each doubled with a quieter second finger.
 pluckedLine(m,{{74.738,.57,62,.58},{75.057,.34,66,.44},{75.539,.56,69,.64},
                 {78.852,.57,67,.62},{79.139,.47,71,.45},{79.700,.58,74,.54},
                 {82.571,.58,66,.62},{83.325,.61,62,.57}},.163,-.38,34291);
 // D-D-A-F# belongs to the two pompous courts, but the calves knew its
 // generous version first. A dancing compound pulse replaces the square tread.
 fluteLine(m,{{74.34,.40,74,.70},{74.86,.22,74,.57},{75.16,.52,81,.75},{75.78,.38,78,.71},{76.26,.28,76,.64},{76.67,.56,74,.72},{78.55,.39,76,.62},{79.06,.31,78,.68},{79.49,.48,81,.74},{80.10,.49,79,.68},{82.10,.44,78,.73},{82.65,.40,76,.67},{83.17,.78,74,.73}},.119,.27,34100);
 pluckedLine(m,{{74.25,1.35,50,.73},{75.00,1.10,57,.54},{75.75,1.30,54,.63},{76.50,.88,57,.51},{78.47,1.18,55,.66},{79.22,.98,62,.51},{80.00,1.14,57,.62},{82.07,1.34,50,.74},{82.82,1.08,57,.54},{83.57,1.10,54,.61}},.297,-.22,34130);
 bowedLine(m,{{74.43,1.51,54,.45},{76.02,1.31,57,.46},{78.57,2.02,55,.46},{82.16,1.83,54,.52}},.084,-.11,1,34150);
 for(auto n:std::initializer_list<Note>{{74.25,1,146.832,.43},{75.00,1,220,.28},{75.75,1,146.832,.38},{76.50,1,220,.28},{77.458333,1,146.832,.53},{78.47,1,196,.34},{79.22,1,293.665,.25},{80.00,1,220,.31},{80.738182,1,146.832,.62},{82.07,1,146.832,.44},{82.82,1,220,.28},{83.57,1,146.832,.36}})
  kettle(m,n.t,n.p,.47*n.a,n.p<200?-.30:.28,.42,uint64_t(n.t*10000),Bus::Orchestra);
 wood(m,75.49,483,.042,-.30,34180);wood(m,79.75,617,.037,.29,34181);wood(m,83.30,483,.039,-.29,34182);

 // A real melody, allowed to sing through the remembered summer. It will
 // become the united dance, not disappear as a one-scene piece of wallpaper.
 bowedLine(m,{{84.10,1.25,62,.69},{85.42,1.18,66,.70},{86.68,1.17,69,.73},{87.93,1.06,66,.69},{89.07,.91,64,.66},{90.06,1.45,62,.67}},.126,-.20,2,34200);
 bowedLine(m,{{84.24,2.35,43,.55},{86.67,2.27,42,.57},{89.02,2.47,45,.59}},.105,.22,0,34210);
 fluteLine(m,{{84.85,.92,81,.51},{85.95,.76,78,.53},{86.90,.78,76,.50},{87.89,1.10,74,.56},{89.20,.79,76,.50},{90.17,1.28,78,.54}},.094,.31,34220);
 pluckedLine(m,{{84.28,1.78,55,.55},{85.78,1.67,62,.46},{87.28,1.83,54,.53},{88.78,1.64,57,.47},{90.24,1.22,61,.48}},.266,-.27,34230);
}

inline void lastCommand(Mix&m){
 desperate(m);
 // The men try to restart the very same march. This time both are together
 // in their desperation. The animals answer by taking a quiet drink.
 copperLine(m,{{91.87,.32,62,.81},{92.26,.23,62,.75},{92.57,.49,69,.94},{93.13,.42,66,.85},{93.64,.42,70,.93},{94.181,.65,69,1.05}},.174,-.06,35000,.94);
 articulatedLine(m,{{91.86,.28,50,.73},{92.25,.27,57,.70},{92.64,.28,51,.79},{93.03,.27,58,.75},{93.42,.27,52,.83},{93.81,.27,59,.81},{94.181,.68,57,.95}},.118,-.25,1,35030);
 bowedLine(m,{{91.89,.97,38,.77},{92.94,1.12,39,.81},{94.181,.78,45,.94}},.142,.22,0,35040);
 copperSupport(m,94.181,.71,{50,54,57,63},.126,.17,35050);
 kettle(m,91.89,73.42,.47,-.32,.83,35060,Bus::Orchestra);
 kettle(m,92.655,77.78,.45,.32,.82,35061,Bus::Orchestra);
 kettle(m,93.42,110,.35,-.29,.70,35062,Bus::Orchestra);
 kettle(m,94.181,73.42,.68,0,.87,35063,Bus::Orchestra);
}

inline void waterGame(Mix&m){
 lastCommand(m);
 // The children take over the adult painting. The public theme has already
 // lost its hard corners, while the actual splashes retain the foreground.
 pluckedLine(m,{{98.907895,1.72,50,.82},{99.66,1.23,57,.59},{100.42,1.36,54,.65},{101.17,1.20,57,.55},{101.92,1.40,55,.65},{102.67,1.22,62,.52},{103.42,1.32,54,.63},{104.17,1.18,57,.56},{104.92,1.25,61,.58},{106.207317,1.78,50,.88},{106.96,1.24,57,.59},{107.72,1.38,54,.65},{108.47,1.19,57,.55},{109.22,1.42,55,.65},{109.97,1.18,62,.53},{110.72,1.10,57,.58}},.312,-.23,35100);
 fluteLine(m,{{100.03,.41,74,.74},{100.54,.22,74,.59},{100.84,.54,81,.78},{101.48,.39,78,.72},{101.97,.28,76,.66},{102.36,.58,74,.74},{103.06,.41,76,.69},{103.58,.30,78,.72},{104.01,.57,81,.76},{104.69,.54,79,.69},{107.41,.40,74,.77},{107.92,.22,74,.60},{108.22,.54,81,.81},{108.86,.39,78,.75},{109.35,.28,76,.68},{109.74,.57,74,.76},{110.43,.68,78,.68}},.118,.29,35130);
 bowedLine(m,{{98.84,2.27,54,.51},{101.20,2.18,55,.54},{103.47,1.83,57,.55},{105.38,.77,61,.47},{107.39,1.89,54,.57},{109.36,1.86,55,.55}},.100,-.10,1,35170);
 bowedLine(m,{{99.03,2.26,38,.58},{101.38,2.18,43,.54},{103.65,2.31,45,.55},{107.51,1.78,38,.63},{109.37,1.81,43,.57}},.111,.20,0,35180);
 reedLine(m,{{102.98,.76,66,.48},{104.02,.82,64,.46},{105.03,.70,61,.45},{108.76,.73,66,.49},{109.72,1.05,67,.48}},.083,-.30,false,35190);
 for(auto n:std::initializer_list<Note>{{98.907895,1,146.832,.61},{99.66,1,220,.29},{100.42,1,146.832,.40},{101.17,1,220,.30},{101.92,1,196,.43},{102.67,1,293.665,.27},{103.42,1,146.832,.43},{104.17,1,220,.31},{104.92,1,164.81,.34},{106.207317,1,146.832,.74},{106.96,1,220,.31},{107.72,1,146.832,.43},{108.47,1,220,.31},{109.22,1,196,.45},{109.97,1,293.665,.28},{110.72,1,220,.35}})
  kettle(m,n.t,n.p,.48*n.a,n.p<200?-.31:.29,.44,uint64_t(n.t*10000),Bus::Orchestra);
 wood(m,100.17,483,.044,-.30,35230);wood(m,103.18,617,.040,.30,35231);wood(m,108.96,483,.045,-.29,35232);
 // The new drench interrupts at 111.34. Nothing plays through the joke.
 pluckedLine(m,{{116.77,1.34,50,.59},{117.52,.70,57,.42}},.247,-.17,35250);
 fluteLine(m,{{116.98,1.14,74,.40}},.078,.23,35260);
}

inline void sharedRelief(Mix&m){
 pluckedLine(m,{{126.294,.53,62,.61},{126.533,.46,66,.51},{127.287,.82,69,.59},
                 {127.766,.55,67,.54},{128.019,.72,71,.59},{128.78,.74,74,.54},
                 {129.266,.58,66,.53},{129.782,.74,69,.61},{130.998,.61,61,.52},
                 {131.299,.59,64,.58},{131.783,.62,69,.58},{132.294,.83,66,.62},
                 {132.789,1.03,62,.64}},.17,.36,36400);
 // The thaw is audible before it becomes a celebration. Blue's old Eb
 // settles by one semitone into D. Two contained breaths become two notes.
 reedLine(m,{{121.04,.30,51,.42},{121.53,.21,50,.47},{121.94,.25,50,.49}},.079,.26,true,36000);
 bowedLine(m,{{122.38,.66,55,.43},{123.12,.65,54,.45}},.084,-.18,1,36010);
 pluckedLine(m,{{122.36,1.37,50,.46}},.206,.11,36020);
 // Wipe and flick get an actual rest. The shared laugh is allowed to begin
 // before the whole ensemble takes the tune away from either court.
 reedLine(m,{{124.99,.39,50,.49}},.077,-.18,true,36030);
 bowedLine(m,{{125.49,.46,57,.52}},.095,.16,1,36040);

 // The two-note strut is now a five-bar 6/8 dance. The second court answers
 // in the same key; the rigid dotted fanfare has learned a light offbeat.
 fluteLine(m,{{126.03,.40,74,.79},{126.53,.18,74,.61},{126.78,.64,81,.85},{127.53,.42,78,.80},{128.03,.18,76,.65},{128.28,.68,74,.82},{129.03,.39,76,.69},{129.53,.18,78,.63},{129.78,.64,81,.77},{130.53,.40,79,.72},{131.03,.18,78,.63},{131.28,.65,76,.72},{132.03,.39,78,.77},{132.53,.18,76,.63},{132.78,.90,74,.80}},.126,.25,36100);
 reedLine(m,{{126.03,.40,62,.54},{126.53,.18,62,.43},{126.78,.64,69,.59},{127.53,.42,66,.54},{128.03,.18,64,.45},{128.28,.68,62,.57},{129.03,.39,64,.67},{129.53,.18,66,.55},{129.78,.64,69,.73},{130.53,.40,67,.67},{131.03,.18,66,.56},{131.28,.65,64,.68},{132.03,.39,66,.71},{132.53,.18,64,.55},{132.78,.90,62,.74}},.104,-.26,false,36130);
 bowedLine(m,{{126.04,1.42,54,.64},{127.54,1.42,55,.64},{129.04,1.42,54,.64},{130.54,1.42,55,.66},{132.04,1.68,54,.68}},.114,-.19,1,36160);
 bowedLine(m,{{126.19,1.25,69,.55},{127.54,1.42,71,.57},{129.04,1.42,69,.59},{130.54,1.42,73,.60},{132.04,1.68,69,.61}},.096,.18,2,36170);
 bowedLine(m,{{126.05,1.40,38,.64},{127.54,1.42,43,.62},{129.04,1.42,42,.62},{130.54,1.42,45,.64},{132.04,1.67,38,.68}},.123,.22,0,36180);
 pluckedLine(m,{{126.03,.96,50,.70},{126.78,.66,57,.51},{127.53,.96,55,.66},{128.28,.66,62,.50},{129.03,.96,54,.66},{129.78,.66,57,.51},{130.53,.96,45,.67},{131.28,.66,52,.52},{132.03,.96,50,.72},{132.78,.93,57,.53}},.299,-.22,36190);
 copperSupport(m,126.03,1.23,{50,57},.055,-.02,36210);
 copperSupport(m,129.04,1.27,{54,62},.052,.02,36220);
 copperSupport(m,132.04,1.62,{50,57,62},.055,0,36230);
 for(int bar=0;bar<5;++bar){double at=126.03+1.5*bar;
  kettle(m,at,bar==1?196.:146.832,.200+(bar==4?.025:0),-.27,.43,36300+bar*2,Bus::Orchestra);
  kettle(m,at+.75,220,.126,.27,.39,36301+bar*2,Bus::Orchestra);
 }
 wood(m,127.28,483,.034,-.25,36320);wood(m,130.28,617,.031,.24,36321);wood(m,133.28,483,.029,-.23,36322);
}

inline void farewell(Mix&m){
 // The insect has its silence. Afterwards the shared major harmony is
 // allowed to finish: a clean emotional destination, remembered very softly.
 fluteLine(m,{{136.73,.68,74,.46},{137.54,.66,78,.45},{138.33,.66,76,.42},{139.36,1.54,74,.45}},.085,.24,37000);
 pluckedLine(m,{{136.79,2.24,50,.43},{139.49,3.02,57,.38}},.238,-.16,37010);
 bowedLine(m,{{139.61,1.61,54,.48},{141.30,2.08,50,.48}},.098,-.20,0,37020);
 bowedLine(m,{{139.79,1.75,57,.38},{141.63,1.70,66,.31}},.079,.17,1,37030);
}
inline void score(Mix&m){procession(m);recognitionScore(m);children(m);waterGame(m);sharedRelief(m);farewell(m);}
}
