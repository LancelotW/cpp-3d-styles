#pragma once
#include "audio.hpp"
#include "bowed.hpp"

// Original small acoustic ensemble. Each gesture has a physical excitation,
// a resonating object, a player's attack and a finite release.
struct Players {
    Mix&m;Random player{0x46657463684d7573ULL};
    void pluck(double at,double note,double hold,double v,double pan=-.2,int colour=0){
        Random r(player.bits());double f=hz(note)*std::exp2(r.between(-1.7,1.7)/1200.);
        bool bass=note<57;double pick=bass?.31:colour==2?.143:colour==1?.193:.213;
        double decay=bass?.32:colour==1?.19:colour==2?.67:.27;
        pick+=r.between(-.017,.019);
        decay*=r.between(.94,1.065);
        vector<Mode> string;
        // The modes of a released string, including its stiffness and the
        // plucking point. Upper partials damp much sooner than the core.
        for(int n=1;n<=24;n++){
            double freq=f*n*sqrt(1.+(bass?.000045:.000017)*n*n);
            if(freq>16000)break;
            double amplitude=sin(pi*n*pick)/pow(double(n),.88)*exp(-.004*n*n);
            double life=decay/(1.+.135*n*n)*pow(440./f,.18);
            string.emplace_back(freq,life,amplitude*.53,0.);
            if(!bass)string.emplace_back(freq*std::exp2((colour==2?1.5:3.7)/1200.),life*.94,amplitude*(colour==2?.17:.12),.05);
        }
        Low top(bass?3100.:colour==2?7600.:5300.);Band body(bass?209.:414.,1.45),rib(bass?612.:1030.,1.2),finger(bass?1460.:2610.,.63);
        Mode knock(bass?129.:211.,.016,.035),rim(bass?331.:507.,.011,.020);
        double len=hold+(colour==2?.35:.19);
        m.source(m.picture.at(at),m.picture.span(len),pan,(bass?.050:.045)*v,Bus::Music,colour==1?.09:.19,[&](double time){
            double t=time*114./m.picture.duration,y=0.;for(auto&q:string)y+=q();
            double wood=.65*y+.40*body(y)+.21*rib(y);
            double touch=.060*finger(r.noise())*exp(-t/.0038);
            return top(wood+touch+knock()+rim())*smooth(t/.0011)*(1-rise(hold,len,t));
        });
    }
    void wire(double at,double note,double hold,double v,double pan=.18){
        Random r(player.bits());double f=hz(note);vector<Mode> modes;
        // Three closely tuned courses, struck near a fifth of the string.
        for(int course=0;course<3;course++)for(int n=1;n<=13;n++){
            double detune=(course-1)*1.6+r.between(-.3,.3);
            double freq=f*n*sqrt(1.+.00011*n*n)*std::exp2(detune/1200.);
            if(freq>17000)continue;
            double a=pow(double(n),-1.35)*sin(pi*n*.217)*(course==1?1.:.45);
            modes.emplace_back(freq,(1.25/(1.+.23*n))*sqrt(440./f),a*.39,0.);
        }
        Low hammer(2700.),top(9300.);Band body(404.,1.4);
        double len=hold+.42;
        m.source(m.picture.at(at),m.picture.span(len),pan,.029*v,Bus::Music,.21,[&](double time){
            double t=time*114./m.picture.duration,y=0;for(auto&q:modes)y+=q();
            y+=.08*hammer(r.noise())*exp(-t/.0035);
            return top(y+.13*body(y))*smooth(t/.0013)*(1-rise(hold,len,t));
        });
    }
    void bowl(double at,double note,double hold,double v,double pan=.22,int material=0){
        Random r(player.bits());double f=hz(note);
        const double ratio[]={1,2.756,5.404,8.93,13.34,18.66};
        vector<Mode> modes;
        for(int j=0;j<6;j++)if(f*ratio[j]<18000)
            modes.emplace_back(f*ratio[j]*(1+r.between(-.0006,.0006)),(material?.19:.64)/(1+j*.76),pow(.43,j),0.);
        Low mallet(material?2300.:4300.);double len=hold+.15;
        m.source(m.picture.at(at),m.picture.span(len),pan,.021*v,Bus::Music,material?.10:.25,[&](double time){
            double t=time*114./m.picture.duration,y=0;for(auto&q:modes)y+=q();
            return (y+.17*mallet(r.noise())*exp(-t/.003))*smooth(t/.001)*(1-rise(hold,len,t));
        });
    }
    void wood(double at,double note,double v,double pan=.1){
        double f=hz(note);Random r(player.bits());Mode a(f,.042,.84),b(f*2.76,.022,.38),c(f*5.42,.012,.18);Band grain(3300.,.72);
        m.source(m.picture.at(at),m.picture.span(.19),pan,.022*v,Bus::Music,.08,[&](double time){
            double t=time*114./m.picture.duration;return (a()+b()+c()+.3*grain(r.noise())*exp(-t/.004))*window(t,.19,.0006,.06);
        });
    }
    void skin(double at,double note,double v,double pan=.05){
        double f=hz(note);Random r(player.bits());Mode a(f,.095,.73),b(f*1.59,.053,.32),c(f*2.14,.032,.12);Low pad(1600.);Band touch(2400.,.8);
        m.source(m.picture.at(at),m.picture.span(.33),pan,.024*v,Bus::Music,.08,[&](double time){
            double t=time*114./m.picture.duration;return (a()+b()+c()+.28*pad(r.noise())*exp(-t/.008)+.09*touch(r.noise())*exp(-t/.003))*window(t,.33,.001,.08);
        });
    }
    void breath(double at,double note,double hold,double v,double pan=.05,bool low=false){
        Random r(player.bits());double ph=r.unit(),vb=r.unit(),f=hz(note),len=hold+.09;
        Low drift(3.8),pressure(7.2),top(low?3500.:5700.);Band jet(low?1320.:2850.,.8),bore(low?730.:1510.,1.2);
        m.source(m.picture.at(at),m.picture.span(len),pan,.012*v,Bus::Music,.26,[&](double time){
            double t=time*114./m.picture.duration,e=window(t,len,min(.047,hold*.23),.075);
            double d=drift(r.noise())*65,p=pressure(r.noise())*49;vb+=dt*(5.1+.15*d);
            ph+=f*dt*std::exp2((1.2*d+7.5*wave(vb)*smooth((t-.05)/.18)-6.*exp(-t/.026))/1200.);
            double y=low?wave(ph)+.32*wave(3*ph+.035)+.10*wave(5*ph+.09)+.035*wave(7*ph+.21):wave(ph)+.29*wave(2*ph+.09)+.073*wave(3*ph+.16)+.022*wave(4*ph+.21);
            double air=jet(r.noise())*sqrt(1./jet.a)*(.035+.045*exp(-t/.035));
            return top(y+.12*bore(y)+air)*e*(.94+.018*p);
        });
    }
    void horn(double at,double note,double hold,double v,double pan=-.25,Bus bus=Bus::Music){
        Random r(player.bits());double f=hz(note),ph=0,vb=.17,len=hold+.10;
        Low drift(5.7),top(6500.);Band bell(1600.,1.1),mouth(2800.,.8);
        m.source(m.picture.at(at),m.picture.span(len),pan,.009*v,bus,.17,[&](double time){
            double t=time*114./m.picture.duration,e=window(t,len,.045,.08),d=drift(r.noise())*68;
            vb+=dt*5.9;ph+=f*dt*std::exp2((-21*exp(-t/.024)+3.1*d+9.*wave(vb)*smooth(t/.18))/1200.);
            double y=0,brightness=.60+.23*e;
            for(int n=1;n<=11;n++)y+=pow(brightness,n-1)*wave(n*ph+.018*n*n)/sqrt(double(n));
            return top(.72*y+.41*bell(y)+.06*mouth(r.noise())*exp(-t/.035))*e*(.97+.014*d);
        });
    }
    struct BowNote {double at,note,hold,v;};
    void bowed(double at,double length,const vector<BowNote>&notes,int family=2,double pan=-.12,double level=1.){
        if(notes.empty())return;
        double lowest=notes.front().note;for(auto&n:notes)lowest=min(lowest,n.note);
        Random r(player.bits()),hair(player.bits());
        BowedBody body(hz(lowest-1),family,family==2?.129:.089,.987);
        Low drift(3.8),grain(12.),bridge(6250.);Band rosin(family==2?1830.:3080.,.75);
        double vb=.13,velocity=0;size_t k=0;
        m.source(m.picture.at(at),m.picture.span(length+.09),pan,.062*level,Bus::Music,.28,[&](double time){
            double t=time*114./m.picture.duration;
            while(k+1<notes.size()&&t>=notes[k+1].at)++k;
            auto&n=notes[k];double local=t-n.at,d=drift(r.noise())*74,p=grain(r.noise())*32;
            vb+=dt*(5.3+.10*d);double pitch=n.note;
            if(k&&local<.014)pitch=notes[k-1].note+(pitch-notes[k-1].note)*smooth(local/.014);
            body.period=SR/hz(pitch)-.44;
            double cents=1.7*d+(18.+3.*sin(t*.73))*wave(vb)*smooth(local/.14)-8.*exp(-local/.023);
            double target=(k%2?-1.:1.)*(.115+.080*n.v)*window(local,n.hold,.024,.036);
            target*=window(t,length+.09,.052,.08)*(.95+.007*p);
            velocity+=(target-velocity)*.0034;
            double y=body.tick(velocity,std::exp2(-cents/1200.),3.1+.20*n.v,hair.noise()*.00072);
            double phrase=.66+.34*sin(pi*clamp(t/length));
            return bridge(y+.0056*sqrt(1./rosin.a)*rosin(hair.noise())*(.25+.75*exp(-local/.06)))*window(t,length+.09,.004,.08)*phrase;
        });
    }
};
