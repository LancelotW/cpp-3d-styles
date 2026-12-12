#include "reef.h"
#include "../camera.h"
#include <cmath>
namespace benthic {
struct Recorder:dark::Scene{
    using dark::Scene::Scene;
    size_t count=0,invalid=0,thin=0,dark=0;
    std::array<size_t,64>by{};
    void triangle(const dark::Vertex&a,const dark::Vertex&b,const dark::Vertex&c,const dark::Mat&m)override{
        for(auto&q:{a,b,c}){
            if(!(len2(q.p)<1000.f&&len2(q.n)>.31f&&len2(q.n)<2.f&&len2(q.uv)<1e6f))invalid++;
        }
        if(!(len2(m.base)<100.f))invalid++;
        if(len2(cross(a.p-c.p,b.p-c.p))<4e-25f)thin++;
        if(!shadow)dark++;
        int type=reef::kind(m.tag);if(type>=0&&type<64)by[type]++;
        count++;
    }
};
inline int survey(int id,float u){
    auto dive=dark::dive(id,1824,1200,u);
    auto total=std::clock();
    Recorder eye(dive.c,dark::starts[id]+u*(dark::lengths[id]-1.f)/24.f,id,u);
    reef::build(eye);
    auto delta=std::clock()-total;
    printf("%7s %.3f  %.1f ms %zu faces  %zu invalid corners   %zu collapsed faces   %zu non-casting\n",dark::shots[id],u,1000.f*delta/CLOCKS_PER_SEC,eye.count,eye.invalid,eye.thin,eye.dark);
    for(int i=0;i<32;i++)if(eye.by[i])printf("  %d/%zu",i,eye.by[i]);puts("");fflush(stdout);
    return int(eye.invalid>0);
}
}
int main(){
    int bad=0;for(int shot:{dark::VAULT,dark::PARISH,dark::CITY})for(float x:{0.f,.446f,.818f,1.f})bad+=benthic::survey(shot,x);
    return bad;
}
