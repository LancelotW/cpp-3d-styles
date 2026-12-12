#pragma once
#include "sculpture.hpp"
namespace pond { namespace maple {
inline constexpr int index=MaxPopulation-1;
inline constexpr float bearings[]={-2.17f,-1.33f,-.671f,0,.628f,1.394f,2.15f};
inline constexpr float lengths[]={17.3f,26.2f,34.2f,41.4f,36.8f,28.53f,16.12f};
inline float reach(float t){
    float r=0;
    for(int i=0;i<7;i++){
        float k=fabsf(t-bearings[i]),width=(i==3?.31f:i==0||i==6?.305f:.305f);
        float l=lengths[i];
        float a=k/width;
        float h=1.f/(1+.82f*a+.65f*a*a);
        float m=1.f+.103f*puff((a-.44f)*3.1f);
        r=std::max(r,l*h*m);
    }
    float sub=t*51.73f+1.46f*sinf(t*22.14f);
    float fringe=.74f*(sub-floorf(sub)-.5f)+.23f*sinf(t*52.1f);
    return std::max(.2f,(r+fringe-1.32f*puff((t-.86f)/.044f))*pulse(2.67f,2.28f,fabsf(t)));
}
inline V at(float t,float r,float amp){
    float x=r*cosf(t),z=r*sinf(t);
    float tip=pulse(4.6f,43.f,r);
    float y=.49f+.21f*sinf(.37f*x+.21f*z)+.025f*r+.0034f*z*z+
      (.81f+1.19f*sinf(9.8f*t+.001f*x*x)+.095f*amp)*tip;
    y+=5.9f*sq(sq(r/41.f))+.083f*z+.027f*amp*z;
    y+=1.12f*pulse(10.f,34.f,x)*sinf(.21f*x+.82f*t+.088f*amp);
    return V(x-.034f*sq(y),std::max(.17f,y),z+.013f*r*sinf(.17f*x));
}
inline void build(Scene& s) {
    if(!s.visible(V(.808f,.004f,2.503f),.071f))return;
    Life& leaf=occupants[index];leaf={};
    float impact=s.time-59.91f;
    float amp=.14f*sinf(6.485f*s.time)+.23f*sinf(3.46f*s.time+.77f)+
        (impact>.79f?std::exp(-7.21f*(impact-.79f))*.21f*std::sin((impact-.79f)*27.4f):0.f);
    float drift=pulse(60.63f,61.78f,s.time);
    leaf.p=V(.8126f-.0013f*drift,.00036f+.00013f*amp,2.5138f-.0007f*drift);
    leaf.yaw=2.63f+.014f*amp-.046f*drift;
    leaf.basis();
    Sculpt sc{s,leaf,index,2};
    sc.mesh(328,14,false,false,sc.material(LeafBlade),[&](float u,float v){
        float t=(2*u-1)*2.657f;
        return at(t,reach(t)*std::max(.001f,v),amp);
    });
    auto mat=sc.material(LeafRib);
    sc.sweep({
        {V(-21.6f,4.4f,-8.1f),.47f,.47f},{V(-19.63f,3.92f,-7.5f),.39f,.39f},
        {V(-14.4f,1.79f,-5.2f),.45f,.45f},{V(-8.1f,.85f,-2.3f),.59f,.54f},
        {V(0,.59f,0),.61f,.51f},{V(4.1f,.78f,.2f),.34f,.39f}
    },7,3,V(0,1,0),mat);
    for(int j=0;j<7;j++){
        V prev=at(bearings[j],.08f,amp);
        for(int k=1;k<=13;k++){
            float f=float(k)/13.f;
            V end=at(bearings[j],lengths[j]*f*.946f,amp)+V(0,.10f,0);
            sc.rod(prev,end,(.25f-.18f*f)*(j==3?1.4f:.86f),mat,5);prev=end;
        }
    }
    s.contact(leaf.p+leaf.X*.010f,.024f,.016f,.53f);
}
inline void color(const Life& leaf,const Hit& hit,V p,Mat& m,V& n){
    float r=std::sqrt(p.x*p.x+p.z*p.z), t=std::atan2(p.z,p.x);
    float texture=field(p*.44f),grain=field(p*1.56f);
    V g;float flake=field(p*3.1f,&g);
    float blot=field(p*.167f+V(22));
    float age=.18f*texture+.57f*blot+.21f*grain;
    V gold=mix(rgb(0xaf580b),rgb(0xdb9318),pulse(.23f,.57f,age));
    float veins=0;
    for(int i=0;i<7;i++) {
        float x=(t-bearings[i])*r;
        float v=r-.72f*fabsf(x)+.6f*sinf(t*3.2f+r*.49f);
        float k=puff(x/1.62f)+.33f*puff((v-4.7f*std::round(v/4.7f))/.47f)*pulse(7.5f,1.f,fabsf(x));
        veins=std::max(veins,k);
    }
    float rust=pulse(.33f,.21f,age)+pulse(.67f,.86f,texture)*.43f;
    gold=mix(gold,rgb(0x753618),.76f*clamp01(rust));
    gold*=.82f+.27f*grain+.19f*veins+.16f*flake;
    if(m.tag%TAG==LeafRib)gold=mix(gold,rgb(0x703313),r>8&&p.x<0?.84f:.39f);
    m.base=gold;m.rough=.359f+.112f*texture;m.coat=.61f;
    n=norm(n-leaf.rotate(g)*.088f);
}
}}
