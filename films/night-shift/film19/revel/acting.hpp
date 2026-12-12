#pragma once
#include "voices.hpp"
#include "wet_bell.hpp"
#include "timeline.hpp"
#include "materials.hpp"
namespace ford_audio {
// Breath and wordless human effort, played at the actors' new gesture clocks.
// These are deliberately short human performances, never spoken dialogue.
inline void royalBreath(Mix&m,double at,double duration,double level,double pan,uint64_t seed,const char* name){
 Random r(seed);Low chest(1500),motion(17);Band mouth(610,.80),nose(1350,1.3);High dc(95);
 m.add(Bus::People,name,at,duration,pan,level,0,0,[&](double t){
  double e=envelope(t,duration,.035,.045)*std::sin(PI*clamp(t/duration));
  double n=r.noise(),flow=.65+.26*sm(9.*std::abs(motion(r.noise())));
  return dc(chest(.50*mouth(n)+.12*nose(n)+.08*n))*e*flow;
 });
}
inline void royalPerformance(Mix&m){
 royalBreath(m,23.347,.245,.065,-.26,31000,"red king draws a proud breath");
 royalCall(m,releaseTime(42.2),.320,false,.256,-.27,31001,"red king commits to battle");
 royalBreath(m,24.577,.230,.066,.26,31002,"blue king draws a proud breath");
 royalCall(m,releaseTime(44.0),.335,true,.259,.27,31003,"blue king commits to battle");
 cloth(m,36.775,.15,.019,-.27,31004,"red king's first arrested turn");
 cloth(m,37.175,.16,.017,-.27,31005,"red king looks back at the refusal");
 royalBreath(m,38.083,.22,.039,.27,31006,"blue king catches his stopped breath");
 cloth(m,38.608,.24,.021,.27,31007,"blue king recovers his chin");
 royalCall(m,39.610,.285,false,.169,-.28,31008,"red king demands obedience");
 royalCall(m,40.160,.170,false,.112,-.28,31009,"red king repeats his order");
 royalBreath(m,93.493,.400,.072,-.25,31010,"red king winds up his last command");
 royalBreath(m,93.506,.390,.073,.25,31011,"blue king winds up his last command");
 royalCall(m,releaseTime(144.5),.390,false,.238,-.27,31012,"both kings command red");
 royalCall(m,releaseTime(144.5),.415,true,.245,.27,31013,"both kings command blue");
 royalBreath(m,120.817,.285,.112,.26,31014,"blue king's first stifled breath");
 drop(m,121.203,1080,.016,.25,31015,false);
 royalLaugh(m,releaseTime(184.897),.211,true,.136,.27,31016,true);
 royalLaugh(m,releaseTime(185.412),.251,true,.151,.27,31017,true);
 royalBreath(m,122.341,.22,.068,-.24,31018,"red king sees the other's laughter");
 // Follow the same lifted shoulders as crowns/courage.hpp::finality.
 // The first laugh is tiny enough to leave the bead its own beat.
 royalLaugh(m,releaseTime(188.242),.196,false,.084,-.26,31019,true);
 royalLaugh(m,releaseTime(188.991),.259,false,.133,-.26,31020);
 royalLaugh(m,releaseTime(189.141),.254,true,.159,.27,31021);
 royalLaugh(m,releaseTime(189.521),.226,true,.139,.27,31022);
 royalLaugh(m,releaseTime(189.722),.235,false,.118,-.26,31023);
 royalLaugh(m,releaseTime(190.421),.223,false,.088,-.26,31024);
 royalLaugh(m,releaseTime(190.957),.219,true,.072,.27,31025);
}
inline void hornDrench(Mix&m){
 hornWater(m);
 cloth(m,111.875,.22,.045,-.26,32008,"the drenched player recoils");
 royalBreath(m,111.917,.17,.127,-.32,32009,"the horn player's arrested breath");
 royalBreath(m,releaseTime(171.030),.295,.172,-.29,32012,"he draws breath for the old call");
 royalBreath(m,releaseTime(172.817),.133,.144,-.31,32013,"a cautious second intake");
 cloth(m,releaseTime(173.49),.27,.036,-.07,32014,"he turns the bell over");
 // The shield bearer's head goes back when the very last drop arrives.
 utter(m,releaseTime(175.53),.204,false,.144,.35,32015,3,"the shield bearer chuckles");
 utter(m,releaseTime(175.894),.224,false,.128,.35,32016,3,"he tries again");
 utter(m,releaseTime(176.301),.202,false,.101,.35,32017,3,"the last little chuckle");
}
}
