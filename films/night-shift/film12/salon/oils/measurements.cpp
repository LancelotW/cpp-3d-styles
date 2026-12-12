// Run a few exposures of the painted parts alone, at the working master lens.
#include <CoreGraphics/CoreGraphics.h>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <cstdint>
#include <sys/resource.h>
#include <map>
#include <string>
#include <vector>
#include <algorithm>
namespace tally {
    size_t live=0,peak=0,boards=0;
    CGImageRef snapshot(CGContextRef g) {
        CGImageRef p=CGBitmapContextCreateImage(g);
        live+=CGImageGetBytesPerRow(p)*CGImageGetHeight(p);
        peak=std::max(peak,live);
        ++boards;return p;
    }
    void drop(CGImageRef p) {
        live-=CGImageGetBytesPerRow(p)*CGImageGetHeight(p);
        CGImageRelease(p);
    }
}
#define CGBitmapContextCreateImage tally::snapshot
#define CGImageRelease tally::drop
#include "oils.hpp"
#undef CGImageRelease
#undef CGBitmapContextCreateImage
#include "../../dog/dog.hpp"
#include "../base.hpp"
#include "../cues.hpp"
struct LensFootprint {
    Bitmap image;
    void prepare(const Cues& c){
        auto& cam=c.cam;
        float l=1.e8f,r=-l,t=l,b=-l;
        for(float x:{-.02f,1.02f})for(float y:{-.02f,1.02f}){
            V p=cam.plane(x*cam.w,y*cam.h);
            l=min(l,p.x);r=max(r,p.x);t=min(t,p.y);b=max(b,p.y);
        }
        if(!c.inPicture){l=max(0.f,l);r=min(r,2000.f);t=max(0.f,t);b=min(b,1500.f);}
        float s=min(4.6f,cam.scale*1.18f);
        l=floorf(l);t=floorf(t);
        int w=max(16,int(ceilf((r-l)*s))+3),h=max(16,int(ceilf((b-t)*s))+3);
        image.setup(w,h,l,t,s);
    }
    uint64_t hash(){
        uint64_t k=1469598103934665603ULL;
        for(const auto& q:image.data){
           k^=(uint32_t(q.r)<<24)|(uint32_t(q.g)<<16)|(uint32_t(q.b)<<8)|q.a;
           k*=1099511628211ULL;
        }
        return k;
    }
};
static double cpu(){return double(std::clock())/CLOCKS_PER_SEC;}
// A moving crop must not change the stroke texture on a still area of
// paint. Compare overlapping slices of an opaque, striped test ground.
static bool registeredBrush() {
    constexpr double density=2.;
    constexpr int dx=78,dy=46;
    oils::Board a({-19.,57.,168.,144.},density);
    oils::Board b({-19.+dx/density,57.+dy/density,168.,144.},density);
    for(oils::Board* board:{&a,&b}){
        auto* px=board->data();
        for(int j=0;j<board->h;j++)for(int i=0;i<board->w;i++){
            int x=i+(board==&a?0:dx),y=j+(board==&a?0:dy);
            int k=88+int(39*std::cos(.043*x+.029*y)+20*std::sin(.132*x-.091*y));
            px[j*board->w+i]={uint8_t(k+50),uint8_t(k+22),uint8_t(k+6),255};
        }
        board->scumble(.64,.97,2);
    }
    int compared=0,error=0,largest=0;
    auto* left=a.data();auto* right=b.data();
    constexpr int trim=68;
    for(int j=trim;j<a.h-dy-trim;j++)for(int i=trim;i<a.w-dx-trim;i++){
        auto l=left[(j+dy)*a.w+i+dx],r=right[j*b.w+i];
        int gap=std::max({std::abs(l.r-r.r),std::abs(l.g-r.g),std::abs(l.b-r.b)});
        compared++;error+=gap>0;largest=std::max(largest,gap);
    }
    std::fprintf(stderr,"Two overlapping brush passes, %d pixels, %d differences, largest %d.\n",compared,error,largest);
    return largest<2&&error<compared/500;
}
int main(int argc,char**argv){
    if(!registeredBrush())return 3;
    int w=1920,h=1080;const double MB=1./1048576.;
    LensFootprint room;
    std::map<std::string,uint64_t> history;
    double total=0.;
    for(int i=1;i<argc;i++){
        std::string mark=argv[i];auto cut=mark.find(':');
        if(cut==std::string::npos)return 1;
        Cues c;c.setup(mark.substr(0,cut),atoi(mark.c_str()+cut+1),w,h);
        room.prepare(c);size_t before=tally::boards;
        double start=cpu();
        CGContextRef g=room.image.g;
        oils::paint(g,c.open,c.sec,c.cam.aim.x);
        oils::fingers(g,c.open,c.sec);oils::foreground(g,c.sec,c.cam.aim.x);
        CGContextFlush(g);room.image.finish();double dt=cpu()-start;total+=dt;
        uint64_t value=room.hash();
        if(history.count(mark)&&value!=history[mark]){fprintf(stderr,"changed at %s\n",mark.c_str());return 2;}
        history[mark]=value;
        fprintf(stderr,"%12s %d×%d  CPU %.3f  +%zu boards  %.1f MiB cached  %016llx\n",
          mark.c_str(),room.image.w,room.image.h,dt,tally::boards-before,tally::live*MB,
          (unsigned long long)value);
    }
    struct rusage mem{};getrusage(RUSAGE_SELF,&mem);
    fprintf(stderr,"Cache peak %.1f MiB, renderer peak %.1f MiB. Total %.3f CPU seconds.\n",
         tally::peak*MB,mem.ru_maxrss*MB,total);
}
