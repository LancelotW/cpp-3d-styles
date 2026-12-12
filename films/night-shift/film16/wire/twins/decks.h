#pragma once
#include "stone.h"
#include "roofworks.h"
namespace wire::twins {

struct Felt {
    const Tower& t;
    double birth;
    const Relief* relief;
    static C pigment(V p,double foot,const void* data){
        auto& b=*static_cast<const Felt*>(data);
        V v=b.t.grid().inverted(p);
        double u=v.x,w=v.z;
        double edge=hside-max(abs(u),abs(w));
        double key=birthOf(v,b.t.seed);
        double flap=smooth(.13,.006,foot);
        double r=7.8*noise(u*.245,w*.367,b.t.seed)+4.6*noise(u*1.63,w*1.47,b.t.seed+34);
        C k=mix(C(0x847b79),C(0xb8ab95),.43+.38*key);
        double seam=abs(centred((u+.187)/1.193))*1.193;
        double glue=stroke(seam,.011,foot+.0009);
        double step=abs(centred((w+2.77+6.91*int(std::floor((u+.187)/1.193)))/8.71))*8.71;
        double fold=stroke(step,.016,foot+.0013);
        k=add(k,r-17.*glue-11.*fold+5.*stroke(seam-.032,.016,foot+.002));
        if(flap>.005){
            double fleck=hash(int(floor(u*67.84)),int(floor(w*67.84)),b.t.seed)-.5;
            k=add(k,flap*(14.*fleck+6.*noise(u*13.9,w*13.,1841)));
        }
        if(edge<1.69){
            double tar=1.-smooth(.00,.69,edge-.21);
            k=mix(k,C(0x534b50),tar*.72);
            k=add(k,-16.*stroke(edge-1.12,.026,foot+.002));
        }
        return b.relief?b.relief->wash(k,p,foot):k;
    }
    static double birthOf(V v,int seed){return hash(int(floor((v.x+.187)/1.193)),int(floor((v.z+.47)/5.19)),seed+55);}
};
inline void deck(Studio& s,const Tower& t){
    if(s.eye.y<t.o.y-.017)return;
    if(!window(s.f,t.o,gridE*hside,Y*.38,gridN*hside))return;
    Felt f{t,hash(t.seed),s.relief};
    V n=gridE;
    for(int i=0;i<4;i++){
        V v=perp(n);
        V a=t.o+n*hside-v*hface,b=t.o+n*hside+v*hface,d=t.o+n*hface+v*hside;
        s.c.facet(a,b,t.o,Felt::pigment,&f);
        s.c.facet(b,d,t.o,Felt::pigment,&f);
        n=v;
    }
}
// Landing pads, stair bulkheads, the evaporator house and the plinths
// for the short roof derricks. Long cast shadows meet the roof felt.
inline void machineryDeck(Studio& s,const Tower& t){
    Roofer drawings(s,t);
    drawings.penthouse();
    drawings.skylights();
    drawings.gallery();
    drawings.hoist();
    drawings.service();
    drawings.worksite();
    drawings.crew();
    drawings.curb();
}
} // namespace wire::twins
