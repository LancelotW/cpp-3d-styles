#pragma once
#include "api.h"
#include <vector>
#include <cstdio>

namespace wire {
using std::vector;
using U8=std::uint8_t;
enum class Layer:U8 {Air,Island,Steel,Line,Figure,Bird};
struct Sample {
    float z=0;              // reciprocal depth
    U8 r=0,g=0,b=0;
    Layer layer:3 = Layer::Air;
    U8 opacity:5 = 0;
};
static_assert(sizeof(Sample)==8);
inline U8 channel(double x){return U8(std::min(255.,std::max(0.,x+.5)));}
struct Film {
    const Frame& f;
    int w,h,ss;
    double sx,sy,fx,fy,cx,cy;
    V dx,dy,zero;
    Layer layer=Layer::Island;
    vector<Sample> grain;
    Film(const Frame&,int samples);
    struct H {double x,y,z;C c;};
    H project(V a,C c)const{
        V p=a-f.cam.eye;
        double z=dot(p,f.cam.forward);
        return {dot(p,f.cam.right)*fx+cx*z,cy*z-dot(p,f.cam.up)*fy,z,c};
    }
    static constexpr double clip=.028;
    inline void imprint(Sample& s,double z,C c,double alpha=1)const{
        double a=c.a*alpha;
        if(a<.0015)return;
        if(a>=.998){
            s={float(z),channel(c.r),channel(c.g),channel(c.b),layer,31};
        }else{
            s.r=channel(s.r+(c.r-s.r)*a);
            s.g=channel(s.g+(c.g-s.g)*a);
            s.b=channel(s.b+(c.b-s.b)*a);
            if(s.opacity<31)s.opacity=U8(s.opacity+(31-s.opacity)*a+.5);
            if(a>.10||s.z==0){s.z=float(z);s.layer=layer;}
        }
    }
    template<int mode>void triangle(H a,H b,H c,double bias,Shader shader=nullptr,const void* data=nullptr);
    template<int mode>void draw(H a,H b,H c,double bias,Shader shader,const void* data);
    void stroke(V a,V b,double wa,double wb,bool pixel,C c,double bias);
    vector<U8> print()const;
};
void paintWire(Canvas&,const Frame&);
}
