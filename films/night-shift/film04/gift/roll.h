#pragma once
#include "marks.h"
#include "trip.h"

namespace gift {
constexpr float rest=-(90.f-86.45f)*queuework::degree;
constexpr float deck=.395f*2.45f,bottom=.466f*2.45f,edge=.499f*2.45f;
constexpr float runout=-(bottom+deck+edge)-.128f;

// The half-turn has two different centres. First the rolled shoulder of
// the disc ploughs into the fine sand, then the torn hoop takes the weight.
// Just up to the high point the short screw lands bridge the two pivots.
inline float angleOf(float s){
    float first=pulse(s,grip,72.631f,72.69f,72.849f);
    float bounce=s>=scrape?.066f*sinf((s-scrape)*31.6f)*expf(-9.23f*(s-scrape)):0.f;
    float lift=.119f*pulse(s,second,73.991f,74.127f,74.489f);
    float previous=rest+.178f*first+bounce+lift;
    if(s<74.129f)return previous;
    if(s<close){
        float t=s-74;
        return curve(t,{{.129f,rest+.119f},{.264f,.074f},{.396f,.137f},{.513f,.323f},
                        {.624f,.632f},{.812f,1.282f},{.917f,1.522f},{.981f,1.691f},
                        {1.136f,2.102f},{1.271f,2.73f},{1.333333f,PI-.018f},{1.4375f,3.86f}});
    }
    return PI-.018f;
}
inline float slide(float s){
    return -.042f*pulse(s,72.36f,72.66f,72.79f,73.109f)
           -.056f*ss(72.749f,72.895f,s)-.072f*ss(73.866f,74.765f,s);
}
inline float lowAt(float a,float t){
    return spiralRest(0,PI*.5f-a)*2.45f-.0198f;
}
inline float along(float a){
    if(a<0.f)return -deck*.5f*sinf(a);
    return -bottom+(a<.5f*PI?bottom*cosf(a)-deck*sinf(a):-deck+edge*cosf(a));
}
// The first owner fitted this cap. The new tenant is quite a bit smaller.
// The weight slips sideways when it checks, then is levered back uphill.
inline float hitch(float t){return pulse(t,84.692f,84.953f,85.102f,85.497f);}
inline float recover(float t){return pulse(t,85.161f,85.412f,85.51f,85.882f);}
inline float catchRim(float t){
    float d=t-trip::shore;
    return pulse(d,-.112f,.003f,.177f,.371f);
}
inline float answer(float t){return pulse(t,86.123f,86.456f,86.697f,87.272f);}
// Shoulders barely clear the first scrape. Afterwards the little one
// shifts the load back and sees the animal that stayed behind to wait.
inline float rebalance(float t){
    float d=max(0.f,t-85.432f);
    return .034f*pulse(t,84.01f,84.357f,84.577f,84.863f)
          +.067f*ss(85.219f,85.534f,t)+.033f*answer(t)
          +.031f*sinf(19.24f*d)*expf(-5.2f*d);
}
inline float peek(float t){
    return .014f+.005f*pulse(t,77.212f,77.435f,77.633f,77.768f)
           +.041f*ss(signal-.047f,signal+.17f,t)
           +.014f*pulse(t,signal+.065f,signal+.154f,signal+.19f,signal+.294f)
           +.061f*ss(peep-.168f,peep-.005f,t)-.009f*pulse(t,signal+.022f,signal+.119f,peep-.018f,peep+.12f)
           +.037f*ss(respond-.094f,respond+.038f,t)
           +.224f*ss(rise-.048f,rise+.645f,t)
           +.023f*pulse(t,rise-.043f,rise+.12f,rise+.17f,rise+.288f)
           +.041f*sinf(17.f*(t-rise))*pulse(t,rise,rise+.256f,rise+.561f,rise+1.097f);
}
// Coordinates for the returning tenants are foot anchors under the shield.
inline Key newHome(float s){
    return path(s,{{78.72f,runout,0,.407f},{79.633f,runout+.094f,-.062f,.531f},
        {80.323f,runout+.144f,-.17f,.749f},{81.191f,runout+.219f,-.223f,1.031f},
        {81.692f,runout+.228f,-.232f,1.086f},{81.946f,runout+.207f,-.241f,.991f},
        {82.241f,runout+.25f,-.249f,1.141f},{82.77f,runout+.24f,-.241f,1.065f},
        {83.288f,runout+.247f,-.252f,1.194f},{84.1f,-3.17f,-.46f,.51f},
        {84.88f,-2.64f,-1.832f,.401f},{85.283f,-2.601f,-1.881f,.369f},
        {85.858f,-2.068f,-2.619f,.57f},{86.209f,-1.868f,-2.838f,.78f},
        {86.916f,-.893f,-3.623f,.762f},{87.727f,.207f,-4.693f,.588f},
        {88.08f,.49f,-4.977f,.552f},{88.986f,1.672f,-6.273f,.805f},
        {90.325f,3.613f,-7.651f,.943f}});
}
inline float measured(Key(*path)(float),float t){
    auto a=path(t-.011f),b=path(t+.011f);
    return sqrtf(sq(a.x-b.x)+sq(a.z-b.z))*(1.f/.022f);
}
inline ShellPose capAt(float s){
    // The yaw of the opening passes a pole twice. Preserve the material
    // direction of the little tear by carrying its tangent through both.
    const auto& old=thief::originalCap();
    if(s<64.75f)return queuework::object(0,queuework::freed(0,s),s,false);
    ShellPose q=old;
    q.owner=s<close?-1:1;q.visible=true;
    V f,r,at;
    float e=0;
    if(s<close){
        float a=angleOf(s);
        if(abs(a)<.000022f)a=.000022f;
        r=turn(old.r(),away,a-rest);
        f=Y*cosf(a)-across*sinf(a);
        at=point(along(a)+slide(s),0,.024f*ss(73.977f,74.636f,s)-.024f*ss(74.911f,close,s));
        float support=a<0.f?edge:a<1.571f?-bottom:-edge;
        V seat=at+across*(support*cosf(a)+(a<1.571f?deck*sinf(a):0.f));
        at.y=lowAt(a,s)+ground(seat.x,seat.z);
        if(s<65.123f){
            auto settled=queuework::object(0,queuework::freed(0,s),s,false);
            float load=ss(64.75f,65.123f,s);
            f=un(mix(settled.f(),f,load));
            r=un(mix(settled.r(),r,load));
            at=mix(settled.p,at,load);
        }
        // A little of the last push carries through the centre of gravity.
        at.y+=.031f*pulse(s,74.757f,74.902f,74.931f,75.10f);
    }else{
        float d=s-close,k=max(0.f,s-knock);
        float slap=expf(-15.f*d)*sinf(51.f*d);
        float crack=expf(-20.f*k)*sinf(70.f*k);
        auto pose=newHome(s);
        float pace=ss(.021f,.98f,measured(newHome,s));
        float rock=.025f*pace*sinf(13.8f*s+.41f);
        float tilt=peek(s)+rock+.092f*slap-.056f*crack-.069f*hitch(s)+.034f*recover(s)
                   +rebalance(s);
        float yaw=zero+pose.yaw+.031f*pace*sinf(11.2f*s);
        V forward=facing(yaw);
        float side=.048f*pace*wiggle(s,13.61f)+.014f*slap
                  -.107f*hitch(s)+.055f*recover(s)+.039f*answer(s);
        f=un(-Y*cosf(tilt)+forward*sinf(tilt)+un(cross(forward,Y))*side);
        V r0=turn(old.r(),away,PI-rest);
        // The loose tab has a constant bearing relative to the occupant.
        V planar=turn(r0,Y,-(pose.yaw-.407f)-.037f*pace*sinf(12.47f*s+.3f));
        r=un(planar-(f-Y)*(dot(planar,f)/(1.f-f.y)));
        V home=point(pose.x,.0f,pose.z);
        at=home-forward*(edge*(1-cosf(tilt)))+across*(.027f*slap+.042f*ss(knock,knock+.11f,s));
        at+=away*(.018f*crack-.017f*ss(knock,knock+.1f,s));
        V contact=at-flat(f)*(.5f*2.45f/max(.0001f,len(flat(f))));
        float load=ss(rise,rise+.62f,s);
        float bounce=.093f*max(0.f,slap)+.026f*max(0.f,-crack);
        e=spiralRest(0,atan2f(f.y,len(flat(f))))*q.D;
        at.y=ground(contact.x,contact.z)+e+mix(-.020f,.042f,load)+bounce
             +.031f*pace*sinf(27.6f*s-.219f)-.037f*hitch(s)+.041f*recover(s)
             -.046f*catchRim(s);
    }
    thief::orient(q,f,r);
    q.p=at;
    if(s>74.806f&&s<close){
        // The curled torn end is proud of the rest of the tamper ring.
        // As it becomes the fulcrum it bites a little way into the sand.
        float lift=0;
        for(auto v:{shellwork::CapPoint{.499f,.009f,0},shellwork::CapPoint{.489f,0,0},
                    shellwork::CapPoint{.499f,.043f,0}}){
            V tab=q.at(shellwork::capPoint(1.307f,v,4)*q.D);
            float under=ground(tab.x,tab.z)-tab.y;
            lift=max(lift,under-.0363f);
        }
        q.p.y+=lift*ss(close,75.298f,s);
    }
    return q;
}
inline float seamAngle(){
    static const float a=[](){
        auto q=thief::originalCap();
        V v=(across*cosf(rest)+Y*sinf(rest))*.661f-away*.750f;
        return atan2f(dot(v,q.u()),dot(v,q.r()));
    }();
    return a;
}
// Follow a particular burr on the ventral edge of the blue tamper strip.
inline V seatOf(const ShellPose& q,float s){
    float slide=.072f*pulse(s,72.663f,72.796f,73.143f,second);
    float a=seamAngle()+slide;
    return q.at(shellwork::capPoint(a,{.499f,.034f,0},4)*q.D);
}
inline V brace(const ShellPose& q,float s){
    V p=seatOf(q,s);
    V n=un(p-q.p-q.f()*dot(p-q.p,q.f()));
    // The offset is the projected radius of the finger pad. Increasing the
    // pitch loads its shoulder, so successive teeth take over the pressure.
    float pad=.02119f+.00477f*pulse(s,72.321f,72.592f,72.739f,73.062f)
                       +.00321f*ss(73.657f,74.034f,s)
                       +.00119f*ss(74.054f,74.409f,s)
                       +.00442f*ss(74.352f,74.642f,s);
    return p+n*pad+q.f()*.002f;
}
}
