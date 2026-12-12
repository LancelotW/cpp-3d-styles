#pragma once
#include "performance.h"

namespace father {
struct Gesture {
    V wrist,front,palm,pole;
    float grip;
};
inline Gesture pass(Gesture a,Gesture b,float k){
    if(k<=0)return a;if(k>=1)return b;
    // Carry the palm over the arc, then apply pronation. Linear blending
    // of two raised and lowered hands used to snap the knuckles over at
    // the middle of the move. The elbow has its own, slower path.
    V ca=unit(a.front),cb=unit(b.front),n=cross(ca,cb);
    float amount=len(n),angle=atan2f(amount,dot(ca,cb))/deg;
    V pivot=amount>.00001f?n/amount:normalTo(a.palm,ca);
    V start=normalTo(a.palm,ca),end=normalTo(b.palm,cb);
    V turn=spin(start,pivot,angle),f=spin(ca,pivot,angle*k);
    float twist=atan2f(dot(cb,cross(turn,end)),dot(turn,end))/deg;
    V p=spin(spin(start,pivot,angle*k),f,twist*k);
    return {mix(a.wrist,b.wrist,k),f,normalTo(p,f),mix(unit(a.pole),unit(b.pole),k),lerp(a.grip,b.grip,k)};
}
inline Gesture reachFor(V target,V aim,V inward,V pole,float s,float grasp,V mark){
    V a=unit(aim),p=normalTo(inward,a),x=unit(cross(a,p))*s;
    return {target-x*mark.x-p*mark.y-a*mark.z,a,p,pole,grasp};
}
inline Gesture dropArm(const Frame& f,int side,float angle,float curl,float swing,float grip,float open=0){
    const Axis& q=f.coat;
    float s=side;
    V high=unit(q.orient({s*(.156f+open),-cosf(angle*deg),sinf(angle*deg)}));
    V lower=unit(q.orient({-.032f*s,-cosf(curl*deg),sinf(curl*deg)}));
    V top=f.hand(side).shoulder,elbow=top+high*.325f,w=elbow+lower*.285f;
    V x=normalTo(q.x*s,lower);
    V inside=spin(-x,lower,swing*s);
    V fingers=unit(lower+inside*.097f+q.z*.043f);
    return {w,fingers,normalTo(inside,fingers),elbow-mix(w,top,.49f),grip};
}
inline void perform(Arm& h,float s,Gesture a,float lock=0){
    V v=a.wrist-h.shoulder;
    float length=len(v);
    if(length>.6096f)a.wrist=h.shoulder+unit(v)*.6096f;
    V elbow=solve(h.shoulder,a.wrist,a.pole,.325f,.285f);
    V dir=unit(a.wrist-elbow);
    V f=unit(a.front),p=normalTo(a.palm,f);
    // Support the heel of the hand with the forearm. Keep a little more
    // freedom for flexion than for the two lateral wrist deviations.
    V normal=unit(cross(f,p));
    float sideBend=dot(normal,dir),curl=dot(p,dir),front=dot(f,dir);
    float sx=atan2f(sideBend,max(.135f,front))/deg,sy=atan2f(curl,max(.121f,front))/deg;
    float excessX=sx-26.f*tanhf(sx/26.f),excessY=sy-46.f*tanhf(sy/46.f);
    float w=1.f-clamp(lock);
    V guide=unit(f+normal*(tanf(clamp(excessX,-66,66)*deg)*w)+p*(tanf(clamp(excessY,-67,67)*deg)*w));
    V palm=carried(p,f,guide);
    setWrist(h,s,a.wrist,guide,palm,a.pole);
    h.hold=clamp(a.grip);
}
// The free arm has weight. He winds it back on each count and drives
// the elbow through the spring. For an instant in mid-air the hand goes
// past the elbow and he has to regain his dignity.
inline Gesture overswing(Frame&f,Arm&h){
    float t=f.t;
    float lift=follow(t,{{93.55f,9},{94.11f,13.3f},{94.516f,23.71f},{94.983f,14.01f},
       {95.571f,32.4f},{95.998f,15.7f},{96.59f,51.8f},{96.827f,30.5f,-117.f},
       {96.926f,25.f},{97.092f,59.41f,296.9f},{97.398f,127.51f},
       {97.551f,119.4f,-104.f},{97.897f,77.9f},{98.084f,89.71f},{98.347f,48.7f,-247.f},
       {98.566f,9.81f}});
    float arc=follow(t,{{93.55f,-21.f},{94.014f,-28.f},{94.543f,-53.7f},
       {95.056f,1.9f},{95.592f,-51.44f},{96.086f,3.7f},{96.587f,-61.6f},
       {96.799f,-44.3f,169.f},{96.982f,22.1f,283.f},{97.154f,46.3f},
       {97.566f,12.4f,-87.1f},{97.791f,-3.71f},{98.03f,8.1f},{98.343f,29.4f},
       {98.571f,-9.41f}});
    float fold=follow(t,{{93.68f,19},{94.263f,17.f},{94.529f,9.1f},{95.056f,21.67f},
       {95.609f,13.48f},{96.059f,19.41f},{96.541f,9.f},{96.751f,13.2f},
       {97.014f,41.3f,45.16f},{97.136f,44.61f},{97.419f,18.1f},{97.769f,13.4f},
       {98.108f,37.7f},{98.33f,23.1f,-94.f},{98.563f,11.4f}});
    float roll=follow(t,{{93.87f,-12},{94.581f,-17.86f},{95.132f,-.6f},{95.577f,-17.3f},
       {96.134f,8.4f},{96.718f,-19.f},{97.088f,-8.2f},{97.408f,26.3f},
       {97.748f,48.1f},{98.121f,-3.91f},{98.56f,-7.1f}});
    float lag=follow(t,{{94,0},{94.418f,-6.24f},{94.715f,4.41f},{95.583f,-7.31f},
       {95.913f,3.91f},{96.56f,-6.71f},{96.921f,-19.4f},{97.291f,10.3f},
       {97.481f,3.51f},{97.816f,12.1f},{98.137f,-9.11f},{98.413f,6.7f},{98.576f,0}});
    float flying=wave(96.781f,97.218f,98.161f,98.557f,t);
    float set=wave(93.67f,94.012f,96.634f,96.899f,t);
    V upper{sinf(lift*deg)*cosf(arc*deg),-cosf(lift*deg),sinf(lift*deg)*sinf(arc*deg)};
    V bend=carried(Z,-Y,upper);
    // A little supination opens the fingers towards the light.
    bend=spin(bend,upper,-15.7f*flying-5.71f*set);
    V fore=unit(upper*cosf(fold*deg)+bend*sinf(fold*deg));
    V elbow=upper*.325f,wrist=elbow+fore*.285f;
    V fingers=unit(fore+carried(bend,upper,fore)*tanf(lag*deg));
    V palm=spin(carried(-X,-Y,fingers),fingers,roll);
    h.lag=.67f*lag/14.1f+.16f*sinf(7*t);
    h.soft=.43f+.26f*set-.2f*flying;
    h.spread=.14f+.73f*flying+.23f*g(t,97.57f,.217f);
    float tension=.23f+.17f*set+.09f*g(t,96.609f,.124f)-.18f*flying+.031f*sinf(t*7.21f);
    return {h.shoulder+f.coat.orient(wrist),f.coat.orient(fingers),f.coat.orient(palm),
            f.coat.orient(elbow-wrist*.514f),tension};
}
} // namespace father
#include "oar.h"
namespace father {
inline void towerArm(Frame& f,const milo::Duo& d,int side){
    float t=f.t,s=side;
    int i=side>0;
    Arm& h=f.arms[i];h.bare=true;
    float caution=wave(84.453f,85.089f,90.303f,91.471f,t);
    float jog=step(76.702f,75.881f,t),swing=s*sinf((t-75.85f)*7.44f)*jog;
    float step2=heave(82.81f,83.433f,t)*s;
    float rack=follow(t,{{77.121f,0},{77.417f,.492f,2.96f},{77.605f,.934f,1.13f},
                          {77.695f,1},{78.258f,1},{78.543f,.51f,-2.691f},{78.818f,0}});
    float prepare=follow(t,{{78.268f,0},{78.405f,.41f,3.91f},{78.693f,1},{80.484f,1},
                              {80.977f,.096f,-1.67f},{81.128f,0}});
    float salute=follow(t,{{78.697f,0},{78.931f,.327f,2.927f},{79.22f,.958f,.79f},
                             {79.326f,1},{80.438f,1},{80.72f,.594f,-2.76f},{81.024f,0}});
    float reach=wave(91.062f,91.605f,98.37f,98.539f,t);
    float stress=wave(85.278f,86.281f,89.542f,90.66f,t);
    float shake=(.51f*cosf(t*42+.031f*s)-.49f*cosf(t*36+.611f*s))*stress;
    float rise=wave(96.72f,97.319f,97.468f,98.43f,t);
    float split=step(98.11f,98.591f,t);
    float ready=wave(91.13f,91.67f,93.996f,94.493f,t);
    float armSwing=d.dad.dip/.229f;
    float gather=wave(77.07f,77.564f,78.115f,78.465f,t);
    float collect=wave(78.451f,79.18f,80.451f,81.139f,t);
    float spring=g(t,78.312f,.076f)-.48f*g(t,78.423f,.074f);
    float recovery=g(t,81.132f,.167f)-.31f*g(t,81.422f,.209f);
    float over=wave(84.157f,84.868f,85.004f,85.37f,t);
    float knee=knock(t);
    h.shrug=.025f*caution+.0037f*shake+.0121f*rise+.005f*step2
            -.0076f+.0023f*sinf(3.39f*t+.93f*s)+.0021f*knee;
    if(side>0)h.shrug+=.013f*rack+.018f*salute+.0051f*spring+.0081f*prepare;
    else h.shrug+=-.0083f*gather-.0079f*collect+.004f*spring-.0037f*recovery;
    h.shoulder=f.shoulder+f.coat.orient({s*(.1954f-.0063f*caution+.0021f*spring),h.shrug,
            .006f+.0091f*over+.009f*jog*swing+(side>0?.0207f*gather-.0131f*collect:-.006f*gather+.004f*collect)});
    if(t>=93.711f){
        float fling=wave(96.794f,97.337f,97.53f,98.52f,t);
        float raise=wave(96.879f,97.114f,97.238f,97.69f,t);
        float sweep=wave(95.991f,96.621f,96.722f,97.071f,t);
        float draw=step(93.72f,94.351f,t);
        float shift=side>0?.0247f*fling+.0063f*raise-.0067f*sweep:.008f*fling-.0086f*armSwing;
        h.shrug+=shift;
        h.shoulder+=f.coat.orient({s*(.006f*fling-.0037f*sweep),shift,
               side>0?.028f*raise-.024f*sweep:-.007f*draw+.018f*armSwing});
    }
    if(side<0)h.shoulder=mix(h.shoulder,f.space.rel(d.dad.arm),reach*step(94.289f,93.761f,t));
    if(t>milo::landfall){
        float q=t-milo::landfall,u=q+s*.114f;
        float crest=wave(1.153f,1.666f,1.901f,2.38f,u);
        float low=wave(1.817f,2.361f,2.475f,2.781f,u);
        float paddle=step(2.24f,2.911f,q)*sinf(5.623f*(q-2.679f)+s*.887f+.371f*sinf(q*3.177f));
        float rear=wave(.143f,.684f,.941f,1.51f,u);
        float lift=.0231f*crest-.0073f*low+.0107f*paddle+.0094f*rear;
        h.shrug+=lift;
        h.shoulder+=f.coat.orient({s*(.0094f*rear-.004f*crest),lift,.026f*crest+.011f*paddle-.017f*rear});
    }
    float upper=-7.7f+32.4f*swing+8.3f*step2+8.1f*caution-24.64f*armSwing;
    float lower=10.5f+32.39f*swing+11.41f*step2+7.69f*caution+11.7f*ready-17.f*armSwing;
    float hold=.194f+.143f*jog+.441f*stress+.063f*shake+.36f*ready+.211f*armSwing;
    float swingBack=-5.3f*gather+5.71f*g(t,78.379f,.157f)+4.2f*g(t,78.61f,.22f)-3.61f*collect
                    +7.2f*recovery-4.13f*g(t,81.473f,.199f)+4.41f*g(t,82.09f,.267f);
    float quietHand=wave(77.236f,77.78f,78.213f,78.58f,t);
    if(side<0){
        upper+=swingBack;lower+=.62f*swingBack-1.7f*collect+8.1f*quietHand;
        hold+=.157f*quietHand-.149f*collect+.17f*recovery;
    }else{
        upper+=-14.6f*recovery+.74f*swingBack;lower+=-9.31f*recovery+2.9f*spring;
    }
    upper+=over*(9.4f+1.3f*s)-5.7f*g(t,85.352f,.219f)+3.14f*s*knee
           -s*wave(89.311f,90.198f,90.937f,91.551f,t)*3.617f;
    lower+=over*(5.79f-1.7f*s)-9.6f*g(t,85.309f,.15f)+1.8f*s*knee;
    float freeFan=(side<0?.046f*quietHand+.051f*g(t,78.602f,.25f):.031f*recovery)
                   +.071f*over+.0284f*stress+.023f*swing;
    h.soft=.499f+.227f*sinf(3.2f*t-.63f*s)+.31f*caution;
    h.spread=.191f+.51f*over+.211f*step2-.17f*collect;
    h.lag=.77f*spring-.51f*g(t,78.661f,.156f)+.51f*recovery-.49f*g(t,81.23f,.167f)
          +.381f*sinf(5.21f*t+.71f*s)+.44f*shake;
    Gesture a=dropArm(f,side,upper,lower,-8.1f+6.3f*caution-11.8f*collect+5.77f*gather,hold,freeFan);
    a.wrist+=f.coat.orient({s*(.009f*shake+.004f*caution),.0041f*shake,.0087f*shake});
    if(side<0){
        float straight=wave(78.682f,79.229f,80.353f,81.192f,t);
        float lateral=wave(77.119f,77.759f,78.108f,78.607f,t);
        a.wrist+=f.coat.orient({-.038f*lateral-.029f*g(t,78.727f,.243f),
               .032f*lateral+.013f*g(t,78.571f,.145f),
               .061f*lateral-.016f*straight+.039f*g(t,80.991f,.203f)});
        a.front=unit(mix(a.front,-f.coat.y,straight*.81f));h.smart=straight*.67f;
        a.grip=lerp(a.grip,.041f,straight);
    }
    if(side>0){
        // His thumb lifts the binding. The finger stays on the inside until
        // just before it springs back against the chest.
        // The elastic recoils in one exposure. His heavy forearm cannot.
        // The released loop runs through the thumb while his wrist continues
        // along the tangent and only then changes direction for the salute.
        float pull=follow(t,{{77.614f,0},{77.719f,.052f,1.14f},
               {77.988f,.741f,2.39f},{78.199f,1},{78.347f,1.09f},{78.832f,.61f}});
        V weight=f.coat(.119f+.037f*pull,.469f+.021f*pull,.1781f+.058f*pull);
        Gesture fix=reachFor(weight,
            f.coat.orient({-.53f,.87f,-.179f}),f.coat.orient({.087f,-.117f,-1}),
            f.coat.orient({.87f,-.84f,.041f}),s,.79f,{-.029f,.042f,.098f});
        a=pass(a,fix,rack);
        // He rounds the hand over the soft front of the suit. The thumb
        // gets behind the tape a few frames ahead of the fingertips.
        float arc=4*rack*(1-rack)*step(78.247f,77.9f,t);
        a.wrist+=f.coat.orient({.074f*arc,.022f*arc,.155f*arc});
        a.pole+=f.coat.orient({.22f*arc,-.16f*arc,-.073f*arc});
        h.pinch=wave(77.571f,77.711f,78.195f,78.286f,t);
        V open=f.coat(.338f+.021f*spring,.339f+.016f*spring,.289f+.023f*spring);
        Gesture carry=reachFor(open,f.coat.orient({-.391f,.81f,.243f}),
            f.coat.orient({-.37f,-.214f,-.69f}),f.coat.orient({1.f,-.47f,-.28f}),s,.31f,{0,.009f,.061f});
        a=pass(a,carry,prepare);
        V edge=f.head(.0681f,.0418f,.0471f);
        edge+=f.head.orient({.0089f*g(t,79.223f,.108f)+.0019f*g(t,80.341f,.156f),
               .0107f*g(t,79.269f,.091f)-.0017f*g(t,79.42f,.088f),.0035f*g(t,80.127f,.216f)});
        V direction=f.head.orient({-.972f,.193f,-.211f});
        V palm=f.head.orient({.015f,-.931f,.31f});
        Gesture smart=reachFor(edge,direction,palm,
             f.coat.orient({1.71f,-.126f+.116f*g(t,79.24f,.188f)-.107f*g(t,79.891f,.215f),-.197f}),s,0,{-.009f,.009f,.1786f});
        a=pass(a,smart,salute);
        float free=4*salute*(1-salute);
        a.wrist+=f.coat.orient({.056f*free,.026f*free,.0123f*free});
        a.pole+=f.coat.orient({.16f*free,-.11f*free,-.041f*free});
        float billow=wave(80.491f,80.851f,80.931f,81.193f,t);
        a.wrist+=f.coat.orient({.0374f*billow,0,.062f*billow});
        h.smart=wave(78.69f,79.162f,80.476f,81.169f,t);
        if(t>=93.611f&&t<=98.861f)a=pass(a,overswing(f,h),step(93.627f,94.017f,t));
    }
    // He enters with his hands by his sides. The spreading arms brake the
    // descent. Then two strokes, one on each side of the first breath.
    Gesture entry=dropArm(f,side,-2,8,-2,.061f,-.021f);
    a=pass(a,entry,side>0?step(98.537f,98.72f,t):split);
    if(t>=milo::landfall)a=row(f,h,a,side);
    if(side<0&&(reach>.0001f||(t>=98.36f&&t<98.72f))){
        const auto& anchor=d.dad.hand;
        float brace=wave(93.631f,94.306f,98.138f,98.507f,t);
        float follow=wave(96.68f,97.28f,97.63f,98.189f,t);
        V pole=mix(V(-.956f,-.517f,-.51f),V(-1.03f-.174f*follow,-.171f+.429f*follow,-.317f+.54f*follow),brace);
        Gesture grip{f.space.rel(anchor.wrist),localDirection(f.space,anchor.F),localDirection(f.space,anchor.I),
                      f.coat.orient(pole),.161f+.34f*d.close};
        Gesture open=a;
        a=pass(open,grip,reach);
        if(t>98.369f){
            auto wrist=pass(open,grip,step(98.719f,98.369f,t));
            a.palm=wrist.palm;a.front=wrist.front;
        }
        h.wrap=d.close;h.squeeze=d.squeeze;
    }
    float fixed=side<0?reach:max(h.pinch,salute);
    perform(h,s,a,fixed);
}
} // namespace father
#include "embrace.h"
namespace father {
inline void homeward(Frame& f){
    float t=f.t;
    auto e=ceremony::chart(t,0);
    f.space=Axis(e.floor,-X,Y,Z);
    f.swim=true;f.wet=true;f.inhale=e.inhale;f.hug=e.hug;f.sweat=1;
    float k=e.kneel,h=e.hug,p=e.bow,b=e.inhale;
    // His wet feet pass close to the paving. Ease the heel off and on
    // while his weight is still over the other foot.
    float a=sq(heave(106.62f,107.173f,t)),d=sq(heave(107.173f,107.788f,t));
    float landWeight=.0521f*g(t,107.739f,.171f)+.0327f*g(t,107.168f,.150f)+.009f*g(t,106.628f,.136f);
    float lift=wave(108.54f,108.886f,108.902f,109.27f,t);
    // He turns over the right instep and accepts the weight on the
    // nearer foot. Help the second foot through by lowering the free
    // hip, then plant it far enough ahead to kneel on the other side.
    auto weight=[](float u){
        return follow(u,{{106.35f,.004f},{106.622f,.042f,.142f},{106.792f,.061f},
          {107.122f,-.009f,-.238f},{107.394f,-.064f},{107.577f,-.041f,.21f},
          {107.848f,.038f,.19f},{108.034f,.059f},{108.356f,.026f,-.12f},{108.73f,0}});
    };
    auto advance=[](float u){
        return follow(u,{{106.413f,0},{106.758f,.031f,.107f},{106.976f,.044f},
             {107.292f,.018f},{107.501f,.025f},{107.812f,-.003f},
             {108.032f,-.021f},{108.416f,-.013f,.067f},{108.711f,0}});
    };
    auto swing=[](float u){return follow(u,{{106.31f,-.38f},{106.688f,-.13f,1.41f},
             {107.151f,1.f},{107.454f,.049f,-4.41f},{107.809f,-.91f},
             {108.145f,.08f,1.81f},{108.349f,.29f},{108.817f,0}});};
    float sideLoad=weight(t),stride=swing(t);
    float chestLead=wave(106.44f,106.809f,107.382f,107.97f,t);
    float watch=wave(107.292f,107.921f,108.063f,108.636f,t);
    float sink=wave(107.472f,107.919f,108.184f,108.699f,t);
    float check=g(t,108.774f,.094f)-.54f*g(t,108.969f,.138f);
    V travelling=f.space.rel(e.centre);
    V pelvis=travelling+V(sideLoad+.016f*k+.006f*h,
             .955f-.022f*a-.026f*d-.46f*k+.0014f*b-landWeight-.0081f*chestLead-.003f*sink,
             -.011f*k+.009f*h+advance(t));
    f.pelvis=Axis(pelvis,-5.4f*k+2.3f*h+5.83f*stride,-1.41f*k+1.67f*chestLead,sideLoad*53.67f);
    f.shoulder=f.space.rel(e.shoulder);
    f.shoulder+=V(.766f*weight(t-.066f)-.01f*stride,
          -.022f*a-.024f*d-.012f*(1-k)-landWeight-.016f*watch-.0081f*check,
          .007f*d+advance(t+.031f)+.037f*chestLead+.074f*watch+.009f*check);
    V up=unit(f.shoulder-f.pelvis.p);
    V front=normalTo(polar(-4.61f*h+8.7f*e.look-6.93f*swing(t-.061f)-1.3f*watch+.73f*check),up);
    f.coat=Axis(pelvis,cross(up,front),up,front);
    f.breath=len(f.shoulder-f.pelvis.p)-.531f;
    float crossLook=wave(111.475f,111.914f,112.697f,113.228f,t);
    float after=g(t,113.477f,.161f);
    float glee=g(t,115.31f,.161f)+.514f*g(t,115.739f,.182f)+.31f*g(t,116.31f,.192f);
    float see=wave(114.479f,114.936f,115.531f,116.449f,t);
    float glance=wave(114.548f,114.807f,115.537f,116.178f,t);
    float answer=wave(114.23f,114.51f,114.558f,114.879f,t);
    float joke=wave(115.861f,116.218f,116.617f,117.246f,t);
    float yaw=-3.11f*(1-k)+2.34f*k+3.17f*p+5.19f*crossLook+13.63f*h+51.91f*see;
    yaw+=1.16f*stride+2.69f*watch-2.43f*answer+2.1f*joke;
    float pitch=-11.83f*(1-k)+4.01f*k-42.7f*p-8.71f*crossLook+5.12f*b-3.79f*after
               -8.54f*h+2.89f*e.look+1.36f*glee;
    float roll=-1.27f+2.1f*a-4.8f*p+4.13f*crossLook-6.66f*h+3.9f*see;
    pitch+=-3.7f*chestLead-8.1f*watch+1.19f*stride-2.11f*check+1.47f*g(t,109.072f,.16f)
          +1.27f*answer-1.31f*see-2.16f*joke;
    roll+=-1.88f*swing(t-.113f)+1.42f*watch-1.16f*answer+.89f*glee;
    Axis head({},yaw,pitch,roll);
    V contact=f.space.rel(e.crown);
    V centreHead=contact-head.orient({-.0009f,.1261f,-.0066f});
    centreHead+=V(.61f*weight(t-.128f)-.0107f*stride+.0042f*see,
            -.021f*(a+d)-.024f*(1-k)-landWeight-.0027f*e.press-.0037f*glee
                -.018f*watch-.0121f*check+.0031f*answer-.0037f*joke,
            .012f*d+advance(t+.057f)+.046f*chestLead+.097f*watch+.0127f*check-.0033f*see);
    // Nuzzle the side of her cap. He ducks in for the first squeeze,
    // frees the cheek to look across at Milo, then finds her temple again.
    float nest=follow(t,{{113.93f,0},{114.114f,.00221f},{114.245f,.0017f},
        {114.431f,-.00019f},{114.548f,-.00027f},{114.631f,-.00069f},
        {114.759f,0},{115.885f,0},{116.11f,-.00139f},{116.285f,.00114f},{116.383f,-.00031f},
        {116.548f,-.00153f},{116.825f,-.00034f},{117.031f,.00104f}});
    centreHead+=unit(V(-.135f,.055f,.097f))*nest;
    f.head=head.at(centreHead);
    f.puff=.201f*sinf(3.51f*t)+.79f*b-.26f*after+.29f*glee-.297f*watch+.26f*answer;
    f.blink=max({blinkAt(t,107.183f),blinkAt(t,108.533f),wave(109.712f,109.96f,110.352f,110.656f,t),
        blinkAt(t,111.442f),blinkAt(t,112.811f),blinkAt(t,113.361f),wave(113.817f,114.081f,114.35f,114.676f,t),
        blinkAt(t,115.662f),step(116.118f,116.465f,t)});
    f.lid=.241f+.11f*e.wrap+.14f*h-.201f*b-.087f*e.look;
    f.brows[0]=.09f+.21f*(1-k)+.18f*e.wrap+.23f*b+.18f*e.look+.13f*after;
    f.brows[1]=.26f+.39f*crossLook+.117f*b+.191f*h+.11f*e.look;
    f.fret=.11f+.21f*p+.18f*b-.09f*h;
    f.smile=.18f+.17f*k-.19f*p+.41f*step(110.13f,110.941f,t)-.56f*crossLook-.18f*b+.26f*h;
    f.calm=.43f*step(110.19f,110.846f,t)+.47f*h;
    f.smile+=.071f*answer+.058f*see+.093f*joke+.041f*glee;
    f.lid+=.054f*answer+.081f*glee-.257f*see;
    f.brows[1]+=.083f*g(t,114.87f,.166f);
    f.parted=.051f+.127f*(1-k)+.32f*heave(111.92f,112.632f,t)+.29f*after+.189f*h+.251f*glee;
    f.parted+=.147f*see+.162f*glee-.178f*step(115.89f,116.54f,t);
    f.exhausted=.14f+.29f*(1-k)-.046f*e.hug;f.hair=.23f*glee+.19f*after;
    V sister=f.space.rel(e.girlEyes);
    // His eyes go to the little boy before his wet cheek lifts away
    // from Red. The mark is the surface of Milo's near iris.
    V mark=f.space.rel(V(9.2951f-.0008f*step(115.024f,115.287f,t),
       1.3519f+.0036f*step(114.884f,115.286f,t),8.2987f+.0013f*step(115.031f,115.314f,t)));
    f.sight=mix(sister,mark,glance);
    f.sight=mix(f.sight,f.head.p+polar(39,-21)*.69f,crossLook);
    // Only the planted foot rocks about its support. When the suspended
    // instep passes level it travels along one arc, with no change of
    // vertical speed as the heel overtakes the toes.
    auto carryFoot=[&](Axis& foot,int side){
        float air=side<0?wave(106.877f,106.959f,107.089f,107.148f,t):
                          wave(107.455f,107.554f,107.698f,107.777f,t);
        if(air<=0)return;
        float level=side<0?follow(t,{{106.882f,.1628f},{106.965f,.1422f,-.457f},
                     {107.036f,.1079f,-.438f},{107.111f,.0851f,-.129f},{107.175f,.0791f}}):
                follow(t,{{107.455f,.1759f},{107.551f,.1531f,-.443f},
                     {107.633f,.11371f,-.456f},{107.722f,.08673f,-.139f},{107.789f,.08049f}});
        foot.p.y+=air*(level-foot(0,.077f,0).y);
    };
    for(int side:{-1,1}){
        int i=side>0;float s=side;
        Sole& leg=f.feet[i];leg.hip=f.pelvis(s*.101f,0,0);
        V ground;
        if(side<0){
            float advance=step(106.62f,107.173f,t);
            float rock=step(107.702f,108.74f,t);
            ground=V(-.121f-.021f*rock-.0141f*a,.0391f*a,-.688f+.461f*advance);
            float land=heave(107.777f,108.702f,t);
            V folded{-.142f,.069f,-.381f};
            float pitch=-15.31f*wave(106.614f,106.823f,106.878f,107.105f,t)+4.16f*g(t,107.137f,.083f);
            Axis foot=settle(ground,-7.9f,pitch);
            carryFoot(foot,side);
            V ankle=foot(0,.077f,0);
            V point=mix(ankle,folded,rock)+Y*(.067f*land);
            foot=Axis({},-7.9f-3.4f*rock,pitch*(1-rock)-146.3f*rock-6.4f*land,-2.1f*rock);
            float floor=foot.orient({0,.077f,0}).y-SoleForm{foot,-1}.support();
            point.y=lerp(max(floor,point.y),floor,step(.78f,1,rock));
            foot.p=point-foot.orient({0,.077f,0});barefoot(leg,foot);
            V pole=unit(mix(V(-.14f,0,1),V(-.126f,-.85f,.72f),rock));
            V target{-.109f,.052f+max(0.f,leg.hip.y-.495f-.0014f*b)*.91f,.051f};
            // Bring the kneecap in under his weight through the whole
            // descent. The last millimetre comes out of the soft tissue.
            V axis=unit(leg.ankle-leg.hip);
            pole=mix(normalTo(pole,axis),normalTo(target-leg.hip,axis),step(.34f,.92f,rock));
            leg.knee=solve(leg.hip,leg.ankle,pole,.45f,.434f);
            leg.knee=mix(leg.knee,target,step(.978f,1,rock));
        }else{
            float advance=step(107.173f,107.788f,t);
            ground={.119f+.046f*advance+.013f*d,.052f*d,-.568f+.803f*advance};
            Axis foot=settle(ground,7.9f+12.56f*advance+2.1f*d,
                 -16.1f*wave(107.105f,107.367f,107.425f,107.719f,t)+5.26f*g(t,107.753f,.097f));
            carryFoot(foot,side);
            barefoot(leg,foot);
            leg.knee=solve(leg.hip,leg.ankle,V(.344f,0,1),.449f,.434f);
        }
        takeDaughter(f,e,side,lift,stride,swing(t-.083f));
    }
}
inline void towerPose(Frame&f,const milo::Duo& d){
    towerAct(f,d);followSon(f);turnUp(f);knees(f,d);
    for(int s:{-1,1})towerArm(f,d,s);
}
inline V flightMark(float time){
    Frame f{};f.t=f.time=time;f.shot=TANDEM;f.swim=true;
    towerPose(f,milo::jumpAt(time));
    return parentMass(f);
}
inline void freeFall(Frame&f,const milo::Duo&d){
    if(f.t<=97.f||f.t>=milo::landfall)return;
    static const V take=flightMark(97),splash=flightMark(milo::landfall);
    float u=clamp((f.t-97.f)/milo::fallTime);
    V mass=mix(take,splash,u)+Y*(4.905f*sq(milo::fallTime)*u*(1-u));
    // Raising one arm shifts the rest of the body. Keep his centre of
    // mass on the parabola while the boy's hand stays in the same place.
    for(int i=0;i<3;i++){
        V by=mass-parentMass(f);
        f.pelvis.p+=by;f.coat.p+=by;f.shoulder+=by;f.head.p+=by;f.sight+=by;
        for(auto&l:f.feet){l.hip+=by;l.knee+=by;l.ankle+=by;l.boot.p+=by;}
        Arm& a=f.arms[1];
        a.shoulder+=by;a.elbow+=by;a.wrist+=by;a.centre+=by;a.grip+=by;
        towerArm(f,d,-1);
    }
}
#ifdef BELLINI_RECOVERY
#include "../../recovery/stroke.h"
#endif
inline void swimPose(Frame& f,const Cue& c){
    f.t=f.time=c.t;f.shot=c.shot;f.swim=true;
    if(c.shot==RUNG)runner(f);
    else if(c.shot==MATCH||c.shot==TUCK||c.shot==FAMILY)homeward(f);
    else{
        auto d=milo::jumpAt(c.t);
        towerPose(f,d);freeFall(f,d);
#ifdef BELLINI_RECOVERY
        // TWO is queried only for the history of bubbles already in the water.
        if(c.shot==FOAM||c.shot==TWO)recover(f);
#endif
    }
    finish(f);
}
} // namespace father
