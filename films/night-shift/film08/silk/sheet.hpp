#pragma once
#include "audio.hpp"
#include "cadence.hpp"

// A hand works the seal of a sweet. One ridge flips through, then tugs
// several smaller ones over centre. That can happen again some distance
// away, or the sheet can hold. Those quiet intervals belong to the action.
struct SugarPaper {
    Mix& m;
    static constexpr double firstGrip=.305;
    static constexpr double liftLead=1.277;

    // The initial pickup is still tentative. Once she has both ends
    // firmly in hand, the glove can cushion the big folds in her solo.
    static bool underGlove(double at) {
        return at>=ConcertoScore::wrapperSolo[2]&&
            ConcertoScore::pulse(at).section==ConcertoScore::Section::CellophaneSolo;
    }
    struct Sheet {
        Mix& mix;
        Random rng;
        double start,scale,tension,pan;
        vector<double> signal;
        Sheet(Mix& m,double at,double time,double size,double pull,double side,uint64_t seed):
            mix(m),rng(seed),start(at),scale(size),tension(pull),pan(side),
            signal(samples(time+.12),0.) {}

        // One pop. An asymmetric push and pull of air is followed by the
        // dispersion of the bend across the film. The small, stiff tongues
        // sound brighter and die earlier than the folds around the sweet.
        void pop(double when,double amplitude,double span,double stretch) {
            int i=samples(when);
            if(i<0||i>=int(signal.size()))return;
            const double size=scale*span;
            const double rate=clamp(tension*stretch/sqrt(size),.43,1.54);
            const double a=amplitude*(rng.unit()<.5?1.:-1.);
            const double width=clamp(rng.between(.000026,.000067)/rate,.000023,.000170);
            double broaden=width;
            int delay=0;
            double energy=.60;
            // A reflected front is wider, and returns from a crease with
            // reversed polarity. Free corners give two or three extra fronts.
            for(int j=0;j<5;j++){
                const int n=min(int(signal.size())-i-delay,samples(broaden*7.));
                for(int q=0;q<n;q++){
                    const double x=q*dt/broaden-2.8;
                    signal[i+delay+q]+=a*energy*x*std::exp(-.5*x*x);
                }
                delay+=samples(rng.between(.000056,.000273)*size);
                broaden*=rng.between(1.15,1.37);
                energy*=-rng.between(.47,.84);
            }
            // Sample the local modal density. There is no persistent pitch.
            // The long wavelengths arrive last at the edge of the sheet.
            for(int q=0;q<15;q++){
                double band=(q+rng.unit())/15.;
                double f=clamp(615.*std::exp(3.23*band)*rate,240.,17600.);
                double dur=rng.between(.00111,.00275)*sqrt(size)*std::pow(2710./f,.41);
                double level=(.052+.139*std::exp(-sq((band-.63)/.35)))*rng.between(.49,1.16);
                int begin=i+samples(rng.between(.000017,.000127)*sqrt(3600./f)*size);
                Mode mode(f,dur,a*level,rng.between(-pi,pi));
                int n=min(int(signal.size())-begin,samples(dur*5.));
                double attack=1./max(1.,SR*.000106*sqrt(size));
                for(int j=0;j<n;j++)signal[begin+j]+=mode()*min(1.,j*attack);
            }
        }
        // Time, width and relative energy describe a single moving fold.
        // It may fracture twice close together, with only a few much weaker
        // ticks escaping down a pleat after the hand has stopped.
        void ridge(double t,double level,double span=1.,double spread=1.,double pull=1.) {
            const double width=rng.between(.010,.031)*spread*sqrt(scale);
            const int count=7+int(rng.unit()*13.);
            const double size=span*rng.between(.76,1.35);
            // In the exposed solo the glove presses along the pleat.
            // The largest ridges yield in stages as the contact travels,
            // while little free corners keep their sharp leading edge.
            const double pressure=underGlove(start+t)?rise(.28,.68,level):0.;
            pop(t,level*(1.-.48*pressure),size,pull);
            if(pressure>0.){
                const Random keep=rng;
                rng=Random(keep.state^0x6b6964676c6f7665ULL);
                // Consecutive buckles are close enough to fuse into one
                // sound. Their radiating areas shrink towards the edge.
                for(int j=0;j<7;j++){
                    const double lag=(j+rng.between(.31,.87))*rng.between(.00091,.00147);
                    const double span=size*rng.between(.69,1.16);
                    pop(t+lag,level*pressure*(.334-.022*j),span,pull*(.91+.031*j));
                }
                rng=keep;
            }
            for(int i=1;i<count;i++){
                double u=rng.unit(),lag=width*u*u+.00026;
                double energy=level*(.061+.75*sq(rng.unit()))*(1.-.51*u);
                energy*=1.-.41*pressure*rise(.21,.45,energy);
                pop(t+lag,energy,size*rng.between(.45,1.23),pull*rng.between(.81,1.21));
            }
            if(rng.unit()<.88){
                const double when=t+width*rng.between(.75,2.15);
                pop(when,level*rng.between(.12,.42),size*.85,pull*1.05);
                pop(when+.0016,level*rng.between(.03,.16),size*.47,pull);
            }
        }

        // Quiet travel of the glove across the film. The low, brushed
        // component follows the proportion of surface sliding. The very
        // narrow rubbing edge moves up in frequency as the flap draws taut.
        void rub(double when,double length,double level,double endPull){
            int begin=samples(when),n=min(samples(length),int(signal.size())-begin);
            Low palm(1230./scale),pad(260./scale),pressure(37.);
            Band cloth(560./scale,.91),line(1880.,1.26),gloss(4750.,1.13);
            Random r(rng.bits());
            for(int j=0;j<n;j++){
                double u=double(j)/n;
                double motion=rise(0.,.34,u)*(1.-rise(.46,1.,u));
                double speed=clamp(.74+pressure(r.noise())*5.4,.24,1.36);
                if(!(j&31)){
                    double f=1400.*(1.+endPull*(u-.3))*tension/sqrt(scale);
                    line.set(f,1.27);
                    gloss.set(f*2.31,1.18);
                }
                double z=r.noise(),low=palm(z);
                signal[begin+j]+=1.28*level*motion*speed*(.67*(low-.89*pad(low))
                    +.39*cloth(z)+.21*line(z)+.079*gloss(z));
            }
        }
        // A larger flap has a body as well as a broken edge. It bends,
        // slaps against its neighbour, and uncurls in the opposite direction.
        void flap(double when,double level,double frequency) {
            int begin=samples(when),n=min(samples(.094),int(signal.size())-begin);
            Random r(rng.bits());
            Band skin(frequency*1.7,1.2),pocket(frequency,.86),tongue(frequency*4.3,.85);
            for(int j=0;j<n;j++){
                double t=j*dt;
                double force=std::exp(-t/.011)+.49*std::exp(-sq((t-.019)/.006));
                double z=r.noise();
                signal[begin+j]+=level*force*(.78*skin(z)+.97*pocket(z)+.32*tongue(z))
                                      *window(t,.094,.00085,.039);
            }
        }

        void print(double force) {
            // A little early return from the rail and the gloved hands,
            // well ahead of the diffuse hall send. Keep the direct path
            // intact and just to one side of centre in the close-ups.
            const double len=signal.size()*dt;
            // A crease has finite travel. Only the rare simultaneous
            // collapses reach the stiff part of this curve.
            for(double &x:signal)x=x/std::sqrt(1.+sq(x/1.09));
            mix.source(mix.picture.at(start),len,pan,.037*force,Bus::Studio,.34,
                [&](double t){ return signal[samples(t)]; });
            for(int j=0;j<3;j++){
                constexpr double delay[]={.00582,.01273,.02091};
                constexpr double amount[]={-.116,.085,.053};
                Low dull(7800.-j*1740.);
                mix.source(mix.picture.at(start)+delay[j],len,j&1?.42:-.37,
                    .037*force*amount[j],Bus::Studio,.0,
                    [&](double t){ return dull(signal[samples(t)]); });
            }
        }
    };

    // Before the first rest there is a movement but no sound. The fingers
    // catch, pull, get stuck, then slip further than she intends. The two
    // dominant fronts coincide with the visible half-turn and its recoil.
    void first(double at,double v,double pan,uint64_t seed) {
        Sheet s(m,at-firstGrip,.91,1.05,.95,pan,seed);
        s.rub(.000,.38,.060,.82);
        s.rub(.218,.369,.151,.94);
        s.rub(.452,.284,.062,-.77);
        struct Break {double time,weight,size;};
        for(auto f:{Break{-.191,.048,1.3},{-.146,.109,1.56},{-.113,.058,.79},
                     {-.080,.21,1.03},{-.067,.13,.75},{-.041,.29,1.4},
                     {-.019,.21,.85},{0.,.92,1.26},{.013,.29,.65},{.043,.62,.84},
                     {.062,.49,.61},{.102,.24,.73},{.119,.54,1.2},{.136,.36,.72},
                     {.162,.82,.84},{.183,.23,.74},{.231,.29,1.02},
                     {.255,.44,.76},{.277,.19,.56},{.319,.24,1.07},{.391,.103,.86}}){
            s.ridge(firstGrip+f.time,f.weight,f.size,1.,1.+.56*f.time);
        }
        s.flap(firstGrip,.24,635.);
        s.flap(firstGrip+.136,.19,890.);
        s.print(v);
    }

    void move(double at,double len,double v,double tension,double pan,
              uint64_t seed,int flourish=0,double scale=1.){
        if(std::abs(at-6.58)<.00001){first(at,v,pan,seed);return;}
        const bool start=std::abs(at-40.)<.0001||std::abs(at-70.25)<.0001;
        const double pre=start?0.:min(.124,len*.67);
        const double tail=min(.158,len*.76);
        const double duration=pre+len+tail;
        Sheet s(m,at-pre,duration,scale,tension,pan,seed);
        Random r(seed^0x736c6970ULL);
        s.rub(0.,duration,underGlove(at)?.113:.084,r.between(-.62,1.19));
        if(pre>0.){
            s.ridge(pre*.21,.088,1.06,.45);
            s.ridge(pre*.54,.17,1.16,.7);
            s.ridge(pre*.80,.24,.71,.54);
        }
        s.ridge(pre,.75,1.03,.88);
        const int n=max(2,int(len*27.))+flourish;
        double centre=r.between(.21,.76);
        for(int j=0;j<n;j++){
            double u=(j+r.between(.15,.99))/n;
            double active=.25+.58*std::exp(-sq((u-centre)/.32));
            double weight=(active*r.between(.27,1.06)+.067)*(1.-.29*u);
            s.ridge(pre+u*len,weight,r.between(.61,1.46),.91,1.+(u-.5)*.35);
        }
        if(len>.068){
            s.ridge(pre+len+.21*tail,.21,.73,.59);
            s.ridge(pre+len+.76*tail,.091,1.26,.72);
            s.flap(pre,.18,620.*tension/scale);
        }
        s.print(v*(len<.075?.64:1.));
    }

    void small(double at,double v,double tension,double pan,uint64_t seed){
        Sheet s(m,at-.078,.299,.84,tension,pan,seed);
        Random tap(seed^0x4b56a17ULL);
        s.rub(0.,.217,.065,tap.between(-.74,.99));
        s.ridge(tap.between(.013,.047),.093,.84,.67);
        s.ridge(.067,.23,1.3,.53);
        s.ridge(.078,.68,1.26,.83);
        s.ridge(.078+tap.between(.007,.031),.46,.73,.92);
        s.ridge(.078+tap.between(.041,.072),.31,1.04,.7);
        s.ridge(.078+tap.between(.077,.135),.14,.72,.61);
        if(std::abs(at-7.13)<.001){
            s.ridge(.159,.38,1.22,.83);
            s.ridge(.202,.24,.82,.91);
            s.ridge(.291,.087,.62,.58);
            s.rub(.075,.193,.055,-.48);
        }
        s.print(v*.93);
    }

    void free(double at,double v,uint64_t a,uint64_t b,uint64_t c){
        Sheet s(m,at-.104,.531,1.24,1.05,.08,a^(b<<17)^c);
        s.rub(0.,.281,.13,.89);
        s.rub(.124,.321,.134,-.79);
        s.ridge(.029,.135,1.08);s.ridge(.074,.21,.93);
        s.ridge(.104,1.04,1.32);s.ridge(.112,.58,.57);
        s.flap(.104,.86,451.);
        s.ridge(.135,.61,.96);s.ridge(.146,.45,1.34);
        s.ridge(.186,.37,.71);s.ridge(.219,.42,.85);
        s.flap(.207,.37,645.);
        s.ridge(.243,.27,.73);s.ridge(.302,.22,1.11);
        s.ridge(.324,.131,.82);s.ridge(.424,.078,.75);
        s.print(v);
    }

    // The large laminated packet lifts into view. A handful of crisps slide
    // across its bottom, lightly tapping the wall before the first squeeze.
    void lift(double at,uint64_t seed){
        Sheet s(m,at-liftLead,1.03,2.18,.82,.37,seed);
        s.rub(.024,.717,.072,.67);
        s.rub(.426,.459,.082,-.75);
        Random r(seed);
        for(int i=0;i<22;i++){
            double t=r.between(.095,.825);
            double pressure=.21+.84*std::exp(-sq((t-.48)/.23));
            s.flap(t,r.between(.031,.123)*pressure,r.between(458.,1041.));
            s.ridge(t+.004,r.between(.022,.081)*pressure,r.between(.49,.91),.82);
        }
        s.ridge(.612,.18,1.28);s.ridge(.719,.084,.72);s.ridge(.832,.059,.76);
        s.print(.72);
    }

    // A palm-sized air pocket holds the broad faces apart. On screen
    // one side caves in at the thumb. The offscreen answer crushes both
    // faces, pauses, then there is a separate collapse at the lower seal.
    void packet(double at,double len,double v,uint64_t seed){
        const bool large=std::abs(at-ConcertoScore::bagCrump)<.001;
        Sheet s(m,at-.133,len+.174,large?2.51:2.28,.92,.18,seed);
        Random r(seed);
        s.rub(.0,len*.81,.21,.72);
        s.rub(.113,len*.81,.14,-.47);
        s.ridge(.018,.081,1.14);s.ridge(.076,.23,.97);
        s.ridge(.098,.32,.78);s.ridge(.133,.86,1.13);
        s.flap(.133,large?1.14:1.03,large?191.:262.);
        s.flap(.152,.61,361.);
        s.ridge(.173,.59,1.61);
        int count=int(len*(large?39.:33.));
        for(int j=0;j<count;j++){
            double u=(j+r.unit())/count;
            double weight=large?.15+.83*std::exp(-sq((u-.19)/.17))+.73*std::exp(-sq((u-.58)/.14)):
                                   .11+.72*std::exp(-sq((u-.16)/.18))+.41*std::exp(-sq((u-.58)/.12));
            double corner=r.between(.47,1.26);
            s.ridge(.133+len*u,weight*r.between(.39,1.02),corner,1.19);
            if(j%3==1)s.flap(.133+len*u,weight*r.between(.42,.85),r.between(173.,610.));
        }
        // The walls pump as they flex. The sound comes from the pressure
        // changes at the two folds, each with its own damped hollow body.
        double crush=large?.54:.29;
        for(double u:{.0,.13,.28,.67}){
            double t=.133+len*u;
            double k=crush*(u>.47?(large?1.02:.47):(u==0. ? .98 : .61));
            double f=r.between(157.,221.);
            Mode cavity(f,.019,k*.37),skin(f*1.71,.014,k*.26),rim(f*3.27,.007,k*.15);
            Band surface(f,.94),rimNoise(f*2.88,1.41);
            int index=samples(t);
            for(int j=0;j<samples(.121);j++){
                double x=j*dt,n=r.noise();
                double air=(surface(n)+.39*rimNoise(n))*k*std::exp(-x/.031);
                s.signal[index+j]+=(cavity()+skin()+rim()+air)*window(x,.121,.0015,.04);
            }
        }
        s.ridge(.133+len*.9,.16,.71,1.12);
        s.ridge(.133+len,.092,1.1,.73);
        s.print(v*(large?1.23:1.34));
    }
};
