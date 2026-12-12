#pragma once
#include "axis.h"
#include "hug.h"

namespace father {
// The same last is used to dress and pose the foot. In particular a pitched
// shoe cannot rest on the origin of its ankle. It rocks on a separate low
// heel and a long, curved leather toe.
constexpr float shoeStart=-.091f,shoeEnd=.219f;
inline float shoeZ(float v){return lerp(shoeStart,shoeEnd,v);}
inline float shoeWidth(float u) {
    float q=clamp(u);
    float broad=.0477f+.0136f*g(q,.666f,.20f)-.0047f*g(q,.345f,.14f);
    float heel=sqrtf(max(.00018f,1-sq(clamp((.14f-q)/.14f))));
    float toe=sqrtf(max(.00018f,1-sq(clamp((q-.759f)/.241f))));
    return broad*heel*toe;
}
inline float shoeBase(float v) {
    return .019f*(1-step(.27f,.54f,v))+.0051f*g(v,.315f,.105f)
         +.026f*sq(clamp((v-.758f)/.242f));
}
inline float heelBase(float v){return .0048f*sq(clamp((.066f-v)/.051f));}
inline float heelStation(float u){return .014f+.258f*u;}
struct RockingSole {
    float z,y;
};
inline RockingSole supportAt(float theta) {
    float c=cosf(theta),s=sinf(theta),minY=1,contact=0;
    auto test=[&](float v,float bottom){
        float z=shoeZ(v),q=c*bottom+s*z;
        if(q<minY){minY=q;contact=z;}
    };
    for(int j=0;j<=48;j++){float v=j/48.f;test(v,shoeBase(v));}
    for(int j=0;j<=12;j++){float v=heelStation(j/12.f);test(v,heelBase(v));}
    return {contact,minY};
}
inline Axis rollShoe(V centre,V direction,float angle,float lift) {
    float theta=angle*deg,ca=cosf(theta),sa=sinf(theta);
    direction=unit(V{direction.x,0,direction.z});
    V up=Y*ca-direction*sa,front=Y*sa+direction*ca;
    // Integrate the change in projected contact as the sole rolls. This is
    // the fore-and-aft correction that keeps the loaded shoe on one tile.
    float slip=0;
    if(abs(theta)>1.e-6f){
        for(int i=0;i<9;i++)slip+=supportAt(theta*((i+.5f)/9.f)).y;
        slip*=theta/9.f;
    }
    V p=centre+direction*slip;p.y=max(0.f,lift)-supportAt(theta).y;
    return {p,unit(cross(Y,direction)),up,front};
}
struct Landing {
    float hit=0,release=0;
    V centre,front;
    float strike=0,toeOff=0,clearance=0;
};
struct Sole {
    Axis boot;
    V ankle,knee,hip;
    float air=0,angle=0,ground=0;
    bool planted=false;
};
struct Dance {
    std::array<Landing,41> marks;
    int n=0;
    explicit Dance(int side){
        float s=side;
        auto place=[&](float hit,float release,float centre,float width,float advance,
                       float toe,float strike,float off,float swing){
            Axis d=deck(centre);
            marks[n++]={hit,release,d(s*width,0,advance),d.orient(polar(s*toe)),strike,off,swing};
        };
        place(-20,side<0?57.465f:57.80f,25,.113f,side<0?.026f:-.024f,10,0,side<0?-15.f:-39.f,.113f);
        // Nine running strikes, followed by four progressively smaller
        // braking contacts. The right heel checks his forward movement.
        constexpr int brakes[]={1449,1455,1460,1465};
        for(int i=0;i<13;i++){
            if(((i&1)?1:-1)!=side)continue;
            float t=(i<9?1387+i*7:brakes[i-9])/24.f;
            if(i<9){
                place(t,t+(i==8?.220f:.209f),t+.113f,.075f,.023f,3.4f,
                      i==0?9.f:7.3f,-51.f,.211f);
            }else if(i==9)place(t,t+.267f,t+.132f,.095f,.162f,9.5f,29,-16,.075f);
            else if(i==10)place(t,t+.231f,t+.089f,.102f,.083f,9.2f,20,-12,.041f);
            else place(t,side>0?63.254f:63.525f,62,.107f,side>0?.022f:-.036f,7.5f,
                       side>0?12.f:5.5f,side>0?-27.f:-39.f,.079f);
        }
        // Exactly 120 quarter notes a minute, on alternating eighths.
        // Seven exposures in contact, a short shared support, then away.
        for(int i=0;i<=58;i++){
            if(((i&1)?-1:1)!=side)continue;
            float t=63.5f+.25f*i;
            if(i<57){
                float slow=step(77.21f,77.78f,t);
                place(t,t+.269f,t+.1315f,.070f+.033f*slow,.017f*(1-slow),
                       3.3f+3.7f*slow,i?21.f-10.f*slow:14.f,-37.f+16.f*slow,.063f-.019f*slow);
            }else place(t,120,79,.113f,side<0?.026f:-.024f,10,6,0,.04f);
        }
    }
};
inline Sole footAt(const Axis& space,int side,float t,const hug::Chart& h,bool ceremony){
    static const Dance right(1),left(-1);
    auto& score=side>0?right:left;
    int index=0;while(index<score.n-1&&score.marks[index+1].hit<=t)index++;
    const auto& m=score.marks[index];
    V centre=space.rel(m.centre);V direction=localDirection(space,m.front);
    float angle=0,lift=0,air=0;
    if(t<=m.release||index+1==score.n){
        angle=m.strike*(1-step(m.hit,m.hit+.079f,t))+m.toeOff*step(m.release-.123f,m.release,t);
    }else{
        auto& next=score.marks[index+1];float z=clamp((t-m.release)/(next.hit-m.release));
        air=sinf(pi*z);float w=ease(z);
        centre=mix(centre,space.rel(next.centre),w)+X*(side*m.clearance*.23f*air*air);
        direction=unit(mix(direction,localDirection(space,next.front),w));
        angle=lerp(m.toeOff,next.strike,step(.14f,.924f,z))-air*(m.clearance*79.f);
        lift=m.clearance*air*(1.13f-.26f*z);
    }
    if(ceremony){
        centre={.113f*side,0,side<0?.026f:-.024f};direction=polar(side*10.f);angle=lift=air=0;
        // He gets down to the youngest child's height on the far knee. The
        // near foot makes room first. The other toe tucks under the heel.
        if(h.child==2){
            bool far=side>0;
            float n=far?step(-1.97f,-1.08f,h.u):step(-2.51f,-1.89f,h.u);
            V target=far?V(.189f,0,-.621f):V(-.294f,0,.101f);
            centre=mix(centre,target,n);
            direction=polar(lerp(side*10.f,far?5.f:-23.f,n));
            angle=far?-69*step(.38f,1,n):8*sinf(n*pi);
            lift=(far?.061f:.032f)*sinf(n*pi);
            air=clamp(sinf(n*pi));
        }else if(h.child==1&&side<0){
            float n=step(-1.88f,-1.17f,h.u);
            centre.x-=.055f*n;
            direction=polar(-10.f-5.f*n);
            lift=.025f*sinf(n*pi);angle=6*sinf(n*pi);
        }
    }
    Sole d;d.air=air;d.angle=angle;d.ground=lift;d.planted=lift<.0001f;
    d.boot=rollShoe(centre,direction,angle,lift);
    d.ankle=d.boot(.001f*side,.093f,-.008f);
    return d;
}
struct Cadence{
    float run,walk,brake,cycle,drive,up,beat;
    explicit Cadence(float t) {
        run=wave(57.52f,58.01f,60.28f,60.91f,t);
        walk=wave(63.179f,63.722f,77.31f,78.11f,t);
        brake=wave(60.287f,60.494f,60.608f,61.109f,t);
        cycle=pi*(t<63?(t*24.f-1387)/7.f+1.f:(t-63.5f)*4.f);
        drive=cosf(cycle); // positive on the right heel
        up=sinf(cycle);
        beat=-cosf(2*cycle);
    }
};
} // namespace father
