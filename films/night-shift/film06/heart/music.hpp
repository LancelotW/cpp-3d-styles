#pragma once
#include "audio.hpp"

// Two planes of string motion coupled through a wooden bridge. Fingertip
// position places real nulls in the spectrum, while a yielding nail takes
// more energy out of the upper modes. The short, bright plane dies away
// before the soft one, so a held note can breathe without a keyboard tail.
inline void guitar(Mix&m,double at,double note,double level,double hold,double pan,uint64_t seed){
    Random r(seed);
    double len=hold+.47, pitch=hz(note+r.between(-.026,.022));
    double bass=1.-rise(44.,62.,note),touch=r.between(.127,.214);
    double air=r.between(.84,1.16),split=r.between(.0012,.00222);
    double scale=r.between(.90,1.06),bridge=r.between(.024,.050);
    // An open string carries longer than a stopped one. The fretting
    // hand rests on the neck during the break at the top of the climb.
    bool open=note==43||note==59||note==64||note==50;
    double length=(.715+.32*bass)*(open?1.13:.91)*r.between(.88,1.08);
    vector<Mode> partial;
    for(int k=1;k<=24&&pitch*k<6420.;k++){
        double f=pitch*k*std::sqrt(1.+(.000035+.000030*bass)*(k*k-1.));
        double a=sin(pi*k*touch)/(k*sin(pi*touch));
        a*=sin(pi*k*bridge)/(k*sin(pi*bridge));
        a*=r.between(.86,1.10)*std::exp(-.081*(k-1)/air);
        double decay=length/(1.+.11*(k-1)+.033*sq(k-1));
        double offset=r.between(-.48,.48)+.047*k;
        partial.emplace_back(f,decay,a*.58,offset);
        partial.emplace_back(f*(1.-split),decay*.47,a*.42,offset+.37);
    }
    // A bridge impulse, the modest air resonance of the box and several
    // asymmetric plate modes. These are excited afresh by every fingertip.
    Band cavity(101.,3.6),board(193.,3.3),back(242.,3.6),rib(386.,2.1);
    Band nail(r.between(1230.,2050.),.79),pad(401.,1.2);
    Low top(4300.),felt(2570.+680.*air);
    double atFinger=r.between(.0031,.0076),rake=r.between(.30,.55);
    // On the low courses use the thumb pad. At the two returns of the
    // tune let the first low G appear under the terrace, then open up.
    double thumb=note==43?.83:1.;
    double strength=level*scale*(.575+.040*bass)*thumb;
    Mode spruce(186.,.027,.107),crossbar(337.,.023,.073),joint(534.,.012,.049);
    Band edge(2640.,.93);
    // The nail excites a short, unpitched displacement at the same time
    // as the pluck. The string period colours it for the first few cycles.
    vector<double> attack(std::max(4,int(std::lround(SR/pitch))));
    Low fingertip(3650.);
    for(auto& v:attack)v=fingertip(r.noise());
    unsigned pickIndex=0;
    double previous=attack.back(),pressure=r.between(.41,.69);
    m.source(m.picture.at(at),len,pan*.8,strength,Bus::Music,.69,[&](double t){
        double v=0.;for(auto& mode:partial)v+=mode();
        double u=r.noise(),stroke=std::exp(-t/.018)*rise(0,.002,t);
        double tap=stroke*(1.02*pad(u)+rake*nail(u)+.24*edge(u));
        tap+=spruce()+crossbar()+joint();
        double displaced=attack[pickIndex];
        attack[pickIndex]=.984*(.64*displaced+.36*previous);
        previous=displaced;
        if(++pickIndex==attack.size())pickIndex=0;
        tap+=displaced*pressure*rise(0.,.003,t)*std::exp(-t/.087);
        double bridgeForce=v*rise(0.,atFinger,t)+tap;
        double wood=.31*cavity(bridgeForce)+.29*board(bridgeForce)+.17*back(bridgeForce)+.23*rib(bridgeForce);
        double damp=1.-rise(hold,hold+.32,t);
        return top(felt(.64*bridgeForce+wood))*damp*window(t,len,.002,.14);
    });
}

// A hand shifting up the wound strings. The irregular little ridges share
// one friction envelope, a sound much nearer than the marathon itself.
inline void shift(Mix&m,double at,double width,double level,uint64_t seed){
    Random r(seed);Band rasp(690.,1.9),wire(1820.,1.1);Low wood(2440.);
    double next=0.,impulse=0.;
    m.source(m.picture.at(at),width,-.10,level*.73,Bus::Music,.31,[&](double t){
        double f=t/width;
        if(t>=next){next=t+r.between(.002,.006)/(.5+sin(pi*f));impulse=r.between(.31,1.);}
        impulse*=.984;
        double n=impulse*r.noise();
        return wood(.91*rasp(n)+.24*wire(n))*window(t,width,.04,.072);
    });
}

inline void compose(Mix&m){
    if(!m.use("music"))return;
    struct Note{double at,pitch,amp,hold,pan;};
    const Note notes[]={
        // A small incomplete sentence. His feet have already found time.
        {36.32,52,.065,2.15,-.25},{36.45,59,.032,1.85,-.12},{36.67,64,.059,1.65,.16},
        {37.64,67,.060,1.70,.18},{39.01,66,.051,1.55,.14},
        {40.13,48,.056,2.20,-.24},{40.23,55,.028,1.90,-.12},{40.41,64,.052,1.42,.17},
        {41.62,59,.059,1.18,.14},{42.45,62,.043,1.38,.17},
        {43.37,45,.061,2.28,-.25},{43.51,57,.033,1.89,-.09},{43.74,64,.057,1.45,.17},
        {44.68,67,.053,1.10,.18},{45.42,69,.045,1.16,.15},
        {46.30,47,.056,1.56,-.23},{46.40,59,.026,1.45,-.10},{46.61,67,.053,.90,.18},
        {47.35,66,.053,.62,.14},
        // The first palms are heard by themselves. Only then does the
        // unfinished sentence find a warmer answer; no marching ostinato.
        {66.34,43,.049,2.65,-.25},{66.51,55,.033,2.10,-.12},{66.72,59,.048,1.82,.12},
        {67.51,64,.056,1.43,.18},{68.54,62,.043,1.64,.14},
        {69.55,47,.049,2.25,-.24},{69.74,57,.027,1.70,-.10},{69.99,59,.036,1.35,.12},
        // No attack over the eyes and chin at 71.19--71.48.
        {71.76,48,.053,2.40,-.23},{71.94,55,.037,2.05,-.09},{72.15,67,.061,2.00,.17},
        {73.46,66,.051,1.46,.15},{74.73,64,.049,1.90,.18},
        {75.53,50,.048,2.40,-.22},{75.61,57,.033,1.95,-.08},{76.05,62,.057,1.90,.16},
        {77.46,59,.049,2.05,.12},
        // Music falls away before the line. The last yards are his own.
        // Afterwards a quiet open-voiced answer, rather than a victory cue.
        {85.23,43,.049,2.75,-.25},{85.46,55,.030,2.30,-.11},{85.68,64,.046,1.85,.17},
        {86.72,62,.040,1.67,.15},{88.35,48,.046,2.65,-.24},{88.50,55,.030,2.10,-.12},
        {88.81,59,.045,1.80,.15},{90.06,57,.049,1.62,.14},
        {91.76,50,.041,2.20,-.24},{91.84,57,.029,1.85,-.10},{92.05,59,.048,1.35,.16},
        {93.25,43,.040,2.25,-.23},{93.34,55,.034,2.22,-.10},{93.49,62,.039,1.95,.12},{93.64,64,.045,1.87,.20}
    };
    shift(m,39.89,.168,.012,515001);shift(m,43.08,.19,.009,515002);
    shift(m,46.07,.142,.010,515003);shift(m,69.35,.155,.009,515004);
    shift(m,75.27,.20,.011,515005);shift(m,88.12,.152,.008,515006);
    int k=0;for(const auto&n:notes)guitar(m,n.at,n.pitch,n.amp,n.hold,n.pan,510003+k++*191);
}
