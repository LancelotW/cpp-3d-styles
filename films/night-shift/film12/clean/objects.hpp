#pragma once
#include "audio.hpp"
#include "opening.hpp"

enum Surface {Rug,Wool,Tile,Cloud,Print,Rock,Water,Sand,Parquet};
struct Objects {
    Mix&m;Random hand{0x52656442616c6cULL};
    // Compression and rebound in one impulse with zero net pressure.
    static double pressurePulse(double u){return (1.-2.*u*u)*exp(-u*u);}
    void tap(double at,double f,double len,double v,double pan,double hard=1.,double send=.18){
        Random r(hand.bits());
        Mode a(f*.83,min(.026,len*.19),.22),b(f*1.31,min(.019,len*.11),.16),c(f*2.71,min(.012,len*.08),.11);
        Band edge(1440.+hard*1470,.78);Low sole(min(850.,f*1.35)),top(4900.);
        m.source(m.picture.at(at),m.picture.span(len),pan,.032*v,Bus::Studio,send,[&](double time){
            double t=time*114./m.picture.duration;
            double thud=1.84*sole(r.noise())*exp(-t/.009);
            double strike=(.076+.42*hard)*edge(r.noise())*exp(-t/.0038);
            return top(a()+b()+c()+thud+strike)*window(t,len,.00068,min(.04,len*.25));
        });
    }
    // A moving contact pulls a succession of fibres. Only air (the
    // landscape bus) has continuous excitation between those contacts.
    void brush(double at,double len,double v,double pan,double centre=1500.,double roughness=1.,Bus bus=Bus::Studio,double send=.10){
        Random r(hand.bits());
        double f=clamp(centre,220.,2400.),next=0;
        Mode cloth(.37*f,.0077,0.),edge(.82*f,.004,0.),tuft(1.13*f,.0027,0.);
        Band flow(f*.65,.86);Low round(f*1.48),gust(8.);
        m.source(m.picture.at(at),m.picture.span(len),pan,.019*v,bus,send,[&](double time){
            double t=time*114./m.picture.duration,u=t/len;
            double drag=.32+.68*sin(pi*u);
            if(t>=next){
                next=t+r.between(.0011,.0059)/(.46+.63*drag);
                cloth.x+=.102*r.noise();edge.x+=.123*r.noise();tuft.x+=.085*roughness*r.noise();
            }
            double x=cloth()+edge()+tuft();
            if(bus==Bus::World)x+=flow(r.noise())*clamp(.78+gust(r.noise())*7.,.1,1.5);
            return round(x)*drag*window(t,len,min(.052,len*.24),min(.16,len*.40));
        });
    }
    void ball(double at,Surface surface,double v=1.,double pan=.34){
        if(!m.use("ball"))return;
        Random r(hand.bits());double ph=0,base=surface==Rock?188.:surface==Print?218.:203.;
        double hard=surface==Tile?1.0:surface==Parquet?.84:surface==Print?.71:surface==Rock?.91:surface==Cloud?.27:surface==Wool?.30:.42;
        double len=.20;Band contact(1200+1830*hard,.81),skin(740,1.2);Low top(2100+4700*hard);
        Mode object(surface==Tile?1760.:surface==Rock?920.:surface==Print?580.:surface==Wool?360.:456.,.032,.22*hard),floor(surface==Tile?458.:surface==Print?251.:146.,.043,.14);
        base*=r.between(.991,1.008);
        double attack=50.+19.*v,life=.022+.0073*v+.0022*hard;
        m.source(m.picture.at(at),m.picture.span(len),pan,(surface==Rug?.031:.035)*v,Bus::Studio,surface==Wool?.045:.21,[&](double time){
            double t=time*114./m.picture.duration;
            ph+=dt*(base+attack*exp(-t/.011));
            double rubber=(wave(ph)+.24*wave(2*ph+.12))*exp(-t/life);
            double hit=(.34+.22*hard)*contact(r.noise())*exp(-t/(.0028+.002*(1-hard)));
            return top(.68*rubber+hit+object()+floor()+.10*skin(hit))*window(t,len,.0009,.055);
        });
    }
    void paw(double at,int foot,Surface surface,double v=1.,double pan=0.,double wet=0.){
        if(!m.use("paws"))return;
        // The anatomical pad stays with this dog. The much shorter,
        // higher second sound belongs to the ground under that foot.
        struct Ground{double pitch,decay,body,grit,claw,send,level;};
        static constexpr Ground ground[]={
            {287,.011,.19,.10,0.,.12,.87}, {354,.009,.11,.12,0.,.04,.68},
            {587,.010,.21,.22,.102,.22,1.}, {252,.013,.09,.06,0.,.12,.54},
            {421,.008,.18,.21,.082,.07,.94}, {309,.016,.27,.23,.105,.17,1.},
            {235,.025,.21,.29,0.,.11,.84}, {198,.014,.15,.21,0.,.09,1.},
            {273,.023,.41,.10,.113,.26,1.26}
        };
        const auto&g=ground[surface];Random r(hand.bits());
        bool hind=foot>=2,water=surface==Water,sand=surface==Sand;
        double f=(hind?122.:147.)*r.between(.91,1.09);
        double lag=r.between(.003,.009),tip=lag+r.between(.0027,.0069);
        double grain=(water?1140.:sand?742.:g.pitch*2.89)*r.between(.79,1.16);
        double level=g.level*r.between(.88,1.10)*(hind?.87:1.)*(foot%2?.87:1.);
        double width=r.between(.00183,.00269)*(hind?1.07:.89),peak=width*1.78;
        Mode pad(f,r.between(.0092,.0134),.30),sole(g.pitch*r.between(.941,1.049),g.decay,g.body);
        Mode nail(grain*1.39,.0047,g.claw),nail2(grain,.0032,g.claw*r.between(.11,.81));
        Mode rim(r.between(2.08,2.62)*g.pitch,.005,g.body*.54);
        Band grit(grain,.77),suction(462.,1.65);Low weight(447.),top(1380.+g.claw*14500);
        wet=max(wet,water?1.:sand?.79:0.);
        double len=wet>0?.156:.11;
        m.source(m.picture.at(at),m.picture.span(len),pan,.0175*v*level,Bus::Studio,g.send,[&](double time){
            double t=time*114./m.picture.duration;
            double x=.41*pressurePulse((t-peak)/width)+pad()+sole()+rim()+1.05*weight(r.noise())*exp(-t/.014);
            x+=g.grit*grit(r.noise())*exp(-t/(water?.021:sand?.013:.007));
            if(t>=lag)x+=nail()*smooth((t-lag)/.0007);
            if(t>=tip)x+=nail2()*smooth((t-tip)/.0008);
            if(wet>0.)x+=wet*.58*suction(r.noise())*window(t,.083,.013,.061);
            return top(x)*window(t,len,g.claw>.06?.0012:.0021,.038);
        });
        if(wet>.15&&v>.3&&r.unit()<.73)
            drop(at+r.between(.018,.051),.139*v*wet,pan+r.between(-.09,.09),r.between(780.,1740.),water);
    }
    void drop(double at,double v,double pan,double f=1400.,bool plop=true,Bus bus=Bus::Studio){
        Random r(hand.bits());double ph=0;Band click(2600.,.86);Low top(4950.);
        double len=plop?.15:.075;
        m.source(m.picture.at(at),m.picture.span(len),pan,.022*v,bus,.17,[&](double time){
            double t=time*114./m.picture.duration;ph+=dt*f*(1.+(plop?.48:.19)*(1-exp(-t/.012)));
            double bubble=(plop?.67:.29)*wave(ph)*exp(-t/(plop?.023:.008));
            return top(bubble+.27*click(r.noise())*exp(-t/.004))*window(t,len,.0008,.023);
        });
    }
    // A bead hitting cloth or stone disperses at once. It doesn't trap
    // a resonating bubble as a returning drop in open water might.
    void spatter(double at,double v,double pan,double f){
        Random r(hand.bits());Band film(f,.97),spread(f*1.67,.79);
        double width=r.between(.00026,.00072),lag=r.between(.0013,.0037);
        Low air(r.between(3950.,5810.));
        m.source(m.picture.at(at),m.picture.span(.035),pan,.024*v,Bus::Studio,.20,[&](double time){
            double t=time*114./m.picture.duration;
            double a=.36*pressurePulse((t-2.*width)/width);
            a+=.68*film(r.noise())*exp(-t/.0038)+.22*spread(r.noise())*exp(-t/.005);
            if(t>lag)a+=.19*pressurePulse((t-lag-1.6*width)/width)*smooth((t-lag)/width);
            return air(a)*window(t,.035,.00049,.012);
        });
    }
    void splash(double at,double len,double v,double pan,double size=1.,Bus bus=Bus::Studio){
        // Air entrained in the first impact goes low. The rim breaks out
        // to either side after it and sheds progressively smaller drops.
        Random r(hand.bits());double scale=sqrt(size),phase=0;
        Band bowl(212./scale,.99),churn(468./scale,1.27);Low shade(1800./pow(size,.2));
        m.source(m.picture.at(at),m.picture.span(len),pan,.040*v,bus,.13,[&](double time){
            double t=time*114./m.picture.duration;
            double p=(88.+69.*exp(-t/.037))/scale;phase+=p*dt;
            double pressure=.27*wave(phase)*exp(-t/(.026*scale));
            double x=bowl(r.noise())*1.58+churn(r.noise())*.60;
            return shade(pressure+x*exp(-t/(len*.32)))*window(t,len,.004,.15);
        });
        for(int j=0;j<4;j++){
            double start=r.between(.001,.038)+.074*j*len,life=len*r.between(.21,.64);
            double pos=pan+(j%2?.19:-.19)*r.between(.5,1.55);
            Band lip(r.between(540.,1400.)/scale,1.42),spray(r.between(1620.,2360.),.96);
            Low body(r.between(1060.,2140.)),curl(23.);
            m.source(m.picture.at(at+start),m.picture.span(life),pos,.014*v,bus,.09,[&](double time){
                double t=time*114./m.picture.duration;
                double force=clamp(.71+curl(r.noise())*9.3,.12,1.45)*exp(-1.62*t/life);
                return body(lip(r.noise())+.17*spray(r.noise()))*force*window(t,life,.018,life*.67);
            });
        }
        for(int j=0;j<int(12+13*size);j++){
            double u=r.unit(),pos=clamp(pan+r.between(-.37,.37),-.95,.95);
            double f=r.between(540.,1450.)*(1.+.74*u)/sqrt(scale);
            double a=v*r.between(.037,.163)*(1.-.73*u)/sqrt(scale);
            drop(at+.022+u*len,a,pos,f,j%4==1,bus);
        }
    }
    void breath(double at,double len,double v,double pan=-.05,bool sniff=false,bool sigh=false){
        // A pair of moving, damped airway resonances. Nasal inhalation
        // narrows and rises. An unvoiced exhale opens, then falls away.
        Random r(hand.bits());double tune=r.between(.942,1.054);
        Band nose(580.,1.7),throat(240.,1.36);Low pressure(16.),top(sniff?1610.:1040.);
        double g=sniff?.019:sigh?.0195:.017;
        m.source(m.picture.at(at),m.picture.span(len),pan,g*v,Bus::Studio,.135,[&](double time){
            double t=time*114./m.picture.duration,u=clamp(t/len);
            double w=sniff?rise(.03,.74,u):1.-rise(.06,.83,u);
            double air=window(t,len,sniff?.016:sigh?.068:len*.29,len*(sniff?.40:.61));
            air*=sniff?.69+.31*u:1.-.44*u;
            nose.set((sniff?519.+348.*w:344.+212.*w)*tune,sniff?2.1:2.22);
            throat.set((sigh?139.+143.*w:192.+91.*w)*tune,sigh?2.90:1.85);
            double n=r.noise(),flux=clamp(.84+pressure(r.noise())*5.,.33,1.35);
            double tone=(sniff?.90:sigh?.29:.44)*nose(n)+(sniff?.52:sigh?1.72:1.30)*throat(n);
            return top(tone)*air*flux;
        });
    }
    void flap(double at,double v,double pan=-.05,bool wet=false){
        Random r(hand.bits());double tune=r.between(.81,1.18),lag=r.between(.010,.021);
        Mode fold((wet?148.:234.)*tune,.008,.36),edge((wet?347.:521.)*tune,.006,.13);
        Mode tip((wet?260.:393.)*tune,.009,.21);Low skin(wet?958.:1390.);
        Band fibres(wet?684.:935.,.8);
        m.source(m.picture.at(at),m.picture.span(.12),pan,(wet?.016:.012)*v,Bus::Studio,.105,[&](double time){
            double t=time*114./m.picture.duration;
            double x=fold()+edge()+.48*pressurePulse((t-.0046)/.0021)+.66*fibres(r.noise())*exp(-t/.022);
            if(t>lag)x+=tip()*smooth((t-lag)/.002);
            return skin(x)*window(t,.12,.0026,.04);
        });
    }
    void spring(double at,double v,double pan,double low=76.,double len=.65){
        Random r(hand.bits());vector<Mode> metal;
        for(int j=0;j<15;j++)metal.emplace_back(low*(1+j*.89+j*j*.107),len*(.26-.008*j),pow(.76,j),r.between(0,tau));
        Low top(4400.);Band hit(1420.,.8);
        m.source(m.picture.at(at),m.picture.span(len),pan,.024*v,Bus::Studio,.11,[&](double time){
            double t=time*114./m.picture.duration,y=0;for(auto&q:metal)y+=q();
            return top(y+.29*hit(r.noise())*exp(-t/.005))*window(t,len,.0015,.15);
        });
    }
};
