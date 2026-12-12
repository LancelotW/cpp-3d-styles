#include "../forest.hpp"
#include "../../director.hpp"
#include <bit>
#include <cinttypes>
#include <cstdlib>
struct Sample {
    uint64_t value=0xb38a124eca7b0d5aULL;
    size_t tris=0,zero=0;
    void push(float a){
        if(!std::isfinite(a)){std::fprintf(stderr,"nonfinite sample\n");std::abort();}
        value=(value^std::bit_cast<uint32_t>(a))*0x100000001b3ULL;
    }
    void push(V p){push(p.x);push(p.y);push(p.z);}
    void draw(const Tri&t,int object){
        ++tris;push(t.a);push(t.b);push(t.c);push(t.na);push(t.nb);push(t.nc);
        push(t.m.emit);push(t.m.base);push(t.m.rough);push(t.m.metal);push(t.m.coat);
        push(float(t.m.kind));push(float(t.m.tag));push(float(object));push(float(t.variant));
        V arm=cross(t.b-t.a,t.c-t.a);
        zero+=dot(arm,arm)<1.e-20f;
    }
};
static Sample check(int i,float u){
    Scene s;s.w=2112;s.h=880;
    director::block(s,i,u,1.f);
    s.extras=17.f;
    Sample dst;
    s.renderData=&dst;s.submit=[](Scene&s,const Tri&t){static_cast<Sample*>(s.renderData)->draw(t,s.object);};
    forest::build(s);
    if(s.object!=0)std::abort();
    for(const auto&p:s.lamps){dst.push(p.p);dst.push(p.power);dst.push(p.radius);}
    for(const auto&p:s.glows){dst.push(p.p);dst.push(p.radiance);dst.push(p.radius);}
    for(int v=18;v<s.h;v+=39)for(int u=43;u<s.w;u+=71)dst.push(forest::sky(s,s.cam.ray(u,v)));
    return dst;
}
int main(){
    std::array<Sample,18> state;
    float times[]={.21f,.57f,.47f,.34f,.47f,.88f,.11f,.26f,.61f,.55f,.836f,.74f,.76f,.32f,.81f,.88f,.998f,.91f};
    for(int i=0;i<18;i++)state[i]=check(i,times[i]);
    for(int i=17;i>=0;i--){
        Sample r=check(i,times[i]);bool ok=r.value==state[i].value;
        printf("%-10s %06zu submitted %5zu degenerate %016" PRIx64 " %s\n",director::cuts[i].shot,r.tris,r.zero,r.value,ok?"repeat OK":"ERROR");
        if(!ok)return 1;
    }
}
