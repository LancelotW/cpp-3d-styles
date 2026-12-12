#pragma once
#include "shark-spine.h"
namespace animals::cow {
enum Plate{PECTORAL=20,PELVIC,DORSAL,ANAL,CAUDAL,VENTRAL};
// Each paired fin is a thick swept foil, banking gently on the turn. The
// stiffer leading edge carries the load. The web twists at its trailing edge.
inline void swimmeret(Scene&s,const Spine&b,int side,int kind,int lod){
    const bool fore=kind==PECTORAL;
    float t=b.s,k=fore?1.f:.618f;
    float curl=.041f*sinf(b.beat-.827f+side*.224f)+.029f*cosf(.97f*t+side);
    float steer=(ss(68.1f,71.63f,t)*ss(74.2f,72.06f,t)*.17f
             -.165f*ss(74.258f,76.25f,t)*ss(78.18f,76.93f,t))*(b.who?.4f:1.f);
    float descend=ss(75.17f,77.54f,t)*(b.who?.0f:.065f);
    float lift=side*steer+curl-descend;
    Mat foil(b.who?rgb(113,106,94):rgb(103,104,96),.313f,kind,.484f,.033f);
    int nx=lod>=2?(fore?39:27):lod?21:13;
    int ny=lod>=2?(fore?46:36):lod?28:16;
    net(s,nx,ny,foil,[&](float u,float v){
        float a=TAU*v,q=.5f-.5f*cosf(a);V foreEdge,aftEdge;
        if(fore){
            foreEdge=curve({.789f,-.073f,.221f},{.878f,-.117f,.456f},{1.097f,-.169f,.688f},{1.229f,-.211f,.708f},u);
            aftEdge=curve({1.268f,-.137f,.192f},{1.134f,-.157f,.437f},{1.454f,-.224f,.714f},{1.229f,-.211f,.708f},u);
        }else{
            foreEdge=curve({1.855f,-.126f,.072f},{1.904f,-.162f,.187f},{2.014f,-.213f,.307f},{2.172f,-.219f,.316f},u);
            aftEdge=curve({2.292f,-.106f,.044f},{2.175f,-.156f,.144f},{2.37f,-.203f,.317f},{2.172f,-.219f,.316f},u);
        }
        V p=mix(foreEdge,aftEdge,q);
        float r=k*(.052f-.037f*u)*sqrtf(sat(1-u*u))*sinf(a)*(.98f-.487f*q);
        float web=ss(.35f,1.f,u);
        float scallop=.00291f*sinf(94.24f*u+.29f*side)*ss(.74f,1.f,q)*web;
        float fray=k*.0176f*q4(q)*gaussian((u-(side<0?.674f:.383f))*64.f)*(b.who?.237f:1.f);
        p.x-=scallop+fray;
        p.y+=r+.025f*k*sinf(q*PI)*(1.f-.79f*u);
        p.z-=r*.155f;
        p.z+=.009f*sinf(3.f*u+.21f*b.beat)*ss(.21f,1.f,u)*q*k-.007f*q4(q)*web;
        p.y+=k*(.407f*lift*u+.031f*sinf(.613f*b.beat+3.21f*u+.578f*side)*sq(u)
             +.023f*curl*q*u+.0143f*ss(.33f,1.f,q)*sinf(3.02f*u+.376f*b.beat));
        p.z*=side;
        return Point{b.put(p),V(u,q,sinf(a))};
    });
}
inline void keel(Scene&s,const Spine&b,int kind,int lod){
    const bool dorsal=kind==DORSAL,lowtail=kind==VENTRAL;
    const float span=dorsal?.215f:lowtail?.239f:.147f;
    Mat foil(dorsal?rgb(89,92,83):rgb(119,118,110),.329f,kind,.431f,.047f);
    net(s,lod>=2?31:18,lod>1?38:20,foil,[&](float u,float v){
        float a=TAU*v,q=.5f-.5f*cosf(a);
        V foreEdge,aftEdge;
        if(dorsal){
            foreEdge=curve({2.101f,.143f,0},{2.202f,.241f,0},{2.296f,.364f,0},{2.432f,.367f,0},u);
            aftEdge=curve({2.588f,.071f,0},{2.317f,.226f,0},{2.504f,.376f,0},{2.432f,.367f,0},u);
        }else if(lowtail){
            foreEdge=curve({2.831f,-.036f,0},{2.908f,-.131f,0},{3.009f,-.247f,0},{3.13f,-.273f,0},u);
            aftEdge=curve({3.403f,.106f,0},{3.008f,-.094f,0},{3.237f,-.292f,0},{3.13f,-.273f,0},u);
        }else{
            foreEdge=curve({2.385f,-.084f,0},{2.452f,-.145f,0},{2.53f,-.218f,0},{2.62f,-.237f,0},u);
            aftEdge=curve({2.747f,-.052f,0},{2.549f,-.12f,0},{2.689f,-.255f,0},{2.62f,-.237f,0},u);
        }
        V p=mix(foreEdge,aftEdge,q);
        float bend=span*sinf(b.beat-1.724f*p.x+.633f);
        float chord=span*(.182f-.146f*u)*sqrtf(sat(1-u*u))*sinf(a)*(1-.43f*q);
        p.z=chord+(.125f+.124f*q)*bend*u*u;
        p.x-=.0024f*q8(q)*sinf(95.41f*u);
        if(dorsal)p.x-=.007f*gaussian((u-.58f)*81.f)*q8(q);
        return Point{b.put(p),V(u,q,sinf(a))};
    });
}
// The long upper blade has a true subterminal incision. The little terminal
// flap rolls in the wake of the fin, slightly out of phase with the keel.
inline void scythe(Scene&s,const Spine&b,int lod){
    Mat foil(rgb(92,95,87),.314f,CAUDAL,.423f,.063f);
    net(s,lod>1?78:lod?48:35,lod>1?32:18,foil,[&](float u,float v){
        float a=TAU*v,q=.5f-.5f*cosf(a);
        V first=curve({2.786f,.056f,0},{3.001f,.083f,0},{3.586f,.364f,0},{4.048f,.477f,0},u);
        V second=curve({2.831f,-.049f,0},{3.156f,-.056f,0},{3.622f,.066f,0},{4.048f,.477f,0},u);
        float notch=expf(-abs(u-.836f)*83.9f);
        second.x+=.044f*gaussian((u-.787f)*17.2f)-.038f*notch;
        second.y+=.057f*notch-.03f*gaussian((u-.888f)*23.7f);
        V p=mix(first,second,q);
        float web=.066f*sq(1-u)*.755f+.017f*sqrtf(sat(1-u));
        p.z=web*sinf(a)*(1.f-.441f*q)+.068f*u*(.36f-q)*sinf(b.beat-1.876f*p.x-.047f);
        p.z+=.023f*sinf(b.beat-1.946f*p.x+.174f)*ss(.812f,.961f,u);
        p.y+=q8(q)*(.0038f*sinf(144.235f*u-.346f)+.001f*sinf(261.1f*u+.87f));
        return Point{b.put(p),V(u,q,sinf(a))};
    });
}
inline void fins(Scene&s,const Spine&b,int lod){
    for(int side:{-1,1}){
        swimmeret(s,b,side,PECTORAL,lod);
        swimmeret(s,b,side,PELVIC,lod);
    }
    keel(s,b,DORSAL,lod);keel(s,b,ANAL,lod);keel(s,b,VENTRAL,lod);
    scythe(s,b,lod);
}
}
