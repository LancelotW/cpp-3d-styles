#include "dough/bread.cpp"
#include "lathe.cpp"
#include "cues.cpp"
#include "stage.cpp"
#include "house.cpp"
#include "draw.h"
#include "ash.h"
#include "sediment.h"
#include "traces.h"
#include "street.h"

#include "wineglass.h"
#include "shutter.h"
#include "output.h"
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
    auto flow=fallout::event(a);
    if(flow)a.wineMarks=flow->marks;
    if(inAsh)s.faces.clear();
    if(!inAsh){assemble(s,a);if(flow)fallout::place(s,a,*flow);}
    log("build");
    if(timing)std::fprintf(stderr," %.4fs %zu faces |",t,s.faces.size());
    float over=width<1280?1.32f:(shot==BLAST&&a.t<83.4?1.086f:1.182f);
    int w=int(width*over+.5f),h=int(height*over+.5f);
    Lens c(a.cam,w,h);Image img(w,h);
    vector<float> behind;
    std::unique_ptr<fallout::Suspended> air;
    if(flow){
        air=std::make_unique<fallout::Suspended>(a,*flow);
        log("transport");
    }
    if(!inAsh){
        std::unique_ptr<fallout::Blackout> shaft;
        if(air)shaft=std::make_unique<fallout::Blackout>(*air);
        Lamps keys(s,a,w);keys.column=shaft.get();log("shadows");
        expose(s,c,img);log("negative");
        exposeLight(img,c,s,keys,flow);spray(img,c,s,a);log("lighting");
        if(shot==TREMOR||a.t<81.74)stripLight(img,c,a);
        if(shot==BLAST&&a.fire>0.f&&a.t>=80.806)behind=img.z;
        lampFlame(img,c,a);
        log("air");
        focus(img,a.cam,c);log("bokeh");
    }
    auto closeShutter=[&](){
        if(inAsh)return;
        exposureTime(img,c,a,s);log("exposed");
        gritFall(img,c,a);
    };
    if(flow){
        fallout::Negative print(*air,img,w<944?2:w<1687?3:4);
        print.expose(img,c,behind);log("extinction");
        closeShutter();
        fallout::Trails grains(print,c,img);
        grains.expose();log("grit");
    } else closeShutter();
    if(a.shot==BLAST&&t>=82.627){
        // Once packed fines reach the lens, the last trace of light is
        // identical to the original, unaccelerated museum transition.
        float veil=smooth(82.627f,83.398f,float(t));
        if(inAsh){shroud(img,c,a);fallingDust(img,c,a);}
        else{
            Image matte(w,h);
            shroud(matte,c,a);fallingDust(matte,c,a);
            for(int i=0;i<w*h;i++)img.l[i]=mix(img.l[i],matte.l[i],veil);
        }
    }
    log("glass");
    output(img,width,height);log("RGB");
    if(timing)std::fprintf(stderr," %.3f s wall | %.3f s CPU\n",std::chrono::duration<double>(last-start).count(),double(std::clock()-cpu)/CLOCKS_PER_SEC);
}
}
#ifndef PROOF_LENS
int main(int argc,char**argv){
    using namespace pompeii;
    if(argc!=7){std::fprintf(stderr,"./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
    std::string name=argv[1];
    int w=std::atoi(argv[2]),h=std::atoi(argv[3]),total=std::atoi(argv[4]),first=std::atoi(argv[5]),count=std::atoi(argv[6]);
    if(w<32||h<32||total<1||first<0||count<0||first>total||count>total-first)return 4;
    for(auto&s:cuts)if(name==s.name&&evening(s.shot)){
        Scene set;
        for(int i=first;i<first+count;i++)shootFrame(set,s.shot,s.start+i/24.,w,h);
        return 0;
    }
    return 3;
}

#endif
