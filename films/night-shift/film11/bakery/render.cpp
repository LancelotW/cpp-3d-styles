#include "air.h"
#include "wineglass.h"
#include "shutter.h"
#include "output.h"
#include "steam.h"
#include <ctime>
namespace pompeii {
static void shootFrame(Scene&s,Shot shot,double t,int width,int height){
    auto start=std::chrono::steady_clock::now(),last=start;
    auto cpu=std::clock();
    bool timing=std::getenv("TIMING");
    auto log=[&](const char*section){
        if(!timing)return;
        auto now=std::chrono::steady_clock::now();
        std::fprintf(stderr," %s %.1f |",section,std::chrono::duration<double,std::milli>(now-last).count());last=now;
    };
    Beat a=cues(shot,t);
    const bool inAsh=shot==BLAST&&a.t>=83.4;
    if(!inAsh)assemble(s,a);
    log("build");
    if(timing)std::fprintf(stderr," %.4fs %zu faces |",t,s.faces.size());
    float over=width<1280?1.32f:(gallery(shot)?1.147f:1.182f);
    int w=int(width*over+.5f),h=int(height*over+.5f);
    Lens c(a.cam,w,h);Image img(w,h);
    if(!inAsh){
    Lamps keys(s,a,w);log("shadows");
    expose(s,c,img);log("negative");
    exposeLight(img,c,s,keys);spray(img,c,s,a);log("lighting");
    atmosphere(img,c,a);
    ovenBreath(img,c,a);
    if(shot==BLAST&&a.t<83.357)shroud(img,c,a);
    if(evening(shot))lampFlame(img,c,a);
    log("air");
    focus(img,a.cam,c);log("bokeh");
    exposureTime(img,c,a,s);log("shutter");
    dust(img,c,a);gritFall(img,c,a);glass(img,c,a);
    }
    if((shot==BLAST&&a.t>=83.357)||shot==COAL)shroud(img,c,a);
    if(shot==BLAST||shot==COAL)fallingDust(img,c,a);
    log("glass");
    output(img,width,height);log("RGB");
    if(timing)std::fprintf(stderr," %.3f s wall | %.3f s CPU\n",std::chrono::duration<double>(last-start).count(),double(std::clock()-cpu)/CLOCKS_PER_SEC);
}
}
int main(int argc,char**argv){
    using namespace pompeii;
    if(argc!=7){std::fprintf(stderr,"./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
    std::string name=argv[1];
    int w=std::atoi(argv[2]),h=std::atoi(argv[3]),total=std::atoi(argv[4]),first=std::atoi(argv[5]),count=std::atoi(argv[6]);
    if(w<32||h<32||total<1||first<0||count<0||first>total||count>total-first)return 4;
    for(auto&s:cuts)if(name==s.name){
        Scene set;
        for(int i=first;i<first+count;i++)shootFrame(set,s.shot,s.start+i/24.,w,h);
        return 0;
    }
    return 3;
}
