#pragma once
#include "materials.hpp"
#include "bird.hpp"
#include "footfall.hpp"
#include "../gift/trip.h"

struct Textures{
 Mix&m;uint64_t serial=0x73616c746c656166ULL;
 void leaf(double at,double length,double v,double pan){
  Random r(serial++),hand(serial++);Low weight(720.),edge(4770.),load(41.);
  Band vein(1060.,1.17),rim(2930.,1.14);double crack=0;
  Mode stem(326.,.017,.16,.1),lamina(1421.,.006,.073,.2);
  m.source(at,length,pan,.065*v,Bus::Studio,0.,[&](double t){
   double pressure=.24+.76*sq(sin(pi*clamp(t/length))),movement=clamp(.69+6.3*load(hand.noise()),.14,1.18);
   crack*=.49;if(r.unit()<dt*(360.+2430.*pressure))crack+=r.noise()*r.between(.39,1.18);
   double y=.66*weight(crack)+.65*vein(crack)+.31*rim(crack)+.23*edge(crack)+stem()+lamina();
   return y*movement*pressure*window(t,length,.004,min(.038,length*.3));
  });
  int folds=2+int(19.*length);
  for(int j=0;j<folds;++j){
   double u=(j+hand.unit())/folds,k=hand.between(.84,1.24),d=hand.between(.018,.038);
   Mode flap(397.*k,.0059,.51,.13),curl(1301.*k,.0024,-.27,.1);
   Band leaf(2480.*k,1.22);Random seed(hand.bits());
   m.source(at+u*length,d,pan+.19*u-.095,.026*v*hand.between(.33,.93),Bus::Studio,0.,[&](double t){
    return (flap()+curl()+leaf(seed.noise())*std::exp(-t/.0029))*window(t,d,.00048,.008);
   });
  }
 }
 void wetSand(double at,double length,double v,double pan){
  Random r(serial++),hand(serial++);Low body(780.),bottom(105.),motion(11.);Band grains(1420.,.70);double chip=0;
  m.source(at,length,pan,.054*v,Bus::Studio,0.,[&](double t){
   double p=clamp(.61+6.1*motion(hand.noise()),.18,1.08);
   chip*=.75;if(r.unit()<dt*(330.+2260.*p))chip+=r.noise();
   return (.88*body(chip)-.58*bottom(chip)+.29*grains(chip))*p*window(t,length,.008,.075);
  });
 }
 void gust(double at,double length,double v,double pan){
  Random r(serial++),hand(serial++);Low body(590.),top(1750.),bottom(94.),motion(8.);
  m.source(at,length,pan,.014*v,Bus::World,0.,[&](double t){
   double n=r.noise(),y=.78*body(n)+.10*top(n)-.66*bottom(n);
   return y*window(t,length,.09,.19)*(.72+2.8*std::abs(motion(hand.noise())));
  });
 }
};

inline void openingFoley(Mix&m){
 if(!m.use("animals"))return;
 Materials f{m,Random{0x6e616b6564637262ULL}};Textures leaf{m};Shorebird bird{m};
 // A moving feather makes air; the creeping shadow itself makes no sound.
 bird.wing(1.668,.19,-.61,.57);
 bird.wing(2.45,.74,-.32,.48);bird.billAir(2.498,.56,-.19,.213);
 bird.sandSnap(cue::firstPeck,.015);
 f.grit(2.90,.06,.10,.25,.4);f.grit(3.07,.04,.06,.39,.35);
 bird.pinch(75./24.,.015,.31);
 bird.wing(3.31,.32,.10,.43);

 leaf.leaf(5.30,.18,.19,-.03);leaf.leaf(5.72,.25,.24,.04);
 leaf.leaf(6.12,.34,.31,.03);f.grit(6.20,.15,.13,.01,.45);
 leaf.leaf(158./24.,.23,.22,.06);leaf.leaf(169./24.,.22,.25,.10);
 f.toe(172./24.,.12,-.234,.5);leaf.leaf(172./24.+.01,.23,.22,-.20);
 leaf.gust(7.36,.88,.38,.19);
 leaf.leaf(cue::leafFree,.30,.37,-.231);
 leaf.leaf(7.88,.17,.20,.01);leaf.leaf(8.14,.14,.12,.30);leaf.leaf(8.29,.10,.065,.53);
 f.toe(cue::emptyTap,.15,-.1515,.43);
 f.grit(9.42,.06,.075,-.18,.43);f.grit(9.89,.065,.082,-.11,.43);

 f.plastic(cue::capHook,.15,-.0735,1.03);f.grit(cue::capHook+.016,.07,.11,-.0735,.48);
 f.rim(12.137,.22,.18,-.074,.02,7);
 f.plastic(294./24.,.105,.02,.88);f.grit(12.31,.16,.25,.02,.50);
 f.plastic(12.64,.055,.01,1.02);f.plastic(12.91,.039,.01,1.07);
 f.plastic(320./24.,.086,0.,.93);
 f.rim(13.348,.109,.19,.01,.05,4);
 f.plastic(cue::capClamp,.51,.0495,.84);f.grit(cue::capClamp+.004,.15,.31,.05,.6);
 f.plastic(cue::capClamp+.051,.074,.07,1.04);
 // Feeler, eyes and their tests do not have a tiny invented vocal track.
 f.plastic(357./24.,.044,.105,1.04);
 f.rim(cue::capLever,.165,.13,.06,.09,5);f.plastic(cue::capLever+.041,.12,.06,.90);
 f.plastic(15.43,.045,.12,.98);f.plastic(15.72,.030,.25,1.04);
}

inline void middleFoley(Mix&m){
 if(!m.use("animals"))return;
 Materials f{m};Textures wet{m};Shorebird bird{m};
 auto grit=[&](double t,double len,double v,double pan,double weight=1.){f.grit(t+8.,len,v,pan,weight);};
 auto cap=[&](double t,double v,double pan,double brightness=1.){f.plastic(t+8.,v,pan,brightness);};
 auto shell=[&](double t,double size,double v,double pan){f.shell(t+8.,size,v,pan);};
 // New windfall: the first heel is damp and mostly hidden in water. The
 // second low lip owns the harder knock. There is no old broadside clack.
 f.shell(cue::wetHeel,5.2,.39,.42,.91);wet.wetSand(cue::wetHeel+.011,.393,.53,.40);
 wet.wetSand(25.10,.26,.32,.30);
 f.shell(25.391,5.2,.24,.18,.74);wet.wetSand(25.41,.25,.27,.18);
 wet.wetSand(25.98,.09,.070,.17);
 f.shell(cue::wetLip,5.2,.53,.165,.40);wet.wetSand(cue::wetLip+.009,.46,.45,.16);
 wet.wetSand(26.51,.19,.070,.15);
 // The contact sheet takes care of the walking legs. The lip checks,
 // loaded claws, slips and homes have their own separate transients.
 shell(23.30,5.2,.14,-.09);grit(23.52,.27,.21,-.08);
 f.drag(31.94,.62,.27,-.17,-.11,5.2);f.rim(32.421,.188,.25,-.10,-.14,5);
 f.capWall(24.625+8.);grit(24.74,.29,.21,-.09);shell(24.83,5.2,.075,-.09);
 f.drag(33.79,.49,.30,-.11,-.16,5.2);
 cap(26.406,.48,-.19,.88);grit(26.426,.23,.37,-.19);
 // Sand deflection leads each fully loaded large claw. A separate smaller
 // toe shares the first load, with its own leftward screen position.
 grit(28.734,.109,.21,-.276,3.0);f.toe(28.843+8.,.60,-.1965,3.5);
 f.grit(28.87369+8.,.070,.12,-.5085,3.0);
 grit(30.059,.060,.18,.135,3.0);f.toe(30.101+8.,.36,.141,3.5);
 grit(30.31,.11,.26,-.22);cap(30.487,.59,-.22,.83);grit(30.496,.11,.34,-.21);
 shell(32.61,5.2,.18,.20);grit(32.64,.12,.23,.20,2.6);
 // The green third crab gives a half-hearted rattle; the cream shell's
 // owner checks an aborted pinch in the sand. The blue cap is not struck.
 shell(37.60,2.5,.085,-.09);grit(37.615,.12,.095,-.09,2.0);
 shell(37.722,2.5,.030,-.08);grit(38.72,.073,.083,-.42,.80);
 cap(39.20,.16,-.30,.93);grit(39.21,.075,.14,-.30);
 shell(41.48,5.2,.27,.20);grit(41.51,.23,.31,.20,3.1);
 f.drag(49.561,.635,.36,.16,.19,5.2);
 shell(42.29,5.2,.17,.19);grit(42.31,.19,.22,.20,3.5);
 grit(42.72,.24,.23,.21,3.3);grit(44.32,.25,.23,.21,3.5);
 f.drag(50.81,.53,.21,.22,.16,3.3);f.drag(52.21,.43,.34,.20,.17,3.5);
 auto point=[](double oldSeconds,double screenX){return GesturePlace{oldSeconds+8.,(screenX-.5)*1.5};};
 f.exchange(point(45.1132,.416),45.25+8.,point(45.4005,.562),point(46.1500,.396),
            point(46.2851,.347),point(46.6084,.463),3.50,5.20);
 f.exchange(point(49.6364,.387),49.75+8.,point(49.8750,.521),point(50.6500,.422),
            point(50.7545,.354),point(51.0043,.497),2.50,3.50);
 f.exchange(point(52.9940,.424),53.10+8.,point(53.2166,.558),point(53.8740,.464),
            point(53.9660,.508),point(54.1861,.426),1.65,2.50);
 f.exchange(point(55.4060,.435),55.50+8.,point(55.6034,.540),point(56.1500,.448),
            point(56.2337,.342),point(56.4340,.516),.92,1.65);
 shell(59.70,.92,.13,-.24);grit(59.73,.07,.10,-.25);
 shell(60.08,.92,.11,-.25);grit(61.21,.16,.22,-.25);
 bird.wing(68.305,.35,.12,.64);bird.wing(68.946,.14,.49,.51);
 f.drag(69.18,.48,.24,-.22,-.27,.92);f.rim(70.114,.185,.19,-.20,-.24,4);
 grit(62.245,.12,.29,-.27);grit(62.375,.10,.24,-.24);shell(62.518,.92,.28,-.21);
 f.rim(70.899,.244,.15,-.22,-.31,7);
 cap(63.20,.62,-.31);grit(63.205,.11,.24,-.31);
 cap(63.31,.25,-.31,1.10);cap(63.53,.11,-.32,.94);
}

inline void rescueFoley(Mix&m){
 if(!m.use("animals"))return;
 Materials hero{m,Random{0x72657475726e686dULL}},small{m,Random{0x736d616c6c637262ULL}};
 Shorebird bird{m};
 hero.grit(75.75,.10,.12,.25,.71);
 bird.wing(cue::shade,.65,-.19,.49);
 bird.wing(77.976,.19,.22,.44);
 hero.toe(cue::decision,.13,.30,.71);
 hero.plastic(cue::hook,.17,-.105,.91);hero.grit(cue::hook+.015,.13,.16,-.105,.8);
 hero.rim(cue::hook+.091,.318,.24,-.106,-.089,7);
 hero.strain(80.354,.281,-.118,.284);
 // The rim catches separate grains, with space between the loaded efforts.
 hero.rim(cue::skid-.066,.211,.48,-.075,-.131,8);
 hero.grit(cue::skid,.16,.42,-.075,.8);hero.plastic(cue::skid+.017,.22,-.075,.88);
 bird.wing(81.397,.40,-.18,.56);
 hero.grit(81.06,.10,.17,-.12,.8);hero.plastic(81.16,.041,-.14,1.04);
 hero.toe(cue::dig,.43,.23,.85);hero.grit(cue::dig+.025,.19,.39,-.14,.9);
 hero.plastic(81.69,.057,-.15,.91);
 hero.strain(81.632,.355,-.122,.32);
 hero.rim(81.922,.474,.32,-.08,-.11,7);
 hero.grit(cue::flipStart,.17,.33,-.08,.8);
 hero.rim(cue::flipStart+.009,.269,.30,-.091,-.148,7);
 hero.plastic(82.55,.085,-.12,.86);
 // It rolls over the shoulder, bridges the two pivots briefly, then
 // the open hoop drops onto sand. The bill finds the hard crown 3f later.
 hero.plastic(82.645,.16,-.13,.83);hero.grit(82.641,.205,.36,-.15,.84);
 hero.rim(82.892,.233,.25,-.15,-.20,6);
 hero.plastic(82.92,.14,-.19,.94);hero.grit(83.069,.236,.30,-.21,.79);
 hero.plastic(cue::flipEnd,.55,-.255,.76);hero.grit(cue::flipEnd+.008,.15,.31,-.255,1.15);
 bird.billAir(83.181,.73,-.33,.277);
 hero.strike(cue::shieldHit,-.27);
 bird.pinch(cue::shieldHit+.001,-.27,.78);
 hero.grit(cue::shieldHit+.009,.104,.34,-.27,.7);
 hero.plastic(cue::shieldHit+.044,.12,-.25,.94);
 bird.billAir(83.626,.21,-.37,.24);
 bird.wing(83.943,.16,-.42,.39);
 // Hold. Antennae and eyes return without foley or a sentimental sting.
 small.plastic(cue::safeLever,.104,0.,.93);small.grit(cue::safeLever+.027,.13,.17,0.,.46);
 small.rim(cue::safeLever+.08,.258,.09,0.,-.03,4);
 hero.grit(88.40,.06,.067,.20,.71);small.grit(88.61,.05,.052,-.20,.46);
 small.plastic(trip::seconds,.225,-.44,.79);
 small.rim(trip::seconds+.017,.152,.20,-.46,-.43,5);
 small.grit(trip::seconds+.033,.27,.21,-.46,.63);
 small.plastic(trip::seconds+.25,.068,-.41,.96);small.grit(trip::seconds+.244,.113,.143,-.42,.68);
 small.plastic(94.37,.042,-.31,1.03);small.plastic(95.13,.037,-.28,.97);
}
inline void animals(Mix&m){walk(m);openingFoley(m);middleFoley(m);rescueFoley(m);}
