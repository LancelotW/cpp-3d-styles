#pragma once
#include "perform.h"
#include "strand.h"
#include "chip.h"
namespace lowtide {
inline float daylight(Stage&g,coast::StageFloor&soil,const Blocking&b,Slate cue){
    float s=cue.now(),f=cue.k;
    float ocean=.5f*s;
    auto& tide=wash::tide;
    tide.s=-1000;tide.build(ocean);
    tide.lo=1000;
    for(int i=0;i<wash::Tide::N;i++){
        auto& q=tide.profile[i];
        float x=(i-2048)/16.f;
        float delta=ss(-39.f,-24.f,x)*ss(-.51f,-7.3f,x);
        float near=3.03f+.19f*sinf(.611f*x+2.7f*s)+.12f*(noise(x*3.17f,1.3f*s,851)-.5f);
        float subtide=-.631f+.16f*(x+14.f)+.4f*sinf(.57f*x)+.9f*(noise(x*.38f,.61f,817)-.5f);
        q.edge=mix(q.edge,max(near,q.edge-.412f),delta*ss(182.f,100.f,f));
        q.history=mix(q.history,min(q.history,subtide),delta*ss(384,335,f));
        tide.lo=min(tide.lo,q.edge);
    }
    auto& bough=wash::foliage;
    bough.t=-1000;bough.build(s);
    // A gap in the palms over the tide pool. It closes from behind
    // the fleeing crab. Keep the broader, moving shadow of the bird distinct.
    if(f<167){
        for(int j=0;j<bough.H;++j)for(int i=0;i<bough.W;++i){
            float x=(i-bough.W*.5f)/bough.scale,z=(j-bough.H*.5f)/bough.scale;
            float dx=x+20.644f-.168f*s,dz=z-1.71f-.82f*sinf(.397f*s);
            float strength=ss(1.14f,.413f,sq(dx*.194f)+sq(dz*.223f))*ss(177,100,f);
            auto& v=bough.light(i,j);
            v=mix(v,1.f,strength*.966f);
        }
    }
    g.s=ocean;wash::shoreline(g,b);g.s=s;
    auto& shadow=thief::flight;
    shadow.reset();shadow.opacity=1;
    shadow.sweep(s,35.76f/24.f,stab(),runline,1.17f,-.18f,.936f);
    shadow.cover(s,43.89f/24.f,58.f/24.f,73.f/24.f,88.6f/24.f,stab(),runline);
    lineBeach(g,soil,cue,ocean);
    if(cue.shot==NAKED){
        float impact=STRIKE/24.f;
        float dent=ss(impact-.014f,impact+.02f,s);
        if(dent>0){
            soil.pressure.dimple(stab(),runline,.133f,.961f*dent,2.01f);
            soil.pressure.dimple(stab()-waterline*.067f,runline,.099f,.677f*dent,2.43f);
        }
        thief::scatter(g,stab(),runline,impact,1.028f,123,32775);
        thief::scatter(g,stab(),-runline,impact+.012f,.746f,83,5554);
    }else if(cue.shot==SCRAMBLE){
        V mark=wrack+V(-.491f,0,-1.013f);
        if(f>206.f)soil.pressure.dimple(mark,un(V(.21f,0,-1)),.062f,.67f*ss(206,208,f),1.59f);
        thief::scatter(g,mark,-Z,207.f/24.f,.212f,8,21253);
    }else{
        prop(g,f);
        auto closed=lid(323.f);
        if(f>322.3f){
            float hit=ss(322.4f,323.8f,f);
            for(int i=0;i<215;i++){
                V radial=horizon(TAU*i/215.f);
                float d=noise(radial.x*5.f,radial.z*5.f,425);
                V p=flat(closed.p)+radial*(1.183f+.021f*(d-.5f));
                soil.pressure.dimple(p,cross(radial,Y),.061f+.027f*d,(.47f+.38f*d)*hit,1.67f);
            }
        }
        for(int i=0;i<5;i++){
            V radial=horizon(-2.91f+i*.371f);
            thief::scatter(g,flat(closed.p)+radial*1.19f,radial,323.f/24.f,.306f,9,3214+i*501);
        }
    }
    return ocean;
}
}
