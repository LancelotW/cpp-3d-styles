#pragma once
#include "audio.hpp"

struct AirDelay {
    vector<double> data;int at=0;
    explicit AirDelay(int size):data(size){}
    double read(double lag)const{
        double p=at-lag;while(p<0)p+=data.size();while(p>=data.size())p-=data.size();
        int j=int(p),k=j+1==int(data.size())?0:j+1;double q=p-j;
        return data[j]+q*(data[k]-data[j]);
    }
    void write(double x){data[at]=x;if(++at==int(data.size()))at=0;}
};

// A moving jet supplies negative acoustic resistance to an open air column.
// The jet saturates smoothly; the pipe sets the period. Pressure and finger
// motion belong to a whole breath, so adjacent notes can truly share one air
// stream rather than restarting the same sampled or oscillated envelope.
struct OpenFlute {
    AirDelay bore{1300};Band fundamental{300,1.40};Low radiation{6800},wake{4300},meanPower{20};
    double previous=0;
    double tick(double frequency,double pressure,double texture,double bias,double seed){
        double period=SR/frequency;
        fundamental.set(frequency,1.40);
        double returning=bore.read(period-.5);
        double reflected=.5*(returning+previous);previous=returning;
        reflected=fundamental(reflected);
        double drive=(.985+.136*pressure)*sq(cosh(bias))/max(.94,cos(pi/period));
        double displacement=drive*reflected+texture*seed;
        double jet=(tanh(2.1*displacement+bias)-tanh(bias))/2.1;
        bore.write(jet);
        double out=radiation(returning),square=out*out;
        // Radiation at the open end has a little of the third
        // harmonic too, particularly at the head of a bright note.
        // Cross the change of register continuously.
        double lift=rise(472.,894.,frequency),power=meanPower(square);
        double even=(2.98+.78*pressure-.694*lift)*(square-power);
        double odd=out*(square-1.5*power)*(10.9+3.11*pressure-1.07*lift);
        return out+even+odd+.00084*wake(texture)*pressure;
    }
};

struct AirNote {double at,pitch,pressure;};
struct AirPlayer {
    Mix &m;Random player{1608071974};double pan=-.09,level=1.,send=.25;
    void phrase(double at,double length,const vector<AirNote>& notes,double velocity=.5,double attack=.18,double release=.32){
        if(notes.empty())return;
        Random breath(player.bits()),muscles(player.bits());OpenFlute flute;
        Random pads(1635+samples(at)),jet(871+samples(at));
        Low pitchDrift(2.1),effort(4.7),airflow(4300.),lips(5900.);
        Band tongue(1380,.81),lip(2860,1.13),dust(4580,1.46),column(682,1.36);
        // Let the padded keys fall a few milliseconds ahead of a
        // fingering. The column itself continues through the change.
        for(size_t i=1;i<notes.size();i++){
            double k=std::abs(notes[i].pitch-notes[i-1].pitch);
            Mode key(pads.between(779.,1040.),.0073,.055),hinge(2194.,.0042,.024);
            Band leather(1629.,1.39);Random f(pads.bits());
            double level0=pads.between(.0017,.0028)*(.9+.087*k);
            m.source(at+notes[i].at-pads.between(.009,.014),.074,pan+.093,
                     level0*velocity,Bus::Music,send,[&](double u){
                return (key()+hinge()+.066*norm(leather,f.noise())*exp(-u/.0027))*window(u,.074,.00051,.012);
            });
        }
        double current=notes.front().pitch,pressure=notes.front().pressure,vibrato=player.unit();
        const double vibratoRate=player.between(4.05,4.71),baseTilt=player.between(-1.4,1.4);
        const double pitchFollow=-expm1(-dt/.00308),pressureFollow=-expm1(-dt/.050);
        size_t index=0;
        // The player prepares the air column just before the audible breath.
        // A local physical preroll prevents every soft entrance sounding like
        // a synthesiser waiting for its feedback oscillator to start.
        for(int i=0;i<samples(.32);i++)
            flute.tick(hz(current),pressure*.71,airflow(breath.noise())*1.8,.07+.08*pressure,.0012);
        m.source(at,length,pan,.109*level*velocity,Bus::Music,send,[&](double t){
            while(index+1<notes.size()&&t>=notes[index+1].at)++index;
            current+=pitchFollow*(notes[index].pitch-current);
            pressure+=pressureFollow*(notes[index].pressure-pressure);
            double d=pitchDrift(muscles.noise())*66,e=effort(muscles.noise())*38;
            vibrato+=dt*(vibratoRate+.13*d);
            double arc=window(t,length,attack,release);
            double since=t-notes[index].at;
            double interval=index+1<notes.size()?notes[index+1].at-t:1.5;
            // A variation in the air stream carries through each change.
            // The exposed high notes have their own softer colour.
            double lift=rise(68.,82.,current);
            double joint=exp(-sq((since-.006)/.042))+exp(-sq((interval+.006)/.045));
            // A light separation in an unhurried air, definite tongue
            // strokes for the scamper through the crossing tally.
            bool tally=at>37.&&at<48.;
            double attack0=tally?.446:at<37.?.272:.157;
            double release0=attack0*(index%2==0?.769:.9);
            double tongueAt=since<interval?attack0:release0;
            double breathDip=1.-.49*exp(-sq((since-.006)/.012))-.36*exp(-sq((interval+.004)/.012));
            double shape=(1.-tongueAt*joint)*(1.+.026*e+.032*wave(.69*t+baseTilt));
            double swell=.75+.25*sin(pi*clamp(t/length));
            double breathShape=arc*swell*clamp(pressure+.025*e,.1,1.)*(1.-.21*joint);
            double vibrance=rise(.14,.616,t)*(.62+.38*rise(.026,.54,since))*(1.-.25*lift);
            double centsBend=baseTilt+2.68*d+vibrance*(10.1+2.7*pressure)*wave(vibrato)
                            -9.*exp(-t/.109)-4.9*rise(length-.28,length,t);
            double f=hz(current)*cents(centsBend);
            double turbulent=airflow(breath.noise())*1.8;
            double seed=.00013+.0082*exp(-max(0.,t-attack*.36)*29.)+.00045*exp(-(t-notes[index].at)/.018);
            double y=flute.tick(f,breathShape,turbulent,.066+.079*pressure+.017*d,seed);
            double n=jet.noise();
            double sound=.00251*norm(tongue,n)+.00154*norm(lip,n)+.00091*norm(dust,n);
            sound+=.00112*norm(column,n);
            double edge=window(t,length,.032,release*.771);
            double chiff=1.31*exp(-sq((t-.082)/.103))+.51*joint+.47*rise(length-.44,length,t);
            double air=lips(sound)*edge*(.827+1.37*chiff)*(.88+.13*e);
            double oscillation=1.+smooth((t-.31)/.71)*(.039+.021*pressure)*wave(vibrato+.04);
            return y*arc*swell*oscillation*shape*breathDip*(1.-.141*lift)+air;
        });
    }
};
