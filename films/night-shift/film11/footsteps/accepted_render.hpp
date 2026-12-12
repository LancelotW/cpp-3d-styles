#include "accepted_humans.hpp"
#include "accepted_centuries.hpp"
#include "accepted_clock.hpp"
#include <cerrno>
#include <cstring>
#include <exception>
#include <stdexcept>

constexpr double PRINT_GAIN_DB=14.8;
std::vector<char> preservedFull(double seconds,const std::string&stem);
struct Revision{double first,last;};
constexpr Revision pickups[]={{57.,63.},{65.02,67.48},{69.26,70.75},{80.68,102.10}};
double pickupGate(double t){
    double w=0.;
    for(auto q:pickups)w=max(w,window(t-q.first,q.last-q.first,.020,.11));
    return w;
}
double number(const char*s){
    char*end=nullptr;errno=0;double x=std::strtod(s,&end);
    if(errno||!*s||!end||*end||!std::isfinite(x))throw std::runtime_error("Invalid numeric argument");
    return x;
}
Stereo readPair(const std::vector<char>&pcm,int pair){
    Stereo s;
    if(pair>=0&&(size_t(pair)+1)*sizeof(Stereo)<=pcm.size())std::memcpy(&s,pcm.data()+size_t(pair)*sizeof(Stereo),sizeof(Stereo));
    return s;
}
int main(int argc,char**argv){
    try{
        if(argc>1&&std::string(argv[1])=="--cues"){cueList(argc>2?number(argv[2]):144.);return 0;}
        std::string stem;if(const char*env=std::getenv("SCORE_STEM"))stem=env;
        if(!stem.empty()&&stem!="score"&&stem!="close"&&stem!="world"&&stem!="pressure"&&stem!="museum"&&stem!="memory"&&stem!="effects")throw std::runtime_error("Unknown SCORE_STEM");
        if(argc>1&&std::string(argv[1])=="--original"){
            double oldDuration=argc>2?number(argv[2]):132.;
            if(oldDuration<=0||oldDuration>180)throw std::runtime_error("Original duration must be positive and at most 180 seconds");
            auto old=preservedFull(oldDuration,stem);
            if(std::fwrite(old.data(),1,old.size(),stdout)!=old.size()||std::fflush(stdout))throw std::runtime_error("Original PCM write failed");
            return 0;
        }
        if(argc>4)throw std::runtime_error("Usage: ./render DURATION [START [LENGTH]]");
        double duration=argc>1?number(argv[1]):144.;
        if(duration<=0||duration>180)throw std::runtime_error("Duration must be positive and at most 180 seconds");
        double start=argc>2?number(argv[2]):0.,length=argc>3?number(argv[3]):duration-start;
        if(start<0||length<0||start+length>duration+1e-7)throw std::runtime_error("Excerpt outside the requested duration");
        // First render the approved full original, then its pressure alone.
        // These calls are serial and require only the retained local source.
        auto old=preservedFull(duration*132./144.,stem);
        std::vector<char> oldPressure;
        if(stem.empty()||stem=="pressure"||stem=="effects")oldPressure=preservedFull(duration*132./144.,"pressure");
        setup();Mix m(duration);people(m);burialAndCenturies(m);
        early(m.close,m.closeSend,.72);space(m.close,m.closeSend,.46,.68);
        Low dcL(22.),dcR(22.);
        double peak=0.,sum=0.,ll=0.,rr=0.,lr=0.,dc=0.;int peakSample=0;
        const int insertion=samples(m.at(12.));
        const double print=gain(PRINT_GAIN_DB);
        for(int i=0;i<m.n;i++){
            double t=m.nominal(i*dt),l=0.,r=0.;
            if(t<85.){
                Stereo s=readPair(old,i);l=s.l;r=s.r;
                // The moving boat briefly opens a clear line to the quay.
                // Keep the oars and water; let the distant low field recede
                // a little while the small human contacts can be heard.
                if(t>57.18&&t<62.55){
                    Stereo p=readPair(oldPressure,i);
                    double opening=rise(57.18,57.42,t)*(1.-rise(61.75,62.55,t))*(1.-gain(-3.2));
                    l-=p.l*opening;r-=p.r*opening;
                }
            }else if(t<97.){
                // The old blast finishes where it happened. It disappears
                // beneath earth as the camera leaves the room, not after
                // the passage of centuries at the later coal shot.
                if(t<90.){
                    Stereo s=readPair(old,i);double leave=1.-rise(85.62,87.75,t);
                    l=s.l*leave;r=s.r*leave;
                }
                // A short preroll brings back only the original ash and
                // close material, so the cut at 97 has a continuous texture.
                if(t>96.80){
                    Stereo s=readPair(old,i-insertion),p=readPair(oldPressure,i-insertion);
                    double enter=rise(96.80,97.,t);l+=(s.l-p.l)*enter;r+=(s.r-p.r)*enter;
                }
            }else{
                Stereo s=readPair(old,i-insertion);l=s.l;r=s.r;
                if(t<102.10){
                    Stereo p=readPair(oldPressure,i-insertion);
                    double remove=1.-rise(101.80,102.10,t);l-=p.l*remove;r-=p.r*remove;
                }
            }
            double addL=m.close[i].l+m.world[i].l,addR=m.close[i].r+m.world[i].r;
            addL-=dcL(addL);addR-=dcR(addR);
            double amount=pickupGate(t)*print;
            l+=addL*amount;r+=addR*amount;
            if(!std::isfinite(l)||!std::isfinite(r))throw std::runtime_error("Nonfinite audio");
            if(amount==0.&&(t<85.||t>=102.10)){
                // Preserve the literal float words, including the signed
                // zeros at the end of the original remembered gesture.
                int sourcePair=t<85.?i:i-insertion;
                m.close[i]=readPair(old,sourcePair);l=m.close[i].l;r=m.close[i].r;
            }else m.close[i]={float(l),float(r)};
            double a=max(std::abs(l),std::abs(r));if(a>peak){peak=a;peakSample=i;}
            sum+=l*l+r*r;ll+=l*l;rr+=r*r;lr+=l*r;dc+=l+r;
        }
        if(peak>=.94)throw std::runtime_error("Master overload; lower the new material before printing");
        int first=samples(start),count=min(samples(length),m.n-first);
        if(std::fwrite(m.close.data()+first,sizeof(Stereo),count,stdout)!=size_t(count)||std::fflush(stdout))throw std::runtime_error(std::string("PCM write failed: ")+std::strerror(errno));
        std::fprintf(stderr,"BREAD | %.6f s | %d stereo pairs | %zu bytes | original print gain %+.2f dB already included\n",duration,count,size_t(count)*sizeof(Stereo),PRINT_GAIN_DB);
        std::fprintf(stderr,"sample peak %.2f dBFS at %.6f s | RMS %.2f dBFS | correlation %.5f | L/R %.3f dB | DC %.2f dBFS\n",db(peak),peakSample*dt,db(sqrt(sum/(2*m.n))),lr/sqrt(ll*rr+1e-300),10*log10((ll+1e-300)/(rr+1e-300)),db(std::abs(dc)/(2*m.n)));
    }catch(const std::exception&e){std::fprintf(stderr,"render: %s\n",e.what());return 1;}
    return 0;
}
