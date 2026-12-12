#include "duet.hpp"
#include "foley.hpp"
#include <cerrno>
#include <limits>
#include <stdexcept>

constexpr double PRINT_GAIN_DB=8.0;
constexpr double MUSIC_BALANCE_DB=-2.4;
std::vector<char> originalFull(const std::string&stem);
static double number(const char*s){
    char*end=nullptr;errno=0;double value=strtod(s,&end);
    if(errno||end==s||*end!='\0'||!std::isfinite(value))throw std::runtime_error("Invalid number");return value;
}
int main(int argc,char**argv){
    try{
        if(argc==2&&std::string(argv[1])=="--cues"){together::printCues();return 0;}
        std::string stem;if(const char*value=getenv("SCORE_STEM"))stem=value;
        if(!stem.empty()&&stem!="music"&&stem!="foley"&&stem!="world"&&stem!="effects")throw std::runtime_error("Unknown SCORE_STEM");
        if(argc==2&&std::string(argv[1])=="--original"){
            auto pcm=originalFull(stem);
            if(fwrite(pcm.data(),1,pcm.size(),stdout)!=pcm.size()||fflush(stdout))throw std::runtime_error("PCM write failed");
            fprintf(stderr,"THE FLYING BELLINIS | complete retained 96-second original | %zu bytes\n",pcm.size());return 0;
        }
        if(argc!=2&&argc!=4)throw std::runtime_error("Usage: ./render 120 [START LENGTH]");
        double duration=number(argv[1]),start=argc==4?number(argv[2]):0.,length=argc==4?number(argv[3]):duration;
        if(abs(duration-together::duration)>1e-8||start<0||length<=0||start+length>duration+1e-8)throw std::runtime_error("TOGETHER is exactly 120 seconds; invalid range");
        setup();Mix m(duration);
        if(stem.empty()||stem=="music")duet(m);
        if(stem!="music")performance(m);
        colonnade(m.music,m.musicSend,.71,.92);
        colonnade(m.foley,m.foleySend,.43,.88);
        colonnade(m.world,m.worldSend,.51,.90);
        water::perspective(m.world);
        const int first=samples(start),end=min(m.n,first+samples(length));
        double peak=0,sum=0,ll=0,rr=0,lr=0,dcL=0,dcR=0;int peakFrame=0;
        const double level=gain(PRINT_GAIN_DB),musicLevel=gain(MUSIC_BALANCE_DB);
        vector<Stereo> buffer;buffer.reserve(4096);
        for(int i=first;i<end;i++){
            double t=i*dt,a=0,b=0,g=scoreGate(t)*musicLevel;
            if(stem.empty()||stem=="music"){a+=m.music[i].l*g;b+=m.music[i].r*g;}
            if(stem.empty()||stem=="foley"||stem=="effects"){a+=m.foley[i].l;b+=m.foley[i].r;}
            if(stem.empty()||stem=="world"||stem=="effects"){a+=m.world[i].l;b+=m.world[i].r;}
            double finish=smooth((duration-t)/.055);
            Stereo s{float(a*level*finish),float(b*level*finish)};
            if(!std::isfinite(s.l)||!std::isfinite(s.r))throw std::runtime_error("Nonfinite PCM");
            double p=max(abs(s.l),abs(s.r));if(p>peak){peak=p;peakFrame=i;}
            a=s.l;b=s.r;sum+=a*a+b*b;ll+=a*a;rr+=b*b;lr+=a*b;dcL+=a;dcR+=b;
            if(p>=.94)throw std::runtime_error("Overload: lower the new material before printing");
            buffer.push_back(s);
            if(buffer.size()==4096||i+1==end){if(fwrite(buffer.data(),sizeof(Stereo),buffer.size(),stdout)!=buffer.size())throw std::runtime_error("PCM write failed");buffer.clear();}
        }
        double frames=end-first;
        fprintf(stderr,"THE FLYING BELLINIS | TOGETHER | %d stereo frames | 48000 Hz f32le | source gain %+.2f dB | music balance %+.2f dB | complete lido mix\n",end-first,PRINT_GAIN_DB,MUSIC_BALANCE_DB);
        fprintf(stderr,"sample peak %.3f dBFS at %.6f | RMS %.3f dBFS | stereo correlation %.6f | mono RMS %.3f dBFS | DC L/R %.9g %.9g | stem %s\n",db(peak),peakFrame*dt,db(sqrt(sum/(2*frames))),lr/sqrt(max(1e-60,ll*rr)),db(sqrt((ll+rr+2*lr)/(4*frames))),dcL/frames,dcR/frames,stem.empty()?"mix":stem.c_str());
        if(fflush(stdout))throw std::runtime_error("PCM flush failed");return 0;
    }catch(const std::exception&e){fprintf(stderr,"render: %s\n",e.what());return 2;}
}
