#pragma once
#include "ribbon.hpp"
namespace oils {
inline void goldCord(const Pen& p,const Arc& a,double diameter,double light=1,int count=0){
    p.stroke(a+V(.9,1.4),C(0x231308,.73),diameter*1.23);
    p.stroke(a,C(0x7b461c)*light,diameter);
    p.stroke(a+V(-.08,-.14)*diameter,C(0xde9944)*light,diameter*.54);
    p.stroke(a+V(-.14,-.29)*diameter,C(0xfde0a1,.81)*light,diameter*.17);
    if(count){
        Rand rnd(6763+count);
        for(int i=0;i<count;i++){
            double t=(i+.5)/count;
            V pt=a.at(t),b=a.dir(t),n=perp(b);
            p.dash(pt-(b*.22+n*.45)*diameter,pt+(b*.3+n*.44)*diameter,diameter*.135,
                   C(0x49210d,rnd(.42,.81)));
            p.dash(pt-(b*.01+n*.47)*diameter,pt+(b*.39+n*.07)*diameter,diameter*.151,
                   C(0xffeda3,rnd(.39,.91))*light);
        }
    }
}
inline void gildedLeaf(const Pen& p,Arc a,double width,double light=1){
    V n0=perp(a.dir(.21)),n1=perp(a.dir(.68));
    Path leaf;
    leaf.M(a.a).B(a.b+n0*(width*.2),a.c+n1*(width*.96),a.d)
        .B(a.c-n1*(width*.58),a.b-n0*(width*.84),a.a).close();
    V n=perp(a.dir(.5));
    auto c=[&](unsigned h){return C(h)*light;};
    p.wash(leaf,a.at(.51)-n*width*.53,a.at(.51)+n*width*.55,
      {{0,c(0xf2ad51)},{.16,c(0xe3a655)},{.26,c(0x9c5424)},{.47,c(0x5e3316)},
       {.57,c(0x9e572c)},{.74,c(0xe1a04a)},{.83,c(0xf5ba66)},{1,c(0x673014)}});
    p.slash(a,max(.5,width*.124),c(0x4d270e));
    p.slash({a.a,a.b+n0*(.27*width),a.c+n1*(.78*width),a.d},max(.6,width*.122),c(0xffdb8a));
}
inline void palmette(const Pen& p,V centre,double scale,double angle,double light=1){
    p.push();p.move(centre);p.turn(angle);p.scale(scale,scale);
    gildedLeaf(p,{{0,1},{0,-11},{-2,-22},{1,-35}},10.9,light);
    for(double i:{-1.,1.}){
        for(int j=0;j<3;j++){
            Arc leaf={{0,0},{(4+j*3)*i,-3.},{(6+j*4.)*i,-13.+3.7*j},{(8+j*7.)*i,-22.+7.1*j}};
            gildedLeaf(p,leaf,8.7-j*1.1,light*(i<0?1.14:.81));
        }
        Arc curl{{0,-2},{8*i,-7},{13*i,-2},{22*i,-3}};
        goldCord(p,curl,2.6,light);
    }
    p.dot({0,.4},3.5,C(0x653219)*light);
    p.dot({-.47,-.78},2.4,C(0xe5a85e)*light);
    p.dab({-.95,-1.25},1.35,.75,-.3,C(0xffdeb0)*light);
    p.pop();
}
inline void rosette(const Pen& p,V anchor,double r,double tilt,double intensity=1){
    p.push();p.move(anchor);p.turn(tilt);
    double k=r/12.;p.scale(k,k);
    for(int j=0;j<8;j++){
        V d=polar(j*pi/4.+.23);
        p.dab(d*6.4,6.2,3.47,j*pi/4.+.23,C(0x603414)*intensity);
        p.dab(d*6.3+V(-.35,-.98),5.7,2.81,j*pi/4.+.23,C(0xb97934)*intensity);
        p.dab(d*8.7+V(-.72,-1.13),2.86,1.32,j*pi/4.+.23,C(0xf6c97e)*intensity);
    }
    pearl(p,{0,0},3.3,intensity);
    p.pop();
}
inline void bandLine(const Pen& p,double x,double y,double width,double height,double light=1){
    Path r=rect(x,y,width,height);
    auto c=[&](unsigned h){return C(h)*light;};
    p.wash(r,{x,y},{x,y+height},{{0,c(0x452210)},{.12,c(0x91542a)},{.23,c(0xffdb8a)},{.38,c(0xf0bb66)},
               {.63,c(0xba722e)},{.84,c(0x77441d)},{1,c(0x341806)}});
}
} // namespace oils
