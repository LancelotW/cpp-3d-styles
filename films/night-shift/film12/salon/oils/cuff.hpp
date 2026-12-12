#pragma once
#include "satin.hpp"
namespace oils {
inline void wristlace(const Pen& p){
    // Sleeves in three layers. The loosely gathered lawn tucks into a
    // green silk band. The outer lace casts a fine blue and umber shadow.
    Path chemise("M 510 655 C 550 671 596 651 624 637 Q 640 621 658 622 C 689 623 695 649 701 674 C 711 702 755 717 747 745 Q 757 768 719 796 C 721 844 697 871 643 848 C 599 854 555 818 545 788 C 548 747 500 727 530 696 Q 513 690 507 650 Z");
    p.push();p.move({2,8});p.fill(chemise,C(0x25130b,.55));p.pop();
    p.glaze(chemise,{654,677},151,179,{{0,0xf2d09b},{.29,0xf8e4ba},{.51,0xd5bc92},{.70,0xa08055},{.9,0x4b392b},{1,0x26170f}},-.54);
    p.push();p.cut(chemise);
    fold(p,{{{502,681,3},{554,720,26},{571,780,48},{589,820,2}}},pearlSilk,126,.69);
    fold(p,{{{519,657,3},{557,697,34},{619,760,31},{670,788,4}}},pearlSilk,131,1.04);
    fold(p,{{{558,645,4},{580,692,29},{642,732,32},{674,773,34},{680,842,3}}},pearlSilk,191,.97);
    fold(p,{{{587,633,2},{619,675,23},{677,710,37},{703,747,4}}},pearlSilk,195,1.1);
    fold(p,{{{632,619,1},{638,651,27},{663,665,15},{692,677,1}}},pearlSilk,212,1.11);
    fold(p,{{{665,620,1},{687,686,27},{728,714,30},{741,750,3}}},pearlSilk,215,1.04);
    fold(p,{{{538,734,3},{570,720,17},{611,713,22},{678,689,7}}},pearlSilk,255,.89,.78);
    fold(p,{{{552,748,3},{593,756,23},{656,766,13},{698,762,1}}},pearlSilk,277,.8,.79);
    p.glow({571,685},117,32,C(0x3b2819,.58),-.34);
    p.glow({591,786},94,87,C(0x3b2718,.47));
    p.glow({698,692},85,61,C(0xffecbd,.28));
    p.load({{576,670},{600,702},{634,719},{668,768}},12.1,C(0xfff7d7,.67),13,846);
    p.load({{620,644},{638,672},{658,689},{684,692}},7.2,C(0xfff9e1,.68),9,2268);
    p.load({{548,718},{567,742},{565,750},{605,771}},9,C(0xcbba96,.77),13,6943);
    p.pop();
    Arc rim{{503,647},{546,673},{636,635},{651,602}};
    Arc edge{{519,676},{554,704},{642,660},{667,625}};
    Path sash;sash.M(rim.a).arc(rim).L(edge.d).B(edge.c,edge.b,edge.a).close();
    p.wash(sash,{545,645},{559,694},{{0,0x072620},{.36,0x33736c},{.6,0x113635},{.8,0x0d2b29},{1,0x8db49b}});
    galloon(p,rim,16,9,.91);seedLine(p,edge,27,3.34,.91);
    for(int i=0;i<11;i++){
        double t=(i+.5)/11.;rosette(p,mix(rim.at(t),edge.at(t),.52),6.3,.3*i,.72+.21*sin(4*t));
    }
    // Opening of the detached, starched cuff. Place many overlapping
    // petals of linen under the reticella, then pull out the silk threads.
    Arc a{{749,718},{754,758},{734,785},{682,819}},b{{682,819},{651,837},{596,847},{567,805}};
    for(Arc arch:{b,a}){
        p.stroke(arch+V(4,9),C(0x24130b,.34),26.);
        Rand rng(int(arch.a.x));
        for(int j=0;j<13;j++){
            double t=(j+.43)/13.;
            V base=arch.at(t),d=arch.dir(t),n=-perp(d);
            double fall=rng(13,24);
            V z=base+n*fall;
            Path pleat;pleat.M(base-d*8-n*21).B(base+d*2-n*16,z-d*18,z-d*4)
                .Q(z+d*3+n*6,z+d*10).B(z+d*16,base+d*3-n*16,base+d*6-n*24).close();
            double light=.72+.26*step(570,740,base.x)+.07*rng(-1,1);
            p.wash(pleat,base-d*9,base+d*10,{{0,C(0x946c47)*light},{.13,C(0xc4af89)*light},
                 {.32,C(0xffedc9)*light},{.64,C(0xdcbf91)*light},{.78,C(0x866747)*light},{1,C(0x473221)*light}});
            p.slash({base-d*3-n*11,base-d*1,z-d*9,z-d*3},2.1,C(0xfff6d6,.70)*light);
        }
        needleLace(p,arch,12,-16,.88,222,false);
        seedLine(p,arch,31,2.14,.94);
        needleLace(p,arch+V(7,9.1),9,-27,arch.a.x<713?.87:1.08,151,true);
    }
    posyBow(p,{552,679},.72,.47,.89,846);
    goldCord(p,{{556,698},{557,722},{594,751},{595,764}},2.7,.87,13);
    pearl(p,{595,768},6.51,1.01);
}
inline void bracelet(const Pen& p){
    // A double row of baroque pearls just above the wrist. The edge
    // catches one brilliant fleck before disappearing behind the arm.
    Arc chain{{786,809.8},{778,809},{765,830},{766,852.4}};
    p.stroke(chain+V(.2,2.9),C(0x71311e,.48),9.);
    goldCord(p,chain,5.4,.86,17);
    seedLine(p,chain,8,3.73,.91,21);
    seedLine(p,chain+V(9.6,3.1),7,4.26,1.03,46);
    jewel(p,{777.5,831},8.72,10.4,.45,.93);
    p.dab({774,824},2.1,.74,-.45,C(0xfff8d0,.97));
}
} // namespace oils
