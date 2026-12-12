// Offline cue extraction, one pass per rig. The saved score makes ordinary
// sound builds independent of the platform-specific picture renderer.
// Re-run sh locate.sh when a route, leg clock or camera changes.
#if defined(PRELUDE)
#include "../run/take.h"
#elif defined(WASH)
#include "../wash/location.h"
#elif defined(QUEUE)
#include "../borrow/picture.h"
#elif defined(FIT)
#include "../thief/shutter.h"
#elif defined(FINALE)
#include "../gift/stage.h"
#endif

namespace {
constexpr int width=2016,height=864;
void step(float t,V groundPoint,const Camera& lens,int who,float force,float diameter){
    auto p=lens.project(groundPoint);
    float x=p.x/width;
    if(p.z<=0 || x<-.08f || x>1.08f || p.y>1.18f*height || t>=98.f)return;
    float scale=lens.F*diameter/(p.z*width);
    float range=ss(.041f,.41f,scale);
    float edge=ss(-.08f,.13f,min(x,1.f-x));
    float weight=sat(force)*(.38f+.62f*range)*(.32f+.68f*edge);
    if(weight<.12f)return;
    printf(" {%ld,%d,%ld,%ld},",lround(t*48000.),who,lround(140.f*(x-.5f)),lround(weight*100.f));
    static int n=0;if(++n%4==0)puts("");
}
}

int main(){
#if defined(PRELUDE) || defined(FIT) || defined(WASH)
    // Same phase offsets and duty as the walking legs. Resolve fractional
    // crossings much more finely than the nominal 24 Hz picture clock.
#ifdef PRELUDE
    constexpr int begin=0,end=16;
    auto pose=[](float t){return lowtide::blocking(t*24.f);};
#elif defined(WASH)
    constexpr int begin=16,end=28;
    auto pose=[](float t){return block(t-8.f);};
#else
    constexpr int begin=66,end=72;
    auto pose=[](float t){return block(t-8.f);};
#endif
    auto prev=pose(begin).crabs[0];constexpr int hz=96;
    for(int i=begin*hz+1;i<=end*hz;i++){
        float sec=float(i)/hz;auto c=pose(sec).crabs[0];
        float delta=c.phase-prev.phase;
        if(delta>.0001f&&c.gait>.084f&&c.legs>.80f){
            for(int side:{-1,1})for(int pair:{0,1}){
                float off=(side<0?.5f:0.f)+pair*(.48f+.047f*side);
                float age=fr(c.phase+off);if(age>=delta)continue;
                float t=sec-age/(hz*delta);
                auto b=pose(t);
#ifdef PRELUDE
                lowtide::Slate plate{t<5?lowtide::NAKED:t<11?lowtide::SCRAMBLE:lowtide::FOUND,t*24};
                Camera cam=lowtide::shoot(plate,width,height,b);
#elif defined(WASH)
                int cut=t<22.f?1:2;
                Camera cam=coast::Take(cut,(t-8.f-coast::takes[cut].start)*24.f).lens(width,height,b);
#else
                Camera cam=coast::Shot(8,(t-begin)*24.f).lens(width,height,b);
#endif
                V toe=c.p+c.r()*(side*(pair?.31f:.34f)*c.D)+c.f()*(c.D*(pair?-.09f:.26f));
                step(t,toe,cam,0,(pair?.62f:1.f)*(.37f+.63f*c.gait),c.D);
            }
        }
        prev=c;
    }
#elif defined(QUEUE)
    for(auto &p:tenants::footwork().marks){
        float s=p.time;
        int cut=3;while(cut<7&&coast::takes[cut+1].start<=s)++cut;
        auto b=block(s);
        auto cam=coast::MovingShot(cut,(s-coast::takes[cut].start)*24).lens(width,height,b);
        int id=0;float closest=1e4f;
        for(auto &c:b.crabs){
            float d=abs(c.D*(c.id?.0267f:.0326f)-p.width);
            if(d<closest){id=c.id;closest=d;}
        }
        step(s+8,p.p,cam,id,p.depth,b.crabs[id].D);
    }
#elif defined(FINALE)
    for(auto &p:gift::trail()){
        auto b=giftBlock(p.when);
        int i=gift::cutAt(p.when);
        auto cam=gift::Shot(i,p.when*24-gift::cuts[i].frame).lens(width,height,b);
        step(p.when+8,p.p,cam,p.id?-1:0,1.18f*p.depth,b.crabs[p.id].D);
    }
#endif
    puts("");
}
