#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <ctime>
#include <cstring>
#include <vector>

namespace vigil {
using std::min; using std::max; using std::abs;
using std::vector;
using uint = uint32_t;
constexpr float pi = 3.14159265358979323846f, tau = 2.f*pi;
inline float sq(float x){return x*x;}
inline float fourth(float x){return sq(sq(x));}
inline float eighth(float x){return sq(fourth(x));}
inline float bell(float x){return expf(-x*x);}
inline float lump(float x,float y){return expf(-x*x-y*y);}
inline float cap(float x,float a=0,float b=1){return min(b,max(a,x));}
inline float ease(float x){x=cap(x);return x*x*(3-2*x);}
inline float step(float a,float b,float x){return ease((x-a)/(b-a));}
inline float frac(float x){return x-floorf(x);}
inline float swing(float t,float lo,float hi){return step(lo,hi,t);}
template<class T> inline T lerp(T a,T b,float u){return a+(b-a)*u;}
struct V {
    float x,y,z;
    constexpr V(float v=0):x(v),y(v),z(v){}
    constexpr V(float a,float b,float c):x(a),y(b),z(c){}
    V operator+(V p)const{return {x+p.x,y+p.y,z+p.z};}
    V operator-(V p)const{return {x-p.x,y-p.y,z-p.z};}
    V operator-()const{return {-x,-y,-z};}
    V operator*(float v)const{return {x*v,y*v,z*v};}
    V operator*(V p)const{return {x*p.x,y*p.y,z*p.z};}
    V operator/(float v)const{return *this*(1/v);}
    V& operator+=(V p){return *this=*this+p;}
    V& operator-=(V p){return *this=*this-p;}
    V& operator*=(float s){return *this=*this*s;}
    V& operator*=(V s){return *this=*this*s;}
};
constexpr V X(1,0,0),Y(0,1,0),Z(0,0,1);
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float len(V a){return sqrtf(dot(a,a));}
inline V norm(V a){return a*(1.f/sqrtf(max(1.e-16f,dot(a,a))));}
inline V square(V a){return a*a;}
inline V rgb(float r,float g,float b){return square(V(r,g,b)/255.f);}
inline float lum(V a){return a.x*.217f+a.y*.686f+a.z*.097f;}
inline V absolute(V a){return {abs(a.x),abs(a.y),abs(a.z)};}
inline uint hash(uint x){
    x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;
}
inline float rnd(uint seed){return float(hash(seed)>>8)*5.9604644775390625e-8f;}
struct Dice {
    uint index;
    explicit Dice(uint a):index(a){}
    float operator()(){index+=0x9e3779b9;return rnd(index);}
    float operator()(float a,float b){return lerp(a,b,operator()());}
    int i(int size){return min(size-1,int(operator()()*size));}
    float normal(){return operator()()+operator()()+operator()()-1.5f;}
};
struct Noise {
    static constexpr int N=512;
    std::array<float,(N+1)*(N+1)> v;
    Noise(){
        for(int j=0;j<=N;j++)for(int i=0;i<=N;i++)
            v[i+j*(N+1)]=2.f*rnd(uint((i%N)+(j%N)*N)+13761977u)-1.f;
    }
    inline float operator()(float x,float y)const{
        int i=int(floorf(x)),j=int(floorf(y));
        float a=x-i,b=y-j;
        a=a*a*(3-2*a);b=b*b*(3-2*b);
        const float* w=v.data()+(i&(N-1))+(j&(N-1))*(N+1);
        return lerp(lerp(w[0],w[1],a),lerp(w[N+1],w[N+2],a),b);
    }
    // Value and its two partial derivatives, in cell space.
    inline V slope(float x,float y)const{
        int i=int(floorf(x)),j=int(floorf(y));
        float a=x-i,b=y-j,u=a*a*(3-2*a),w=b*b*(3-2*b);
        const float* p=v.data()+(i&(N-1))+(j&(N-1))*(N+1);
        float l=lerp(p[0],p[1],u),r=lerp(p[N+1],p[N+2],u);
        return {lerp(l,r,w),6*a*(1-a)*lerp(p[1]-p[0],p[N+2]-p[N+1],w),6*b*(1-b)*(r-l)};
    }
    inline float stone(float x,float y)const{
        return operator()(x,y)*.568f+operator()(1.47f*x+1.32f*y+17.37f,1.47f*y-1.32f*x-46.7f)*.274f
            +operator()(3.83f*x-1.51f*y+51.1f,3.83f*y+1.51f*x+13.92f)*.158f;
    }
};
inline const Noise waterGrain;
inline float n(float x,float y){return waterGrain(x,y);}
inline float fb(float x,float y){return waterGrain.stone(x,y);}
template<class T> struct Grid {
    int w=0,h=0;
    vector<T> a;
    Grid()=default;
    Grid(int w,int h,T fill=T()):w(w),h(h),a(size_t(w)*h,fill){}
    T& operator()(int x,int y){return a[x+y*w];}
    const T& operator()(int x,int y)const{return a[x+y*w];}
    const T& edge(int x,int y)const{return operator()(std::clamp(x,0,w-1),std::clamp(y,0,h-1));}
    T get(float x,float y)const{
        x=cap(x,0,w-1.001f);y=cap(y,0,h-1.001f);
        int i=int(x),j=int(y);
        auto* p=a.data()+i+j*w;
        return lerp(lerp(p[0],p[1],x-i),lerp(p[w],p[w+1],x-i),y-j);
    }
};
struct Watch {
    bool timing=std::getenv("VIGIL_STATS")!=nullptr;
    clock_t last=std::clock(),first=last;
    void lap(const char* name){
        if(!timing)return;
        clock_t now=std::clock();
        std::fprintf(stderr,"%s %.3f  ",name,double(now-last)/CLOCKS_PER_SEC);last=now;
    }
    void end(){
        lap("port");
        if(timing)std::fprintf(stderr,"CPU %.3f s\n",double(last-first)/CLOCKS_PER_SEC);
    }
};

// The camera is on the animal's near side. All distances here are in mm.
// +x is aft, +y dorsal, +z out through the skin towards the housing.
struct Camera {
    int w,h;
    V p,aim,forward,right,up;
    float f,focus,aperture;
    Camera(float t,int w,int h):w(w),h(h){
        float swim=step(-1.42f,5.72f,t), release=step(7.07f,10.64f,t);
        float fall=step(7.51f,10.73f,t);
        float dist=504.f-287.f*swim+59.f*release+3.68f*sinf(1.21f*t+.27f);
        float az=-.322f+.242f*swim+.033f*sinf(.772f*t+.27f)+.082f*release;
        float height=-.298f+.197f*swim+.035f*sinf(.89f*t-.38f)-.075f*release;
        float roll=-.023f-.038f*swim+.018f*sinf(1.16f*t-.15f)-.068f*release;
        float a=1.84f*sinf(1.03f*t-.47f)+.49f*sinf(1.92f*t+.543f);
        float b=1.67f*sinf(1.165f*t-.23f)+.73f*sinf(1.74f*t+.076f);
        aim=V(4.93f-11.1f*swim+12.2f*release+a,22.95f-24.8f*swim+31.5f*fall+b,33.85f);
        aim+=V(1.95f,2.81f,0)*step(2.79f,0.f,t);
        p=aim+norm(V(az,height,1))*dist;
        forward=norm(aim-p);V r=norm(cross(forward,Y)),u=cross(r,forward);
        right=r*cosf(roll)+u*sinf(roll);up=u*cosf(roll)-r*sinf(roll);
        f=w*1.334f;
        focus=dot(V(2,-1,36.1f)-p,forward)+.47f*sinf(1.87f*t-.43f)
            +.52f*sinf(.79f*t-.31f)+5.8f*step(1.7f,.19f,t)-2.1f*release;
        aperture=4.22f+.68f*swim;
    }
    inline V project(V q)const{
        V v=q-p;
        float d=dot(v,forward),k=f/d;
        return {w*.5f+dot(v,right)*k,h*.5f-dot(v,up)*k,d};
    }
    inline V ray(float x,float y)const{
        return forward+right*((x-w*.5f)/f)-up*((y-h*.5f)/f);
    }
};
struct Exposure {
    float t;
    Camera cam,early;
    V sun;
    Exposure(float t,int w,int h):t(t),cam(t,w,h),early(t-1.f/48,w,h){
        // The same upper right key as blue/still. A small change of bank
        // raises the light on the cheek before the crown slips out of it.
        float roll=.093f*sinf(t*.793f-.372f)+.13f*step(7.21f,10.37f,t);
        sun=norm(V(.207f-.039f*sinf(t*.617f),.778f+.592f*roll,.592f-.778f*roll));
    }
};
} // namespace vigil
