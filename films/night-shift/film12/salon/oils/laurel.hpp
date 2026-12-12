#pragma once
#include "ormolu.hpp"

namespace oils::laurel {
inline void blade(const Pen& p,V root,V tip,double w,double l,int key,bool underside=false){
    Rand r(767+key*81);
    V d=tip-root,n=perp(unit(d));
    Arc rib{root,root+d*.31+n*r(-.52,.54)*w,root+d*.73+n*r(-.83,.82)*w,tip};
    Path stripe;
    stripe.M(root).B(rib.b+n*w*.78,rib.c+n*w*1.20,tip)
        .B(rib.c-n*w*.74,rib.b-n*w*1.29,root).close();
    C low=underside?0x30402b:0x152016,middle=underside?0x686941:0x354324,upper=underside?0xb2ae73:0x849050;
    double v=tip.y<root.y?.97:.82;
    p.wash(stripe,rib.at(.54)-n*w*.64,rib.at(.54)+n*w*.66,
        {{0,low*(v*.61*l)},{.22,middle*(v*.99*l)},{.485,low*(v*.84*l)},
         {.511,upper*(v*.85*l)},{.66,middle*(v*1.38*l)},{1,low*(v*1.57*l)}});
    p.slash(rib,w*.075,C(0xd0b168,.85)*l);
    p.slash({root,rib.b+n*w*.78,rib.c+n*w*1.2,tip},w*.103,C(0xadb167,.68)*l);
    p.push();p.cut(stripe);
    for(int i=0;i<5;i++)for(double side:{-1.,1.}){
        double u=r(.11,.158)+.143*i;
        V a=rib.at(u),b=rib.edge(min(1.,u+.12),side*w*.87);
        p.slash({a,a+d*.052,b-d*.048,b},w*.028,C(0xb2a268,.71)*l);
    }
    p.pop();
}
inline void twig(const Pen& p,Arc stem,double width,double leafSize,double light,int key,int count){
    p.lick(stem,width*.64,width*.49,width*.26,.16,C(0x44331c)*light);
    p.slash(stem+V(-.74,-.92),width*.31,C(0xba8e44)*light);
    Rand r(key);
    for(int j=0;j<count;j++){
        double t=(j+r(.13,.84))/count;
        double side=j%2?1.:-1.;
        V q=stem.at(t);
        V d=rotate(stem.dir(t),side*r(.43,1.51));
        double w=leafSize*r(.41,.94)*lerp(1.,.69,t);
        blade(p,q,q+d*w+V(0,r(-.17,.31)*w),w*r(.175,.317),light*r(.51,1.38),key*4+j,j%4==0);
    }
    blade(p,stem.d,stem.d+rotate(stem.dir(1),.19)*leafSize*.52,leafSize*.115,light*.91,key+152,true);
}
inline void grape(const Pen& p,V centre,double rx,double ry,int variety,double l,int key){
    double a=.43*sin(key*2.24);
    C high=variety?0xf1d180:0x857586,mid=variety?0x9c7f35:0x483548,dark=variety?0x442e15:0x1e1622;
    p.dab(centre+V(1,ry*.30),rx*1.1,ry*.99,a,C(0x140e09,.63));
    p.glaze(oval(centre,rx,ry,a),centre-V(.27*rx,.39*ry),rx*1.33,ry*1.39,
        {{0,high*l},{.36,mix(high,mid,.57)*l},{.66,mid*l},{.93,dark*l},{1,mix(mid,dark,.64)*l}},a);
    p.dab(centre-V(.36*rx,.46*ry),rx*.19,ry*.12,-.43,C(0xffe7a9,.84)*l);
    p.dab(centre-V(.11*rx,.54*ry),rx*.081,ry*.058,-.42,C(0xffe7a9,.82)*l);
    p.glow(centre+V(.31*rx,.65*ry),rx*.75,ry*.27,C(variety?0xee8928:0x924d37,.42)*l,-.17);
}
inline void bunch(const Pen& p,V pos,double drop,double size,double angle,double light,int variety,int key){
    p.push();p.move(pos);p.turn(angle);
    Arc stem{{0,-16},{21,17},{-8,drop*.57},{-6,drop*.95}};
    p.stroke(stem,C(0x5b4124)*light,4);
    Rand r(key);
    for(int i=0;i<6;i++){
        double t=i*.2;
        int n=6-i;
        for(int j=0;j<n;j++){
            double y=t*drop+r(-.4,.34)*size;
            V v{(j-(n-1)*.5)*size*1.31+7*sin(t*6.3)+r(-.46,.31)*size,y};
            grape(p,v,size*r(.77,1.19),size*r(.91,1.34),variety,light*r(.54,1.07),i+j*13+key);
        }
    }
    for(int i=0;i<3;i++){
        V v{r(-1.7,1.4)*size,i*drop*.17};
        grape(p,v,size*r(.92,1.02),size*r(1.08,1.31),variety,light*r(.81,1.11),i*7+key);
    }
    p.pop();
}
inline void lemon(const Pen& p,V at,double size,double angle,double l,int key){
    p.push();p.move(at);p.turn(angle);p.scale(size/39,size/39);
    Path fruit("M -38 -2 Q -33 -29 -10 -31 C 10 -34 19 -26 33 -12 Q 35 -10 40 -8 Q 48 -2 41 1 Q 35 4 33 12 C 25 25 -8 37 -28 19 C -32 15 -33 12 -36 11 Q -44 7 -38 -2 Z");
    p.push();p.move({6.,7.});p.fill(fruit,C(0x241006,.63));p.pop();
    p.glaze(fruit,{-13,-16},53,44,{{0,C(0xffe591)*l},{.36,C(0xeabe5c)*l},{.68,C(0xc28828)*l},
             {.83,C(0x9f5815)*l},{1,C(0x643513)*l}},.18);
    p.push();p.cut(fruit);
    p.glow({16,-16},17,12,C(0xbed060,.38)*l,-.31);
    p.glow({15,19},24,10,C(0xfbb140,.36)*l,-.31);
    p.load({{-32,-11},{-16,-27},{-11,-22},{-2,-26}},4.2,C(0xffebb0,.64)*l,13,key);
    Rand r(key+9);
    for(int i=0;i<281;i++){
        V a=r.scatter(43,34);
        p.dab(a,r(.11,.73),r(.22,1.07),.19,i%3?C(0x995412,r(.12,.49))*l:C(0xffefaf,r(.31,.96))*l);
    }
    p.pop();
    p.slash({{-34,12},{-36,5},{-42,4},{-38,-2}},3.8,C(0x553b16,.84)*l);
    p.slash({{34,-10},{40,-8},{43,-6},{44,-4}},2.3,C(0xffde87,.88)*l);
    p.pop();
}
inline void blossom(const Pen& p,V q,double r,double light,int seed){
    p.push();p.move(q);
    Rand brush(seed);
    for(int j=0;j<5;j++){
        p.turn(tau/5.+brush(-.09,.13));
        double h=brush(.67,.97)*r;
        Path a;a.M({0,0}).B({-r*.62,-h*.64},{-h*.35,-h},{-.11*h,-h})
         .Q({0,-h*.93},{.14*h,-h}).B({h*.52,-h*.91},{r*.46,-h*.61},{0,0}).close();
        p.wash(a,{0,-h},{1.,1.},{{0,C(0xffefc4)*light},{.58,C(0xe1cf9e)*light},{1,C(0x674222)*light}});
        p.dash({0,-h},{.06*r,-.17*h},r*.11,C(0xfffaec,.66)*light);
    }
    p.dot({},r*.22,C(0x815521)*light);
    for(int j=0;j<8;j++)p.dot(brush.scatter(r*.18,r*.14),r*.055,C(0xf6c568,.98)*light);
    p.pop();
}
} // namespace oils::laurel
