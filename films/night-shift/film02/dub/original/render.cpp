#include "band.hpp"
#include "leaves.hpp"
#include <cerrno>
#include <cstring>
#include <exception>
#include <stdexcept>

constexpr double PRINT_GAIN_DB=8.0; // included in stdout and the listening print
struct HighPass {
    double a,b,c,z1=0,z2=0;
    HighPass(){double w=tau*27.*dt,k=sin(w)*.707106781;a=(1+cos(w))*.5/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);}
    double operator()(double x){double y=a*x+z1;z1=z2+b*y-2*a*x;z2=a*x-c*y;return y;}
};
double number(const char *s){char *end=nullptr;double x=strtod(s,&end);if(!*s||!end||*end||!std::isfinite(x)||x<0)throw std::runtime_error("Invalid time.");return x;}
void cues(const Picture &c){
    puts("requested    seconds     frame     sample  cue");
    auto row=[&](double requested,const char* label,bool exact=false){double s=exact?c.at(requested):c.hit(requested);printf("%8.3f  %10.6f  %7d  %9d  %s\n",requested,s,int(std::lround(s*24)),samples(s),label);};
    row(4.65,"speck whump");row(6.05,"impeccable halt");row(8.5,"first leaf enters");row(9.7,"entrance seals");
    row(10.8,"first leaf floor tick");row(11.4,"first leaf rests");row(14.3,"amber indicator");row(16.35,"body settles");
    row(20.1,"first sensor");row(20.4,"doors open");row(20.57,"puff");row(21.18,"leaf flicks down");row(21.6,"doors open fully");
    row(22.4,"original leaf captured");row(22.48,"visitor 1 crosses threshold");row(22.78,"visitor 2 crosses threshold");row(23.1,"visitor 3 crosses threshold");
    row(23.62,"visitor floor tap 1");row(24.08,"visitor floor tap 2");row(24.42,"visitor floor tap 3");row(25.05,"late scoot begins");row(25.58,"late scoot ends");
    row(28.2,"slalom capture 1");row(29.3,"entrance closes");row(30.15,"slalom capture 2");row(30.6,"entrance seals");row(32.25,"slalom capture 3");
    row(33.45,"brush off boil");row(36.2,"notices the missed leaf");row(38.0,"tentative approach");row(45.75,"tip and sensor click");row(46.1,"doors crack");row(46.62,"tiny leaf lifts");
    row(47.07,"gale enters");row(47.38,"leaves strike machine");row(47.65,"first spiral / doors fully open");row(49.12,"hollow lull");row(49.43,"second wave");row(50.65,"second wave recedes");
    row(52.15,"machine stops");row(52.45,"odd skitters remain");row(53.9,"doors closed for good");row(54.63,"residual floor taps");row(55.2,"last leaf lands on machine");
    row(57.55,"half-hearted brush begins");row(58.15,"half-turn ends");row(59.05,"amber lamp relay off");row(59.25,"turns away");row(60.85,"turn complete");
    row(61.3,"departure");row(62.8,"gracious lift ding");row(65.49,"red leaf slips off");row(65.5,"sill crossing");row(66.31,"red leaf beside sill");row(67.2,"faces us");
    row(67.7,"lift closes");row(69.15,"red leaf through crack");row(69.45,"lift seals");row(71.3,"red leaf inside");row(72.6,"last turn begins");row(73.25,"last turn ends");row(74.15,"amber lamp returns");
    row(75.,"title band button",true);row(76.70,"leaf becomes dot of i",true);row(78.,"exclusive end",true);
}
int main(int argc,char **argv){
    static_assert(sizeof(Stereo)==8 && sizeof(float)==4,"float32 stereo required");
    try{
        if(argc>=2&&!std::strcmp(argv[1],"--cues")){cues(Picture{argc>2?number(argv[2]):78.});return 0;}
        if(argc<2||argc>4)throw std::runtime_error("Usage: ./render DURATION [START [LENGTH]] or ./render --cues [DURATION]");
        double duration=number(argv[1]);if(duration<1||duration>600)throw std::runtime_error("Duration must be 1 to 600 seconds.");
        int start=argc>2?samples(number(argv[2])):0,count=argc>3?samples(number(argv[3])):samples(duration)-start;
        if(start>samples(duration))throw std::runtime_error("Offset beyond film.");
        setup();Mix m(duration);
        if(!m.stem.empty()&&m.stem!="music"&&m.stem!="machine"&&m.stem!="doors"&&m.stem!="leaves"&&m.stem!="effects")throw std::runtime_error("Unknown SCORE_STEM.");
        music(m);acousticRoom(m);effects(m);HighPass left,right;
        double peak=0,sum=0,ll=0,rr=0,lr=0,dl=0,dr=0;
        for(int i=0;i<m.n;i++){
            const double t=i*dt,x=t*78./duration;
            const double halt=1.-rise(5.98,6.10,x)+rise(16.98,17.22,x);
            const double sensor=1.-rise(19.94,20.15,x)+rise(27.08,27.30,x);
            const double perfect=1.-rise(33.17,33.65,x)+rise(61.25,61.46,x);
            const double lift=1.-rise(67.25,67.72,x)+rise(74.97,75.,x);
            const double score=halt*sensor*perfect*lift;
            const double print=gain(PRINT_GAIN_DB)*smooth(t/.009)*smooth((duration-t)/.23);
            auto &s=m.effects[i];s.l=float(left(s.l+score*m.music[i].l)*print);s.r=float(right(s.r+score*m.music[i].r)*print);
            if(!std::isfinite(s.l)||!std::isfinite(s.r))throw std::runtime_error("Non-finite sample.");
            peak=max(peak,double(max(std::abs(s.l),std::abs(s.r))));sum+=.5*(sq(s.l)+sq(s.r));ll+=sq(s.l);rr+=sq(s.r);lr+=s.l*s.r;dl+=s.l;dr+=s.r;
        }
        if(peak>=.94)throw std::runtime_error("Print peak exceeds safety margin; lower PRINT_GAIN_DB.");
        fprintf(stderr,"AUTOMATIC | %.6f s | %d stereo frames | %d bytes | integrated print gain %+.2f dB\n",duration,m.n,m.n*8,PRINT_GAIN_DB);
        fprintf(stderr,"sample peak %.2f dBFS | RMS %.2f dBFS | corr %.4f | L/R %.3f dB | DC %.2f dBFS\n",decibel(peak),decibel(sqrt(sum/m.n)),lr/sqrt(max(1e-20,ll*rr)),10*log10(max(1e-20,ll)/max(1e-20,rr)),decibel(max(std::abs(dl),std::abs(dr))/m.n));
        count=min(count,m.n-start);
        if(fwrite(m.effects.data()+start,sizeof(Stereo),count,stdout)!=size_t(count)||fflush(stdout))throw std::runtime_error(std::string("PCM write failed: ")+std::strerror(errno));
    }catch(const std::exception &e){fprintf(stderr,"%s\n",e.what());return 2;}
    return 0;
}
