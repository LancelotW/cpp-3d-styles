#pragma once
#include "audio.hpp"

namespace human {
// Moving oral resonances excited by air and an irregular, lightly voiced
// laryngeal flow. These are finite breaths, not a noise bed or a sung note.
struct Resonance {
    double a=0,b=0,c=0,z1=0,z2=0,normal=1;
    void set(double f,double width){
        double w=tau*f*dt,k=sin(w)*width/(2*f);
        a=k/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);
        normal=sqrt(3./max(a,1e-8));
    }
    double operator()(double x){double y=a*x+z1;z1=z2+b*y;z2=-a*x-c*y;return y*normal;}
};

inline void intake(Mix&m,double at,double len,double strength=1.){
    Random r(0x48656c6442726561ULL);Resonance nose,mouth,throat;
    nose.set(1180.,360.);mouth.set(2370.,610.);throat.set(420.,240.);
    Low top(4100.),uneven(18.);
    m.source(at,len,.075,.014*strength,Bus::Studio,.055,[&](double t){
        double u=t/len,n=r.noise(),pressure=window(t,len,.067,len*.28)*(.42+.58*sin(pi*u));
        return top(.22*nose(n)+.045*mouth(n)+.27*throat(n))*pressure*(.85+.28*uneven(r.noise()));
    });
}

struct TractSection {
    double a=1,b=0,c=0,y1=0,y2=0;
    void set(double f,double bandwidth){
        double r=exp(-pi*bandwidth*dt);
        b=2*r*cos(tau*f*dt);c=-r*r;a=1.-b-c;
    }
    double operator()(double x){double y=a*x+b*y1+c*y2;y2=y1;y1=y;return y;}
};

inline void sigh(Mix&m,double at,double len,double strength=1.,double voiced=.75,double airy=.22,double irregular=.09){
    Random air(0x547265646f665468ULL),larynx(0x654d697374616b65ULL);
    TractSection f1,f2,f3,f4;Resonance airChest,airMouth,airFront;Low flowDC(24.),airColour(4300.),pressureNoise(6.),pitchDrift(3.);
    double phase=.19,cycle=-1,period=1.,force=1.,previous=0,radiation=0,counter=0;
    m.source(at,len,.075,.080*strength,Bus::Studio,.060,[&](double t){
        double u=clamp(t/len),lettingGo=smooth((t-.12)/.45);
        if(int(counter++)%32==0){
            f1.set(650.-85.*u,125.+180.*lettingGo);
            f2.set(1650.-80.*u,180.+290.*lettingGo);
            f3.set(2820.-100.*u,280.+400.*lettingGo);
            f4.set(3600.,410.+400.*lettingGo);
            airChest.set(650.-100.*u,310.);airMouth.set(1680.-100.*u,540.);airFront.set(2810.,970.);
        }
        double f=(236.-61.*smooth(t/.73))*period+pitchDrift(larynx.noise())*10.;
        phase+=dt*f;double now=floor(phase);
        if(now!=cycle){cycle=now;period=larynx.between(1.-irregular,1.+irregular);force=larynx.between(.56,1.19);}
        double p=phase-floor(phase),flow=0.;
        double a=.39,b=.84+.13*lettingGo;
        if(p<a)flow=.5*(1.-cos(pi*p/a));
        else if(p<b)flow=cos(.5*pi*(p-a)/(b-a));
        double voiceWindow=smooth((t-.045)/.045)*(1.-smooth((t-.13)/.34));
        double voicedFlow=flow-flowDC(flow);
        double n=airColour(air.noise());
        double turbulence=airy*(.10*airChest(n)+.065*airMouth(n)+.014*airFront(n))*(.94+.06*flow);
        double source=voiced*voicedFlow*voiceWindow*force;
        double tract=f4(f3(f2(f1(source))));
        radiation=(tract-.97*previous)*13.;previous=tract;
        double envelope=window(t,len,.058,.29)*(.36+.64*exp(-sq((t-.20)/.36)))*(1.-.55*u);
        return (radiation+turbulence)*(1.+.13*pressureNoise(air.noise())*6.)*envelope;
    });
}
}
