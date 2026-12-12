#include "composition.hpp"
#include "workshop.hpp"
#include "landscape.hpp"
#include "pickup.hpp"
#include "regret.hpp"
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
    struct Cue { double requested,at;const char *label; };
    vector<Cue> list;
    auto row=[&](double t,const char*label,bool exact=false){list.push_back({t,exact?c.at(t):c.hit(t),label});};
    auto local=[&](double shot,int f,const char*label){row(shot+f/24.,label,true);};
    local(7,41,"reject: paper tension");local(7,56,"reject: first terrible rip");local(7,92,"reject: half one in basket");local(7,99,"reject: half two in basket");
    local(12,50,"primary impression");local(12,63,"primary ink lift");
    local(12,89,"handle socket strains");local(12,94,"wooden plug pops free; cuff shoots up");
    local(12,97,"falling block edge knocks table");local(12,98,"accidental flat slap");
    local(12,102,"block settles; stunned hand");row(16.83,"held breath intake",true);
    local(12,129,"long human sigh; wrist sags");local(12,158,"sigh eases to silence");
    local(12,164,"peg catches rim");local(12,174,"peg slides into hole");local(12,177,"handle seats");local(12,188,"sticky block lift");
    local(12,212,"wood set aside with a thump");row(21.34,"leans close, quiet breath",true);
    local(12,245,"cuff and blotter approach");local(12,267,"blotter contact");
    local(12,277,"first short rub");local(12,290,"second short rub");
    local(12,305,"sticky blotter peel");local(12,320,"peel ends; studies failure");
    local(12,345,"one angry paper flick");local(12,356,"scrap falls into rejects");
    local(12,358,"hold; original tension returns at 28 seconds");
    local(28,67,"almost-tear: fibre strain");row(34.60,"ink begins wicking",true);row(37.30,"first breath",true);
    row(42.90,"FIRST crane call: the small new bird calls out",true);local(41,57,"first movement of the original crane");
    row(44.25,"older, lower crane answers",true);row(45.291666666667,"reply voice ends; room tail remains",true);
    for(auto hit:lake::feet)row(hit.t,lake::name(hit.kind));
    row(50.15,"first bow");row(52.90,"answering bow");
    row(53.785,"gold reed flick");row(54.39,"gold reed caught");row(55.43,"gold reed released (silent)");
    row(56.66,"wings unfurl",true);
    for(auto beat:lake::strokes)row(beat.time,beat.pan<0?"leading stroke":"partner stroke");
    row(70.20,"foreground ridge clears",true);row(81.46,"almost-touch (silent)");row(83.70,"absolute stillness",true);
    local(84,56,"paper tension released");local(84,125,"sheet rests on wood");local(91,51,"seal cord brush begins");local(91,52,"artist seal impression");local(91,73,"seal lifts");
    local(96,34,"deliberate first impression");local(96,49,"first lift");local(96,94,"deliberate second impression");local(96,108,"second lift");
    row(108.,"end-paper title",true);row(112.,"exclusive end",true);
    std::stable_sort(list.begin(),list.end(),[](const Cue&a,const Cue&b){return a.at<b.at;});
    for(auto q:list)
        printf("%8.3f  %10.6f  %7d  %9d  %s\n",q.requested,q.at,int(std::lround(q.at*24)),samples(q.at),q.label);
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
        compose(m);workshop(m);regret::perform(m);landscape(m);
        room(m.music,m.musicSend,2.04,1.);room(m.world,m.worldSend,2.67,.86,true);
        if(m.use("studio")){
            // Early reflections already belong to each prop. A short shared
            // return lets the wood and the printmaker occupy the same room.
            Track dry=m.studio;
            room(m.studio,dry,.57,.097);
        }
        // Each pair of landings gets a little space between the two voices.
        // Set fader points once at the picture frame, never chase audio peaks.
        vector<float> recess(m.n,1.f);
        for(auto hit:lake::feet)if(hit.kind==lake::Land||hit.kind==lake::Spring){
            int contact=samples(m.picture.hit(hit.t));
            double fall=hit.kind==lake::Land?.185:.106;
            for(int j=-samples(.092);j<samples(.372);j++){
                int i=contact+j;if(i<0||i>=m.n)continue;
                double lift=window(j*dt+.092,.464,.110,.273);
                recess[i]=std::min(recess[i],float(1.-fall*lift));
            }
        }
        HighPass left,right;double peak=0,sum=0,ll=0,rr=0,lr=0,dl=0,dr=0;
        for(int i=0;i<m.n;i++){
            double t=i*dt,x=t*112./duration;
            double musicGate=(1.-rise(6.61,6.91,x)+rise(27.75,28.,x))
                *(1.-rise(40.24,40.61,x)+rise(45.42,45.62,x))
                *(1.-rise(83.21,83.70,x)+rise(86.52,86.67,x))
                *(1.-rise(91.02,91.40,x)+rise(94.20,94.33,x));
            musicGate*=gain(MUSIC_BALANCE_DB)*recess[i];
            double worldGate=rise(34.28,34.60,x)*(1.-rise(83.20,83.70,x));
            double print=gain(PRINT_GAIN_DB)*smooth(t/.008)*smooth((duration-t)/.29);
            auto &s=m.studio[i];
            s.l=float(left(s.l+musicGate*m.music[i].l+worldGate*m.world[i].l)*print);
            s.r=float(right(s.r+musicGate*m.music[i].r+worldGate*m.world[i].r)*print);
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
