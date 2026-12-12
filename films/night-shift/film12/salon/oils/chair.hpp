#pragma once
#include "drapery.hpp"
namespace oils {
inline void stud(const Pen& p,V a,double r,double power) {
    p.dab(a+V(.62,1.7),r*1.14,r,0,C(0x1d1007,.81));
    p.dot(a,r,C(0x904f20)*power);
    p.dab(a+V(-r*.22,-r*.23),r*.74,r*.60,-.62,C(0xf6bc60)*power);
    p.dab(a+V(-r*.38,-r*.41),r*.34,r*.24,-.22,C(0xffeeb9)*power);
}
inline void finial(const Pen& p,V a,double scale,double light){
    p.push();p.move(a);p.scale(scale,scale);
    auto c=[&](int q){return C(q)*light;};
    Path form("M -17 9 C -17 -8 -27 -10 -8 -18 L -8 -24 C -49 -42 -25 -67 0 -98 C 20 -81 48 -47 10 -23 L 10 -16 C 29 -12 18 -1 19 10 Z");
    p.wash(form,{-24,-40},{26,-40},{{0,c(0x522e15)},{.16,c(0xe5ac5a)},{.31,c(0xffcc79)},
       {.41,c(0xaf6323)},{.54,c(0x8a4d1f)},{.79,c(0x472618)},{1,c(0x946337)}});
    for(int j=-2;j<=2;j++){
        double k=j/2.;
        Arc stem{{k*4,-98},{k*19,-74},{k*33,-50},{k*8,-24}};
        p.stroke(stem,c(0x5a3010),3.2);p.stroke(stem+V(-1.3,-.47),c(0xf5c57a),1.4);
    }
    for(int j=0;j<3;j++)bandLine(p,-21+j*2,-19+8*j,42-4*j,7.,light);
    p.pop();
}
inline void chair(const Pen& p){
    auto dark=C(0x170c08);
    // A bearing leg, the outside return of the back and a long penumbra
    // laid into the pile of the carpet.
    p.glow({502,1253},485,106,C(0x24130a,.86),-.055);
    p.glow({738,1227},178,65,C(0x29180c,.73),.14);
    p.fill(Path("M 345 793 L 715 787 792 898 686 1021 343 986 Z"),0x3e190e);
    Path foot("M 688 829 Q 716 859 755 841 L 783 890 C 796 961 760 1001 759 1067 C 755 1118 728 1179 757 1226 Q 740 1254 701 1238 Q 726 1173 706 1119 C 674 1002 728 981 683 914 Z");
    p.wash(foot,{685,946},{787,951},{{0,0x2f160a},{.18,0x70421f},{.31,0xbf813d},{.48,0x71401e},{.65,0x482008},{1,0x210f08}});
    p.push();p.cut(foot);
    for(int j=0;j<13;j++){
        double x=688+j*7.;
        Arc grain{{x,848},{x+29,969},{x-38,1061},{x-5,1240}};
        p.lick(grain,.61,3.7,4.2,.16,C(j%2?0xeeae54:0x190805,.48));
    }
    p.glow({744,936},67,206,C(0xf1b955,.29),.34);
    p.pop();
    Arc axis{{774,892},{769,963},{746,1034},{746,1087}};
    goldCord(p,axis,6.3,.61,29);
    for(int j=0;j<4;j++)bandLine(p,703,1090+j*7,51,8.5,.78);
    for(int j=0;j<5;j++)gildedLeaf(p,{{728.+j*4,1049},{757.-j*4,1067},{718.+j*7,1123},{712.+j*8,1172}},14,.7);
    for(int j=0;j<3;j++)bandLine(p,700,1199+j*9,57,11,.69);
    p.dab({728,1232},33,13,-.02,0x411f0e);
    p.dab({721,1228},20,6,-.19,0x804117);
    p.dash({702,1229},{735,1223},4.6,0xd08b42);
    // High Spanish chair, oxblood velvet over a gilded and tacked frame.
    Path back("M 50 884 C 74 723 86 403 49 228 C 112 176 221 194 285 146 C 363 202 507 159 586 211 L 603 765 543 903 Z");
    p.stroke(back,dark,54);
    p.stroke(back,0x845021,45);
    p.stroke(back,0xe0a553,32);
    p.stroke(back,0x502206,25);
    p.stroke(back,0xb87834,18);
    p.stroke(back,0x351506,11);
    p.glaze(back,{146,365},473,435,{{0,0x952e1d},{.29,0x762417},{.53,0x58160f},{.81,0x310f09},{1,0x211009}},-.37);
    p.push();p.cut(back);
    p.glow({249,426},218,398,C(0x210b08,.81),.04);
    for(int j=0;j<12;j++)for(int k=0;k<9;k++){
        double x=52+k*63.+(j&1)*31.5,y=175+58.*j;
        p.push();p.move({x,y});p.scale(.66,.81);p.opacity(.19);
        p.fill(Path("M 0 -28 C 6 -16 28 -17 18 -2 Q 13 2 6 0 C 10 5 16 7 16 14 Q 6 13 0 26 Q -5 15 -19 13 Q -17 9 -7 3 C -31 7 -27 -10 0 -28 Z"),0x9c4623);
        p.stroke("M -6 11 Q 1 4 0 -15 Q 3 6 8 10",0xd97c3d,2.5);
        p.pop();
    }
    for(int side:{0,1}){
        Arc out=side?Arc{{563,217},{563,409},{580,613},{578,879}}:Arc{{75,231},{102,459},{93,689},{76,846}};
        goldCord(p,out,4.8,.84,93);
        for(int k=0;k<25;k++)stud(p,out.at((k+.43)/25.)+V(side?-11:12,0),4.7,.83+.12*sin(k));
    }
    p.pop();
    for(int j:{0,1}){
        Arc arc=j?Arc{{275,143},{392,196},{478,152},{589,210}}:Arc{{45,221},{103,174},{208,188},{294,144}};
        goldCord(p,arc,14.3,.83,45);
        goldCord(p,arc+V(0,-13),7.9,.88);
        for(int k=0;k<12;k++){
            double t=(k+.5)/12.;
            V a=arc.at(t),d=arc.dir(t);
            palmette(p,a-V(1,10),.61,atan2(d.y,d.x),.78+.18*sin(k*.7));
        }
    }
    finial(p,{56,203},1.06,.88);finial(p,{570,198},.92,.73);finial(p,{289,114},.52,.62);
    for(int j=-2;j<=2;j++)palmette(p,{290.+22*j,155.+abs(j)*7},1.23,-j*.34,.61+.13*cos(j));
}
inline void chairArm(const Pen& p){
    // A low, upholstered arm on a single scroll, scratched at its free end.
    Path side("M 552 752 L 757 826 Q 817 830 801 887 L 775 950 C 758 981 711 965 693 916 Q 675 870 590 872 Z");
    p.wash(side,{645,806},{722,938},{{0,0x1b0f09},{.16,0x673619},{.36,0x341808},{.46,0xbc7931},{.62,0x6e3812},{1,0x221007}});
    // Cutwork along the apron goes into deep shadow below the scroll.
    // The red bole and a little bare wood interrupt the gilding here.
    p.push();p.cut(side);
    Arc stretcher{{563,819},{655,857},{690,855},{704,888}};
    p.stroke(stretcher+V(1,5),C(0x25150a,.74),12.);
    p.stroke(stretcher,C(0x8f5520,.82),8.);
    p.stroke(stretcher+V(-1,-2),C(0xebaf56,.52),2.);
    for(int i=0;i<5;++i){
        V a=stretcher.at(.23+.15*i);
        gildedLeaf(p,{a+V(-24,-4),a+V(-14,6),a+V(-6,5),a+V(1,11)},10.4,.63-.047*i);
    }
    Arc cheek{{680,876},{695,957},{749,985},{788,929}};
    p.stroke(cheek+V(0,2),C(0x120a05,.81),11.6);
    p.stroke(cheek,C(0x74401b,.69),6.3);
    p.stroke(cheek+V(0,-1),C(0xce8135,.51),1.5);
    for(int i=0;i<15;i++){
        double u=(i+.4)/15.;V a=cheek.at(u);
        V d=cheek.dir(u),n=perp(d);
        p.slash({a-d*3.,a+d*.32+n*3.,a+d*3.-n*4.,a+d*4.-n*5.},1.41,C(0x281207,.63));
        p.slash({a-d*3.+n*1.,a+d*.28+n*3.,a+d*2.8-n*1.9,a+d*3.8-n*3.8},.98,C(0xcca360,.53));
    }
    p.glow({755,932},69,39,C(0x160f08,.57));
    p.pop();
    Path cushion("M 538 742 Q 566 715 607 741 C 664 752 695 801 738 811 C 782 821 806 840 788 863 Q 770 880 714 858 C 659 837 610 827 552 803 Z");
    p.glaze(cushion,{677,784},101,58,{{0,0xb54423},{.31,0x992918},{.69,0x6c190f},{.89,0x48140b},{1,0x2b0e08}},.54);
    Arc trim{{559,795},{653,825},{738,878},{785,861}};
    goldCord(p,trim,8.6,.86,49);
    for(int i=0;i<16;i++){
        double t=(i+.5)/16.;
        stud(p,trim.at(t)+V(4,-11),3.6,.84);
    }
    Arc shell{{709,917},{694,875},{730,842},{787,857}};
    goldCord(p,shell,14.5,.87,19);
    V centre{752,898};
    p.glaze(oval(centre,47,48),centre+V(-17,-12),61,51,{{0,0xae6723},{.6,0x633112},{.92,0x361607},{1,0x211006}});
    Path scroll,cut;
    for(int i=0;i<=127;i++){
        double u=i/127.,a=-.67*pi+u*3.44*pi,q=54.-47*u;
        V z=centre+polar(a)*q;
        if(i){scroll.L(z);cut.L(z+V(-2,-4));}else{scroll.M(z);cut.M(z+V(-2,-4));}
    }
    p.stroke(scroll,0x271305,15.3);p.stroke(scroll,0x764116,12);p.stroke(cut,0xb77428,6.42);
    p.stroke(cut,C(0xfec657,.74),1.91);
    for(int i=0;i<9;i++){
        double a=-2.56+.44*i;
        V n=polar(a);
        gildedLeaf(p,{centre+n*41,centre+n*46+perp(n)*8,centre+n*48+perp(n)*15,centre+polar(a+.41)*51},9.6,i%3?.84:.68);
    }
    // Change the pressure on the curling lip of the volute. Only the
    // upper planes catch the highest note. Its polished edge is chipped.
    Rand patina(91841);
    auto edge=[&](double u){
        double a=-.67*pi+u*3.44*pi,q=54.-47*u;
        return centre+polar(a)*q+V(-2,-4);
    };
    for(int i=0;i<133;i++){
        double u=patina(.071,.868);
        V n=polar(-.67*pi+u*3.44*pi);
        V at=edge(u)+n*patina(-2.7,2.7);
        double light=std::max(.0,-n.x*.42-n.y*.52+.34);
        bool bright=i%5;
        p.dash(at,at+perp(n)*patina(.49,4.92),patina(.22,1.39),
               bright?C(0xffe396,patina(.26,.71)*light):C(0x793212,patina(.35,.74)));
    }
    p.slash({{720,881},{730,869},{745,865},{755,872}},2.84,C(0xffdf7c,.67));
    p.slash({{761,899},{749,909},{743,904},{741,897}},1.93,C(0xffd67f,.41));
    p.slash({{787,898},{789,916},{775,931},{762,934}},3.9,C(0x491d0c,.57));
    rosette(p,centre,13,.91,.77);
    p.load({{725,871},{733,858},{753,854},{768,859}},4.3,C(0xf0b150,.64),12,1883);
    p.load({{789,878},{796,888},{795,903},{793,910}},3.86,C(0xd58034,.57),11,987);
    p.glow({709,823},116,25,C(0x180905,.79),.38);
}
} // namespace oils
