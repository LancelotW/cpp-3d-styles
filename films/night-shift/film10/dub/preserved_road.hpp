#pragma once
#include "preserved_perspective.hpp"

struct RoadFoley {
    Mix&m;
    void impact(double at,int id,double weight,bool metal=false){
        auto p=acoustics::car(at,id,V(.4,.23,0));Random r(uint64_t(at*48000)+id*1913);
        Mode body(metal?106.:73.,.022,.49),chassis(metal?337.:184.,.017,.28),contact(metal?1230.:670.,.009,.13);
        Low rubber(metal?4600.:1800.);Band edge(930.,.71);
        m.source(m.picture.at(at),.24,p.pan,.043*weight*p.level,Bus::Studio,.11,[&](double t){
            double n=r.noise(),e=std::exp(-t/.0042);
            return (body()+chassis()+contact()+.65*rubber(n)*e+.30*edge(n)*e)*window(t,.24,.0008,.055);
        });
    }
    void spit(double at,int id,double v){
        auto p=acoustics::car(at,id,V(.28,.3,-2.08));Random r(0x65786861757374ULL+uint64_t(at*48000));
        Mode belly(id?157.:121.,.027,.42),pipe(id?470.:365.,.014,.23);Low flame(5100.);Band rasp(1970.,.65);
        m.source(m.picture.at(at),.19,p.pan,.061*v*p.level,Bus::Studio,.14,[&](double t){
            double n=r.noise(),e=std::exp(-t/.0095);
            return (belly()+pipe()+.90*flame(n)*e+.52*rasp(n)*e)*window(t,.19,.00045,.065);
        });
    }
    void bypass(double at,double v,double length=.19){
        auto p=acoustics::car(at,1,V(-.3,.55,1.1));Random r(0x7073736874ULL+uint64_t(at*48000));
        Low top(7100.),bottom(800.);Band air(3340.,.78);
        m.source(m.picture.at(at),length,p.pan,.023*v*p.level,Bus::Studio,.05,[&](double t){
            double n=r.noise(),y=top(n);y-=bottom(y);
            double flutter=.35+.65*sq(wave(23.*t-8.*t*t));
            return (.71*y+.6*air(n))*window(t,length,.007,.070)*std::exp(-t*5.5)*flutter;
        });
    }
    void ping(double at,int id,double v,uint64_t seed){
        auto p=acoustics::car(at,id,V(.80,.33,-1.18));Random r(seed);
        Mode a(r.between(1390.,2350.),.006,.30),b(r.between(3500.,5100.),.0024,.12);Low drop(6500.);
        m.source(m.picture.at(at),.055,p.pan,.012*v*p.level,Bus::Studio,.025,[&](double t){return (a()+b()+.37*drop(r.noise())*std::exp(-t/.0013))*window(t,.055,.00012,.018);});
    }
    void lamp(double at,int id){
        auto p=acoustics::car(at,id,V(id?.6:-.6,.72,1.58));Random r(0x6c616d70ULL+id*731);
        Mode relay(id?1770.:2040.,.004,.23),stop(id?690.:870.,.009,.28);
        m.source(m.picture.at(at),.06,p.pan,.013*p.level,Bus::Studio,.05,[&](double t){return (relay()+.32*r.noise()*std::exp(-t/.0016))*window(t,.06,.0001,.018);});
        Low wire(2300.);Band gears(id?610.:760.,1.5),caseSound(id?185.:217.,1.8);double ph=0;
        m.source(m.picture.at(at+.10),.80,p.pan,.024*p.level,Bus::Studio,.075,[&](double t){
            double motor=(id?43.:47.)*(.68+.32*window(t,.80,.12,.13));ph+=motor*dt;
            double n=r.noise(),cycle=ph*3.-floor(ph*3.);
            double brush=std::exp(-cycle/.15)-.15;
            double mesh=wave(ph*13.)+.18*wave(ph*26.+.11);
            double y=.25*brush+.075*mesh+.12*wire(n)*(.50+.50*sq(wave(ph*3.)));
            return (.54*y+.18*gears(y)+.28*caseSound(y))*window(t,.80,.065,.055);
        });
        m.source(m.picture.at(at+.90),.10,p.pan,.019*p.level,Bus::Studio,.06,[&](double t){return (stop()+.25*r.noise()*std::exp(-t/.002))*window(t,.10,.0002,.025);});
    }
};

inline void tires(Mix&m){
    if(!m.use("tires"))return;
    for(int id=0;id<2;id++){
        performance::Grid states(id);Random r(id?0x72656474797265ULL:0x77686974657479ULL);
        Low air(3200.),bass(310.),edge(6300.),drift(17.),distant(7000.);Band tread(id?1170.:990.,.64),squeak(id?1610.:1390.,.89);
        double phase=.13+id*.37;acoustics::Location p0=acoustics::car(0,id,V(.82,.2,-1.15)),p1=p0;
        constexpr int block=240;
        for(int start=0;start<m.n;start+=block){
            int end=min(m.n,start+block);double at=start*dt*98./m.picture.duration;
            int scene=acoustics::shot(at);p0=acoustics::car(at,id,V(.82,.2,-1.15));p1=acoustics::car(end*dt*98./m.picture.duration,id,V(.82,.2,-1.15));
            if(acoustics::shot(end*dt*98./m.picture.duration)!=scene)p1=p0;
            distant.set(clamp(7600./(1.+.022*p0.distance),1050.,7200.));
            for(int i=start;i<end;i++){
                double t=i*dt*98./m.picture.duration,u=double(i-start)/(end-start);auto state=states(t);
                double pan=p0.pan+(p1.pan-p0.pan)*u,level=p0.level+(p1.level-p0.level)*u;
                double motion=rise(.4,3.6,state.speed)*std::pow(clamp(state.speed/35.),1.4);
                double n=r.noise(),surface=air(n);surface-=.70*bass(surface);
                double rolling=(.56*surface+.42*tread(n))*(.72+.22*wave(state.station/.66)+.10*edge(r.noise()));
                double driftAmount=performance::bell(t,29.85,30.30,33.65,34.22)*(id?1.:.72);
                driftAmount+=.44*performance::bell(t,45.05,45.70,48.16,48.85)*(id?1.:.6);
                double panic=id?52.33:52.67,stop=id?56.82:57.58;
                double brake=performance::bell(t,panic,panic+.18,stop-.12,stop);
                double slip=driftAmount*.39+brake;
                phase+=(390.+11.5*state.speed)*(1.+.019*wave(13.7*t)+2.7*drift(n))*dt;
                double abrasion=.095*wave(phase)+.025*wave(2*phase+.08*wave(19*t))+.010*wave(3*phase)+.63*squeak(n)+.37*surface;
                double absPulse=1.-.24*sq(wave((id?12.7:10.8)*t+.1*wave(3.2*t)))*brake;
                double edit=1.;if(scene>0)edit*=smooth(std::abs(t-director::cuts[scene].at)/.0025);
                if(scene<17)edit*=smooth(std::abs(t-director::cuts[scene].end)/.0025);
                double y=distant(.013*rolling*motion+.076*abrasion*slip*absPulse*rise(.12,1.8,state.speed))*level*edit;
                m.world[i].add(y*sqrt(1.-.8*pan),y*sqrt(1.+.8*pan));
                m.worldSend[i].add(y*.12,y*.12);
            }
        }
    }
}
inline void roadsideDetails(Mix&m){
    if(!m.use("foley"))return;RoadFoley f{m};
    for(const auto&s:performance::redShifts){f.impact(s.at,1,.18,true);if(!s.down)f.bypass(s.at+.015,.7);}
    for(const auto&s:performance::whiteShifts)f.impact(s.at,0,.22,true);
    f.bypass(23.70,1.1,.24);f.spit(25.86,0,.14);f.spit(26.82,0,.85);
    // Eight closely spaced rumble bars, front and rear axles across each.
    for(int k=0;k<8;k++){
        double at=13.10+k*.024;f.impact(at,0,.18+(k%3)*.026);
        f.impact(at+.078,0,.13+(k%2)*.025);
    }
    for(auto q:{std::pair<double,int>{37.40,0},{37.66,1}}){f.impact(q.first,q.second,.75,true);f.impact(q.first+.084,q.second,.61,true);}
    f.impact(56.82,1,.21);f.impact(57.58,0,.25);
    Random drops(0x66656e646572ULL);for(int j=0;j<39;j++)f.ping(drops.between(11.,14.),0,drops.between(.3,.8),47000+j*317);
    for(int j=0;j<11;j++)f.ping(drops.between(53.2,57.9),j%2,drops.between(.18,.45),49000+j*331);
    f.lamp(86.30,1);f.lamp(88.05,0);
    f.ping(87.84,1,.16,51001);f.ping(89.37,0,.16,51002);f.ping(90.62,1,.10,51003);
}
