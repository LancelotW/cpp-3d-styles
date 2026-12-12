#pragma once
#include "gazette.h"
#include "../wire/twins/officers.h"
#include "sergeant.h"
#include "lean.h"
#include "bearing.h"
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
        double raise=bell(t,21.756,22.603,24.96,26.0);
        if(raise<=0)return;
        double first=bell(t,22.668,22.989,23.091,23.508);
        double second=bell(t,23.622,23.913,24.074,24.632);
        double beck=.806*first+second;
        V dir=o.F*(.74-.87*beck)+Y*(.38+.56*beck)-o.S*.17;
        pose(a+o.F*(.485-.115*beck)-o.S*(.192-.021*first)+Y*(.103+.072*beck+.019*second),
            dir,-Y*.83+o.S*.23+o.F*.61,-Y-o.S*.33,raise,.81-.47*beck,.07+.67*beck);
    }

}
inline Officer cast(const Frame& frame,const Page& page,int who){
    Frame phase=frame;
    bool captain=who==0;
    if(page.shot==Hush){
        Officer o(who!=1,frame);
        if(who==2){o.scale=.987;o.mass=1.065;}
        if(captain)beat::roof::sergeant(o,page);
        else beat::roof::partners(o,page,who);
        return o;
    }
    // Do not inherit the leading officer's walking cycle in the
    // last wide shot. The caller stays on the prints from his last call.
    if(who==2)phase.t=100.68+.141*(std::min(52.5,page.time)-48.);
    Officer o(who!=1,phase);
    if(who==2){
        watch::place(o,{45.76,northDeck,2.162},-.486,.987);o.mass=1.065;
    }
    if(captain)gesture(o,page);
    if(page.series())return o;
    beat::menBehind(o,page,who);
    beat::observe(o,page,who);
    beat::posture(o,page,who);
    return o;
}
}
