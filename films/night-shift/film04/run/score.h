#pragma once
#include "../thief/beats.h"
// Positions in centimetres, times on the new 24 fps clock from first light.
// The older block() must remain callable for the join to the beach wide.
inline Blocking flightPath(float seconds);
#define block flightPath
#include "../shore/hermit.h"
#include "../shore/drift.h"
#undef block
// The water plate runs half as fast as the action. Supply the lighting
// probe with the actual shell coordinates, even when working in tide time.
inline Blocking sunPath(float seconds){return flightPath(seconds*2.f);}
#define block sunPath
#include "../shore/raster.h"
#undef block
#include "../thief/set.h"
#include "curl.h"
namespace lowtide {
using queuework::flat;
using queuework::angle;
using queuework::pulse;
using thief::turn;
using thief::bed;
constexpr float size=2.40f;
constexpr float capD=2.45f;
constexpr int STRIKE=65, gust=183, close=323;
constexpr V nest{-8.665f,0,-.328f};
constexpr V wrack{-13.245f,0,-.780f};
constexpr float approach=-1.024f;
inline V across(float yaw){return un(cross(facing(yaw),Y));}
inline V ledge(float t){return wrack+V(.018f*sinf(.027f*t),0,.474f);}
enum Sequence{NAKED,SCRAMBLE,FOUND};
struct Slate{
    Sequence shot;
    float k; // Absolute frames. A shutter may sample fractional values.
    int start()const{return shot==NAKED?0:shot==SCRAMBLE?120:264;}
    int count()const{return shot==SCRAMBLE?144:120;}
    float local()const{return k-start();}
    float now()const{return k/24.f;}
    float progress()const{return local()/float(count()-1);}
    Slate moved(float d)const{return {shot,clip(k+d,start(),start()+count()-1)};}
};
struct Stop{float f,x,z,a;};
struct Step{V p;float a;};
inline float limited(float before,float after){
    if(before*after<=0)return 0;
    return (2*before*after)/(before+after);
}
// Hermite path with limited tangents. Matching repeated positions stand
// for a true arrest. A single mark on a curve doesn't stop the crab.
inline Step way(float k,std::initializer_list<Stop> seq){
    auto q=seq.begin();int n=int(seq.size());
    auto at=[](Stop a){return Step{V(a.x,0,a.z),a.a};};
    if(k<=q[0].f)return at(q[0]);
    if(k>=q[n-1].f)return at(q[n-1]);
    int i=0;while(q[i+1].f<k)i++;
    auto &a=q[i],&b=q[i+1];
    auto before=q[max(0,i-1)],after=q[min(n-1,i+2)];
    float dt=b.f-a.f,t=(k-a.f)/dt,s=1-t;
    auto curve=[&](float Stop::*m){
        float x=a.*m,y=b.*m,d=(y-x)/dt;
        float l=limited((x-before.*m)/max(.01f,a.f-before.f),d);
        float r=limited(d,(after.*m-y)/max(.01f,after.f-b.f));
        return x+(y-x)*t*t*(1.f+2*s)+dt*t*s*(l*s-r*t);
    };
    return {{curve(&Stop::x),0,curve(&Stop::z)},curve(&Stop::a)};
}
inline Step prelude(float f){
    return way(f,{
        {-16,-22.58f,1.820f,1.34f},{5,-22.58f,1.820f,1.34f},
        {11,-22.545f,1.799f,1.42f},{18,-22.21f,1.694f,1.282f},
        {23,-22.16f,1.666f,1.161f},{30,-21.72f,1.593f,1.17f},
        {36,-21.72f,1.593f,1.17f},{40,-21.72f,1.593f,1.11f},
        {47,-21.815f,1.65f,.435f},{52,-21.78f,1.678f,.143f},
        {56,-21.78f,1.678f,.143f},{59,-21.64f,1.635f,.300f},
        {65,-20.804f,1.385f,.762f},{72,-19.93f,1.28f,.834f},
        {80,-18.75f,1.023f,.994f},{90,-17.91f,.605f,.572f},
        {92,-17.91f,.605f,.524f},{96,-17.91f,.605f,.67f},
        {101,-17.562f,.347f,.921f},{111,-16.627f,-.603f,.788f},
        {121,-15.723f,-1.369f,1.162f},{132,-14.733f,-1.536f,1.353f},
        {143,-13.966f,-1.352f,1.191f},{149,-13.628f,-1.066f,.611f},
        {155,-13.27f,-.802f,.211f},{160,-13.238f,-.817f,.118f},
        {165,-13.313f,-.759f,.208f},{171,-13.300f,-.795f,-.058f},
        {176,-13.321f,-.853f,-.103f},{182,-13.321f,-.853f,-.103f},
        {186,-13.395f,-.963f,-.144f},{191,-13.393f,-.944f,.143f},
        {195,-13.393f,-.944f,.143f},{201,-13.30f,-.982f,-.097f},
        {207,-13.309f,-1.107f,-.263f},{222,-13.309f,-1.107f,-.263f},
        {231,-13.443f,-1.147f,-.851f},{235,-13.443f,-1.147f,-.868f},
        {243,-13.363f,-1.216f,.275f},{247,-13.277f,-1.267f,.744f},
        {252,-13.277f,-1.267f,.744f},{256,-13.136f,-1.396f,.872f},
        {265,-12.036f,-2.194f,1.265f},{270,-11.943f,-2.252f,1.351f},
        {274,-11.901f,-2.241f,1.494f},{282,-11.146f,-1.971f,1.690f},
        {288,-10.263f,-1.798f,1.763f},{290,-10.235f,-1.786f,1.826f},
        {292,-10.235f,-1.786f,1.839f},{296,-10.149f,-1.667f,1.807f},
        {299,-9.921f,-1.489f,1.477f},{302,-9.629f,-1.337f,.833f},
        {304,-9.444f,-1.245f,.329f},{307,-9.312f,-1.145f,-.435f},
        {310,-9.154f,-1.022f,-.715f},{313,-9.044f,-.874f,-.606f},
        {320,-8.91f,-.67f,-.452f},{326,-8.77f,-.51f,-.451f}});
}
inline float shock(float k){
    return sat(.23f*pulse(k,30,39,47,61)+.84f*pulse(k,41,49,57,66)+.46f*pulse(k,58,65,78,96)
             +.57f*pulse(k,133,152,179,187)+.79f*pulse(k,181,189,193,207)+.25f*pulse(k,213,224,235,244)
             +.86f*pulse(k,287,298,306,315));
}
inline float tuck(float k){
    return .064f*pulse(k,41,50,56,64)+.037f*pulse(k,60,66,73,89)
        +.079f*pulse(k,124,134,141,148)+.094f*pulse(k,138,149,180,188)+.042f*pulse(k,170,173,178,187)
        -.017f*pulse(k,184,188,194,201)+.045f*pulse(k,201,206,214,220)
        +.027f*pulse(k,225,231,239,245)+.068f*pulse(k,284,290,293,301)
        +.076f*pulse(k,299,305,311,317);
}
inline float bare(float k){return ss(316.f,307.25f,k);}
inline float jam(float k){return ss(304.75f,319.1f,k);}
inline V grip(const ShellPose&q,float bearing,float outward=0){
    V point=shellwork::capPoint(PI*.5f+bearing,{.483f,.023f,0.f},4);
    return q.at(point*q.D)+q.f()*outward;
}
inline V nestPivot(){return nest-facing(approach)*1.190f;}
inline ShellPose lid(float f){
    // Until his abdomen takes the load, the far edge of the flange turns
    // about a fixed point in the sand. Torque and the second little heel
    // of the cap are visible after it is no longer braced on the chip.
    ShellPose q;q.D=q.scale=capD;q.visible=f>=264;q.owner=f<308?-1:0;
    float seize=ss(289,293,f);
    float snag=pulse(f,290,292.6f,292.81f,295.19f);
    float stress=ss(293.2f,302.35f,f);
    float shake=pulse(f,294,300,313,317);
    float wriggle=shake*(.013f*sinf(f*.926f)+.007f*sinf(f*1.613f));
    float drop=ss(314.85f,323,f);
    float land=max(0.f,f-323.f);
    float ring=.036f*expf(-.563f*land)*fabsf(sinf(1.163f*land));
    float exit=ss(357,366,f);
    float move=ss(364.32f,383.f,f);
    float yaw=approach+.114f*stress+.60f*ss(301.f,321.8f,f)+.187f*ss(340,354,f)
      +.274f*ss(353.6f,365,f)+.777f*ss(361.46f,381,f)+wriggle;
    float tilt=.076f+.016f*snag+.339f*stress+.027f*shake+wriggle
         -.058f*ss(306,314,f)-.330f*drop+ring;
    tilt+=.046f*ss(336.8f,341,f)+.068f*ss(342.f,348.f,f)+.119f*ss(346.5f,354.f,f);
    tilt+=.309f*exit+.022f*pulse(f,358,361.4f,361.55f,364.f);
    tilt+=.017f*move*sinf(.72f*f);
    q.pitch=tilt-PI*.5f;q.yaw=yaw;
    q.roll=-.101f+.098f*ss(303,317,f)-.163f*exit+.068f*move*sin(.676f*f)
         +.027f*snag+.047f*shake*cosf(.631f*f)-.09f*ring;
    q.wet=.56f;
    V front=facing(q.yaw),side=across(q.yaw);
    V fixed=nest+front*(1.19f*(cosf(tilt)-1.f));
    V pin=nestPivot()+front*(cosf(tilt)*1.19f);
    fixed=mix(pin,fixed,ss(297,316,f));
    fixed+=facing(approach)*(.047f*seize+.083f*shake)+side*(.034f*snag+.031f*shake);
    V stride=V(1.60f,0,-1.271f);
    float stroll=ss(365.f,385.f,f);
    fixed+=stride*stroll+side*(.026f*exit*sinf(f*.801f));
    q.p=fixed;
    float floor=ground(fixed.x,fixed.z);
    float y=spiralRest(0,q.pitch,q.roll)*q.D-.019f;
    y+=.014f*ss(299.f,305.f,f)*ss(318,313,f);
    y+=.020f*pulse(f,316.6f,318.4f,319.86f,322.f);
    y+=.081f*pulse(f,359,361.2f,362.f,365.f);
    y+=.059f*exit+.026f*exit*sinf(.838f*f);
    q.p.y=floor+y;
    // Arrive on the exact carried pose of the existing establishing shot.
    if(f>370.f){
        auto old=shoreBlocking(f/24.f-8.f).shells[0];
        float u=ss(370,383.98f,f);
        q.p=mix(q.p,old.p,u);q.yaw=angle(q.yaw,old.yaw,u);
        q.roll=mix(q.roll,old.roll,u);q.pitch=mix(q.pitch,old.pitch,u);
        q.wet=mix(q.wet,old.wet,u);
    }
    return q;
}
inline Step pose(float f){
    auto a=prelude(f);
    if(f<=306)return a;
    auto q=lid(f);
    Step rest{flat(q.p)+facing(q.yaw)*(.100f*size),q.yaw};
    auto k=ss(306.f,319.3f,f);
    return {mix(a.p,rest.p,k),angle(a.a,rest.a,k)};
}
inline V stab(){
    V p=pose(STRIKE).p;
    return bed(p+V(-.893f,0,-.389f));
}
inline float phase(float k){
    constexpr int padding=34,steps=4,total=(402+padding)*steps;
    static const auto travel=[](){
        array<float,total+1> table{};
        auto prev=pose(float(-padding));
        for(int i=1;i<=total;i++){
            float f=i/float(steps)-padding;
            auto next=pose(f);
            float step=len(next.p-prev.p)/size;
            float angular=abs(queuework::yawDelta(next.a,prev.a));
            float turns=(step+.192f*angular)/.279f;
            float hide=1.f-pulse(f,314.5f,320.f,353.5f,359.f);
            table[i]=table[i-1]+min(.1045f,turns)*hide;
            prev=next;
        }
        float match=shoreBlocking(8.f).crabs[0].phase-table[(384+padding)*steps];
        // Keep the foot which narrowly escapes the bill at the same
        // address even if the later route into the bottle cap changes.
        constexpr float stepOn=.0273476f;
        float hold=19.3201084f-table[(192+padding)*steps];
        float into=hold-roundf(hold-stepOn);
        float offset=match-roundf(match-into);
        for(int i=0;i<=total;i++){
            float time=i/float(steps)-padding;
            float turn=mix(stepOn,into,ss(99.f,155.f,time));
            table[i]+=mix(turn,offset,ss(364.f,384.f,time));
        }
        return table;
    }();
    float x=clip((k+padding)*steps,0.f,total-.001f);
    int i=int(x);return mix(travel[i],travel[i+1],x-i);
}
inline V leafEdge(float f);
inline Blocking blocking(float f){
    Blocking b;
    for(int i=0;i<5;i++)b.crabs[i].id=i;
    for(int i=0;i<6;i++)b.shells[i].id=i;
    auto&c=b.crabs[0];auto&sh=b.shells[0];
    c.D=c.scale=size;c.visible=true;c.home=-1;
    auto a=pose(f);
    c.yaw=a.a;c.p=bed(a.p);
    c.phase=phase(f);
    auto prev=pose(f-.22f),next=pose(f+.22f);
    c.velocity=(next.p-prev.p)*(24.f/.44f);
    float spin=abs(queuework::yawDelta(prev.a,next.a))*(24.f/.44f);
    float travel=ss(.072f,.57f,len(c.velocity)/size+.167f*spin);
    c.walk=c.gait=travel*(1.f-pulse(f,314,319,355,361));
    float panic=shock(f);
    c.twist=.084f*panic;
    c.attachment=c.p+c.rot({-.061f,.196f,-.164f})*size;
    c.axis=c.rot(un(V(0,-.216f,.98f)));
    c.aim=c.p+c.f()*size;
    c.aperture.p=c.attachment;c.aperture.yaw=c.yaw;c.aperture.pitch=-.216f;
    c.eyes=1-.36f*pulse(f,45,49,52,57)-.68f*pulse(f,59,63,65,70)
           -.13f*pulse(f,97,101,106,114)-.213f*pulse(f,123,135,141,150)-.29f*pulse(f,142,153,165,172)
           -.21f*pulse(f,176,180,183,187);
    c.feelers=1-.73f*pulse(f,43,48,55,62)-.52f*pulse(f,59,62,68,81)
         -.37f*pulse(f,120,130,142,149)-.28f*pulse(f,137,148,166,179)-.29f*pulse(f,185,191,202,211);
    if(f>=151&&f<=216){
        float grasp=pulse(f,157,164,208,216);
        float cling=ss(183,187.67f,f);
        V empty=c.p+c.rot({-.336f-.071f*ss(186,192,f),.511f-.086f*ss(187,194,f),.262f})*size;
        empty.y+=.031f*sinf(.93f*f);
        c.tipSmall=mix(leafEdge(min(f,183.f)),empty,cling);
        V down=bed(wrack+V(-.491f,0,-1.013f),.034f);
        float lower=ss(194,206.98f,f);
        c.tipSmall=mix(c.tipSmall,down,lower);
        c.tipSmall.y+=.059f*pulse(f,207,209,209.2f,213);
        c.smallWeight=grasp;
    }
    if(f>=264){
        sh=lid(f);
        float gripA=pulse(f,282.f,290,304.6f,309.1f);
        float gripB=pulse(f,285,293,301.5f,306.32f);
        float transfer=ss(297,306,f);
        auto contact=[&](float bearing,float offset){
            float t=PI*.5f+bearing;
            auto raw=shellwork::capPoint(t,{.491f,.0021f,0.f},4);
            return sh.at(raw*sh.D)+sh.f()*offset;
        };
        c.tipBig=contact(.096f-.027f*transfer,.0081f);
        c.tipSmall=contact(-.321f-.261f*transfer,.0084f);
        c.bigWeight=gripA;c.smallWeight=gripB;
        c.eyes*=1-.42f*pulse(f,291,302,308,316);
        c.feelers*=1-.41f*pulse(f,287,296,304,315);
        float load=ss(304,311,f);
        c.attachment=mix(c.attachment,sh.p,load);
        c.aperture=sh;
        c.axis=un(mix(c.axis,sh.f(),load));
        if(f>=309){c.home=0;c.twist=0;}
        float close=ss(312.7f,321.45f,f),wake=ss(354.5f,365.76f,f);
        c.emerge=c.extension=1.f-close+.077f*ss(346,352,f)+.923f*wake;
        c.legs=(1.f-ss(314.5f,320.7f,f))+.132f*ss(343,349,f)+.868f*ss(348,359,f);
        c.feelers*=1.f-pulse(f,308,317,336.5f,343);
        c.eyes*=1.f-pulse(f,310,317,344.5f,352.25f);
        c.withdrawal=1-c.emerge;
    }
    c.reach=max(c.bigWeight,c.smallWeight);
    c.claw=c.majorWeight=c.bigWeight;c.smallTarget=c.tipSmall;c.majorTarget=c.tipBig;
    return b;
}
} // namespace lowtide
inline Blocking flightPath(float seconds){return lowtide::blocking(min(16.55f,seconds)*24.f);}
