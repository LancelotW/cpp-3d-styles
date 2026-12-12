#pragma once
#include "roses.hpp"
#include "chair.hpp"
namespace oils::citron {
// A little sideboard at the column. The rind of a lemon has drooped
// over the rim of the silver. Tiny flecks of lead white mark its pith.
inline void console(const Pen& p){
    p.glow({27,30},183,111,C(0x23160e,.63),.20);
    // A beaten back plate fastens the two brackets to the plinth.
    // The lower scallops catch the pale bounce off the stone below.
    Path apron("M -117 13 L 114 12 79 56 77 92 C 58 100 50 81 32 84 Q 17 84 0 108 Q -11 83 -32 85 C -47 86 -54 100 -78 94 L -78 53 Z");
    p.push();p.move({5.,8.});p.fill(apron,C(0x1f130b,.65));p.pop();
    p.wash(apron,{-64,26},{-69,102},{{0,0x2c1a10},{.47,0x4b2e17},{.76,0x71401f},{1.,0x352113}});
    p.push();p.cut(apron);
    p.glow({-42.,89.},70.,36.,C(0xb89355,.41));
    p.glow({37.,54.},93.,52.,C(0x130c07,.46));
    p.pop();
    for(double side:{-1.,1.}){
        p.push();p.scale(side,1);
        double lit=side<0?.62:.43;
        Arc mould{{0,104},{23,64},{51,92},{79,89}};
        goldCord(p,mould,5.6,lit,13);
        gildedLeaf(p,{{0,76},{29,73},{26,41},{48,44}},15.,lit*.87);
        gildedLeaf(p,{{0,80},{17,77},{37,60},{49,65}},13.,lit);
        p.pop();
    }
    palmette(p,{0,88},1.31,0,.59);
    bronze::knot(p,{-1.,92.},5.,5.,.62);
    p.glow({6,29},145,34,C(0x22130a,.82));
    for(double side:{-1.,1.}){
        p.push();p.scale(side,1);
        Path spur("M 29 17 L 136 13 Q 102 37 84 74 Q 73 104 53 109 L 34 90 Q 78 59 29 17 Z");
        bronze::forged(p,spur,{47,20},{111,85},side<0?.74:.54);
        Arc fillet{{121,18},{94,28},{77,50},{71,94}};
        goldCord(p,fillet,12.,side<0?.82:.58,24);
        p.glow({70,95},34.,26.,C(0x1f1209,.68));
        bronze::knot(p,{67,94},19,17,side<0?.77:.57);
        gildedLeaf(p,{{67,109},{54,90},{82,71},{62,39}},23,side<0?.68:.39);
        stud(p,{67,97},5.24,side<0?.69:.46);
        p.pop();
    }
    p.wash(Path("M -133 23 L -129 5 C -109 -13 70 -11 117 -5 Q 135 3 141 25 Z"),
        {-116,0},{138,0},{{0,0x59422c},{.14,0xb48c59},{.33,0xac814a},{.68,0x6e482a},{1,0x372216}});
    p.dab({-1.,3.},137.,14.,0.,C(0x452716));
    p.glaze(oval({-2,1},133,13),{-55,-4},142,20,{{0,0xd1b073},{.4,0xa77943},{1,0x56311a}});
    bronze::bead(p,15,126,12,9.,-.39,.73);
    bronze::bead(p,27,111,7,8.,-.39,.61);
    p.dab({3.,1.},88,10,.016,C(0x261b11,.91));
    p.dash({-122,4},{-32,9},3.7,C(0xf2c382,.63));
    p.dash({-101,8},{-52,13},1.7,C(0xffd287,.61));
}
inline void coldSilver(const Pen& p,const Path& shape,double l,double r,double tint=1.){
    auto c=[&](int v){return C(v)*tint;};
    p.wash(shape,{l,-119},{r,-116},{{0,c(0x814d29)},{.043,c(0xc0b899)},{.074,c(0x6f6857)},
       {.133,c(0xafa985)},{.180,c(0xf7dab1)},{.227,c(0xaea585)},{.311,c(0xd5d9bc)},
       {.345,c(0x767969)},{.421,c(0x494636)},{.515,c(0x72624a)},
       {.586,c(0x36251c)},{.648,c(0x272322)},{.727,c(0x78766b)},{.779,c(0x3c2d21)},
       {.855,c(0x4a4336)},{.931,c(0x97866a)},{.964,c(0xc98447)},{1,c(0x302318)}});
}
inline void shell(const Pen& p){
    coldSilver(p,Path("M -63 0 C -59 -19 -14 -31 -17 -63 L -35 -89 39 -88 18 -63 Q 18 -25 63 0 Q -5 12 -63 0 Z"),-67,70,.91);
    p.glow({11,-17},37,9,C(0x401e0f,.53));
    bronze::bead(p,-8,57,8,8,-.24,.92);
    bronze::bead(p,-21,45,4,7,-.16,.84);
    bronze::knot(p,{0,-61},32,19,.87);
    bronze::bead(p,-57,32,6,5,-.36,1.02);
    p.dab({0,-166},149,23,0,C(0x25160c));
    p.dab({0,-164},142,21,-.017,C(0x704420));
    p.dab({-1,-163},132,18,-.017,C(0x281c0e));
    for(int i:{-1,1}){
        p.push();p.scale(i,1);
        double k=i<0?.91:.54;
        bronze::metalLoop(p,{{122,-137},{202,-127},{192,-239},{138,-187}},10.3,k);
        bronze::metalLoop(p,{{112,-125},{196,-133},{165,-195},{148,-156}},4.53,k*.86);
        gildedLeaf(p,{{131,-184},{157,-206},{168,-215},{184,-198}},13.5,k);
        bronze::knot(p,{140,-182},13,9,k);
        p.pop();
    }
}
inline void lip(const Pen& p){
    Path cup("M -150 -165 C -108 -112 -102 -90 -35 -80 Q -2 -67 33 -81 C 87 -84 120 -116 148 -165 Q 12 -136 -150 -165 Z");
    coldSilver(p,cup,-149,152,.81);
    p.push();p.cut(cup);
    p.glow({-57,-127},81,45,C(0xf2c999,.43),.31);
    p.glow({13,-103},117,42,C(0x512b14,.61),.07);
    p.glow({15,-142},119,19,C(0x25180e,.72),.06);
    p.glow({79,-112},47,27,C(0x252017,.86),-.37);
    for(int i=-9;i<=9;i++){
        double a=i*.163+.032,co=cos(a),sn=sin(a);
        Arc channel{{sn*32,-80+co*3},{sn*95,-96+co*6},{sn*138,-129+co*14},{sn*145,-161+co*15}};
        p.slash(channel+V(5*co,0),7.5*co,C(0x432218,.71));
        p.slash(channel+V(-3,0),5.3*co,C(0xe8d5ab,.63)*(.76-.36*sn));
        p.slash(channel+V(-1,0),1.5*co,C(0xffefc4,.64)*(.88-.33*sn));
    }
    p.pop();
    for(int i=-6;i<=6;i++){
        double a=i*.227+.05,c=cos(a),s=sin(a),k=.46+c*.31-.13*s;
        gildedLeaf(p,{{s*29,-77+8*c},{s*74,-92+9*c},{s*96,-107+8*c},{s*125,-129+17*c}},13*c,k);
    }
    for(int i=-15;i<=15;i++){
        double a=i*.098+.041;
        V at{141*sin(a),-158+18*cos(a)};double e=.86-.29*sin(a);
        p.dab(at,4.6*cos(a),4.6,0,C(0x3c2412));
        p.dab(at-V(.41,.47),3.7*cos(a),4.,0,C(0xb89459)*e);
        p.dab(at-V(.97,2.3),2.7*cos(a),1.11,.06,C(0xffebbe,.89)*e);
    }
    bronze::bead(p,-168,149,10.4,17,-.34,.93);
    bronze::bead(p,-150,139,4.1,17,-.41,.69);
    bronze::bead(p,-92,74,7,11,-.23,.74);
    bronze::bead(p,-80,43,10,6,-.21,.82);
}
inline void section(const Pen& p,V at,double r,double alpha,double energy){
    p.push();p.move(at);p.turn(alpha);p.scale(r/34.,r/38.);
    p.dab({2.,1},36,31,.11,C(0x8b4716)*energy);
    p.glaze(oval({},34,30),{-2.,-8},39,38,{{0,C(0xffec97)*energy},{.67,C(0xfbd575)*energy},
        {.73,C(0xedcb91)*energy},{.84,C(0xfae6a7)*energy},{1,C(0xc96c14)*energy}});
    Rand rng(9531);
    for(int j=0;j<9;j++){
        V a=polar(j*tau/9.+.109),b=polar((j+1)*tau/9.+.037);
        Path cell;cell.M(a*3.3).L(a*23.).Q((a+b)*15.,b*23).L(b*3.).close();
        p.glaze(cell,(a+b)*7.,11.,15.,{{0,C(0xe9b33b)*energy},{.65,C(0xeaba4d)*energy},{1,C(0xc7892c)*energy}});
        for(int k=0;k<17;k++){
            V d=unit(mix(a,b,rng(.06,.97)));
            p.dash(d*rng(4,16),d*rng(17,24),rng(.24,1.4),C(0xffeca8,rng(.26,.88))*energy);
        }
    }
    p.dab({.13,-.11},4.,4.1,.47,C(0xffeaaa)*energy);
    p.dab({-5,-11},2.1,4.,-.22,C(0xffedb4)*energy);
    p.slash({{-33,6},{-36,-19},{-17,-31},{5,-31}},3.5,C(0xffefa4)*energy);
    p.pop();
}
inline void peel(const Pen& p){
    Cloth white{0x563318,0xce9d57,0xefd899,0xffedbf,0xefc77c};
    Cloth gold{0x472716,0xbe6820,0xe6a230,0xffdc6f,0xdd9d35};
    auto strip=[&](Rib q,const Cloth& dye,int key,double k){
        p.fill(q.band(-1,1),dye.body*k);
        fold(p,q,dye,key,k);
        p.stroke(q.vein(-.81),dye.spark.alpha(.6)*k,1.8);
        p.stroke(q.vein(.96),dye.dark.alpha(.61)*k,1.42);
    };
    p.glow({28,-93},25,36,C(0x31170d,.68),.06);
    strip({{{32,-174,8},{11,-145,9},{17,-125,8},{40,-115,5}}},gold,84,.96);
    strip({{{40,-115,6},{52,-100,8},{40,-87,7},{22,-86,5},{8,-77,5}}},white,77,.71);
    strip({{{8,-77,5},{13,-62,8},{38,-61,7},{49,-55,5}}},gold,76,.89);
    strip({{{48,-55,5},{46,-41,6},{31,-33,5},{26,-24,4}}},white,78,.71);
    strip({{{26,-24,4},{33,-15,6},{48,-18,4},{57,-12,.23}}},gold,79,.92);
}
inline void mask(const Pen& p,V anchor){
    p.push();p.move(anchor);p.scale(.912,.923);
    console(p);shell(p);
    // Stems and leaves rise in a loose fan. A little reflected cool
    // light on the fruit brings the shadow into the same room as the silk.
    laurel::twig(p,{{34,-176},{102,-280},{134,-354},{85,-392}},6.3,102,.62,116,13);
    laurel::twig(p,{{23,-169},{8,-276},{-123,-290},{-143,-354}},7.7,91,.78,512,13);
    laurel::twig(p,{{10,-188},{-78,-236},{-171,-181},{-202,-271}},5.2,76,.69,471,11);
    laurel::twig(p,{{91,-181},{123,-239},{148,-276},{191,-303}},4.7,88,.78,381,9);
    laurel::blade(p,{-13,-212},{-24,-358},29,.77,84,true);
    laurel::blade(p,{-7,-196},{37,-339},34,.84,115);
    laurel::blade(p,{6,-222},{-139,-306},31,.74,64);
    laurel::lemon(p,{-15,-272},41,.64,.74,221);
    laurel::lemon(p,{53,-248},46,-.28,.77,156);
    laurel::lemon(p,{-74,-221},44,.43,.94,713);
    laurel::lemon(p,{-3,-193},44,-.27,.88,384);
    laurel::lemon(p,{77,-197},46,.68,.82,195);
    laurel::bunch(p,{64,-285},93,12,.19,.74,1,138);
    laurel::bunch(p,{-37,-239},81,13,.46,.83,0,983);
    laurel::twig(p,{{21,-177},{-23,-193},{-65,-189},{-94,-218}},3.4,65,.65,126,7);
    lip(p);
    laurel::bunch(p,{-93,-186},123,12,.14,.83,0,234);
    laurel::bunch(p,{-136,-180},83,9,.62,.71,1,65);
    laurel::blade(p,{-67,-187},{-118,-140},19.2,.81,275);
    laurel::blade(p,{-49,-212},{-146,-181},18.3,.89,735,true);
    laurel::blade(p,{69,-202},{141,-177},21.,.69,763);
    laurel::blade(p,{68,-191},{129,-141},26.,.78,112);
    laurel::blade(p,{55,-252},{70,-202},14.2,.88,138,true);
    laurel::blade(p,{-104,-185},{-169,-168},12.8,.87,237);
    p.glow({18,-163},48,26,C(0x220e06,.7));
    section(p,{9,-179},35,-.74,.99);
    peel(p);
    for(int i=0;i<5;i++){
        laurel::blossom(p,{93.+12*cos(i*2.3),-288.+15*sin(i*2.3)},12.+2*sin(i*6.3),.87-.03*i,410+i);
        laurel::blossom(p,{-124.+11*cos(i*2.3),-237.+14*sin(i*2.3)},10.+4*sin(i*.93),.93-.047*i,471+i);
    }
    roses::dogRose(p,{62,-185},22.,.28,.76,.83,.24,272);
    roses::dogRose(p,{-64,-294},23.,-.39,.84,.94,.54,782);
    laurel::blossom(p,{-87,-288},11.2,.97,378);
    laurel::twig(p,{{-8,-284},{-12,-326},{-75,-338},{-66,-387}},2.1,56,.81,775,7);
    for(int j=0;j<8;j++){
        V a{-91.+j*4.+7*sin(3*j),-371.-5*j+6.*sin(j*.73)};
        laurel::blossom(p,a,7+sin(j*4.)*2,.81+.12*cos(j*.7),427+j);
    }
    p.glow({121,-163},139,333,C(0x28130c,.28),-.12);
    p.glow({-79,-219},149,139,C(0xeac18b,.079),.44);
    p.pop();
}
} // namespace oils::citron
