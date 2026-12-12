#pragma once
#include "pickup.hpp"
#include "human.hpp"

namespace regret {
struct Props {
    Mix &m;
    Random hand{0x5265677265745061ULL};
    void pegTick(double at){
        using namespace contact;
        Random r(hand.bits());
        Ring peg(841.,.012,.30),rim(1654.,.008,.18),cavity(422.,.016,-.23);
        Band grain(829.,1.22),nick(2390.,.91);Low top(5170.);
        m.source(at,.17,.14,.024,Bus::Studio,.14,[&](double t){
            double p=press(t,.00041)+.34*press(t-.00237,.00048);
            double n=r.noise();
            double drag=.12*colour(grain,n)*std::exp(-t/.016)+.155*colour(nick,n)*std::exp(-t/.005);
            return top(peg(p)+rim(p)+cavity(p)+drag)
                *window(t,.17,.00044,.055);
        });
    }
    // A brief rub as the peg slides the last few millimetres into the hole.
    void slide(double at,double len){
        using namespace contact;
        Random r(hand.bits());Band wall(682.,1.39),tip(1590.,1.7);Low shade(2900.);
        m.source(at,len,.13,.013,Bus::Studio,.10,[&](double t){
            double n=r.noise(),u=t/len;
            double edge=.55*bell(u,.27,.16)+.82*bell(u,.74,.21)+.32*bell(u,.88,.074);
            return shade(.19*colour(wall,n)+.11*colour(tip,n))*edge*window(t,len,.011,.017);
        });
    }
    void rub(double at,double len,double level,double pan,bool returnStroke){
        using namespace contact;
        Random r(hand.bits()),motion(hand.bits());FibreGrains fibres;
        Low body(3560.),vary(31.),pressure(11.);
        Band pulp(returnStroke?577.:413.,1.42),edge(returnStroke?1470.:1160.,.98),skin(221.,.91);
        m.source(at,len,pan,.020*level,Bus::Studio,.105,[&](double t){
            double u=t/len;
            // A short push and a more forceful recovery. A sticky patch
            // slows the wrist halfway through the second scrub.
            double stroke=returnStroke?
                .73*bell(u,.215,.19)+1.12*bell(u,.63,.23)+.27*bell(u,.85,.061):
                .87*bell(u,.45,.32)+.24*bell(u,.72,.12);
            double drive=clamp(.94+pressure(motion.noise())*5.6,.47,1.24);
            double chatter=clamp(.96+vary(motion.noise())*5.9,.39,1.54);
            if(r.unit()<dt*(77.+218.*stroke))fibres.fire(r,.42,.48+.38*u);
            double n=r.noise(),x=fibres.tick();
            double drag=.24*colour(skin,n)+.21*colour(pulp,n)+.085*colour(edge,n);
            return body(.53*x+drag*chatter)*drive*stroke*window(t,len,.024,.063);
        });
    }
    void flick(double at){
        using namespace contact;
        Random r(hand.bits());Ring flap(163.,.019,.32),fold(654.,.009,-.26);
        Band sheet(970.,.72),edge(2450.,.84);Low top(4100.);
        m.source(at,.23,.30,.028,Bus::Studio,.115,[&](double t){
            double n=r.noise(),p=press(t,.0011)-.62*press(t-.018,.00072);
            double tip=.25*colour(sheet,n)+.12*colour(edge,n);
            return top(flap(p)+fold(p)+tip*std::exp(-t/.031))*window(t,.23,.0012,.045);
        });
    }
};

inline void perform(Mix &m){
    if(!m.use("studio"))return;
    const auto &c=m.picture;
    auto f=[&](int frame){return c.local(12,frame);};
    LooseHandle gesture{m};Workshop paper{m};Props props{m};
    paper.hands=Random(0x426c6f7474657246ULL);
    // The flat impression is controlled. During the mistake we hear the
    // socket give, a corner strike, an open face, then the returning cleat.
    gesture.cuff(f(6),.65,.46);paper.paper(f(11),.33,.19,-.1,.76);
    gesture.cuff(f(33),.62,.32);paper.wood(f(50),.76,-.12,1.,.38);
    paper.paper(f(51),.18,.31,-.09,.73);paper.lift(f(63),.72,-.12);
    gesture.cuff(f(70),.62,.44);gesture.strain(f(89),c.at(5./24.));
    gesture.plugPop(f(94));gesture.cuff(f(94)+.014,.215,.82);
    gesture.edgeKnock(f(97));paper.wood(f(98),1.,.11,.97,.91);
    gesture.flatContact(f(98));paper.paper(f(98)+.015,.22,.65,.12,.91);
    paper.wood(f(102),.29,.13,1.03,.69);
    // The empty hand remains suspended for a beat. Her sleeve and the
    // printmaker's exhale fall together. The first attempt misses the hole.
    human::intake(m,c.at(16.83),c.at(.32),.35);
    human::sigh(m,f(129),c.at(29./24.),.72);
    gesture.cuff(f(135),.50,.25);gesture.cuff(f(153),.45,.39);
    props.pegTick(f(164));gesture.cuff(f(165),.26,.38);
    props.slide(f(174),c.at(3./24.));gesture.reseat(f(177));paper.wood(f(177)+.001,.27,.13,.99,.44);
    paper.lift(f(188),.94,.13);gesture.cuff(f(195),.62,.61);
    paper.wood(f(212),.62,.52,.98,.82);
    paper.wood(f(212)+.049,.11,.49,1.01,.77);
    human::intake(m,c.at(21.34),c.at(.48),.13);
    // She leans in. Keep the two rubs distinct from the much slower peel.
    gesture.cuff(f(245),.50,.41);paper.paper(f(245),.69,.49,.30,.85);
    paper.paper(f(263),.31,.47,.13,.79);paper.wood(f(267),.176,.13,.75,.06);
    props.rub(f(277),c.at(7.5/24.),.86,.10,false);
    props.rub(f(290),c.at(8.5/24.),.99,.08,true);
    Adhesion{m}.draw(Random(props.hand.bits()),f(305),c.at(15./24.),.96,.12,true);
    paper.paper(f(305),c.at(15./24.),.39,.12,.76);
    paper.paper(f(318),.28,.23,.28,.74);
    // The shadow stills as the reverse comes into focus. Leave the pause.
    gesture.cuff(f(340),.35,.48);props.flick(f(345));
    paper.paper(f(345),.22,.63,.30,1.19);
    paper.paper(f(356),.37,.55,.45,.84);
    paper.wood(f(356)+.016,.055,.45,1.07,.25);
    // When the same hand returns the sleeve follows the deliberate lift,
    // works across the print and sweeps out of the light.
    gesture.cuff(c.local(96,4),.93,.27);
    gesture.cuff(c.local(96,55),1.21,.35);
    gesture.cuff(c.local(96,111),.91,.41);
}
}
