#pragma once
#include "complexion.hpp"
namespace oils {
inline void lock(const Pen& p,Arc arc,double width,double lum,int key,double taper=.24){
    Rand r(124+key*337);
    auto color=[lum](int a){return C(a)*lum;};
    auto normal=[&](double t){return perp(arc.dir(t));};
    auto span=[&](double t){return width*(.24+.73*sqrt(max(0.,sin(pi*t))))*lerp(1.,taper,step(.72,1.,t));};
    p.lick(arc,width*.23,width*.99,width*.81,.21,color(0x361a0d));
    p.lick(arc,width*.20,width*.84,width*.69,.13,color(0x643415));
    double band=r(.29,.68);
    for(int i=0;i<31;i++){
        double q=r(-.93,.97),phase=r(0,tau),twist=r(-.35,.31);
        double w=r(.26,1.15)*min(width*.117,1.49);
        double start=r(.005,.19),end=r(.69,.997);
        auto at=[&](double t){
            return arc.at(t)+normal(t)*(span(t)*(q+twist*(t-.5)+.071*sin(phase+11*t)));
        };
        double value=r(.22,.99)*(.48+.52*(1-q*q));
        C shade=mix(color(0x34180d),color(0xba6b2b),value);
        if(i%7==0)shade=color(0x21120d);
        Path shape;
        for(int j=0;j<=13;j++){
            V a=at(lerp(start,end,j/13.));if(j==0)shape.M(a);else shape.L(a);
        }
        p.stroke(shape,shade.alpha(r(.55,.94)),max(.29,w));
        double f=sat(band+r(-.13,.095)+.043*q),g=min(.99,f+r(.078,.244));
        if(i%3){
            Arc pick{at(f),at(lerp(f,g,.36)),at(lerp(f,g,.63)),at(g)};
            p.slash(pick,max(.28,w*1.48),mix(color(0x9c5527),color(0xf4b965),r(.18,.91)).alpha(.81));
        }
    }
    Arc a=arc.section(.21,.77);
    p.lick(a,.3,width*.26,width*.14,.3,C(0xf6b95b,.23)*lum);
    p.slash({a.a+normal(.25)*width*.27,a.b,a.c,a.d+normal(.72)*width*.41},.94,C(0xffda82,.68)*lum);
}
inline void coil(const Pen& p,V a,double width,double rise,double angle,double lum,int key){
    p.push();p.move(a);p.turn(angle);
    Rand rng(key*73+8);
    double bend=rng(-.46,.39),swell=rng(.79,1.15);
    Arc back{{-.81*width,-.02*rise},{(-1.91+bend)*width,.56*rise},{(-.56+bend)*width,1.12*rise},{(.41+bend)*width,.97*rise}};
    Arc front{{.53*width,0},{1.61*width*swell,.4*rise},{(1.4+bend)*width,.87*rise},{(-.57+bend)*width,.89*rise}};
    p.dab({-.1*width,.47*rise},width*.86,rise*.46,0,C(0x321709)*lum);
    p.glow({.13*width,.38*rise},width*1.04,rise*.40,C(0x55260d,.62)*lum,.18);
    lock(p,{{.1*width,.14*rise},{-.37*width,.49*rise},{.44*width,.57*rise},{-.69*width,.72*rise}},width*.43,lum*.61,key+007);
    lock(p,back,width*.58,lum*.78,key*3+1);
    lock(p,front,width*.82,lum,key*7+3);
    lock(p,{{-.44*width,.94*rise},{-1.06*width,.64*rise},{.03*width,.49*rise},{.46*width,.64*rise}},width*.48,lum*1.09,key+211);
    p.pop();
}
inline void hairUnder(const Pen& p){
    Path veil("M -132 -62 Q -112 -143 -20 -143 Q 63 -163 106 -92 Q 140 -88 135 -23 Q 166 6 142 42 C 151 84 107 113 100 128 Q 82 145 55 126 C 76 81 29 69 -16 85 Q -44 128 -72 130 C -105 145 -187 114 -161 61 Q -207 17 -159 -17 Q -171 -69 -132 -62 Z");
    p.glaze(veil,{-29,-63},160,199,{{0,0x8f531e},{.46,0x5a2d13},{.79,0x381c0f},{1,0x1c0e09}},.43);
    p.glow({-107,66},80,98,C(0x1b0d08,.65));
    p.glow({93,62},63,101,C(0x170b08,.69));
    lock(p,{{-40,78},{-41,111},{-89,150},{-109,114}},22,.56,74);
    lock(p,{{-33,75},{-32,106},{-72,134},{-113,131}},14,.53,79);
    lock(p,{{52,61},{78,117},{46,151},{85,133}},16,.57,201);
    lock(p,{{94,67},{117,95},{83,141},{60,138}},16,.57,205);
    coil(p,{-40.,72},15,57,.57,.58,241);
    coil(p,{-65.,75},15,56,-.12,.67,243);
    coil(p,{67.,65},18,82,-.14,.51,245);
    Rand r(7714);
    for(int j=0;j<18;j++){
        double dx=r(76,132),dy=r(-98,96);
        V a{dx,dy};
        coil(p,a,r(9,23),r(37,72),r(-.77,.93),r(.49,.83),j+67);
    }
    for(int j=0;j<21;j++){
        double dx=r(-146,-66),dy=r(-92,105);
        V a{dx,dy};
        coil(p,a,r(13,27),r(45,75),r(-.86,.82),r(.51,.88),j+107);
    }
}
inline void hairLights(const Pen& p){
    // The parting sits off centre above the forehead. A cold blue ribbon
    // is picked up once in the hair and again in the turned sleeve.
    Path gold("M -91 -16 Q -93 -70 -47 -80 Q 3 -92 29 -105 C 52 -99 73 -78 79 -41 Q 103 -55 98 -83 Q 74 -139 29 -146 C -15 -154 -65 -141 -78 -132 C -112 -127 -160 -73 -142 -31 Z");
    p.glaze(gold,{-16,-103},120,69,{{0,0xc38744},{.32,0x9d6030},{.69,0x75401d},{1,0x3c200f}});
    Rand r(98217);
    for(int i=0;i<10;i++){
        double v=i/9.;
        Arc t{{27.-7*v,-108.-21*v},{-12.-10*v,-74.-72*v},{-94.-15*v,-107.-58*v},{-99.-47*v,9.-74*v}};
        lock(p,t,r(12,19),r(.81,1.18),731+i);
    }
    for(int i=0;i<6;i++){
        double v=i/5.;
        Arc t{{20.+13*v,-108.-20*v},{78.+17*v,-102.-35*v},{77.+45*v,-58.-62*v},{78.+58*v,-27.-5*v}};
        lock(p,t,r(10,19),r(.82,1.05),922+i);
    }
    lock(p,{{29,-104},{7,-81},{-54,-93},{-74,-57}},11.5,1.15,712);
    lock(p,{{-66,-67},{-95,-54},{-75,-24},{-101,-7}},16.1,1.12,727);
    lock(p,{{-60,-85},{-95,-83},{-120,-7},{-84,12}},17.5,.97,729);
    for(int i=0;i<5;i++){
        V a{-93.+r(-19,7),-55.+i*29};
        coil(p,a,r(17,27),r(47,74),r(-.28,.88),r(.88,1.28),146+i);
    }
    for(int i=0;i<5;i++){
        V a{r(-135,-107),-56.+i*34};
        coil(p,a,r(15,25),r(52,77),r(-.68,.57),r(.67,1.11),389+i);
    }
    for(int i=0;i<4;i++){
        V a{r(102,125),-45.+i*37};
        coil(p,a,r(12,20),r(48,63),r(-.91,.61),r(.70,.95),488+i);
    }
    coil(p,{84.,39},14,47,-.34,.73,891);
    lock(p,{{80,15},{77,43},{97,74},{81,91}},10,.73,291);
    lock(p,{{-84,43},{-77,87},{-99,102},{-77,122}},15,.80,487);
    lock(p,{{70,101},{62,121},{83,145},{90,125}},9,.69,715);
    lock(p,{{83,100},{75,110},{60,144},{50,133}},8.5,.69,717);
    lock(p,{{-48,83},{-58,119},{-95,137},{-100,119}},15,.57,715);
    for(int j=0;j<15;j++){
        V a{-72+r(-14.,14.),107.+r(-10.,9.)},b=a+V(r(-19.,17.),r(15.,31.));
        p.stroke(Arc{a,a+V(22,21),b+V(-25,-8),b},C(j%3?0x59280f:0xbb8545,r(.32,.81)),r(.31,.93));
    }
    p.glow({-100,76},37,66,C(0x542710,.31),.51);
    // Fine hairs laid last, including a small uncombed hook on the temple.
    for(int i=0;i<42;i++){
        V a{r(-88,35),r(-105,-89)};
        V b=a+V(r(-37,14),r(11,28));
        p.slash({a,a+V(r(-13,2),17),b+V(6,-5),b},r(.42,1.06),i%4?C(0x582b14,r(.22,.68)):C(0xcb8641,.64));
    }
    Arc stray{{-73,-61},{-62,-28},{-89,-11},{-72,1}};
    p.slash(stray,1.83,C(0x5d2d17,.79));
    p.slash(stray+V(1.31,.23),.67,C(0xe8a15b,.79));
    for(int side:{-1,1}){
        double s=side;
        for(int j=0;j<13;j++){
            V a{r(85.,121.)*s,r(-78,62)};
            V b=a+V(s*r(16,64),r(15,66));
            p.stroke(Arc{a,a+V(s*r(15,35),-19),b+V(s*27,r(-36,13)),b},C(j%2?0x4b2513:0xd6a254,r(.27,.66)),r(.35,.83));
        }
    }
    Arc band{{-143,-27},{-134,-117},{-66,-161},{38,-129}};
    p.stroke(band,C(0x170f0b,.66),16.8);
    p.stroke(band,0x0b4442,13.44);
    p.stroke(band+V(-2.3,-3.1),C(0x5d9381,.69),4.15);
    seedLine(p,band,31,3.14,.91,3821);
    posyBow(p,{-126,-66},.78,.37,.79,773);
    goldCord(p,{{-125,-60},{-150,-28},{-128,14},{-151,57}},3.1,.81,27);
    pearl(p,{-151,59},6.3,.97);
    // A small ear under a single loop of hair, with the drop pearl.
    p.dab({-80,23},12,20,-.29,C(0x73371d));
    p.dab({-78,20},10,17,-.24,C(0xd88256));
    p.glow({-80,21},8,13,C(0x923f27,.9),-.32);
    p.glow({-79,15},7,9,C(0xf1a76f,.51),.36);
    p.glow({-79,25},7,9,C(0xa94121,.7),.16);
    p.slash({{-83,20},{-87,8},{-73,7},{-73,16}},2.1,C(0xffbc83,.73));
    p.slash({{-78,34},{-72,33},{-73,24},{-76,22}},2.58,C(0xf19b66,.65));
    p.slash({{-80,15},{-76,12},{-72,16},{-77,23}},2.21,C(0x8a3925,.57));
    p.slash({{-82,18},{-80,25},{-76,21},{-74,26}},2.57,C(0xffbc8c,.71));
    p.slash({{-75,18},{-79,26},{-80,33},{-74,31}},2.98,C(0xbb5b3a,.79));
    stud(p,{-75,34},4.17,.95);
    lock(p,{{-76,-64},{-83,-42},{-104,-12},{-82,12}},11,.95,997);
}
inline void earDrop(const Pen& p,double swing){
    p.push();p.move({-75,34});p.turn(swing);p.move({75,-34});
    p.stroke(oval({-74,40},3.8,5.1),0xbb743c,1.46);
    pearl(p,{-73,49},6.31,1.05);
    pearl(p,{-72.7,60.8},7.71,.97);
    p.dash({-77,56},{-73,54},1.6,C(0xffffe6,.96));
    p.pop();
}
} // namespace oils
