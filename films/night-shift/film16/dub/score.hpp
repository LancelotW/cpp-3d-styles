#pragma once
#include "instruments.hpp"

// The officer's dry D--F#--A--B figure is eventually heard as one breath.
// Written in absolute picture seconds: these are performances, not a loop.
inline void score(Mix&m){
    PluckedString bass{m};SideDrum drum{m};AirPlayer flute{m};
    BowedString cello(m,701974,true,-.27,.85),viola(m,8071974,false,.23,.65);
    flute.pan=.037;flute.send=.453;flute.level=.913;
    cello.pan=-.343;viola.pan=.401;cello.send=.402;viola.send=.417;
    bass.pan=-.114;bass.send=.244;
    auto pluck=[&](double at,int midi,double v,double hold=.70){bass.note(at,midi,v,hold);};
    auto air=[&](double at,double len,std::initializer_list<AirNote> n,double v,double a=.20,double r=.42){flute.phrase(at,len,vector<AirNote>(n),v,a,r);};
    auto low=[&](double at,double len,std::initializer_list<AirNote> n,double v,double a=.24,double r=.44){cello.phrase(at,len,vector<AirNote>(n),v,a,r);};
    auto high=[&](double at,double len,std::initializer_list<AirNote> n,double v,double a=.29,double r=.49){viola.phrase(at,len,vector<AirNote>(n),v,a,r);};
    if(m.use("music")){
        // An ordinary official attends to an extraordinary address. These
        // little low pizzicati are his patient, slightly pompous handwriting.
        pluck(.54,38,.21,.48);pluck(3.12,45,.16,.43);pluck(5.30,42,.18,.58);
        pluck(6.70,38,.29,.66);pluck(7.84,42,.24,.58);pluck(9.10,45,.27,.62);pluck(10.15,47,.22,.50);

        // The floor drops away. The first long bow does not announce danger;
        // a fifth opens and stays suspended while the camera finds the city.
        low(11.42,5.63,{{0,50,.40},{2.74,57,.43},{4.28,54,.35}},.35,.65,.70);
        high(13.06,4.51,{{0,64,.36},{2.10,66,.40}},.28,.71,.74);
        pluck(14.10,38,.14,1.30);

        // "I ordered him". The score has the officer's clipped grammar.
        pluck(18.11,38,.18,.44);pluck(20.77,45,.18,.49);
        pluck(21.79,38,.30,.62);pluck(22.96,42,.25,.65);pluck(24.11,45,.29,.65);pluck(25.25,47,.23,.58);
        air(22.14,3.49,{{0,62,.40},{.91,66,.42},{1.83,69,.43},{2.62,66,.32}},.34,.17,.44);
        pluck(26.34,45,.24,.72);pluck(27.59,47,.22,.71);pluck(28.85,42,.22,.60);
        air(27.08,4.07,{{0,64,.43},{1.22,66,.42},{2.47,69,.39}},.38,.20,.49);

        // At arm's length, no drum or glissando explains the pole above his
        // cap. The extended hand is left hanging in a small musical comma.
        low(30.81,2.24,{{0,57,.31}},.26,.24,.66);
        pluck(33.42,47,.26,.66);pluck(34.49,45,.21,.53);pluck(35.58,42,.22,.51);pluck(36.64,38,.25,.53);
        air(33.72,2.73,{{0,71,.45},{.84,69,.42},{1.64,66,.36}},.38,.17,.45);

        // Repeated passes become an impossible piece of paperwork. The same
        // theme contracts from beats to scraps, trading places across cuts.
        pluck(38.02,38,.25,.48);pluck(39.32,42,.29,.42);pluck(40.18,45,.26,.35);
        pluck(41.53,47,.28,.33);pluck(42.22,45,.28,.32);pluck(42.90,42,.25,.31);
        pluck(43.85,38,.28,.30);pluck(44.37,42,.26,.28);pluck(44.88,45,.26,.27);
        pluck(45.32,47,.28,.27);pluck(45.83,50,.29,.25);pluck(46.23,47,.26,.24);
        pluck(46.64,45,.25,.22);pluck(47.04,42,.27,.21);pluck(47.44,38,.30,.21);
        air(39.22,1.60,{{0,62,.46},{.48,66,.48},{.91,69,.46},{1.25,71,.40}},.39,.10,.22);
        air(42.07,1.55,{{0,71,.47},{.43,69,.47},{.86,66,.42},{1.20,64,.37}},.41,.09,.20);
        air(44.11,3.69,{{0,62,.48},{.44,66,.49},{.90,69,.48},{1.35,71,.49},{1.78,74,.51},{2.20,71,.47},{2.62,69,.45},{3.05,66,.40}},.44,.09,.18);

        // Nothing plays under the quieting hand. Even the small room has
        // stopped by the eight. His decision, and then the empty page, wait.

        // The bow opens in the same key and with the same four intervals.
        // A whole unhurried breath replaces the official staccato sentence.
        pluck(55.79,38,.18,1.50);
        low(55.69,7.60,{{0,50,.46},{2.83,54,.49},{5.30,55,.46}},.47,.47,.62);
        high(56.66,10.40,{{0,57,.40},{3.15,59,.44},{5.70,57,.41},{8.11,55,.36}},.39,.48,.85);
        air(55.94,10.96,{{0,62,.45},{1.80,66,.49},{3.31,69,.53},{5.12,71,.55},{6.49,69,.49},{7.93,66,.45},{9.11,64,.40},{10.01,62,.34}},.56,.34,.76);
        pluck(59.26,35,.15,1.45);pluck(62.48,43,.15,1.50);pluck(65.18,45,.14,1.37);
        low(63.21,4.31,{{0,52,.44},{2.13,57,.41}},.43,.30,.76);

        // A policeman takes his own word seriously enough to change it.
        // The melody does not mock the erasures. The paper and bow are close.
        low(67.67,6.66,{{0,54,.35},{2.54,55,.39},{4.02,57,.43}},.35,.43,.73);
        high(69.36,5.31,{{0,66,.34},{2.14,67,.39},{3.49,69,.41}},.32,.49,.69);
        air(71.52,3.20,{{0,69,.43},{1.13,71,.47},{2.09,73,.45}},.43,.29,.44);
        pluck(71.62,43,.13,1.68);pluck(73.33,45,.14,1.60);

        // DANCER. The little desk motif finally has all the sky it needs.
        // No fresh title sting: the upward breath began with the corrected
        // word. A warm sixth turns home without forcing a triumphant cadence.
        low(75.04,8.45,{{0,50,.52},{2.31,54,.56},{4.32,55,.54},{5.65,47,.48},{6.50,45,.46},{7.23,50,.41}},.55,.37,.95);
        high(75.20,8.35,{{0,66,.46},{2.46,69,.49},{4.40,67,.46},{5.83,64,.41},{7.03,66,.36}},.47,.42,1.02);
        air(75.09,8.33,{{0,74,.54},{1.18,78,.57},{2.39,81,.59},{3.63,83,.57},{4.61,81,.52},{5.48,78,.48},{6.31,76,.43},{7.09,74,.37}},.59,.27,.92);
        pluck(75.19,38,.22,1.75);pluck(77.70,35,.17,1.59);pluck(79.61,43,.17,1.42);pluck(81.20,45,.13,1.20);pluck(82.26,38,.14,1.36);
    }
    if(m.use("snare")){
        drum.hit(.72,.19,true);drum.hit(3.37,.16,true);drum.hit(5.86,.20);drum.hit(6.18,.12);
        drum.drag(6.77,.27);drum.hit(7.36,.12);drum.hit(7.92,.23);drum.hit(8.48,.10);drum.hit(9.06,.24);drum.hit(10.19,.20);
        drum.hit(18.10,.13,true);drum.drag(21.76,.29);drum.hit(22.34,.13);drum.hit(22.91,.25);drum.hit(23.48,.12);drum.drag(24.06,.27);drum.hit(24.62,.11);drum.hit(25.23,.23);
        drum.hit(26.40,.19);drum.hit(27.57,.16);drum.hit(28.80,.12,true);
        drum.drag(33.42,.28);drum.hit(34.49,.23);drum.hit(35.58,.22);drum.hit(36.63,.18,true);
        drum.hit(38.18,.16);drum.drag(39.43,.30);drum.hit(40.10,.25);drum.hit(40.64,.19);
        drum.drag(41.68,.31);drum.hit(42.26,.26);drum.hit(42.74,.18);drum.drag(43.02,.28);
        drum.hit(43.89,.27);drum.hit(44.25,.20);drum.drag(44.58,.30);drum.hit(44.85,.18);
        drum.drag(45.24,.32);drum.hit(45.52,.22);drum.hit(45.78,.27);
        drum.drag(46.20,.34);drum.hit(46.40,.25);drum.hit(46.62,.30);drum.hit(46.82,.22);
        drum.drag(47.16,.35);drum.hit(47.34,.25);drum.hit(47.51,.31);drum.hit(47.67,.22);drum.drag(47.83,.35);
    }
}
