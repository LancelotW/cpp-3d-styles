// Isolated CPU, clipping and random access checks. No press or file IO.
#include "../proof.hpp"
#include "../lenses.hpp"
#include "shore.hpp"
#include <ctime>
#include <map>
using namespace ford;
double wall(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
double cpu(){return double(std::clock())/CLOCKS_PER_SEC;}
int main(int argc,char**argv){
    if(argc<4){fprintf(stderr,"audit WIDTH SS FILMTIME [FILMTIME ...]\n");return 2;}
    int w=atoi(argv[1]),s=atoi(argv[2]),h=std::lround(w*1312./2048.);
    std::map<int,unsigned long long> seen;
    int repeats=0;
    for(int i=3;i<argc;i++){
        double t=atof(argv[i]);
        auto v=rostrum::clock(std::lround(t*24.));
        begin(v,w,h,s,0xe2da93);
        double start=wall(),t0=cpu();shore::back(v);
        double t1=cpu();shore::edge(v);
        double t2=cpu();shore::front(v);
        double t3=cpu(),end=wall();
        unsigned long long digest=1469598103934665603ULL;
        for(C c:page.raster)digest=(digest^c)*1099511628211ULL;
        printf("%9.3f   %8s   %5d   %5d   %6d     %8.4f + %8.4f + %8.4f   total cpu  %7.4f   elapsed  %7.4f   hash  %016llx\n",
           v.t,names[int(v.shot)],int(v.center.x),int(v.center.y),int(v.span),t1-t0,t2-t1,t3-t2,t3-t0,end-start,digest);
        fflush(stdout);
        const auto [entry,newFrame]=seen.emplace(v.global,digest);
        if(!newFrame){
            if(entry->second!=digest){
                fprintf(stderr,"Frame %d changed when revisited.\n",v.global);
                return 3;
            }
            ++repeats;
        }
    }
    printf("%zu distinct frames, %d repeat visits matched.\n",seen.size(),repeats);
}
