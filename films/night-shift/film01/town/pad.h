#pragma once
#include "town.h"
namespace houses {
struct Footing{ V p,U,D;float width,length; };
inline vector<Footing> plots;
inline vector<int> index[1024];
inline void reset(){ plots.clear();for(auto &i:index)i.clear(); }
inline void add(V p,V U,V D,float halfWidth,float halfLength){
    int i=int(plots.size());
    plots.push_back({p,U,D,halfWidth,halfLength});
    int lower=max(0,int(p.z)-14+512),upper=min(1023,int(p.z)+15+512);
    for(int j=lower;j<=upper;j++)index[j].push_back(i);
}
inline float platform(float x,float z,float current,float*shade=nullptr){
    int b=clamp(int(z)+512,0,1023);float target=current,mixf=0;
    if(shade)*shade=1;
    for(int i:index[b]){
        const Footing &a=plots[i];
        V q=V(x,0,z)-a.p;
        if(abs(q.x)>13.2f)continue;
        float u=abs(dot(a.U,q))-a.width;
        float v=abs(dot(a.D,q))-a.length;
        float d=max(u,v);
        if(d>3.4f)continue;
        if(shade){
            *shade=min(*shade,.434f+.566f*ss(-.91f,2.638f,d));
        }else{
            float f=ss(wide?2.731f:1.653f,wide?-.65f:-.229f,d);
            if(f>mixf){target=a.p.y-.219f;mixf=f;}
        }
    }
    return mix(current,target,mixf);
}
inline float plotEarth(float x,float z){
    float height=ground(x,z);
    if(abs(x-rzroad(z))<4.47f)return height;
    return platform(x,z,height);
}
}
