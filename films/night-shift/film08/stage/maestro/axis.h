#pragma once
#include "../puppet.h"
#include <array>
#include <initializer_list>

namespace maestro {
using namespace stage;
using std::min;
using std::max;
using std::abs;
constexpr float pi=3.14159265358979323846f, tau=2.f*pi, deg=pi/180;
inline float sq(float x){return x*x;}
inline float clamp(float x,float a=0.f,float b=1.f){return min(b,max(a,x));}
inline float ease(float x){x=clamp(x);return x*x*(3-2*x);}
inline float step(float a,float b,float x){return ease((x-a)/(b-a));}
inline float spline(float a,float b,float c,float d,float t){
    float u=1-t;
    return b*(1+2*t)*u*u+c*(3-2*t)*t*t+.5f*((c-a)*u*u*t-(d-b)*t*t*u);
}
inline float part(float a){return a-floorf(a);}
inline float bell(float d){return expf(-d*d);}
inline float g(float a,float at,float w){return bell((a-at)/w);}
inline float wave(float a,float at,float b,float end,float t){return step(a,at,t)*step(end,b,t);}
inline V normalTo(V dir,V n){
    V a=dir-n*dot(dir,n);
    if(dot(a,a)<1.e-10f)a=cross(n,abs(n.y)<.7f?Y:Z);
    return unit(a);
}
inline V limit(V p,float d){float r=dot(p,p);return r>d*d?p*(d/sqrtf(r)):p;}
inline V polar(float yaw,float lift=0){
    return {sinf(yaw*deg)*cosf(lift*deg),sinf(lift*deg),cosf(yaw*deg)*cosf(lift*deg)};
}
inline V spin(V p,V axis,float degrees) {
    float a=degrees*deg,c=cosf(a);
    return p*c+axis*(dot(axis,p)*(1-c))+cross(axis,p)*sinf(a);
}
inline V bez(V a,V b,V c,V d,float t) {
    float s=1-t;
    return a*(s*s*s)+b*(3*s*s*t)+c*(3*s*t*t)+d*(t*t*t);
}
inline float lerp(float a,float b,float u){return a+(b-a)*u;}
struct Key {float t,x;};
inline float curve(float t,std::initializer_list<Key> path){
    const Key* a=path.begin(),*b=a+1,*end=path.end();
    if(t<=a->t)return a->x;
    for(;b<end;++a,++b)if(t<b->t)return lerp(a->x,b->x,step(a->t,b->t,t));
    return a->x;
}
struct Axis {
    V p,x=X,y=Y,z=Z;
    Axis(V p=V()):p(p){}
    Axis(V p,V x,V y,V z):p(p),x(x),y(y),z(z){}
    Axis(V point,float yaw,float pitch=0,float roll=0):p(point) {
        V f=polar(yaw,pitch),r=polar(yaw+90);
        V a=cross(f,r);
        x=r*cosf(roll*deg)+a*sinf(roll*deg);z=f;y=cross(z,x);
    }
    V orient(V v)const{return x*v.x+y*v.y+z*v.z;}
    V operator()(V a)const{return p+orient(a);}
    V operator()(float a,float b,float c)const{return p+x*a+y*b+z*c;}
    V rel(V q)const{q-=p;return {dot(q,x),dot(q,y),dot(q,z)};}
    Axis at(V q)const{return {q,x,y,z};}
    Axis sub(const Axis& b)const{return {(*this)(b.p),orient(b.x),orient(b.y),orient(b.z)};}
};
struct Random {
    uint32_t seed;
    explicit Random(int seed):seed(seed){}
    uint32_t bits(){
        uint32_t a=seed+=0x9e3779b9u;
        a=(a^(a>>16))*0x7feb352du;a=(a^(a>>15))*0x846ca68bu;
        return a^(a>>16);
    }
    float operator()(){return (bits()>>8)*(1/16777216.f);}
    float operator()(float a,float b){return lerp(a,b,(*this)());}
};
inline float noise(int i,int j=0,int k=0) {
    return Random(uint32_t(i)*0x7153044D+uint32_t(j)*0xCA5A826B+uint32_t(k)*0x9E3779B9)();
}
inline V iq(V a,V b,V pole,float u,float v){
    V d=b-a;float m=max(.0001f,len(d));d=d/m;
    float y=clamp((m*m+u*u-v*v)/(.0001f+2*m),m*.12f,m*.87f);
    float x=sqrtf(max(.00001f,u*u-y*y));
    return a+d*y+normalTo(pole,d)*min(x,.96f*u);
}
} // namespace maestro
