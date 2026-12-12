#include "gallery.hpp"
#include "hearth.hpp"
#include "current.hpp"
#include "clock.hpp"
#include <cerrno>
#include <cstring>
#include <exception>
#include <stdexcept>

std::vector<char> preservedFull(double seconds,const std::string&stem);
std::vector<char> acceptedFull(double seconds,const std::string&stem);

static double number(const char*value){
    char*end=nullptr;errno=0;double x=std::strtod(value,&end);
    if(errno||!*value||!end||*end||!std::isfinite(x))throw std::runtime_error("Invalid numeric argument");
    return x;
}
int main(int argc,char**argv){
    try{
        std::string mode=argc>1?argv[1]:"";
        if(mode=="--cues"){cueList(argc>2?number(argv[2]):FILM_SECONDS);return 0;}
        std::string stem;if(const char*value=std::getenv("SCORE_STEM"))stem=value;
        if(!stem.empty()&&stem!="score"&&stem!="close"&&stem!="world"&&stem!="pressure"&&stem!="museum"&&stem!="memory"&&stem!="effects")throw std::runtime_error("Unknown SCORE_STEM");
        if(mode=="--dub"||mode=="--original"){
            if(argc>3)throw std::runtime_error("Unexpected arguments");
            double duration=argc>2?number(argv[2]):(mode=="--dub"?144.:132.);
            if(duration<=0||duration>180.)throw std::runtime_error("Duration must be positive and at most 180 seconds");
            auto pcm=mode=="--dub"?acceptedFull(duration,stem):preservedFull(duration,stem);
            if(std::fwrite(pcm.data(),1,pcm.size(),stdout)!=pcm.size()||std::fflush(stdout))throw std::runtime_error("PCM write failed");
            std::fprintf(stderr,"BREAD | retained %s | %.6f s | %zu PCM bytes\n",mode.c_str(),duration,pcm.size());
            return 0;
        }
        if(argc>4)throw std::runtime_error("Usage: ./render DURATION [START [LENGTH]]");
        double duration=argc>1?number(argv[1]):FILM_SECONDS;
        if(duration<=0||duration>180.)throw std::runtime_error("Duration must be positive and at most 180 seconds");
        double start=argc>2?number(argv[2]):0.,length=argc>3?number(argv[3]):duration-start;
        if(start<0||length<0||start+length>duration+1e-7)throw std::runtime_error("Excerpt outside the requested duration");
        setup();
        // Use a single current-cut clock for all six buses. The retained
        // generators above are still available for archival comparisons.
        Mix m(duration,FILM_SECONDS);
        table::morning(m);table::work(m);table::outside(m);current::eruption(m);
        if(m.use("score")){
            early(m.score,m.scoreSend,.81);space(m.score,m.scoreSend,1.17,1.04);
        }
        if(m.use("close")){
            early(m.close,m.closeSend,.79);space(m.close,m.closeSend,.60,.86);
        }
        int total=m.n,roomAt=samples(m.at(MUSEUM_CUT));
        Mix room((total-roomAt)*dt,FILM_SECONDS-MUSEUM_CUT);
        if(m.use("museum")){
            modernGallery(room);
            vault(room.museum,room.museumSend);
        }
        const int quietStart=samples(m.at(DARK_CUT+CUT_RELEASE));
        const int quietEnd=samples(m.at(ROOM_RETURN));
        Low dcL(22.),dcR(22.),wallL(4900.),wallR(4900.),mellowL(2470.),mellowR(2470.);
        Band beamL(92.,2.9),beamR(107.,2.53),joistL(211.,2.18),joistR(239.,1.87);
        const double print=gain(14.8),score=gain(-6.),gallery=gain(11.);
        Track master(total);double peak=0,sum=0,ll=0,rr=0,lr=0,dc=0;int peakSample=0;
        for(int i=0;i<total;i++){
            double t=m.nominal(i*dt);
            double inside=rise(64.943,65.079,t)*(1-rise(70.68,71.116,t));
            // The masonry filters the top of the roar on entry. The
            // floor and joists conduct its low part until the breach.
            double lastRoom=rise(79.878,80.258,t)*(1-rise(80.984,81.942,t));
            double buried=rise(82.34,85.18,t);
            double cutoff=5050.*(1.-.87*inside)*std::exp(-2.94*lastRoom)*(1.-.955*buried);
            wallL.set(cutoff);wallR.set(cutoff);
            double power=(1.-.234*inside)*(1.-.49*lastRoom)*(1.-.69*buried);
            double note=score*(1-rise(38.92,39.22,t));
            double pl=wallL(m.pressure[i].l),pr=wallR(m.pressure[i].r);
            double roomTone=.27*lastRoom+.12*inside;
            double l=m.close[i].l+m.world[i].l+power*pl+note*mellowL(m.score[i].l);
            double r=m.close[i].r+m.world[i].r+power*pr+note*mellowR(m.score[i].r);
            l+=roomTone*(beamL(pl)+.44*joistL(pl));
            r+=roomTone*(beamR(pr)+.44*joistR(pr));
            double shut=1-rise(DARK_CUT,DARK_CUT+CUT_RELEASE,t);
            l=l*shut+m.memory[i].l;r=r*shut+m.memory[i].r;
            int j=i-roomAt;
            if(j>=0&&j<room.n){
                l+=gallery*room.museum[j].l;r+=gallery*room.museum[j].r;
            }
            double cut=rise(0,.006,t)*(1-rise(100.76,FILM_SECONDS,t))*print;
            l=(l-dcL(l))*cut;r=(r-dcR(r))*cut;
            if(i>=quietStart&&i<quietEnd){l=r=0;dcL.y=dcR.y=0;}
            if(!std::isfinite(l)||!std::isfinite(r))throw std::runtime_error("Nonfinite audio");
            master[i]={float(l),float(r)};
            double a=max(std::abs(l),std::abs(r));
            if(a>peak){peak=a;peakSample=i;}sum+=l*l+r*r;ll+=l*l;rr+=r*r;lr+=l*r;dc+=l+r;
        }
        if(peak>=.94){std::fprintf(stderr,"overload %.3f at %.5f s\n",peak,peakSample*dt);throw std::runtime_error("Master overload");}
        int first=samples(start),count=min(samples(length),total-first);
        if(std::fwrite(master.data()+first,sizeof(Stereo),count,stdout)!=size_t(count)||std::fflush(stdout))throw std::runtime_error("PCM write failed");
        std::fprintf(stderr,"BREAD | footsteps and label | %.6f s | %d stereo pairs | %zu bytes | print gain +14.80 dB | gallery balance +11.00 dB | memory %+.2f dB\n",duration,count,size_t(count)*sizeof(Stereo),MEMORY_ATTENUATION_DB);
        std::fprintf(stderr,"sample peak %.2f dBFS at %.6f s | RMS %.2f dBFS | correlation %.5f | L/R %.3f dB | DC %.2f dBFS\n",db(peak),peakSample*dt,db(sqrt(sum/(2*total))),lr/sqrt(ll*rr+1e-300),10*log10((ll+1e-300)/(rr+1e-300)),db(std::abs(dc)/(2*total)));
    }catch(const std::exception&e){std::fprintf(stderr,"render: %s\n",e.what());return 1;}
    return 0;
}
