#pragma once
#include "audio.hpp"

enum class BrassKind{Cornet,Horn,Trombone,Tuba};
// A nonlinear pressure-controlled lip coupled to a finite, reflecting bore.
// The system scales with register; no sample bank, asset or added noise bed.
struct Brass {
    Mix& m;BrassKind kind;Random player;double pan,level,send;
    Brass(Mix& x,BrassKind k,double p,double l=1.):m(x),kind(k),player(210400+int(k)*871),pan(p),level(l),send(.24){}
    void note(double at,double midi,double velocity,double held,double slur=0){
        Random r(player.bits());double target=hz(midi);
        // Compensation measured against the coupled system, never a resampled asset.
        double fundamental=target*cents(-(4.5+.0177*target)+r.between(-1.3,1.3));
        bool bass=kind==BrassKind::Tuba,horn=kind==BrassKind::Horn,slide=kind==BrassKind::Trombone;
        double length=held+.18,attack=(bass?.039:horn?.038:slide?.029:.025)*(1.-.28*slur);
        double rate=r.between(4.7,5.1),vp=r.unit(),phasePressure=r.unit();
        double baseDelay=1.20*SR/fundamental;
        vector<double> bore(int(ceil(baseDelay*1.035))+12);int cursor=0,counter=0;
        double x1=0,x2=0,dc=0,previous=0,shade=0,delay=baseDelay,lastRadiation=0;
        double a1=0,a2=0,lipGain=0,alpha=0,dcLoss=0;
        Low drift(2.9),push(4.2),breath(2400.),bellShade(bass?1550.:horn?3100.:slide?5100.:6900.);
        Band bell(bass?330.:horn?890.:slide?1500.:2350.,.88);
        m.source(at,length,pan,(bass?.135:.170)*level*velocity,Bus::Music,send,[&](double t){
            double wander=drift(r.noise())*20.;
            double vibrato=(bass?2.2:horn?4.0:slide?6.2:13.5)*wave(rate*t+vp)*smooth((t-.075)/.12);
            double frequency=fundamental*cents(vibrato+wander*.75-(bass?2.:horn?3.:slide?5.:11.)*exp(-t/.022));
            if((counter++&15)==0){
                double radius=exp(-pi*frequency/(4.*SR)),cosine=cos(tau*frequency*dt);
                a1=2*radius*cosine;a2=-radius*radius;
                lipGain=.9*(1.-a1-a2);delay=1.20*SR/frequency;
                alpha=-expm1(-tau*frequency*28*dt);dcLoss=exp(-tau*frequency*.09*dt);
            }
            double envelope=window(t,held+.055,attack,min(.078,held*.35+.027));
            double mouth=.60*envelope*(1.+.004*breath(r.noise())+.010*push(r.noise())*12.+.003*wave(2.8*t+phasePressure));
            double read=cursor-delay;while(read<0)read+=bore.size();int i=int(read),j=(i+1)%bore.size();
            double out=bore[i]+(bore[j]-bore[i])*(read-i);shade+=alpha*(out-shade);
            double reflected=.85*shade,z=lipGain*(mouth-reflected)+a1*x1+a2*x2;x2=x1;x1=z;
            double aperture=min(1.,z*z),flow=aperture*mouth+(1.-aperture)*reflected;
            dc=flow-previous+dcLoss*dc;previous=flow;bore[cursor]=dc;if(++cursor==int(bore.size()))cursor=0;
            double radiation=.70*out+(bass?.08:horn?.22:slide?.48:.68)*(out-lastRadiation)*SR/(tau*1100.);lastRadiation=out;
            double body=(bass?1.32:1.16)*radiation+(bass?.09:horn?.18:slide?.24:.34)*bell(radiation);
            return bellShade(body)*smooth(t/.008)*smooth((length-t)/.055);
        });
    }
};

struct Clarinet {
    Mix& m;Random player{210281};double pan=.31,level=1.,send=.22;
    void note(double at,double midi,double velocity,double held){
        Random r(player.bits());double f=hz(midi)*cents(r.between(-.8,.8));
        double delay=.5*SR/f-1.5,len=held+.15;vector<double> bore(int(ceil(delay))+12);int cursor=0;
        Low air(6500.),drift(3.8),radiation(160.),shade(6100.);double filter=0;
        for(size_t i=0;i<bore.size();i++)bore[i]=.002*r.noise();
        double vp=r.unit(),rate=r.between(4.8,5.2);
        m.source(at,len,pan,.14*level*velocity,Bus::Music,send,[&](double t){
            double envelope=window(t,held+.05,.019,.065);
            double vib=.0019*wave(rate*t+vp)*smooth((t-.15)/.24)+.0010*drift(r.noise())*14.;
            double press=.83*envelope*(1.+.006*air(r.noise()));
            double d=delay*(1.+vib),read=cursor-d;while(read<0)read+=bore.size();int i=int(read),j=(i+1)%int(bore.size());
            double out=bore[i]+(bore[j]-bore[i])*(read-i);filter=.40*out+.60*filter;
            double reflected=-.95*filter,diff=reflected-press,opening=clamp(.70-.30*diff,-1.,1.);
            bore[cursor]=press+diff*opening;if(++cursor==int(bore.size()))cursor=0;
            return shade(out-radiation(out))*smooth(t/.009)*smooth((len-t)/.035);
        });
    }
};

struct NylonString {
    vector<double> ring;int cursor=0;double prev=0,apx=0,apy=0,ap,loss;
    NylonString(double f,double decay,Random& r){
        double period=SR/f,total=period-.5;int size=int(total)-1;double fraction=total-size;
        ap=(1.-fraction)/(1.+fraction);loss=exp(-1./(f*decay));ring.resize(size);
        double pick=r.between(.18,.23),mean=0;Low edge(4600.);
        for(int i=0;i<size;i++){
            double x=double(i)/size,triangle=x<pick?x/pick:(1.-x)/(1.-pick);
            ring[i]=edge(.43*(triangle-.5)+.57*r.noise());mean+=ring[i];
        }
        mean/=size;for(auto& v:ring)v-=mean;
    }
    double tick(){double y=ring[cursor],v=.5*(y+prev);prev=y;double z=ap*v+apx-ap*apy;apx=v;apy=z;ring[cursor]=z*loss;if(++cursor==int(ring.size()))cursor=0;return y;}
};
struct Guitar {
    Mix& m;Random player{210605};double pan=-.33,level=1.,send=.12;
    void note(double at,int midi,double velocity,double held=.65){
        Random r(player.bits());double f=hz(midi)*cents(r.between(-.8,.8));NylonString wire(f,1.04,r);
        Band air(105,1.8),top(193,2.7),back(405,2.0),pick(2190,.88);Low warm(5800.);double damp=1,len=held+.45,release=exp(-dt/.065),last=0;
        m.source(at,len,pan,.135*level*velocity,Bus::Music,send,[&](double t){
            double y=wire.tick(),radiation=y+.64*(y-last)*SR/(tau*1500.);last=y;if(t>held)damp*=release;
            double body=.61*radiation+1.14*top(radiation)+.43*back(radiation)+.20*air(radiation);
            double contact=.040*norm(pick,r.noise())*exp(-t/.005);
            return warm(body*damp+contact)*smooth(t/.0010)*smooth((len-t)/.025);
        });
    }
    void chord(double at,std::initializer_list<int> notes,double v,double held=.17){int i=0;for(int n:notes)note(at+.009*i++,n,v*player.between(.85,1.03),held);}
};

struct BandDrum {
    Mix& m;Random r{210999};double pan=.07,level=2.20,send=.12;
    void bass(double at,double v){
        Mode head(72,.105,.73),rim(114,.057,.32,.15),skin(193,.023,.19),mallet(410,.006,.16);
        Low soft(1700.);m.source(at,.48,pan,.055*level*v,Bus::Music,send,[&](double t){return soft(head()+rim()+skin()+mallet())*smooth(t/.0025)*smooth((.48-t)/.03);});
    }
    void side(double at,double v){
        Random n(r.bits());Mode a(184,.034,.37),b(306,.019,.23),c(467,.013,.13);Band wires(3100,.85);Low top(5600.);
        m.source(at,.18,pan+.13,.026*level*v,Bus::Music,send,[&](double t){
            double wire=.045*norm(wires,n.noise())*exp(-t/.024)*(1.-.35*wave(127*t));
            return top(a()+b()+c()+wire)*smooth(t/.0014)*smooth((.18-t)/.025);
        });
    }
}
;
