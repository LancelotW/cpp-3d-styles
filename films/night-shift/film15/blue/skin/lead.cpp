// Numerical checks on wave-relative clearances and the on-screen gap of
// the calf's lobes against the mother's high pectoral.
#include "../camera.h"
#include "../light/sea.h"
#include "skin.h"
using namespace cetus;
struct Q {
    float tail=-10,wing=-10,tailSky=-10,wingSky=-10;
    float nares=-10,slip=10000;
    V tip,fin;
    vector<V> samples;
    void report(float s,int f)const{
        printf("%3d %7.3f   nostril %+.3f   lobe %+.3f %+4.2f  (%4.0f,%4.0f)  edge %+.3f %+4.2f  (%4.0f,%4.0f) gap %+5.1f\n",
               f,s,nares,tail,tailSky,tip.x,tip.y,wing,wingSky,fin.x,fin.y,slip);
    }
};
int main(int argc,char**argv){
    blue::Sea ocean(true);
    int stride=argc>1?max(1,atoi(argv[1])):1;
    float peakWing=-10,peakLobe=-10,clearance=1.e4f;
    float motherFirst=0,calfFirst=0;
    float motherBreath=-10,calfBreath=-10;
    for(int f=317;f<=407;f+=stride){
        Stage g=blue::stage(blue::BREATH,1824,1200,f/407.f);
        float s=g.s;
        Pose&p=g.whales[1];const auto&m=g.whales[0];
        ocean.at(s);ocean.bow.stir(g);
        Q q;
        auto surf=[&](V v){return v.y-ocean.surface(v.x,v.z).z;};
        q.nares=surf(p.blow(-1));
        for(int i=8;i<=44;i++)for(float u:{0.f,.039f,.28f,.59f,.89f,1.f}){
            float t=i/44.f;
            for(float d:{-1.f,1.f})q.samples.push_back(g.cam.project(m.fin(-1,t,u,d)));
        }
        for(int i=0;i<=48;i++)for(float u:{0.f,.16f,.34f,.63f,.86f,1.f}){
            float t=i/48.f;
            V w=p.fin(-1,t,u,1);
            float y=surf(w);
            if(y>q.wing){q.wing=y;q.fin=g.cam.project(w);}
            q.wingSky=max(q.wingSky,w.y);
            for(int k:{-1,1}){
                V l=p.fluke(k,t,u,1);
                float yy=surf(l);
                if(yy>q.tail){q.tail=yy;q.tip=g.cam.project(l);}
                q.tailSky=max(q.tailSky,l.y);
                if(yy>.07f)continue;
                V screen=g.cam.project(l);
                for(V j:q.samples)if(abs(j.x-screen.x)<4.f)q.slip=min(q.slip,j.y-screen.y);
            }
        }
        // Closest frames to the directed breaths at 174.52 and 175.41.
        if(f==324)motherBreath=surf(m.blow(-1));
        if(f==346)calfBreath=q.nares;
        if(!motherFirst&&surf(m.blow(-1))>0)motherFirst=s;
        if(!calfFirst&&q.nares>0)calfFirst=s;
        peakWing=max(peakWing,q.wing);peakLobe=max(peakLobe,q.tail);
        if(s>176.25f)clearance=min(clearance,q.slip);
        if(getenv("SKIN_WAVES"))q.report(s,f);
    }
    printf("First nares crossing  mother %.3f  calf %.3f  high points above water  wing %.3fm lobe %.3fm\n",
           motherFirst,calfFirst,peakWing,peakLobe);
    printf("Minimum projected gap between calf fluke and mother fin after 176.25s  %.1fpx\n",clearance);
    if(stride!=1)return 0;  // A decimated trace is for inspection only.
    printf("Breath-frame clearance  mother %+.3fm at 174.500  calf %+.3fm at 175.417\n",motherBreath,calfBreath);
    return clearance>0&&clearance<1.e4f&&peakWing<.36f&&peakLobe<.34f&&motherBreath>0&&calfBreath>0?0:1;
}
