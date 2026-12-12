#pragma once
#include "roads.hpp"
#include <initializer_list>

// Small hard surfaces. The impact includes the transient friction that
// excites the modes, and a second sound at the limit of the moving part.
struct Mechanics:Location {
    Random r{19870419};
    void impact(double at,double level,double pan,std::initializer_list<std::array<double,3>> modes,
                double press=.0007,Space room=Space::road){
        vector<Mode> body;double length=.085;
        for(auto p:modes){
            body.emplace_back(p[0]*r.between(.975,1.025),p[2],p[1],r.between(-.43,.43));
            length=max(length,p[2]*7.2);
        }
        Low silk(room==Space::cab?6600.:3900.);
        Arrival arrival(room);Random fibre(r.bits());BandNoise strike(2119.,.74),board(629.,.87);
        int first=samples(at);
        for(int j=0;j<samples(length);j++){
            double t=j*dt,n=fibre.noise(),sound=0;
            for(auto &p:body)sound+=p();
            double hard=exp(-t/(.004+press))*strike(n),dull=exp(-t/(.012+press))*board(n);
            double y=silk(.79*sound+.156*hard+.151*dull)*smooth(t/press)*smooth((length-t)/.025);
            arrival.mix(m,first+j,level*y,pan);
        }
    }

    void relay(double at,double pan,double level,Space space){
        impact(at,level,pan,{{312,.39,.018},{791,.45,.0068},{1627,-.43,.0041},{3443,.24,.0029}},.00028,space);
        impact(at+.0098,level*.49,pan,{{477,.63,.0092},{1171,-.41,.0088},{2339,.24,.0035}},.00041,space);
    }

    void clutch(){
        const auto &c=m.picture;
        // A turn of the key, then the starter pinion engaging. The first
        // two firing strokes are locked to the visible bump of the bonnet.
        double t=c.engineCatch();
        impact(t-.653,.022,-.085,{{179,.68,.013},{1114,.43,.006},{2279,-.31,.004}});
        impact(t-.619,.030,-.105,{{124,.42,.036},{320,.41,.015},{817,-.33,.009},{1476,.31,.004}});
        impact(t,.044,-.04,{{67,.71,.053},{141,-.38,.041},{289,.22,.025},{826,.16,.006}},.0018);
        impact(t+.079,.027,-.04,{{75,.65,.038},{162,-.39,.027},{322,.23,.013}},.0020);
        impact(t+.147,.015,-.14,{{376,.28,.034},{775,-.22,.018},{1344,.35,.012}},.0013);
        impact(c.local(21,69),.009,.039,{{191,.34,.024},{713,-.35,.013},{1202,.14,.01}});
        relay(c.truckLights(),-.12,.014,Space::road);
        impact(c.local(21,89),.013,-.138,{{132,.49,.022},{365,-.44,.016},{1008,.23,.01}});
        relay(c.at(26.38),.59,.006,Space::road);
        relay(c.at(27.84),.54,.005,Space::road);
        impact(c.at(27.91),.017,.028,{{112,.58,.047},{219,-.45,.032},{543,.18,.014}},.0034);
        impact(c.at(30.36),.013,.072,{{107,.47,.046},{232,-.41,.029},{507,.16,.016}},.0024);
    }

    void spinUp(bool front){
        const auto &c=m.picture;
        double hit=front?c.noseDown():c.touchdown(),pan=front?.251:-.235;
        // Compression, metalwork and the damped rebound are separate.
        double scale=front?.59:1.;
        impact(hit+.024,.076*scale,pan,{{52,.67,.084},{101,.55,.057},{173,-.47,.055},{289,.24,.031},{664,-.23,.021}},.0023,Space::field);
        impact(hit+.061,.049*scale,pan+.061,{{66,.47,.073},{158,.53,.048},{314,-.41,.032},{539,.31,.016}},.0027,Space::field);
        impact(hit+.139,.022*scale,pan,{{128,.47,.031},{277,.37,.021},{781,.29,.013},{1248,-.14,.009}},.0015,Space::field);
        Random n(front?107493:894021);
        BandNoise rubber(front?1190.:896.,2.5),ice(2231.,1.43),low(391.,1.73);
        Low slip(31.),tone(2400.);
        double bend=.37,len=front?.184:.326;
        double start=c.edit(hit)+.034;
        scene(start,start+len,Space::field,[&](double t){
            double u=t/len,f=n.noise();
            double catchup=rise(0.,.22,u);
            double freq=(front?764.:562.)*(1.3-.38*catchup-.26*rise(.16,.97,u));
            bend+=dt*freq*clamp(1.+.76*slip(f),.9,1.14);
            double scuff=.331*rubber(f)+.265*ice(f)+.32*low(f);
            double strain=(.275*wave(bend)+.094*wave(2*bend+.08))*exp(-sq((u-.278)/.227));
            double y=tone(strain+scuff)*window(t,len,.012,len*.83);
            return std::pair{y*scale*.026,pan};
        });
    }

    void roll(){
        spinUp(false);spinUp(true);
        for(int d:{-1,1}){
            Tyres slush(48932+51*d);Random r(13091+d*117);
            BandNoise spray(1927.,.89),course(257.,1.26);Low gust(8.23);
            double at=m.picture.edit(m.picture.touchdown())+.029;
            scene(at,76.04,Space::field,[&](double t){
                double speed=Rescue::speed(t+Rescue::axle(0)),v=r.noise();
                double thick=clamp(1.+10.1*gust(v),.38,1.68);
                double wash=.12*spray(v)+.21*course(v);
                double y=.68*slush.tread(speed)+thick*wash*exp(-t/1.6);
                double pan=-.235+.125*rise(.3,4.8,t)+d*.086;
                return std::pair{y*.00386*window(t,76.04-at,.062,1.12),pan};
            });
        }
    }

    void score(){
        if(!m.use("mechanics"))return;
        const auto &c=m.picture;
        clutch();
        relay(c.lampsOff(),-.07,.021,Space::cab);
        // The nearest switch can be heard. The answer from the far end of
        // the strip arrives in light, already carried by the five notes.
        relay(c.firstLamp(),-.33,.014,Space::field);
        roll();
        for(int j:{0,1}){
            relay(c.truckFlash(j),-.071,.014,Space::field);
            relay(c.truckFlash(j)+.328,-.074,.0096,Space::field);
        }
    }
};

inline void mechanics(Mix &m){
    Road{{m}}.score();
    Mechanics{{m}}.score();
    headland(m);
}
