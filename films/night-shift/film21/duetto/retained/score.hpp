#pragma once
#include "instruments.hpp"

struct Note{double beat;int pitch;double length,velocity;};
// The Bellini tune: a rising sixth in the question, a small semitone home.
// Four complete sentences; no note generator and no endlessly cycling ostinato.
inline const vector<Note> bellinis={
 {0,65,.90,.83},{1,69,.42,.72},{1.5,72,.42,.77},{2,74,.62,.83},{2.75,72,.19,.67},{3,69,.42,.73},{3.5,67,.38,.66},
 {4,67,.62,.76},{4.75,70,.19,.68},{5,76,.88,.84},{6,74,.43,.78},{6.5,72,.43,.72},{7,69,.43,.71},{7.5,65,.36,.67},
 {8,70,.91,.81},{9,74,.43,.76},{9.5,77,.40,.83},{10,76,.61,.78},{10.75,74,.19,.68},{11,72,.43,.74},{11.5,70,.39,.66},
 {12,69,.91,.81},{13,72,.43,.73},{13.5,69,.39,.69},{14,67,.61,.70},{14.75,64,.19,.61},{15,65,.86,.75}
};
struct Orchestra {
    Mix& m;Brass cornet,horn,trombone,tuba;Clarinet clarinet;Guitar guitar;BandDrum drum;
    Orchestra(Mix& x):m(x),cornet(x,BrassKind::Cornet,-.24,1.),horn(x,BrassKind::Horn,.33,1.20),trombone(x,BrassKind::Trombone,.13,1.10),tuba(x,BrassKind::Tuba,-.08,1.90),clarinet{x},guitar{x},drum{x}{clarinet.level=.78;}
    void tune(double at,double beat,double from,double until,double v=1.,bool reed=false){
        for(const Note& n:bellinis)if(n.beat>=from&&n.beat<until){
            double t=at+(n.beat-from)*beat,len=n.length*beat;
            if(reed)clarinet.note(t,n.pitch,n.velocity*v,len);
            else cornet.note(t,n.pitch,n.velocity*v,len);
        }
    }
    void harmony(double at,double beat,int bars,double v=1.,bool marching=false,int startBar=0){
        const int bass[8][2]={{41,48},{41,48},{48,43},{48,41},{46,53},{48,43},{41,48},{48,41}};
        const int chords[8][3]={{57,60,65},{57,60,65},{58,60,64},{57,60,65},{58,62,65},{58,60,64},{57,60,65},{58,60,64}};
        for(int b=0;b<bars;b++){
            int k=(b+startBar)%8;double t=at+b*2*beat;
            tuba.note(t,bass[k][0],.80*v,beat*(marching?.51:.57));
            tuba.note(t+beat,bass[k][1],.63*v,beat*.36);
            horn.note(t+.51*beat,chords[k][0],.75*v,beat*.29);
            trombone.note(t+1.51*beat,chords[k][1],.64*v,beat*.29);
            if(marching){drum.bass(t,.62*v);drum.bass(t+beat,.43*v);drum.side(t+.5*beat,.41*v);drum.side(t+1.5*beat,.51*v);}
        }
    }
};

inline void compose(Mix& m){
    Orchestra o(m);
    // Sun on the programme. The guitar sketches the tune before the band arrives.
    o.guitar.note(.18,41,.84,1.35);
    o.guitar.note(.24,65,.94,.58);o.guitar.note(.88,69,.82,.45);o.guitar.note(1.22,72,.83,.52);
    o.guitar.note(1.84,74,.86,.37);o.guitar.note(2.18,72,.69,.37);o.guitar.note(2.48,69,.72,.30);
    // Lido: two clear melodic sentences with a breath for the attention whistle.
    o.tune(3.0,.55,0,4,.94);o.harmony(3.0,.55,2,.74,false,0);
    o.tune(5.82,.55,4,8,.91);o.harmony(5.82,.55,2,.71,false,2);
    o.clarinet.note(8.31,81,.60,.24);o.clarinet.note(8.59,79,.55,.23);o.clarinet.note(8.87,77,.55,.56);
    o.horn.note(8.48,65,.35,.68);o.tuba.note(8.48,41,.49,.55);
    // Tiny second dive, a little quicker and precisely cut before the water.
    o.clarinet.note(17.86,70,.67,.26);o.clarinet.note(18.17,74,.65,.23);o.clarinet.note(18.47,77,.65,.24);
    o.clarinet.note(18.78,76,.64,.42);o.clarinet.note(19.27,72,.59,.41);
    o.horn.note(17.87,62,.40,.24);o.tuba.note(17.88,46,.51,.52);
    o.horn.note(18.79,64,.36,.24);o.tuba.note(18.81,48,.44,.50);
    // One blue towel, and a child who has taken the enterprise seriously.
    o.guitar.note(26.40,41,.69,.70);o.guitar.note(26.47,65,.75,.43);o.guitar.note(27.02,69,.66,.36);o.guitar.note(27.40,72,.65,.45);
    o.tune(28.37,.515,0,8,.79,true);o.tune(32.49,.515,8,16,.80,false);
    o.harmony(28.37,.515,8,.58,false,0);
    o.clarinet.note(34.62,81,.33,.30);o.clarinet.note(34.98,79,.29,.29);
    // Height, consideration, and the wrong-way step have no musical punchline.
    // The father hears the distance at 57.6. His first attempt is interrupted.
    const int running[]={65,69,72,74,72,69,67,70,76};
    for(int k=0;k<9;k++){
        double t=57.62+k*(7./24.);o.cornet.note(t,running[k],.74+.03*(k%3),.218);
        if(k%2==0){o.tuba.note(t,k<4?41:48,.58,.17);o.horn.note(t+.13,k<4?57:58,.40,.075);}
    }
    // Same tune, now a municipal sporting march. Right heels are quarter notes.
    o.tune(63.5,.5,0,16,1.00);o.harmony(63.5,.5,8,.87,true,0);
    // Answering clarinet and sliding tenor add people, not orchestral spectacle.
    const Note countermelody[]={
        {0,81,.43,.45},{.5,79,.40,.40},{1,77,.86,.47},{2,79,.42,.42},{2.5,81,.41,.43},{3,84,.72,.50},
        {4,82,.78,.46},{5,81,.41,.43},{5.5,79,.42,.42},{6,77,.78,.45},{7,76,.38,.40},{7.5,77,.30,.41}};
    for(const auto& n:countermelody)o.clarinet.note(67.5+n.beat*.5,n.pitch,n.velocity,n.length*.5);
    o.trombone.note(68.0,53,.48,.18);o.trombone.note(69.0,55,.46,.18);o.trombone.note(70.0,57,.47,.18);
    // A through-composed extension carries the turn around the pool.
    const Note extension[]={
        {0,72,.88,.82},{1,74,.42,.78},{1.5,76,.42,.81},{2,77,.64,.86},{2.75,76,.18,.70},{3,74,.42,.76},{3.5,72,.41,.73},
        {4,70,.89,.80},{5,74,.43,.77},{5.5,72,.40,.74},{6,69,.88,.79},{7,65,.80,.71},
        {8,67,.42,.71},{8.5,69,.41,.73},{9,70,.80,.76},{10,64,.38,.66},{10.5,65,.44,.73}};
    for(const auto& n:extension)o.cornet.note(71.5+n.beat*.5,n.pitch,n.velocity,n.length*.5);
    o.harmony(71.5,.5,5,.91,true,4);
    o.clarinet.note(71.5,84,.48,.40);o.clarinet.note(72,86,.46,.20);o.clarinet.note(72.25,88,.48,.19);
    o.clarinet.note(73.5,82,.43,.43);o.clarinet.note(74.0,81,.42,.44);o.clarinet.note(74.5,77,.43,.43);
    o.tuba.note(76.5,48,.60,.20);o.drum.bass(76.5,.62);o.tuba.note(77.0,41,.58,.13);o.drum.bass(77.0,.40);
    // No score at the reunion or the small blue towel. Only the programme gets a cadence.
    o.guitar.note(93.13,41,.75,1.05);o.guitar.note(93.20,69,.83,.45);o.guitar.note(93.70,72,.76,.37);
    o.guitar.note(94.02,69,.68,.31);o.guitar.note(94.43,67,.72,.35);o.guitar.note(94.75,64,.56,.24);
    o.guitar.note(95.08,65,.77,.64);o.guitar.note(95.10,53,.61,.60);
}

inline double scoreGate(double t){
    double e=1.;
    if(t>=5.205&&t<5.82)e=1.-smooth((t-5.205)/.025);
    // Whistle arrests players and their tiled reflections, in a physical 12 ms.
    if(t>=60.268&&t<63.5)e=1.-smooth((t-60.268)/.012);
    if(t>=77.16&&t<93.)e=1.-smooth((t-77.16)/.09);
    if(t>=66.50&&t<68.25)e*=1.-.88*window(t-66.50,1.75,.008,.012);
    if(t>=75.75&&t<77.25)e*=1.-.70*window(t-75.75,1.50,.008,.012);
    return e*smooth((96.-t)/.055);
}
