#pragma once
#include "light.h"
#include "drift.h"
namespace coast{
struct Grain{
    float tone,d,dx,dz,wide;
    int i,j;
};
inline Grain kernel(float x,float z,float freq,int seed){
    float a=x*freq,b=z*freq;
    int i=floorf(a),j=floorf(b);
    U w=mixhash(key(i,j,seed));
    float u=a-i-(.213f+.584f*((w>>20)&1023)/1023.f);
    float v=b-j-(.182f+.636f*((w>>10)&1023)/1023.f);
    float tone=(w&1023)/1023.f;
    float width=.556f+.648f*float((w>>7)&127)/127.f;
    float d=(sq(u+v*.16f)*1.23f+v*v*.94f)*width;
    return {tone,d,u,v,width,i,j};
}
inline float seaBed(V eye,V ray){
    float d=ray.y<-.00002f?-eye.y/ray.y:1e6f;
    if(d<.03f)return 0;
    float shore=eye.z+ray.z*d;
    if(shore>4&&ray.y+.022f*ray.z<-.000002f)d=-(eye.y+.022f*(eye.z-4))/(ray.y+.022f*ray.z);
    if(d>280||d<.034f)return 0;
    V p=eye+ray*d;
    if(p.z>34.5f||p.z< -188.f||abs(p.x)>185.f)return 0;
    if(d<109.f){
        float slope=ray.y+(p.z>4?.022f*ray.z:0);
        if(abs(slope)>.009f){
            d+=(ground(p.x,p.z)-p.y)/slope;
            p=eye+ray*d;
            d+=(ground(p.x,p.z)-p.y)*.656f/slope;
        }
    }
    return d;
}
struct StageFloor{
    Pressure pressure;
    V sand(V p,V view,float pixel,float s,const Illumination&light)const{
        float x=p.x,z=p.z;
        float wet=surfWet(p,s);
        V rut=pressure.read(x,z);
        wet=sat(wet+.51f*max(.0f,rut.z));
        float broad=noise(x*.683f,z*.423f,878);
        float drift=fb(x*2.81f+z*.627f,z*4.48f,479);
        float salt=noise(x*58.1f,z*65.1f,357);
        float scree=noise(x*126.7f,z*122.8f,179);
        // A sloping grain occupies very little sensor height right at the
        // grazing angle. Filter the finest facets over the ray footprint.
        float footprint=pixel*(.33f+.67f/max(.066f,abs(view.y)));
        float life=ss(.087f,.007f,footprint);
        Grain k=kernel(x+.148f*z,z-x*.289f,21.07f,142);
        Grain small=kernel(x*.72f-z*.69f,z*.72f+x*.69f,38.5f,372);
        float facet=ss(.262f,.039f,k.d)*life,chip=ss(.175f,.017f,small.d)*life;
        float hue=clip(.533f+.807f*(k.tone-.5f)*facet+.23f*(broad-.5f)+.582f*(drift-.54f),0,1);
        V clr=mix(rgb(172,132,95),rgb(246,231,197),hue);
        float belt=fb(x*.187f,z*.577f+noise(x*.492f,z*.234f,86)*.64f,142);
        float wash=ss(.18f,.74f,belt);
        float wrinkle=ss(.48f,.87f,noise(x*1.506f+z*.85f,z*4.07f+4*belt,43));
        clr*=mix(V(.73f,.718f,.69f),V(1.19f,1.176f,1.14f),wash);
        clr*=1+.173f*wrinkle-.676f*rut.z;
        float calcite=ss(.625f,.945f,k.tone)*facet,coal=ss(.038f,.013f,k.tone)*facet;
        clr=mix(clr,rgb(254,248,219),calcite);
        clr=mix(clr,rgb(81,64,44),coal);
        clr*=1+.247f*(drift-.5f)+.352f*(salt-.5f)*life+.193f*(scree-.5f)*life+.314f*(small.tone-.516f)*chip;
        clr*=mix(V(1),V(.521f,.546f,.561f),wet);
        float pit=1-.177f*ss(.216f,.349f,k.d)*life;
        float sx=1.69f*k.dx*facet+.93f*small.dx*chip+.21f*(drift-.51f)+.214f*(scree-.5f)*life;
        float sz=1.65f*k.dz*facet+1.01f*small.dz*chip+.172f*(salt-.5f)*life;
        V norm=un(V(sx*.81f+rut.x,1,sz*.81f+rut.y));
        M m(clr*pit,SAND,0,.719f-.216f*wet-.214f*calcite,wet*.81f);
        Texel tex{p,norm,view,m.c,x,z,pixel,s,m};
        V col=radiance(tex,light,wet);
        float sunValue=sat(dot(norm,un(view+sunlight)));
        float spark=ss(.9917f,.9997f,sunValue)*ss(.879f,.947f,k.tone)*life;
        if(spark>.001f)col+=V(1,.943f,.876f)*spark*(.81f+7*wet)*light.key.cast(p,Y)*surfShade(p,s);
        return col;
    }
};
}
