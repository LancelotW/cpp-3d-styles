#pragma once
#include "arcade.hpp"
namespace oils {
// A wool hunting carpet. Lac red, fustic, indigo and the nearly cream
// ground recur in different proportions from the field to the selvedge.
namespace rug {
constexpr C ink{0x302823},indigo{0x243334},blue{0x405657},russet{0x82381f},lac{0x9c3920};
constexpr C madder{0xb9623a},twig{0x79652d},honey{0xe5b464},cream{0xf5d597},bone{0xe9d5a7},pale{0xc89556};
inline void floret(const Pen& p,V a,double r,C c,C edge,C heart,int petals=8,double phase=0){
    Path q;
    for(int j=0;j<petals;j++){
        double angle=phase+tau*j/petals;
        V f=polar(angle),l=perp(f);
        V t=a+f*r*(j%2?.88:1.);
        if(j==0)q.M(a+polar(angle-pi/petals)*(r*.53));
        q.L(t-l*(r*.15)).L(t+l*(r*.138)).L(a+polar(angle+pi/petals)*(r*.54));
    }
    q.close();p.stroke(q,edge,max(.74,r*.226));p.fill(q,c);
    p.dot(a,r*.44,edge);p.dot(a,r*.31,heart);
    if(r>13.)for(int k=0;k<petals;k++){
        V d=polar(phase+k*tau/petals);
        p.dash(a+d*(r*.46),a+d*(r*.81),r*.087,heart);
    }
}
inline void leaf(const Pen& p,V a,double r,double angle,C shade,C border,C vein) {
    p.push();p.move(a);p.turn(angle);p.scale(r,r);
    Path q("M -18 0 L -10 -4 -12 -8 -3 -7 3 -12 3 -8 11 -9 9 -6 19 -1 10 4 12 8 4 7 1 13 -4 8 -11 9 -9 5 Z");
    p.stroke(q,border,2.14);p.fill(q,shade);
    p.line({-15,.3},{14,-1},vein,1.58);
    p.line({-1,-1},{3,-6},vein,1.33);
    p.line({-5,0},{0,5},vein,1.24);
    p.pop();
}
inline void heart(const Pen& p,V a,double scale,double angle,bool cold,double shade=1){
    p.push();p.move(a);p.turn(angle);p.scale(scale,scale);
    C heart=(cold?russet:indigo)*shade;
    C leaf=(cold?indigo:lac)*shade;
    C bright=(cold?madder:blue)*shade;
    C gleam=cream*shade;
    C outline=(cold?bone:honey)*shade;
    Path jewel("M 0 -61 L 9 -51 12 -45 22 -46 23 -37 35 -39 31 -30 43 -26 37 -16 49 -11 40 -3 48 7 39 11 41 21 35 20 36 31 24 33 18 41 9 38 0 45 -9 38 -18 42 -24 33 -37 31 -35 19 -43 23 -39 10 -49 6 -41 -3 -49 -12 -38 -17 -43 -27 -31 -30 -35 -39 -23 -37 -23 -46 -12 -45 -9 -51 Z");
    p.stroke(jewel,ink,7.);p.stroke(jewel,outline,4.2);p.fill(jewel,leaf);
    for(int i:{-1,1}){
        p.push();p.scale(i,1);
        Path petal("M 4 19 L 10 -6 21 -23 23 -35 30 -25 27 -17 35 -16 29 -9 35 -5 29 1 30 10 24 11 20 19 11 24 Z");
        p.stroke(petal,outline,2.3);p.fill(petal,bright);
        p.stroke("M 7 19 C 21 6 24 -9 24 -20",heart,2.9);
        for(int j=0;j<5;j++)p.dot({14.+j*3,13.-7*j},1.61,gleam);
        p.fill(Path{{4,-31},{11,-43},{17,-38},{15,-27},{9,-17}},heart);
        p.fill(Path{{10,-35},{12,-39},{15,-34},{12,-29}},gleam);
        p.pop();
    }
    p.fill(Path{{0,-46},{10,-19},{5,-2},{0,4},{-5,-2},{-10,-19}},gleam);
    p.fill(Path{{0,-31},{5,-16},{0,-7},{-4,-16}},heart);
    floret(p,{0,14},16,heart,gleam,leaf,8,pi*.125);
    p.dot({0,35},3,gleam);
    p.pop();
}
inline void scroll(const Pen& p,Arc a,C edge,C c,double width){
    p.stroke(a,edge,width*1.62);
    p.stroke(a,c,width);
}
inline void beast(const Pen& p,V a,int side,double size,C body,C edge,C spot){
    // A split-stitch hare dissolves into the serrated leaves.
    p.push();p.move(a);p.scale(size*side,size);p.turn(.13);
    Path q("M -51 -10 L -46 -2 -40 -10 -26 -17 -9 -13 7 -6 19 -11 16 -16 0 -26 -10 -39 6 -33 23 -24 15 -37 13 -47 26 -36 34 -21 43 -19 52 -12 53 -7 42 -3 31 -4 24 8 19 12 28 16 46 16 50 21 27 22 13 18 5 10 -7 13 -19 9 -22 16 -45 23 -56 20 -43 17 -33 11 -40 7 -42 5 -51 3 Z");
    p.stroke(q,edge,3.6);p.fill(q,body);p.dot({40,-13},2.3,edge);
    p.dash({-33,-10},{-18,-5},2.3,spot);p.dash({22,-26},{8,-32},1.9,spot);
    p.stroke("M -25 6 Q -17 0 -27 -4 M 8 8 L 23 8 26 -2",edge,1.9);
    p.dot({-3,-5},2.2,spot);p.dot({1,1},1.8,spot);
    p.pop();
}
inline void groundMedallion(const Pen& p,double u,int key){
    Rand r(key+146);
    p.push();p.move({u,0});
    double y=219+r(-5,5);
    for(int side:{-1,1}){
        p.push();p.move({0,y});p.scale(1,side);
        Arc stem{{0,127},{52,55},{107,40},{176,97}};
        scroll(p,stem,russet,cream,3.8);
        scroll(p,{{176,97},{221,135},{251,66},{202,44}},indigo,twig,3.);
        scroll(p,{{168,87},{141,52},{150,21},{182,27}},russet,twig,2.8);
        p.stroke("M 148 84 L 108 62 99 23 77 12",indigo,2.91);
        for(int k=0;k<6;k++){
            double a=k/6.+.084;
            V v=stem.at(a),t=stem.dir(a);
            double t0=atan2(t.y,t.x)+(k%2?.87:-.9);
            leaf(p,v+polar(t0)*12.,r(.63,.9),t0,k%3?madder:blue,russet,bone);
        }
        for(double x:{43.,117.,180.,244.}){
            double yy=127+9*cos(x*.044);
            floret(p,{x,yy},r(7,14),x<167?blue:russet,ink,cream,6,.4);
            p.dash({x-6,yy+17},{x+7,yy+15},3.1,twig);
        }
        heart(p,{59,82},.57,-.88,side>0,.95);
        floret(p,{186,28},12.,lac,twig,cream,8);
        floret(p,{201,46},18.,madder,indigo,honey,8,pi/8);
        p.pop();
    }
    p.push();p.move({0,y});p.scale(1.18,1.);
    Path flower;
    for(int i=0;i<40;i++){
        double a=i*tau/40.;
        double w=i%2?76:92;
        V q(w*cos(a),w*1.20*sin(a));
        if(i==0)flower.M(q);else flower.L(q);
    }
    flower.close();p.stroke(flower,russet,8);p.stroke(flower,honey,5);p.fill(flower,indigo);
    for(int i=0;i<12;i++){
        double a=i*tau/12.;
        V v=polar(a);
        leaf(p,{v.x*64,v.y*73},.79,a,i%2?lac:twig,cream,madder);
    }
    floret(p,{0,0},53.,russet,honey,cream,12,.18);
    floret(p,{0,0},27.,cream,indigo,madder,10,.33);
    p.pop();
    beast(p,{158,y},key%2?1:-1,.84,cream,russet,twig);
    p.pop();
}
inline void borderMedallion(const Pen& p,double x,int i){
    p.push();p.move({x,538});
    for(int j:{-1,1}) {
        p.push();p.scale(1,j);
        Arc s{{-20,24},{68,98},{178,108},{255,18}};
        scroll(p,s,ink,honey,5.3);
        for(int k=0;k<6;k++){
            double t=.12+k*.144;
            V v=s.at(t);double a=atan2(s.dir(t).y,s.dir(t).x)+(k%2?-.97:1.39);
            leaf(p,v+polar(a)*13,.91,a,k%2?lac:blue,cream,honey);
        }
        p.pop();
    }
    heart(p,{0,0},1.29,i%2?.08:pi-.11,i%2,.99);
    for(int k:{-1,1})floret(p,{64.,39.*k},16,lac,ink,cream,7,k*.14);
    floret(p,{124,0},39,honey,indigo,lac,10,pi*.19);
    floret(p,{124,0},21,blue,cream,madder,7,.23);
    for(int k:{-1,1}){
        leaf(p,{185.,20.*k},1.08,.49*k,indigo,honey,cream);
        floret(p,{175.,54.*k},14,cream,indigo,madder);
    }
    p.pop();
}
inline void rug(const Pen& p){
    p.push();p.move({0,1012});
    CGContextConcatCTM(p.c,CGAffineTransformMake(1,0,.136,.661,-36,0));
    const double left=p.clip.x-500,right=p.clip.right()+390;
    p.wash(rect(left,-3,right-left,831),{0,0},{0,801},{{0,0x603723},{.024,0xad6b37},{.071,0xd8a156},
       {.20,0xe1b575},{.38,0xe8bf7c},{.51,0xcd9151},{.56,0x964c29},{.79,0x8a381d},{1,0x542d1a}});
    p.fillBox({left,0,right-left,51},indigo);
    p.fillBox({left,391,right-left,51},blue);
    p.fillBox({left,439,right-left,205},lac);
    p.fillBox({left,643,right-left,93},indigo);
    p.fillBox({left,737,right-left,87},madder);
    for(double y:{3.,47.,58.,384.,390.,439.,447.,635.,642.,651.,724.,735.,752.,797.,808.,820.}){
        p.line({left,y},{right,y},ink,6.5);
        p.line({left,y},{right,y},y>751?cream:honey,2.73);
    }
    for(double y:{24.,416.,773.}){
        for(int i=int(floor(left/54));i<=int(right/54)+1;i++){
            double x=i*54.;
            p.stroke(Path{{x-26,y},{x,y-16},{x+26,y},{x,y+16}},i%2?honey:cream,2.2);
            floret(p,{x,y},11,i%2?lac:honey,ink,cream,6,.48);
            p.dot({x+26,y-10},2.4,madder);
            p.dot({x+27,y+11},2.5,cream);
        }
    }
    for(int i=int(floor(left/347));i<=int(ceil(right/347.));i++){
        groundMedallion(p,i*347.+82,i);
        heart(p,{i*347.+334.,220},.81,pi*.5,true);
        for(int k:{0,1})floret(p,{i*347.+333.,108.+211*k},19,twig,indigo,cream,9);
    }
    for(int i=int(floor(left/250));i<=int(ceil(right/250));i++)
        borderMedallion(p,i*250.+63,i);
    for(int i=int(floor(left/91));i<=int(ceil(right/91));i++){
        double a=i*91.;
        p.stroke(Path{{a-39,686},{a-18,668},{a+14,668},{a+34,687},{a+14,710},{a-18,710}},madder,3.1);
        floret(p,{a-4,688},20,i%2?lac:twig,cream,indigo,8);
        leaf(p,{a+40,688},.81,i%2?-.64:.66,russet,honey,cream);
    }
    // Crosswise shear marks, broken by the folds in the nap.
    for(int j=0;j<21;j++){
        double y=j*39.2;
        for(int i=int(floor(left/84));i<=int(ceil(right/84));i++){
            Rand r(uint32_t(49151+641*i+159169*j));
            for(int k=0;k<10;k++){
                V a{i*84+r(0,85),y+r(0,40)};
                p.dash(a,a+V(r(7,43),r(-.8,.9)),r(.32,1.72),k&1?C(0xffde95,r(.12,.45)):C(0x2b110d,r(.075,.29)));
            }
        }
    }
    p.sweep({0,-10},{0,848},{{0,C(0x2d1410,.43)},{.12,C(0xeead58,.18)},{.34,C(0xfad889,.21)},
                       {.61,C(0x813b16,.19)},{.79,C(0x552209,.21)},{1,C(0x2c1715,.44)}});
    p.pop();
}
inline void pavement(const Pen& p){
    auto left=p.clip.x-260,right=p.clip.right()+260;
    p.wash(rect(left,947,right-left,940),{0,947},{0,1790},{{0,0x6f4d31},{.059,0xcc9f5b},{.12,0xe7c991},
               {.45,0xac7845},{.57,0x92643e},{.62,0x5b351d},{.74,0xba8a4c},{1,0x57331f}});
    for(int i=int(floor(left/237));i<=int(ceil(right/237));i++){
        double x=i*237.;
        p.fill(Path{{x,948},{x+237,948},{x+550,1790},{x+313,1790}},i%2?C(0x5b432e,.36):C(0xdebd8f,.21));
        p.line({x,948},{x+313,1790},C(0x533d28,.7),3.);
        p.line({x+3,951},{x+317,1790},C(0xfed98c,.63),2.);
    }
    p.fillBox({left,997,right-left,37},C(0x332016,.75));
    rug(p);
    for(int i=int(floor(left/8));i<=int(ceil(right/8));i++){
        Rand r(i*7613+71);
        V a{i*8.,1550+r(-1.,6)};
        V b=a+V(r(-18,32),r(34,77));
        p.lick({a,a+V(-2,18),b+V(-3,-13),b},3.8,5,4,.2,C(0x3b2618,.78));
        for(int k=0;k<3;k++){
            V e=b+r.scatter(5.,13.);
            p.lick({a+r.scatter(4,0),a+V(1,17),e+V(1,-13),e},1.5,2,1.9,.3,
               mix(C(0x624326),C(0xd3af78),r()));
        }
    }
    // Light falls in irregular pools under the arches.
    for(int k=0;k<12;k++){
        double x=spans[k]+(spans[k+1]-spans[k])*.63;
        if(p.clip.touches(x-1240,x+1240)){
            p.glow({x,1167},795,455,C(0xffd796,.182),-.24);
            p.fill(Path{{x-1102,947},{x-563,948},{x-74,1790},{x-697,1790}},C(0x211209,.22));
            p.glow({x-721,1334},367,600,C(0x221112,.21),-.35);
        }
    }
    if(p.clip.touches(0,2167)){
        p.glow({749,1197},594,277,C(0x25130c,.66),-.12);
        p.glow({117,1016},816,779,C(0x170e08,.75));
        p.glow({1290,1139},531,212,C(0xffdc91,.16),-.16);
    }
}
} // namespace rug
} // namespace oils
