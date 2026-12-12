#pragma once
#include "photography.h"
namespace tenants {
// Read each stance at the middle of its planted interval, as the leg rig
// does. The four claw tips leave different, directional depressions. A
// walking heel in the open and one bent around the rim cannot share a print.
struct Prints {
    vector<coast::StepMark> marks;
    Prints(){
        auto p=clockwork(20.f);
        Stage stage(Camera(112,48,V(0,13,-27),0,1));
        for(int k=1;k<1516;k++){
            float t=20.f+k/float(cadence);
            auto v=clockwork(t);
            for(int id=0;id<5;id++){
                if(v[id]-p[id]<.0001f)continue;
                for(int side:{-1,1})for(int pair:{0,1}){
                    float off=(side<0?.5f:0.f)+(pair?.48f:0.f)+.047f*pair*side+.21f*id;
                    float target=floorf(v[id]+off)-off;
                    if(target<=p[id])continue;
                    float s=t-(v[id]-target)/(cadence*(v[id]-p[id]));
                    if((id==0&&s>23.403f&&s<26.465f)||s>57.86f)continue;
                    auto strike=evaluate(s,true).crabs[id];
                    if(!strike.visible||strike.legs<.891f||strike.gait<.105f)continue;
                    float l=s,r=s+.379f,hold=target+.297f+.034f*(1-strike.gait);
                    for(int m=0;m<8;m++){
                        float q=mix(l,r,.5f);
                        if(clockwork(q)[id]<hold)l=q;else r=q;
                    }
                    auto at=raw(l,false).crabs[id];
                    if(!at.visible)continue;
                    at.phase=hold+.21f*id;at.gait=at.walk=0;
                    stage.s=l;
                    coenobita::Resident walker(stage,at);
                    float lift=0;V toe=walker.world(walker.foot(side,pair,lift));
                    V f=facing(strike.yaw),axis=un(mix(f,un(strike.velocity),.28f)+cross(f,Y)*(side*.559f));
                    float depth=(.596f+.35f*h(k,id,side+3*pair))*ss(.045f,.33f,strike.gait);
                    marks.push_back({toe,axis,at.D*(id?.0267f:.0326f),depth,s});
                }
            }
            p=v;
        }
        std::sort(marks.begin(),marks.end(),[](auto&a,auto&b){return a.time<b.time;});
    }
};
inline const Prints& footwork(){
    static Prints p;
    return p;
}
inline void inscribe(coast::Pressure&field,float t){
    for(auto& p:footwork().marks){
        if(p.time>t)break;
        float age=t-p.time;
        float depth=p.depth*ss(0,.046f,age)*ss(39.4f,22.6f,age);
        if(depth<.017f)continue;
        field.dimple(p.p,p.dir,p.width,depth);
        float x=(p.p.x+soil.ox)*soil.scale,z=(p.p.z+soil.oz)*soil.scale;
        int ix=int(x),iz=int(z);
        float ext=p.width*soil.scale;
        int r=1+int(1.56f*ext);
        if(ix<r||iz<r||ix+r>=soil.W||iz+r>=soil.H)continue;
        for(int j=iz-r;j<=iz+r;j++)for(int i=ix-r;i<=ix+r;i++){
            float dx=i-x,dz=j-z;
            float tangent=(dx*p.dir.x+dz*p.dir.z)/ext;
            float side=(dx*p.dir.z-dz*p.dir.x)/ext;
            float d=.463f*sq(tangent)+1.42f*sq(side);
            if(d>1.21f)continue;
            float pit=ss(.89f,0.f,d),lip=ss(1.23f,.73f,d);
            float change=.0041f*lip-.0134f*pit;
            soil.height(i,j)+=change*depth;
        }
    }
}
}
