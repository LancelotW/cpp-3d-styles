#pragma once
#include "audio.hpp"
#include "bowed.hpp"

// Individually bowed players. A moving Helmholtz-like harmonic kink excites
// different wooden bodies; bow pressure, hair contact and intonation vary.
// No samples, sustained oscillator bank pad or copied musical phrase.
struct Orchestra {
    Mix&m;Random performance{0x43656c6c6f706861ULL};
    struct BowNote {double at,midi,hold,velocity;};
    void string(double at,double midi,double hold,double velocity,double pan,int family=0,int player=0){
        Random r(performance.bits()+player*311),hair(performance.bits());
        double f=hz(midi)*std::exp2(r.between(-3.7,3.7)/1200.),length=hold+.065;
        BowedBody body(f,family,family==2?r.between(.119,.147):r.between(.078,.105),r.between(.963,1.037));
        Low drift(3.3),grain(12.);Band rosin(family==2?1830.:3080.,.75);double vibrato=r.unit(),rate=r.between(5.2,6.2),tilt=r.between(-11.,-4.);
        double arrival=min(.038,hold*.18),release=min(.055,hold*.24);
        double scale=family==2?.056:family==1?.052:.051;
        m.source(m.picture.at(at),length,pan,scale*velocity,Bus::Music,.22,[&](double t){
            double d=drift(r.noise())*75.,p=grain(r.noise())*37.;vibrato+=dt*(rate+.12*d);
            double cents=tilt*std::exp(-t*31.)+1.8*d+(19.0+1.3*p)*smooth((t-.025)/.08)*wave(vibrato);
            double envelope=window(t,length,arrival,release);
            double velocityAt=(.118+.079*velocity)*envelope*(.89+.10*sin(pi*clamp(t/length))+.008*p);
            double y=body.tick(velocityAt,std::exp2(-cents/1200.),3.1+.20*velocity,hair.noise()*.00022*envelope);
            y+=.009*std::sqrt(1./rosin.a)*rosin(hair.noise())*envelope*(.24+.76*std::exp(-t/.045));
            return y*window(t,length,.003,release);
        });
    }
    void section(double at,double note,double hold,double v,int family=0){
        int count=family==0?4:2;
        for(int player=0;player<count;player++){
            double offset=player==0?0:performance.between(.002,.010);
            double pan=family==0?(-.32+.12*player):family==1?(.18+.10*player):(.06+.10*player);
            string(at+offset,note,hold,v*(player?performance.between(.77,.91):1.),pan,family,player);
        }
    }
    void leadLine(double at,double length,const vector<BowNote>&notes){
        if(notes.empty())return;
        double lowest=notes.front().midi;for(const auto&n:notes)lowest=min(lowest,n.midi);
        for(int player=0;player<4;player++){
            Random r(performance.bits()+player*311),hair(performance.bits());
            double detune=r.between(-3.7,3.7),pan=-.32+.12*player,delay=player?(.002+.002*player):0.;
            BowedBody body(hz(lowest-1),0,r.between(.078,.105),r.between(.963,1.037));
            Low drift(3.3),grain(12.);Band rosin(3080.,.75);
            double vibrato=r.unit(),rate=r.between(5.2,6.2),bowVelocity=0.;
            size_t noteIndex=0;
            m.source(m.picture.at(at+delay),length+.065,pan,.050*(player?.82:1.),Bus::Music,.24,[&](double t){
                while(noteIndex+1<notes.size()&&t>=notes[noteIndex+1].at)++noteIndex;
                const auto&n=notes[noteIndex];double local=t-n.at;
                double d=drift(r.noise())*75.,p=grain(r.noise())*37.;vibrato+=dt*(rate+.12*d);
                double midi=n.midi;
                if(noteIndex&&local<.009)midi=notes[noteIndex-1].midi+(midi-notes[noteIndex-1].midi)*smooth(local/.009);
                double cents=detune+1.8*d+(14.2+1.3*p)*wave(vibrato)*smooth(t/.12);
                body.period=SR/hz(midi)-.44;
                double end=noteIndex+1<notes.size()?notes[noteIndex+1].at:length;
                double pressure=.86+.10*sin(pi*clamp(local/max(.05,end-n.at)))+.008*p;
                double target=(noteIndex%2?-1.:1.)*(.118+.079*n.velocity)*pressure;
                target*=window(t,length+.065,.033,.055)*window(local,n.hold,.012,min(.024,n.hold*.19));
                // Continuous string and body state; only the bow reverses.
                bowVelocity+=(target-bowVelocity)*.0038;
                double y=body.tick(bowVelocity,std::exp2(-cents/1200.),3.1+.20*n.velocity,hair.noise()*.00022);
                y+=.011*std::sqrt(1./rosin.a)*rosin(hair.noise())*(.25+.75*std::exp(-local/.034));
                return y*window(t,length+.065,.005,.055)*(.88+.12*n.velocity);
            });
        }
    }
    void pizz(double at,double midi,double hold,double v,double pan,bool harp=false){
        Random r(performance.bits());double f=hz(midi),period=SR/f-.5;
        int size=max(12,int(floor(period))),index=0;double fraction=period-size,a=(1.-fraction)/(1.+fraction),lastX=0,lastY=0;
        vector<double> delay(size);Low excite(harp?5600.:2600.);double pick=harp?r.between(.11,.17):r.between(.28,.36),mean=0;
        for(int j=0;j<size;j++){double u=double(j)/size;delay[j]=((u<pick?u/pick:(1.-u)/(1.-pick))-.5)+(harp?.035:.018)*excite(r.noise())*sq(sin(pi*u));mean+=delay[j];}
        for(auto&x:delay)x-=mean/size;
        lastX=lastY=(delay.back()+delay.front())*.5;
        Low round(harp?5800.:2700.);Band wood(harp?273.:177.,1.3),bridge(harp?710.:510.,.75);double len=hold+.16,previous=delay[0];
        m.source(m.picture.at(at),len,pan,.036*v,Bus::Music,.16,[&](double t){
            int next=index+1==size?0:index+1;double x=delay[index],average=(x+delay[next])*.5;
            double y=a*(average-lastY)+lastX;lastX=average;lastY=y;delay[index]=y*(harp?.998:.9965);index=next;
            double velocity=(x-previous)*SR/(tau*f);previous=x;
            double mute=1.-rise(hold,hold+.13,t);
            return round(.68*x+1.1*velocity+.30*wood(velocity)+.08*bridge(r.noise())*std::exp(-t/.006))*smooth(t/.002)*mute;
        });
    }
    void flute(double at,double midi,double hold,double v,double pan=.02){
        Random r(performance.bits()),wind(performance.bits());double ph=r.unit(),vb=r.unit(),f=hz(midi),len=hold+.065;
        Low drift(3.0),pressure(4.2),warm(6900.);Band jet(3100.,.74),bore(1450.,1.2);
        m.source(m.picture.at(at),len,pan,.008*v,Bus::Music,.29,[&](double t){
            double d=drift(r.noise())*72.,p=pressure(r.noise())*66.;vb+=dt*(5.2+.1*d);
            double e=window(t,len,min(.045,hold*.2),.06);
            ph+=dt*f*std::exp2((1.2*d+3.5*wave(vb)*smooth(t/.18))/1200.);
            double y=wave(ph)+(.18+.045*e)*wave(2*ph+.12)+.052*wave(3*ph+.22)+.016*wave(4*ph+.31);
            y+=.024*std::sqrt(1./jet.a)*jet(wind.noise())*(.2+.8*std::exp(-t/.045));
            return warm(.92*y+.065*bore(y))*e*(.90+.025*p);
        });
    }
    void reed(double at,double midi,double hold,double v,double pan=.08){
        Random r(performance.bits());double ph=r.unit(),f=hz(midi),len=hold+.06;
        Low drift(4.),end(3500.);Band wood(910.,1.2),chiff(1750.,.75);
        m.source(m.picture.at(at),len,pan,.006*v,Bus::Music,.23,[&](double t){
            ph+=f*dt*std::exp2(drift(r.noise())*.055);
            double y=wave(ph)+.30*wave(3*ph+.03)+.10*wave(5*ph+.07)+.031*wave(7*ph+.12)+.045*wave(2*ph);
            return end(y+.12*wood(y)+.012*chiff(r.noise())*std::exp(-t/.025))*window(t,len,min(.04,hold*.2),.05);
        });
    }
    void kettle(double at,double midi,double v){
        Random r(performance.bits());double f=hz(midi);
        Mode a(f,.24,.62),b(f*1.51,.19,.24),c(f*2.04,.13,.14),d(f*2.53,.085,.08);Low felt(1200.);
        m.source(m.picture.at(at),.86,.08,.024*v,Bus::Music,.28,[&](double t){return (a()+b()+c()+d()+.22*felt(r.noise())*std::exp(-t/.006))*window(t,.86,.0016,.18);});
    }
    void cymbal(double at,double v){
        Random r(performance.bits());vector<Mode> modes;
        for(int j=0;j<53;j++){
            double f=(380.*std::pow(1.070,j)+r.between(-22.,22.));
            modes.emplace_back(f,.55-.0047*j,r.between(.018,.037),r.between(0.,tau));
        }
        Band contact(5900.,.55);Low top(12300.);
        m.source(m.picture.at(at),1.30,.30,.037*v,Bus::Music,.34,[&](double t){
            double y=0;for(auto&mode:modes)y+=mode();
            y+=.22*contact(r.noise())*std::exp(-t/.027);
            return top(y)*window(t,1.30,.0035,.24);
        });
    }
};
