#include "score.hpp"
#include "foley.hpp"
#include <cerrno>
#include <limits>

constexpr double PRINT_GAIN_DB=8.0;
constexpr double MUSIC_BALANCE_DB=-2.4;
bool number(const char* s,double& value){char* end=nullptr;errno=0;value=strtod(s,&end);return errno==0&&end!=s&&*end=='\0'&&std::isfinite(value);}
int main(int argc,char** argv){
    if(argc!=2&&argc!=4){fprintf(stderr,"Usage: ./render SECONDS [START LENGTH]\n");return 2;}
    double duration=0,start=0,length=0;bool valid=number(argv[1],duration);length=duration;
    if(argc==4)valid=number(argv[2],start)&&number(argv[3],length)&&valid;
    if(!valid||abs(duration-96.)>1e-8||start<0||length<=0||start+length>duration+1e-8){fprintf(stderr,"Bellinis is exactly 96 seconds. Invalid range.\n");return 2;}
    setup();Mix m(duration);
    if(m.stem.empty()||m.stem=="music")compose(m);
    if(m.stem!="music")foley(m);
    colonnade(m.music,m.musicSend,.63,.80);colonnade(m.foley,m.foleySend,.28,.52);colonnade(m.world,m.worldSend,.36,.60);
    const int first=samples(start),end=min(m.n,first+samples(length));double peak=0,sum=0;uint64_t count=0;
    const double level=gain(PRINT_GAIN_DB),musicLevel=gain(MUSIC_BALANCE_DB);vector<Stereo> buffer;buffer.reserve(4096);
    for(int i=first;i<end;i++){
        double t=i*dt,g=scoreGate(t)*musicLevel,a=0,b=0;
        if(m.stem.empty()||m.stem=="music"){a+=m.music[i].l*g;b+=m.music[i].r*g;}
        if(m.stem.empty()||m.stem=="foley"||m.stem=="effects"){a+=m.foley[i].l;b+=m.foley[i].r;}
        if(m.stem.empty()||m.stem=="world"||m.stem=="effects"){a+=m.world[i].l;b+=m.world[i].r;}
        a*=level;b*=level;
        if(!std::isfinite(a)||!std::isfinite(b)){fprintf(stderr,"Nonfinite sample at %d\n",i);return 3;}
        peak=max(peak,max(abs(a),abs(b)));sum+=a*a+b*b;count+=2;buffer.push_back({float(a),float(b)});
        if(buffer.size()==4096||i+1==end){if(fwrite(buffer.data(),sizeof(Stereo),buffer.size(),stdout)!=buffer.size()){perror("PCM write");return 4;}buffer.clear();}
    }
    fprintf(stderr,"THE FLYING BELLINIS | %d stereo frames | 48000 Hz f32le | source gain %+.2f dB | music balance %+.2f dB | sample peak %.3f dBFS | RMS %.3f dBFS | stem %s\n",end-first,PRINT_GAIN_DB,MUSIC_BALANCE_DB,db(peak),db(sqrt(sum/count)),m.stem.empty()?"mix":m.stem.c_str());
    return fflush(stdout)==0?0:5;
}
