#include "press.h"
#include "reels.h"
#include <chrono>
#include <charconv>
#include <limits>
#include <cstring>
#include <cstdlib>

namespace wire {
namespace {
struct Clock {
    using C=std::chrono::steady_clock;
    C::time_point begin=C::now(),last=begin;
    bool active=bool(std::getenv("TIME"));
    void log(const char*label){
        if(!active)return;
        auto now=C::now();
        double d=std::chrono::duration<double>(now-last).count();
        std::fprintf(stderr,"  %s %.3f",label,d);last=now;
    }
    ~Clock(){
        if(active)std::fprintf(stderr,"   total %.3f s\n",std::chrono::duration<double>(C::now()-begin).count());
    }
};
bool draw(double t,int w,int h){
    Clock clock;
    Frame f=view(t,w,h);
    int ss=2;
#ifdef REHEARSAL
    if(const char* a=std::getenv("SS"))ss=std::clamp(std::atoi(a),1,3);
#endif
    if(clock.active)std::fprintf(stderr,"t %8.3f",t);
    Film film(f,ss);Canvas p(&film,f);clock.log("open");
    film.layer=Layer::Island;paintCity(p,f);clock.log("city");
    film.layer=Layer::Steel;paintTwins(p,f);clock.log("twins");
    film.layer=Layer::Line;paintWire(p,f);clock.log("wire");
    film.layer=Layer::Figure;paintPerformer(p,f);clock.log("man");
    film.layer=Layer::Bird;paintGull(p,f);clock.log("gull");
    auto rgb=film.print();clock.log("print");
    return std::fwrite(rgb.data(),1,rgb.size(),stdout)==rgb.size();
}
}
}
int main(int argc,char**argv){
    using namespace wire;
#ifdef REHEARSAL
    if(argc>=4&&std::strcmp(argv[1],"sample")==0){
        int w=std::atoi(argv[2]),h=(w*1080+999)/1998;
        if(w<16||w>7992)return 2;
        for(int a=3;a<argc;++a)if(!draw(std::strtod(argv[a],nullptr),w,h))return 1;
        return 0;
    }
#endif
    if(argc!=7){std::fprintf(stderr,"./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
    int id=-1;
    for(int r=0;r<int(std::size(reels));++r)if(std::string_view(argv[1])==reels[r].name)id=r;
    auto integer=[](const char* s,int& value){
        if(*s=='+')++s;
        auto end=s+std::strlen(s);
        auto r=std::from_chars(s,end,value);
        return r.ptr==end&&r.ec==std::errc{};
    };
    int w,h,total,first,count;
    if(id<0||!integer(argv[2],w)||!integer(argv[3],h)||!integer(argv[4],total)
       ||!integer(argv[5],first)||!integer(argv[6],count))return 2;
    if(w<=0||h<=0||total<=0||count<1)return 2;
    if(static_cast<long long>(w)*h>std::numeric_limits<int>::max()/4)return 2;
    // Negative and overlapping handles are legal at a regional join.
    // All routes to an exposure resolve to the same integer film frame.
    long long begin=static_cast<long long>(startFrame(id))+first;
    if(begin<0||begin+count>reelFrames)return 2;
    for(int a=0;a<count;++a)if(!draw(exposure(id,first+a),w,h))return 1;
    return 0;
}
