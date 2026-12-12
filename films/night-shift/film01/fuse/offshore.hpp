#pragma once
#include "location.hpp"

// The listener changes from a tracking camera to a seat between the two
// engines. Half-second range checks against Action::camera are reduced to
// smooth curves here. Positive side is the starboard (green) engine.
struct Offshore:Location {
    enum Shot {first,flightdeck,bank,cloud,approach,touch,apron};
    struct Sight {double range,pan,aspect;};
    static Sight sight(Shot shot,double t,int d){
        switch(shot){
        case first:{
            double r=std::hypot(21.61-3.08*d,11.45*(t-2.85));
            double side=.77-1.66*rise(-.55,5.82,t);
            return {r,-.14+.393*rise(.72,4.25,t)-.084*rise(4.1,7.,t)-.15*d*side,side};
        }
        case bank:{
            double r=std::hypot(67.25+2.8*d,49.5*(t-2.50));
            return {r,.151-.35*rise(-.23,5.53,t)+.053*d*(2.*rise(.7,4.3,t)-1.),.98-1.92*rise(.33,4.88,t)};
        }
        case cloud:
            return {std::hypot(63.78+2.31*d,26.65*t),-.043-.049*wave(.16*t)+d*.096,-.48-.52*rise(-.73,2.38,t)};
        case touch:
            return {std::hypot(22.02-3.07*d,5.9*(t-2.91)),.068+.049*rise(2.3,6.47,t)+d*(.116*rise(2.,5.7,t)-.072*rise(2.53,-.74,t)),.345-.99*rise(-1.73,7.37,t)};
        case apron:
            return {27.49-2.07*t+.126*t*t-d*(.97-.109*t),.169-.194*d-.071*rise(1.33,5.91,t),.961};
        default:return {3.71,d*.59,0.};
        }
    }

    void pass(Shot shot,double start,double end,double level){
        bool cabin=shot==flightdeck||shot==approach;
        Space room=cabin?Space::plane:shot==touch||shot==apron?Space::field:Space::sea;
        double len=end-start;
        for(int d:{-1,1}){
            Random r(0x738185+shot*251+d*89);
            double shaft=d*.142+.11*shot,compressor=.03*d;
            Low turbulence(14.1),drift(1.37),breath(6.34),dist(700.),porthole(942.);
            BandNoise slip(267.,.76),skin(791.,.71),jet(2003.,.88),rim(3651.,1.05);
            BandNoise hub(338.,2.31),tip(799.,1.42);
            Band loose(202.,2.1);
            Band floor(162.,1.48),panel(319.,1.41),cowl(519.,1.61);
            scene(start,end,room,[&](double t){
                double film=start+t;
                double u=shot==apron?film-76.:shot==touch?film-68.:shot==bank?film-15.:shot==cloud?film-38.:t;
                auto p=sight(shot,u,d);
                double radial=(sight(shot,u+.02,d).range-sight(shot,u-.02,d).range)*25.;
                double doppler=1./(1.+radial/337.);
                double emitted=u-p.range/337.;
                double driftRPM=drift(r.noise())*105.;
                double power=1.,loud=1.,range=1.,hz=27.53+.094*d;
                double e=window(t,len,.13,.18),high=1.;
                if(shot==first){
                    range=pow(21.3/p.range,.87);e=window(t,len,.063,.194);
                }else if(shot==bank){
                    range=pow(69./p.range,.99);
                    power=1.15+.17*rise(.11,1.6,t);hz*=1.022;
                    e=window(t,len,.68,.88);
                }else if(shot==cloud){
                    range=pow(64./p.range,.94);
                    e=window(t,len,.36,1.31);
                    loud=1.-.75*rise(2.65,4.44,u);
                    high=1.-.72*rise(2.41,3.79,u);
                }else if(cabin){
                    double load=shot==flightdeck?rise(11.08,11.94,film):0;
                    power=.91+.47*load;hz*=1+.021*load;
                    loud=shot==approach?.74+.42*rise(62.,67.6,film):1.;
                }else if(shot==touch){
                    hz=Rescue::rollRPS(u,d);
                    range=pow(22./p.range,.89);
                    double landed=rise(Rescue::axle(0)-.09,Rescue::axle(0)+.48,u);
                    power=1.-.18*landed-.29*rise(3.,7.93,u);
                    loud=1.-.25*landed;
                }else{
                    double turn=Rescue::idleRPS(emitted,d);
                    hz=turn;power=.68*rise(.0,11.,hz);
                    loud=pow(turn/17.36,.51)*(.87-.37*rise(.52,3.54,u));
                    high=.66;range=pow(27./p.range,.62);
                }
                double var=clamp(1.+.0026*driftRPM,.988,1.012);
                // On the apron the last few blade passes can be counted.
                // Use the photographed shaft angle, allowing for travel time.
                if(shot==apron)shaft=Rescue::idleTurns(emitted,d);
                else shaft+=dt*hz*doppler*var;
                double rate=(578.+159.*power+9.1*d)*(shot==apron?.75+.25*power:1.);
                compressor+=dt*rate*doppler*var;
                double blade=3.*shaft+.008*wave(shaft)+.0016*driftRPM;
                double pulse=pow(.5+.5*wave(blade),10.)-.17619705;
                double broad=1.-.46*p.aspect*p.aspect;
                double ripple=clamp(1.+.036*turbulence(r.noise())*42.,.85,1.17);
                // Unequal blades, a discontinuous pressure face and its
                // wake. Off the nose the higher partials fall away first.
                double body=.50*pulse+.151*wave(blade-.021)+.119*wave(2*blade+.144)
                    +.051*wave(2*shaft+.103)+.034*wave(shaft+.431)
                    +broad*(.083*wave(3*blade+.179)+.067*wave(4*blade+.201)
                    +.038*wave(7*blade+.218)+.021*wave(9*blade-.034));
                double n=r.noise(),strike=.66+.20*wave(blade)+.11*wave(blade*2+.18)+.08*wave(shaft);
                double air=.112*slip(n)+.094*skin(n)+.052*jet(n)+.018*rim(n);
                double breathy=clamp(1.+.13*breath(r.noise())*57.,.68,1.38);
                // Twin gear trains contribute a faint hard edge, well below
                // the pressure wave. It should be masked inside the aircraft.
                double whine=.012*wave(compressor+.013*wave(shaft))+.006*wave(compressor*1.91);
                double drive=(body*ripple+high*.57*whine)*power;
                double y;
                if(cabin){
                    y=porthole(.66*drive+.52*floor(drive)+.46*panel(drive)+.27*cowl(drive)
                        +.44*air*strike*breathy);
                }else{
                    double voice=drive*(.80+.31*broad)+.29*panel(drive)+.18*cowl(drive);
                    double rush=air*strike*breathy*(.70+.49*broad);
                    if(shot==apron){
                        // As thrust falls away the individual pressure fronts
                        // become audible and the spinner rocks on its mounts.
                        double vane=pow(.5+.5*wave(blade),8.);
                        double eddy=(.29*hub(n)+.14*tip(n))*vane;
                        double shake=loose(vane-.19638);
                        rush+=(.91*eddy+.46*shake)*(1.-rise(4.,13.,hz));
                    }
                    dist.set((620.+2650.*min(1.,22./p.range))*high);
                    y=dist(voice+high*rush);
                }
                return std::pair{y*level*loud*range*e,clamp(p.pan*1.24,-.89,.89)};
            });
        }
    }
};

inline void offshore(Mix&m){
    if(!m.use("engine"))return;
    Offshore p{{m}};
    p.pass(Offshore::first,0.,7.08,.030);
    p.pass(Offshore::flightdeck,6.93,12.08,.017);
    p.pass(Offshore::bank,14.51,21.34,.0268);
    p.pass(Offshore::cloud,37.79,42.58,.022);
    p.pass(Offshore::approach,61.87,68.09,.020);
    p.pass(Offshore::touch,67.86,76.1,.0325);
    p.pass(Offshore::apron,75.86,81.81,.022);
}
