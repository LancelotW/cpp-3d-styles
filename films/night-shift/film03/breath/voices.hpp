#pragma once
#include "audio.hpp"

// Original chamber voices: one bowed gut string and one little column of reed
// air. Each is a single player with pressure, breath and endings, not a pad.
struct Voices {
    Mix &m;Random hand{0x7365636f6e64696dULL};
    void bowedModes(double at,double midi,double len,double v,double pan=-.20){
        Random motion(hand.bits()),hair(hand.bits());
        const double f=hz(midi)*std::exp2(hand.between(-1.4,1.4)/1200.),edge=hand.between(.117,.143);
        const int count=min(37,int(6900./f));double harmonic[38]={},bridge[38]={};
        for(int j=1;j<=count;j++){
            double fr=f*j,body=.65+.70*std::exp(-sq((fr-268.)/78.))+.37*std::exp(-sq((fr-442.)/101.))+.26*std::exp(-sq((fr-562.)/66.))+.28*std::exp(-sq((fr-1440.)/410.));
            harmonic[j]=hand.between(.94,1.06)*body*sin(j*pi*edge)/(j*pi*edge)*std::pow(j,-.69)/(1.+sq(fr/2050.));
            // The bridge passes considerably more of the slip edge in the
            // first part of the stroke than when the bow is travelling freely.
            double hill=1.12*std::exp(-sq((fr-2200.)/776.))+.46*std::exp(-sq((fr-982.)/271.));
            bridge[j]=(.65+hill)*(.69+.31*std::cos(pi*j*edge))*
                smooth((j-1.)/2.5)*std::pow(j,-.88)/(1.+sq(fr/3950.));
        }
        Low movement(14.),grain(7.),drag(4.),slow(1.1),silk(5600.);
        Band rasp(1800.,.88),res(430.,1.87),friction(1960.,.95),rib(270.,2.8);
        Band hairGrip(827.,1.44),knuckle(2810.,1.87);
        Random player(uint64_t(samples(at))^0x426f7748696c6cULL);
        double bite=player.between(.048,.12),weight=player.between(.81,1.17);
        double lead=player.between(.21,.39),vib=player.between(8.7,15.4);
        double phase=.03,vibrato=motion.unit(),initial=hand.between(-8.,-2.),rate=hand.between(4.35,4.95);
        const double arrival=min(hand.between(.235,.305),len*hand.between(.22,.27)),fall=min(hand.between(.27,.36),len*.31);
        m.source(at,len,pan,.0245*v,Bus::Music,.18,[&](double t){
            double amp=grain(motion.noise())*31.,pitch=movement(motion.noise())*27.,speed=drag(motion.noise())*39.,wiggle=slow(motion.noise())*100.;
            double h=hair.noise();vibrato+=dt*(rate+.23*speed+.16*wiggle);
            double contact=window(t,len,arrival,fall);
            double catchBow=std::exp(-sq((t-bite)/.064));
            double push=std::exp(-sq((t/len-lead)/.23));
            double bend=initial*std::exp(-t*9.)+2.*pitch+2.4*wiggle+3.7*speed*catchBow
                +smooth((t-.15)/.49)*(vib+1.9*amp)*wave(vibrato);
            phase+=dt*f*(1.+bend*.0005776+h*.0013);
            double z=phase+(.00032+.00061*catchBow)*rasp(h),co=2.*wave(z+.25),s1=wave(z),s2=0.,q=0.,edge=0.;
            for(int j=1;j<=count;j++){q+=harmonic[j]*s1;edge+=bridge[j]*s1;double a=co*s1-s2;s2=s1;s1=a;}
            double pressure=clamp(.76+.24*push+.14*speed+.07*amp,.36,1.27);
            double bow=.026*std::sqrt(3./friction.a)*friction(h)
                      +.016*std::sqrt(3./hairGrip.a)*hairGrip(h)
                      +.012*std::sqrt(3./knuckle.a)*knuckle(h);
            double body=.78*q+.28*res(q)+.30*rib(q)+edge*weight*(.37*pressure+.38*catchBow);
            // Rosin catches before the pitch is fully established and the
            // last fibres of hair lift slightly later than the string stops.
            double stroke=contact*(.78+.074*amp+.041*speed+.17*wave(.57*t/len+.04)+.044*push);
            double traction=window(t,len,.045,.11)*(.64*contact+1.43*catchBow+.31*(1.-contact));
            return silk(body*stroke+bow*traction*pressure);
        });
    }
    void air(double at,double midi,double len,double v,double pan=.22){
        Random breath(hand.bits()),gesture(hand.bits());
        Low drift(1.9),pressure(3.7),end(5000.);Band chiff(1940.,.82),mouth(1120.,1.55),throat(735.,1.4);
        Random player(uint64_t(samples(at))^0x52656564416972ULL);
        double angle=player.between(.14,.37),sound=player.between(.83,1.14),depth=player.between(3.1,6.9);
        double ph=hand.unit(),vb=hand.unit(),f=hz(midi),tilt=hand.between(-2.,1.5);
        const double attack=min(player.between(.10,.171),len*.20),release=min(player.between(.19,.30),len*.26);
        m.source(at,len,pan,.0301*v,Bus::Music,.24,[&](double t){
            double d=drift(gesture.noise())*88.,p=pressure(gesture.noise())*74.;vb+=dt*(4.35+.09*d);
            double e=window(t,len,attack,release),swell=.74+.24*sin(pi*clamp(t/len))+.038*p;
            double tongue=std::exp(-sq((t-.051)/.041));
            double breathIn=std::exp(-sq((t/len-angle)/.23));
            double pressureWave=clamp(e*(.81+.18*breathIn+.07*p),.0,1.16);
            double bend=(tilt-10.)*std::exp(-t*15.)+2.9*d+depth*wave(vb)*smooth(t/.44)
                        -6.1*rise(len-.16,len,t)+1.74*p;
            ph+=dt*f*std::exp2(bend/1200.);
            // A gently closed cylindrical bore: odd partials carry the wood,
            // even partials appear with pressure. No sustained breath floor.
            double y=wave(ph)+sound*(.202+.13*pressureWave)*wave(3*ph+.045+.006*p);
            y+=pressureWave*(.123*wave(5*ph+.09)+.059*wave(7*ph+.14)+.025*wave(9*ph+.27));
            y+=(.051+.076*breathIn)*wave(2*ph+.08)+.034*pressureWave*wave(4*ph+.19);
            double n=breath.noise();
            double b=.027*std::sqrt(3./chiff.a)*chiff(n)+.019*std::sqrt(3./throat.a)*throat(n);
            double air=(.32+.35*pressureWave+1.46*tongue)*window(t,len,.031,.087);
            return end((.86*y+.095*mouth(y))*e*swell*(1.+.033*breathIn)+b*air);
        });
    }
    void pluck(double at,double midi,double v,double len=1.6,double pan=-.12){
        // A released gut string, with a fractional travelling delay and a
        // finite finger displacement. The changing partial loss is audible.
        Random finger(hand.bits());double f=hz(midi),period=SR/f-.5;
        int size=max(12,int(floor(period))),where=0;double fraction=period-size,allpass=(1.-fraction)/(1.+fraction),lastX=0,lastY=0;
        double loss=min(.99995,std::exp(-6.907755/(f*(2.7+len*.58)))/max(.90,cos(pi/size)));
        vector<double> string(size);Low excitation(2600.);double pick=hand.between(.21,.26),energy=0;
        for(int i=0;i<size;i++){
            double u=double(i)/size,shape=(u<pick?u/pick:(1.-u)/(1.-pick))-.5;
            string[i]=1.4*shape+.29*excitation(finger.noise());energy+=sq(string[i]);
        }
        double normal=.35/sqrt(energy/size);for(auto &x:string)x*=normal;
        Band body(173.,1.65),back(367.,1.25),fingerboard(830.,.8),nail(1960.,1.11);Low round(2980.);double life=len+.32,damping=1.;
        m.source(at,life,pan,.081*v,Bus::Music,.13,[&](double t){
            int next=where+1==size?0:where+1;double x=string[where],average=.5*(x+string[next]);
            double filtered=allpass*(average-lastY)+lastX;lastX=average;lastY=filtered;string[where]=filtered*loss;where=next;
            if(t>len)damping*=std::exp(-dt/.085);
            double n=finger.noise();
            double touch=.062*std::sqrt(3./fingerboard.a)*fingerboard(n)*std::exp(-t/.017)
                        +.044*std::sqrt(3./nail.a)*nail(n)*std::exp(-t/.0089);
            return round(.79*x+.29*body(x)+.17*back(x)+touch)*smooth(t/.0027)*damping*smooth((life-t)/.08);
        });
    }
};
