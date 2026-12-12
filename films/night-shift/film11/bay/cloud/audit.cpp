// A small independent set of survey marks for the passage of the ash.
// Each reading is an optical path to a fixed point, ignoring the town's
// foreground, so candles on different roofs can be timed to the current.
#include "../camera.h"
#include "cloud.h"
#include <ctime>
#include <cstring>
#include <algorithm>
namespace survey {
using namespace vesuvio;
struct Reading {
    const char* label;
    V anchor;
    float radius;
    float onset=0,half=0,opaque=0;
};
struct Audit {
    Reading stations[15]={
        {"Inland west", {-125,57,450},7},
        {"Inland centre", {0,57,450},7},
        {"Inland east", {125,57,450},7},
        {"Roofs west", {-87,27,150},5},
        {"Roofs centre", {0,27,150},5},
        {"Roofs east", {87,27,150},5},
        {"Arcade west", {-51,5,12},2},
        {"Arcade centre", {0,5,12},2},
        {"Arcade east", {51,5,12},2},
        {"Gulf west", {-20,.4f,-43},2},
        {"Gulf centre", {0,.4f,-43},2},
        {"Gulf east", {26,.4f,-43},2},
        {"Beyond boat", {10,6,-74},1},
        {"Bow", {11,8,-91},.41f},
        {"Camera", {11.9f,8.47f,-98.2f},.1f}
    };
    unsigned long long nDeep=0,nSky=0,nProbes=0,badLight=0,badDepth=0,badProbes=0;
    float greatest=0,least=0,drift=0;
    bool finite(float x)const{
        uint32_t bits;std::memcpy(&bits,&x,sizeof bits);
        return (bits&0x7f800000u)!=0x7f800000u;
    }
    void radiance(V p){
        nSky++;
        for(float a:{p.x,p.y,p.z}){
            if(!finite(a)||a<-.00001f||a>1e3f)badLight++;
            greatest=max(greatest,a);least=min(least,a);
        }
    }
    float transmittance(const Weather& w,V p){
        V q=w.cam.project(p);
        if(q.z<.01f||q.x<0||q.x>=w.cam.w||q.y<0||q.y>=w.cam.h)return 1.f;
        float d=len(p-w.cam.p);
        V black=w.ash.over(q.x,q.y,d,0);
        V white=w.ash.over(q.x,q.y,d,1);
        nProbes++;
        float transmission=white.y-black.y;
        if(!finite(transmission)||transmission<-.000001f||transmission>1.000001f)badProbes++;
        return sat(transmission);
    }
    float read(const Weather& w,const Reading& obj){
        V p=obj.anchor;
        float through=0;
        for(int y=-1;y<=1;y++)for(int x=-2;x<=2;x++){
            V q=p+obj.radius*V(.83f*x,.36f*y,0);
            through+=transmittance(w,q);
        }
        return 1.f-through/15.f;
    }
    void coarse(const Weather& w){
        RNG rand(761716);float sum=0;
        for(int k=0;k<2500;k++){
            float a=rand(-PI,PI),y=rand(-.3f,1.f),z=sqrtf(1.f-y*y);
            radiance(w.sky(V(sinf(a)*z,y,cosf(a)*z)));
        }
        for(const auto& p:w.ash.plate){
            if(p.amount<=0)continue;
            radiance(p.light);
            nDeep++;sum+=p.amount;
            float worst=max(max(p.start-p.quarter,p.quarter-p.half),p.half-p.end);
            drift=max(drift,worst);
            if(worst>.002f||!finite(p.amount)||!finite(p.start)||!finite(p.end)||p.amount>1.000001f){
                if(badDepth<4)fprintf(stderr,"Depth %.3f   %.5f  %.3f %.3f %.3f %.3f\n",w.time,p.amount,p.start,p.quarter,p.half,p.end);
                badDepth++;
            }
            if(rand()>.015f)continue;
            float before=0;
            for(int i=0;i<=15;i++){
                float d=p.end*(i/15.f);
                float a=p.at(d).amount;
                if(!finite(a)||a+1e-5f<before||a>p.amount+1e-5f)badProbes++;
                nProbes++;
                before=a;
            }
        }
        printf("%6.3f   %.3f  ",w.time,sum/max(1,int(w.ash.plate.size())));
        if(w.shot==SURGE){
            for(auto& mark:stations){
                float opacity=read(w,mark);
                if(opacity>.095f&&!mark.onset)mark.onset=w.time;
                if(opacity>.50f&&!mark.half)mark.half=w.time;
                if(opacity>.90f&&!mark.opaque)mark.opaque=w.time;
                printf("%3d",int(roundf(opacity*100)));
            }
        }
        printf("\n");fflush(stdout);
    }
    int print() const{
        printf("\nEffective opacity. First observed crossing in the sampled frames.\n");
        printf("Survey mark           9.5%%    50%%      90%%      (no crossing shown as 0)\n");
        for(const auto& mark:stations)printf("%-19s  %6.3f  %6.3f  %6.3f\n",mark.label,mark.onset,mark.half,mark.opaque);
        printf("\nDeep paths %llu. Radiances %llu. Path tests %llu.\n",nDeep,nSky,nProbes);
        printf("Largest knot inversion %.7f metres. Light range [%.7f, %.7f].\n",drift,least,greatest);
        printf("Invalid light %llu, depth %llu, path %llu.\n",badLight,badDepth,badProbes);
        return badLight||badDepth||badProbes;
    }
};
}
int main(){
    constexpr int w=407,h=220;
    survey::Audit tests;
    printf("Film s   mean    inland   roofs    vaults    gulf     boat\n");
    auto test=[&](int shot,int frame){
        int a[]={7,24,47,57,71},b[]={192,168,240,192,216};
        float s=a[shot]+frame/24.f,t=float(frame)/(b[shot]-1);
        Stage stage(camera(shot,w,h,s,t),s,shot,t,0);
        Weather sky(stage);
        tests.coarse(sky);
    };
    for(auto line:{pair{COAST,61},pair{TERRACE,90},pair{TREE,0},pair{TREE,14},pair{TREE,76},pair{TREE,179},pair{TREE,236},pair{RUN,38},pair{RUN,126},pair{RUN,184}})test(line.first,line.second);
    for(int frame:{1,24,31,38,43,46,49,52,55,58,61,67,83,104,116,121,125,129,133,137,140,143,146,149,152,155,158,161,164,166,168,170,172,174,176,178,180,182,184,186,188,190,192,194,196,198,200,202,204,206,208,210,212,214,215})
        test(SURGE,frame);
    return tests.print();
}
