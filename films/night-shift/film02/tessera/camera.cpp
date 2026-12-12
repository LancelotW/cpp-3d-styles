#include "continuity.h"
#include "polisher_case.h"
#include "running.h"
#include "polisher_signal.h"

void polisher(Scene&s,float t){
    using namespace officina;
    Pose p=tessera::machine(t);
    int level=s.shot=="place"?2:1;
    Jig rigid(s,p,false,level),body(s,p,true,level);
    s.shadow(rigid.o,.494f,.485f,.72f);
    wheels(rigid,p,t);
    for(int h:{-1,1}){mop(rigid,h,p);brushWear(rigid,h);}
    pickup(rigid,p,t);
    chassis(body);caseWear(body);radiator(body);wingedEmblem(body);
    handle(body);service(body);indicator(body,p);
}
namespace solaire {
float startTime(const string&shot){
    return shot=="place"?78.f:shot=="carpet"?82.f:shot=="inspection"?89.f:-1.f;
}
Stage blocking(const string&shot,float t){
    using namespace tessera;
    using automatic64::timing::drive;
    Stage a{};a.t=t;a.shot=shot=="place"?0:shot=="carpet"?3:5;
    auto m=machine(t);a.machine={m.x,0,m.z};a.yaw=m.yaw;a.light=m.light;
    auto b=automatic64::glass(m);a.signal={b.x,b.y,b.z};
    a.signalAxis=norm(V(sin(m.yaw+m.turret),-.399,-cos(m.yaw+m.turret)));
    Camera& c=a.cam;
    if(shot=="place"){
        float approach=step(78.f,80.16f,t);
        V on=floorAt(jewel,-fringe-.137f,.020f);
        c.eye=on+V(.092f-.023f*approach,.319+.009f*approach,.346-.009*approach);
        c.look=on+V(.010+.033*approach,-.004,0);
        c.field=46.35f;
        c.focus=dot(floorAt(jewel,-fringe-.065f,.013f)-c.eye,norm(c.look-c.eye));
        c.blur=.0073f;c.expose=1.012f;
    }else if(shot=="carpet"){
        // A two-axis crane riding above the fringe. The first lift belongs
        // to the machine, the second half to the room. The plan stops dead
        // square while the drive and its independent pointer finish turning.
        float g=(t-82)*24.f;
        V on=october::spline(g,{{-5,{jewel,.52,-1.54}},
            {0,{jewel,.594,-1.56}},{24,{1.55,1.486,-1.85}},
            {42,{1.228,2.016,-1.79}},{60,{.76,2.451,-1.549}},
            {80,{.337,3.032,-1.081}},{103,{.052,3.659,-.617}},
            {124,{0,3.868,-.561}}});
        V dolly=october::spline(g,{{-5,{.491,1.26,52.2}},{0,{.526,1.23,53.8}},
            {24,{.782,1.07,59.8}},{42,{.708,.869,63.75}},
            {60,{.502,.574,70.3}},{80,{.238,.273,79.2}},
            {103,{.065,.051,88.4}},{124,{.00017,0,93.37}}});
        float focus=october::spline(g,{{0,{.062}},{22,{.151}},{44,{.132}},
                                 {78,{.045}},{124,{.006}}}).x;
        // Give the handle air during the first turn. This is a move
        // along the crane's optical bearing, so there is no screen pan.
        float lead=october::spline(g,{{0,{0}},{8,{.018}},{18,{.106}},
            {25,{.139}},{41,{.206}},{54,{.161}},{66,{.141}},
            {80,{.156}},{96,{.177}},{104,{.147}},{114,{.055}},{124,{0}}}).x;
        c.look=floorAt(on.x+sinf(dolly.y)*lead,on.z-cosf(dolly.y)*lead,focus);
        c.eye=c.look+V(dolly.x*cosf(dolly.y),on.y-focus,dolly.x*sinf(dolly.y));
        c.field=dolly.z;
        c.blur=lerp(.0053f,.002f,step(0,68,g));c.focus=length(c.look-c.eye);
        c.expose=lerp(1.012f,.974f,step(0,64,g));
    }else{
        c={{5.62,1.26,axis},{-3.9,1.26,axis},58.14f,6.56f,.005f,1.15f,-.072f};
    }
    return a;
}
void addActors(Scene&s,float t){
    s.machineStart=int(s.faces.size());
    polisher(s,t);s.machineEnd=int(s.faces.size());
    tessera::garden(s,t);
}
}
