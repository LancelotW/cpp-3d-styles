#pragma once
#include "promenade.hpp"
#include "clock.hpp"

// A finite string resonance for the two views down. Its second occurrence
// is the same physical model and pitch class exactly two octaves lower.
inline void heightNote(Mix&m,double at,int pitch,double held,double strength){
    Random hand(211238);double f=hz(pitch);NylonString string(f,3.1,hand);
    Low bridge(f*4.0),throat(f*2.7),bottom(23.);Band wood(f*2.01,.85),cavity(f*3.03,.7);
    m.source(at,held+.45,0.,.045*strength,Bus::Music,.12,[&](double t){
        double y=string.tick();
        double x=throat(bridge(y+.20*wood(y)+.06*cavity(y)));x-=.50*bottom(x);
        return x*window(t,held+.45,.16,.45)*(1.-.22*smooth(t/held));
    });
}

inline void duet(Mix&m){
    // Play the complete promenade through the race and band in the lido.
    promenade(m);
    // Close to the shoes we hear the beat through the paving. Bow the high
    // end down and return it across the cut as the players come into view.
    Low shadeL(930.),shadeR(990.);
    for(int i=samples(66.27);i<samples(68.42);i++){
        double t=i*dt,cover=.76*rise(66.39,66.61,t)*(1.-rise(68.12,68.39,t));
        m.music[i].l+=float(cover*(shadeL(m.music[i].l)-m.music[i].l));
        m.music[i].r+=float(cover*(shadeR(m.music[i].r)-m.music[i].r));
    }
    // The band now recedes behind a changing cabin and an urgent ladder.
    // Only this older instrumental layer receives the perspective fade.
    for(int i=samples(71.25);i<m.n;i++){
        double t=i*dt,g=(1.-.88*rise(71.25,71.50,t))*(1.-rise(73.18,75.48,t));
        m.music[i].l*=float(g);m.music[i].r*=float(g);
        m.musicSend[i].l*=float(g);m.musicSend[i].r*=float(g);
    }
    heightNote(m,together::miloHeight,53,1.45,.72);
    heightNote(m,85.25,29,1.08,.76);

    Orchestra o(m);
    // A brave, slightly too ceremonious entrance. The familiar question is
    // left unfinished when the boy laughs at the wonderful costume.
    o.horn.note(77.18,53,.57,.71);
    o.guitar.chord(77.23,{53,57,60},.20,.54);
    o.cornet.note(78.58,65,.61,.50);
    o.cornet.note(79.34,69,.65,.40);
    o.clarinet.note(79.88,72,.46,.35);
    o.horn.note(79.36,53,.35,.57);
    // His son gives him the phrase. The music follows the hand and the
    // breathing, with space between these few notes, then opens into flight.
    o.guitar.note(93.58,53,.22,1.02);
    o.horn.note(94.37,65,.30,.68);
    o.clarinet.note(95.46,69,.29,.65);
    o.guitar.note(96.54,72,.24,.41);
    o.horn.note(96.56,60,.37,.33);

    // The same rising family phrase, now shared in sixths. There is no
    // march or counting drum: two people have chosen to leave together.
    o.cornet.note(97.00,74,.90,.63,.8);
    o.clarinet.note(97.015,77,.65,.61);
    o.horn.note(97.00,65,.62,1.14,.7);
    o.tuba.note(97.00,41,.64,1.00);
    o.guitar.chord(97.015,{53,57,60,65},.25,.62);
    o.cornet.note(97.68,72,.82,.28,.7);
    o.clarinet.note(97.695,76,.56,.28);
    o.cornet.note(98.02,69,.78,.31,.6);
    o.clarinet.note(98.035,72,.52,.31);
    // A breath of tonic is swallowed by two honest water impacts.
    o.horn.note(98.34,53,.36,.16);

    // The girls have exactly the same professional seriousness as Father.
    Clarinet gold{m},red{m};gold.pan=-.30;red.pan=.30;gold.level=.53;red.level=.50;
    gold.note(104.62,81,.54,.30);red.note(104.76,77,.50,.28);
    gold.note(105.38,79,.45,.22);red.note(105.53,76,.43,.24);

    // The towel finally becomes an embrace. A slower, softer answer to the
    // opening march belongs to all four, and the programme completes it.
    o.horn.note(114.35,65,.36,.91,.6);
    o.guitar.chord(114.38,{53,57,60},.15,.68);
    o.clarinet.note(114.52,69,.34,.64);
    o.clarinet.note(115.24,72,.31,.45);
    o.horn.note(115.33,62,.24,.76,.7);
    o.clarinet.note(115.80,69,.32,.50);
    o.horn.note(116.25,60,.32,.66,.6);
    o.clarinet.note(116.42,67,.32,.48);
    // The exact last melodic sentence, moved with the original programme.
    o.guitar.note(117.13,41,.75,1.05);o.guitar.note(117.20,69,.83,.45);o.guitar.note(117.70,72,.76,.37);
    o.guitar.note(118.02,69,.68,.31);o.guitar.note(118.43,67,.72,.35);o.guitar.note(118.75,64,.56,.24);
    o.guitar.note(119.08,65,.77,.64);o.guitar.note(119.10,53,.61,.60);
    o.horn.note(119.08,53,.22,.50,.8);
}

inline double scoreGate(double t){
    double e=1.;
    if(t>=5.205&&t<5.82)e=1.-smooth((t-5.205)/.025);
    if(t>=60.268&&t<63.5)e=1.-smooth((t-60.268)/.012);
    if(t>=66.39&&t<68.39)e*=1.-.70*window(t-66.39,2.,.22,.27);
    // The water takes over the phrase. Reflections go under with them.
    if(t>=98.48&&t<102.8)e*=1.-.94*rise(98.48,98.57,t);
    return e*smooth((120.-t)/.075);
}
