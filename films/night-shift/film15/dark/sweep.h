#pragma once
#include "plate.h"
#include "animals/grotto.h"
namespace dark {
// Keep a record at each shutter boundary in the central subdivision.
// A tail stroke accelerates the blade, each leg and the long feelers in
// different directions. Motion belongs to the particular facet.
struct Sweep:Scene{
    struct State{V p;int tag;};
    vector<State> faces;
    Sweep(Gate& s,const animals::driftwood::Grade& quality,float t):
        Scene(s.cam,t,s.shot,s.t){
        using namespace animals::driftwood;
        Stroke e=caridean(t);Caridea model(*this,e);model.g=quality;
        faces.reserve(50000);model.draw();
    }
    void triangle(const Vertex&a,const Vertex&b,const Vertex&c,const Mat&m)override{
        faces.push_back({(a.p+b.p+c.p)/3.f,m.tag});
    }
};
inline void articulate(Gate& s){
    if(s.shot!=PARISH||s.s>144.75f)return;
    using namespace animals::driftwood;
    Stroke pose=caridean(s.s);
    if(!s.visible(pose.p,pose.L*1.36f))return;
    Grade grade=Caridea(s,pose).g;
    float phase=.5f*s.lens.shutter;
    Sweep r(s,grade,s.s-phase),q(s,grade,s.s+phase);
    if(q.faces.size()!=r.faces.size())return;
    float scale=1.f/(q.s-r.s);
    s.facets.reserve(q.faces.size());
    for(size_t j=0;j<q.faces.size();j++){
        if(q.faces[j].tag!=r.faces[j].tag){s.facets.clear();return;}
        V a=r.faces[j].p,b=q.faces[j].p;
        s.facets.push_back({(a+b)*.5f,(b-a)*scale,q.faces[j].tag});
    }
}
}
