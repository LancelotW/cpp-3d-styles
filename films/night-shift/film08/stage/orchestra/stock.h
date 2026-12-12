#pragma once
#include "../puppet.h"
#include <array>
#include <cmath>
#include <algorithm>
#include <initializer_list>
#include <cstdint>

namespace orchestra { namespace shop {
using namespace stage;

constexpr float tau=6.28318530718f;
constexpr V boxSeat{6.6f,4.35f,-8.25f};
constexpr M suit{31,24,36,WOOL}, shirt{224,204,164,LINEN}, cuff{236,217,180,LINEN},
    onyx{17,12,20,LACQUER}, pitch{15,9,13,MATTE}, shoe{33,17,23,LEATHER},
    blackWood{39,21,23,WOOD}, seam{73,49,47,SILK}, brass{181,119,45,BRASS},
    foil{229,179,86,BRASS}, brassDark{106,54,23,BRASS},silver{187,170,147,BRASS},
    edge{252,217,139,BRASS}, gut{226,203,153,IVORY}, ebony{27,15,17,VARNISH},
    mahog{104,40,19,WOOD}, rosin{152,64,21,VARNISH}, amber{196,96,31,VARNISH},
    nut{71,30,20,WOOD}, walnut{98,44,23,VARNISH}, red{104,16,25,VELVET},
    paper{202,166,107,PAPER}, notes{62,35,27,PAINT}, ink{54,32,23,PAINT},
    rose{158,65,48,PAINT},mouth{85,30,24,PAINT},iris{57,34,22,GLASS},
    pupil{16,9,13,GLASS},sclera{219,190,139,IVORY};
inline float clamp1(float x){return std::max(0.f,std::min(1.f,x));}
inline float sm(float a,float b,float x){float u=clamp1((x-a)/(b-a));return u*u*(3-2*u);}
inline float bell(float a,float b,float c,float d,float t){return sm(a,b,t)*(1-sm(c,d,t));}
inline float lerp(float a,float b,float t){return a+(b-a)*t;}
inline M color(M a,M b,float t){return {mix(a.rgb,b.rgb,t),a.kind};}
inline uint32_t hash(uint32_t n){
    n^=n>>16;n*=0x7feb352dU;n^=n>>15;n*=0x846ca68bU;return n^(n>>16);
}
inline float rnd(int key,int salt=0){
    return (hash(0x1af54c39u+uint32_t(key)*0xb27b531du+uint32_t(salt)*0x9e3779b9u)>>8)*(1.f/16777216.f);
}
inline float rs(int k,int seed=0){return 2*rnd(k,seed)-1;}
inline V orth(V u,V along){return unit(u-along*dot(u,along));}
inline V rot(V p,V axis,float a){
    return p*cosf(a)+cross(axis,p)*sinf(a)+axis*(dot(axis,p)*(1-cosf(a)));
}
inline V curve(V a,V m,V b,float t){return mix(mix(a,m,t),mix(m,b,t),t);}
inline V cubic(V a,V b,V c,V d,float t){return mix(curve(a,b,c,t),curve(b,c,d,t),t);}
struct Basis {
    V o,l,u,f;
    V vec(float x,float y,float z)const{return l*x+u*y+f*z;}
    V at(float x,float y,float z)const{return o+vec(x,y,z);}
    V operator()(float x,float y,float z)const{return at(x,y,z);}
    Basis shift(float x,float y,float z)const{return {at(x,y,z),l,u,f};}
    Basis tilt(float angle)const{
        float q=cosf(angle),s=sinf(angle);
        return {o,l,u*q-f*s,f*q+u*s};
    }
    Basis turn(float angle)const{
        float q=cosf(angle),s=sinf(angle);
        return {o,l*q-f*s,u,f*q+l*s};
    }
    Basis roll(float angle)const{
        float q=cosf(angle),s=sinf(angle);
        return {o,l*q+u*s,u*q-l*s,f};
    }
    void oval(float x,float y,float z,float a,float b,float c,M m,int n=10,int k=5)const{
        egg(at(x,y,z),{a,b,c},m,l,u,n,k);
    }
    void block(float x,float y,float z,float a,float b,float c,M m)const{
        box(at(x,y,z),l*a,u*b,f*c,m);
    }
};
inline void bent(std::initializer_list<V> p,float radius,M m,int n=6){
    auto it=p.begin(); V last=*it++;
    for(;it!=p.end();++it){rod(last,*it,radius,m,n,false);last=*it;}
}
inline void stitch(std::initializer_list<V> p,float r,M m){
    auto it=p.begin(); V last=*it++;
    for(;it!=p.end();++it){line(last,*it,r,m);last=*it;}
}
inline void wire(V a,V b,V c,float r,M mat,int n=6){
    V p=a;
    for(int i=1;i<=n;++i){V q=curve(a,b,c,float(i)/n);line(p,q,r,mat);p=q;}
}
inline void ribbon(V a,V b,V c,float r,float r2,M mat,int n=5,int around=6){
    V p=a; float rp=r;
    for(int i=1;i<=n;++i){
        float s=float(i)/n; V q=curve(a,b,c,s);float rq=lerp(r,r2,s);
        rod(p,q,rp,rq,mat,around,false);p=q;rp=rq;
    }
}
inline void loop(V p,V a,V b,float radius,M m,int n=12,float start=0,float stop=tau,bool solid=false){
    V last=p+a*cosf(start)+b*sinf(start);
    for(int i=1;i<=n;++i){
        float t=lerp(start,stop,float(i)/n); V now=p+a*cosf(t)+b*sinf(t);
        if(solid)rod(last,now,radius,m,6,false);else line(last,now,radius,m);
        last=now;
    }
}
inline void spool(V a,V b,float r0,float r1,M m,int n=8){
    V d=unit(b-a);
    rod(a,b,r0,r1,m,n);
    rod(a-d*.003f,a+d*.007f,r0*1.22f,m*.81f,n);
    rod(b-d*.009f,b+d*.002f,r1*1.16f,m*1.15f,n);
}

enum Part { Violin,Viola,Cello,Bass,Flute,Oboe,Clarinet,Bassoon,Horn,Trumpet,Trombone,Tuba,Harp,Timpani,Cymbal };
struct Place { Part job; float x,z; int style; };
static constexpr Place plan[]={
 // Two rows of strings. Keep the conductor's score between the two desks.
 {Violin,-1.48f,1.64f,0},{Violin,-2.79f,1.31f,1},{Violin,-4.09f,1.02f,2},{Violin,-5.38f,1.17f,3},
 {Viola,  1.50f,1.67f,4},{Cello, 2.91f,1.36f,5},{Cello,4.19f,1.16f,6},{Cello,5.44f,1.31f,7},
 {Violin,-5.58f,2.69f,4},{Violin,-4.35f,2.51f,1},{Violin,-3.15f,2.68f,6},
 {Violin,-1.98f,2.91f,2},{Violin,-.72f,2.91f,5},{Viola,.67f,2.93f,3},
 {Viola, 1.95f,2.96f,7},{Viola,3.15f,2.73f,0},{Cello,4.38f,2.68f,2},{Cello,5.60f,2.79f,6},
 // First riser. Woodwinds between the second violins and the basses.
 {Violin,-5.48f,4.12f,5},{Violin,-4.25f,4.15f,0},{Flute,-2.96f,4.24f,2},{Flute,-1.85f,4.16f,4},
 {Oboe,-.70f,4.21f,6},{Clarinet,.48f,4.23f,1},{Clarinet,1.64f,4.15f,3},
 {Bassoon,2.86f,4.19f,5},{Bass,4.15f,4.18f,7},{Bass,5.51f,4.25f,0},
 // Second riser. Brass between the deep pans of wood and red.
 {Horn,-5.44f,5.96f,6},{Horn,-4.12f,5.87f,1},{Horn,-2.81f,5.91f,7},
 {Trumpet,-1.53f,5.92f,5},{Trumpet,-.34f,5.91f,3},{Trombone,1.02f,5.93f,0},
 {Trombone,2.43f,5.85f,4},{Tuba,3.93f,5.82f,6},{Bass,5.48f,5.98f,3},
 {Harp,-4.62f,7.31f,2},{Timpani,-1.70f,7.48f,0},{Cymbal,1.07f,7.36f,5},
 {Bassoon,3.01f,7.27f,7},{Bass,5.25f,7.36f,6}
};
constexpr int nPlayers=int(sizeof(plan)/sizeof(plan[0]));
inline float floorAt(float z){return z>=6.65f?.41f:z>=5.f?.18f:z>=3.35f?-.05f:-.28f;}
struct Member {
    int i; Part job; int style;
    Basis seat; float size,mass,phase; bool woman,stand,near,front;
    M face,hair,wool,coat;
    Member(int index){
        i=index; Place p=plan[i];job=p.job;style=p.style;
        seat.o={p.x,floorAt(p.z),p.z};seat.u=Y;
        float yaw=atan2f(-p.x,p.z);
        if(i<18) yaw*=.84f;
        if(job==Trombone)yaw*=.76f;
        if(job==Harp)yaw=-.403f;
        if(job==Timpani)yaw=.15f;
        seat.f={sinf(yaw),0,-cosf(yaw)};seat.l={cosf(yaw),0,sinf(yaw)};
        size=.956f+.092f*rnd(i,13);mass=.864f+.31f*rnd(i,14);phase=tau*rnd(i,18);
        stand=job==Bass||job==Timpani||job==Cymbal;
        woman=(style==2||style==4||i==1||i==24||i==11)&&job!=Bass;
        front=i<8;
        near=front||i==12||i==13||i==15;
        static constexpr M wood[]={{184,112,76,SKIN},{192,126,87,SKIN},{193,125,87,SKIN},{155,87,61,SKIN},
              {199,141,99,SKIN},{172,100,65,SKIN},{175,114,79,SKIN},{163,90,63,SKIN}};
        static constexpr M yarn[]={{68,40,28,HAIR},{41,23,21,HAIR},{88,45,30,HAIR},{37,26,28,HAIR},
              {46,29,23,HAIR},{111,87,68,HAIR},{131,110,87,HAIR},{86,57,40,HAIR}};
        face=wood[style]*(.968f+.062f*rnd(i,12));hair=yarn[style]*(.87f+.21f*rnd(i,11));
        wool=M(29+7*rnd(i,30),23+6*rnd(i,31),31+9*rnd(i,32),woman?VELVET:WOOL);
        coat=M(wool.rgb*1.32f,SILK);
    }
};
} } // orchestra::shop
