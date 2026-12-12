#pragma once
// All points, distances, velocities and lens stops are in millimetres and seconds.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <string_view>
#include <vector>
#include <chrono>
#include "garden.h"
#include "offshoots.h"

namespace gill {
using std::max;
using std::min;
using std::vector;
inline const auto& landscape(){
    static const auto all=[](){
        auto site=rib_garden::plants();auto& out=rib_garden::outliers();
        site.insert(site.end(),out.begin(),out.end());return site;
    }();
    return all;
}
constexpr float PI=3.14159265359f,TAU=6.28318530718f;
constexpr float infinity=1e6f;
constexpr float sq(float x){return x*x;}
constexpr float cu(float x){return x*x*x;}
constexpr float fourth(float x){return sq(sq(x));}
constexpr float eighth(float x){return sq(fourth(x));}
inline float sat(float x){return max(0.f,min(1.f,x));}
inline float clip(float x,float a,float b){return min(b,max(a,x));}
inline float sstep(float t){t=sat(t);return t*t*(3-2*t);}
inline float ss(float a,float b,float t){return sstep((t-a)/(b-a));}
inline float bell(float x){return expf(-x*x);}
inline float bump(float a,float b,float c,float t){return ss(a,b,t)*ss(c,b,t);}
inline float sw(float x){return sinf(x)*.5f+.5f;}
inline float frac(float x){return x-floorf(x);}
template<class T> inline T mix(T a,T b,float k){return a+(b-a)*k;}
struct V{
    float x,y,z;
    constexpr V():x(0),y(0),z(0){}
    constexpr V(float x,float y,float z):x(x),y(y),z(z){}
    constexpr V(float f):x(f),y(f),z(f){}
    constexpr V operator-()const{return {-x,-y,-z};}
    constexpr V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    constexpr V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    constexpr V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
    constexpr V operator*(float b)const{return {x*b,y*b,z*b};}
    constexpr V operator/(float b)const{return *this*(1/b);}
    V& operator+=(V b){return *this=*this+b;}
    V& operator-=(V b){return *this=*this-b;}
    V& operator*=(float b){return *this=*this*b;}
};
inline V operator*(float f,V b){return b*f;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float mag2(V a){return dot(a,a);}
inline float length(V a){return sqrtf(mag2(a));}
inline V unit(V a){return a/sqrtf(max(mag2(a),1e-15f));}
inline V turn(V a,V axis,float angle){return a*cosf(angle)+cross(axis,a)*sinf(angle)+axis*(dot(a,axis)*(1-cosf(angle)));}
inline V flatten(V p,V up){return p-up*dot(p,up);}
inline V minV(V x,V y){return {min(x.x,y.x),min(x.y,y.y),min(x.z,y.z)};}
inline V maxV(V x,V y){return {max(x.x,y.x),max(x.y,y.y),max(x.z,y.z)};}
constexpr V X(1,0,0),Y(0,1,0),Z(0,0,1);
inline V radial(float a){return V(cosf(a),0,sinf(a));}
inline float luminance(V c){return c.x*.26f+c.y*.66f+c.z*.08f;}
inline constexpr V rgb(float r,float g,float b){return {sq(r/255),sq(g/255),sq(b/255)};}
struct Axes{
    V a,b,c;
    V apply(V v)const{return a*v.x+b*v.y+c*v.z;}
    V unapply(V v)const{return {dot(a,v),dot(b,v),dot(c,v)};}
};
inline uint32_t hash(uint32_t x){
    x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;x^=x>>16;return x;
}
inline float rand01(uint32_t x){return float(hash(x)>>8)*5.96046447754e-8f;}
inline float rand2(int x,int y){return rand01(1597334677u*(unsigned)x+3812015801u*(unsigned)y);}
struct RNG {
    uint32_t seed;
    inline float operator()(){return rand01(seed+=0x9e3779b9u);}
    inline float s(){return 2*(*this)()-1;}
    inline V polar(){return unit({s(),s(),s()});}
    inline float range(float a,float b){return mix(a,b,(*this)());}
    inline int pick(int n){return min(n-1,int((*this)()*n));}
};
inline float noise(float x,float y){
    int i=(int)floorf(x),j=(int)floorf(y);float u=sstep(x-i),v=sstep(y-j);
    return mix(mix(rand2(i,j),rand2(i+1,j),u),mix(rand2(i,j+1),rand2(i+1,j+1),u),v);
}
inline float noise(V v,float k){return noise((v.x+.426f*v.y)*k,(v.z-.817f*v.y)*k);}
inline float n2(float x,float y){return 2*noise(x,y)-1;}
inline float turbulence(float x,float y){
    return .55f*n2(x,y)+.28f*n2(1.913f*y+.83f*x,-1.913f*x+.83f*y)+.125f*n2(-2.1f*x+3.62f*y,3.62f*x+2.1f*y)+.059f*n2(-7.3f*y-4.98f*x,7.3f*x-4.98f*y);
}
template<class T> inline T cubic(T a,T b,T c,T d,float t){
    return a*cu(1-t)+b*(3*sq(1-t)*t)+c*(3*(1-t)*sq(t))+d*cu(t);
}
inline float now(){
    using namespace std::chrono;
    static auto first=steady_clock::now();
    return duration_cast<duration<float>>(steady_clock::now()-first).count();
}
enum Shot {BLOOM,BREATHE,DRIFT};
struct Take{
    int w,h,frame,total; Shot shot;
    float s,t,ratio;
    Take(int width,int height,int index,int count,Shot cut):w(width),h(height),frame(index),total(count),shot(cut){
        t=(frame+.5f)/total;
        s=cut==BLOOM?110+10*t:cut==BREATHE?120+12*t:132+9*t;
        ratio=w/1824.f;
    }
};
struct Camera {
    int w,h; V eye,f,r,u,look;
    float focus,flen,stop,nearZ,pixels,field;
    void set(const Take& q,V p,V to,float span,float aperture,float roll=0,float focal=0){
        w=q.w;h=q.h;eye=p;look=to;f=unit(to-p); r=unit(cross(f,Y));u=cross(r,f);
        V rr=r*cosf(roll)+u*sinf(roll);u=u*cosf(roll)-r*sinf(roll);r=rr;
        float d=length(p-to);focus=focal>0?focal:d;field=span;
        flen=w*d/span;stop=aperture;nearZ=max(.07f,.038f*d);pixels=flen/focus;
    }
    float depth(V p)const{return dot(p-eye,f);}
    float blur(float z)const{return flen*stop*(1.f/max(z,nearZ)-1.f/focus);}
    float size(V p)const{return flen/max(nearZ,depth(p));}
    V project(V p)const{
        V v=p-eye;float z=dot(v,f),s=flen/max(nearZ,z);
        return {.5f*w+s*dot(v,r),.5f*h-s*dot(v,u),z};
    }
    V ray(float x,float y)const{return f+r*((x-w*.5f)/flen)-u*((y-h*.5f)/flen);}
    bool visible(V p,float rad)const{
        V v=p-eye;float z=dot(v,f);
        return z+rad>nearZ&&fabsf(dot(v,r))<z*(.501f*w/flen)+rad*1.36f&&fabsf(dot(v,u))<z*(.501f*h/flen)+rad*1.28f;
    }
};
// Tangential drift is positive across the ribs. The short slack at every
// gill travels as a wave. At the scale of a comb its two edges lag each other.
inline float tide(V p,float s,float delay=0){
    float d=s-127.f-delay+.030f*(p.x+15.30f)-.017f*(p.z-1.52f);
    return (1-2*ss(-.94f,1.f,d))*(.90f+.13f*sinf(.95f*s-.14f*p.z)+.062f*sinf(2.2f*s+.34f*p.x));
}
// The fan pushes a short jet into the fissure. Nearby suspended
// particles follow its displacement. The crowns receive the same impulse
// through the water, with a lag that increases toward the tip of a palp.
inline float strokeRamp(float t,float a,float b,bool integrate){
    float x=sat((t-a)/(b-a));
    return integrate?(b-a)*cu(x)*(1-.5f*x)+max(0.f,t-b):sstep(x);
}
inline V tailWake(V p,float s,float lag=0,bool integrate=false){
    if(s<=138.49f||(!integrate&&s>141.f))return {};
    V d=p-V(-18.39f,-1.648f,-18.93f);
    float r2=sq(d.x)+.706f*sq(d.y)+sq(d.z);
    if(r2>211.f)return {};
    float t=s-138.49f-.021f*sqrtf(r2)-.62f*lag;
    if(t<=0||(!integrate&&t>=1.07f))return {};
    auto pulse=[&](float a,float b,float c){
        return strokeRamp(t,a,b,integrate)-strokeRamp(t,b,c,integrate);
    };
    V push=unit({d.x+.251f,.22f*d.y+.176f,d.z-1.73f});
    float strength=.792f*(expf(-r2/39.f)-.00447f);
    return push*(strength*(pulse(0,.154f,.538f)-.32f*pulse(.279f,.554f,1.07f)));
}
inline V drift(V p,float s,float delay=0){
    float flow=tide(p,s,delay);
    return V(flow,.058f*sinf(s*.72f+p.z*.068f),flow*.245f+.104f*sinf(s*.47f+p.x*.088f))+tailWake(p,s,delay);
}
} // namespace gill
