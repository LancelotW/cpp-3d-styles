#pragma once
#include "gazette.h"
#include "../wire/twins/officers.h"
#include "sergeant.h"
#include "lean.h"
namespace gazette {
using wire::twins::Officer;
inline void gesture(Officer& o,const Page& page){
    using namespace wire::twins;
    if(!o.captain)return;
    double t=page.time;
    auto& hand=o.hand[0];
    V a=hand.anchor;
    auto pose=[&](V target,V tip,V sky,V hint,double k,double spread,double fold){
        auto& h=hand;
        V q=mix(h.wrist,target,k);
        V d=norm(mix(norm(h.tip-h.wrist),norm(tip),k));
        V u=norm(mix(h.up,norm(sky),k));
        if(len(q-a)>.598)q=a+norm(q-a)*.598;
        V oldPlane=norm(h.elbow-(h.wrist+a)*.5);
        hint=norm(mix(oldPlane,norm(hint),k));
        h.wrist=q;h.palm=q+d*.067;h.tip=q+d*.166;
        h.up=norm(u-d*dot(u,d));h.elbow=hinge(a,q,hint,.311,.293);
        h.fold=mix(h.fold,fold,k);h.spread=mix(h.spread,spread,k);h.style=Extend;
    };
    if(page.shot==Beckon){
        double raise=bell(t,21.78,22.68,25.08,26.0);
        if(raise<=0)return;
        double beck=bell(t,22.71,23.02,23.12,23.57)+bell(t,23.68,23.97,24.09,24.58);
        V dir=o.F*(.74-.87*beck)+Y*(.38+.56*beck)-o.S*.17;
        pose(a+o.F*(.493-.112*beck)-o.S*.187+Y*(.078+.087*beck),
            dir,-Y*.83+o.S*.23+o.F*.61,-Y-o.S*.33,raise,.81-.47*beck,.07+.67*beck);
    }
    if(page.shot==Hush){
        // One unhurried breath, then the same hand turns to the men.
        // No speech is needed. The palm arrests the commotion and lowers.
        double look=bell(t,48.03,48.78,50.87,52.19);
        double lift=bell(t,48.08,48.94,50.96,52.27);
        double down=smooth(49.18,49.72,t)-.168*bell(t,49.72,50.12,50.32,50.87);
        double yaw=-1.419*look;
        auto b=o.head;
        o.head.u=b.u*std::cos(yaw)-b.w*std::sin(yaw);
        o.head.w=b.w*std::cos(yaw)+b.u*std::sin(yaw);
        o.chin=o.head.p(0,-.099,.079);o.top=o.head.p(0,.197,.031);
        if(lift>0){
            V wrist=a+o.F*(.171-.236*down)-o.Rt*(.348+.141*down)+Y*(.191-.308*down);
            V direction=Y*(1.0-.973*down)-o.Rt*(.12+.94*down)+o.F*.094;
            V back=o.F*.91+o.Rt*(.15-.15*down)+Y*(.11+1.41*down);
            pose(wrist,direction,back,-Y-o.Rt*.27-o.F*.149,lift,1.16-.611*down,.079+.171*down);
        }
    }
}
inline Officer cast(const Frame& frame,const Page& page,int who){
    Frame phase=frame;
    bool captain=who==0;
    if(who==0&&page.shot==Hush)phase.t=watch::retreat(page.time);
    if(who==1&&page.shot==Hush){
        double t=page.time;
        phase.t=t<49.18?119.67+.35*smooth(48.,49.18,t):
                120.02+1.78*smooth(49.18,50.13,t)+.71*smooth(50.13,52.5,t);
    }
    if(who==2)phase.t=100.68+.141*(page.time-48.);
    Officer o(who!=1,phase);
    if(who==2){
        watch::place(o,{45.76,northDeck,2.162},-.486,.987);o.mass=1.065;
        watch::caller(o,page.time,page.shot==Hush);
    }
    if(captain&&page.shot==Hush)watch::lean(o,page.time);
    if(captain)gesture(o,page);
    return o;
}
}
