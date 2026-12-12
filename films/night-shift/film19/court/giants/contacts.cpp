#include "pose.hpp"
#include <algorithm>
#include <vector>
using namespace giants;
int main(int argc,char**){
    bool calf=argc>1;
    struct Strike {double t;int side,i;double x,y,d,h;};
    std::vector<Strike> beats;
    auto add=[&](double t,int s,int i){
        if(t<0)return;
        double scale=(s>0?1.:.972)*(calf?.48:1.);
        auto pad=[&](double x){return calf?youngStep(x,s,i,scale):footfall(x,s,i,scale);};
        Print z=pad(t+.000003),prev=pad(t-.000003);
        double start=prev.up,delta=abs(z.pad.x-pad(start).pad.x);
        double height=pad(mix(t,start,.49)).lift*scale;
        if(delta>1.)beats.push_back({t,s,i,z.pad.x,bed(z.pad.x),delta,height});
    };
    if(calf){
        for(int s:{1,-1})for(int i=0;i<4;i++){
            double clock=116.;
            while(clock<141.){
                Print z=youngStep(clock,s,i,(s>0?1.:.972)*.48);
                double next=z.down+(z.up-z.down)/.575;
                if(next<141.)add(next,s,i);
                clock=next+.0001;
            }
        }
    }else{
        for(int s:{1,-1})for(int n=-26;n<=7;n++)for(int i=0;i<4;i++)
            add(landing(contactPhase(i,n),s),s,i);
        add(93.5,-1,1);
    }
    std::sort(beats.begin(),beats.end(),[](auto a,auto b){return a.t<b.t;});
    const char* name[]={"nearFore","farFore","nearRear","farRear"};
    puts("seconds\tcourt\tpad\tXcm\tbed_cm\tstride_cm\tlift_cm");
    for(auto z:beats)printf("%.5f\t%s\t%s\t%.1f\t%.2f\t%.1f\t%.2f\n",z.t,z.side>0?"red":"blue",name[z.i],z.x,z.y,z.d,z.h);
}
