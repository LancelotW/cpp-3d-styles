#pragma once
#include "studio.h"
#include "balcony.h"

// Both rigs and the water department read the same exposure directly.
// At takeoff and entry the clock is integral in 24 Hz exposures, while
// the tangent of the falling curve is continuous through the waterline.
namespace milo {
constexpr float departure=97.f,landfall=98.f+14.f/24.f;
constexpr float fallTime=landfall-departure,upSpeed=4.905f*fallTime-10.f/fallTime;
constexpr float entrySpeed=upSpeed-9.81f*fallTime;
struct Palm {
    V wrist,F,A,I; // forward along the fingers, across to pinky, inward
    V at(float across,float depth,float forward)const{return wrist+A*across+I*depth+F*forward;}
};
struct Jumper {
    V feet,hip,shoulder,arm,head;  // centre of support, hips, two shoulders, inner hinge, head
    V right,up,front;
    V ankle[2],sole[2];          // anatomical left and right. Sole marks are the leading pads.
    Basis foot[2];
    float point[2];              // plantar flexion in degrees, positive down
    Palm hand;
    float dip,lift,turn,lean;
    bool thrashing=false;
    Basis waist;V legPole[2];
};
struct Duo {
    float t,take,hold,close,squeeze,kick,swim;
    Jumper dad,milo;
    V clasp;
};
inline float count(float t,bool dad){
    float a=94.f+8.f/24.f+(dad?3.f/24.f:0);
    float b=95.f+10.f/24.f+(dad?2.f/24.f:0);
    float c=96.5f+(dad?1.f/24.f:0);
    return score(t,{{93.917f,0},{a,dad?.047f:.062f},{a+.418f,0},
                  {b,dad?.079f:.093f},{b+.399f,0},{c,dad?.229f:.164f},
                  {96.70f,dad?.214f:.152f,dad?-.219f:-.183f},{96.922f,.038f,-.816f},{97,0,-.55f}});
}
// Time since the first contact of the soles with the pool. Drag peaks
// once the shoulders are in. The younger swimmer turns up first.
inline void emerge(Jumper&j,bool dad,float q){
    const float dt=dad?.56f:0;
    const float h=dad?.955f:.630f,chest=dad?.531f:.379f,d=dad?.232f:.179f;
    const float hip0=h+(dad?.118f:.0765f);
    float at=.024f*step(.30f,.76f,q),phase=dad?.674f:0;
    const float breach=(dad?102.42f:101.86f)-landfall;
    float y=score(q,{{0,hip0,entrySpeed},{.146f,hip0-1.879f,-10.512f},{.43f,hip0-3.367f,-2.29f},
          {.734f+.09f*dad,hip0-3.747f},{1.35f+.3f*dad,hip0-3.313f,1.11f},
          {breach-.605f,-chest-d-.754f,1.436f},{breach,-chest-d-(dad?.105f:.091f),1.117f},
          {breach+.301f,-chest+.096f},{breach+.631f,-chest-.066f},{breach+.916f,-chest+.014f},
          {breach+1.33f,-chest+.001f},{6.1f,-chest+.018f}});
    float u=step(0,.29f,q),turn=step(.53f,1.53f+dt,q);
    float x0=dad?-6.635f:-6.725f;
    float x=score(q,{{0,x0,1.61f},{.456f,x0+.457f,.516f},{1.19f,x0+.817f,.733f},
        {2.21f+dt,x0+1.388f,.342f},{breach+.51f,x0+1.677f},{6.3f,x0+1.733f}});
    float s=dad?1.f:-1.f;
    float z=(dad?.343f:-.315f)+s*(.181f*step(.071f,1.90f,q)+.043f*step(1.84f,3.04f,q));
    float free=step(.47f,1.17f,q)*step(breach+.18f,breach-.42f,q);
    float look=step(breach-.2f,breach+1.f,q);
    float yaw=-s*(9.f*turn+13.f*free+64.f*look);
    float lean=score(q,{{0,1.22f},{.314f,4},{.93f,29.f},{1.36f,21.8f},{2.12f,12.f},
                          {breach,4.6f},{breach+.25f,-3.73f},{breach+.67f,5.5f},{5.72f,1.42f}});
    float roll=free*6.41f*sinf(5.992f*q+phase)+at*35.f*s;
    Basis b=place({},yaw,-lean,roll);
    V target{x,y,z};target.y+=.026f*step(breach+.52f,breach+1.44f,q)*sinf(6.29f*q+phase);
    V before=j.hip;
    float forward=dad?1.631f:1.576f;
    V approach=V{forward*q*expf(-1.28f*q),y-hip0,0};
    V hip=mix(before+approach,target,u);
    V shoulder=hip+b.u*chest;
    j.up=safe(mix(j.up,b.u,u));
    j.front=project(mix(j.front,b.f,u),j.up);
    j.right=safe(cross(j.front,j.up));
    j.hip=hip;j.shoulder=mix(j.shoulder+approach,shoulder,u);
    j.arm=j.shoulder-j.right*(s*(dad?.198f:.118f));
    j.head=j.shoulder+j.up*d+j.front*(dad?.044f:.022f);
    j.turn=yaw;j.lean=lean;
    float swim=step(.094f,.732f,q);
    Basis axis{hip,j.right,j.up,j.front};
    for(int i=0;i<2;i++){
        float r=side(i),leg=dad?.879f:.571f;
        float beat=sinf((dad?9.24f:11.21f)*q-.47f+phase)*r;
        float fold=step(.308f,.743f,q)*step(1.51f,.94f,q);
        float flex=11+36*fold+17*free*max(0.f,-beat)+18*look;
        Basis thigh=axis.pitch(-3+39*fold+17*free*beat+12*look).roll((4+3.41f*fold)*r);
        Basis shin=thigh.pitch(-flex).roll(r*1.66f);
        V ankle=axis((dad?.108f:.063f)*r,0,0)-(thigh.u*.515f+shin.u*.485f)*leg;
        Basis foot=shin.pitch(-44+7*beat).turn(r*5.52f);
        V touch=j.foot[i].local(j.sole[i]);
        j.ankle[i]=mix(j.ankle[i]+hip-before,ankle,swim);
        j.foot[i]=between(j.foot[i],foot,swim);
        j.foot[i].o=j.ankle[i]-j.foot[i].u*(dad?.077f:.062f);
        j.sole[i]=dad?j.foot[i](0,.011f,.205f):
            j.foot[i](mix(touch,V{-.0261f*r,.0096f,.142f},swim));
    }
    j.feet=(j.sole[0]+j.sole[1])*.5f;
}
inline void undercurrent(Jumper&,float);
inline Jumper guideAt(float t,bool dad){
    const float s=dad?1.f:-1.f,k=dad?1.422f:1.f,hip0=dad?.955f:.630f,chest=dad?.531f:.379f;
    const float w=std::clamp(t-departure,0.f,fallTime),u=w/fallTime;
    const float water=t-landfall;
    const float z=dad?.343f:-.315f,x0=dad?-9.422f:-9.366f;
    float x=dad?score(t,{{75.5f,-10.63f,1.31f},{76,-10.05f,1.04f},{76.683f,-9.653f},
                   {82.81f,-9.653f},{83.39f,-9.422f}}):x0+.030f*step(82.32f,81.26f,t);
    const float tip=dad?.205f:.145f;
    float take=herm(0,1,0,dad?1.313f:2.024f,sat((t-96.827f)/.173f));
    const float at=dad?-6.635f:-6.725f;
    float dx=(at-x0-tip)*u;
    float y=10.f+w*(upSpeed-4.905f*w);
    Jumper j{};
    j.dip=count(t,dad);
    j.feet={x+dx,y,z};
    float bow=j.dip/(dad?.229f:.164f),breath=.002f*sinf(4.22f*t+.87f*s);
    float launch=step(96.698f,97,t);
    float lift=(dad?.118f:.0765f)*take;
    j.lift=lift;
    // The last 5 cm travel over the toes. The tangent of this rise at
    // release is the horizontal and vertical velocity of the parabola.
    float fwd=sat((t-(dad?96.858f:96.877f))/(dad?.142f:.123f));
    float pivot=(dad?.062f:.051f)*fwd*fwd*fwd;
    float lean=2.11f+21.02f*bow*step(97.f,96.868f,t)+5.1f*launch-6.0f*step(0,.61f,w)+2.f*arc(.54f,fallTime,w);
    float yaw=-s*((dad?3.f:10.7f)*ramp(89.27f,91.75f,93.83f,96.57f,t)+1.21f*arc(0,fallTime,w));
    j.hip=j.feet+V{pivot-(dad?.133f:.098f)*bow,hip0+lift-j.dip,0};
    float bank=-s*(.97f+1.61f*arc(.0f,fallTime,w));
    if(!dad&&t<91.615f){
        Rooftop k(t);
        float sway=step(91.602f,91.2f,t);
        j.hip+=V{-.021f*k.welcome-.011f*k.after-.0042f*k.watch*sway,
                 -k.bend,.018f*k.welcome-.016f*k.after+.013f*k.human*sway};
        yaw+=k.yaw();bank+=k.bank();lean+=k.lean();
        breath+=.0022f*k.welcome+.0067f*k.catching-.0051f*k.burst-.0049f*k.after;
    }
    Basis b=place(j.hip,yaw,-lean,bank);
    j.right=b.r;j.up=b.u;j.front=b.f;j.turn=yaw;j.lean=lean;
    j.shoulder=j.hip+b.u*(chest+breath);
    j.arm=j.shoulder+b.v(-s*(dad?.198f:.118f),0,0);
    j.head=j.shoulder+b.v(0,dad?.232f:.179f,dad?.044f:.022f);
    float flutter=arc(0,fallTime,w);
    for(int i=0;i<2;i++){
        float r=side(i),base=dad?.112f:.074f;
        j.point[i]=(dad?48.f:42.f)*take+(i?2.7f:-1.04f)*flutter;
        V sole=j.feet+V{tip,flutter*(.0048f+.011f*(i==dad)),r*base};
        Basis foot=place({},r*(dad?3.2f:4.1f)*(1-.54f*take),-j.point[i]);
        float drop=-foot.f.y;
        float soft=.001f*score(drop,{{0,10.50f,-25.f},{.05f,9.52f,-11.4f},{.219f,7.48f,-11.4f},
          {.41f,5.68f,-9.2f},{.60f,3.73f,-11.f},{.804f,1.39f,-11.5f},{.925f,.068f,-4.4f},{.949f,0}});
        V key{-.012f*r*k,.0105f*k,tip};
        foot.o=sole+Y*(soft*k)-foot.v(key);
        if(!dad&&take>0){
            // With the heel up, it is the inside pad of the big toe
            // that bears the load and, a moment later, breaks water.
            float roll=step(.129f,.648f,drop);
            float flatten=.001f*score(drop,{{0,0},{.201f,0},{.24f,.02f},{.292f,.36f},
              {.348f,.749f},{.408f,1.054f},{.471f,1.281f},{.536f,1.431f},{.602f,1.46f},
              {.66913f,1.289f},{.713f,1.114f}});
            foot.o+=V{.00568f*roll,-flatten,0};
            sole.z-=r*.0168f*roll;
        }
        if(!dad&&t<84.2f){
            // A little involuntary rock onto one heel, then the other.
            // Each foot changes its mark only while it is unloaded.
            float u=i?step(81.883f,82.318f,t):step(81.281f,81.772f,t);
            float spin=i?ramp(76.23f,76.929f,82.896f,83.41f,t):ramp(76.491f,77.259f,82.716f,83.127f,t);
            V heel=foot(0,0,-.024f);heel.x+=.030f*(1-u)-(x-x0);
            foot=foot.turn(spin*(i?18.7f:9.12f)).pitch(8.1f*hump(u));
            foot.o=heel+foot.f*.024f+Y*(.0074f*hump(u));
            sole=foot(key)-Y*(soft*k);
        }
        j.foot[i]=foot;j.sole[i]=sole;
        j.ankle[i]=foot(0,dad?.077f:.062f,0);
    }
    if(water>0){emerge(j,dad,water);if(!dad)undercurrent(j,water);}
    if(!dad){
        Pose boy;
        boy.chest={j.shoulder,j.right,j.up,j.front};
        attachNeck(boy,miloAttitude(t,j.dip,j.turn,j.lean));
        j.head=boy.head.o;
    }
    return j;
}
inline void animateChild(Duo&);
inline Duo flyingMarks(float t){
    Duo d{};d.t=t;
    d.dad=guideAt(t,true);d.milo=guideAt(t,false);
    d.take=step(91.60f,92.375f,t);
    d.hold=step(98.54f,98.37f,t);
    d.close=step(92.375f,92.796f,t)*d.hold;
    d.squeeze=(.60f*gauss(t,93.20f,.127f)+.91f*gauss(t,93.54f,.108f)+.28f*step(93.45f,94.f,t))*d.hold;
    d.kick=step(landfall+.368f,landfall+.971f,t);
    d.swim=step(99.12f,100.35f,t);
    const auto&m=d.milo;const auto&p=d.dad;
    float w=std::clamp(t-97.f,0.f,fallTime);
    float down=.63f*p.dip+.37f*m.dip;
    float toss=step(96.68f,97.17f,t)*step(98.38f,97.49f,t);
    float x=(m.feet.x+.133f)*.5f+(p.feet.x+.189f)*.5f;
    d.clasp={x+.123f*toss-.072f*down+.014f*d.squeeze,
             m.feet.y+.899f+.5f*(m.lift+p.lift)-down+.187f*toss+.019f*d.squeeze+.018f*arc(0,fallTime,w),
             .072f+.012f*toss-.0071f*d.squeeze};
    if(t>96.84f&&t<97.13f){
        // The clasp has mass of its own. Bridge the switch from a
        // planted reference to a falling reference without a step in
        // velocity. Both palms still go through the mark at 97.
        constexpr float before=.16f,after=.13f,span=before+after;
        constexpr float dx=.5f*((9.422f-.205f-6.635f)+(9.366f-.145f-6.725f))/fallTime;
        constexpr float heelSpeed=(.118f*1.313f+.0765f*2.024f)*.5f/.173f;
        constexpr float dipAcc=6.f*.038f/(.078f*.078f)-(2.f*.816f+4.f*.55f)/.078f;
        constexpr float heelAcc=(.118f*(4.f*1.313f-6)+.0765f*(4.f*2.024f-6))*.5f/(.173f*.173f);
        V jump{dx-.072f*.55f,upSpeed+.018f*pi/fallTime-heelSpeed-.55f,0};
        float h=t-departure,q=1-abs(h)/(h<0?before:after);
        V v=jump*((h<0?before:-after)/span);
        V acc=h<0?V{-.072f*dipAcc,heelAcc-dipAcc,0}:V{0,-9.81f,0};
        V da=V{3*jump.x/span,-3.84f,0}-acc;
        d.clasp+=(v*(h*(4-3*q))+da*(.5f*h*h))*(q*q*q);
    }
    // The child's thumb comes up the near side of the heel of the large
    // palm. Finger axes cross, so both hands can close on the other.
    V inner=unit(V{-.922f,-.079f,-.376f});
    V f=project({.081f,-1.f,-.238f},inner),across=unit(cross(f,inner));
    V small=rot(unit(across*(-.832f)-f*.555f),inner,-33.31f);
    V surface=rot(-inner,small,3.288f);
    V axis=safe(cross(small,surface));
    small=rot(small,axis,-8.744f);surface=rot(surface,axis,-8.744f);
    V little=unit(cross(small,-surface));
    d.dad.hand={d.clasp-f*.064f-inner*.0203f,f,across,inner};
    V base=d.dad.hand.wrist+f*.052f;
    V seat=base+across*.07755f+inner*.02127f+f*(.01730f+.00071f*d.squeeze);
    V slide=(inner*.00225f+across*.029f-f*.0231f)*(1-d.close);
    slide+=inner*(.0027f*hump(d.close));
    d.milo.hand={seat+slide,small,little,surface};
    return d;
}
inline Duo jumpAt(float t){
    Duo d=flyingMarks(t);
    animateChild(d);return d;
}
inline Jumper jumperAt(float t,bool dad){
    if(dad||t<91.284f||t>=landfall)return guideAt(t,dad);
    return jumpAt(t).milo;
}
} // namespace milo
#include "grasp.h"
#include "flight.h"
#include "ascent.h"
