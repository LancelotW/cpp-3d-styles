#include "performance.hpp"
#include "edit.hpp"
#include "room_action.hpp"

double number(const char*s){char*e=nullptr;double x=strtod(s,&e);if(!*s||!e||*e||!std::isfinite(x)||x<0)throw std::runtime_error("Invalid time.");return x;}
int main(int argc,char**argv){
    static_assert(sizeof(Stereo)==8&&sizeof(float)==4,"float32 stereo required");
    try{
        if(argc>=2&&!strcmp(argv[1],"--cues")){Reprise::cues(argc>2?number(argv[2]):Reprise::duration);return 0;}
        if(argc<2||argc>4)throw std::runtime_error("Usage: ./render DURATION [START [LENGTH]] or ./render --cues [DURATION]");
        double duration=number(argv[1]);if(duration<1||duration>600)throw std::runtime_error("Duration must be 1 to 600 seconds.");
        int start=argc>2?samples(number(argv[2])):0,count=argc>3?samples(number(argv[3])):samples(duration)-start;
        if(start>samples(duration))throw std::runtime_error("Offset beyond film.");
        std::string stem=getenv("SCORE_STEM")?getenv("SCORE_STEM"):"";
        if(!stem.empty()&&stem!="music"&&stem!="wrapper"&&stem!="applause"&&stem!="effects"&&stem!="mechanics")throw std::runtime_error("Unknown SCORE_STEM.");
        setup();Track out;
        {Track old=originalPerformance(72.*duration/Reprise::duration);out=Reprise::cut(old,duration);}
        {Track room=Reprise::newRoom(duration);for(size_t i=0;i<out.size();i++){
            // Leave retained passages exactly at their original printed
            // float values; don't add zeros merely to route them through.
            if(room[i].l!=0)out[i].l+=room[i].l;
            if(room[i].r!=0)out[i].r+=room[i].r;
        }}
        double peak=0,sum=0,ll=0,rr=0,lr=0,dl=0,dr=0;
        for(const auto&s:out){
            if(!std::isfinite(s.l)||!std::isfinite(s.r))throw std::runtime_error("Non-finite sample.");
            peak=max(peak,double(max(std::abs(s.l),std::abs(s.r))));sum+=.5*(sq(s.l)+sq(s.r));ll+=sq(s.l);rr+=sq(s.r);lr+=s.l*s.r;dl+=s.l;dr+=s.r;
        }
        if(peak>=.94)throw std::runtime_error("Sample peak exceeds print safety margin.");
        int n=int(out.size());
        fprintf(stderr,"CONCERTO FOR CELLOPHANE | sugar paper %.6f s | %d stereo frames | %d bytes\n",duration,n,n*8);
        fprintf(stderr,"Original source gain %+.2f dB retained; additional print/mux gain 0 dB; zero offset\n",PRINT_GAIN_DB);
        fprintf(stderr,"sample peak %.2f dBFS | RMS %.2f dBFS | corr %.4f | L/R %.3f dB | DC %.2f dBFS\n",decibel(peak),decibel(sqrt(sum/n)),lr/sqrt(max(1e-20,ll*rr)),10*log10(max(1e-20,ll)/max(1e-20,rr)),decibel(max(std::abs(dl),std::abs(dr))/n));
        count=min(count,n-start);
        if(fwrite(out.data()+start,sizeof(Stereo),count,stdout)!=size_t(count)||fflush(stdout))throw std::runtime_error(std::string("PCM write failed: ")+std::strerror(errno));
    }catch(const std::exception&e){fprintf(stderr,"%s\n",e.what());return 2;}
    return 0;
}
