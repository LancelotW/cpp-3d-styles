#include "score.hpp"
#include "foley.hpp"
#include "stage.hpp"
#include <cerrno>
#include <cstring>
#include <stdexcept>

constexpr double PRINT_GAIN_DB=18.8;
struct HighPass {
    double a,b,c,z1=0,z2=0;
    HighPass(){double w=tau*27*dt,k=sin(w)*.707106781;a=(1+cos(w))*.5/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);}
    double operator()(double x){double y=a*x+z1;z1=z2+b*y-2*a*x;z2=a*x-c*y;return y;}
};
inline double number(const char*s){char*end=nullptr;double x=strtod(s,&end);if(!*s||!end||*end||!std::isfinite(x)||x<0)throw std::runtime_error("Invalid time.");return x;}
int main(int argc,char**argv){
    static_assert(sizeof(Stereo)==8&&sizeof(float)==4,"float32 stereo required");
    try{
        if(argc<2||argc>4)throw std::runtime_error("Usage: ./render DURATION [START [LENGTH]]");
        double duration=number(argv[1]);if(duration<1||duration>120)throw std::runtime_error("Duration must be 1 to 120 seconds; the film is 84 seconds.");
        int start=argc>2?samples(number(argv[2])):0,count=argc>3?samples(number(argv[3])):samples(duration)-start;
        if(start>samples(duration))throw std::runtime_error("Offset beyond film.");
        setup();Mix m(duration);
        if(!m.stem.empty()&&m.stem!="music"&&m.stem!="snare"&&m.stem!="desk"&&m.stem!="body"&&m.stem!="city"&&m.stem!="effects")throw std::runtime_error("Unknown SCORE_STEM.");
        score(m);Typewriter{m}.score();BodyFoley{m}.score();city(m);
        stage(m.music,m.musicSend);
        room(m.music,m.musicSend,1.486,.673);room(m.studio,m.foleySend,.396,.208);room(m.world,m.worldSend,.84,.163,true);
        HighPass left,right;double peak=0,energy=0,ll=0,rr=0,lr=0,dcL=0,dcR=0;
        const double print=gain(PRINT_GAIN_DB);
        for(int i=0;i<m.n;i++){
            double t=i*dt;
            // All instrumental and reflection energy stops at the eighth
            // counted crossing. Only the actual typebar and human cloth are
            // left. The report's stillness is literal digital silence.
            double cut=1.;if(t>=47.94&&t<55.50)cut=1.-smooth((t-47.94)/.060);
            double silent=(t>=52.75&&t<55.50)?0.:1.;
            double master=print*smooth(t/.004)*smooth((duration-t)/.016)*silent;
            auto&s=m.studio[i];
            double xL=s.l+cut*m.music[i].l+m.world[i].l,xR=s.r+cut*m.music[i].r+m.world[i].r;
            // A final 10 ms settles the platen before the locked stop frame.
            if(t>=52.74&&t<52.75){double z=1.-smooth((t-52.74)/.01);xL*=z;xR*=z;}
            s.l=float(left(xL)*master);s.r=float(right(xR)*master);
            if(!std::isfinite(s.l)||!std::isfinite(s.r))throw std::runtime_error("Non-finite sample.");
            peak=max(peak,double(max(std::abs(s.l),std::abs(s.r))));energy+=.5*(sq(s.l)+sq(s.r));ll+=sq(s.l);rr+=sq(s.r);lr+=s.l*s.r;dcL+=s.l;dcR+=s.r;
        }
        if(peak>=.94)throw std::runtime_error("Print peak exceeds headroom; lower PRINT_GAIN_DB.");
        fprintf(stderr,"THE TRESPASSER / THE OFFICER | %.6f s | %d stereo frames | %d bytes | C++ print gain %+.2f dB\n",duration,m.n,m.n*8,PRINT_GAIN_DB);
        fprintf(stderr,"sample peak %.2f dBFS | RMS %.2f dBFS | corr %.5f | L/R %.3f dB | DC %.2f dBFS\n",decibel(peak),decibel(sqrt(energy/m.n)),lr/sqrt(max(1e-20,ll*rr)),10*log10(max(1e-20,ll)/max(1e-20,rr)),decibel(max(std::abs(dcL),std::abs(dcR))/m.n));
        count=min(count,m.n-start);
        if(fwrite(m.studio.data()+start,sizeof(Stereo),count,stdout)!=size_t(count)||fflush(stdout))throw std::runtime_error(std::string("PCM write failed: ")+std::strerror(errno));
    }catch(const std::exception&e){fprintf(stderr,"%s\n",e.what());return 2;}
    return 0;
}
