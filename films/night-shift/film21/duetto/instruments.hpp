#pragma once
#include "audio.hpp"

enum class BrassKind{Cornet,Horn,Trombone,Tuba};
// A nonlinear pressure-controlled lip coupled to a finite, reflecting bore.
// The system scales with register; no sample bank, asset or added noise bed.
struct Brass {
    Mix& m;BrassKind kind;Random player;double pan,level,send;
    Brass(Mix& x,BrassKind k,double p,double l=1.):m(x),kind(k),player(210400+int(k)*871),pan(p),level(l),send(.46){}
    void note(double at,double midi,double velocity,double held,double slur=0){
        Random r(player.bits());double target=hz(midi);
        // Compensation measured against the coupled system, never a resampled asset.
        double fundamental=target*cents(-(4.5+.0177*target)+r.between(-1.3,1.3));
        bool bass=kind==BrassKind::Tuba,horn=kind==BrassKind::Horn,slide=kind==BrassKind::Trombone;
        double length=held+.18,attack=(bass?.039:horn?.038:slide?.029:.025)*(1.-.28*slur)*r.between(.86,1.16);
        double rate=r.between(4.7,5.1),vp=r.unit(),phasePressure=r.unit();
        double catchPitch=(bass?7.:horn?9.:slide?21.:29.)*r.between(.64,1.22)*(1.-.53*slur);
        double sigh=r.between(.024,.092),riseTime=r.between(.13,.22);
        Band lip(bass?620.:horn?910.:1780.,1.15),air(bass?1100.:2550.,.78);
        Random jet(player.state^0x19a2);
        double baseDelay=1.20*SR/fundamental;
        vector<double> bore(int(ceil(baseDelay*1.035))+12);int cursor=0,counter=0;
        double x1=0,x2=0,dc=0,previous=0,shade=0,delay=baseDelay,lastRadiation=0;
        double a1=0,a2=0,lipGain=0,alpha=0,dcLoss=0;
        Low drift(2.9),push(4.2),breath(2400.),bellShade(bass?1850.:horn?3400.:slide?4750.:4170.);
        Band bell(bass?330.:horn?890.:slide?1500.:2350.,.88);
        m.source(at,length,pan,(bass?.135:.170)*level*velocity,Bus::Music,send,[&](double t){
            double wander=drift(r.noise())*20.;
            double vibrato=(bass?2.2:horn?4.0:slide?6.2:10.8)*wave(rate*t+vp)*smooth((t-.075)/riseTime);
            double bend=catchPitch*exp(-t/.038)+(bass?3.:6.)*rise(held-.025,held+.044,t);
            double frequency=fundamental*cents(vibrato+wander*1.70-bend);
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
            double radiation=.70*out+(bass?.12:horn?.24:slide?.50:.55)*(out-lastRadiation)*SR/(tau*1100.);lastRadiation=out;
            double body=(bass?1.32:1.16)*radiation+(bass?.13:horn?.20:slide?.24:.29)*bell(radiation);
            double n=jet.noise(),edge=.55*norm(lip,n)+.35*norm(air,n);
            double tongue=(.008+.022*(1.-slur)*exp(-t/.030))*edge*envelope;
            double phrase=1.+.045*wave(2.83*t+phasePressure)-sigh*rise(.06,held+.04,t);
            return bellShade(body*phrase+tongue)*window(t,length,.008,.055);
        });
    }
};

struct Clarinet {
    Mix& m;Random player{210281};double pan=.43,level=1.,send=.43;
    void note(double at,double midi,double velocity,double held){
        Random r(player.bits());double f=hz(midi)*cents(r.between(-.8,.8));
        double delay=.5*SR/f-1.5,len=held+.15;vector<double> bore(int(ceil(delay))+12);int cursor=0;
        Low air(6500.),drift(3.8),radiation(160.),shade(5300.);double filter=0;
        Random reed(player.state^0x7172);Band jet(2580.,.85);
        for(size_t i=0;i<bore.size();i++)bore[i]=.002*r.noise();
        double vp=r.unit(),rate=r.between(4.8,5.2);
        m.source(at,len,pan,.14*level*velocity,Bus::Music,send,[&](double t){
            double envelope=window(t,held+.05,.024,.069);
            double vib=.0033*wave(rate*t+vp)*smooth((t-.10)/.20)+.0017*drift(r.noise())*14.+.008*exp(-t/.040);
            double press=.83*envelope*(1.+.006*air(r.noise()));
            double d=delay*(1.+vib),read=cursor-d;while(read<0)read+=bore.size();int i=int(read),j=(i+1)%int(bore.size());
            double out=bore[i]+(bore[j]-bore[i])*(read-i);filter=.40*out+.60*filter;
            double reflected=-.95*filter,diff=reflected-press,opening=clamp(.70-.30*diff,-1.,1.);
            bore[cursor]=press+diff*opening;if(++cursor==int(bore.size()))cursor=0;
            double edge=(.012+.026*exp(-t/.035))*norm(jet,reed.noise())*envelope;
            double breath=1.+.057*wave(2.15*t+vp)-.11*rise(.08,held+.05,t);
            return shade((out-radiation(out))*breath+edge)*window(t,len,.009,.035);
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
    Mix& m;Random player{210605};double pan=-.21,level=1.,send=.30;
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
    Mix& m;Random r{210999};double pan=.04,level=2.20,send=.39;
    void bass(double at,double v){
        double pressure=r.between(.981,1.019);
        Mode head(72*pressure,.121,.73),rim(114*pressure,.069,.38,.15),skin(193,.029,.24),mallet(537,.009,.24);
        Band felt(1280.,.72);Low soft(2400.);
        m.source(at,.53,pan,.061*level*v,Bus::Music,send,[&](double t){
            double thwack=.16*norm(felt,r.noise())*exp(-t/.007);
            return soft(head()+rim()+skin()+mallet()+thwack)*window(t,.53,.0018,.043);
        });
    }
    void side(double at,double v){
        Random n(r.bits());double k=n.between(.976,1.027);
        Mode a(184*k,.047,.37),b(306*k,.029,.26),c(467*k,.019,.18);
        Band wires(3100,.85),rim(1390.,1.3);Low top(6900.);
        m.source(at,.24,pan+.19,.081*level*v,Bus::Music,send,[&](double t){
            double wire=.25*norm(wires,n.noise())*exp(-t/.042)*(1.-.24*wave(127*k*t));
            double stick=.25*norm(rim,n.noise())*exp(-t/.007);
            return top(a()+b()+c()+wire+stick)*window(t,.24,.0012,.031);
        });
    }
}
;
