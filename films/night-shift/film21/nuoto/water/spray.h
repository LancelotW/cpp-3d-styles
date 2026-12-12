#pragma once
#include "curtain.h"
namespace water::pool {
// Both exhibition entries use the same breakup and optical model as
// the final jump. The four impulses are timed to the hands and heels.
inline void Spout::single(Beads& b,const Entry& e,const Daylight& day){
    solo=true;t=e.age;dad=e.who;
    if(t<=.001f||t>1.177f)return;
    Roil bed{b,day,e.impact,&e};
    if(t<.819f)b.sheets.begin(b.c);
    for(int i=0;i<4;i++){
        part=i;pulse=recital[i];
        if(dad){
            pulse.at*=.96f;pulse.radius*=.94f;
            pulse.up*=.934f;pulse.out*=.932f;
        }
        if(t<=pulse.at-.008f)continue;
        salt=.114f+i*1.711f+dad*2.339f;
        centre=e.place+X*(i==0?0.f:i==1?-.007f:i==2?.005f:.029f);
        float density=std::clamp(b.c.w/1491.f,.719f,1.174f);
        if(dad)density*=.687f;
        sides=int((i==1?217:153)*density);
        rows=int((i==3?31:23)*density);
        curtain(b.sheets);
        pearls(b,bed);unweave(b);
    }
    // Almost all of this first collar has vanished by the time the
    // narrow jet is thrown up by the ankles. It hugs the wet outline
    // of the shoulder while the rest of the arm goes through.
    if(t<.231f)for(int k=0;k<189;k++){
        Random rng{uint32_t(289831+24121*k+dad*17389)};
        float angle=turn*(k+rng())/189;
        float delay=rng(.007f,.063f),tau=t-delay;
        if(tau<=.0f)continue;
        V axis=around(angle);
        float width=.081f+.05f*ramp(.02f,.065f,delay);
        V p=e.place+V(axis.x*width,0.f,axis.z*width*1.344f);
        float speed=rng(.46f,1.196f);
        int count=int(rng(3.f,6.6f));
        for(int i=0;i<count;i++){
            float u=tau-rng(-.007f,.014f);
            float rise=speed+rng(-.22f,.217f);
            V thrust=axis*rng(.147f,.688f)+X*.12f;
            float size=rng(.00111f,.00581f);
            float tint=rng(.074f,.893f);
            float height=.008f+u*(rise-4.905f*u);
            float energy=window(u,.0f,.012f,.069f,.149f)*rng(.37f,.891f);
            if(energy<.001f)continue;
            fly(b,p+thrust*u+Y*height,thrust+Y*(rise-9.81f*u),size,energy,tint);
        }
    }
    for(int k=0;k<129;k++){
        Random rng{uint32_t(373147+91151*k+dad*7583177)};
        float born=rng(.009f,.169f),dt=t-born;
        if(dt<=.0f)continue;
        float angle=turn*(k+rng())/129.f+.137f*dt;
        V axis=around(angle),lateral=cross(axis,Y);
        float r=.101f+rng(.043f,.413f)*dt+.061f*rng.normal();
        float spread=(.021f+.039f*dt)*rng(.713f,1.514f);
        V base=e.place+axis*r+X*(.017f+.147f*t);
        float wet=window(dt,.0f,.036f,rng(.13f,.36f),rng(.51f,.97f));
        int n=int(rng(4.7f,13.6f));
        for(int j=0;j<n;j++){
            V q=base+spread*(axis*rng.normal()+lateral*rng.normal());
            float bead=.00118f+.0087f*sqr(rng());
            float energy=wet*rng(.461f,.911f);
            float hue=rng(.21f,.88f);
            bed.cell(q,bead,energy,hue,rng(.58f,.921f),rng.normal()*.33f);
        }
    }
}
} // namespace water::pool
