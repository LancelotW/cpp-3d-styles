#include "polisher.h"
#include "polisher_case.h"
#include "polisher_running.h"
#include "polisher_signal.h"

void polisher(Scene& s,float t) {
    using namespace officina;
    Pose p=automatic64::pose(t);
    int level=(s.shot=="notice"||s.shot=="polish"||s.shot=="passenger")?2:
        (s.shot=="reach"||s.shot=="collect"||s.shot=="resign"||s.shot=="visitor")?1:0;
    Jig rigid(s,p,false,level),body(s,p,true,level);
    s.shadow(rigid.o,.494f,.485f,.72f);
    wheels(rigid,p,t);
    for(int h:{-1,1}){mop(rigid,h,p);brushWear(rigid,h);}
    pickup(rigid,p);
    chassis(body);
    caseWear(body);
    radiator(body);
    wingedEmblem(body);
    handle(body);
    service(body);
    indicator(body,p);
}
