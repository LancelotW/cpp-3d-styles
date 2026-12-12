#pragma once
#include "players.h"

namespace gazette::beat {
// Project the same knuckles and faltering thumb as in the drawing onto
// the metal cap. The shadow maps and the halftone are the rooftop's own.
inline void silhouette(Relief& caster,const Litho& d){
    const Officer& o=d.o;
    double k=o.scale;
    caster.pipe(o.hip-o.B*.059,o.neck-o.B*.087,.154*o.mass,.187);
    caster.pipe(o.neck-o.B*.076,o.face+o.head.v*.037,.079*k,.071*k);
    caster.pipe(o.face-o.head.v*.077,o.face+o.head.v*.085,.074*k,.083*k);
    caster.box(o.head,{0,.091,.006},{.199,.060,.226});
    caster.box(o.head,{0,.037,.112},{.151,.014,.099});
    for(int i=0;i<2;i++){
        auto& l=o.leg[i];
        caster.pipe(l.hip,l.knee,.089*k,.076*k);
        caster.pipe(l.knee,l.ankle,.075*k,.067*k);
        caster.pipe(l.heel+Y*.041,l.toe+Y*.03,.052,.044);
        Palm v(d,i);
        auto& h=o.hand[i];
        V shoulder=h.anchor;
        V seam=mix(shoulder,h.elbow,.686);
        V flex=mix(h.elbow,h.wrist,.354);
        caster.pipe(shoulder-o.B*.002,seam,.082*v.bulk,.073*v.bulk);
        caster.pipe(seam,h.elbow,.054*v.bulk,.042*v.bulk);
        caster.pipe(h.elbow,flex,.044*v.bulk,.046*v.bulk);
        caster.pipe(flex,h.wrist,.046*v.bulk,.025*v.bulk);
        constexpr int n=std::size(Palm::metacarpus);
        V bones[n][13];
        for(int k=0;k<n;k++){
            for(int j=0;j<=12;j++){
                bones[k][j]=v.world(v.field(Palm::metacarpus[k],tau*j/12.));
                if(j&&k)caster.quad(bones[k-1][j-1],bones[k-1][j],bones[k][j],bones[k][j-1]);
            }
        }
        for(int j=0;j<5;j++){
            auto a=v.joint(j);
            double r=v.unit*a.diameter;
            caster.pipe(v.world(a.base),v.world(a.one),r,r*.923);
            caster.pipe(v.world(a.one),v.world(a.two),r*.916,r*.823);
            caster.pipe(v.world(a.two),v.world(a.tip),r*.864,r*.511);
        }
        if(v.radio)caster.box({h.wrist,v.r,v.d,v.n},{.011,.069,-.039},{.211,.045,.046});
    }
}
}
