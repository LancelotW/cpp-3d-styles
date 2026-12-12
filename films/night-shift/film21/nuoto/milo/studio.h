#pragma once
#include "../puppet.h"
#include <array>
#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <cstdint>

// The three siblings share a pattern, cut to different measurements.
// A triad is in anatomical coordinates (right, up, face). Positive yaw
// turns towards the puppet's own right. Angles in the score are degrees.
namespace milo {
using stage::V; using stage::C; using stage::M;
using stage::X; using stage::Y; using stage::Z;
using stage::dot; using stage::unit; using stage::mix; using stage::cross; using stage::len;
using std::min; using std::max; using std::abs;
constexpr float pi=3.14159265358979323846f,rad=pi/180.f,tau=2.f*pi;
inline float sq(float x){return x*x;}
inline float sat(float x){return min(1.f,max(0.f,x));}
inline float blend(float a,float b,float k){return a+(b-a)*k;}
inline float ease(float x){x=sat(x);return x*x*(3-2*x);}
inline float step(float a,float b,float x){return ease((x-a)/(b-a));}
inline float soft(float a,float b,float x){x=sat((x-a)/(b-a));return x*x*x*(10+x*(6*x-15));}
inline float ramp(float a,float b,float c,float d,float t){return step(a,b,t)*step(d,c,t);}
inline float bell(float x){return expf(-x*x);}
inline float gauss(float x,float at,float w){return bell((x-at)/w);}
inline float hump(float x){x=sat(x);return 4*x*(1-x);}
inline float frac(float x){return x-floorf(x);}
inline float arc(float a,float b,float t){return sinf(pi*sat((t-a)/(b-a)));}
inline float side(int i){return float(i+i-1);}
inline float herm(float a,float b,float da,float db,float t){return blend(a,b,ease(t))+t*(1-t)*((1-t)*da-t*db);}
struct Note {float t,v,s=0;};
inline float score(float t,std::initializer_list<Note> k) {
    const Note *p=k.begin();if(t<=p->t)return p->v;
    while(p+1!=k.end()){
        const Note*q=p+1;
        if(t<=q->t){float dt=q->t-p->t;return herm(p->v,q->v,p->s*dt,q->s*dt,(t-p->t)/dt);}
        p=q;
    }return p->v;
}
inline V safe(V x,V d=Y){float r=dot(x,x);return r>1e-12f?x/sqrtf(r):d;}
inline V project(V x,V n){V a=x-n*dot(x,n);return safe(a,unit(cross(n,abs(n.y)>.71f?X:Y)));}
inline V limit(V x,float l){return dot(x,x)>l*l?unit(x)*l:x;}
inline V bez(V a,V b,V c,V d,float t){float u=1-t;return a*(u*u*u)+b*(3*u*u*t)+c*(3*u*t*t)+d*(t*t*t);}
inline V rot(V p,V n,float degrees){float c=cosf(degrees*rad);return p*c+cross(n,p)*sinf(degrees*rad)+n*(dot(n,p)*(1-c));}
inline V hinge(V a,V b,V pole,float al,float bl) {
    V n=b-a;float r=max(len(n),.00001f);n=n/r;
    float x=min(al,max(-al,(r*r+al*al-bl*bl)/(2*r)));
    return a+n*x+project(pole,n)*sqrtf(max(0.f,al*al-x*x));
}
struct Basis {
    V o{},r=Z,u=Y,f=X;
    V v(V a)const{return r*a.x+u*a.y+f*a.z;}
    V v(float x,float y,float z)const{return r*x+u*y+f*z;}
    V operator()(V x)const{return o+v(x);}
    V operator()(float x,float y,float z)const{return o+v(x,y,z);}
    V local(V p)const{p-=o;return {dot(p,r),dot(p,u),dot(p,f)};}
    Basis at(V p)const{return {p,r,u,f};}
    Basis pitch(float a)const{a*=rad;return {o,r,u*cosf(a)-f*sinf(a),f*cosf(a)+u*sinf(a)};}
    Basis turn(float a)const{a*=rad;return {o,r*cosf(a)-f*sinf(a),u,f*cosf(a)+r*sinf(a)};}
    Basis roll(float a)const{a*=rad;return {o,r*cosf(a)+u*sinf(a),u*cosf(a)-r*sinf(a),f};}
};
inline Basis place(V p,float yaw=0,float pitch=0,float roll=0){return Basis{p}.turn(yaw).pitch(pitch).roll(roll);}
inline Basis forward(V o,V f,V up=Y){f=safe(f,X);V r=safe(cross(f,up),project(Z,f));return {o,r,cross(r,f),f};}
inline Basis between(Basis a,Basis b,float w){return forward(mix(a.o,b.o,w),mix(a.f,b.f,w),mix(a.u,b.u,w));}
struct Measure {
    float H,shoulder,halfArm,hip,halfHip,upper,lower,hand,ankle,sole,leg,thigh;
    V cap;
    float scale()const{return H/1.29f;}
    float upperLeg()const{return leg*thigh;}
    float lowerLeg()const{return leg*(1-thigh);}
    float reach()const{return upper+lower;}
};
// Hip to ankle lengths include 2 to 4mm of slack at quiet standing.
// The last is measured from the ankle centre to the longest toe.
inline const Measure& size(int j){
    static constexpr Measure set[]={
        {1.58f,1.272f,.145f,.802f,.080f,.272f,.247f,.166f,.075f,.178f,.730f,.516f,{.083f,.110f,.101f}},
        {1.48f,1.188f,.137f,.750f,.074f,.250f,.232f,.154f,.071f,.166f,.682f,.516f,{.081f,.108f,.098f}},
        {1.29f,1.009f,.118f,.630f,.063f,.216f,.194f,.132f,.062f,.145f,.571f,.515f,{.077f,.102f,.094f}}
    };return set[j];
}
struct Leg {
    V root,knee,ankle;
    Basis foot; // ground point directly below ankle when standing
    float grip=0,load=1,fan=0;
};
struct Arm {
    V root,elbow,wrist;
    V dir=-Y,palm=X;              // middle finger, then palm outward
    float curl=.15f,spread=.30f,thumb=.28f,grasp=0,blot=0,pass=0,open=0;
    float linked=0,pressure=0,brush=0,palmFlat=0,nose=0;
    V rail,pinch;
};
struct Acting {
    float across=0,rise=0,blink=0,aperture=1;
    float ask=0,worry=0,lower=0,uneven=.1f;
    float smile=0,part=0,purse=0,swallow=0;
    float breath=0,wet=0,relief=0;
    float sweat=0,tension=0,inhale=0,laugh=0,jaw=0,nostril=0;
    float bite=0,squint=0,hold=0,drop=0,quiver=0,pinched=0;
    float blinkSide=0,browSide=0,grinSide=0;
    float fix=0;
    V mark{}; // corresponding point in the other face, in head coordinates
};
struct Pose {
    int who=2;
    float t=0;
    Basis hip,chest,head;
    Arm arm[2]; Leg leg[2];
    Acting act;
    const Measure& m()const{return size(who);}
    V eyes()const{return head(0,-.009f,.081f);}
    V toe(int i)const{return leg[i].foot(-.012f*side(i)*m().scale(),.0105f*m().scale(),m().sole);}
    V fingertips(int i)const{return arm[i].wrist+arm[i].dir*m().hand;}
    V com()const{
        // Segment mass fractions. The flight curve belongs to the body,
        // never to the head or a convenient joint in the pelvis.
        V p=head.o*.09f+mix(hip.o,chest.o,.48f)*.49f;
        for(int i=0;i<2;i++){
            const auto& a=arm[i];const auto& l=leg[i];
            p+=mix(a.root,a.elbow,.44f)*.027f+mix(a.elbow,a.wrist,.43f)*.016f+
               mix(a.wrist,fingertips(i),.48f)*.007f+
               mix(l.root,l.knee,.43f)*.1f+mix(l.knee,l.ankle,.43f)*.046f+
               mix(l.ankle,toe(i),.35f)*.014f;
        }return p;
    }
    void move(V v){
        hip.o+=v;chest.o+=v;head.o+=v;
        for(int i=0;i<2;i++){
            Arm&a=arm[i];a.root+=v;a.elbow+=v;a.wrist+=v;
            Leg&l=leg[i];l.root+=v;l.knee+=v;l.ankle+=v;l.foot.o+=v;
        }
    }
};
inline void attachNeck(Pose&p,Basis head){
    const Measure&m=p.m();
    float d=m.H-m.shoulder-m.cap.y;
    // Accumulate the first part of a nod along the cervical column,
    // then turn at the base of the skull, just behind the ear canals.
    float k=m.cap.y/.102f;
    Basis column=between(p.chest,head,.257f);
    V pivot=p.chest(.0006f,.048f*m.scale(),-.0075f*k)+
            column.v(0,d-.048f*m.scale()-.0317f*k,.0202f*k);
    p.head=head.at(pivot+head.v(-.0006f,.0317f*k,.0094f*k));
}
inline void freeHand(Arm&a,V dir,V palm,float curl,float spread){
    a.dir=safe(dir);a.palm=project(palm,a.dir);a.curl=curl;a.spread=spread;
}
inline void elbow(Arm&a,const Measure&m,V wrist,V pole,V dir,V palm,float curl,float spread,bool fix=false){
    a.wrist=fix?wrist:a.root+limit(wrist-a.root,m.reach()-.0007f);
    a.elbow=hinge(a.root,a.wrist,pole,m.upper,m.lower);
    freeHand(a,dir,palm,curl,spread);
}
inline void standLeg(Pose&p,int i,Basis shoe,V pole,float load=1,float grip=0){
    auto&l=p.leg[i];const Measure&m=p.m();float s=side(i);
    l.root=p.hip(s*m.halfHip,0,0);
    l.foot=shoe;l.ankle=shoe(0,m.ankle,0);
    l.knee=hinge(l.root,l.ankle,pole,m.upperLeg(),m.lowerLeg());
    l.load=load;l.grip=grip;
}
inline void standArm(Pose&p,int i,float swing,float out,float fold,float curl,float spread,float roll=0){
    const Measure&m=p.m();float s=side(i);
    Arm&a=p.arm[i];Basis q=p.chest;
    a.root=q(s*m.halfArm,0,0);
    // With the upper arms against the trunk the narrowest points are
    // the elbows, the wrists return toward the hips. The free arms
    // keep this carrying angle until the shoulders lift for a stroke.
    float standing=p.who==2?ramp(32.53f,33.211f,54.25f,55.f,p.t)+ramp(75.f,75.5f,96.834f,97.26f,p.t):0;
    float cradle=standing*max(0.f,12.73f-out)*step(32.f,8.1f,abs(swing));
    Basis upper=q.pitch(swing).roll(s*(out+cradle));
    V d=-upper.u;
    a.elbow=a.root+d*m.upper;
    Basis fore=q.pitch(swing+fold).roll(s*(out-3-.616f*cradle));
    a.wrist=a.elbow-fore.u*m.lower;
    freeHand(a,-fore.pitch(-5).u,fore.turn(roll*s).r*(-s),curl,spread);
}
// A hand passing a hip leads with the elbow and returns at the wrist.
// These three angles were fitted against the moving contour of the
// knitted shorts, including the thumb and the white cord at the hem.
inline void carry(Pose&p,int i,float degrees){
    if(degrees<.00001f)return;
    Arm&a=p.arm[i];
    V axis=-p.hip.f*side(i);
    V upper=a.elbow-a.root,lower=a.wrist-a.elbow;
    a.elbow=a.root+rot(upper,axis,.61f*degrees);
    a.wrist=a.elbow+rot(lower,axis,1.29f*degrees);
    a.dir=rot(a.dir,axis,.39f*degrees);
    a.palm=rot(a.palm,axis,.39f*degrees);
}
inline float twos(float t){return floorf(t*12.f+.0001f)/12.f;}
} // namespace milo
