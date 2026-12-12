#pragma once
#include "preserved_audio.hpp"
#include <iterator>

// The camera unit's metre-scale geometry, reduced to its acoustic essentials.
// The copied motion, lens and toad performance have no picture dependencies.
constexpr float PI=3.14159265358979323846f,TAU=2*PI;
inline float sq(float x){return x*x;}
inline float smooth(float a,float b,float x){x=std::clamp((x-a)/(b-a),0.f,1.f);return x*x*(3-2*x);}
inline float mix(float a,float b,float t){return a+(b-a)*t;}
struct V {
    float x=0,y=0,z=0;
    V()=default;V(float a):x(a),y(a),z(a){};V(float a,float b,float c):x(a),y(b),z(c){}
    V&operator+=(V q){x+=q.x;y+=q.y;z+=q.z;return *this;}
    V&operator-=(V q){x-=q.x;y-=q.y;z-=q.z;return *this;}
};
inline V operator+(V a,V b){return V(a.x+b.x,a.y+b.y,a.z+b.z);}
inline V operator-(V a,V b){return V(a.x-b.x,a.y-b.y,a.z-b.z);}
inline V operator-(V a){return V(-a.x,-a.y,-a.z);}
inline V operator*(V a,float b){return V(a.x*b,a.y*b,a.z*b);}
inline V operator*(V a,V b){return V(a.x*b.x,a.y*b.y,a.z*b.z);}
inline V operator*(float a,V b){return b*a;}
inline V operator/(V a,float b){return a*(1/b);}
inline V operator/(V a,V b){return V(a.x/b.x,a.y/b.y,a.z/b.z);}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return V(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
inline float len(V a){return std::sqrt(dot(a,a));}
inline V norm(V a){return a/max(1e-12f,len(a));}
inline V mix(V a,V b,float t){return a+(b-a)*t;}
struct Road {
    V p,r{1,0,0},u{0,1,0},f{0,0,1};float curve=0;
    V point(float x,float y=0,float z=0)const{return p+r*x+u*y+f*z;}
    V point(V v)const{return point(v.x,v.y,v.z);}
};
struct Car:Road {
    float station=0,x=0,speed=0,yaw=0,steer=0,pitch=0,roll=0,brake=0,lights=1,pop=1,spin=0;bool red=false;
};
struct Camera {
    int w=2112,h=880;V p,f{0,0,1},r{1,0,0},u{0,1,0};float focal=1,focus=1,nearZ=.01;
};
