#pragma once
#include "instruments.hpp"

namespace fetchscore {
constexpr double pulse=4./9.; // The running actor's 2.25 cycles per second.
struct Note {double beat;int pitch;double hold,weight;};
inline const vector<Note> question={
    {0,74,.82,.84},{1,76,.34,.62},{1.5,78,.34,.69},{2,81,.86,.96},
    {3,78,.68,.75},{4,76,.32,.72},{4.5,71,.99,.84},{6,73,.34,.61},{6.5,74,1.18,.89}};
inline const vector<Note> answer={
    {0,78,.76,.87},{1,76,.32,.64},{1.5,74,.36,.71},{2,69,.91,.79},
    {3,71,.69,.77},{4,73,.32,.66},{4.5,76,.34,.70},{5,78,.62,.83},{6,76,.34,.69},{6.5,74,1.19,.90}};

inline double roomForAction(double t){
    // The physical trick owns its frame. The music bows to the tiny actor.
    double d=1.;
    for(auto q:{std::array<double,3>{21.25,22.18,.42},{24.15,25.18,.51},{36.43,36.83,.63},
                {40.0,40.82,.72},{52.33,53.72,.30},{55.1,56.10,.30},{74.08,74.99,.43}})
        if(t>=q[0]&&t<=q[1])d*=q[2];
    return d;
}
inline void voice(Players&p,double at,int pitch,double hold,double v,int world){
    v*=roomForAction(at);
    if(world==0)p.pluck(at,pitch,hold,v,-.20,0);
    else if(world==1)p.pluck(at,pitch,hold,v,-.18,1);
    else if(world==2)p.wire(at,pitch,hold,.85*v,.12);
    else if(world==3)p.bowl(at,pitch,hold,.83*v,-.22,1);
}
inline void phrase(Players&p,double at,const vector<Note>&line,int world,double scale=1.,int transpose=0,double pace=pulse){
    for(auto&n:line){
        double touch=n.beat==0?0.:p.player.between(-.0045,.006);
        voice(p,at+n.beat*pace+touch,n.pitch+transpose,n.hold*pace,scale*n.weight*p.player.between(.975,1.025),world);
    }
}
inline void panelBass(Players&p,double at,int world,double scale=.65,int bars=9){
    const int roots[]={50,47,43,45,50,54,47,45,50};
    const int thirds[]={66,62,62,61,66,64,63,61,66};
    for(int bar=0;bar<bars;bar++){
        double t=at+bar*4*pulse;
        p.pluck(t,roots[bar],pulse*1.17,scale,.11,world==2?2:0);
        p.pluck(t+2.5*pulse,roots[bar]+7,pulse*.62,scale*.57,.15,0);
        if(bar%3!=2){
            p.pluck(t+1.5*pulse,thirds[bar],pulse*.54,scale*.32,.33,world==1?1:0);
            p.pluck(t+3.25*pulse,thirds[bar]+5,pulse*.41,scale*.27,.25,world==2?2:0);
        }
        if(world==1){
            p.skin(t+.5*pulse,48,scale*.40,-.12);
            p.wood(t+2*pulse,77,scale*.29,.24);
        }else if(world==2){
            if(bar%2==0)p.bowl(t+3*pulse,86,pulse*.26,scale*.24,.36);
        }
    }
}
inline void score(Mix&m){
    if(!m.use("music"))return;
    Players p{m};
    // The first two bounces are alone. The dog then invents the tune.
    p.pluck(13.29,62,.38,.32,-.22);
    p.pluck(13.72,66,.33,.39,-.14);
    p.pluck(14.18,69,.24,.44,-.05);
    phrase(p,14.50,question,0,.91);
    p.pluck(14.50,50,.68,.57,.16);p.pluck(15.39,57,.49,.39,.17);p.pluck(16.28,47,.69,.53,.13);p.pluck(17.17,57,.42,.38,.12);
    p.breath(16.50,78,.30,.46,.23);p.breath(17.00,76,.28,.45,.23);p.breath(17.50,73,.29,.48,.23);

    // Woven ground: short gut, fingers and a low wooden pulse. The hunting
    // horn is a physical inhabitant, programmed separately from the score.
    phrase(p,18.0,question,1,1.03);
    phrase(p,18.+8*pulse,answer,1,.91);
    phrase(p,18.+16*pulse,question,1,.93,-12);
    phrase(p,18.+24*pulse,answer,1,1.05);
    panelBass(p,18,1,.65);
    for(int j=0;j<12;j++){
        const int run[]={62,66,69,73,74,76,78,81,78,76,74,73};
        double t=25.12+j*.153;p.pluck(t,run[j],.10,.33+.025*(j%3),-.28+.04*j,1);
    }
    p.breath(29.20,81,.60,.61,.28);p.breath(29.92,83,.36,.60,.27);p.breath(30.43,85,.40,.65,.26);
    for(int j=0;j<8;j++){const int run[]={85,83,81,78,76,74,73,69};p.pluck(30.94+j*.151,run[j],.12,.48,-.18,1);}
    for(int j=0;j<8;j++){const int run[]={69,71,73,74,76,78,81,85};p.pluck(32.25+j*.205,run[j],.16,.50+.025*j,-.18,1);}

    // Burnished manuscript: the same tune catches light in struck courses,
    // ceramic overtones and a single breath, never a stereotyped scale.
    phrase(p,34,question,2,.97);
    phrase(p,34.+8*pulse,answer,2,.93,5);
    phrase(p,34.+16*pulse,question,2,.95,0);
    phrase(p,34.+24*pulse,answer,2,.93,7);
    panelBass(p,34,2,.58);
    p.breath(36.53,76,.34,.42,.02);p.breath(37.04,81,.40,.51,.02);
    p.breath(43.22,78,.59,.55,-.23);p.breath(44.03,81,.58,.58,-.23);
    p.breath(44.94,85,.56,.58,-.23);p.breath(45.72,83,.63,.49,-.23);
    p.breath(46.53,81,.84,.45,-.23);p.breath(47.59,78,.67,.48,-.23);
    for(int j=0;j<8;j++){const int run[]={74,76,78,81,83,85,83,81};p.wire(48.15+j*.222,run[j],.17,.45+j*.019,.20);}

    // Printed mobile: sharp wood and muted ceramic, then a complete comic
    // suspension while he investigates the wrong red disc.
    voice(p,50,74,.31,.9,3);voice(p,50.444,76,.15,.65,3);voice(p,50.667,78,.15,.74,3);
    voice(p,50.889,81,.34,.93,3);voice(p,51.333,78,.29,.75,3);voice(p,51.778,76,.15,.72,3);
    p.pluck(50,50,.47,.58,.18);p.wood(50.889,69,.35,.32);p.pluck(51.778,47,.32,.49,.18);
    p.bowl(52.42,50,.16,.51,-.1,1);
    p.breath(53.86,59,.24,.27,.12,true); // A puzzled, almost private thought.
    p.pluck(55.167,57,.105,.24,-.12);p.pluck(55.75,58,.105,.25,-.12);
    p.bowl(56.08,86,.19,.45,.28);p.pluck(56.46,50,.38,.56,.15);
    // The motif inverts as the world inverts, then finds its feet.
    const vector<Note> inverted={{0,81,.65,.88},{1,79,.28,.64},{1.5,77,.29,.68},{2,74,.72,.86},
        {3,77,.57,.74},{4,79,.27,.69},{4.5,84,.83,.80},{6,82,.30,.66},{6.5,81,1.05,.87}};
    phrase(p,56.889,inverted,3,.95);
    phrase(p,60.445,question,3,1.03);
    for(int j=0;j<5;j++){
        double t=56.889+j*4*pulse;if(t>65.6)break;
        p.pluck(t,j%2?43:50,.46,.54,.15);p.wood(t+2*pulse,72+j%3,.30,.30);
        if(t+3.5*pulse<65.8)p.bowl(t+3.5*pulse,66+j,.13,.21,-.29,1);
    }
    for(int j=0;j<7;j++){const int run[]={73,74,76,78,81,85,86};p.bowl(64.30+j*.222,run[j],.18,.46+.025*j,-.21,1);}

    // The woodblock opens a much larger breath. Our little tune becomes an
    // earnest, singing line; its unfinished interval sinks with the dog.
    p.bowed(66.02,8.46,{{0,62,1.02,.72},{1.06,64,.66,.68},{1.78,66,.67,.76},{2.50,69,1.15,.86},
        {3.72,66,.85,.77},{4.63,64,.69,.72},{5.40,59,1.10,.84},{6.56,61,.63,.69},{7.24,64,1.08,.72}},2,-.18,1.13);
    p.bowed(67.35,6.91,{{0,57,1.74,.58},{1.81,54,1.58,.57},{3.46,55,1.54,.60},{5.07,57,1.69,.65}},1,.25,.63);
    p.pluck(66.10,38,1.13,.72,.08);p.pluck(68.60,43,1.10,.64,.08);p.pluck(71.25,47,1.12,.67,.08);
    p.breath(68.70,81,.89,.56,.06);p.breath(70.14,78,.89,.56,.06);p.breath(71.58,76,.76,.54,.06);p.breath(72.72,73,1.27,.55,.06);
    // No music from the plunge through the empty shore. A single returning
    // pluck is the relieved recognition of a black speck carrying red.
    p.pluck(81.66,50,.87,.38,-.21);p.pluck(82.48,57,.69,.29,.17);
    p.breath(82.08,62,.69,.45,.04,true);p.breath(83.06,64,.35,.37,.04,true);
    p.breath(83.62,66,.40,.42,.04,true);p.breath(84.25,69,.64,.47,.04,true);
    p.pluck(84.31,43,.84,.40,-.18);p.pluck(85.31,57,.55,.30,.17);
    p.breath(85.17,66,.55,.40,.04,true);p.breath(86.04,64,.68,.35,.04,true);
    p.pluck(86.52,50,.70,.32,-.17);
    // The shake has the room. Only the return to the hand resolves home.
    p.pluck(93.57,57,.44,.29,-.17);p.pluck(94.04,61,.36,.26,-.10);
    p.pluck(94.50,62,1.10,.43,-.18);p.pluck(94.516,66,.94,.25,.09);p.pluck(94.535,71,.89,.20,.26);p.pluck(94.50,38,1.24,.33,.07);
    // Fish is unscored. The little engraved plate receives a last signature.
    p.pluck(110.28,74,.34,.47,-.18);p.pluck(110.72,76,.16,.31,-.12);p.pluck(110.94,78,.17,.37,-.10);
    p.wire(111.17,81,.55,.39,.16);p.pluck(111.83,78,.27,.31,-.18);p.pluck(112.22,76,.20,.29,-.12);
    p.pluck(112.60,73,.16,.29,-.17);p.pluck(112.90,74,.69,.42,-.15);
    p.pluck(112.90,50,.79,.37,.10);p.pluck(112.914,66,.69,.20,.23);
}
} // namespace fetchscore
