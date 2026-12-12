#pragma once
#include "performance.hpp"

struct Delay {
    vector<double> data;int at=0;
    explicit Delay(int n):data(n){}
    double tap(int back)const{int q=at-back;while(q<0)q+=int(data.size());return data[q];}
    void put(double x){data[at]=x;if(++at==int(data.size()))at=0;}
};

// The red rotary and the white twin cam both fire twice per shaft turn.
// Keep phase through every shift and lens change. A variation in the
// duration of a pressure pulse cannot introduce another firing event.
struct EngineAudio {
    static constexpr double preroll=1.5;
    vector<float> exhaust,intake;
    int id;double duration;
    explicit EngineAudio(int identity,double seconds):exhaust(samples(seconds*102./98.+preroll)),intake(exhaust.size()),id(identity),duration(seconds){perform();}
    static double pulse(double u,bool rotary){
        auto port=[&](double t,double rise,double decay){
            t-=floor(t);return (std::exp(-t/decay)-std::exp(-t/rise))*smooth((1.-t)/.19);
        };
        double front=port(u,rotary?.022:.014,rotary?.158:.119);
        return 1.47*front-.31*port(u-.196,.041,.165)+(rotary?.19:.095)*port(u-(rotary?.42:.31),.018,.085);
    }
    void perform(){
        performance::Grid grid(id);Random random(id?0x726f74617279ULL:0x7477696e63616dULL);
        constexpr int tableSize=8192;
        std::array<double,tableSize+1> pressure{};
        double mean=0;
        for(int j=0;j<tableSize;j++){pressure[j]=pulse(double(j)/tableSize,id);mean+=pressure[j];}
        mean/=tableSize;for(auto&v:pressure)v-=mean;pressure[tableSize]=pressure[0];
        auto shape=[&](double p){
            p-=floor(p);double q=p*tableSize;int k=int(q);
            return pressure[k]+(pressure[k+1]-pressure[k])*(q-k);
        };
        Delay manifold(642),inlet(271);
        Band block(id?185.:144.,1.09),chamber(id?484.:367.,1.87),pipe(id?1107.:813.,1.18),port(id?2140.:1730.,1.3);
        Band intakeLow(id?310.:247.,1.12),intakeMid(id?756.:537.,1.66),intakeHigh(id?1590.:1250.,1.08);
        Band exhaustGas(id?1540.:1210.,.67),gasBody(id?577.:419.,.74),compressor(2740.,.78);
        Band runner(id?661.:522.,1.08),suction(id?2220.:1820.,.83),bellows(id?278.:202.,.66);
        Band mechanism(id?890.:1530.,1.91),inletAir(id?1380.:1040.,.81),crankcase(id?131.:98.,1.4);
        Low exhaustShade(3100.),inletShade(id?2800.:3400.),slow(6.),torque(22.),dust(3870.),dc(27.);
        Low running(3.8),spool(3.1),hesitation(14.),caseShade(730.);
        double phase=id?.271:.083,crank=.04,strength=1.,width=0.,lastFire=floor(phase);
        double nextGain=1.,oldGain=1.,combustion=1.,whistle=.5,flywheel=0.;
        constexpr double cylinders[]={1.16,.87,1.09,.90};
        for(int i=0;i<int(exhaust.size());i++){
            double seconds=i*dt-preroll,story=seconds*98./duration;auto s=grid(story);
            double n=random.noise(),swirl=torque(random.noise()),drift=slow(n);
            double idle=1.-rise(1150.,2550.,s.rpm);
            double load=hesitation(s.load),vacuum=running(load);
            double jitter=drift*(.177+.58*idle)+.0029*wave(story*.77)+swirl*.041;
            double rpm=s.rpm*(1.+jitter+.017*wave(phase-.112)+.011*idle*wave(.41*story+.12*id));
            phase+=rpm/30.*dt;crank+=rpm/60.*dt;
            if(floor(phase)!=lastFire){
                lastFire=floor(phase);int cylinder=int(lastFire)%4;
                oldGain=nextGain;
                nextGain=(id?(cylinder%2?.933:1.067):cylinders[cylinder])*random.between(.89,1.11);
                // At closed throttle occasionally a cylinder clears late.
                if(idle>.7&&random.unit()<(id?.096:.06))nextGain*=random.between(.46,.78);
                width=random.between(-.026,.027);
                combustion=random.between(.88,1.12);
            }
            double fraction=phase-floor(phase);
            strength=oldGain+(nextGain-oldGain)*rise(0.,.036,fraction);
            double section=fraction+width*wave(fraction);
            double fire=shape(section)*strength;
            // Gas and induction air are modulated by the open port. The
            // exhaust has a body even at idle and a harder edge under load.
            double aperture=.22+.78*sqrt(max(0.,fire));
            double gas=(.57*exhaustGas(n)+1.19*gasBody(random.noise()))*aperture*combustion;
            double breathing=caseShade(random.noise());
            double ex=fire*(.51+.21*load)+gas*(.47+.93*load)+.19*breathing;
            double m1=manifold.tap(id?154:127),m2=manifold.tap(id?281:218);
            double reflected=.36*m1-(id?.26:.17)*m2+.13*manifold.tap(id?369:469);
            manifold.put(ex-.14*m2);
            double column=ex+reflected;
            double body=.28*column+.31*block(column)+.33*chamber(column)
                        +(.17+.30*load)*pipe(column)+.31*port(column);
            double bark=std::tanh((id?1.68:1.56)*body);
            // Valve train, crank and clutch all follow the same shaft. The
            // low rotation is strongest just as the transmission takes load.
            double crankNoise=crankcase(fire+.54*breathing);
            double firing=wave(crank+.047*wave(phase));
            double low=(id?.089:.114)*firing+.38*crankNoise+.022*wave(phase+.17);
            flywheel+=.025*(low-flywheel);
            bark+=flywheel+.046*dust(random.noise())*aperture*(.24+.76*load);
            double breath=shape(phase+.43+.017*swirl)*(.37+.39*load);
            breath+=1.09*inletAir(random.noise())*(.23+.77*load)*(.51+.49*aperture);
            double flow=breath+.32*inlet.tap(id?117:159)-.23*inlet.tap(id?213:239);
            inlet.put(breath);
            double growl=.42*flow+.36*intakeLow(flow)+.57*intakeMid(flow)+.51*intakeHigh(flow);
            // Airbox and runner resonance swell when the driver opens the
            // butterfly. The second car's answer should have a chest, even
            // heard through an intake grille from the other lane.
            double surge=rise(.03,.49,load)*(1.-rise(3300.,4330.,s.rpm));
            double flap=.54+.46*wave(phase+.11);
            double air=.82*runner(breath)+.44*suction(n)*flap+bellows(column)*.85;
            growl+=air*(.26*load+.95*surge);
            double boost=spool(s.load*rise(2100.,6000.,s.rpm));
            whistle+=(1210.+1490.*boost+42.*drift)*dt;
            double jet=(.27*compressor(random.noise())+.015*wave(whistle))*boost*(id?1.:.12);
            double valves=mechanism(n)*sq(sq(max(0.,wave(crank*(id?3.:4.)+.13))))*(id?.069:.21);
            double level=s.run*(.135+.865*std::sqrt(max(0.,load)))*(1.+.058*swirl);
            level*=1.+.67*surge;
            if(i%120==0)exhaustShade.set(690.+(id?4730.:4190.)*std::sqrt(max(0.,.68*load+.32*vacuum)));
            double tail=exhaustShade(bark);tail-=dc(tail);
            exhaust[i]=float(tail*level);
            intake[i]=float(inletShade(growl*(.67+.33*load)+jet+valves)*level);
        }
    }
    double read(const vector<float>&v,double sample)const{
        if(sample<0||sample>=double(v.size()-1))return 0.;
        int j=int(sample);double u=sample-j;return v[j]+(v[j+1]-v[j])*u;
    }
};
