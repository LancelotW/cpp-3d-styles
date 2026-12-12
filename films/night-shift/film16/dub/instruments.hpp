#pragma once
#include "aircolumn.hpp"

// An acoustic chamber ensemble made from pressure, damped string modes and
// moving bows. No sampled attacks, recordings, banks or synthesiser presets.
struct PluckedString {
    Mix &m; Random hand{731974}; double pan=-.24, level=1, send=.20;
    void note(double at,double pitch,double velocity,double held=.75){
        double f=hz(pitch)*cents(hand.between(-1.8,1.8));
        double low=clamp((58-pitch)/24.); std::vector<Mode> partials;
        double point=hand.between(.178,.251);
        double pluck=hand.unit();
        Random rasp(7347+samples(at));
        Band nail(1590.+340.*pluck,.83),leather(607.,.89),wash(3010.,1.51);
        Band belly(96.,3.24),flank(183.,2.62),table(345.,2.41),neck(743.,2.14);
        Low silencer(3097.);
        Mode root(153.,.038,.085),peg(424.,.022,.054),board(638.,.036,.026);
        for(int h=1;h<=24;h++){
            double a=sin(pi*h*point)*exp(-h*.043)/pow(double(h),1.137);
            double life=(.546+low*.55)/pow(double(h),.754);
            partials.emplace_back(f*h*sqrt(1.+.000021*h*h),life,a,-.082*h*pluck);
        }
        Mode body(118,.038,.10),wood(294,.014,.045); Random r(hand.bits());
        Band finger(650+f*2,.65); Low mellow(3800); double damp=1;
        double length=held+.60;
        m.source(at,length,pan,.085*velocity*level,Bus::Music,send,[&](double t){
            double y=0;for(auto &v:partials)y+=v();
            if(t>held)damp*=exp(-dt/.065);
            // The finger leaves the string in two stages and damps it
            // again at the end. The top plate radiates more than the
            // bare string at the instant of release.
            double x=rasp.noise(),near=exp(-t/.0107);
            double thumb=.058*norm(finger,r.noise())+.064*norm(nail,x)+.029*norm(wash,x);
            double stop=.019*norm(leather,x)*exp(-sq((t-held-.016)/.021));
            double touch=silencer(thumb*near+stop);
            double low=.197*belly(y)+.193*flank(y);
            double bright=.33*table(y)+.514*neck(y);
            double tone=(.847*y+low+bright)*damp;
            double snap=body()+wood()+root()+peg()+board();
            return mellow(tone+snap+touch)*smooth(t/.00163)*smooth((length-t)/.05);
        });
    }
};

// A moving bow drives two waves travelling to bridge and finger, with
// nonlinear stick/slip friction. The resonating wooden body is independent
// of the string. Adapted from this programme's original C++ string model.
struct BowedString {
    Mix &m; Random hand; double pan,level,send; bool cello;
    BowedString(Mix&mix,uint64_t seed,bool low,double p,double l=1):m(mix),hand(seed),pan(p),level(l),send(.34),cello(low){}
    void phrase(double at,double length,const vector<AirNote>&notes,double velocity=.6,double attack=.23,double release=.46){
        if(notes.empty())return;
        Random r(hand.bits()),rosin(7064+samples(at)+(cello?71:827));
        AirDelay toBridge(4096),toNut(4096);
        Low bridgeLoss(cello?4650.:5900.),nutLoss(12600.),hair(3900.),pressure(19.),bodyTop(3400.),fingerPitch(49.),speed(29.),dc(cello?54.:115.);
        double scale=cello?1.:1.74;
        Band wood(294*scale,2.71),resin(1847*sqrt(scale),1.29),rough(935*scale,1.36);
        Band hairTip(3891*sqrt(scale),1.42);
        Low top(cello?489.:728.),sway(1.91),elbow(4.38),silk(5034.);
        double phrasing=rosin.unit(),colour=rosin.unit();
        Band air(103*scale,4.5),wood1(209*scale,6.8),wood2(401*scale,6.2),wood3(698*scale,4.0),hill(1817*(cello?1.:1.35),1.7);
        for(auto&v:toBridge.data)v=r.noise()*.000003;for(auto&v:toNut.data)v=r.noise()*.000003;
        fingerPitch.y=notes.front().pitch;double phase=hand.unit(),vrate=hand.between(4.71,5.11),detune=hand.between(-1.2,1.2);size_t index=0;
        m.source(at,length,pan,.098*level*velocity,Bus::Music,send,[&](double t){
            while(index+1<notes.size()&&t>=notes[index+1].at)++index;
            double local=t-notes[index].at,key=notes[index].pitch;
            if(index&&local<.025)key=notes[index-1].pitch+(key-notes[index-1].pitch)*smooth(local/.025);
            double drift=76.*sway(rosin.noise()),load=48.*elbow(rosin.noise());
            double vibPhase=vrate*t+phase+.041*wave(.68*t)+.025*wave(.83*t+phrasing);
            double width=(.0054+.0012*wave(.47*t+colour))*rise(.076,.514,local);
            double vib=width*wave(vibPhase),f=hz(fingerPitch(key))*cents(detune+1.74*drift);
            double wander=.00054*wave(.71*t+phase)+.00039*wave(.39*t+.23);
            double period=SR/(f*(1.+vib+wander))-.47;
            double position=(cello?.144:.117)+.0092*wave(.47*t+phrasing)+.004*wave(.88*t+colour);
            double a=toBridge.read(period*position),b=toNut.read(period*(1.-position));
            double bridge=-.9974*bridgeLoss(a),nut=-.9988*nutLoss(b);
            double arc=window(t,length,attack,release),swell=.86+.14*sin(pi*clamp(t/length));
            // At each change of direction the hair slows, takes a
            // little more weight and then slips. Neither the bow nor
            // the resonator resets when a new finger stops the string.
            double bowTime=hand_period()+.16*(phrasing-.5);
            double distance=std::remainder(t+.304+.43*colour,bowTime);
            double reverse=exp(-sq(distance/.078));
            double toNext=index+1<notes.size()?notes[index+1].at-t:2.;
            double phrase=exp(-sq(local/.049))+exp(-sq(toNext/.058));
            double turn=(1.-.283*reverse)*(1.-.181*phrase);
            double effort=(.956+.077*wave(.31*t+.12)+.029*load+.025*drift)*turn;
            double wanted=.174*notes[index].pressure*arc*swell*effort*(1.+.071*pressure(r.noise()));
            double relative=speed(wanted)-(bridge+nut),friction=min(1.,pow(std::abs(relative)*4.7+.72,-4.));
            double bow=relative*friction+hair(r.noise())*.00017*arc;
            toNut.write(clamp(bridge+bow,-1.2,1.2));toBridge.write(clamp(nut+bow,-1.2,1.2));
            double motion=a-dc(a);
            double body=.127*motion+.216*top(motion)+.949*air(motion)+.974*wood1(motion)
                        +.118*wood(motion)+.786*wood2(motion)+.424*wood3(motion)+.279*hill(motion);
            double n=rosin.noise();
            double grain=.00127*norm(resin,n)+.00184*norm(rough,n)+.00077*norm(hairTip,n);
            double draw=.6+.15*load+.1*wave(vibPhase+.16)+.63*reverse+.4*phrase+.84*exp(-t/.149);
            double contact=silk(grain*draw)*window(t,length,.078,.343);
            return (bodyTop(body)*(.971+.037*load+.024*wave(vibPhase))*(1.-.067*reverse-.064*phrase)+contact)*window(t,length,.025,.14);
        });
    }
    double hand_period()const{return cello?2.91:2.37;}
};

// A restrained concert side drum: membrane modes and a finite bank of wire
// contacts, struck with a wooden stick. Every contact stops; there is no bed.
struct SideDrum {
    Mix&m;Random hands{719748};double level=1;
    void hit(double at,double velocity,bool rim=false){
        Random r(hands.bits());double det=hands.between(.975,1.025),length=rim?.09:.24;
        Mode a(187*det,.042,rim?.12:.70),b(299*det,.028,.37),c(394*det,.019,.22),d(612*det,.011,.13),shell(1330*det,.008,rim?.75:.09);
        Band wire(2400,1.0),wire2(5100,.95),stick(3100,.70);Low skin(8200.);
        m.source(at,length,-.05,.049*level*velocity,Bus::Music,.055,[&](double t){
            double n=r.noise();double metal=(.168*norm(wire,n)+.083*norm(wire2,n))*exp(-t/(rim?.009:.047));
            metal*=.69+.29*sq(wave(137*t+.18*wave(49*t)))+.19*wave(59.3*det*t);
            metal*=1.+.17*wave(267*t+.48*wave(91.4*t));
            double contact=.07*norm(stick,n)*exp(-t/.0018);
            double y=(a()+b()+c()+d()+shell())+(rim?.24:1)*metal+contact;
            return skin(y)*smooth(t/.0009)*smooth((length-t)/.025);
        });
    }
    void drag(double at,double velocity){hit(at-.028,velocity*.37);hit(at-.011,velocity*.41);hit(at,velocity);}
};
