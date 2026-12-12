#pragma once
#include "perform.h"
namespace lowtide {
// The bank from beach seen inside a strip six centimetres wide. Keep
// stage dressing clear of the actual floor contacts and the camera track.
inline void lineBeach(Stage&g,coast::StageFloor&soil,Slate cue,float water){
    namespace clasts=coast::clasts;
    soil.pressure.history(cue.now());
    size_t start=g.faces.size();
    g.s=water;
    coast::ejecta(g,soil);
    g.s=cue.now();
    auto settle=[](PN& a){
        auto p=a.p;
        float y=ground(p.x,p.z);
        float x=p.x;
        float z=mix(1.79f,-1.53f,ss(-22.69f,-11.62f,x));
        float shore=ss(2.42f,.96f,abs(p.z-z))*ss(-25.37f,-23.12f,x)*ss(-4.16f,-6.34f,x);
        shore=max(shore,ss(-23.33f,-24.1f,x)*ss(2.41f,3.51f,p.z));
        float h=p.y-y;
        if(h>.048f) a.p.y=y+.048f+(h-.048f)*mix(1.f,.106f,shore);
    };
    for(size_t i=start;i<g.faces.size();i++){
        auto&t=g.faces[i];settle(t.a);settle(t.b);settle(t.c);
    }
    auto solid=[&](float x,float z,float r,int seed){
        clasts::pumice(g,coast::foundation(x,z,-.014f),r,seed);
    };
    solid(-12.13f,1.86f,.351f,103);solid(-7.897f,2.286f,.213f,66);
    solid(-7.3f,1.747f,.16f,48);solid(-10.29f,-3.65f,.216f,338);
    solid(-16.95f,-3.59f,.47f,51);solid(-14.85f,3.97f,.287f,65);
    solid(-19.71f,3.244f,.337f,546);
    solid(-24.05f,-.291f,.176f,974);
    clasts::wrack(g,-11.96f,1.56f,1.67f,3.56f,4,91,0);
    clasts::wrack(g,-7.41f,3.99f,1.24f,.51f,2,211,1);
    clasts::wrack(g,-16.87f,4.38f,1.51f,3.27f,3,514,0);
    clasts::wrack(g,-18.53f,3.576f,1.12f,-.63f,3,94,1);

    clasts::wrack(g,-12.767f,-4.714f,1.053f,-1.996f,3,193,0);
    clasts::wrack(g,-4.753f,-4.12f,1.153f,.711f,2,4,0);
    for(int i=0;i<89;i++){
        RNG rand(key(51374,i));
        float x=rand(-25.f,-5.f);
        float z=rand(-5.47f,5.73f);
        if((z<2.4f&&z>-3.8f)||(x<-23.6f&&z>2.f))continue;
        V p=coast::foundation(x,z,-.014f);
        float r=rand(.061f,.226f);
        if(!g.visible(p,r*1.6f))continue;
        if(i%3==0)clasts::sliver(g,p,r,rand()*TAU,rand.word());
        else clasts::stone(g,p,horizon(rand()*TAU),r,r*rand(.32f,.91f),r*rand(.21f,.56f),
                            rand.word(),false,clasts::color(rand()));
    }
}
}
