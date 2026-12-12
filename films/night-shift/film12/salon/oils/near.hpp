#pragma once
#include "laurel.hpp"
#include "shutter.hpp"
namespace oils::bronze {
inline void tazza(const Pen& p,double phase,double breeze) {
    foot(p,phase,.66,true);
    Arc twig{{19,-167},{83,-246},{143,-216},{213,-283+24*breeze}};
    laurel::twig(p,twig,5,114,.72,707,11);
    laurel::twig(p,{{43,-182},{12,-242},{-104,-222},{-157,-282+31*breeze}},6,99,.83,205,11);
    p.dab({0,-166},162,29,0,C(0x211305));
    for(int j=0;j<7;j++){
        double a=j*2.17,x=cos(a),y=sin(a);
        laurel::lemon(p,{108*x,-184+34*y},39+.31*j,a*.46,.62+.23*y,j*831);
    }
    Path shell("M -164 -171 C -143 -141 -137 -96 -53 -78 Q 9 -61 48 -78 C 116 -89 157 -141 164 -171 Q 8 -127 -164 -171 Z");
    p.glaze(shell,{-77,-149},193,81,{{0,0x577374},{.39,0x314749},{.67,0x1b2928},{.91,0x131414},{1,0x271b14}});
    for(int i=-14;i<=14;i++){
        double a=i*.171+phase,co=cos(a),sn=sin(a);if(abs(a)>=pi*.49)continue;
        Arc q{{sn*49,-86+co*8},{sn*108,-96+co*12},{sn*138,-116+co*13},{sn*157,-161+co*18}};
        gildedLeaf(p,q,19*co,.47*(1.-.44*sn));
    }
    bead(p,-171,162,13,24,phase,.71);
    bead(p,-161,160,5,24,phase,.62);
    bead(p,-88,67,6,12,phase,.52);
    for(double side:{-1.,1.}){
        p.push();p.scale(side*cos(phase),1);
        metalLoop(p,{{126,-121},{228,-129},{214,-247},{149,-181}},14,side<0?.75:.51);
        knot(p,{146,-182},18,10,.57);
        p.pop();
    }
    laurel::bunch(p,{-67.-phase*87,-183},128,13,.038+.12*breeze,.65,0,189);
    laurel::twig(p,{{4,-175},{87,-152},{93,-131},{165,-163+23*breeze}},4,64,.61,971,9);
    laurel::twig(p,{{-18,-171},{-124,-222},{-180,-158},{-218,-121+41*breeze}},5,90,.64,991,9);
    laurel::blossom(p,{-90,-191},23,.75,725);
    laurel::blossom(p,{-106,-165},14,.78,702);
}
inline void passing(CGContextRef cg,double t,double lens,double mark,bool tall){
    double yaw=atan((lens-mark)/1830.)*.70;
    double centre=mark+(mark-lens)*.464;
    double base=tall?1253.:1416.;
    double top=tall?655.:962.;
    double half=361.;
    CGRect clip=CGContextGetClipBoundingBox(cg);
    Box view{centre-half,top,2*half,1854.-top};
    if(!CGRectIntersectsRect(clip,view))return;
    Board surface(view,1.12);Pen p(surface.cg,view);
    p.move({centre,base});
    p.scale(tall?1.02:1.05,tall?1.10:1.06);
    marble(p,yaw,687,.78);
    if(tall)jar(p,yaw);
    else tazza(p,yaw,pulse(t,16.905,.105)-.62*pulse(t,17.03,.09));
    surface.scumble(1.21,1.,2);
    travel(surface.cg,tall?31.:29.);
    Panel output;output.adopt(surface);output.draw(cg);
}
} // namespace oils::bronze
namespace oils {
inline void foreground(CGContextRef cg,double t,double centreX){
    if(t<14.62||t>17.41)return;
    bronze::passing(cg,t,centreX,4910.,true);
    bronze::passing(cg,t,centreX,9220.,false);
}
}
