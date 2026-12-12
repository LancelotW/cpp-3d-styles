#pragma once
#include "audio.hpp"

// A single plucked string: finite excitation, dispersive fractional delay,
// frequency-dependent loss and a resonating timber body. Nothing sustains it.
struct String {
    vector<double> wire;int at=0;double loss,allpass,prevX=0,prevY=0;
    String(double f,double t60,double pick,double colour,uint64_t seed){
        const double period=SR/f-.5;const int count=max(12,int(floor(period)));
        const double fraction=period-count;
        allpass=(1.-fraction)/(1.+fraction);
        loss=min(.9999,std::exp(-6.907755/(f*t60))/max(.9,cos(pi/count)));
        Random d(seed);Low finger(colour);vector<double> initial(count);
        double mean=0;
        for(int i=0;i<count;i++){initial[i]=finger(d.noise());mean+=initial[i];}
        mean/=count;const int position=max(1,int(count*pick));
        wire.resize(count);double energy=0;
        for(int i=0;i<count;i++){
            const double u=double(i)/count;
            const double displacement=(u<pick?u/pick:(1.-u)/(1.-pick))-.5;
            const double grain=initial[i]-mean-.72*(initial[(i+position)%count]-mean);
            const double x=1.65*displacement+.34*grain;
            wire[i]=x;energy+=x*x;
        }
        const double normal=.44/std::sqrt(max(1e-10,energy/count));
        for(auto &x:wire)x*=normal;
    }
    double operator()(){
        const int next=(at+1==int(wire.size()))?0:at+1;
        const double y=wire[at],x=.5*(wire[at]+wire[next]);
        const double filtered=allpass*(x-prevY)+prevX;prevX=x;prevY=filtered;
        wire[at]=filtered*loss;at=next;return y;
    }
};

struct Player {
    Mix &m;Random hands{0x19691123};
    void breath(double at,int midi,double len,double velocity){
        // One low wooden flute. A finite breath, an unstable jet and an open
        // resonating column; only the revelation borrows this second voice.
        Random air(hands.bits()),motion(hands.bits());
        double phase=.12,vibrato=.31;
        const double f=hz(midi)*std::exp2(hands.between(-1.8,1.8)/1200.);
        Low drift(1.7),pressure(4.1),silk(3750.);
        Band jet(1760.,.81),bore(892.,1.12);
        m.source(at,len,-.17,.038*velocity,true,.43,[&](double t){
            const double a=drift(motion.noise())*133.,p=pressure(motion.noise())*71.;
            vibrato+=dt*(4.62+.13*a);
            const double envelope=window(t,len,.13,.28);
            const double bend=-7.*std::exp(-t*28.)+1.4*a+smooth((t-.26)/.48)*3.8*wave(vibrato);
            phase+=dt*f*std::exp2(bend/1200.);
            const double core=wave(phase)+.16*wave(2*phase+.09)+.065*wave(3*phase+.13)+.023*wave(4*phase+.17);
            const double airSound=.009*std::sqrt(3./jet.a)*jet(air.noise());
            const double shape=.72+.28*smooth(t/(len*.64))+.023*p;
            return silk(core+.071*bore(core)+airSound)*envelope*shape;
        });
    }
    void note(double at,int midi,double velocity,double held=3.0,bool harmonic=false){
        const double f=hz(midi)*std::exp2(hands.between(-1.3,1.3)/1200.);
        const bool bass=midi<48;
        const double life=harmonic?6.3:bass?4.1:3.55;
        const double length=min(held+.65,life*1.37);
        String wire(f,life,harmonic?.19:hands.between(.135,.181),harmonic?2900.:bass?900.:2300.+700.*velocity,hands.bits());
        Band cavity(106.,1.45),back(212.,1.76),top(413.,1.13);
        Low silk(harmonic?4700.:bass?1900.:3900.);
        const double pan=harmonic?.17:clamp((midi-57)*.019,-.25,.26);
        const double volume=velocity*(harmonic?.157:bass?.195:.175);
        double damping=1.;const double damp=std::exp(-dt/(harmonic?.23:.16));
        m.source(at,length,pan,volume,true,harmonic?.53:.34,[&](double t){
            double x=wire();if(t>held)damping*=damp;
            double body=.85*x+.30*cavity(x)+.25*back(x)+.105*top(x);
            return silk(body)*smooth(t/.0034)*damping*smooth((length-t)/.057);
        });
    }
    void wood(double at,int midi,double velocity){
        // Soft mallet on a low timber bar: a small physical pulse, no drum bed.
        const double f=hz(midi);
        Mode a(f,.42,1.),b(f*2.76,.095,.31,.31),c(f*5.40,.041,.12,-.23);
        Low soft(1700.);
        m.source(at,2.1,-.08,.048*velocity,true,.22,[&](double t){
            return soft(a()+b()+c())*smooth(t/.0041)*smooth((2.1-t)/.16);
        });
    }
};

inline void compose(Mix &m){
    if(!m.use("music"))return;
    Player p{m};const auto &c=m.picture;
    auto n=[&](double t,int note,double velocity,double held=3.,bool harmonic=false){p.note(c.at(t),note,velocity,held,harmonic);};
    auto wood=[&](double t,int note,double v){p.wood(c.at(t),note,v);};
    auto theme=[&](double t,double v,int octave=0){
        n(t,62+octave,v,1.38);n(t+.83,65+octave,v*.88,1.17);
        n(t+1.62,64+octave,v*.95,2.18);n(t+3.35,57+octave,v*.86,1.61);
        n(t+4.75,62+octave,v*.94,2.64);
    };

    // D – F – E – A – D. A modest five-note question, answered by people.
    // The opening withholds its last D. The cut in power physically damps
    // the entire acoustic score, including its room, at exactly 10.75 s.
    n(.20,38,.27,5.2);n(.25,57,.23,4.8,true);
    n(1.14,62,.47,1.35);n(2.03,65,.40,1.29);
    n(2.98,64,.43,2.42);n(5.13,57,.34,3.25);
    n(7.31,50,.38,3.25);n(7.36,57,.25,3.0);
    n(8.16,60,.36,2.2);n(9.02,64,.33,2.2);
    // Leave the dying filament, the go-around and the motor unscored.
    n(24.79,50,.34,3.8);
    theme(26.17,.50);n(26.20,38,.26,4.8);
    n(29.57,45,.23,3.5);n(31.13,57,.18,2.2);
    // Two trucks find two edges. There is purpose without a military pulse.
    n(32.38,53,.30,2.4);n(32.43,60,.25,2.4);
    n(33.20,65,.46,1.8);n(34.54,64,.39,1.6);
    n(35.78,62,.43,1.9);n(35.83,43,.26,2.3);
    n(37.16,57,.25,1.9);
    // The enormous turn is allowed to disappear. Hush from 41 to 43.2.
    n(38.46,69,.20,2.0,true);
    // A fuse of headlamps across the hillside completes the small tune.
    n(43.54,48,.29,3.4);theme(43.72,.49);
    n(45.83,46,.24,2.6);n(47.74,45,.27,2.6);
    p.breath(c.at(44.46),57,c.at(1.48),.31);
    p.breath(c.at(46.68),60,c.at(1.23),.32);
    p.breath(c.at(48.40),62,c.at(.79),.29);
    n(49.04,74,.18,1.7,true);
    // The waiting radio and darkness have no underscoring.
    wood(54.06,38,.55);wood(54.66,38,.33);
    // The lamps lift the tune one octave; their bodies still make the light.
    p.note(c.firstLamp(),50,.35,4.2);p.note(c.firstLamp(),74,.33,1.55,true);
    n(55.9166666667,77,.31,1.5,true);
    n(56.7083333333,76,.35,2.1,true);n(56.36,46,.30,3.4);
    n(57.67,69,.31,2.3,true);n(57.72,53,.28,3.3);
    p.note(c.lastLamp(),74,.40,3.8,true);
    n(58.87,43,.32,3.8);n(59.00,59,.25,3.7);n(59.12,62,.30,3.6);
    p.breath(c.at(55.13),62,c.at(.74),.45);
    p.breath(c.at(55.96),65,c.at(.72),.41);
    p.breath(c.at(56.76),64,c.at(.91),.45);
    p.breath(c.at(57.74),57,c.at(1.02),.37);
    p.breath(c.at(58.91),62,c.at(2.37),.45);
    // The approach gathers just a little momentum, then leaves the contact.
    n(61.21,50,.27,3.0);n(62.23,62,.49,1.18);
    n(62.92,65,.43,1.16);n(63.70,64,.46,1.91);
    n(63.76,43,.31,3.0);n(65.15,57,.36,1.42);
    n(66.07,62,.46,1.28);n(66.89,65,.38,1.2);
    n(67.69,64,.36,1.5);n(67.75,45,.27,2.0);
    // No victory fanfare. A warmer inversion, a little weight leaving it.
    // Wait until the smaller tyre has taken its share of the weight.
    p.note(c.noseDown()+.209,43,.32,4.4);p.note(c.noseDown()+.279,59,.28,4.3);
    p.note(c.noseDown()+.369,62,.31,4.2);
    n(72.01,65,.43,1.9);n(73.19,64,.36,2.0);
    n(73.82,50,.26,3.7);n(74.86,57,.29,2.8);
    // One question in two lamps, answered by two lamps. The five-note motif
    // is stretched across the whole farewell, ending in a plain open fifth.
    n(76.62,74,.26,3.9,true);
    p.note(c.planeFlash(0),77,.23,2.1,true);
    p.note(c.planeFlash(1),76,.22,2.4,true);
    p.note(c.truckFlash(0),69,.23,2.1,true);
    p.note(c.truckFlash(1),74,.27,6.25,true);
    n(84.62,38,.19,5.4);n(84.69,57,.17,5.3);
}
