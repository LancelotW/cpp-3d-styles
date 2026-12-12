#include "gazette.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <charconv>
#include <string_view>
namespace gazette {
static bool draw(Shot which,double u,int w,int h){
    auto a=std::clock(),last=a;
    const auto log=[&](const char* what){
        if(std::getenv("TIME")){
            auto now=std::clock();
            std::fprintf(stderr," %s=%.3f",what,(now-last)/double(CLOCKS_PER_SEC));
            last=now;
        }
    };
    Page page=expose(which,u,w,h);
    if(std::getenv("TIME"))std::fprintf(stderr,"%s %.5f",clocking[which].name.data(),page.time);
    int samples=(which==Bow||which==Air)?3:2;
#ifdef TESTING
    if(auto s=std::getenv("SS"))samples=std::clamp(std::atoi(s),1,3);
#endif
    Film film(page.f,samples);
    Canvas canvas(&film,page.f);
    harbour(film,canvas,page);log("manhattan");
    towers(film,canvas,page);log("twins");
    film.layer=Wire;paintWire(canvas,page.f);log("rig");
    dancer(film,canvas,page);log("dancer");
    auto rgb=pull(film,page);log("ink");
    if(std::getenv("TIME"))std::fprintf(stderr," total=%.3f\n",(std::clock()-a)/double(CLOCKS_PER_SEC));
    return std::fwrite(rgb.data(),1,rgb.size(),stdout)==rgb.size();
}
}
int main(int argc,char**argv){
    using namespace gazette;
#ifdef TESTING
    if(argc>3&&std::string_view(argv[1])=="sample"){
        int w=std::atoi(argv[2]),h=(w*1080+999)/1998;
        for(int j=3;j<argc;++j){
            double time=std::strtod(argv[j],nullptr);
            if(w<16||w>3996)return 2;
            int k=0;
            while(k<int(std::size(clocking))&&(time<clocking[k].in||time>=clocking[k].in+clocking[k].duration))++k;
            if(k>=int(std::size(clocking)))return 2;
            if(!draw(Shot(k),(time-clocking[k].in)/clocking[k].duration,w,h))return 1;
        }
        return 0;
    }
#endif
    if(argc!=7)return 2;
    int k=0;
    while(k<int(std::size(clocking))&&std::string_view(argv[1])!=clocking[k].name)++k;
    if(k==int(std::size(clocking)))return 2;
    int arg[5];
    for(int i=0;i<5;++i){
        auto c=argv[i+2],end=c+std::strlen(c);
        auto ok=std::from_chars(c,end,arg[i]);
        if(ok.ec!=std::errc{}||ok.ptr!=end)return 2;
    }
    auto [w,h,n,f,m]=arg;
    if(w<1||h<1||1LL*w*h>50000000||n<1||m<1||f<0||f+1LL*m>n)return 2;
    for(int j=0;j<m;++j)if(!draw(Shot(k),(f+j+.5)/n,w,h))return 1;
    return 0;
}
