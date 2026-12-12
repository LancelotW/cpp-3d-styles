#pragma once
#include "contact.hpp"

namespace lake {
// Action times of the actual rings and drops in print/weather.h. Playback,
// the cue report and score gain all read the same frame-quantised contacts.
enum Touch { Step, Stem, Spring, Land, Trail };
struct Footfall{double t,pan,force;Touch kind;};
inline constexpr Footfall feet[]={
    {39.03,.21,.20,Step},{39.93,.24,.43,Step},
    {48.78,-.29,.66,Step},{49.36,-.23,.59,Step},{50.21,-.01,.31,Stem},
    {51.85,.27,.59,Step},{52.43,.20,.53,Step},{56.49,.10,.36,Stem},
    {58.30,-.29,.69,Spring},{58.60,.27,.61,Spring},
    {60.50,-.30,.92,Land},{60.63,-.24,.46,Trail},
    {60.88,.24,.81,Land},{61.01,.29,.40,Trail},
    {63.40,-.30,.72,Spring},{63.80,.31,.68,Spring},
    {65.85,-.22,.92,Land},{65.98,-.28,.44,Trail},
    {66.15,.29,.91,Land},{66.28,.25,.48,Trail},
    {67.20,-.27,.94,Spring},{67.55,.25,.81,Spring},
    {77.55,-.22,.80,Land},{77.68,-.28,.42,Trail},
    {78.04,.26,.71,Land},{78.17,.20,.39,Trail}
};
inline const char *name(Touch k){
    switch(k){
        case Stem:return "reed touches water";
        case Spring:return "launch, water cast off";
        case Land:return "landing, first foot";
        case Trail:return "landing, trailing foot";
        default:return "step in the shallows";
    }
}

// The crown of a splash sends out a band of returning droplets. The smallest
// air pockets close fastest and move higher in pitch as they collapse.
struct Drop {
    double at,rate,gain,decay,phase,rise;
    double sample(double t){
        double age=t-at;
        if(age<=0||age>decay*8)return 0;
        phase+=dt*rate*(1.+rise*smooth(age/(2.7*decay)));
        return gain*wave(phase)*std::exp(-age/decay)*smooth(age/.00133);
    }
};
inline void water(Mix&m,Random r,Footfall cue){
    using namespace contact;
    auto kind=cue.kind;
    bool jump=kind==Spring,large=jump||kind==Land,small=kind==Step||kind==Stem;
    double at=m.picture.hit(cue.t),len=(large?.87:small?.487:.56)*r.between(.91,1.07);
    double dull=(kind==Stem?1.41:kind==Step?1.25:jump?1.09:1.)*r.between(.91,1.08);
    double level=(small?.0105:.021)*cue.force;
    Band foot(174.*dull,.92),crown(681.*dull,.87),spray(2440.*dull,.97);
    Low pressure(24.),shade(5750.);
    double delay=(jump?.129:small?.106:.066)*r.between(.85,1.21);
    m.source(at,len,cue.pan,level,Bus::World,.18,[&](double t){
        double u=t/len;
        // A waking ripple, the crest, then the shallow wash back in.
        // The displaced water arrives later on a push-off than a landing.
        double weight=bell(u,delay,.102);
        double crest=bell(u,delay+.064,.122);
        double wash=.65*bell(u,.331,.201)+.23*bell(u,.564,.193);
        double n=r.noise(),motion=clamp(.92+pressure(r.noise())*7.,.38,1.43);
        double body=colour(foot,n)*(.14*weight+.042*wash)+colour(crown,n)*(.091*crest+.063*wash);
        double mist=colour(spray,n)*(.050*crest+.027*wash);
        return shade(body+mist)*motion*window(t,len,jump?.026:.014,.18*len);
    });
    // The near and far arcs hit the surface independently. Low bubbles close
    // under the foot. Finer beads return in little groups on the two rims.
    for(int side : {-1,1}){
        const int count=large?117:small?43:56;
        vector<Drop> drops;drops.reserve(count);
        double peak=delay+r.between(.023,.097),back=r.between(.39,.59);
        for(int i=0;i<count;i++){
            bool late=i>count*.61;
            double u=late?back+.42*(r.unit()+r.unit()-1.):.023+peak*(.41*r.unit()+1.76*sq(r.unit()));
            u=clamp(u,.014,.844);
            double low=late?595.:348.,freq=low+r.between(1270.,3150.)*sq(r.unit());
            double decay=r.between(.0068,.016)*std::sqrt(1070./freq);
            double g=r.between(.041,.122)*(late?.83:1.)*(1.-.44*u);
            drops.push_back({u*len,freq*dull,g,decay,r.unit(),r.between(.057,.193)});
        }
        std::sort(drops.begin(),drops.end(),[](const Drop&a,const Drop&b){return a.at<b.at;});
        Low edge(5090.);
        m.source(at,len,cue.pan+side*(large?.16:.076),level,Bus::World,.21,[&](double t){
            double v=0.;
            for(auto&d:drops){
                if(t<d.at)break;
                v+=d.sample(t);
            }
            return edge(v)*window(t,len,.022,.16*len);
        });
    }
}

struct Stroke {double time,force,pan,weight;};
inline constexpr Stroke strokes[]={
    {58.30,.73,-.28,1.},{58.60,.61,.26,1.04},
    {59.67,.61,-.27,.95},{60.02,.47,.25,1.08},
    {63.40,.76,-.26,1.},{63.80,.65,.29,1.05},
    {64.94,.65,-.27,.94},{65.28,.53,.27,1.06},
    {67.20,1.00,-.27,.91},{67.55,.89,.29,.96},
    {68.62,.82,-.29,.94},{68.86,.69,.30,1.02},
    {70.10,.74,-.26,.95},{70.34,.61,.28,1.03},
    {72.66,.57,-.23,.93},{72.90,.49,.26,1.02},
    {75.33,.43,-.21,.94},{75.57,.37,.24,1.04},
    {77.83,.39,-.24,1.13},{78.32,.32,.26,1.17}
};
inline void wing(Mix&m,Random r,Stroke cue){
    using namespace contact;
    double weight=cue.weight,len=r.between(.54,.647)/weight;
    double at=m.picture.hit(cue.time);
    Band breast(144.*weight,.84),spar(382.*weight,1.16),fan(998.*weight,.86),tips(2390.*weight,1.35);
    Low air(3860.),load(19.);FibreGrains quill;
    // The arm drives a broad, low whomp. Individual primaries come under
    // tension in sequence as the air leaves the fan, then snap back.
    struct Finger{double time,spread,level;};
    std::array<Finger,9> fingers;
    for(int i=0;i<9;++i)
        fingers[i]={.385+.031*i+r.between(-.012,.013),r.between(.014,.034),r.between(.37,.82)};
    m.source(at-.38*len,len,cue.pan,.023*cue.force,Bus::World,.15,[&](double t){
        double u=t/len,down=bell(u,.372,.139),curl=bell(u,.69,.12);
        double flare=0;
        for(auto f:fingers)flare+=f.level*bell(u,f.time,f.spread);
        double n=r.noise(),pressure=clamp(.92+load(r.noise())*7.,.46,1.36);
        double body=.24*colour(breast,n)*down+.154*colour(spar,n)*bell(u,.44,.154);
        double edge=.080*colour(fan,n)*flare+.031*colour(tips,n)*(flare+.54*curl);
        if(r.unit()<dt*(34.+325.*flare))quill.fire(r,.30,.59+.43*u);
        return air((body+edge)*pressure+.27*quill.tick()*(.28*down+flare+.49*curl))
               *window(t,len,.038,.086);
    });
}
}
