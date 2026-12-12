#pragma once
#include "../../dog/dog.hpp"
#include "paintbox.hpp"

namespace oils {
// An underpainting behind the two long touches of blue at the nape.
// The light is anchored on the blade, the coat on the collar. The two
// separate briefly as the shoulder folds to the floor or springs up.
inline void neck(CGContextRef g,const dog::Pose& pose) {
    const auto& m=pose.rig;
    if(m.front>=.27)return;
    dog::atelier::Bib outline(m);
    auto s=outline.s,n=outline.n;
    auto world=[&](dog::P v){auto p=pose.at(v);return V(p.x,p.y);};
    CGContextSaveGState(g);
    Pen p(g,{});
    double alpha=step(.27,.017,m.front);
    auto tone=dog::atelier::wetbox(dog::Style::Oil,m.wet);
    auto paint=[&](dog::P a,dog::P b,dog::P c,dog::P d){
        Arc rim{world(a),world(b),world(c),world(d)};
        Path q;q.M(rim.a).arc(rim).L(world(n(.04,-.007)))
            .Q(world(n(-.14,-.016)),world(s(-.033,-.047))).close();
        p.push();p.cut(q);
        p.sweep(world(n(-.14,-.14)),world(n(-.14,-.06)),
                {{0,C(tone.silk,alpha)},{.26,C(tone.blue,alpha)},{1.,C(tone.coal,alpha)}});
        V into=world(n(.0,.023))-world(n(.0,.0));
        for(int i=0;i<7;i++){
            Arc stroke=rim.section(.036+.016*i,.641+.039*i)+into*(.056+.217*i);
            p.slash(stroke,pose.c.g*(i%2?.0028:.0041),C(i%2?tone.silk:tone.light,.22*alpha));
        }
        p.pop();
    };
    double turn=dog::action::ease(.013,.371,m.front);
    auto follow=[&](dog::P a,dog::P b){return dog::action::mix(a,b,turn);};
    paint(follow(s(-.131,-.186),n(-.033,-.101)),follow(n(-.156,-.155),n(.037,-.084)),
          follow(n(.001,-.087),n(.074,-.095)),outline.crest());
    paint(s(-.049,-.189),n(-.109,-.143),n(.006,-.099),n(.128,-.106));
    CGContextRestoreGState(g);
}
} // namespace oils
