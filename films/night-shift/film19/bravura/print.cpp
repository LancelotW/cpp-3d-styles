// Different clocks for the charge, the recognition and the release.
// Re-expose each surface and joint at the desired time, including between
// the former paint frames. There is no skipping or dissolving old drawings.
#define main original_ford_main
#include "../parley/main.cpp"
#undef main
#include <algorithm>
#include <cstring>
#include <stdexcept>
struct Span{const char* name;ford::Shot source;int in,out,count;};
#include "sequence.h"
int main(int argc,char**argv){
    using namespace ford;
    if(argc!=7)return 2;
    const Span* line=nullptr;
    for(const auto& item:views)if(!strcmp(item.name,argv[1])){line=&item;break;}
    if(!line||line->source==Shot::memory)return 3;
    const auto& cut=*line;
    int w=atoi(argv[2]),h=atoi(argv[3]),n=atoi(argv[4]),f=atoi(argv[5]),k=atoi(argv[6]);
    if(n!=cut.count||f<0||k<=0||f+k>n||w<16||h<16||w>8192||h>8192)return 4;
    int idx=int(cut.source); const char* q=getenv("FORD_SS");int ss=q?std::clamp(atoi(q),1,4):3;
    for(int i=f;i<f+k;i++){
        // Centre exposures in the source time interval. Keep adjacent shots
        // exactly aligned so the water can turn into the remembered river.
        const double x=cut.in+(cut.out-cut.in)*(i+.5)/n-.5;
        View v;v.set(cut.source,int(floor(x+.5))-seconds[idx]*FPS);
        v.t=x/double(FPS);v.local=v.t-seconds[idx];timeL=v.t;rostrum::lens(v);
        if(!(v.t>=seconds[idx] && v.t<seconds[idx+1]) && !(v.shot==Shot::trumpet && v.t>=170 && v.t<171))return 5;
        begin(v,w,h,ss);court::scene(v);if(!expose())return 6;
    }
    return fflush(stdout)?7:0;
}
