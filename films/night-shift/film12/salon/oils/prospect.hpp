#pragma once
#include "voyage.hpp"
namespace oils {
inline void bough(const Pen& p,V root,double length,double angle,double width,int depth,Rand& seed,C base,C sun,double wind=0){
    V reach=polar(angle)*length;
    V a=root+reach*.38+polar(angle+pi*.5)*seed(-.11,.11)*length;
    V b=root+reach*.74+polar(angle+pi*.5)*seed(-.13,.13)*length;
    V tip=root+reach+V(wind*1.8,0);
    p.lick({root,a,b,tip},width*.64,width*.47,width*.31,width*.086,base);
    p.slash({root+V(-width*.27,0),a+V(-width*.21,.7),b,tip},max(width*.22,.44),sun.alpha(.44));
    if(depth<=0){
        int count=int(seed(7,12));
        V s=tip-seed.scatter(length*.14,length*.05);
        double q=length*seed(.53,1.01);
        C deep=mix(base,sun,seed(.0,.39));
        p.dab(s,q,q*.6,seed(-.54,.28),deep.alpha(.93));
        for(int i=0;i<count;i++){
            V d=s+seed.scatter(q,q*.66);
            C shade=mix(deep,sun,sat(.27-(d.y-s.y)/q*.51+seed(-.29,.42)));
            double w=seed(.14,.48)*q;
            p.dab(d,w,w*seed(.34,.81),seed(-.7,.39),shade.alpha(seed(.65,1.)));
            p.dash(d-V(w*.73,w*.34),d+V(w*1.1,-w*.31),seed(.15,.32)*w,sun.alpha(seed(.37,.81)));
        }
        return;
    }
    V third=mix(tip,b,.64);
    double shift=angle+seed(-.17,.17);
    bough(p,third,length*seed(.52,.79),shift-seed(.27,.95),width*.61,depth-1,seed,base,sun,wind);
    bough(p,tip,length*seed(.46,.77),shift+seed(.28,.86),width*.61,depth-1,seed,base,sun,wind);
    if(depth>1||seed()>.40)bough(p,tip,length*seed(.49,.75),shift-seed(-.2,.25),width*.62,depth-1,seed,base,sun,wind);
}
inline void cypress(const Pen& p,V ground,double h,C shade,C lit,int key){
    Rand r(key);
    double w=r(.066,.112)*h;
    p.lick({ground,ground-V(1,h*.24),ground-V(w*.06,h*.43),ground-V(w*.12,h*.97)},w*.097,w*.052,w*.049,.3,shade);
    Path tree;
    tree.M(ground-V(w*.06,h));
    for(int s:{1,-1})for(int k=0;k<=35;k++){
        double t=s==1?k/35.:1-k/35.;
        double a=std::pow(max(.0,sin(pi*pow(t,1.44))),.633);
        tree.L(ground+V((s*a*r(.65,.98)+.06*sin(6*t)-.06)*w,h*(t*.928-1)));
    }
    tree.close();
    p.wash(tree,ground-V(w,0),ground+V(w,0),{{0,lit},{.32,mix(lit,shade,.38)},{.67,shade},{1,mix(lit,shade,.301)}});
    for(int i=0;i<91;i++){
        double t=r(.027,1.);
        double f=r(-1.04,1.01)*pow(max(.0,sin(pi*pow(t,1.44))),.59);
        V a=ground+V((f+.06*sin(t*6)-.06)*w,h*(.92*t-1));
        C color=mix(shade,lit,sat(.47-.391*f+r(-.3,.31)));
        p.dash(a,a+V(r(-.056,.063)*w,-r(.02,.12)*h),r(.042,.23)*w,color.alpha(.84));
    }
}
inline void clouds(const Pen& p,int key){
    Rand sky(2376+key*136);
    for(int i=0;i<12;i++){
        double x=sky(-135,1460),y=sky(125,621),w=sky(73,273);
        V a{x-w,y+21},b{x-w*.29,y+sky(-37,14)},c{x+w*.67,y+sky(-27,26)},d{x+w*1.47,y+sky(5,17)};
        C color=sky()>.31?C(0xf4d098,sky(.22,.64)):C(0x694835,sky(.086,.29));
        p.load({a,b,c,d},w*.227,color,8,key*967+i);
        for(int k=0;k<11;k++){
            double d=(k+sky())/11.;
            V center=Arc{a,b,c,{x+w*1.2,y+14}}.at(d);
            double q=sky(.11,.35)*w;
            p.dab(center+V(0,-q*.17),q*1.48,q*.51,sky(-.19,.11),color.alpha(sky(.18,.46)));
            p.dash(center-V(q*1.24,q*.49),center+V(q*.84,-q*.48),q*.16,C(0xffebbb,sky(.08,.39)));
        }
    }
}
inline void distantVilla(const Pen& p,V base,double scale,int key,C walls,C roof) {
    p.push();p.move(base);p.scale(scale,scale);
    Rand r(key);
    for(int j=0;j<11;j++){
        double x=r(-193,126),y=r(-62,-20),w=r(26,93),h=-y+16;
        if(j==5||j==8){w*=.45;y-=35;h+=35;}
        double sy=r(.65,1.15);
        p.fillBox({x,y,w,h},walls*sy);
        p.fillBox({x+w*.78,y,w*.22,h},mix(roof,walls,.4)*sy);
        p.fill(Path{{x-4,y+3},{x+w*.26,y-w*.17},{x+w*.67,y-w*.17},{x+w+7,y+3}},roof*sy);
        p.dash({x-3,y+3.6},{x+w*.75,y+4.2},3,C(0xffdfab,.67));
        for(double k=x+3;k<x+w*.67;k+=9.5){
            p.fillBox({k,y+7,3,r(5,10)},roof.alpha(.77));
            if(y<-34)p.fillBox({k,y+24,2.8,7},roof.alpha(.51));
        }
    }
    p.fillBox({-11,-137,33,142},walls);
    p.fillBox({14,-138,8,142},roof);
    p.fillBox({-14,-143,39,9},mix(roof,walls,.33));
    p.fill(Path{{-14,-145},{5,-184},{24,-145}},roof);
    p.line({5,-185},{5,-194},roof,1.6);
    for(int k=0;k<3;k++)p.fill(oval({-5.+7*k,-126},2.3,5.),roof);
    p.line({-15,-112},{23,-112},C(0xffe7b2,.64),3.5);
    p.pop();
}
inline void vista(const Pen& p,int key){
    Rand r(1287+key*119);
    int mood=key%4;
    C high=std::array<C,4>{0x354546,0x41555a,0x485453,0x28424a}[mood];
    C sky=std::array<C,4>{0x979c89,0x9d9e85,0xc3b087,0xa5a785}[mood];
    C horizon=std::array<C,4>{0xe8bd7d,0xead49f,0xf1cca4,0xffde9f}[mood];
    p.sweep({0,61},{0,966},{{0,high},{.24,mix(high,sky,.72)},{.39,sky},{.67,horizon},{.83,mix(horizon,C(0xad8456),.57)},{1,0x53412d}});
    p.glow({r(640,1220),482},590,335,C(0xffebbd,.45));
    clouds(p,key);river::glowOfDay(p,key);
    for(int k=0;k<4;k++){
        bool harbour=key==4||key==7||key==9;
        double base=(harbour?708+21.*k:657+40.*k),seed=r(0,6);
        auto edge=[&](double x){return base+(31-4*k)*sin(x*.0081+seed)+
            (key==3||key==6||key==8?-101.*pulse(x,388.+73*key,247.)*(1-.14*k):0.)+13*sin(x*.0163-1.2*seed)+8*sin(.032*x);};
        Path hill;hill.M({-40,1000});
        for(double x=-40;x<1420;x+=8)hill.L({x,edge(x)+r(-5,4)});
        hill.L({1420,1000}).close();
        C shade=std::array<C,4>{0x988975,0x837963,0x686754,0x5b553a}[k];
        p.wash(hill,{0,base-57},{0,base+117},{{0,mix(shade,high,.22)},{.41,mix(shade,sky,.14)},{1,mix(shade,horizon,.53)}});
        for(int i=0;i<42;i++){
            double x=r(20,1390),y=edge(x);
            p.dash({x,y+5},{x+r(-60,45),y+r(13,46)},r(2,14),C(0xffc694,r(.04,.22)));
        }
        if(k==2){
            double where=r(400,1135),scale=r(.41,.77);
            if(key==1){where=557.;scale=.39;}
            if(!harbour)distantVilla(p,{where,base+6},scale,key*17,0xcfb583,0x6d5746);
            river::toweredPark(p,key);
        }
    }
    p.wash(rect(-8,756,1420,236),{0,756},{0,901},{{0,0xa39672},{.15,0xceb385},{.45,0xdcba80},{.83,0x7e7b5d},{1,0x7f5c38}});
    for(int j=0;j<167;j++){
        double x=r(0,1400),y=r(757,908);
        p.dash({x,y},{x+r(18,153),y+r(-2,2)},r(.6,4),j%3?C(0x625d47,r(.18,.65)):C(0xffecaf,r(.32,.75)));
    }
    river::harbour(p,key);
    p.fill(Path("M -25 755 Q 125 719 333 770 C 500 808 655 779 737 809 Q 536 843 820 908 L -25 965 Z"),C(0x6d653c,.93));
    p.fill(Path("M 1418 755 Q 1333 730 1268 766 C 1105 806 1000 823 951 811 C 1070 845 801 862 710 862 L 671 915 1420 935 Z"),C(0x555536,.94));
    for(unsigned i=0;i<88;i++) {
        double x=r(0,1400),w=r(13,131);
        p.dash({x,875+sin(x)*9},{x+w,r(858,920)},r(3,19),i%2?C(0xb49853,.49):C(0x353921,.48));
    }
    // The long grove is lit from the river. A few reflected blades pick
    // out the edges of trunks on the darker bank.
    if(key==2||key==6||key==8){
        Rand grove(3000+key*83);
        for(int j=0;j<9;j++){
            double flank=key==6||key==8?1120-j*71.:270+j*49;
            double height=(key==6?385.:307.)-16.*j;
            cypress(p,{flank+grove(-13,26),grove(769,822)},
                height*grove(.57,1.37),0x3b402c,0xa49d58,621+j*331);
        }
    }
    for(double x:{146.,274.,1069.,1164.,1305.}){
        V place{x+r(-54,46),r(781,867)};
        cypress(p,place,r(112,279),0x393c25,0x988c52,int(x)+key);
    }
    for(int side:{-1,1}){
        double x=side>0?r(1135,1319):r(55,207);
        for(int j=0;j<5;j++){
            double g=x+side*r(-129,53);
            V a{g,r(837,897)};
            bough(p,a,r(79,197),-1.52-side*r(.11,.52),r(7,18),j>2?3:4,r,C(0x39341f,.94),C(0xd0ad59,.92));
        }
    }
    p.glow({720,595},726,480,C(0xddbc7d,.26),.07);
    p.glow({553,741},659,146,C(0xffdb96,.17));
}
} // namespace oils
