// Build and run from lobby/
// clang++ -std=c++17 -O3 autumn_proofs/autumn_clearance.cc geometry.cpp -o autumn_clearance && ./autumn_clearance
#include "../autumn_cast.h"
#include "../autumn_gale.h"
#include <cstdio>

// Distances in world metres. Check both the actual blade vertices and where
// a facet edge meets either face of the advancing brass door.
namespace {
using namespace october;
struct Clearance {
    float min=10,at=0;
    void record(float t,float distance){if(distance<min){min=distance;at=t;}}
};
Clearance elevator(){
    constexpr float near=8.970f,far=9.046f;
    Clearance gap;
    Scene s;
    for(int k=0;k<=120;k++){
        float t=68.875f+float(k)/240;
        s.faces.clear();s.contacts.clear();s.drifts.clear();
        actors(s,t);
        float width=.0005f+.865f*automatic64::lift(t);
        auto check=[&](V v){gap.record(t,width-std::abs(v.x));};
        auto edge=[&](V a,V b){
            if(a.z>=near&&a.z<=far)check(a);
            if(std::abs(b.z-a.z)<1e-8f)return;
            for(float z:{near,far}){
                float u=(z-a.z)/(b.z-a.z);
                if(u>0&&u<1)check(mix(a,b,u));
            }
        };
        for(const auto&f:s.faces){
            edge(f.a,f.b);edge(f.b,f.c);edge(f.c,f.a);
        }
    }
    return gap;
}
struct Doorway {
    Clearance sides,lintel;
    int count=0;
    void check(float t,V p,float radius){
        if(p.z<-.13f||p.z>.244f)return;
        sides.record(t,float(1.67*automatic64::entry(t))-.018f-std::abs(p.x)-radius);
        lintel.record(t,2.636f-p.y-radius);
    }
};
Doorway entrance(){
    Doorway door;
    for(const auto&a:storm::flecks()){
        for(int k=-24;k<67;k++){
            float t=a.enter+k/120.f;
            auto f=storm::travel(a,t,automatic64::pose(t));
            door.check(t,f.p,a.radius*1.274f);
        }
        door.count++;
    }
    int id=0;
    for(const auto&a:storm::flyers){
        ++id;
        for(int k=-24;k<67;k++){
            float t=a.when-a.duration+k/120.f;
            door.check(t,storm::skim(a,id,t).p,a.size*1.274f);
        }
        door.count++;
    }
    return door;
}
bool floor(){
    Scene s;
    bool ok=true;
    for(float t:{11.42f,34.8f,41.22f,42.93f,44.f,46.31f,66.69f,67.85f,71.6f,73.8f}){
        s.faces.clear();s.contacts.clear();s.drifts.clear();actors(s,t);
        float low=10;
        for(const auto&f:s.faces)for(auto v:{f.a,f.b,f.c}){
            if(t>60&&v.z<5)continue;
            if(!std::isfinite(v.x+v.y+v.z)||length(f.na)<.9f)ok=false;
            low=std::min(low,v.y);
        }
        std::printf("Rest at %6.2f s   lowest blade point %5.2f mm\n",t,low*1000);
        if(low<-.001f||low>.003f)ok=false;
    }
    return ok;
}
}
int main(){
    auto lift=elevator();auto door=entrance();
    std::printf("Lift at 240 samples per second    minimum clearance %.2f mm at %.5f s\n",lift.min*1000,lift.at);
    std::printf("Inlet at 120 samples per second   %d trajectories   minimum side margin %.2f mm   lintel %.2f mm\n",
        door.count,door.sides.min*1000,door.lintel.min*1000);
    return floor()&&lift.min>0&&door.sides.min>0&&door.lintel.min>0?0:1;
}
