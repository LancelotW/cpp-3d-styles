#pragma once
#include "maker.h"

namespace milo {
// A meniscus has a dark side where it refracts the warm skin, a small
// bright reflection of the sky and a hook of light under the heavy end.
// The camera sets the reflection, the drawing beneath it moves with skin.
struct DampSpot {V o,h,v,n;C tone;};
struct Moisture {
    const Bench& g;
    V camera;
    void place(const DampSpot&e,float radius,float pull,float skew,float clarity=1.f,bool hero=false)const{
        if(radius<.000175f)return;
        float t=std::clamp(skew,-.86f,.86f);
        V dx=safe(e.h-e.v*t),dy=safe(e.v+e.h*t);
        float h=radius*pull,high=radius*(.399f+.184f*clarity);
        float lift=hero?.00017f:.000107f;
        V o=e.o+e.n*lift;
        auto drop=[&](float u,float v){
            float theta=u*tau,cs=cosf(theta),sn=sinf(theta);
            float a=v*pi*.523f,edge=cosf(a);
            float x=radius*cs*edge*(1.f-.161f*sn);
            float y=h*sn*edge*(1+.081f*sn);
            float z=high*sinf(a)*(1-.217f*sn);
            return o+dx*x+dy*y+e.n*z;
        };
        C dark=mix(e.tone,C{114,85,69},.701f*clarity);
        C light=mix(e.tone,C{244,223,184},.713f*clarity);
        g.grid(hero?g.n(31,14):g.n(10,6),hero?g.n(11,7):g.n(5,3),drop,
          [&](float u,float v,int i,int j){
            float sn=sinf(u*tau),cs=cosf(u*tau);
            C dye=mix(light,dark,sat(.52f+.46f*sn+.161f*cs));
            dye=mix(dye,e.tone,.53f*v+.27f*(1-clarity));
            dye=mix(dye,C{192,221,224},clarity*.243f*gauss(sn,.46f,.63f)*gauss(v,.45f,.39f));
            return M{dye,WETSKIN};
        },.015f,true);
        if(hero||radius>.000707f){
            float s=hero?.302f:.274f;
            V lamp=safe(V{-.31f,.83f,-.57f}+safe(camera-o));
            float u=atan2f(dot(lamp,dy),dot(lamp,dx))/tau;
            V d=drop(u,.46f)+e.n*.000039f;
            C white=mix(C{192,164,123},C{245,241,209},clarity);
            g.bead(d,dx,dy,{radius*s,radius*s*.738f,radius*.061f},
                    M(white,hero?stage::LIGHT:IVORY),hero?11:7,hero?6:4);
            if(hero){
                g.filament([&](float x){return drop(u-.054f+.117f*x,.39f+.11f*x)+e.n*.000047f;},
                     radius*.087f,radius*.029f,M(227,237,222,stage::LIGHT),13);
                g.filament([&](float x){return drop(.598f+.215f*x,.16f)+e.n*.000036f;},
                     radius*.068f,radius*.023f,M(247,220,178,IVORY),17);
            }
        }
    }
    template<class Patch>void on(Patch patch,float a,float t,float r,float pull,float lean,
                         V exterior,C colour,float power=.78f,bool large=false)const{
        if(r<.00017f)return;
        V o=patch(a,t);
        V u=safe(patch(a+.009f,t)-patch(a-.009f,t));
        V v=project(patch(a,t+.004f)-patch(a,t-.004f),u);
        V n=safe(cross(u,v));
        if(dot(n,exterior)<0)n=-n;
        place({o,u,v,n,colour},r,pull,lean,power,large);
    }
};
} // namespace milo
