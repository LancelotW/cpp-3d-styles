#pragma once
#include "perspective.hpp"
#include "../intercept/wetbeats.hpp"

struct RoadFoley {
    Mix&m;
    void relay(double at,int id,double level,bool gear=false){
        auto p=acoustics::car(at,id,V(.1,.42,.18));Random r(0x72656c6179ULL+uint64_t(at*48000));
        Mode low(gear?272.:1740.,gear?.013:.0035,gear?.24:.17),high(gear?714.:3210.,.0027,.11);
        Mode caseSound(gear?143.:433.,gear?.021:.012,gear?.31:.14);
        Low contact(gear?2100.:4800.);
        m.source(m.picture.at(at),.075,p.pan,level*p.level,Bus::Studio,.045,[&](double t){
            return (low()+high()+caseSound()+.37*contact(r.noise())*std::exp(-t/(gear?.0032:.0009)))*window(t,.075,.00025,.025);
        });
    }
    void bite(double at,int id){
        auto p=acoustics::car(at,id,V(.75,.2,1.25));Random r(0x6272616b656c6f63ULL);double phase=0;
        Band a(1720.,.72),b(2910.,1.18);Low slow(31.);
        m.source(m.picture.at(at),.43,p.pan,.022*p.level,Bus::World,.10,[&](double t){
            double n=r.noise();phase+=(1620.-440.*rise(.01,.36,t))*(1.+.013*slow(n))*dt;
            double chatter=.72+.28*sq(wave(37.8*t));
            return (.63*a(n)+.30*b(n)+.11*wave(phase)+.035*wave(2.03*phase))*window(t,.43,.012,.19)*chatter;
        });
    }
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
        Mode relay(id?1770.:2040.,.004,.23);
        m.source(m.picture.at(at),.06,p.pan,.013*p.level,Bus::Studio,.05,[&](double t){return (relay()+.32*r.noise()*std::exp(-t/.0016))*window(t,.06,.0001,.018);});
        Low wire(2300.);Band gears(id?610.:760.,1.5),caseSound(id?185.:217.,1.8);double ph=0;
        m.source(m.picture.at(at+.10),.80,p.pan,.054*p.level,Bus::Studio,.21,[&](double t){
            double motor=(id?42.:49.)*(.68+.32*window(t,.80,.12,.13)-.039*wave(t*2.3+id));ph+=motor*dt;
            double n=r.noise(),cycle=ph*3.-floor(ph*3.);
            double brush=std::exp(-cycle/.15)-.15;
            double mesh=wave(ph*13.)+.18*wave(ph*26.+.11);
            double y=.19*brush+.028*mesh+.29*wire(n)*(.43+.57*sq(wave(ph*3.)));
            return (.54*y+.18*gears(y)+.28*caseSound(y))*window(t,.80,.065,.055);
        });
        // The two damped lids reach their rubber stops a tooth apart.
        for(int side:{-1,1}){
            Mode stop((id?205.:254.)+side*11.,.022,.34),arm((id?512.:681.)+side*27.,.008,.19);
            Low seal(1730.);
            m.source(m.picture.at(at+.90+side*(id?.010:.007)),.16,p.pan+.088*side,.041*p.level,Bus::Studio,.29,[&](double t){
                return (stop()+arm()+.53*seal(r.noise())*std::exp(-t/.0052))*window(t,.16,.001,.031);
            });
        }
    }
};

inline void tires(Mix&m){
    if(!m.use("tires"))return;
    for(int id=0;id<2;id++){
        performance::Grid states(id);Random r(id?0x72656474797265ULL:0x77686974657479ULL);
        Low mist(4400.),runoff(770.),drift(23.),slow(4.3),distant(5900.),panPath(8.1),lensGain(6.7);
        Band tire(id?245.:188.,1.48),tread(id?1050.:810.,.78),slipMode(840.,1.93);
        Band treadEdge(2950.,1.63),chatterBody(id?269.:326.,2.03),floor(93.,.99);
        Band treadAir(id?1570.:2120.,1.21),sidewall(131.,1.64),wheelWell(id?1050.:1370.,1.73);
        Low gate(61.),buffer(5220.);
        auto origin=acoustics::car(0,id,V(.82,.2,-1.15));panPath.y=origin.pan;lensGain.y=origin.level;
        double phase=.13+id*.37,second=.19+id*.68,chatter=.56,texture=1.;
        constexpr int block=240;
        for(int start=0;start<m.n;start+=block){
            int end=min(m.n,start+block);
            double at=m.picture.nominal(start*dt),until=m.picture.nominal(end*dt);
            if(at>77.53)break;
            auto p0=acoustics::car(at,id,V(.82,.2,-1.15)),p1=acoustics::car(until,id,V(.82,.2,-1.15));
            int scene=acoustics::shot(at);
            if(acoustics::shot(until)!=scene)p1=p0;
            bool cabin=scene==15||scene==19;
            distant.set(clamp((cabin?2600.:6200.)/(1.+.031*p0.distance),780.,6300.));
            auto base=[&](double speed){return id?331.+12.2*speed:419.+14.9*speed;};
            slipMode.set(base(states(at).speed)*1.16,2.9);
            double perspective=(scene==2&&!id?1.51:scene==9?1.18:cabin?.74:1.);
            if(scene==17)perspective*=1.25+1.22*rise(56.06,56.74,at);
            lensGain.set(scene==17?2.85:6.7);
            for(int i=start;i<end;i++){
                double t=m.picture.nominal(i*dt),u=double(i-start)/(end-start);
                auto s=states(t);
                double pan=panPath(p0.pan+(p1.pan-p0.pan)*u);
                double level=lensGain(perspective*(p0.level+(p1.level-p0.level)*u));
                double n=r.noise(),fine=mist(n),wet=runoff(fine),rough=drift(r.noise()),gust=slow(r.noise());
                // The cars cross the same poorly drained patches. Tread,
                // spray and the tyre cavity turn at very different rates.
                double rotation=s.station/(tau*(id?.315:.305));
                double puddle=rise(.16,1.35,.72*wave(s.station/12.34)+.54*wave(s.station/3.77)+.39*wave(s.station/1.711));
                texture=.9996*texture+.0004*(.92+.27*wave(rotation)+.18*wave(2.51*rotation)+.12*wave(rotation*.27));
                double contact=.91+.20*wave(rotation*2.)+.097*wave(rotation*5.17)+1.3*rough;
                double roll=.83*tire(n)+.56*tread(n)+.94*floor(n);
                double spray=(.59*(fine-wet)+.39*treadEdge(r.noise())+.34*treadAir(n))*(.73+.94*puddle+.65*gust);
                double rolling=texture*contact*roll+spray;
                double motion=rise(.19,3.2,s.speed)*std::pow(clamp(s.speed/35.),1.1);
                if(!id&&t>66.)motion+=.16*rise(.09,1.21,s.speed);
                double driftAmount=performance::bell(t,29.85,30.30,33.65,34.22)*(id?1.:.72);
                driftAmount+=.44*performance::bell(t,45.05,45.70,48.16,48.85)*(id?1.:.6);
                double panic=id?53.34:56.92,stop=id?60.449:61.081;
                double brake=performance::bell(t,panic,panic+.16,stop-.17,stop);
                if(!id)brake=max(brake,.26*performance::bell(t,55.565,55.80,56.88,57.08));
                if(!id)brake=max(brake,.035*performance::bell(t,76.211,76.40,77.28,77.40));
                // Softly modulated tread vibration, split between loaded
                // and relieved wheels. The last half turn dies in wet drag.
                double slip=.38*driftAmount+brake*(id?1.20:1.67);
                double speed=s.speed;
                double flex=.015*wave(10.7*t)+.035*wave(2.1*t+.38*id);
                double frequency=base(speed)*(1.+flex+.84*rough+.72*gust);
                phase+=frequency*dt;
                second+=frequency*(1.053+.05*wave(1.83*t+id)+.67*rough)*dt;
                chatter+=(id?14.1:11.8)*(1.+.089*wave(2.9*t)+2.2*gust)*dt;
                double grab=.68+.32*wave(chatter+.046*wave(chatter*3.1));
                double sing=.158*wave(phase)+.099*wave(2.*phase+.09*wave(chatter))+.102*wave(second);
                // The tread jumps under load. The wheel well receives its
                // rasp with each renewed bite while the carcass judders.
                double hold=.7+.3*wave(chatter+.33*wave(rotation))+.93*gate(n);
                double grit=(.74*wheelWell(n)+.29*buffer(r.noise()))*(1.23-.69*hold);
                double flexure=.82*slipMode(n)+.77*chatterBody(n)+.46*wet+grit+.68*sidewall(n)*hold;
                double friction=sing*rise(.32,3.82,speed)*(.76+.24*grab)+flexure;
                double scuff=friction*(1.-.38*brake*grab)*slip*rise(.04,1.24,speed);
                double y=distant(.029*rolling*motion+.081*scuff*(1.+.47*brake*rise(56.4,59.52,t)))*level;
                double l=y*sqrt(1.-.75*pan),right=y*sqrt(1.+.75*pan);
                m.world[i].add(l,right);m.worldSend[i].add(l*.24,right*.24);
            }
        }
    }
}

// White disappears behind Red's plume. Little sharp drops reach the
// screen before the heavier sheet. The blades slow at the bottom stop.
inline void windscreen(Mix&m){
    Random r(0x676c617373ULL);
    for(int j=0;j<174;j++){
        double hit=54.017+.81*std::pow(r.unit(),1.74);
        double pan=r.between(-.84,.89),power=r.between(.0017,.0115)*(1.25-.64*(hit-54.));
        Mode tap(r.between(610.,1510.),r.between(.0015,.0081),.32);
        Low film(r.between(1700.,5700.));
        m.source(m.picture.at(hit),.054,pan,power,Bus::Studio,.06,[&](double t){
            return (tap()+film(r.noise())*std::exp(-t/.0029))*window(t,.054,.00032,.018);
        });
    }
    for(int side:{-1,1}){
        Band sheet(610.+side*61.,.82),seal(147.,1.7),fan(1710.,1.31);
        Low mass(270.),lump(17.);
        Band spray(2040.,1.02);double grain=.38;
        m.source(m.picture.at(53.963+.018*side),1.07,side*.62,.041,Bus::Studio,.15,[&](double t){
            double n=r.noise(),air=lump(n);
            double sweep=performance::bell(t,0.,.116,.263,.761);
            double flood=performance::bell(t,.054,.122,.358,1.024);
            grain+=(135.+118.*sweep)*(1.+air*1.71+.087*wave(6.13*t))*dt;
            double wiping=(.57*seal(n)+.068*wave(grain)+.17*fan(n))*sweep;
            return (wiping+(.88*sheet(n)+1.17*mass(n)+.24*spray(r.noise()))*flood*(1.+1.64*air))*window(t,1.07,.017,.11);
        });
    }
}

inline void reverseGear(Mix&m){
    if(!m.use("foley"))return;
    // Straight-cut gear mesh, continuously tied to reversing wheel speed.
    // It stops in the toad close-up; there is no warning beeper or drone.
    performance::Grid states(0);Random r(0x72657665727365ULL);Low rough(23.),shade(1850.);Band caseSound(930.,.72),teeth(1760.,.83);
    double phase=.173;constexpr int block=240;
    int first=samples(m.picture.at(66.225)),last=min(m.n,samples(m.picture.at(70.49)));
    for(int start=first;start<last;start+=block){
        int end=min(last,start+block);double a=m.picture.nominal(start*dt),b=m.picture.nominal(end*dt);
        auto p0=acoustics::car(a,0,V(0,.24,.65)),p1=acoustics::car(b,0,V(0,.24,.65));
        if(acoustics::shot(a)!=acoustics::shot(b))p1=p0;
        for(int i=start;i<end;i++){
            double t=m.picture.nominal(i*dt),u=double(i-start)/(end-start);auto state=states(t);
            double n=r.noise();phase+=(240.+105.*state.speed)*(1.+.026*rough(n)+.003*wave(17.3*t))*dt;
            double env=rise(66.225,66.40,t)*(1.-rise(70.23,70.49,t))*rise(.08,.9,state.speed);
            double pan=p0.pan+(p1.pan-p0.pan)*u,level=p0.level+(p1.level-p0.level)*u;
            double chatter=.62+.38*sq(wave(phase*.126+.16*wave(7.1*t)));
            double mesh=(.17*wave(phase)+.097*wave(2.*phase+.07)+.034*wave(3.*phase))*chatter
                      +.71*caseSound(n)+.39*teeth(n)*chatter;
            double y=.012*shade(mesh)*env*level;
            m.world[i].add(y*sqrt(1.-.8*pan),y*sqrt(1.+.8*pan));m.worldSend[i].add(y*.11,y*.11);
        }
    }
}
inline void roadsideDetails(Mix&m){
    if(!m.use("foley"))return;RoadFoley f{m};
    for(const auto&s:performance::redShifts){f.impact(s.at,1,.18,true);if(!s.down)f.bypass(s.at+.015,.7);}
    for(const auto&s:performance::whiteShifts)f.impact(s.at,0,.22,true);
    f.bypass(23.70,1.1,.24);f.spit(25.86,0,.22);f.spit(26.82,0,1.18);f.spit(26.869,0,.30);
    // Eight closely spaced rumble bars, front and rear axles across each.
    for(int k=0;k<8;k++){
        double at=13.10+k*.024;f.impact(at,0,.29+(k%3)*.036);
        f.impact(at+.078,0,.21+(k%2)*.035);
    }
    for(auto q:{std::pair<double,int>{37.40,0},{37.66,1}}){f.impact(q.first,q.second,.75,true);f.impact(q.first+.084,q.second,.61,true);}
    // The final hand-width gap closes in tyre release and idle. No impact.
    windscreen(m);
    f.bite(56.92,0);
    f.relay(wetbeats::amber[0],1,.029);f.relay(wetbeats::amber[1],1,.027);
    f.relay(66.04,0,.028,true);f.relay(73.87,0,.032,true);
    Random drops(0x66656e646572ULL);for(int j=0;j<39;j++)f.ping(drops.between(11.,14.),0,drops.between(.3,.8),47000+j*317);
    for(int j=0;j<11;j++)f.ping(drops.between(54.0,61.0),j%2,drops.between(.18,.45),49000+j*331);
    f.lamp(90.30,1);f.lamp(92.05,0);
    f.ping(91.84,1,.16,51001);f.ping(93.37,0,.16,51002);f.ping(94.62,1,.10,51003);
}
