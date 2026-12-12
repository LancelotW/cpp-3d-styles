#pragma once
#include "homes.h"
#include <bit>

namespace tenants {
inline void attach(CrabPose&c,const ShellPose&s){
    c.aperture=s;c.attachment=s.p;c.axis=s.f();c.home=s.id;
}
inline void hands(CrabPose&c,V big,V small,float b,float l){
    c.majorTarget=c.tipBig=big;
    c.smallTarget=c.tipSmall=small;
    c.majorWeight=c.bigWeight=c.claw=sat(b);
    c.smallWeight=sat(l);c.reach=max(c.bigWeight,c.smallWeight);
}
inline void little(Blocking& b,float t,bool fast){
    auto& cap=b.shells[0];
    auto& c=b.crabs[0];
    auto& target=b.shells[5];
    auto a=cue::worn(0,0,t,false);
    auto q=arrivals(0,t);
    float f=ss(31.59f,32.19f,t);
    a.center=mix(a.center,q.c,f);
    a.center.z-=.548f*pulse(t,29.49f,30.243f,31.45f,32.36f);
    a.yaw=angle(a.yaw,q.yaw,f);
    float motion=speedAt(q,0);
    float scare=pulse(t,30.29f,30.487f,31.158f,31.806f);
    float hover=pulse(t,20.11f,20.675f,56.557f,57.72f);
    float dance=phase(0,t);
    float recoil=pulse(t,55.779f,56.012f,56.188f,56.501f);
    float tilt=(-.984f+.041f*motion*sinf(dance)+.046f*recoil);
    a.pitch=mix(a.pitch,tilt,hover*(1-scare));
    a.roll=mix(a.roll,-.118f+.071f*motion*cosf(dance+.3f)-.121f*recoil,hover);
    cap=make(0,a.center,a.yaw,a.pitch,a.roll);
    cap.visible=true;cap.owner=0;cap.wet=.243f;
    float lift=mix(.004f+.026f*motion*(1+sinf(dance)), -burrow(0),scare)-.018f*(1-motion);
    cap=seat(cap,lift,fast);
    if(t<20.676f){
        auto original=cue::object(0,cue::worn(0,0,t,false),t,fast);
        cap.p=mix(original.p,cap.p,hover);
    }
    shelter(cap,target,t,fast);
    c.id=0;c.D=c.scale=body[0];c.visible=true;
    attach(c,cap);c.yaw=cap.yaw;
    float look=pulse(t,22.31f,22.91f,23.61f,24.23f);
    c.yaw+=.429f*look;
    c.p=bed(cap.p+facing(c.yaw)*(c.D*(.10f+.026f*look)));
    c.aim=c.p+facing(c.yaw)*2.f;
    if(t>22.35f&&t<27.07f){
        float walk=pulse(t,23.493f,24.201f,25.933f,26.379f);
        c.p.y+=max(0.f,c.attachment.y-.32f*c.D-c.p.y)*walk;
        float tap=pulse(t,22.961f,23.287f,23.327f,23.554f);
        float pull=pulse(t,23.336f,23.585f,23.92f,24.344f);
        V retract=c.p+(c.f()*.279f-Y*.018f-c.r()*.089f)*c.D+Y*(.34f*c.D);
        hands(c,tool(target,0,true,t),mix(tool(target,0,false,t),retract,pull),
              .724f*tap,max(tap,pull*.889f));
        c.aim=target.p;
    }
    cue::expression(c,t);
    if(t>=31.151f&&t<31.87f)c.eyes*=ss(31.347f,31.732f,t);
    if(t>38.f){
        float see=pulse(t,38.511f,38.727f,38.893f,39.585f);
        c.feelers*=1-.424f*see;
        float back=pulse(t,55.927f,56.121f,56.249f,56.687f);
        c.eyes*=1-.214f*back;
        c.feelers*=1-.481f*pulse(t,55.541f,55.743f,56.25f,56.671f);
        c.feelers*=1-.273f*pulse(t,51.691f,52.027f,52.677f,53.026f);
        c.aim=b.shells[1].p;
    }
}
inline float inspectGrip(int i,float t){
    if(i==4)return max(pulse(t,31.816f,32.341f,33.113f,33.757f),ss(40.286f,41.096f,t));
    if(i==3)return max(pulse(t,46.648f,47.102f,47.428f,47.717f),ss(47.497f,47.786f,t));
    if(i==2)return max(pulse(t,50.597f,50.958f,51.151f,51.369f),ss(51.139f,51.437f,t));
    return ss(53.728f,54.086f,t);
}
inline float greatGrip(int i,float t){
    if(i==4)return max(pulse(t,32.087f,32.691f,33.052f,33.48f),ss(41.028f,41.477f,t));
    if(i==3)return max(pulse(t,47.516f,47.754f,48.114f,48.312f),ss(48.09f,48.35f,t));
    if(i==2)return max(pulse(t,51.012f,51.22f,51.476f,51.783f),ss(51.573f,51.846f,t));
    return ss(53.973f,54.243f,t);
}
inline void animal(Blocking& b,int i,float t){
    auto& c=b.crabs[i];
    const auto& a=b.shells[i];const auto& q=b.shells[i+1];
    c.id=i;c.D=c.scale=body[i];c.visible=a.visible;
    float d=c.D;
    float h=join(i,t),exchange=ss(release(i),grasp(i),t);
    constexpr float begin[]={0,.041f,.088f,.022f,.074f};
    constexpr float arrive[]={0,.873f,.921f,.955f,.919f};
    float move=ss(begin[i],arrive[i],h);
    float approach=examine(i,t);
    float draw=testLip(i+1,t);
    c.home=t<release(i)?i:t<grasp(i)?-1:i+1;
    c.twist=sinearch(ss(.075f,.94f,h));
    c.aperture.p=mix(a.p,q.p,exchange);
    c.aperture.yaw=angle(a.yaw,q.yaw,exchange);
    c.aperture.pitch=mix(a.pitch,q.pitch,exchange);
    c.aperture.roll=mix(a.roll,q.roll,exchange);
    V arc=V(.009f,-.079f,-.183f)+mix(a.f(),q.f(),exchange)*.085f;
    c.aperture.p+=arc*(d*sinearch(exchange));
    c.attachment=c.aperture.p;c.axis=c.aperture.f();
    // Turn the ceiling-side claw first, then the shield, and let the
    // abdomen go only when the outside foot has planted next to the lip.
    V small=tool(q,i,false,t),large=tool(q,i,true,t);
    V target=mix(large,small,.50f);
    V expected=target;
    if(i<4&&approach>0.f&&t<thud[i+1]+.118f)
        expected=mix(aim(tested(i+1,t),i,t),target,ss(thud[i+1]-.157f,thud[i+1]+.118f,t));
    float face=bearing(expected-a.p);
    float head=angle(a.yaw,face,approach*.929f);
    constexpr float turn[]={0,.801f,.931f,.878f,.978f};
    float swivel=ss(i==3?.072f:.027f,turn[i],h);
    c.yaw=angle(head,q.yaw,swivel);
    V left=flat(a.p)+facing(a.yaw)*(d*.217f);
    left+=facing(head)*(.029f*d*approach);
    constexpr float tuck[]={0,.153f,.174f,.133f,.144f};
    constexpr float duck[]={0,.242f,.279f,.351f,.323f};
    float shelter=pulse(t,grasp(i)-.054f,finish[i]+.053f,finish[i]+.106f,finish[i]+duck[i]);
    float retreat=mix(.211f,tuck[i],ss(.62f,1.f,h))-.071f*shelter;
    V right=flat(q.p)+facing(q.yaw)*(d*retreat);
    constexpr float step[]={0,.241f,.176f,.262f,.187f};
    float sweep=pulse(t,start[i]+.092f,grasp(i),finish[i]+.032f,finish[i]+.309f);
    c.p=mix(left,right,move)-Z*(d*(step[i]*c.twist+.043f*sweep));
    c.p.y=ground(c.p.x,c.p.z)+d*.036f*c.twist;
    c.roll=c.twist*(i%2?.126f:-.151f);
    c.pitch=-.082f*c.twist;
    c.aim=mix(target,c.p+facing(c.yaw)*d*.64f+Y*.33f*d,ss(.22f,.68f,h));
    float releaseGrip=ss(.258f,.051f,h);
    hands(c,large,small,greatGrip(i,t)*releaseGrip,inspectGrip(i,t)*ss(.367f,.103f,h));
    c.feelers=1-.387f*approach*ss(.02f,.18f,c.reach)
         -.41f*pulse(t,start[i]-.06f,start[i]+.15f,grasp(i),finish[i]+.084f);
    c.eyes=1-.217f*pulse(t,start[i]+.013f,start[i]+.167f,grasp(i),finish[i]);
    c.emerge=1-(i==3?.227f:.282f)*shelter;
    c.eyes-=.171f*shelter;c.feelers-=.291f*shelter;
    c.feelers-=.231f*pulse(t,grasp(i),finish[i]+.06f,finish[i]+.354f,finish[i]+.64f);
    if(i==4)c.feelers-=.253f*pulse(t,31.606f,31.784f,33.903f,34.11f);
    if(i==3)c.feelers-=.291f*pulse(t,46.419f,46.636f,46.824f,47.12f);
    if(i==1)c.feelers-=.238f*pulse(t,53.382f,53.537f,53.751f,53.984f);
    c.extension=c.emerge;c.withdrawal=1-c.extension;
    if(i==1&&t>38.31f&&t<39.3f){
        // Tentative little claw, taken straight back when the queue
        // doesn't move after all.
        float f=pulse(t,38.508f,38.718f,38.731f,38.917f);
        V p=c.p+(c.f()*.54f-c.r()*.13f+Y*.177f)*d;
        hands(c,large,p,0,.82f*f);
        c.feelers-=f*.37f;
    }
    if(i==3&&t>37.13f&&t<37.933f){
        float f=pulse(t,37.315f,37.482f,37.68f,37.914f);
        V point=c.p+(facing(c.yaw)*.382f+c.r()*.094f)*d;
        point.y=ground(point.x,point.z)+d*.033f;
        hands(c,point,small,.721f*f,0);
    }
}
inline Blocking raw(float t,bool fast){
    if(t<20.f||t>=57.88f){
        auto b=cue::core(t,fast);
        if(t>=19.5f&&t<20)b.shells[5]=honey::rest();
        return b;
    }
    Blocking b;
    for(int j=5;j>0;--j)b.shells[j]=house(j,t,fast);
    little(b,t,fast);
    for(int i=1;i<=4;i++)animal(b,i,t);
    // Return the cream house, the cap and all distant walkers to the
    // match positions of the existing close study in FITS.
    if(t>=56.87f) {
        auto orig=cue::core(t,fast);
        for(int j=0;j<=5;j++){
            float k=j<=1?ss(56.98f,57.668f,t):ss(56.89f,57.85f,t);
            auto& a=b.shells[j];auto& d=orig.shells[j];
            a=arc(a,d,k,pivot(j));a.wet=mix(a.wet,d.wet,k);
        }
        for(int i=0;i<5;i++){
            auto& c=b.crabs[i];auto& d=orig.crabs[i];
            float u=i?ss(56.89f,57.85f,t):ss(56.98f,57.668f,t);
            c.p=mix(c.p,d.p,u);c.yaw=angle(c.yaw,d.yaw,u);
            c.aim=mix(c.aim,d.aim,u);
            if(c.home>=0)attach(c,b.shells[c.home]);
        }
    }
    return b;
}
using Feet=array<float,5>;
constexpr int cadence=40;
inline Feet clockwork(float t){
    constexpr int N=39*cadence;
    struct Chart{
        Feet step[N+1]{};
        Chart(){
            auto p=raw(20.f,true);step[0]=cue::gaitTable(20.f);
            for(int k=1;k<=N;k++){
                auto q=raw(20.f+k/float(cadence),true);
                for(int j=0;j<5;j++){
                    auto&a=p.crabs[j];auto&b=q.crabs[j];
                    float turn=abs(cue::yawDelta(b.yaw,a.yaw));
                    float travel=len(flat(a.p-b.p))/b.D;
                    float stroke=(travel+(.135f-.061f*b.twist)*turn)/(.252f+.011f*sinf(3.24f*j));
                    step[k][j]=step[k-1][j]+min(7.86f/cadence,stroke);
                }
                p=q;
            }
            // A claw over the lip is a climbing hold, not a succession
            // of sand contacts. Keep one bracing turn inside the chamber.
            constexpr int begin=158,stop=248,last=1515;
            float from=step[begin][0],to=step[stop][0];
            for(int k=N;k>begin;k--){
                float brace=sat((step[k][0]-from)/max(.001f,to-from));
                step[k][0]-=6.f*brace;
            }
            // Match the cycle of the cut on a planted foot. Adjust stride
            // length over the real walking distance, including the turns,
            // so neither the settled hero nor a waiting crab shuffles.
            auto target=cue::gaitTable(20.f+last/float(cadence));
            for(int i=0;i<5;i++){
                int first=i?21*cadence:32*cadence;
                float q=step[first][i],r=step[last][i];
                float factor=(target[i]-q)/max(.001f,r-q);
                for(int k=first;k<=last;k++)step[k][i]=q+(step[k][i]-q)*factor;
                for(int k=last+1;k<=N;k++)step[k][i]=cue::gaitTable(20.f+k/float(cadence))[i];
            }
        }
    };
    static const Chart record{};
    float n=clip((t-20)*cadence,0.f,N-.001f);int slot=int(n);
    Feet q;for(int i=0;i<5;i++)q[i]=mix(record.step[slot][i],record.step[slot+1][i],fr(n));
    return q;
}
inline Blocking evaluate(float t,bool fast=false){
    if(t<20.f||t>=57.88f){
        if(!fast){
            auto b=originalBlock(t);
            if(t>=19.5f&&t<20)b.shells[5]=honey::rest();
            return b;
        }
        auto b=raw(t,true);
        auto feet=cue::gaitTable(t);
        for(int i=0;i<5;i++)b.crabs[i].phase=feet[i]+.21f*i;
        return b;
    }
    auto b=raw(t,fast);
    constexpr float dt=1.f/115.f;
    auto a=raw(t-dt,true),d=raw(t+dt,true);
    auto feet=clockwork(t);
    for(int i=0;i<5;i++){
        auto& c=b.crabs[i];
        c.velocity=flat(d.crabs[i].p-a.crabs[i].p)/(2*dt);
        float angular=abs(cue::yawDelta(d.crabs[i].yaw,a.crabs[i].yaw))/(2*dt);
        c.gait=c.walk=ss(.039f,.62f,len(c.velocity)/c.D+.158f*angular)*c.legs;
        c.phase=feet[i]+.21f*i;
    }
    return b;
}
} // namespace tenants
inline Blocking block(float t){
    struct Saved{float t=-8;Blocking b;};
    static Saved memo[2048];
    auto& slot=memo[mixhash(std::bit_cast<U>(t))%2048];
    if(slot.t!=t){slot.t=t;slot.b=tenants::evaluate(t);}
    return slot.b;
}
