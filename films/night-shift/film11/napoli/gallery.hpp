#pragma once
#include <cmath>
#include <vector>
#include <string>
#include <array>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstddef>
#include <utility>
#include <cstring>
#include <limits>
#include <cassert>
#include <memory>
constexpr float PI=3.14159265358979323846f, TAU=2*PI;
inline float sq(float x){return x*x;}
inline float sat(float a){return std::clamp(a,0.f,1.f);}
inline float mix(float a,float b,float t){return a+(b-a)*t;}
inline float smooth(float a,float b,float x){float u=sat((x-a)/(b-a));return u*u*(3.f-2.f*u);}
inline uint32_t hash32(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;x^=x>>16;return x;}
inline float rnd(uint32_t x){return (hash32(x)>>8)*0x1p-24f;}
struct V {
 float x=0,y=0,z=0;
 constexpr V()=default;
 constexpr V(float x_):x(x_),y(x_),z(x_){}
 constexpr V(float x_,float y_,float z_):x(x_),y(y_),z(z_){}
 float& operator[](int i){return i==0?x:i==1?y:z;}
 float operator[](int i)const{return i==0?x:i==1?y:z;}
 V& operator+=(V b){x+=b.x;y+=b.y;z+=b.z;return *this;}
 V& operator-=(V b){x-=b.x;y-=b.y;z-=b.z;return *this;}
 V& operator*=(V b){x*=b.x;y*=b.y;z*=b.z;return *this;}
 V& operator/=(V b){x/=b.x;y/=b.y;z/=b.z;return *this;}
 V& operator*=(float b){x*=b;y*=b;z*=b;return *this;}
 V& operator/=(float b){return (*this)*=(1.f/b);}
};
inline constexpr V operator+(V a,V b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
inline constexpr V operator-(V a,V b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
inline constexpr V operator-(V a){return {-a.x,-a.y,-a.z};}
inline constexpr V operator*(V a,V b){return {a.x*b.x,a.y*b.y,a.z*b.z};}
inline constexpr V operator*(V a,float b){return {a.x*b,a.y*b,a.z*b};}
inline constexpr V operator*(float b,V a){return a*b;}
inline constexpr V operator/(V a,V b){return {a.x/b.x,a.y/b.y,a.z/b.z};}
inline V operator/(V a,float b){return a*(1.f/b);}
inline constexpr float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline constexpr V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V a){return std::sqrt(dot(a,a));}
inline V norm(V a){return a*(1.f/std::sqrt(std::max(1.e-30f,dot(a,a))));}
inline constexpr V mix(V a,V b,float t){return a+(b-a)*t;}
inline V rgb(int h){V a=V((h>>16)&255,(h>>8)&255,h&255)/255.f;return a*a*(V(.8f)+.2f*a);}
struct Basis {
 V p, r={1,0,0}, u={0,1,0}, f={0,0,1};
 V point(V a)const{return p+r*a.x+u*a.y+f*a.z;}
 V point(float x,float y=0,float z=0)const{return p+r*x+u*y+f*z;}
 V dir(V a)const{return r*a.x+u*a.y+f*a.z;}
 V localDir(V a)const{return {dot(a,r),dot(a,u),dot(a,f)};}
 V local(V a)const{return localDir(a-p);}
};
struct Camera: Basis {
 float focal=1,focus=10,w=0,h=0,nearZ=3.f,iris=6.f;
 V project(V v)const{V a=local(v);float k=focal/((std::abs(a.z)<1.e-10f)?1.e-10f:a.z);return {w*.5f+a.x*k,h*.5f-a.y*k,a.z};}
 V ray(float px,float py)const{return norm(f+r*((px-w*.5f)/focal)+u*((h*.5f-py)/focal));}
};



// Napoli. Dimensions in millimetres. The case deck is at y=0.
// From the aisle the display is seen along +Z. The label is fixed
// square on its metal shoe for the complete duration of the shot.
namespace salone {
constexpr float exposure=1.f/48;
constexpr V X(1,0,0),Y(0,1,0),Z(0,0,1);
constexpr float DEG=PI/180.f;
constexpr float floorY=-1090;
inline float ease(float x){x=sat(x);return x*x*x*(10+x*(6*x-15));}
inline float ease(float a,float b,float x){return ease((x-a)/(b-a));}
inline float pulse(float t,float a,float f){float x=(t-a)/f;return 1.f/sq(1+x*x);}
inline float norm2(V a){return dot(a,a);}
inline V ortho(V a){return norm(cross(a,std::abs(a.y)<.73f?Y:X));}
struct Rand {
    uint32_t state;
    float draw(){state+=0x9e3779b9u;return rnd(state);}
    float operator()(float a=0,float b=1){return mix(a,b,draw());}
};
inline Basis operator*(const Basis& a,const Basis& b){return {a.point(b.p),a.dir(b.r),a.dir(b.u),a.dir(b.f)};}
inline Basis moveTo(V p){return {p};}
inline Basis yaw(float a){float c=cosf(a),s=sinf(a);return {{},{c,0,-s},Y,{s,0,c}};}
inline Basis pitch(float a){float c=cosf(a),s=sinf(a);return {{},X,{0,c,s},{0,-s,c}};}
inline Basis roll(float a){float c=cosf(a),s=sinf(a);return {{},{c,s,0},{-s,c,0},Z};}
inline Basis upright(V p,V up,V across=X){
    V u=norm(up),f=norm(cross(across,u));
    if(norm2(f)<.80f)f=ortho(u);
    return {p,cross(u,f),u,f};
}
inline V bezier(V a,V b,V c,V d,float t){return mix(mix(mix(a,b,t),mix(b,c,t),t),mix(mix(b,c,t),mix(c,d,t),t),t);}
enum Kind:int {
    K_BASE,K_LAMP,K_FLOOR,K_STONE,K_BRASS,K_STEEL,K_SUEDE,K_LINEN,K_SKIN,K_HAIR,K_PAPER,
    K_GLASS,K_FELT,K_COAL,K_LABEL,K_CARBON,K_WALL,K_REVEAL,K_WOOD,K_VELVET,K_FRESCO,K_CLAY,K_BASALT,K_GRILLE,
    K_TRIM,K_TEX,K_FOIL,K_SHELL,K_SLATE,K_AMBER,K_IRON
};
struct Mat {
    V base;
    float rough,metal;
    int kind,tag;
    constexpr Mat(V value=V(.2f),float grain=.55f,float plated=0,int type=K_BASE,int mark=0):base(value),rough(grain),metal(plated),kind(type),tag(mark){}
    Mat dim(float t)const{Mat m=*this;m.base*=t;return m;}
};
inline Mat paint(int colour,int kind=K_BASE,float rough=.65f,float metal=0,int tag=0){return {rgb(colour),rough,metal,kind,tag};}
struct Hit {
    V p,n,view;
    float depth=0,pixel=1,u=0,v=0;
    int object=0,px=0,py=0;
    bool reflected=false;
};
struct Tri {
    V a,b,c,na,nb,nc;
    Mat m;
    V velocity;
    int object;
    bool shadow=true,reflect=true;
};
struct Glow {V p,radiance;float radius;};
struct Contact {V p;float rx,rz,darkness;};
struct Scene {
    int w=0,h=0,outW=0,outH=0;
    float time=0;
    Camera cam,prevCam;
    int object=0;
    V velocity{};
    bool shadow=true,reflect=true;
    std::vector<Tri> tris;
    std::vector<Glow> glows;
    std::vector<Contact> contacts;
    int loafLast=0,caseLast=0,roomLast=0;
    void glow(V p,V radiance,float radius){glows.push_back({p,radiance,radius});}
    void contact(V p,float rx,float rz,float darkness){contacts.push_back({p,rx,rz,darkness});}
    void tri(V a,V b,V c,V na,V nb,V nc,Mat m){tris.push_back({a,b,c,na,nb,nc,m,velocity,object,shadow,reflect});}
    void tri(V a,V b,V c,Mat m){V n=norm(cross(b-a,c-a));tri(a,b,c,n,n,n,m);}
    void quad(V a,V b,V c,V d,Mat m){tri(a,b,c,m);tri(a,c,d,m);}
    void quad(V a,V b,V c,V d,V na,V nb,V nc,V nd,Mat m){tri(a,b,c,na,nb,nc,m);tri(a,c,d,na,nc,nd,m);}
    void line(V a,V b,float radius,Mat m,int n=6){
        V f=norm(b-a),r=norm(cross(f,std::abs(f.y)<.8f?V(0,1,0):V(0,0,1))),u=cross(f,r),prev=r;
        float cs=cosf(TAU/n),ss=sinf(TAU/n),x=1,y=0;
        for(int i=0;i<n;i++){
            float t=x*cs-y*ss;y=y*cs+x*ss;x=t;V v=r*x+u*y;
            quad(a+prev*radius,a+v*radius,b+v*radius,b+prev*radius,prev,v,v,prev,m);prev=v;
        }
    }
    void ball(V p,V rad,Mat m,int n=12){
        int h=std::max(3,n/2);for(int j=0;j<h;j++){
            float t0=PI*(float(j)/h-.5f),t1=PI*(float(j+1)/h-.5f);
            float a=cosf(t0),b=sinf(t0),c=cosf(t1),d=sinf(t1);
            V l(a,b,0),u(c,d,0);for(int i=1;i<=n;i++){
                float t=TAU*i/n;V l1(a*cosf(t),b,a*sinf(t)),u1(c*cosf(t),d,c*sinf(t));
                quad(p+l*rad,p+l1*rad,p+u1*rad,p+u*rad,norm(l/rad),norm(l1/rad),norm(u1/rad),norm(u/rad),m);l=l1;u=u1;
            }
        }
    }
    void box(V p,V a,V b,V c,Mat m){
        for(int i:{-1,1}){V q=p+a*i;quad(q-b-c,q+b-c,q+b+c,q-b+c,m);
            q=p+b*i;quad(q-a-c,q+a-c,q+a+c,q-a+c,m);
            q=p+c*i;quad(q-a-b,q+a-b,q+a+b,q-a+b,m);}
    }
};
}
