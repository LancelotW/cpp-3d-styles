#pragma once
#include "original/band.hpp"
#include "original/foley.hpp"

// Frame-locked new epilogue. Its picture rate is 24, and all film time is
// absolute: the old score is never stretched to the new running time.
inline double frame(double sec){return std::llround(sec*24.)/24.;}

struct EpilogueFoley : Foley {
    explicit EpilogueFoley(Mix &m):Foley(m,19641209){}
    void clock(double at,double level){
        // An escapement spring in a small brass travel clock. The low case
        // is felt more than heard; the spring is dry, short and never rings.
        hit(at,level,-.09,{{1761,.43,.0038},{3087,-.24,.0024},{581,.13,.0059}},.00021,.065);
        hit(at+.0081,level*.27,-.09,{{803,.29,.0031},{2137,-.34,.0020}},.00022,.055);
    }
    void mechanism(double at,double length,double level,double pan){
        Random rotor(r.bits()),movement(r.bits());
        Band casework(151.,.79),teeth(479.,1.17),small(1153.,.91);
        Low velvet(1130.),pace(7.9);
        m.source(at,length,pan,level,false,.14,[&](double t){
            const double x=rotor.noise(),wear=clamp(1.+2.8*pace(movement.noise()),.48,1.37);
            const double y=.70*unit(casework,x)+.13*unit(teeth,x)+.016*unit(small,x);
            return velvet(y)*wear*window(t,length,min(.048,length*.25),min(.067,length*.29));
        });
    }
    void whisker(double at,double length,double level,double pan){
        Random fibre(r.bits()),surface(r.bits());
        Band body(271.,.83),hair(853.,.92),tip(2579.,.84);
        Low soft(2420.),grain(23.);
        m.source(at,length,pan,level,false,.17,[&](double t){
            const double x=fibre.noise(),u=t/length;
            const double roughness=clamp(1.+4.1*grain(surface.noise()),.51,1.36);
            const double pressure=(.40+.42*std::exp(-sq((u-.23)/.20))+.26*std::exp(-sq((u-.68)/.19)))*(1.-.30*rise(.77,.99,u));
            const double y=.48*unit(body,x)+.31*unit(hair,x)+.040*unit(tip,x);
            return soft(y)*roughness*pressure*window(t,length,.016,.071);
        });
    }
    void wheels(double at,double end,double level,double panA,double panB){
        for(double t=at;t<end-.025;){
            const double length=min(r.between(.095,.175),end-t);
            const double u=(t-at)/(end-at),pan=panA+(panB-panA)*smooth(u);
            mechanism(t,length,level*r.between(.59,1.03)*window(t-at+.07,end-at+.14,.15,.23),pan);
            t+=r.between(.16,.27);
        }
    }
    void perform(){
        if(m.use("clock")){
            clock(75.500,.00125);clock(76.500,.00125);clock(77.500,.0043);
        }
        if(m.use("machine")){
            // The last leaf is being placed, not consumed. Give its 5 cm
            // movement a continuous contact, then a plainly different return.
            mechanism(frame(78.417),.37,.0022,-.07);
            hit(frame(78.833),.0027,-.04,{{271,.36,.009},{1193,-.28,.004}},.0008,.16);
            whisker(frame(78.833),frame(79.750)-frame(78.833),.0042,-.04);
            mechanism(frame(79.750),.50,.0018,-.04);
            hit(frame(80.250),.0018,-.04,{{389,.38,.012},{1229,-.25,.005}},.001,.12);
            // One unnecessary corrective tap is the whole close-up punchline.
            hit(frame(81.250),.0048,-.04,{{359,.45,.007},{1409,-.23,.0034}},.00055,.16);
            rub(frame(81.250)+.007,.036,.0023,-.04,1139.,.24);
            hit(frame(81.458),.0023,-.04,{{1271,.24,.0065},{3191,-.33,.0048},{5479,.12,.0024},{449,.12,.0045}},.0004,.12);
            mechanism(frame(82.292),.63,.0017,-.16);
            wheels(frame(83.417),frame(87.625),.0013,-.16,.12);
            // A few very light leaf-edge contacts along the fringe.
            for(auto q:std::array<std::array<double,2>,5>{{{{83.65,-.14}},{{84.29,-.09}},{{85.16,-.03}},{{86.18,.03}},{{87.09,.10}}}})
                rub(q[0],.073,.0010,q[1],839.,.27);
            rub(frame(87.625),.090,.0025,.12,307.,.18);
            hit(frame(87.625),.0041,.12,{{79,.48,.031},{179,-.32,.021},{479,.14,.010}},.0021,.20);
            mechanism(87.792,.55,.0016,.12);
            hit(frame(88.458)-.025,.0021,.10,{{127,.42,.022},{383,-.27,.012}},.0017,.13);
            relay(frame(88.458),.10,.0070);
            relay(90.500,.10,.0115);
            relay(frame(93.167),.10,.0085);
        }
        if(m.use("leaves")){
            // The suspended leaf is almost silent in the locked wide.
            rub(frame(89.458),.061,.0016,-.03,1331.,.23);
            rub(91.709,.041,.00072,.035,1597.,.18);
            leafTap(92.500,.0152,.055);
            hit(92.625,.0034,.055,{{1739,.39,.0031},{3071,-.21,.0020},{743,.13,.0046}},.00024,.16);
        }
    }
};

inline void epilogueMusic(Mix &m){
    if(!m.use("music"))return;
    LobbyBand p{m};
    auto spread=[&](double at,std::initializer_list<int> notes,double v,double held){
        int k=0;const int n=notes.size();
        for(int note:notes){
            const double pan=-.33+.66*k/max(1,n-1);
            p.key(at+.009*k,note,v*(1.-.035*k),held+.015*k,pan);++k;
        }
    };
    // No pickup: we discover the carpet with the camera. The familiar G,
    // B-flat, A, A-flat, G courtesy blossoms into a brief, sunny salon phrase.
    p.bass(84.500,39,.34,.70);
    spread(84.500,{55,60,65,70},.30,.74);
    p.bar(84.500,79,.35,.43);
    p.bar(84.875,82,.29,.22);
    p.brush(84.982,.0078);
    p.bar(85.250,81,.25,.18);
    p.bar(85.500,80,.28,.34);
    p.bass(85.500,44,.30,.63);
    spread(85.518,{56,60,63,67,72},.23,.65);
    p.bar(85.875,79,.33,.45);
    p.brush(85.994,.0085,true);
    p.bass(86.500,34,.29,.38);
    spread(86.510,{56,60,62,67},.24,.40);
    p.bar(86.500,77,.25,.24);
    p.bar(86.875,74,.24,.20);
    // At the first complete view the cadence is simple and expansive. A
    // high, softly touched sixth keeps the luxury civilised rather than grand.
    p.bass(frame(87.167),39,.35,.62);
    spread(frame(87.167),{55,60,65,70,75},.27,.72);
    p.bar(frame(87.167),75,.31,.67);
    p.bar(frame(87.167)+.034,84,.087,.60);
    p.brush(frame(87.167)+.013,.0089,true);
}
