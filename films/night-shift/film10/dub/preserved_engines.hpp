#pragma once
#include "preserved_performance.hpp"

struct Delay {
    vector<double> data;int at=0;
    explicit Delay(int n):data(n){}
    double tap(int back)const{int q=at-back;while(q<0)q+=int(data.size());return data[q];}
    void put(double x){data[at]=x;if(++at==int(data.size()))at=0;}
};
struct EngineAudio {
    static constexpr double preroll=1.5;
    vector<float> exhaust,intake;
    int id;double duration;
    explicit EngineAudio(int identity,double seconds):exhaust(samples(seconds+preroll)),intake(exhaust.size()),id(identity),duration(seconds){perform();}
    static double pulse(double phase,bool rotary){
        phase-=floor(phase);
        auto g=[&](double p,double w){double d=phase-p;d-=floor(d+.5);return std::exp(-sq(d/w));};
        double blowdown=std::exp(-phase/(rotary?.115:.074))-std::exp(-phase/(rotary?.012:.0065));
        return 1.30*blowdown+(rotary?.14:.08)*g(rotary?.435:.31,rotary?.016:.010);
    }
    void perform(){
        performance::Grid grid(id);Random random(id?0x726f74617279ULL:0x7477696e63616dULL);
        constexpr int tableSize=8192;std::array<double,tableSize+1> pressure{};
        double mean=0;for(int j=0;j<tableSize;j++){pressure[j]=pulse(double(j)/tableSize,id);mean+=pressure[j];}
        mean/=tableSize;for(auto&v:pressure)v-=mean;pressure[tableSize]=pressure[0];
        auto shape=[&](double p){p-=floor(p);double q=p*tableSize;int k=int(q);return pressure[k]+(pressure[k+1]-pressure[k])*(q-k);};
        Delay manifold(401),inlet(271);
        Band caseLow(id?151.:132.,1.5),caseBody(id?409.:347.,1.25),pipe(id?1170.:895.,.86),port(id?2570.:2110.,.75);
        Band intakeLow(id?285.:237.,1.17),intakeMid(id?710.:572.,1.28),intakeHigh(id?1590.:1270.,.87);
        Band combustion(id?1860.:2450.,.65),gasBody(id?710.:570.,.58),compressor(2980.,.64),mechanism(id?930.:1730.,1.7),inletAir(id?1380.:1090.,.64);
        Low exhaustShade(id?8900.:8600.),inletShade(id?2700.:3400.),slow(7.),torque(11.),wind(6800.),grit(4100.),dc(34.),fundamental(id?340.:390.),inletFundamental(340.),pulseChaos(160.),portChaos(86.);
        double phase=id?.271:.083,crank=0.,strength=1.,width=1.,lastFire=floor(phase),vibration=0.,previousFire=0.;
        const double cylinders[]={1.04,.87,1.11,.94};
        for(int i=0;i<int(exhaust.size());i++){
            double t=i*dt-preroll,story=t*98./duration;auto s=grid(story);
            double n=random.noise(),jitter=slow(n)*.028,flutter=torque(random.noise())*.8;
            double rpm=s.rpm*(1.+jitter+.0012*wave(.71*story+.2)+.014*wave(phase-.18));
            phase+=rpm/60.*2.*dt;crank+=rpm/60.*dt;
            if(floor(phase)!=lastFire){
                lastFire=floor(phase);int cylinder=int(lastFire)%4;
                strength=(id?(cylinder%2?.955:1.045):cylinders[cylinder])*random.between(.86,1.14);
                width=random.between(.78,1.26);
            }
            double power=.13+.87*s.load;
            double turbulenceRate=.01+.99*rise(1300.,4000.,s.rpm),fraction=phase-floor(phase);
            double narrow=shape(fraction*width+pulseChaos(random.noise())*(id?.31:.43)*turbulenceRate);
            double tail=id?.27:.20,attack=id?.034:.022;
            double broad=1.5*(std::exp(-fraction/tail)-std::exp(-fraction/attack)-tail*(1.-std::exp(-1./tail))+attack*(1.-std::exp(-1./attack)));
            double idle=1.-rise(1400.,2800.,s.rpm);
            double fire=(narrow*(1.-idle)+broad*idle)*strength;
            double exhaustFlow=fire*(.56+.44*s.load);
            double inFlow=shape(phase+.43+portChaos(random.noise())*.34*turbulenceRate)*(.35+.65*s.load);
            double contact=(.19+.81*sqrt(max(0.,fire)));
            double turbulent=(.75*combustion(n)+.60*gasBody(random.noise()))*contact*(.25+5.15*s.load);
            double ex=exhaustFlow+turbulent;
            double manifoldWave=ex+(id?.34:.49)*manifold.tap(id?159:137)+(id?-.23:.21)*manifold.tap(id?263:241)+.13*manifold.tap(id?327:359);
            manifold.put(ex);
            double velocity=(fire-previousFire)/(max(18.,rpm/30.)*dt)*(id?.018:.014);previousFire=fire;
            double formed=.28*manifoldWave+.95*velocity+.08*caseLow(manifoldWave)+.16*caseBody(manifoldWave)+.40*pipe(manifoldWave)+.31*port(manifoldWave);
            double bark=std::tanh((id?1.85:1.73)*formed);
            bark+=.038*grit(random.noise())*contact*power;
            double inletFlow=inFlow+.31*inlet.tap(id?117:159)-.16*inlet.tap(id?213:239);inlet.put(inFlow);
            double growl=.60*(.31*inletFlow+.23*intakeLow(inletFlow)+.65*intakeMid(inletFlow)+.57*intakeHigh(inletFlow));
            growl+=2.4*inletAir(random.noise())*s.load*(.45+.55*contact);
            growl-=.70*inletFundamental(growl);
            double jet=compressor(wind(random.noise()))*s.load*(id?.50:.035);
            double valves=mechanism(n)*std::pow(max(0.,wave(crank*(id?3.:4.)+.13)),6.)*(id?.045:.35)*(.30+.70*s.load);
            vibration+=dt*(id?19.3:14.7);
            double idleLump=1.+(id?.16:.075)*wave(vibration)*(1.-rise(1100.,1900.,s.rpm));
            double level=s.run*(.11+.89*std::sqrt(s.load))*(1.+.035*flutter)*idleLump;
            if(i%240==0)exhaustShade.set(1100.+(id?7800.:7500.)*std::pow(s.load,.55));
            double body=exhaustShade(bark);body-=.78*fundamental(body);body-=dc(body);
            exhaust[i]=float(body*level);
            intake[i]=float(inletShade(growl*(.55+.45*s.load)+jet+valves)*level);
        }
    }
    double read(const vector<float>&v,double sample)const{
        if(sample<0||sample>=double(v.size()-1))return 0.;int j=int(sample);double u=sample-j;return v[j]+(v[j+1]-v[j])*u;
    }
};
