#pragma once
#include "coating.h"
#include "nursery.h"

namespace reef {
// Calculate an actual drape on the upper faces. A tongue of settled marine
// snow advances onto the cortex from the high side of each shelf. The
// signed distance at a common vertex is independent of face enumeration.
// Its zero passes through the host, giving the cap a ragged attached hem.
struct Blanket {
    float rise,life,exposed;
    V normal;
};
inline Blanket cover(const Vertex&a,float age,const Nursery&map,bool protectedPatch){
    V n=a.n,p=a.p;
    if(n.y<=.182f)return {-.0016f,0,0,n};
    if(protectedPatch&&map.region(p)<2.26f)return {-.0016f,0,0,n};
    V d=skew(p);
    float mid=noise(5.217f*d.x+3.14f*d.y,4.613f*d.z-2.73f*d.y,142);
    float grey=noise(17.11f*d.x-15.311f*d.z,d.y*19.183f+12.361f*d.z,81);
    float fines=noise(37.163f*p.z+11.13f*p.y,p.x*48.77f+18.61f*p.y,154);
    float bare=ss(.213f,.043f,dirtPlane(p));
    float food=ss(.354f,.731f,.553f*(1.f-mid)+.252f*grey+.251f*fines);
    float shelter=ss(.269f,.765f,n.y-.121f*n.x+.331f*(mid-.5f));
    float tonal=.587f*mid+.359f*grey+.222f*fines+.114f*bare;
    float ramp=ss(.532f-.029f*age,.911f,tonal);
    float scour=ss(.227f,.543f,shelter*(ramp+.296f*(fines-.49f)));
    float depth=(.0036f+.0086f*age)*(.762f+.689f*bare)*scour;
    float keep=protectedPatch?ss(2.26f,3.61f,map.region(p)):1.f;
    float lift=keep*shelter*(depth+.00081f*food)-.00168f;
    float matWeight=ss(.664f,.982f,food+.081f*mid)*(1.f-.634f*scour);
    float weight=sat(age*.27f+lift*29.f);
    return {lift,matWeight,scour,un(mix(n,Y,weight*.59f))};
}
inline Vertex raised(Vertex v,const Blanket&b){
    v.p+=mix(v.n,Y,.14f)*b.rise;
    v.n=b.normal;
    v.uv=V(b.rise,b.life,b.exposed);
    return v;
}
inline void drape(Scene&out,const Vertex&a,const Vertex&b,const Vertex&c,const Mat&m,
                  const Nursery&map,float age,bool protect){
    if(max(a.n.y,max(b.n.y,c.n.y))<.275f)return;
    if(kind(m.tag)>collar)return;
    auto A=cover(a,age,map,protect),B=cover(b,age,map,protect),C=cover(c,age,map,protect);
    float peak=max(A.rise,max(B.rise,C.rise));if(peak<.000048f)return;
    Mat mud(m.base,.064f,int(sediment)*stride+seedOf(m.tag),.768f);
    out.triangle(raised(a,A),raised(b,B),raised(c,C),mud);
}
}
