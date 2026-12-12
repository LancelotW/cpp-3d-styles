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
struct Road: Basis {float curve=0;};
struct Car: Basis {
 float station=0,x=0,speed=0,yaw=0,steer=0,pitch=0,roll=0,brake=0,lights=1,pop=1,spin=0;
 bool red=false;
};
struct Camera: Basis {
 float focal=1,focus=10,w=0,h=0,nearZ=.025f;
 V project(V v)const{V a=local(v);float k=focal/((std::abs(a.z)<1.e-10f)?1.e-10f:a.z);return {w*.5f+a.x*k,h*.5f-a.y*k,a.z};}
 V ray(float px,float py)const{return norm(f+r*((px-w*.5f)/focal)+u*((h*.5f-py)/focal));}
};
#include "drive.hpp"
enum Kind { K_STD=0,K_PAINT,K_GLASS,K_RUBBER,K_CHROME,K_LAMP,K_FOLIAGE,K_TERRAIN,K_RAIL,K_ROAD,K_SKIN,K_EYE,K_PLATE,K_TAIL,K_TREAD,K_WALL,K_TOAD,K_LEAF };
struct Mat {
 V base; float rough,metal,coat; V emit; int kind,tag;
 constexpr Mat(V c=V(.2f),float r=.55f,float m=0,float k=0,V e=V(),int i=0,int t=0):
 base(c),rough(r),metal(m),coat(k),emit(e),kind(i),tag(t){}
};
struct Hit {
 V p,n,view,r,f;
 float depth=0,station=0,x=0,pixel=0;
 V diffuse,spec,ambient;
 float ao=1;
 int object=0;
 int px=0,py=0;
};
struct Lamp {V p,power;float radius;};
struct Glow {V p,radiance;float radius;int object;};
struct Contact {V p;float rx,rz,darkness;};
struct Scene;
struct Tri {
 V a,b,c,na,nb,nc; Mat m;
 int variant=-1;
 // uv0, uv1, uv2 are in the .xy of the columns below when special
 V ua,ub,uc;
};
struct Scene {
 int w=0,h=0,outW=0,outH=0;std::string shot;float time=0,t=0,u=0;
 Camera cam,prevCam;
 Car car[2],prevCar[2];
 int object=0; float extras=0;
 std::vector<Lamp> lamps;
 std::vector<Glow> glows;
 std::vector<Contact> contacts;
 std::vector<V> image;
 std::vector<float> depth;
 void* renderData=nullptr;
 void (*submit)(Scene&,const Tri&)=nullptr;
 V (*lookup)(const Scene&,const Hit&,float,float,float)=nullptr;
 V reflection(const Hit& hit,float dx=0,float dy=0,float blurRadius=0)const{return lookup?lookup(*this,hit,dx,dy,blurRadius):V();}
 void lamp(V p,V power,float radius){lamps.push_back({p,power,radius});}
 void glow(V p,V radiance,float radius){glows.push_back({p,radiance,radius,object});}
 void contact(V p,float rx,float rz,float darkness){contacts.push_back({p,rx,rz,darkness});}
 bool visible(V center,float radius)const{
  if(extras>0){
   V a=center-car[0].p,b=center-car[1].p;
   if(std::min(dot(a,a),dot(b,b))<sq(extras+radius))return true;
  }
  V v=cam.local(center); if(v.z<-radius)return false;
  float x=w*.54f/cam.focal,y=h*.54f/cam.focal;
  return std::abs(v.x)<x*v.z+radius*std::sqrt(1+x*x)&&std::abs(v.y)<y*v.z+radius*std::sqrt(1+y*y);
 }
 void tri(V a,V b,V c,V na,V nb,V nc,Mat m){if(submit)submit(*this,{a,b,c,na,nb,nc,m});}
 void tri(V a,V b,V c,Mat m){V n=norm(cross(b-a,c-a));tri(a,b,c,n,n,n,m);}
 void quad(V a,V b,V c,V d,V na,V nb,V nc,V nd,Mat m){tri(a,b,c,na,nb,nc,m);tri(a,c,d,na,nc,nd,m);}
 void quad(V a,V b,V c,V d,Mat m){tri(a,b,c,m);tri(a,c,d,m);}
 void sprig(V a,V b,V c,V d,Mat m,int variant){
  if(!submit)return; V n=norm(cross(b-a,d-a));
  submit(*this,{a,b,c,n,n,n,m,variant,{0,0,0},{1,0,0},{1,1,0}});
  submit(*this,{a,c,d,n,n,n,m,variant,{0,0,0},{1,1,0},{0,1,0}});
 }
 void roadQuad(float s0,float s1,float x0,float x1,Mat m){
  if(!submit||std::abs(s0-car[0].station)>320.f)return; Road l=road(s0),r=road(s1);
  V a=l.point(x0),b=l.point(x1),c=r.point(x1),d=r.point(x0);
  submit(*this,{a,b,c,l.u,l.u,r.u,m,-2,{s0,x0,0},{s0,x1,0},{s1,x1,0}});
  submit(*this,{a,c,d,l.u,r.u,r.u,m,-2,{s0,x0,0},{s1,x1,0},{s1,x0,0}});
 }
 void line(V a,V b,float radius,Mat m,int sides=5){
  V f=norm(b-a),r=norm(cross(f,std::abs(f.y)<.8f?V(0,1,0):V(0,0,1))),u=cross(f,r),n=r;
  float cs=cosf(TAU/sides),ss=sinf(TAU/sides),x=1,y=0;
  for(int i=0;i<sides;i++){float t=x*cs-y*ss;y=y*cs+x*ss;x=t;V v=r*x+u*y;
   quad(a+n*radius,a+v*radius,b+v*radius,b+n*radius,n,v,v,n,m);n=v;}
 }
 void ball(V p,V rad,Mat m,int n=10){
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
