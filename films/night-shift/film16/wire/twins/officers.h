#pragma once
#include "visage.h"
#include "relief.h"
namespace wire::twins {
inline void Cut::cap()const{
    Basis b=o.head.off(0,.064,-.005).lean(leader?.031:-.044);
    b.u*=leader?1.:1.07;
    auto p=[&](double x,double y,double z){return b.p(x,y,z);};
    // Taut cylindrical band, loose eight-gore crown leaning into the wind.
    loft(b,{{-.005,.09,.109,.001},{.009,.094,.111,.001},{.048,.096,.113,.003}},patent,20,.83,.76);
    Ring top=ring(b,{.044,.098,.116,.002}),edge=ring(b,{.001,.095,.112,.001});
    Ring eave{p(.002,.071,.002),b.u*.119,b.w*.143+b.v*.027,.016};
    Ring ridge{p(-.001,.081,.002),b.u*.121,b.w*.145+b.v*.027,.014};
    Ring round{p(-.004,.097,.004),b.u*.106,b.w*.126+b.v*.023,.036};
    Ring point{p(-.003,.113,.016),b.u*.061,b.w*.082+b.v*.014,.032};
    Ring last{p(-.001,.117,.026),b.u*.008,b.w*.009,.0};
    join(top,eave,felt,17,.88);join(eave,ridge,felt,17,.93);
    join(ridge,round,felt,17,.91);join(round,point,felt,17,1.);
    join(point,last,felt,17,.95);
    s.plate(last.o,last.x,last.z,felt.day,12);
    auto low=[&](double a){return p(.089*sin(a),.002-.034*sq(cos(a)),.066+.119*cos(a));};
    auto high=[&](double a){return p(.095*sin(a),.002-.007*sq(cos(a)),.018+.087*cos(a));};
    auto A=low(-1.56),B=high(-1.56);
    for(int i=1;i<=22;i++){
        double a=mix(-1.56,1.56,i/22.);
        V P=low(a),Q=high(a);
        C k=std::sin(a)<-.11?patent.day:patent.shadow;
        c.quad(A,B,Q,P,k);
        c.line(A,P,.0064,patent.occlusion,.4);
        if(a<-.17&&a>-1.32)c.pen(A+b.v*.002,P+b.v*.002,.79,C(0xe1c593,.83),.58);
        A=P;B=Q;
    }
    trace(edge,-pi,pi,.85,patent.occlusion);
    trace(top,-pi,pi,.93,patent.occlusion);
    trace(eave,-pi,pi,.93,ink);
    trace(ridge,-2.621,.181,.69,C(0xdec997,.62));
    // Braided strap, shields, and a glint where the chain turns the corner.
    for(int j:{-1,1}){
        V a=p(.096*j,.025,.031);
        button(a,b.w,b.v,gilded.day,.01);
        c.line(a,p(.078*j,.016,.077),.0061,bronze);
        c.line(p(.078*j,.016,.077),p(.043*j,.012,.106),.0061,gilded.day);
        c.line(p(.043*j,.012,.106),p(0,.012,.116),.0061,gilded.day);
        c.nib(a,p(.048*j,.014,.105),.86,.3,cream,.58);
        if(detail)c.nib(ridge.p(j*1.281),point.p(j*1.309),.85,.18,patent.occlusion,.46);
    }
    V guard=p(0,.056,.132),u=b.u,v=b.v+b.w*.39;
    c.quad(guard-u*.023+v*.018,guard+u*.023+v*.018,guard+u*.021-v*.018,guard-u*.021-v*.018,gilded.day,.54);
    c.tri(guard-u*.021-v*.018,guard+u*.021-v*.018,guard-v*.034,gilded.day,.56);
    s.plate(guard+v*.008,u*.023,v*.021,gilded.day,10,.76);
    s.plate(guard+v*.004,u*.016,v*.014,bronze,9,.86);
    c.dot(guard+v*.005,.009,cream,1.);
    c.nib(guard-u*.019+v*.021,guard+u*.02+v*.021,1.24,.47,white,1.12);
}
inline void coverOfficer(Relief& caster,const Officer& o){
    double k=o.scale;
    caster.pipe(o.hip-o.B*.059,o.neck-o.B*.087,.169*o.mass,.209);
    caster.pipe(o.neck-o.B*.076,o.face+o.head.v*.037,.079*k,.077*k);
    caster.pipe(o.face-o.head.v*.077,o.face+o.head.v*.085,.079*k,.089*k);
    caster.box(o.head,{0,.136,.016},{.209,.077,.242});
    caster.box(o.head,{0,.046,.119},{.164,.018,.107});
    for(int i=0;i<2;i++){
        const auto& l=o.leg[i];
        caster.pipe(l.hip,l.knee,.089*k,.076*k);
        caster.pipe(l.knee,l.ankle,.075*k,.067*k);
        caster.pipe(l.heel+Y*.041,l.toe+Y*.03,.052,.044);
        auto& h=o.hand[i];
        caster.pipe(h.anchor-o.B*.002,h.elbow,.083*k,.075*k);
        caster.pipe(h.elbow,h.wrist,.074*k,.049*k);
        V back=h.up;
        V d=norm(h.tip-h.wrist),across=norm(cross(d,back));
        Basis hand{h.wrist,across,d,back};
        caster.box(hand,{.0,.05,-.004},{.079,.088,.038});
        for(int j=0;j<4;j++){
            double x=(j-1.5)*.02;
            auto tip=hand.p(x*(1.+.47*h.spread),.17-.0037*sq(j-1),-.014-h.fold*.041);
            caster.pipe(hand.p(x,.08,-.007),tip,.0096,.0071);
        }
        caster.pipe(hand.p(.035,.023,-.006),hand.p(.052,.083,-.021),.014,.009);
    }
}
inline void renderOfficers(const Studio& s){
    if(s.f.t<82.)return;
    for(bool primary:{true,false}){
        if(s.f.t<(primary?82.01:84.87))continue;
        Officer o(primary,s.f);
        if(s.collecting){coverOfficer(*s.relief,o);continue;}
        if(!s.seen(o.hip,1.286))continue;
        Cut painter(s,o);
        painter.paint();
    }
}
} // namespace wire::twins
