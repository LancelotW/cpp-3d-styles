#pragma once
#include "workshop.hpp"

// Contact with the loose peg and the cotton cuff carried by the same hand.
struct LooseHandle {
    Mix &m;Random detail{0x736c69702d706567ULL};
    static double energy(Band &b,double x){return b(x)*sqrt(3./b.a);}

    void strain(double at,double length){
        using namespace contact;
        Random r(detail.bits());FibreGrains fibre;
        Band wood(812.,1.61),pinch(1490.,3.43),edge(2640.,1.53);
        Low shade(4380.),pressure(35.);
        double slip=0;
        m.source(at,length,.105,.019,Bus::Studio,.105,[&](double t){
            double u=clamp(t/length),p=.21+.63*u*u+.66*bell(u,.37,.075)+.48*bell(u,.79,.05);
            if(r.unit()<dt*(63.+339.*p)){
                fibre.fire(r,r.between(.32,.78),.54+u*.34);
                slip+=r.between(.16,.53);
            }
            slip*=.994;
            double n=r.noise();
            double creak=.22*colour(wood,n)+.105*colour(pinch,n)+.041*colour(edge,n);
            double drive=clamp(.83+pressure(r.noise())*6.,.4,1.33);
            return shade(.67*fibre.tick()+creak*(.23+slip))*p*drive*window(t,length,.022,.004);
        });
    }
    void plugPop(double at){
        Random r(detail.bits());Band splinter(1920.,.91),grain(4170.,.83);Low shade(7300.);
        Mode socket(823.,.010,.36,.14),wood(1771.,.005,.24,-.18),edge(3529.,.003,.11,.22);
        m.source(at,.13,.11,.0315,Bus::Studio,.09,[&](double t){
            double n=r.noise();
            double crack=(.24*energy(splinter,n)+.085*energy(grain,n))*exp(-t/.0033);
            return shade(socket()+wood()+edge()+crack)*smooth(t/.00038)*smooth((.13-t)/.025);
        });
    }
    void cuff(double at,double length,double strength){
        using namespace contact;
        Random r(detail.bits());
        double centre=r.between(.26,.58),wrinkle=centre+r.between(.14,.31);
        double width=r.between(.15,.25),speed=r.between(.85,1.13);
        Band cloth(258.*speed,.87),weave(663.*speed,.99),thread(1380.*speed,1.1);
        Low shade(2580.),pressure(19.),burr(67.);
        m.source(at,length,.22,.016*strength,Bus::Studio,.075,[&](double t){
            double n=r.noise(),u=t/length;
            double fold=bell(u,centre,width),seam=bell(u,wrinkle,.116);
            double bend=.83*fold+.31*seam+.09*bell(u,.25,.27);
            double force=clamp(.86+pressure(r.noise())*8.,.36,1.36);
            double air=.14*colour(cloth,n)+.085*colour(weave,n);
            double grit=(.018+.017*seam)*colour(thread,n)*clamp(1.+burr(r.noise())*7.,.2,1.8);
            return shade(air+grit)*bend*force*window(t,length,.054,min(.081,length*.28));
        });
    }
    void edgeKnock(double at){
        Random r(detail.bits());Band hard(2160.,.94);Low shade(6100.);
        Mode edge(704.,.010,.27,.08),cleat(1507.,.005,-.20,.21),grain(3219.,.003,.12,-.19);
        m.source(at,.15,.105,.026,Bus::Studio,.11,[&](double t){
            return shade(edge()+cleat()+grain()+.18*energy(hard,r.noise())*exp(-t/.0026))
                *smooth(t/.00030)*smooth((.15-t)/.026);
        });
    }
    void flatContact(double at){
        // The same block acquires a broader, harder contact when it escapes
        // the hand. This augments its original wood body, never a bass boom.
        Random r(detail.bits());Band face(807.,.66),grain(2420.,.75);Low shade(6200.);
        Mode board(108.,.025,.24,.16),faceMode(309.,.013,-.31,.21),edge(724.,.008,.23,-.14);
        m.source(at,.26,.11,.021,Bus::Studio,.13,[&](double t){
            double n=r.noise();
            double broad=(.31*energy(face,n)+.16*energy(grain,n))*exp(-t/.0062);
            return shade(board()+faceMode()+edge()+broad)*smooth(t/.00056)*smooth((.26-t)/.043);
        });
    }
    void reseat(double at){
        Random r(detail.bits());Band friction(1730.,.82);Low shade(4200.);
        Mode socket(281.,.012,.51,.09),peg(683.,.007,-.33,.24),grain(1471.,.004,.14,-.13);
        m.source(at,.18,.13,.024,Bus::Studio,.085,[&](double t){
            return shade(socket()+peg()+grain()+.17*energy(friction,r.noise())*exp(-t/.0037))
                *smooth(t/.00075)*smooth((.18-t)/.033);
        });
    }
};

// Only the archived previous-render.cpp calls this earlier cut.
inline void slipPickup(Mix &m){
    if(!m.use("studio"))return;
    const auto &c=m.picture;
    // No other studio event occupies this region. Keeping the complete
    // original workshop pass preserves every later hand's random sequence.
    const int begin=max(0,samples(c.local(20,89)));
    const int end=min(m.n,samples(c.local(20,152)));
    std::fill(m.studio.begin()+begin,m.studio.begin()+end,Stereo{});

    LooseHandle f{m};Workshop block{m};
    // These 26 draws are the original workshop's per-event seeds before its
    // second impact. Reuse the same block body, settling sound and ink tack.
    for(int i=0;i<26;i++)block.hands.bits();
    f.strain(c.local(20,89),c.at(5./24.));
    f.plugPop(c.local(20,94));f.cuff(c.local(20,94)+.014,.150,.62);
    f.edgeKnock(c.local(20,97));
    block.wood(c.local(20,98),1.03,.11,.94);
    f.flatContact(c.local(20,98));
    block.wood(c.local(20,102),.21,.13,1.10);
    f.reseat(c.local(20,120));
    block.lift(c.local(20,126),.75,.13);
    f.cuff(c.local(20,126)+.043,.30,.40);
}
