#include "composition.hpp"
#include "workshop.hpp"
#include "landscape.hpp"
#include "pickup.hpp"
#include <cerrno>
#include <cstring>
#include <exception>
#include <stdexcept>

constexpr double PRINT_GAIN_DB=13.5; // included in PCM and AAC; no extra mux gain
constexpr double MUSIC_BALANCE_DB=2.4;
struct HighPass {
    double a,b,c,z1=0,z2=0;
    HighPass(){double w=tau*29.*dt,k=sin(w)*.707106781;a=(1+cos(w))*.5/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);}
    double operator()(double x){double y=a*x+z1;z1=z2+b*y-2*a*x;z2=a*x-c*y;return y;}
};
double number(const char*s){char*end=nullptr;double x=strtod(s,&end);if(!*s||!end||*end||!std::isfinite(x)||x<0)throw std::runtime_error("Invalid time.");return x;}
void cues(const Picture &c){
    puts("requested    seconds     frame     sample  cue");
    auto row=[&](double t,const char*label,bool exact=false){double s=exact?c.at(t):c.hit(t);printf("%8.3f  %10.6f  %7d  %9d  %s\n",t,s,int(std::lround(s*24)),samples(s),label);};
    auto local=[&](double shot,int f,const char*label){row(shot+f/24.,label,true);};
    local(7,41,"reject: paper tension");local(7,56,"reject: first terrible rip");local(7,92,"reject: half one in basket");local(7,99,"reject: half two in basket");
    for(double t:{13.05,14.44,15.92})row(t,"alone: watery footstep");row(17.10,"first distant searching crane call",true);
    local(20,50,"primary impression, unchanged");local(20,63,"primary ink lift, unchanged");
    local(20,89,"handle socket strains");local(20,94,"wooden plug pops free; cuff shoots up");
    local(20,97,"falling block edge knocks table");local(20,98,"accidental flat slap");
    local(20,102,"block settles on cleats");local(20,120,"handle jammed back into socket");
    local(20,126,"actual second ink lift and cuff");local(20,152,"two birds held in silence");
    local(28,67,"almost-tear: fibre strain");row(34.60,"ink begins wicking",true);row(37.30,"first breath",true);row(39.93,"new crane takes weight");
    row(42.90,"smaller answering crane call",true);row(43.18,"head reaction");
    for(double t:{48.78,49.36,51.88,52.32})row(t,"invitation: shuffle");row(50.15,"first bow");row(52.90,"answering bow");
    row(53.785,"gold reed flick");row(54.39,"gold reed caught");row(55.43,"gold reed released (silent)");row(56.46,"gold reed reaches lake");
    row(56.66,"wings unfurl",true);for(double t:{58.30,58.60,59.67,60.02})row(t,"first leap: wing stroke");
    row(60.50,"first landing");row(60.88,"partner landing");for(double t:{63.40,63.80,64.94,65.28})row(t,"second leap: wing stroke");
    row(65.85,"second landing");row(66.15,"partner landing");row(67.20,"great take-off");row(67.55,"partner take-off");
    for(double t:{68.62,70.10,72.66,75.33}){row(t,"air: main wing stroke");row(t+.24,"air: answering wing stroke");}
    row(70.20,"foreground ridge clears",true);row(77.55,"settle: first foot contact");row(78.04,"settle: second foot contact");row(81.46,"almost-touch (silent)");row(83.70,"absolute stillness",true);
    local(84,56,"paper tension released");local(84,125,"sheet rests on wood");local(91,51,"seal cord brush begins");local(91,52,"artist seal impression");local(91,73,"seal lifts");
    local(96,34,"deliberate first impression");local(96,49,"first lift");local(96,94,"deliberate second impression");local(96,108,"second lift");
    row(108.,"end-paper title",true);row(112.,"exclusive end",true);
}
int main(int argc,char**argv){
    static_assert(sizeof(Stereo)==8&&sizeof(float)==4,"float32 stereo required");
    try{
        if(argc>=2&&!std::strcmp(argv[1],"--cues")){cues(Picture{argc>2?number(argv[2]):112.});return 0;}
        if(argc<2||argc>4)throw std::runtime_error("Usage: ./render DURATION [START [LENGTH]] or ./render --cues [DURATION]");
        double duration=number(argv[1]);if(duration<1||duration>600)throw std::runtime_error("Duration must be 1 to 600 seconds.");
        int start=argc>2?samples(number(argv[2])):0,count=argc>3?samples(number(argv[3])):samples(duration)-start;
        if(start>samples(duration))throw std::runtime_error("Offset beyond film.");setup();Mix m(duration);
        if(!m.stem.empty()&&m.stem!="music"&&m.stem!="studio"&&m.stem!="world"&&m.stem!="calls"&&m.stem!="effects")throw std::runtime_error("Unknown SCORE_STEM.");
        compose(m);workshop(m);landscape(m);slipPickup(m);
        room(m.music,m.musicSend,2.04,1.);room(m.world,m.worldSend,2.67,.86,true);
        HighPass left,right;double peak=0,sum=0,ll=0,rr=0,lr=0,dl=0,dr=0;
        for(int i=0;i<m.n;i++){
            double t=i*dt,x=t*112./duration;
            double musicGate=(1.-rise(6.61,6.91,x)+rise(12.45,12.61,x))
                *(1.-rise(16.40,16.74,x)+rise(25.28,25.37,x))
                *(1.-rise(40.24,40.61,x)+rise(44.08,44.20,x))
                *(1.-rise(83.21,83.70,x)+rise(86.52,86.67,x))
                *(1.-rise(91.02,91.40,x)+rise(94.20,94.33,x));
            musicGate*=gain(MUSIC_BALANCE_DB);
            double worldGate=(1.-rise(19.83,20.,x)+rise(34.28,34.60,x))*(1.-rise(83.20,83.70,x));
            double print=gain(PRINT_GAIN_DB)*smooth(t/.008)*smooth((duration-t)/.29);
            auto &s=m.studio[i];s.l=float(left(s.l+musicGate*m.music[i].l+worldGate*m.world[i].l)*print);s.r=float(right(s.r+musicGate*m.music[i].r+worldGate*m.world[i].r)*print);
            if(!std::isfinite(s.l)||!std::isfinite(s.r))throw std::runtime_error("Non-finite sample.");
            peak=max(peak,double(max(std::abs(s.l),std::abs(s.r))));sum+=.5*(sq(s.l)+sq(s.r));ll+=sq(s.l);rr+=sq(s.r);lr+=s.l*s.r;dl+=s.l;dr+=s.r;
        }
        if(peak>=.94)throw std::runtime_error("Print peak exceeds safety margin; lower PRINT_GAIN_DB.");
        fprintf(stderr,"SECOND IMPRESSION | %.6f s | %d stereo frames | %d bytes | integrated print gain %+.2f dB\n",duration,m.n,m.n*8,PRINT_GAIN_DB);
        fprintf(stderr,"sample peak %.2f dBFS | RMS %.2f dBFS | corr %.4f | L/R %.3f dB | DC %.2f dBFS\n",decibel(peak),decibel(sqrt(sum/m.n)),lr/sqrt(max(1e-20,ll*rr)),10*log10(max(1e-20,ll)/max(1e-20,rr)),decibel(max(std::abs(dl),std::abs(dr))/m.n));
        count=min(count,m.n-start);
        if(fwrite(m.studio.data()+start,sizeof(Stereo),count,stdout)!=size_t(count)||fflush(stdout))throw std::runtime_error(std::string("PCM write failed: ")+std::strerror(errno));
    }catch(const std::exception&e){fprintf(stderr,"%s\n",e.what());return 2;}
    return 0;
}
