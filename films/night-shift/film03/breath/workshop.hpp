#pragma once
#include "contact.hpp"

struct Workshop {
    Mix &m;Random hands{0x7061706572616e64ULL};

    // A paper-backed block, an uncovered table and a small hard seal transmit
    // different force histories to the same bench. Only the bench's two
    // longest-lived modes are independent of the hand and the object.
    void wood(double at,double v,double pan,double scale=1.,double hard=.36){
        using namespace contact;
        Random r(hands.bits());double f=r.between(.969,1.033)*scale;
        double touch=(.00132-.00079*hard)*r.between(.91,1.12);
        double split=r.between(.0017,.0048),late=r.between(.0062,.0121);
        double free=.63+.63*hard;
        Ring table(116.,.051,.30),rail(192.,.032,-.24);
        Ring body(f*264.,.032*free,.42),rib(f*463.,.019*free,-.44);
        Ring face(f*689.,.015*free,.37),hollow(f*1049.,.010*free,.33);
        Ring tooth(f*1569.,.008,-.29),rim(f*2276.,.005,.21);
        Ring cross(f*328.,.018*free,.21),hardEdge(3310.,.012,.038);
        Band dust(1290.*f,.83),pulp(484.*f,1.1),lid(3160.,.75);
        Low soft(3900.+hard*3000.);
        m.source(at,.40,pan,.043*v,Bus::Studio,.28,[&](double t){
            double p=press(t,touch),corner=press(t-split,.76*touch),tail=press(t-late,touch*.85);
            double faceForce=.89*p+(.32+.11*hard)*corner+.13*tail;
            double endGrain=p-.53*corner+.21*tail;
            double bench=table(faceForce)+rail(faceForce);
            double plank=body(faceForce)+rib(endGrain)+face(faceForce)+hollow(endGrain)+cross(endGrain);
            double point=tooth(endGrain)+rim(faceForce)+hardEdge(endGrain);
            double n=r.noise(),grit=colour(dust,n)*.17+colour(lid,n)*(.032+.053*hard);
            double rub=colour(pulp,n)*.11*std::exp(-t/.025);
            double attack=std::exp(-t/.0057)+.42*bell(t,split,.0019)+.17*bell(t,late,.0017);
            return soft(bench+plank+point+grit*attack+rub)*window(t,.40,.00052,.091);
        });
    }
    // A small broadside flex before the finer individual fibres catch.
    void paper(double at,double len,double v,double pan,double speed=1.){
        using namespace contact;
        Random r(hands.bits()),motion(hands.bits());FibreGrains grain;
        Band panel(216.*speed,1.32),bow(469.*speed,1.),tooth(1590.*speed,.71);
        Low shade(4450.*speed),gesture(24.);
        double middle=r.between(.21,.52),second=r.between(.53,.83);
        double w1=r.between(.115,.26),w2=r.between(.07,.18),k=r.between(.21,.74);
        m.source(at,len,pan,.021*v,Bus::Studio,.13,[&](double t){
            double u=t/len,p=.13+.77*bell(u,middle,w1)+k*bell(u,second,w2);
            p*=clamp(.94+gesture(motion.noise())*6.,.37,1.46);
            if(r.unit()<dt*(51.+201.*p)*speed)grain.fire(r,.22+.54*p,speed*.9);
            double x=grain.tick(),n=r.noise();
            double air=.17*colour(panel,n)+.12*colour(bow,n)+.043*colour(tooth,n);
            return shade(.65*x+air)*window(t,len,min(.047,len*.26),min(.094,len*.32))*p;
        });
    }
    void tension(double at,double len,double v,double pan){
        using namespace contact;
        Random r(hands.bits());Band strain(601.,1.35),fibre(2120.,1.5);Low edge(5300.);FibreGrains grain;
        m.source(at,len,pan,.022*v,Bus::Studio,.105,[&](double t){
            double u=t/len,lift=.08+.52*sq(u)+.34*bell(u,.62,.072)+.38*bell(u,.88,.05);
            if(r.unit()<dt*(29.+192.*lift))grain.fire(r,.58,.77+.56*u);
            double n=r.noise();
            return edge(.74*grain.tick()+.093*colour(strain,n)+.049*colour(fibre,n))
                *lift*window(t,len,.05,.055);
        });
    }
    void tear(double at){
        using namespace contact;
        // A first split, the soft area of wet ink, then the tough far margin.
        // The crackling front accelerates. Two separate loose edges follow it.
        Random r(hands.bits()),speed(hands.bits());FibreGrains fibre;
        Band rasp(1660.,.97),hair(3480.,1.08),sheet(318.,1.53),panel(258.,1.12);
        Low irregular(61.),shade(6620.);double fold=0;
        const double len=.447;
        m.source(at,len,-.04,.032,Bus::Studio,.21,[&](double t){
            double u=t/len;
            double p=.31+.77*bell(t,.028,.024)+.57*bell(t,.133,.046)+.79*bell(t,.242,.071)
                      +.91*bell(t,.355,.018);
            p*=clamp(.94+irregular(speed.noise())*6.,.22,1.47);
            fold*=.994;
            if(r.unit()<dt*(216.+609.*p)){
                fibre.fire(r,r.between(.34,.85),1.37-.71*u);
                fold+=r.noise()*.26;
            }
            double n=r.noise(),x=fibre.tick();
            double tooth=.118*colour(rasp,n)+.063*colour(hair,n);
            double arc=.073*colour(sheet,n)+.31*panel(fold*.19);
            return shade(.46*x+tooth+arc)*window(t,len,.0044,.093)*p;
        });
        paper(at+.314,.22,.32,-.22,1.15);
        paper(at+.372,.27,.27,.21,.89);
    }
    void lift(double at,double v,double pan){
        Random tack(hands.bits());
        double duration=tack.between(.162,.26);
        Adhesion{m}.draw(tack,at,duration,v,pan,false);
        paper(at+.048,.19,.26*v,pan,.83);
    }
    void seal(double at){
        // A short, hard edge through the damp sheet. The small stone has
        // no hollow underside and stays planted as she presses the seal in.
        using namespace contact;
        Random r(hands.bits());
        Ring table(116.,.051,.33),rail(192.,.032,-.29);
        Ring slab(492.,.011,.35),bevel(2040.,.0061,-.24),chip(3630.,.0078,.17);
        Band cushion(389.,.96),dust(1420.,1.08),tooth(3510.,1.35);Low shade(6210.);
        m.source(at,.35,.18,.038,Bus::Studio,.23,[&](double t){
            double q=press(t,.00034)-.33*press(t-.00132,.00039);
            double p=press(t-.0003,.00169)+.29*press(t-.00569,.00141);
            double n=r.noise();
            double dint=.16*colour(cushion,n)*std::exp(-t/.015);
            double bite=(.14*colour(dust,n)+.074*colour(tooth,n))*std::exp(-t/.0041);
            return shade(table(p)+rail(p)+slab(p)+bevel(q)+chip(q)+dint+bite)*window(t,.35,.00021,.080);
        });
        paper(at+.022,.215,.22,.14,.78);
    }
    void cord(double at,double len){
        using namespace contact;
        Random r(hands.bits());Band silk(1290.,.94),knot(2570.,1.1),cloth(528.,.76);
        Low pressure(19.),shade(3400.);
        double peak=r.between(.23,.55),slip=r.between(.61,.83);
        m.source(at,len,.15,.0041,Bus::Studio,.10,[&](double t){
            double n=r.noise(),u=t/len,p=.78*bell(u,peak,.20)+.31*bell(u,slip,.075);
            double rub=colour(cloth,n)*.31+colour(silk,n)*.19+colour(knot,n)*.071;
            return shade(rub)*window(t,len,.036,.12)*p*clamp(.91+pressure(r.noise())*7.,.4,1.42);
        });
    }
};
inline void workshop(Mix &m){
    if(!m.use("studio"))return;
    Workshop w{m};const auto &c=m.picture;
    w.paper(c.at(1.30),.42,.13,-.30,.7);w.paper(c.at(5.22),.31,.14,.31,.7);
    w.paper(c.at(7.16),.78,.50,-.18,.92);
    w.tension(c.local(7,41),.56,.85,0.);
    w.tear(c.local(7,56));
    w.paper(c.at(9.96),.43,.43,-.21);w.paper(c.at(10.26),.49,.49,.24);
    w.paper(c.local(7,92),.38,.66,-.19,.85);w.wood(c.local(7,92)+.014,.118,-.19,.78,.16);
    w.paper(c.local(7,99),.41,.57,.16,.93);w.wood(c.local(7,99)+.008,.091,.16,.81,.12);
    w.paper(c.at(11.39),.32,.25,.11,.70);

    // The hands catch the new sheet in the very same grip as the ruined one.
    w.paper(c.at(28.16),.78,.48,-.15,.92);w.paper(c.at(29.49),.41,.23,.21,.85);
    w.tension(c.local(28,67),.81,1.01,0.);
    w.tension(c.at(84.34),.61,.31,0.);
    w.paper(c.local(84,56),.50,.41,.02,.69);
    w.paper(c.at(87.51),.73,.43,-.17,.83);w.paper(c.at(88.49),.64,.32,-.11,.76);
    w.paper(c.local(84,125),.48,.59,-.07,.67);w.wood(c.local(84,125)+.012,.106,-.06,.79,.11);
    w.paper(c.at(89.66),.37,.24,.04,.74);
    w.cord(c.local(91,16),.73);w.cord(c.local(91,51),19./24.);
    w.seal(c.local(91,52));w.lift(c.local(91,73),.31,.14);
    w.cord(c.local(91,78),.43);
    w.paper(c.local(96,33),.21,.23,-.12,.72);
    w.wood(c.local(96,34),.74,-.12,1.,.28);w.lift(c.local(96,49),.72,-.12);
    w.paper(c.local(96,93),.17,.26,.11,.79);
    w.wood(c.local(96,94),.67,.11,1.02,.57);w.lift(c.local(96,108),.67,.11);
    w.paper(c.at(103.03),.39,.15,-.25,.64);w.paper(c.at(106.42),.43,.13,.30,.63);
}
