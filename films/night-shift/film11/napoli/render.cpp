#include <ctime>
#include <charconv>
#include <cstring>
#include <climits>
#include "glazing.hpp"
#include "visitors.hpp"
namespace salone {
struct Meter {
    double start=double(std::clock())/CLOCKS_PER_SEC,last=start;
    bool trace=std::getenv("NAPOLI_TRACE");
    void report(const char* label){
        double now=double(std::clock())/CLOCKS_PER_SEC;
        if(trace)std::fprintf(stderr,"%-14s %6.3fs  total %6.3fs\n",label,now-last,now-start);
        last=now;
    }
};
struct Company {
    Scene s;
    Electrics rig;
    const int W,H;
    Company(int width,int height):W(width),H(height){
        Meter m;
        s.outW=W;s.outH=H;s.w=W;s.h=H;
        s.tris.reserve(1120000);
        rig.art.build(s);m.report("baking");
        cabinet(s);museum::set(s);
        edition::stock();m.report("case and hall");
        rig.rig(s);m.report("baked shadows");
    }
    void frame(float t){
        Meter meter;
        s.tris.resize(size_t(s.roomLast));s.contacts.clear();
        s.time=t;
        Lens lens=take(t,W,H);s.cam=lens;s.prevCam=take(t-exposure,W,H);
        s.object=0;s.velocity=V();s.shadow=s.reflect=true;
        tour(s);meter.report("visitors");
        rig.gallery.shutters(s);meter.report("windows");
        if(meter.trace)std::fprintf(stderr,"%7.3f s, loaf %d, case %d, museum %d, people %d, total %zu triangles, %d × %d\n",
            s.time,s.loafLast,s.caseLast-s.loafLast,s.roomLast-s.caseLast,int(s.tris.size())-s.roomLast,s.tris.size(),s.w,s.h);
        Camera record=s.cam;
        bool four=s.w>=1200;
        if(four){record.w*=2;record.h*=2;record.focal*=2;}
        Plate plate;plate.start(record,Pass::Negative);plate.density=four?2:1;
        auto exposeRange=[&](int from,int to){
            for(int i=from;i<to;i++)plate.raster<Pass::Negative>(s.tris[i],i);
        };
        exposeRange(0,s.caseLast);
        exposeRange(s.roomLast,int(s.tris.size()));
        exposeRange(s.caseLast,s.roomLast);
        meter.report("main plate");
        Negative f;f.setup(s.cam,s.prevCam);
        if(four)fourStops(s,lens,plate,rig,f);
        else expose(s,lens,plate,rig,f,false);
        meter.report("main light");
        plate=Plate{};
        glazing::polish(s,lens,rig,f);lights(s,f);shutter(f);meter.report("shutter");
        defocus(f);meter.report("iris");
        glazing::exposeCase(s,lens,rig,f);meter.report("glazing");
        print(s,f,lens);meter.report("print");
    }
};
}
#ifndef NAPOLI_LIBRARY
int main(int argc,char** argv){
    if(argc!=7){std::fprintf(stderr,"usage: ./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
    int i=!strcmp(argv[1],"naples")?0:!strcmp(argv[1],"label")?1:-1,w,h,n,k,m;
    int j=2;
    for(auto dest:{&w,&h,&n,&k,&m}){
        const char* first=argv[j++];const char* last=first+std::strlen(first);
        auto num=std::from_chars(first,last,*dest);
        if(num.ec!=std::errc()||num.ptr!=last)return 2;
    }
    if(i<0||w<8||h<8||int64_t(w)*h>(INT_MAX/9)||n<1||k<0||m<1||k>n-m)return 2;
    salone::Company show(w,h);
    for(int j=k;j<k+m;j++)show.frame(i?96+5.f*j/n:87+9.f*j/n);
    return ferror(stdout)?1:0;
}
#endif
