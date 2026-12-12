#pragma once
#include "mechanism.hpp"
#include "../beat/gazette.h"
#include "../beat/cues.h"
#include "../wire/performer/score.h"
#include "../wire/twins/blocking.h"

// Time on the wire is sometimes compressed. Place contacts on the actual
// screen clock, including the cut in the middle of the turn.
inline double onFilm(gazette::Shot shot,double mark){
    const auto& c=gazette::clocking[shot];
    return c.in+c.duration*(mark-c.start)/(c.end-c.start);
}

struct BodyFoley {
    Mix&m; Random r{1701974};
    // Work the cloth in the direction of travel, then drag the loose
    // material back across the seam. No stationary broadband layer.
    void cloth(double at,double length,double velocity,double pan,double clothPitch=1.){
        Random n(r.bits());
        double p=r.between(.804,1.13)*clothPitch;
        Band wool(446*p,1.24),fold(1160*p,1.07),nap(2450*p,1.36),edge(4690*p,1.05);
        Low shade(3260*p),dark(4120.*p),glove(650.);
        Band grain1(231.,1.81);
        double a=r.unit(),b=r.unit(),bump=r.between(.28,.46);
        double stop=r.between(.54,.83);
        double slow=r.between(.69,1.18),width=r.between(.146,.247);
        m.source(at,length,pan,.0081*velocity,Bus::World,.15,[&](double t){
            double x=n.noise(),u=t/length;
            double sweep=.84*exp(-sq((u-bump)/width))+.48*exp(-sq((u-stop)/(.197*slow)));
            double seam=exp(-sq((u-bump+.031)/.056))+.47*exp(-sq((u-stop-.011)/.04));
            double grain=.87+.17*wave(11.734*t*slow+a)+.107*wave(29.13*t+b)+.052*wave(76.1*t-.31);
            double rub=.126*norm(wool,x)+.085*norm(fold,x)+.049*norm(nap,x);
            double creak=glove(.082*norm(grain1,x))*(.61+.39*seam);
            double bright=.039*norm(edge,x);
            return dark(shade(((rub+creak)*sweep+bright*seam)*grain))*window(u,1.,.213,.291);
        });
    }
    // Skin on the shoe wrinkles where it bears on the strand. Damped
    // modes in the leather are short, the cable rings beyond the contact.
    void shoe(double at,double pressure,double pan,double roll=.043){
        Random n(r.bits());
        double k=r.between(.907,1.105);
        Mode pad(184*k,.013,.12),sole(318*k,.010,.073),toe(503*k,.008,.028);
        Band leather(451*k,1.41),edge(1192*k,1.06),scuff(2615*k,1.39),weight(197*k,1.85);
        Low shade(5080.);
        m.source(at,.28,pan,.028*pressure,Bus::World,.161,[&](double t){
            double x=n.noise();
            double first=exp(-t/.016),flatten=exp(-sq((t-roll)/.021));
            double grain=.092*norm(leather,x)+.063*norm(edge,x)+.026*norm(scuff,x);
            double rub=grain*(first+.45*flatten)+.046*norm(weight,x)*(first+.78*flatten);
            return shade(pad()+sole()+toe()+rub)*window(t,.28,.0031,.064);
        });
        // A bundle of inharmonic overtones. Force falls away much more
        // slowly than the brief, local sound of the slipper settling.
        std::array<int,9> modes{23,35,52,76,107,145,239,326,439};
        vector<Mode> wire;
        for(int i:modes){
            double f=i*4.19*sqrt(1.+.00000169*i*i)*r.between(.995,1.005);
            double a=.119*pow(23./i,.869)*r.between(.61,1.);
            wire.emplace_back(f,.208/pow(i/23.,.42),a,tau*r.unit());
        }
        m.source(at+.004,.854,pan*.6,.0069*pressure,Bus::World,.27,[&](double t){
            double y=0;for(auto& part:wire)y+=part();
            return y*window(t,.854,.012,.16);
        });
    }
    // A worn heel on the deck, then the front half of the sole. A step
    // backwards has the opposite order. The second landing is softer.
    void boot(double at,double v,double pan,bool reverse=false){
        double gap=r.between(.054,.103);
        double k=r.between(.902,1.107);
        for(int i:{0,1}){
            bool heel=reverse?i==1:i==0;
            Random n(r.bits());
            Mode leather((heel?134:179)*k,.018,.169),ledge(279*k,.015,.072),deck(93.5,.039,.073);
            Band pad(284*k,1.19),grit(934*k,1.41),grain(3150*k,1.78);
            Low damp(4380.);
            double offset=i?gap:0.;
            m.source(at+offset,.272,pan,.035*v*(i?.64:1.),Bus::World,.31,[&](double t){
                double x=n.noise();
                double impact=.104*norm(pad,x)+.064*norm(grit,x)+.025*norm(grain,x);
                double scuff=exp(-t/(heel?.009:.018))+.34*exp(-sq((t-.034)/.012));
                return damp(leather()+ledge()+deck()+impact*scuff)*window(t,.272,.00118,.044);
            });
        }
        cloth(at-.082,.173,v*.68,pan,.72);
    }
    // A palm, the four fingers hooking over the metal and finally the
    // small squeak of skin on the trim as the hand is lifted again.
    void zinc(double at,double v,double pan,bool lift=false){
        Random n(r.bits());
        Mode box(231,.03,.121),trim(581,.026,.068),edge(1283,.019,.039),ring(2146,.031,.017);
        Band skin(787,1.13),grip(2271,.93);
        m.source(at,lift?.201:.284,pan,.022*v,Bus::World,.217,[&](double t){
            double x=n.noise(),u=lift?exp(-sq((t-.07)/.041)):exp(-t/.018);
            double direct=(box()+trim()+edge()+ring())*(lift?.12:1.);
            double scrape=.083*norm(skin,x)+.046*norm(grip,x);
            return (direct+scrape*u*(.72+.23*wave(53.34*t)))*window(t,lift?.201:.284,.00164,.044);
        });
        for(int i=0;i<3;i++){
            Mode contact(r.between(634.,918.),.005,.062),tick(r.between(1730.,2580.),.0052,.024);
            Band nail(3110.,1.42);Random r2(r.bits());
            double when=at+(lift?.032:.022)+i*.0147+r.between(-.006,.005);
            m.source(when,.073,pan,.019*v*(lift?.7:1.),Bus::World,.13,[&](double t){
                return (contact()+tick()+.057*norm(nail,r2.noise())*exp(-t/.0027))*window(t,.073,.00036,.015);
            });
        }
    }
    void radio(double at,double v,double pan,bool latch){
        Random n(r.bits());
        Mode wall(latch?932.:411.,.008,.14),plastic(latch?1771.:792.,.012,.086),clasp(2954.,.0052,.037);
        Band shell(latch?3215.:971.,.91);
        m.source(at,.135,pan,.023*v,Bus::World,.163,[&](double t){
            double tick=wall()+plastic()+clasp();
            double touch=.087*norm(shell,n.noise())*(exp(-t/.0034)+.55*exp(-sq((t-.012)/.002)));
            return (tick+touch)*window(t,.135,.00028,.029);
        });
    }
    void score(){
        if(!m.use("body"))return;
        using namespace roofcue;
        using gazette::Shoes;using gazette::Beckon;using gazette::Reach;using gazette::Return;
        using gazette::Pass6;using gazette::Bow;
        // Two tests of the toe, a draw of leather and only then a step.
        cloth(onFilm(Shoes,1.79)-.085,.211,.33,-.23,.828);
        cloth(onFilm(Shoes,2.247)-.119,.29,.49,-.18,.736);
        cloth(onFilm(Shoes,3.14),.46,.57,-.26,.804);
        cloth(onFilm(Shoes,4.37),.439,.72,-.11,1.02);
        for(int i=0;i<3;i++){
            constexpr double pressure[]{1.13,.878,.623};
            shoe(onFilm(Shoes,wire::artist::actA[i]),pressure[i],i==1?.11:-.16,.046+.008*(1-i));
        }
        // The two walks have different irregular rhythms. At the greater
        // camera distance only the weight of the steps carries through.
        for(const auto& step:wire::twins::captainWalk){
            if(step.t>=gazette::clocking[Beckon].start&&step.t<gazette::clocking[Beckon].end)
                boot(onFilm(Beckon,step.t),r.between(.39,.495),.326+.049*step.sign);
            if(step.t>=gazette::clocking[Return].start&&step.t<gazette::clocking[Return].end)
                boot(onFilm(Return,step.t),.147,.294+.035*step.sign,true);
        }
        for(double mark:wire::artist::actB){
            if(mark>=gazette::clocking[Beckon].start&&mark<gazette::clocking[Beckon].end)
                shoe(onFilm(Beckon,mark),.146,-.252);
            if(mark>=gazette::clocking[Reach].start&&mark<gazette::clocking[Reach].end)
                shoe(onFilm(Reach,mark),.238,-.324);
        }
        for(double mark:wire::artist::actC){
            if(mark>=gazette::clocking[Return].start&&mark<gazette::clocking[Return].end)
                shoe(onFilm(Return,mark),.19,-.326);
            if(mark>=gazette::clocking[Pass6].start&&mark<gazette::clocking[Pass6].end)
                shoe(onFilm(Pass6,mark),.367,-.101);
        }
        cloth(21.858,.664,.87,.298);
        cloth(22.714,.453,.38,.209);
        cloth(23.739,.316,.466,.214);
        cloth(25.03,.79,.711,.276);
        zinc(plant,.73,.31);
        cloth(plant+.19,.69,.32,.284);
        cloth(29.136,.654,.25,.284);
        cloth(30.62,.52,.359,.21);
        cloth(32.79,.419,.414,-.114);
        zinc(letGo,.327,.389,true);
        cloth(letGo+.279,.49,.258,.386);
        // No music, no commentary. Through the hush we are close enough
        // to hear a shirt sleeve, the key of a portable and three soles.
        cloth(lift-.081,.714,.471,-.252,.861);
        radio(switchOff,.208,.446,true);
        cloth(lower-.109,.546,.227,-.166,1.12);
        cloth(callEnds-.063,.469,.121,.51);
        zinc(peel,.294,-.319,true);
        radio(radioDown-.035,.199,.368,false);
        boot(soleDown,.124,.606,true);
        cloth(peel+.297,.674,.157,-.287);
        boot(rightHeel,.143,-.243,true);boot(leftHeel,.107,-.114,true);
        // The knee receives the cable. This should be a shift in pressure,
        // well below the new breath of the flute.
        cloth(onFilm(Bow,62.898),.722,.143,-.06);
        cloth(onFilm(Bow,65.867),.81,.182,-.074);
        shoe(onFilm(Bow,66.656),.126,-.043,.077);
        cloth(onFilm(Bow,72.247)-.3,.897,.217,.076);
        shoe(onFilm(Bow,75.265),.121,.071,.062);
    }
};
#include "distance.hpp"
