#pragma once
#include "../suspension.h"
namespace blue {
// A thin load of organic particles betrays the current. Parcels closest
// to a wing are carried briefly down before rolling away into the wake.
// Once detached they continue independently in the fixed water column.
struct Traces:Aperture {
    const Light& light;
    Traces(Frame& f,const Stage& g,const Light& l):Aperture(f,g),light(l){}
    void fall()const{
        if(g.shot!=WEIGHT)return;
        float time=g.s-begins[WEIGHT];
        constexpr int half=21;
        struct Station {V p,chord,span,n;};
        vector<Station> history;
        // Sample the foil along the curved sweep, including a preroll that
        // spans the first few puffs already present when the scene opens.
        constexpr int framesK=43;
        float offset=floorf(time*9.f)-framesK+2;
        history.reserve(framesK*half*2);
        for(int k=0;k<framesK;k++){
            float age=(offset+k)/9;
            auto p=drifter(WEIGHT,age*24/(frames[WEIGHT]-1),age+begins[WEIGHT]);
            for(int side:{-1,1})for(int i=0;i<half;i++){
                float u=.028f+.951f*i/(half-1);
                V root=p.fin(side,u,.98f);
                V chord=un(root-p.fin(side,u,.14f));
                V span=un(p.fin(side,u+.0087f,.533f)-p.fin(side,u-.0087f,.533f));
                V normal=un(cross(span,chord));
                history.push_back({root,chord,span,normal});
            }
        }
        auto place=[&](float tau,int side,float u){
            float y=clip(9*tau-offset,0,framesK-1.001f);
            float x=clip(u,0,1)*(half-1.001f);
            int i=int(x),j=int(y),k=i+(j*2+side)*half;
            auto sample=[&](int k){
                float v=x-i;
                auto& a=history[k];auto& b=history[k+1];
                return Station{mix(a.p,b.p,v),mix(a.chord,b.chord,v),mix(a.span,b.span,v),mix(a.n,b.n,v)};
            };
            auto a=sample(k),b=sample(k+2*half);
            return Station{mix(a.p,b.p,y-j),mix(a.chord,b.chord,y-j),mix(a.span,b.span,y-j),mix(a.n,b.n,y-j)};
        };
        for(int i=0;i<9076;i++){
            U seed=mixhash(71827U+U(i)*433871U);
            RNG r(seed);
            float birth=r(-4.713f,10.34f),age=time-birth;
            if(age<=.001f||age>4.43f)continue;
            float f=r(),v=r(),z=r(),k=r(),id=r(),size=r(),phase=TAU*r();
            int side=r.i(2);
            float u=f<.37f?.938f+.052f*v:.137f+.854f*v;
            Station q=place(birth,side,u);
            float brush=.038f+.16f*k*k+.098f*age;
            float twist=phase+age*(2.47f+1.317f*z);
            V spiral=(q.chord*cosf(twist)+q.n*sinf(twist))*brush;
            V d=V(.019f+.121f*k,-.132f-.094f*z,.053f+.16f*(v-.5f));
            V p=q.p+q.span*((id-.46f)*(.114f+.279f*age))+q.chord*(.112f+.129f*age)+spiral;
            p+=d*age-Y*(.31f*(1-expf(-1.91f*age)));
            V pt=c.project(p);
            if(pt.z<.874f||pt.x< -4||pt.y< -4||pt.x>=g.w+4||pt.y>=g.h+4)continue;
            float r0=(.0021f+.0073f*sq(size))*c.F/pt.z;
            V trans=light.illumination(p)*exp3(-light.extinction*len(p-c.p));
            float sun=light.energy(p)*(.079f+.921f*light.shadow.visibility(p));
            float shimmer=q8(q4(cosf(phase+age*1.282f)));
            float contrast=.19f+.881f*id+3.91f*shimmer;
            V dye=V(.401f,.829f,.907f)*trans*((.17f+sun*1.471f)*contrast);
            float amount=ss(.0f,.146f,age)*ss(4.41f,1.489f,age)*(.517f+.27f*k);
            V tangent=(q.n*cosf(twist)-q.chord*sinf(twist))*brush;
            V velocity=d+q.chord*.123f+tangent*(2.47f+1.317f*z)-Y*(.591f*expf(-1.91f*age));
            fleck(pt,drift.velocity(p,velocity),r0,0,dye,amount,.637f);
        }
    }
};
}
