#include "music.hpp"
#include "mechanics.hpp"
#include "offshore.hpp"
#include "fuse.hpp"
#include <cerrno>
#include <cstring>
#include <exception>
#include <stdexcept>

// This gain belongs to the final print. The encoder must not add another one.
constexpr double PRINT_GAIN_DB=10.8;

struct HighPass {
    double a,b,c,z1=0,z2=0;
    HighPass(){double w=tau*28.*dt,k=sin(w)*.707106781;a=(1+cos(w))*.5/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);}
    double operator()(double x){double y=a*x+z1;z1=z2+b*y-2*a*x;z2=a*x-c*y;return y;}
};
double value(const char *s){char *end=nullptr;double x=strtod(s,&end);if(!*s||!end||*end||!std::isfinite(x)||x<0)throw std::runtime_error("Invalid time.");return x;}
void cues(const Picture &c){
    auto row=[](double s,const char *label){fprintf(stdout,"%10.6f  %7d  %9d  %s\n",s,int(std::lround(s*24)),samples(s),label);};
    puts(" seconds       frame     sample  cue");
    row(c.at(7),"offshore cockpit perspective");row(c.blackout(),"power loss");
    row(c.at(11.1),"engines take additional load");row(c.at(12),"snow-level lamp; aircraft remains far offscreen");
    row(c.switchDown(),"first residual filament failure");row(c.switchUp(),"last brittle filament failure; no recovery");
    row(c.at(15),"first offshore circuit begins");row(c.at(17.5),"aircraft broadside / nearest point");row(c.at(21),"first offshore circuit has receded");
    row(c.engineCatch(),"engine catches");row(c.truckLights(),"truck headlamps on");
    row(c.at(38.04),"second offshore arc");row(c.at(40.7),"aircraft enters cloud");row(c.at(41.8),"aircraft hidden by cloud");
    row(c.micGrip(),"mic gripped");row(c.micFree(),"mic clip releases");row(c.keyDown(),"push-to-talk depressed");row(c.lampsOff(),"truck headlamps off");row(c.keyUp(),"push-to-talk released; receiver squelch returns");
    row(c.firstLamp(),"first row lamps");row(c.lastLamp(),"last row lamps");row(c.touchdown(),"main wheels");row(c.noseDown(),"nose wheel");
    row(c.planeFlash(0),"aircraft thanks 1");row(c.planeFlash(1),"aircraft thanks 2");
    row(c.at(76+Rescue::runout(1)),"starboard stops");row(c.at(76+Rescue::runout(-1)),"port stops");
    row(c.truckFlash(0),"truck replies 1");row(c.truckFlash(1),"truck replies 2");row(c.at(87),"title");row(c.duration,"end");
}
int main(int argc,char **argv){
    static_assert(sizeof(Stereo)==8 && sizeof(float)==4,"float32 stereo required");
    try{
        if(argc>=2&&!std::strcmp(argv[1],"--cues")){cues(Picture{argc>2?value(argv[2]):91.});return 0;}
        if(argc<2||argc>4)throw std::runtime_error("Usage: ./render DURATION [START [LENGTH]] or ./render --cues [DURATION]");
        double duration=value(argv[1]);if(duration<1||duration>600)throw std::runtime_error("Duration must be 1 to 600 seconds.");
        int start=argc>2?samples(value(argv[2])):0,count=argc>3?samples(value(argv[3])):samples(duration)-start;
        if(start>samples(duration))throw std::runtime_error("Offset beyond film.");
        setup();Mix mix(duration);
        if(!mix.stem.empty()&&mix.stem!="music"&&mix.stem!="engine"&&mix.stem!="mechanics"&&mix.stem!="effects")throw std::runtime_error("Unknown SCORE_STEM.");
        if(mix.use("music")){compose(mix);acousticRoom(mix);}
        mechanics(mix);offshore(mix);filamentAndRadio(mix);
        const auto &c=mix.picture;HighPass left,right;
        double peak=0,sum=0,dcL=0,dcR=0,ll=0,rr=0,lr=0;
        for(int i=0;i<mix.n;i++){
            double t=i*dt;
            const double powerMute=(1.-rise(c.at(10.72),c.at(10.80),t))+rise(c.at(21),c.at(22),t);
            const double circleHush=1.-rise(c.at(40.72),c.at(41.08),t)+rise(c.at(43.10),c.at(43.36),t);
            const double waiting=1.-rise(c.at(51.18),c.at(51.56),t)+rise(c.at(53.80),c.at(54.02),t);
            const double score=powerMute*circleHush*waiting;
            const double print=gain(PRINT_GAIN_DB)*smooth(t/.012)*smooth((duration-t)/.68);
            auto &s=mix.effects[i];s.l=float(left(s.l+score*mix.music[i].l)*print);s.r=float(right(s.r+score*mix.music[i].r)*print);
            if(!std::isfinite(s.l)||!std::isfinite(s.r))throw std::runtime_error("Non-finite audio.");
            peak=max(peak,double(max(std::abs(s.l),std::abs(s.r))));sum+=.5*(sq(s.l)+sq(s.r));
            dcL+=s.l;dcR+=s.r;ll+=sq(s.l);rr+=sq(s.r);lr+=s.l*s.r;
        }
        if(peak>=.94)throw std::runtime_error("Print peak exceeds the safety margin; lower PRINT_GAIN_DB.");
        fprintf(stderr,"BORROWED LIGHT | %.6f s | %d stereo frames | %d bytes | integrated print gain %+.2f dB\n",duration,mix.n,mix.n*8,PRINT_GAIN_DB);
        fprintf(stderr,"sample peak %.2f dBFS | RMS %.2f dBFS | corr %.4f | L/R %.3f dB | DC %.2f dBFS\n",decibel(peak),decibel(std::sqrt(sum/mix.n)),lr/std::sqrt(max(1e-20,ll*rr)),10*std::log10(max(1e-20,ll)/max(1e-20,rr)),decibel(max(std::abs(dcL),std::abs(dcR))/mix.n));
        count=min(count,mix.n-start);
        if(fwrite(mix.effects.data()+start,sizeof(Stereo),count,stdout)!=size_t(count)||fflush(stdout))throw std::runtime_error(std::string("PCM write failed: ")+std::strerror(errno));
    }catch(const std::exception &e){fprintf(stderr,"%s\n",e.what());return 2;}
    return 0;
}
