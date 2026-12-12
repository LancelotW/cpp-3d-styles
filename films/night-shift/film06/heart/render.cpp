#include "body.hpp"
#include "crowd.hpp"
#include "music.hpp"
#include "press.hpp"
#include <cerrno>
#include <cstring>
#include <exception>
#include <stdexcept>

constexpr double PRINT_GAIN_DB=13.5;
struct HighPass{
    double a,b,c,z1=0,z2=0;
    HighPass(){double w=tau*27.*dt,k=sin(w)*.707106781;a=(1+cos(w))*.5/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);}
    double operator()(double x){double y=a*x+z1;z1=z2+b*y-2*a*x;z2=a*x-c*y;return y;}
};
double number(const char*s){char*end=nullptr;double x=strtod(s,&end);if(!*s||!end||*end||!std::isfinite(x)||x<0)throw std::runtime_error("Invalid time.");return x;}
void cues(const Picture&p){
    puts("seconds       sample  cue");
    auto line=[&](double t,const char*s){printf("%10.6f %10d  %s\n",p.at(t),samples(p.at(t)),s);};
    line(1.40,"victor crosses tape");line(5.825,"type bed");line(6.375,"date");
    line(15.60,"stadium bulb contact");line(16.10,"second bulb");line(20.85,"mechanical stop");
    for(const auto&c:contacts){char text[180];snprintf(text,sizeof(text),"%s %c load=%.4f release=%.6f %s",c.shot,c.foot,c.weight,c.release,c.action);line(c.time,text);}
    line(53.20,"palm meets wall until 54.40");line(62.300,"first lead clap");line(62.761,"lead clap 2");line(63.248,"lead clap 3");line(63.720,"lead clap 4");
    line(71.19,"eyes begin response");line(71.48,"eyes settle");line(72.08,"chin response completes");line(87.40,"ledger stamp");line(90.87,"registration roll");line(96.,"exclusive end");
}
int main(int argc,char**argv){
    static_assert(sizeof(Stereo)==8&&sizeof(float)==4,"float32 stereo required");
    try{
        if(argc>=2&&!strcmp(argv[1],"--cues")){cues(Picture{argc>2?number(argv[2]):96.});return 0;}
        if(argc<2||argc>4)throw std::runtime_error("Usage: ./render DURATION [START [LENGTH]] or ./render --cues [DURATION]");
        double duration=number(argv[1]);if(duration<1||duration>600)throw std::runtime_error("Duration must be 1 to 600 seconds.");
        int start=argc>2?samples(number(argv[2])):0,count=argc>3?samples(number(argv[3])):samples(duration)-start;
        if(start>samples(duration))throw std::runtime_error("Offset beyond film.");setup();Mix m(duration);
        if(!m.stem.empty()&&m.stem!="music"&&m.stem!="body"&&m.stem!="crowd"&&m.stem!="press"&&m.stem!="effects")throw std::runtime_error("Unknown SCORE_STEM.");
        compose(m);body(m);crowd(m);press(m);
        room(m.music,m.musicSend,1.48,.61);
        room(m.studio,m.passageSend,1.21,.76);
        room(m.world,m.worldSend,2.26,.95,true);
        // Dark, unequal terrace returns: no bright half-beat copy of a palm.
        const double returns[]={.179,.347,.619},amount[]={.23,.115,.057};
        for(int e=0;e<3;e++){
            Low l(1050.-e*220.),r(960.-e*195.);int delay=samples(returns[e]);
            for(int i=delay;i<m.n;i++){
                const auto&s=m.worldSend[i-delay];
                m.world[i].add(l((e&1)?s.l:s.r)*amount[e],r((e&1)?s.r:s.l)*amount[e]);
            }
        }
        HighPass left,right;double peak=0,sum=0,ll=0,rr=0,lr=0,dl=0,dr=0;
        for(int i=0;i<m.n;i++){
            double t=i*dt,x=t*96./duration;
            double music=(1.-rise(48.17,48.285,x)+rise(65.90,66.25,x));
            double crowdCut=(1.-rise(4.65,5.04,x)+rise(8.89,9.16,x))*(1.-rise(16.35,16.90,x)+rise(61.96,62.29,x));
            double print=gain(PRINT_GAIN_DB)*smooth(t/.008)*smooth((duration-t)/.055);
            auto&s=m.studio[i];s.l=float(left(s.l+music*m.music[i].l+crowdCut*m.world[i].l)*print);s.r=float(right(s.r+music*m.music[i].r+crowdCut*m.world[i].r)*print);
            if(!std::isfinite(s.l)||!std::isfinite(s.r))throw std::runtime_error("Non-finite sample.");
            peak=max(peak,double(max(std::abs(s.l),std::abs(s.r))));sum+=.5*(sq(s.l)+sq(s.r));ll+=sq(s.l);rr+=sq(s.r);lr+=s.l*s.r;dl+=s.l;dr+=s.r;
        }
        if(peak>=.94)throw std::runtime_error("Print peak exceeds safety margin; lower PRINT_GAIN_DB.");
        fprintf(stderr,"FIFTY-SEVENTH / HEART | %.6f s | %d stereo frames | %d bytes | baked print gain %+.2f dB\n",duration,m.n,m.n*8,PRINT_GAIN_DB);
        fprintf(stderr,"sample peak %.2f dBFS | RMS %.2f dBFS | corr %.4f | L/R %.3f dB | DC %.2f dBFS\n",decibel(peak),decibel(sqrt(sum/m.n)),lr/sqrt(max(1e-20,ll*rr)),10*log10(max(1e-20,ll)/max(1e-20,rr)),decibel(max(std::abs(dl),std::abs(dr))/m.n));
        count=min(count,m.n-start);
        if(fwrite(m.studio.data()+start,sizeof(Stereo),count,stdout)!=size_t(count)||fflush(stdout))throw std::runtime_error(std::string("PCM write failed: ")+std::strerror(errno));
    }catch(const std::exception&e){fprintf(stderr,"%s\n",e.what());return 2;}
    return 0;
}
