#pragma once
#include "voices.hpp"

inline void compose(Mix &m){
    if(!m.use("music"))return;
    Voices p{m};const auto &c=m.picture;
    auto b=[&](double t,double n,double len,double v,double pan=-.20){p.bowedModes(c.at(t),n-12,c.at(len),v,pan*(t>=67.2&&t<77.3?1.55:1.));};
    auto a=[&](double t,double n,double len,double v,double pan=.22){p.air(c.at(t),n,c.at(len),v,pan*(t>=67.2&&t<77.3?1.55:1.));};
    auto q=[&](double t,double n,double v,double len=1.6){p.pluck(c.at(t),n,v,c.at(len));};

    // The first three notes cannot yet make a whole sentence: C–B–E.
    // Its completed seven-note shape is C–B–E–G–F#–D–E, never pentatonic.
    // Quietly displacing the C against a G bass is the useful imperfection.
    q(.31,43,.31,2.2);b(.58,60,1.12,.48);b(1.85,59,1.71,.45);
    q(3.52,50,.21,1.7);b(3.78,64,2.35,.51);
    // First destruction is unscored. The call in the lone landscape has air.
    b(12.62,55,1.17,.47,-.24);b(13.98,59,1.05,.46,-.25);
    b(15.20,60,1.04,.41,-.25);
    // The mistake is allowed to remain entirely physical and unscored.
    // Close paper tension gives way to the first sustained string body.
    b(31.34,48,2.30,.31,-.12);b(33.34,55,2.16,.38,-.20);
    b(35.72,60,1.20,.44);b(37.08,59,1.75,.42);
    // The other voice grows from the ink's first breath. Only one shared note.
    a(37.39,64,2.00,.33,.29);b(39.07,64,1.13,.39);
    // The answering animal call 42.90–43.72 owns this whole opening.
    a(44.20,62,1.03,.45);a(45.42,64,1.66,.48);
    b(46.84,59,.91,.35);
    // Invitation: one tiny phrase, an audible wait, then a chosen response.
    b(49.72,60,.69,.52);b(50.56,59,1.18,.48);
    a(52.89,64,.72,.46);a(53.77,67,1.30,.51);
    q(54.42,43,.30,1.7);

    // Dance: the first plucked figure quotes the actual primary knock,
    // half-second lift, two-second second impression and tiny settling knock.
    // Thereafter it loosens into a dance, played rather than looped.
    q(56.26,48,.38,1.4);b(56.51,64,1.36,.62);
    q(56.802,55,.23,.9);q(58.427,59,.20,.8);
    a(57.99,67,1.25,.60);q(58.26,43,.40,1.5);
    b(59.27,66,1.14,.63);q(59.49,50,.30,1.1);
    a(60.66,62,1.17,.57);q(60.94,55,.31,1.4);
    b(61.90,64,1.28,.64);a(62.16,59,1.03,.37);
    q(62.32,45,.38,1.5);q(63.12,52,.29,1.0);
    a(63.35,69,1.39,.65);q(63.76,57,.29,1.0);
    b(64.76,67,1.14,.66);q(65.04,50,.37,1.1);
    a(65.90,66,1.13,.56);q(66.30,54,.35,.78);
    // Four accelerating gut contacts gather the body before the real wing.
    q(66.52,57,.31,.75);q(66.79,59,.30,.62);q(67.01,62,.29,.60);

    // Take-off: longest breath and most open intervals of the entire film.
    // No string section or noise riser: two bodies in a much larger world.
    q(67.20,36,.50,3.1);b(67.20,60,1.04,.84,-.28);
    q(67.44,64,.24,1.9);q(68.04,71,.21,1.8);q(68.78,66,.22,2.0);
    q(69.53,67,.23,2.2);q(70.30,74,.25,2.4);
    a(67.57,64,1.67,.67,.29);b(68.41,59,1.12,.79,-.29);
    b(69.73,64,1.24,.87,-.28);a(69.45,66,.91,.60,.29);
    q(70.27,43,.44,3.6);b(71.10,67,1.69,.89,-.27);
    a(70.34,69,2.32,.72,.32);
    b(72.93,66,1.36,.80,-.26);a(72.91,64,1.40,.63,.30);
    q(73.61,50,.31,2.5);b(74.43,62,1.15,.75,-.24);
    a(74.58,62,1.56,.59,.28);
    b(75.75,64,1.51,.78,-.23);a(76.32,67,1.09,.58,.25);
    // They settle in different registers, neither swallowed by the other.
    q(77.67,40,.32,2.8);b(77.91,59,1.40,.55,-.21);
    a(78.25,66,1.33,.47,.22);b(79.61,55,2.11,.45,-.20);
    a(79.97,64,2.14,.44,.21);

    // The world is completely still by 83.70. The real hands let go first.
    // Music returns a fraction after the paper's release, never on top of it.
    b(86.68,55,1.53,.36,-.13);a(87.16,64,1.63,.31,.15);
    b(88.49,59,1.48,.34,-.13);a(89.02,67,1.26,.28,.15);
    // Signing and the two deliberate block contacts retain their own space.
    q(97.64,48,.29,1.8);q(100.15,55,.31,1.8);
    // On the drying line the full tune is now understood by both voices.
    b(102.26,60,.89,.51,-.17);a(102.50,64,.91,.35,.18);
    b(103.33,59,.89,.48,-.17);a(103.65,62,.72,.34,.18);
    b(104.41,64,1.02,.54,-.17);a(104.68,67,.95,.37,.18);
    b(105.64,67,1.14,.55,-.17);a(105.91,71,1.01,.37,.18);
    b(106.97,66,.85,.48,-.17);a(107.20,69,.75,.34,.18);
    b(108.02,62,1.05,.43,-.16);a(108.30,67,.94,.32,.17);
    q(109.17,40,.23,2.4);b(109.29,64,1.81,.41,-.15);
    a(109.61,71,1.59,.30,.16);
}
