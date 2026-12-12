#include "block.h"
using namespace queuework;
struct Peak{
    float value=-100,t=-1;
    void put(float x,float s){if(x>value){value=x;t=s;}}
};
int main(){
    Peak angular[5],attached,axis,overstretch[5],stretched[5],loose[5],below[6],aloft[6],drift[6],frequency;
    int air[5]={};
    std::vector<Blocking> poses;
    for(int k=0;k<2112;k++)poses.push_back(block(k/24.f));
    for(int k=0;k<2112;k++){
        int n=(k*827+811)%2112;
        float t=n/24.f;
        auto now=block(t);const auto&saved=poses[n];
        for(auto&c:now.crabs){
            int i=c.id;
            auto&r=saved.crabs[i];
            if(c.p.x!=r.p.x||c.p.y!=r.p.y||c.p.z!=r.p.z||c.phase!=r.phase||c.home!=r.home)return 1;
            if(!c.visible)continue;
            if(n&&poses[n-1].crabs[i].visible)angular[i].put(len(c.axis-poses[n-1].crabs[i].axis),t);
            if(n)frequency.put(abs(c.phase-poses[n-1].crabs[i].phase)*24,t);
            V abdomen=flat(c.attachment-c.p)/c.D;
            if(c.home>=0){
                auto&s=now.shells[c.home];
                if(!s.visible||s.owner!=i)return 2;
                attached.put(len(c.attachment-s.p),t);axis.put(len(c.axis-s.f()),t);
                if(t>=grasp(i))stretched[i].put(len(abdomen),t);
                else overstretch[i].put(len(abdomen),t);
            }else{loose[i].put(len(abdomen),t);air[i]++;}
        }
        for(auto&s:now.shells)if(s.visible){
            int j=s.id;
            if(s.owner>=0&&now.crabs[s.owner].home!=j)return 3;
            V p=shellCenter(s);
            float gap=(s.p.y-ground(p.x,p.z))/s.D-spiralRest(j,s.pitch,s.roll);
            if(s.owner<0&&(j!=5||t>=18.151f)){
                below[j].put(-gap,t);aloft[j].put(gap,t);
            }
            if(n>0&&poses[n-1].shells[j].visible){
                auto&r=poses[n-1].shells[j];
                float dis=max({len(s.f()-r.f()),len(s.r()-r.r()),len(s.u()-r.u())});
                drift[j].put(dis,t);
            }
        }
    }
    printf("2112 in-order and permuted poses agree. Attachment err %.8g cm @%.3f, axis %.8g @%.3f. Cadence %.3fHz.\n",attached.value,attached.t,axis.value,axis.t,frequency.value);
    for(int i=0;i<5;i++)printf("C%d fore / loose / after %.3f@%.3f  %.3f@%.3f  %.3f@%.3f  %d exposed frames\n",i,overstretch[i].value,overstretch[i].t,loose[i].value,loose[i].t,stretched[i].value,stretched[i].t,air[i]);
    for(int i=0;i<5;i++)printf("C%d maximum attachment step %.3frad at %.3f\n",i,2*asinf(angular[i].value*.5f),angular[i].t);
    for(int i=0;i<6;i++)printf("S%d resting min %.3fD@%.3f max %.3fD@%.3f, max basis step %.3f@%.3f\n",i,-below[i].value,below[i].t,aloft[i].value,aloft[i].t,drift[i].value,drift[i].t);
}
