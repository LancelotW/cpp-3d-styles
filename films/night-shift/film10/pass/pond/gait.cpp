#define POND_STUDY 1
#include "pond.hpp"
#include "../director.hpp"
#include <cstdio>
#include <ctime>
namespace {
using namespace pond;
struct Marks {
    V m[16]{};
    Marks()=default;
    Marks(const Life& a,int sign) {
        Scene s; Sculpt sc{s,a,a.identity,0};
        limbs::Legging leg(sc,sign);leg.fore();leg.rear();
        for(int i=0;i<16;i++)m[i]=leg.marker[i]*1000.f;
    }
    float length(int i) const {return len(m[i+1]-m[i]);}
    float shift(int from,int to,const Marks& earlier)const {
        float high=0;
        for(int j=from;j<to;j++)if(m[j].y<1.32f&&earlier.m[j].y<1.32f)
            high=std::max(high,len(m[j]-earlier.m[j]));
        return high;
    }
    float footHeight(int start,int end) const {
        float y=1e6f;
        for(int i=start;i<end;i++)y=std::min(y,m[i].y);return y;
    }
};
}
int main(int argc,char** argv){
    using namespace pond;
    float t0=argc>1?atof(argv[1]):64.37f,t1=argc>2?atof(argv[2]):65.87f, f=argc>3?atof(argv[3]):24.f;
    int sign=argc>4?atoi(argv[4]):1;
    Marks before;
    auto& p=procession::flock().all[0];
    if(argc>5) {
        auto pt=[](Camera& c,V p){return c.project(p*.001f);};
        puts("      t  near–far (x,y):    wrist       heel        ball        longest toe     fore / rear projected gaps");
        for(int i=0;i<=int((t1-t0)*f);i++){
            float t=t0+i/f;Life a=t<74?score(t):procession::animate(p,1,t);
            Marks n(a,1),q(a,-1);Camera c=director::compose(t<74?14:16,t,2112,880);
            printf("%7.3f   ",t);
            for(int j:{2,5,6,14}){
                V v=pt(c,n.m[j])-pt(c,q.m[j]);
                printf(" %4.0f,%4.0f    ",v.x,v.y);
            }
            for(int j:{2,6}){
                V v=pt(c,n.m[j]),p=pt(c,n.m[j-1]),far=pt(c,q.m[j]);
                V d=norm(v-p);printf(" %5.1f",dot(v-far,V(-d.y,d.x,0)));
            }puts("");
        }return 0;
    }
    printf(" time    arm   f.arm    thigh  calf  foot   Ftoe_y  Rtoe_y   Fslide  Rslide\n");
    for(int i=-1;i<=int((t1-t0)*f);i++){
        float t=t0+i/f;Life a=t<74?score(t):procession::animate(p,1,t);
        Marks now(a,sign); if(i>=0)printf("%6.3f %5.1f %5.1f    %5.1f %5.1f %5.1f   %6.2f %6.2f    %6.2f %6.2f\n",
             t,now.length(0),now.length(1),now.length(3),now.length(4),now.length(5),now.footHeight(7,11),now.footHeight(11,16),
             now.shift(7,11,before),now.shift(11,16,before));
        before=now;
    }
}
