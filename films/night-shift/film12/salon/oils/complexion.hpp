#pragma once
#include "cuff.hpp"
namespace oils {
inline void neckline(const Pen& p){
    Path flesh("M 312 329 Q 347 365 311 411 C 297 421 265 421 246 435 Q 273 465 360 485 C 413 498 457 462 480 438 L 431 413 Q 415 367 441 335 Z");
    p.wash(flesh,{262,431},{450,437},{{0,0xa45d3d},{.12,0xd18a5f},{.34,0xecc097},{.56,0xf2c89b},
            {.79,0xca865e},{.93,0xa15a39},{1,0x65331e}});
    p.push();p.cut(flesh);
    p.glow({399,393},104,60,C(0x733623,.97),.09);
    p.glow({333,380},73,72,C(0x421b13,.75));
    p.glow({290,434},64,21,C(0xffdfab,.53),.18);
    p.glow({369,469},67,47,C(0xffdea6,.43));
    p.glow({307,437},43,28,C(0xae573d,.52),.52);
    p.slash({{307,438},{348,436},{365,456},{379,465}},3.95,C(0x9c5437,.42));
    p.slash({{409,468},{424,451},{436,450},{458,447}},3,C(0x99573f,.52));
    p.slash({{305,438},{327,444},{352,459},{359,459}},5.2,C(0xf8d0a0,.51));
    p.pop();
    Arc neck{{240,430},{285,455},{338,489},{394,487}};
    Arc other{{394,487},{434,478},{452,456},{481,435}};
    needleLace(p,neck,16,11,.94,381,true);
    needleLace(p,other,12,10,.86,112,true);
    seedLine(p,{{311,403},{343,447},{420,472},{439,408}},25,3.64,.91,682);
    seedLine(p,{{305,409},{340,464},{428,481},{445,413}},26,4.09,.97,679);
    jewel(p,{388,457},7.1,9.1,.12,.86);
    pearl(p,{387,472},4.83,1.01);
}
// The few beats of expression in the portrait are painted in the lids,
// brows, cheeks and corners of the lips. The pearl follows the turn a
// little late on its wire.
struct Expression {
    double blink=0,watch=0,smile=0,pearl=0;
};
inline void seeing(const Pen& p,V corner,double factor,bool far,Expression e){
    p.push();p.move(corner);p.scale(factor,1);
    p.turn(far?-.078:.023);
    // The lids stay heavy even when the look moves first toward the ball.
    double shut=sat(e.blink*(far?1.08:1.02));
    double k=1-shut;
    double watch=e.watch;
    double laugh=e.smile*(far?.71:1.);
    p.glow({0,-6},34,22,C(0x623525,.65),-.13);
    p.glow({-9,-8},26,20,C(0x5d4239,.29),-.13);
    p.glow({13,-9},16,16,C(0x844029,.32),-.13);
    p.glow({-5,6},27,10,C(0x904831,.39),.21);
    p.glow({-4,10},23,7,C(0x965c47,.29),.15);
    p.glow({-8,5},15,7.75,C(0xa67966,.57),.24);
    p.glow({0,-9},26,8,C(0xedba87,.52),-.13);
    p.glow({2,13},20,6,C(0xffd3a4,.41),-.13);
    Arc bottom{{-20,-1.35-laugh*.94},{-7,6.72-laugh*2.03-shut*1.47},
              {10,6.63-laugh*1.21-shut*1.1},{18,1.4}};
    Arc top{bottom.a,mix(bottom.b,{-12,-9.3+.8*laugh},k),
            mix(bottom.c,{2,-8.25+.82*laugh},k),bottom.d};
    Path eye;eye.M(top.a).arc(top).B(bottom.c,bottom.b,bottom.a).close();
    p.wash(eye,{0,-5},{0,6},{{0,0x965d47},{.42,0xb99b7b},{.71,0xd6b896},{1,0xb9886e}});
    V iris{(far?3.3:3.7)+watch*3.,1.52+watch*1.9};
    if(k>.012){
        p.push();p.cut(eye);
        p.glow({-8,1.35},11,4.6,C(0xe8dad1,.61));
        p.glaze(oval(iris,8.81,8.97),iris+V(1.3,3.95),8.5,9.,{{0,0xab7642},{.45,0x784924},{.81,0x422315},{1,0x241411}});
        Rand r(413);
        for(int j=0;j<22;j++){
            V v=polar(r(0,pi*2));
            p.dash(iris+v*3.7,iris+v*r(6,7.4),r(.35,.91),C(j%2?0xdf9457:0x3c2215,.48));
        }
        p.dab(iris+V(.33,-.57),4.83,5.3,-.17,0x1e120f);
        p.slash({{-19,0},{-11,-7},{7,-5},{14,1}},3.6,C(0x301709,.72));
        p.sweep({0,-7},{0,4},{{0,C(0x27150f,.81)},{.53,C(0x321a12,.28)},{1,C(0x322016,0)}});
        p.dab(iris-V(2.4,2.65),1.16,.96,-.13,C(0xffedc0,.91));
        p.dot(iris+V(-.35,-1.7),.51,C(0xffdeb0,.81));p.pop();
    }
    p.slash(bottom+V(0,1.18),1.37,C(0x793a2d,.62));
    p.slash(bottom+V(0,2.68),1.53,C(0xffd1a2,.53));
    p.dab({16.75,1.34},2.01,1.05,.4,C(0xad4734,.89));
    p.lick(top+V(-.1,-.25),1.21,1.86,1.59,.31,C(0x462217,.92));
    p.lick(top+V(-.1,.3),.5,.79,.73,.21,C(0x24120d,.81));
    p.slash(top+V(0,-2.81),1.67,C(0xfdd399,.44));
    p.slash({{-23,-4},{-16,-12},{1,-14},{16,-3.8}},1.69,C(0x783c30,.60));
    p.slash({{-22,-6},{-13,-14},{3,-16},{13,-6}},2.96,C(0xf7c79a,.44));
    for(int j=0;j<9;j++){
        double t=.015+.078*j;V v=top.at(t);
        p.dash(v+V(.1,.3),v+V(-4.62+.32*j,-2.38-.71*sin(.4*j)),1.02-j*.046,C(0x2b1510,.57));
    }
    p.glow({-15,4},12,7,C(0xb27551,.27),.12);
    p.slash({{-18,1},{-15,7},{-7,9},{2,9}},1.77,C(0xf1b984,.48));
    p.slash({{-16,5},{-13,8},{-7,8},{-7,9}},1.63,C(0x763d32,.33));
    p.slash({{8,6},{12,6},{16,3},{20,3}},1.33,C(0x99472d,.57));
    Arc brow{{-26,-19-laugh*1.3},{-16,-26+3*shut-2.5*laugh},
             {4,-25+4*shut-1.6*laugh},{18,-17+2*shut-.74*laugh}};
    p.glow({-8,-19},29,11,C(0x974432,.28),-.16);
    p.lick(brow,.3,2.51,4.22,1.1,C(0x743c24,.77));
    p.lick(brow+V(0,-1.2),.12,1.2,1.86,.61,C(0x4e2519,.63));
    Rand r(far?36:101);
    for(int i=0;i<21;i++){
        double f=r(.13,1.);
        V a=brow.at(f)+r.scatter(1.24,2.3);
        V b=a+V(r(-9,-3),r(-3.5,-.3));
        p.dash(a,b,r(.26,.87),i%4?C(0x542919,.57):C(0xb4714b,.65));
    }
    p.pop();
}
inline void face(const Pen& p,Expression e={}){
    Path ovalFace("M -89 -37 C -84 -95 -44 -121 11 -115 C 59 -113 78 -90 83 -54 C 87 -30 77 -24 82 -8 C 92 19 84 43 69 61 C 60 74 55 91 40 97 C 23 107 -13 96 -39 85 C -61 75 -77 56 -86 28 C -105 8 -99 -23 -89 -37 Z");
    p.push();p.move({-.8,3.2});p.fill(ovalFace,C(0x451e14,.51));p.pop();
    p.glaze(ovalFace,{-23,-40},139,154,{{0,0xffd9ac},{.34,0xf3c498},{.56,0xecad7d},
           {.71,0xdd8b67},{.87,0xae6246},{.98,0x824127},{1,0x633020}},-.28);
    p.push();p.cut(ovalFace);
    // Warm ground, cold halftone, then translucent glazes on the cheek.
    p.glow({-74,-47},56,92,C(0x773423,.83),.13);
    p.glow({-54,21},52,73,C(0xd98457,.62),-.13);
    p.glow({-28,7},45,49,C(0xe4b183,.66),.25);
    p.glow({-20,28},56,42,C(0xd9674d,.76),-.17);
    p.glow({-9,26},46,32,C(0xe78560,.71),-.14);
    p.glow({-21,21},29,24,C(0xea9777,.63));
    p.glow({-27,10},27,11,C(0xfee1ba,.51),.24);
    p.glow({-11,59},67,38,C(0xffca94,.43),.33);
    p.glow({-42,51},31,50,C(0x9d7458,.43),-.48);
    p.glow({-13,92},61,16,C(0x895137,.57),.31);
    p.glow({26,83},36,21,C(0xf6b881,.74),.05);
    p.glow({22,83},23,13,C(0xffce98,.57),-.18);
    p.glow({52,37},38,57,C(0xecab7d,.53),.51);
    p.glow({64,25},22,29,C(0xbd593e,.74),.24);
    p.glow({48,62},25,15,C(0xf6b78c,.46),.54);
    p.glow({78,-23},27,65,C(0x7b4027,.56),-.11);
    p.glow({67,-40},29,32,C(0xffc58e,.42),.72);
    p.glow({-1,-69},84,49,C(0xffd7a4,.72),-.12);
    p.glow({-8,-76},44,41,C(0xffdfa9,.73),-.08);
    p.glow({-7,-103},112,28,C(0xac5634,.58),-.17);
    p.glow({19,-24},46,19,C(0xd88b65,.39),-.21);
    p.glow({-44,-20},20,35,C(0x94917b,.26),.57);
    p.glow({-17,-32},39,11,C(0xfed7a1,.43),-.15);
    p.glow({36,-49},34,22,C(0xffd9a5,.53),-.16);
    p.glow({-6,46},30,15,C(0xffcda1,.52),.54);
    p.glow({15,54},38,31,C(0xffac77,.39),-.05);
    p.glow({-33,32},49,12,C(0xee7353,.31),.31);
    p.glow({-45,42},29,37,C(0x6e4036,.17),-.09);
    p.glow({-9,82},40,27,C(0xffbb8b,.42),.25);
    p.glow({69,37},25,46,C(0x8e392b,.44),.36);
    p.glow({74,36},12,38,C(0x722d1d,.29),.05);
    p.glow({45,27},19,44,C(0x9e4935,.59),-.25);
    p.glow({18,37},28,23,C(0xf6bf89,.56),.27);
    p.glow({28,45},11,8,C(0x9d503b,.46),-.16);
    p.glow({6,55},23,14,C(0xcc7656,.54),-.21);
    p.glow({20,62},31,20,C(0xc96a4a,.65),.12);
    p.glow({25,66},19,8,C(0x80422d,.55));
    // Brush marks run with the planes under the eye and across the brow.
    p.load({{-38,-65},{-24,-83},{14,-79},{28,-74}},8.1,C(0xffebbe,.20),15,401);
    p.load({{-38,14},{-30,12},{-19,19},{-9,17}},5.5,C(0xffdfb4,.29),12,413);
    p.load({{-37,64},{-23,61},{-9,68},{1,71}},6.6,C(0xffc591,.24),12,414);
    p.load({{-3,34},{14,22},{17,31},{28,33}},6.6,C(0xffd29d,.38),12,752);
    p.slash({{-9,83},{8,93},{25,98},{37,96}},4.1,C(0x81503f,.32));
    p.slash({{10,81},{23,80},{28,81},{35,79}},3.52,C(0xffdeae,.52));
    Rand brush(40834);
    for(int i=0;i<107;i++){
        V a=brush.scatter(77,99),b=a+V(brush(3,18),brush(-6,6));
        p.dash(a,b,brush(.36,1.95),i%3?C(0xffe3b6,brush(.025,.083)):C(0x8a3928,brush(.032,.091)));
    }
    double lift=e.smile;
    if(lift>0){
        p.glow({-22,28.-7.*lift},41.,26.,C(0xd95442,.32*lift),-.25);
        p.glow({-24,23.-6.*lift},29.,12.,C(0xffd093,.43*lift),-.15);
        p.glow({65,20.-5.*lift},19.,17.,C(0xe16b51,.36*lift),-.53);
    }
    seeing(p,{-6.,-4},1.062,false,e);
    seeing(p,{57.6,-8.7},.761,true,e);
    // Bridge and one sharply turned nostril. Keep a cool reflected
    // light below the nose in the warm middle of the face.
    p.glow({33,4},15,33,C(0xffc28d,.49),-.19);
    p.glow({40,5},11,32,C(0x8a4b3b,.45),-.29);
    p.glow({23,27},10.5,7,C(0xf9a97a,.74),-.21);
    p.glow({30,30},17,6.5,C(0x992f19,.54),.02);
    p.glow({36,-9},15,33,C(0x954837,.39),-.19);
    p.glow({30,10},13,28,C(0xf9bf8d,.68),-.37);
    p.glow({43,24},22,13,C(0x993a28,.66),.21);
    p.glow({32,20},18,16,C(0xffcda0,.91),-.10);
    p.glow({28,30},13,8,C(0xef916f,.77),-.15);
    p.glow({42,18},14,8,C(0xffba8b,.76));
    p.lick({{36,-10},{39,0},{50,13},{53,20}},.36,2.2,4.5,1.,C(0xb46945,.51));
    p.slash({{29,-16},{26,-3},{35,4},{38,16}},4.22,C(0xffdda4,.48));
    p.lick({{19,28},{27,33},{35,37},{52,26}},.2,2.8,3.5,.33,C(0x944731,.57));
    p.slash({{20,29},{25,23},{30,25.6},{33,29.4}},3.26,C(0x652719,.83));
    p.slash({{34,31},{40,32},{44,26},{51,26}},2.36,C(0x78301f,.69));
    p.slash({{25,30},{29,28},{32,34},{36,32}},2.2,C(0xffb988,.62));
    p.slash({{16,26},{16,30},{19,32},{22,33}},1.48,C(0x924531,.63));
    p.slash({{28,16},{35,14},{41,15},{43,18}},2.31,C(0xffe1ad,.58));
    p.glow({36,15},5.5,2.9,C(0xffefc2,.58),.17);
    p.slash({{25,32},{23,36},{23,41},{22,44}},1.65,C(0xbb6548,.57));
    p.slash({{32,33},{31,38},{34,42},{35,43}},1.76,C(0xffce9f,.72));
    p.glow({45,26},13,6,C(0x993e2b,.32),-.31);
    p.glow({31,35},12,8,C(0xc46d52,.28),.14);
    p.glow({25,22},5,4,C(0xffca97,.72));
    p.glow({17,27},6,6,C(0xc16f4b,.44));
    p.slash({{21,26},{22,25},{26,23},{27,23}},1.19,C(0xffd8a1,.58));
    // First the nearer cheek, then the far corner of the mouth.
    // The philtrum stays anchored and the lips never part.
    V near{2.-4.3*lift,49.-7.3*lift},far{50.+2.9*lift,49.-4.6*lift};
    Path upper;upper.M(near).B({11.-2*lift,49.-2.4*lift},{19,42.-lift},{24,43.-lift})
         .B({29,44.-lift},{29,47.-lift},{33,44.-lift})
         .Q({37,41.-lift},{41,45.-1.6*lift}).L(far)
         .B({44.+1.3*lift,52.-2.6*lift},{38,52.-lift},{29,51.-.67*lift})
         .B({19,53.-lift},{8.-lift,51.-3.2*lift},near).close();
    p.wash(upper,{20,42.-2*lift},{20,52.-lift},{{0,0xc3725c},{.29,0xb25542},{.75,0x8b3827},{1,0x69271b}});
    Path lip;lip.M(near).B({13.-lift,51.-3.*lift},{18,51.-lift},{25,51.-.5*lift})
          .Q({33,50.-lift},{36,51.-lift}).Q({46,49.-2.3*lift},far)
          .Q({37.,63.-1.4*lift},{22,60.-.6*lift}).Q({11.-lift,58.-3.*lift},near).close();
    p.wash(lip,{18,49.-lift},{20,61.-lift},{{0,0x7e2c1f},{.29,0xc05a42},{.61,0xdc765e},{1,0xb8654c}});
    p.slash({near-V(2,1),{11.-2*lift,52.-2.9*lift},{17,51.-lift},{27,51.-.5*lift}},1.96,C(0x542314,.87));
    p.slash({{25,51.-.5*lift},{33,49.-lift},{40.+lift,53.-2.*lift},far+V(1,-1)},1.74,C(0x4a251a,.83));
    p.glow(near,5,4,C(0x854029,.72));p.glow(far,4,5,C(0x73341f,.77));
    p.slash({{13,52.-2.6*lift},{19,55.-.8*lift},{26,55.-.8*lift},{30,53.4-.93*lift}},2.32,C(0xffb18b,.87));
    p.dash({32,54.-lift},{37,53.-1.36*lift},1.26,C(0xf9a683,.87));
    p.slash({{18,61.-1.4*lift},{27,63.-lift},{35,61.-lift},{41,58.-1.7*lift}},2.6,C(0x914737,.66));
    p.glow(near+V(6,-2),10,8,C(0xc27455,.30),.19);
    p.glow(far+V(-2,0),8,7,C(0xae573e,.37),-.4);
    if(lift>0.){
        p.glow(near-V(3.,4.),6.,9.,C(0x904124,.36*lift),-.43);
        p.slash({near-V(7,5),near-V(6,2),near+V(-2,6),near+V(3,6)},1.89,C(0xeead80,.51*lift));
        p.glow(far+V(1,-2),6.,6.,C(0x8c3824,.43*lift));
    }
    p.glow({24,53},16,8,C(0xff967c,.15));
    p.glow({-71,18},31,75,C(0x5e2219,.30));
    p.glow({58,86},27,24,C(0xa35842,.22),.62);
    p.pop();
}
} // namespace oils
