#pragma once
#include "runup.h"
namespace littoral {
// A shoaling crest faster than the underlying return flow. At the cut the
// near edge and wrinkled face of the spent crest exactly equal the initial
// section of the shallow-water calculation.
struct Swash {
    float s=14,w=0,offset=0,slide=0,breakup=0,approach=1,wake=0;
    V C,d,l;
    bool wide=false;
    void clock(float sec){
        s=sec;wide=s<14.f;
        float dt=max(0.f,14.f-s);
        offset=(7.31f+1.09f*dt)*dt;
        slide=dt*2.194f;
        approach=ss(11.13f,12.14f,s);
        breakup=gaussian((s-12.49f)/.604f);
        float t=s-16.24f;
        // An oblique reflected arm of the breaker sweeps behind the first
        // run and dissipates in the cavity ahead of the moving triton.
        d=un(V(-7.348f,0,-9.552f));l=cross(d,Y);
        C=V(14.69f-7.348f*t,0,10.02f-9.552f*t)+2.64f*d+1.37f*l;
        wake=gaussian((s-16.256f)/.18f);
        w=ss(14.48f,15.49f,s)*ss(17.07f,16.03f,s);
    }
    float seam(float x,float z)const{
        float beyond=max(ss(15.31f,25.4f,z-offset),ss(16.f,20.f,-x));
        if(wide){
            float shift=ss(.0f,.62f,offset);
            float extent=ss(offset+3.67f,offset+8.97f,z);
            float toe=mix(1.f,extent,shift);
            return 1.f-(1-beyond)*approach*toe;
        }
        return max(beyond,ss(18.7f,20.f,s)*ss(3.45f,9.7f,z));
    }
    Film film(float x,float z)const{
        if(wide){
            auto q=water(x+slide,z-offset);
            float d=z-offset-14.46f-.179f*(x+slide-9);
            float crest=breakup*gaussian((d+.14f)/4.7f);
            q.h+=.022f*offset+1.21f*crest;
            q.f=sat(q.f+.394f*crest);
            return q;
        }
        auto q=water(x,z);
        if(q.h<.17f&&q.h>.0001f){
            float f=ss(.17f,.032f,q.h);
            float p=(noise(2.54f*x+.84f*z,2.28f*z,112)-.5f)*.061f;
            p+=(noise(8.63f*x,8.89f*z,74)-.5f)*.023f;
            q.h=max(.0f,q.h+p*f*ss(.001f,.024f,q.h));
        }
        return q;
    }
    Film phase(float x,float z)const{
        return wide?Film{x+slide,z-offset,x+slide,z-offset}:water.drift(x,z);
    }
    // Evaluate on both the pressure footprint and the projected fluid mesh.
    // The stored terms are height, wetted fraction, cross-shore phase, curl.
    Film roller(float x,float z)const{
        if(w<.00001f)return {};
        float dx=x-C.x,dz=z-C.z;
        if(abs(dx)>15.88f||abs(dz)>15.73f)return {};
        float a=dx*d.x+dz*d.z,b=dx*l.x+dz*l.z;
        float fold=noise(b*.581f,.721f*a+.487f*s,393);
        float v=a+.027f*sq(b)-.253f*b+.53f*(fold-.5f);
        if(abs(v)>7.56f||abs(b)>12.63f)return {};
        float broken=noise(a*.763f+.184f*b,b*.87f+.177f*s,821);
        float coarse=noise(a*2.52f+.48f*b+fold,b*1.79f+.384f*s,444);
        float band=gaussian((b-.64f)*.161f)*ss(12.61f,7.73f,abs(b));
        float width=v>.0f?1.22f+.44f*broken:2.47f+.73f*fold;
        float top=gaussian(v/width);
        float roll=.74f+.296f*broken+.149f*coarse+.15f*fold;
        float head=w*band*roll*top;
        float cap=gaussian((v+.199f)/.67f);
        float peak=head*(1.743f+.233f*cap*broken);
        // The counterflow to the first heel catches and steepens just the
        // oncoming face. Past the shoulder the thin wake rapidly clears.
        peak+=wake*head*(.348f+.157f*broken+.14f*cap);
        float tail=.428f*w*band*gaussian((v-1.32f)/1.11f);
        return {peak+tail,head,v,w*band*cap};
    }
};
inline Swash front;
}
