#pragma once
#include "sun.h"
namespace water::pool {
// Face the columns towards the sun. Above the pool they hold the rolls
// of spray, below it they hold entrained air. Transport light from the
// top down through the measured cross sections. A narrow spread with
// depth approximates the angular extent of the source and its dispersion.
struct Airlight {
    static constexpr int nx=139,nz=112,ny=117,plane=nx*nz;
    static constexpr float pitch=.043f,inverse=1.f/pitch;
    static constexpr V origin{-9.51f,0,-2.73f};
    bool active=false,outside=false;
    int highest=0;
    V beam;
    float scale=1.f;
    std::vector<float> field;
    void start(const Cue&c,float age){
        outside=(c.shot==TWO||c.shot==SWAN||c.shot==PIKE)&&age>.001f&&age<1.19f;
        active=outside||c.shot==FOAM||c.shot==DEEP;
        highest=0;
        beam=outside?sunlight/sunlight.y:plumb;
        scale=outside?.362f:c.shot==DEEP?.547f:1.f;
        if(active)field.assign(plane*ny,0.f);
    }
    inline V chart(V p)const{
        V q=(p-origin-beam*p.y)*inverse;
        q.y=(outside?p.y:-p.y)*inverse;
        return q;
    }
    inline void emit(V p,float radius,float energy){
        V q=chart(p);
        if(q.x<0||q.x>=nx-1||q.y<0||q.y>=ny-1||q.z<0||q.z>=nz-1)return;
        int i=int(q.x),j=int(q.z),k=int(q.y);
        highest=std::max(k+1,highest);
        float u=q.x-i,v=q.z-j,w=q.y-k;
        float tau=.5f*turn*energy*scale*sqr(radius*inverse);
        float*m=field.data()+k*plane+i+nx*j;
        auto spread=[&](int off,float f){
            float s=tau*f*(1.f-v),t=tau*f*v;
            m[off]+=(1-u)*s;m[off+1]+=u*s;
            m[off+nx]+=(1-u)*t;m[off+nx+1]+=u*t;
        };
        spread(0,1.f-w);spread(plane,w);
    }
    void send(){
        if(!active)return;
        int stride=outside?-plane:plane;
        int start=outside?highest:0,count=outside?highest:ny-1;
        float fan=outside?.0262f:.04675f;
        for(int h=0;h<count;h++){
            auto *prev=field.data()+start*plane+h*stride;
            auto *row=prev+stride;
            for(int j=1;j<nz-1;j++){
                for(int i=j*nx+1;i<(j+1)*nx-1;i++){
                    float c=prev[i-1]+prev[i+1]+prev[i-nx]+prev[i+nx];
                    row[i]+=(1.f-4.f*fan)*prev[i]+fan*c;
                }
            }
        }
    }
    inline float tau(V p)const{
        if(!active)return 0.f;
        V q=chart(p);
        if(q.x<0||q.x>=nx-1||q.y<0||q.z<0||q.z>=nz-1)return 0.f;
        q.y=std::min(q.y,float(ny)-1.003f);
        int i=int(q.x),j=int(q.z),k=int(q.y);
        float u=q.x-i,v=q.z-j,w=q.y-k;
        auto*m=field.data()+k*plane+i+nx*j;
        auto slice=[&](int off){
            return lerp(lerp(m[off],m[off+1],u),lerp(m[off+nx],m[off+nx+1],u),v);
        };
        float rim=std::min(std::min(q.x,nx-1.f-q.x),std::min(q.z,nz-1.f-q.z));
        return lerp(slice(0),slice(plane),w)*ramp(.0f,4.287f,rim);
    }
    inline float transmission(V p)const{
        float x=tau(p);
        return x<=.00001f?1.f:expf(-.686f*x);
    }
    inline float shade(V p)const{
        if(!active)return 1.f;
        if(outside&&p.y<0.f)p-=plumb*p.y;
        return .469f+.531f*transmission(p);
    }
};
}
