#pragma once
// An Osedax patch, shared with the macro camera. All distances in this
// file are MILLIMETRES. The core of the patch is about 80 x 40 mm.
// u points down the long axis of the ninth rib, v towards the tail.
// With T along the rib and N the outward normal, L = normalize(T x N).
#include <cmath>
#include <cstdint>
#include <vector>
#include <algorithm>
namespace rib_garden {
struct Plant{
    float u,v;                   // centre of the opening in the bone
    float stem,diameter,crown;   // exposed trunk, trunk diameter, longest palp
    float phase;                 // angle of the first palp in radians
    float tone;                  // from dark vermilion (0) to coral (1)
    int id;                      // a permanent identity
};
struct Sequence{
    uint32_t seed=0x51f24bdu;
    float operator()(){
        uint32_t x=(seed+=0x9e3779b9u);
        x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;x^=x>>16;
        return float(x>>8)*5.9604644775390625e-8f;
    }
};
inline float sqr(float x){return x*x;}
inline float shape(float u,float v){
    float a=u+3.15f*std::sin(v*.32f)+1.73f*std::cos(.53f*u+.133f*v);
    float b=v+3.11f*std::sin(.13f*u+.9f)+1.88f*std::sin(.631f*u-.2f*v);
    float d=sqr((a+1.7f)*.0254f)+sqr((b-.8f)*.0537f);
    d=std::min(d,sqr((a-42.f)*.112f)+sqr((b+11.f)*.151f));
    d=std::min(d,sqr((a+33.f)*.068f)+sqr((b-8.f)*.114f));
    d=std::min(d,sqr((a-14.f)*.101f)+sqr((b-18.7f)*.16f));
    d+=.91f*std::exp(-sqr((u+10.31f)*.152f)-sqr((v+6.26f)*.223f));
    d+=.66f*std::exp(-sqr((u-18.5f)*.18f)-sqr((v-5.62f)*.15f));
    return d;
}
inline const std::vector<Plant>& plants(){
    static const std::vector<Plant> set=[](){
        Sequence r;
        std::vector<Plant> all;all.reserve(420);
        for(int i=0;i<5100;i++){
            float u=r()*114.f-57.f,v=r()*68.f-34.f;
            float d=shape(u,v);
            if(d>1.51f||(d>1.04f&&r()>.029f)||r()>.93f-.371f*d)continue;
            float age=.21f+.66f*r()+.127f*std::cos(u*.224f-.43f*v);
            float radius=1.67f+.98f*age+.33f*r();
            bool clear=true;
            for(auto&c:all)if(sqr(u-c.u)+sqr(v-c.v)<sqr(radius+.47f*c.diameter)){clear=false;break;}
            if(!clear)continue;
            float stem=1.71f+age*3.86f+.76f*r(),crown=2.935f+3.73f*age+1.72f*r();
            if(r()<.052f)crown=8.14f+1.31f*r();
            all.push_back({u,v,stem,.538f+.491f*age,crown,6.2831853f*r(),.184f+.58f*r()+.143f*std::sin(v*.128f+u*.119f),i});
        }
        return all;
    }();
    return set;
}
}
