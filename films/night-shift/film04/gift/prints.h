#pragma once
#include "lens.h"
namespace gift {
// Each touch belongs to a specific walking leg. Rewind to its mid-stance
// and ask the animal for the loaded toe in world space, then record it at
// the preceding touchdown. No footprints arrive from beyond the new edit.
struct Track {
    float when;
    V p,dir;
    float width,depth,kick;
    int id;
};
inline const vector<Track>& trail(){
    static const auto list=[](){
        vector<Track> out;
        Camera dummy(2016,864,point(1,2,-8),point(0,1,0),1.43f);
        Stage floor(dummy);
        constexpr int hz=24;
        float prev[2][2][2]={};
        auto prior=gait(64.f);
        auto one=[&](int id,int side,int pair,float start,float middle){
            auto b=giftBlock(middle);auto&c=b.crabs[id];
            if(!c.visible||c.legs<.66f||c.gait<.027f)return;
            floor.s=middle;
            AnimalClock clock(floor);
            Animal a(floor,c,middle);
            a.walkLeg(side,pair,true);
            V p=a.feet[side>0][pair];
            if(p.y-ground(p.x,p.z)>.012f)return;
            float q=h(int(middle*467.1f),side,pair+71*id);
            V drive=flat(c.velocity);
            float pace=ss(.67f,3.73f,len(drive));
            V line=c.f()+c.r()*(side*(.28f+.37f*q));
            line=un(line+un(drive)*.54f);
            float width=c.D*(.0217f+.006f*q+.0041f*pace);
            float depth=(.311f+.301f*q+.217f*pace+.239f*effort(middle));
            float scratch=ss(.42f,.88f,pace)*ss(.71f,.93f,q);
            out.push_back({start,p,line,width,depth,scratch,id});
        };
        for(int i=1;i<=27*hz;i++){
            float s=64.f+i/float(hz);
            auto now=gait(s);
            for(int id=0;id<2;id++){
                if(now[id]-prior[id]<1.e-6f)continue;
                for(int side:{-1,1})for(int pair:{0,1}){
                    // Phase offsets and duty factor from hermit_rig.h.
                    float offset=(side>0?0.f:.5f)+pair*(.48f+.047f*side);
                    float tick=now[id]+offset;
                    auto seconds=[&](float phase){return s-(tick-phase)/(hz*(now[id]-prior[id]));};
                    float& on=prev[id][side>0][pair];
                    if(floorf(tick)>prior[id]+offset)on=seconds(floorf(tick));
                    float centre=floorf(tick-.303f)+.303f;
                    if(centre>prior[id]+offset&&on>64.f)
                        one(id,side,pair,on,seconds(centre));
                }
            }
            prior=now;
        }
        std::sort(out.begin(),out.end(),[](const auto&a,const auto&b){return a.when<b.when;});
        return out;
    }();
    return list;
}
inline void impressions(Stage& g,coast::Pressure& pressure){
    pressure.history(64.f);
    for(auto& step:trail()){
        float age=g.s-step.when;
        if(age<-.491f)break;
        float amount=ss(-.005f,.058f,age)*ss(39.f,7.f,age)*step.depth;
        if(amount>.008f)pressure.dimple(step.p,step.dir,step.width,amount,1.91f);
        if(step.kick>.33f&&age<2.679f&&g.visible(step.p,.411f)){
            // A clawful of sand occasionally breaks free on a pivot.
            int serial=1732+int(544*step.when);
            thief::scatter(g,step.p,-step.dir,step.when,.23f*step.kick,3,serial);
        }
    }
    // Toe pressure, then the two very different purchase marks left by
    // the blue hoop. The second one is only dark where its full weight hit.
    pressure.dimple(mark(1.31f,.053f),-across,.083f,.89f*ss(74.006f,74.192f,g.s),1.49f);
    pressure.dimple(mark(-.179f,-1.393f),away,.079f,.81f*ss(75.322f,75.495f,g.s),1.38f);
    pressure.dimple(mark(.749f,.139f),away,.081f,.72f*ss(75.336f,75.483f,g.s),1.41f);
}
}
