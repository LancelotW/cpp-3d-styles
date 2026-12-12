#pragma once
#include "instruments.hpp"

// Original second-cut instrumental writing. Reconstructed from source only.
inline void legacyComposition(Mix &m){
    if(!m.use("music"))return;
    Hands p{m};Random timing{0x7369646577617973ULL};const auto &c=m.picture;
    auto n=[&](double t,double midi,double v,double held=.66,double pan=.12){p.vessel(c.at(t),midi,v,c.at(held),pan);};
    auto bass=[&](double t,double midi,double v,double held=1.05){p.vessel(c.at(t),midi,v,c.at(held),0.,true);};
    auto d=[&](double t,double midi,double v,bool mute=false){p.skin(c.at(t+timing.between(-.006,.006)),midi,v,-.17,mute);};
    auto rim=[&](double t,double v,double pan=.19){p.rim(c.at(t+timing.between(-.004,.004)),v,pan);};
    auto roll=[&](double t,double v,double pan=.18){p.roll(c.at(t),v,pan);};
    // A crooked five-note question, G–D–F–E–Bb. Its little semitone turn
    // belongs to the housing caper; hand pressure keeps it off a rigid grid.
    auto question=[&](double t,double v){
        n(t,55,v,.60,-.08);n(t+.39,62,v*.67,.46,.17);n(t+.92,65,v*.72,.23,.23);
        n(t+1.21,64,v*.66,.37,.19);n(t+1.89,58,v*.77,.65,-.02);
    };
    // The litter is allowed to be litter until it moves.
    bass(.42,43,.17,.74);
    question(3.42,.48);d(3.45,43,.39);rim(3.98,.27);d(4.53,50,.23,true);rim(5.07,.23);
    d(5.69,43,.31);rim(6.01,.21);n(6.39,62,.29,.47);roll(6.78,.24);n(7.12,55,.33,.63);
    // A wider, slower hollow body under the small title and immense sea.
    bass(8.92,43,.30,1.31);n(10.15,62,.24,.86,.23);n(11.31,58,.22,.68,-.11);
    // Water reveals the object first; its beauty gets two small resonances.
    n(16.76,67,.22,.72,.17);n(18.37,62,.29,.81,.11);
    question(20.32,.42);d(20.38,43,.32);rim(20.95,.24);d(21.44,50,.22,true);rim(22.05,.23);
    // The lip, wrong-sized cap inside the aperture and stumble are unscored.
    n(26.76,58,.30,.40,.08);n(27.25,55,.27,.46,-.05);
    bass(28.28,36,.27,.75);
    // No musical hit on the frightened cap snap.
    bass(31.62,41,.23,.67);
    // A queue reveals itself one bodily colour at a time.
    d(34.19,43,.38);rim(34.67,.28,-.14);n(35.10,55,.37,.48,-.10);
    d(35.62,48,.30,true);rim(36.02,.24,.20);n(36.43,62,.32,.45,.13);
    roll(36.86,.27,-.02);n(37.29,65,.33,.39,.22);d(37.82,50,.27,true);
    n(38.22,64,.31,.40,.16);rim(38.69,.25);n(39.45,58,.34,.60,-.08);
    // Shell mechanics, exposed soft body and first empty landing own the pause.
    n(46.38,55,.35,.38,-.09);rim(46.75,.27,.10);n(47.17,62,.30,.42,.16);
    d(48.22,43,.31);rim(48.63,.22);n(48.96,58,.27,.35,-.02);
    n(50.84,62,.33,.37,.08);rim(51.16,.25);d(51.50,50,.25,true);n(51.83,65,.28,.33,.18);
    n(54.06,64,.31,.37,.15);rim(54.39,.24);d(54.72,50,.22,true);
    n(56.35,62,.31,.38,.13);n(56.72,67,.29,.50,.24);roll(57.13,.24,.11);
    // A nervous thought, then silence through the personal change and empty cap.
    d(58.67,50,.19,true);rim(59.08,.16);n(60.42,62,.21,.35,.09);
    // A well-fitting home changes the phrase's colour, without a fanfare.
    bass(64.22,43,.29,.83);n(64.29,55,.40,.48,-.08);rim(64.71,.27);
    n(65.04,62,.34,.42,.14);d(65.29,50,.27,true);n(65.66,64,.34,.45,.19);
    rim(66.02,.24);n(66.28,59,.35,.48,.08);d(66.61,43,.30);n(66.83,55,.28,.42,-.09);
    // Nature, retraction, submersion and the first returning antenna are bare.
    n(76.55,62,.22,.59,.13);n(77.39,59,.24,.66,.04);
    // The last view rises away from five homes. The old blue cap remains.
    bass(79.24,43,.26,.99);n(79.32,55,.34,.55,-.08);rim(79.81,.19);
    n(80.19,62,.29,.52,.16);d(80.71,50,.21,true);n(81.12,64,.28,.58,.20);
    n(82.06,59,.29,.63,.05);rim(82.64,.15);bass(83.04,43,.20,.91);
    n(84.22,58,.23,.68,-.09);n(85.19,55,.20,.70,-.04);
    // The final curl around the discarded cap has no end-title button.
}
