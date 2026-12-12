#pragma once
#include "ink.hpp"
namespace actor { namespace stencil {

// The nape is held in the rib cage. The ear slides over it as he looks up.
// All dimensions here are millimetres in a frame fixed to the skull.
struct Face {
    double jaw,air,tension,hear,steadiness,glance,aperture,peak,sun,yaw;
    explicit Face(const Pose&p){
        double t=p.clock;
        // Air leaves him after the right leg takes the load. Open the jaw
        // with the breath, keep the upper lip attached to the maxilla.
        hear=seq(t,71.24,71.62,73.61,75.60);
        steadiness=p.focus;
        tension=cap(.86*p.pain+.48*p.shock+.17*p.stall);
        air=cap(.42+.38*p.breathe+.18*tension+.08*std::sin(t*9.14)-.24*hear);
        jaw=.67+6.91*air+1.42*tension;
        glance=cap(.19+.055*p.wind+.06*p.breathe+.65*steadiness+.21*hear-.16*p.shock-.16*p.stall);
        aperture=(4.74+1.26*steadiness+1.21*hear-2.23*tension-.21*air)*(1.-p.blink);
        // A few degrees towards the voices. The ear and temple travel
        // further in projection than the tip of his nose.
        yaw=.59*std::cos(p.phase-.25)+.82*p.wind+4.7*hear+2.28*steadiness;
        peak=1.55*hear+.63*steadiness-1.55*tension-.5*p.breathe;
        sun=seq(t,71.11,71.44,72.03,72.95);
    }
};
inline void headPrint(C c,const Face& f){
    double d=f.jaw,a=f.air;
    m(c,-77,15);b(c,-101,-32,-88,-81,-55,-103);
    b(c,-26,-122,22,-117,44,-92);
    b(c,57,-79,63,-63,65,-43);
    q(c,65.5,-36.1,69.1,-30.2);
    b(c,72.2,-24.2,67.7,-22.5,67.2,-18.4);
    // The bridge turns into the ball of the nose without a hard vertex.
    b(c,67.1,-12.4,73.4,-4.8,78.8,1.3);
    b(c,82.6,5.3,86.1,7.2,86.5,12.4);
    b(c,86.3,17.7,83.7,19.4,79.8,20.2);
    q(c,73.4,21.3,73.3,23.5);
    q(c,73.3,27.3,77.7,33.2);
    b(c,80.2,36.5,82.7,38.6,81.2,40.4);
    q(c,80.9,41.1,78.6,41.5);
    l(c,77.8-.65*a,42.4+d*.59);
    b(c,79,43+d*.77,81.5,44.3+d,80.1,47+d);
    b(c,78.9,50.2+d,75.6,50.6+d,74.5,52.7+d);
    b(c,72.8,56.4+d,76.7,60.3+d,76.5,66+d);
    b(c,76.3,74.3+d,69.1,80.5+d,59.7,80.8+d);
    b(c,48.5,81.9+d,42.1,78.7+d,32.4,75.6+d*.82);
    b(c,23,72+d*.68,5.6,67.2+d*.36,-5.2,62.7+d*.22);
    q(c,-20.9,56.9,-30,47);
    l(c,-53,38);q(c,-70,33,-77,15);
}
inline void hairline(C c){
    m(c,-75.7,28.9);
    q(c,-77.4,20.5,-81.5,13.5);
    b(c,-92,-6.2,-96.6,-33.6,-90,-57);
    b(c,-85.5,-76.8,-75,-92,-57,-104.6);
    b(c,-41,-115.8,-20,-120,2,-118.2);
    b(c,25.4,-116,43.2,-107,51,-88.5);
    l(c,52.4,-83);l(c,49,-79.5);
    q(c,44.7,-77.1,35.1,-76.8);
    q(c,24.2,-75.6,19.4,-68.6);
    q(c,17.3,-62.5,18.5,-54.1);l(c,20.1,-52.1);
    q(c,23.7,-46.3,18.4,-40);
    l(c,14.8,-34.2);q(c,10,-27,9.8,-16.2);
    l(c,9.3,-6.4);l(c,4.3,-4.1);
    q(c,2.5,-19.9,-8.9,-18.1);l(c,-23.6,-5.4);
    q(c,-31,6.2,-41.6,13);
    q(c,-58.5,25.2,-75.7,28.9);
}
// A broken line along a cubic. The little islands of untouched paper between
// scumbled marks are fixed to the head rather than randomized on every pull.
inline Pt along(Pt a,Pt c,Pt d,Pt e,double t){
    double u=1.-t;
    return a*(u*u*u)+c*(3*u*u*t)+d*(3*u*t*t)+e*(t*t*t);
}
inline void crop(const Block&w){
    auto c=w.c;
    hairline(c);w.strike(w.night);
    if(w.mono())return;
    save(c);hairline(c);CGContextClip(c);
    m(c,-90,8);b(c,-112,-82,-47,-131,10,-121);
    q(c,37,-118,54,-88);l(c,25,-102);
    q(c,-3,-111,-27,-100);l(c,-20,-100);
    q(c,-51,-89,-69,-65);l(c,-65,-67);
    q(c,-80,-50,-82,-27);l(c,-78,-38);q(c,-81,-4,-90,8);w.strike(w.inkBlue);
    m(c,-81,-2);q(c,-77,-23,-61,-37);
    l(c,-64,-31);l(c,-53,-42);l(c,-59,-27);
    q(c,-51,-35,-43,-36);
    l(c,-48,-26);l(c,-34,-35);l(c,-38,-20);l(c,-27,-31);
    l(c,-17,-27);l(c,-31,4);q(c,-50,30,-81,32);w.strike(w.inkBlue);
    // The fade is cut into the grain at his temple, over his ear, at the nape.
    Dice d(4791);
    for(int j=0;j<82;j++){
        double u=d(),x=-79+75*u,y=14.-38*u-21.*std::sin(2.1*u)+d(-10,13.4);
        w.paint((j%7==0)?w.shade:w.night);
        double s=d(.7,2.4);
        cut(c,{x,y+1},{x+s,y-3},{x+s*1.91,y-2},s);fill(c);
    }
    m(c,4,-118);q(c,47,-113,56,-85);l(c,50,-77);
    q(c,47,-87,41,-88);l(c,42,-92);
    l(c,35,-90);l(c,36,-94);l(c,27,-96);l(c,28,-98);
    l(c,13,-105);l(c,17,-106);l(c,1,-111);w.strike(w.shade);
    for(int j=0;j<64;j++){
        double u=d(),x=-30+82*u,y=-104.+19*std::pow(u,4)+d(-10,8.);
        double z=d(1.2,3.4);
        w.paint(j%5==0&&u>.68?w.flesh:w.night);
        cut(c,{x-z,y+1.8},{x+z*.31,y-z*1.6},{x+z*1.13,y-1},z);fill(c);
    }
    w.paint(w.terra);
    cut(c,{17,-115},{38,-110},{49,-93},2.65);
    flick(c,{35,-98},{43,-92},2.2,.65);flick(c,{42,-99},{49,-88},2.6,-1.65);fill(c);
    end(c);
    auto edge=[&](Pt a,Pt s,Pt t,Pt z,int n){
        for(int j=0;j<n;j++){
            auto p=along(a,s,t,z,(j+d(.02,.99))/n);
            double size=d(.45,1.62)*(1.+.22*std::sin(j*1.18));
            w.paint(j%7==0?w.inkBlue:w.night);
            dot(c,p.x,p.y,size*1.23,size*d(.57,1.15));
        }
    };
    edge({-81.5,13.5},{-92,-6.2},{-96.6,-33.6},{-90,-57},27);
    edge({-90,-57},{-85.5,-76.8},{-75,-92},{-57,-104.6},24);
    edge({-57,-104.6},{-41,-115.8},{-20,-120},{2,-118.2},24);
    edge({2,-118.2},{25.4,-116},{43.2,-107},{51,-88.5},20);
    edge({50,-80},{31,-77},{16,-74},{18,-55},24);
    edge({18.7,-54},{26,-47},{11,-38},{10,-23},15);
    w.paint(w.glow);
    cut(c,{21,-114},{38,-109},{43,-102},1.48);
    flick(c,{46,-97},{50,-90},1.28,-1.2);fill(c);
}
inline void ear(const Block&w){
    auto c=w.c;
    // The top of the ear disappears into the close crop.
    m(c,5,-10.5);b(c,4.7,-26,-15.7,-33,-25,-22);
    q(c,-32,-13,-26.9,1.5);q(c,-24.5,8.4,-20,13.6);
    b(c,-16,20,-18,25,-11.5,27.6);q(c,-1,31,2.2,20.4);
    l(c,5,10);l(c,2,8.5);w.strike(w.flesh);
    m(c,2.3,-10.4);q(c,-8,-27,-19,-18);q(c,-27,-11,-20,3.5);
    q(c,-15.6,12.4,-14.7,17);q(c,-12.7,20.5,-7.9,19.5);
    l(c,-9,13.5);q(c,-5.4,14.1,-2.6,8.2);
    q(c,-6.9,5.8,-4.3,1.6);q(c,2.9,-.5,1.8,-5);w.strike(w.shade);
    m(c,-.5,-8.6);q(c,-7,-17.2,-17.4,-12.4);
    q(c,-10.3,-12.8,-9.8,-8.6);q(c,-10.1,-6.4,-15.9,-3.5);
    q(c,-21,-1.7,-15.9,8.2);q(c,-16.5,1.4,-9.6,-1.5);
    q(c,-6.3,-8.4,-.5,-8.6);w.strike(tint(w.terra,w.flesh,.18));
    w.paint(w.terra);
    cut(c,{-19.7,-10.7},{-20.2,-4.6},{-15.1,-2.6},2.);
    cut(c,{-10.4,-15.9},{-3.1,-16.8},{1.,-8.7},1.62);fill(c);
    m(c,-5,-4);q(c,-2,-3,-2.9,.9);q(c,-8.7,1.4,-4.8,7.3);
    q(c,-8.9,10.3,-12.5,6.8);q(c,-10.8,.6,-5,-4);w.strike(w.night);
    m(c,-24.2,4.5);b(c,-36,-15,-21,-32,-5.6,-24);
    q(c,2,-20.4,3.3,-11.5);q(c,-6.2,-24,-16.8,-20.7);
    b(c,-24.6,-18.2,-26,-10,-24.2,4.5);w.strike(w.terra);
    m(c,-13,22);q(c,-6,25,0,18);q(c,-1,29,-8,26);w.strike(w.terra);
    w.paint(tint(w.glow,w.terra,.38));cut(c,{-25.9,-9.7},{-26.3,-27},{-7,-23.9},2.57);
    cut(c,{-8,-22.4},{.6,-19},{3,-12},1.84);
    cut(c,{-10.5,24.5},{-6,26},{-2,23},1.8);fill(c);
}
inline void planes(const Block&w,const Face&f){
    C c=w.c;double j=f.jaw;
    // One dark, faceted jaw over a wide arc of reflected wine. The
    // angle of the lower jaw shifts under the fixed plane of the ear.
    m(c,-78,14);l(c,-10,-16);q(c,3,-13,12,-28);
    q(c,8,4,14,21);q(c,15,40,36,54+j*.5);
    q(c,49,64+j,65,69+j);l(c,70,89+j);l(c,-56,58);w.strike(w.shade);
    m(c,-63,20);l(c,-28,-4);l(c,-3,17);q(c,-7,41,10,55);
    l(c,8,48);q(c,23,62,44,74+j*.78);
    q(c,53,79+j,67,80+j);l(c,27,86+j);l(c,-59,55);w.strike(w.inkBlue);
    m(c,-18.5,36.1);q(c,-9,50,22,65+j*.53);
    q(c,4,61.2,-10,56);q(c,-16,48,-18.5,36.1);w.strike(tint(w.wine,w.flesh,.13));
    m(c,15,54+j*.2);q(c,37,72+j*.71,63,78+j);
    l(c,66,80+j);q(c,42,79+j,15,54+j*.2);w.strike(tint(w.wine,w.flesh,.12));
    // Frontal bone. There is a small cold plane at the temple and one
    // broad stroke of warm red joining the bridge and cheek.
    m(c,29,-86);l(c,73,-93);l(c,76,-27.1);
    q(c,50,-33.3,29.2,-26);l(c,32,-35);
    q(c,22,-49,29,-71);l(c,27,-68);w.strike(w.terra);
    m(c,49,-82);q(c,65,-63,72,-39);l(c,73,-28.1);
    q(c,61,-32.7,52,-33.6);l(c,56,-38.4);
    q(c,60,-46.4,49.6,-61.2);l(c,53,-59);w.strike(w.glow);
    m(c,4.5,-29);q(c,21,-46,17,-59);q(c,24,-48,21,-38);
    l(c,24,-40);q(c,22,-28,11.8,-14);l(c,13,4);
    l(c,6,-1.7);w.strike(w.shade);
    m(c,14,-2);q(c,23,-9,34,-8);l(c,56,-9);
    q(c,65,-6,70,.3);l(c,66,5);l(c,56,11);
    q(c,47,17,40,29);l(c,41,24);
    q(c,31,27,27,33);q(c,28,23,21,20);
    l(c,22,18);q(c,19,11,14,-2);w.strike(tint(w.terra,w.flesh,.22));
    m(c,20.7,7.1);q(c,40.4,-9.1,59,-1.2);l(c,65,3);
    q(c,54.6,3.2,37.5,12);l(c,40.1,8.4);
    l(c,23.5,17.1);l(c,29.7,9.1);w.strike(w.terra);
    m(c,25.9,9);q(c,45.3,-5.7,60.7,1.3);l(c,63.4,4.2);
    q(c,53.1,1.6,38.8,7.5);l(c,41.6,5.3);w.strike(w.glow);
    m(c,24.8,30.6);q(c,35.4,16.7,53.8,13.7);
    q(c,43,22.3,45.6,30.6);l(c,42.9,37.4);l(c,38.7,34.3);
    q(c,33,30.7,24.8,30.6);w.strike(tint(w.terra,w.flesh,.45));
    w.paint(w.shade);
    cut(c,{12.4,10.1},{14,36.1+j*.24},{32.6,47+j*.4},3.7);
    cut(c,{24.1,33.8},{29.4,46+j*.41},{42.7,52+j*.43},2.64);fill(c);
    w.paint(w.terra);
    cut(c,{17,20},{17,31+j*.45},{26,39+j*.45},2.48);
    cut(c,{19.2,-27},{22,-33},{22.3,-42},1.71);fill(c);
    w.paint(tint(w.wine,w.flesh,.55));
    cut(c,{3.2,21.7},{10,39.1},{28.4,55+j*.41},2.81);
    cut(c,{18,45.2},{29.6,55.4},{47.8,65+j*.7},2.3);fill(c);
}
inline void nose(const Block&w,const Face&f){
    auto c=w.c;double a=1.07*f.air+.74*f.tension+.23*f.yaw;
    m(c,60,-17.4);l(c,70,-22);l(c,90,7);l(c,89,20);
    l(c,77,24);q(c,72,21.5,59.4-a,19);
    b(c,53-a,18.6,50.3-a,10.3,59-a,8.4);l(c,64,6.3);
    q(c,65,1,60,-17.4);w.strike(w.terra);
    m(c,67.4,-17);q(c,74.6,-4.2,82,2.2);l(c,92,9.6);
    q(c,87,19,78.5,14.8);q(c,75,8.9,72,8.2);
    l(c,72.8,6.4);q(c,68,3.8,67.4,-17);w.strike(w.glow);
    m(c,55-a,12.3);q(c,53-a,17.8,61.8-a,17.5);
    q(c,68.1-a,14.8,74.8,17.6);q(c,80.6,19.9,88.5,15.6);
    l(c,83.3,23.6);l(c,74.1,23.5);q(c,69.6,20.4,61.8,20.3);
    q(c,53-a,19.5,55-a,12.3);w.strike(tint(w.shade,w.flesh,.2));
    m(c,58.9-a,17.9);q(c,65.4-a,12.1-.55*f.air,72.1,17.9);
    q(c,68,17.3,65.6-a,18.6);q(c,61-a,20.1,58.9-a,17.9);w.strike(w.night);
    m(c,71.8,22.3);l(c,78.8,21.6);l(c,82,34.7);l(c,75,33.4);
    q(c,74.1,29.1,71.8,22.3);w.strike(w.terra);
    w.paint(w.glow);cut(c,{55.4-a,13.1},{57.7-a,7.2},{67.7,10.6},2.43);
    cut(c,{73.4,24.4},{74.5,30},{78.5,32.7},1.81);fill(c);
    w.paint(w.rim);
    curve(c,{68.5,-16},{72.8,-5.2},{78.2,.4},{83.5,5.8},1.9);
    cut(c,{79.6,8.4},{85,7.9},{86.5,11.7},2.27);
    cut(c,{57.8-a,11.5},{60-a,9.7},{63.9,10.2},1.38);fill(c);
    w.paint(tint(w.shade,w.flesh,.32));
    cut(c,{55-a,15},{51-a,11},{58.8-a,8.1},1.95);
    cut(c,{55-a,19.3},{50,21.6},{48.4,26.1},1.04+1.5*f.tension);fill(c);
}
inline void mouth(const Block&w,const Face&f){
    C c=w.c;double d=f.jaw;
    Pt corner={49.7-1.8*f.tension-.67*f.yaw,41.2+.67*f.air+1.26*f.tension};
    // The corners stay still while the two lips part for air.
    m(c,28,43);q(c,51.6,61.6+.68*d,62.1,55.2+d);
    q(c,69,54+d,79,50.2+d);l(c,82,83+d);
    q(c,55.1,75.9+d,50.8,70.7+d);l(c,54.3,71+d);
    q(c,41,65.3+d,28,43);w.strike(w.flesh);
    m(c,50.6,62.8+d);q(c,61,55.1+d,74.7,54+d);
    l(c,76.5,61+d);l(c,78.4,75.7+d);
    q(c,71.3,74.5+d,60.9,70.7+d);l(c,65.6,70.2+d);
    q(c,57.4,64.2+d,50.6,62.8+d);w.strike(w.terra);
    m(c,63.8,57.6+d);q(c,74.2,54.1+d,77,58.8+d);
    l(c,78.4,72+d);l(c,71.4,68.2+d);l(c,72.3,63.5+d);
    q(c,69.3,60.1+d,63.8,57.6+d);w.strike(w.glow);
    m(c,corner+Pt{-4,1});q(c,{55.8,36.4},{64.7,36.1});
    q(c,74.6,34.1,77.6,32.7);l(c,83.3,36.4);l(c,84,41.1);
    q(c,{62.6,38.8},corner+Pt{1,1.6});w.strike(tint(w.shade,w.flesh,.24));
    m(c,corner+Pt{-2.2,.85});q(c,{61.5,39},{69.5,39.9});
    q(c,76.8,39.6,84,40.5);l(c,84.4,44.7+d);
    q(c,{71.3,43.4+d},{59.4,43.4+d*.49});l(c,corner+Pt{.9,1.});w.strike(w.night);
    if(d>.67){
        // A little bone colour reflected from the upper teeth.
        m(c,60.7,41.5);q(c,69.7,39.8,79.1,40.8);
        l(c,77.6,42.8);q(c,68.3,41.9,60.7,41.5);
        w.strike(tint(w.bone,w.flesh,.29),step(.67,4.21,d)*.89);
    }
    m(c,corner+Pt{2.5,1.2});q(c,{67.1,44.6+d*.72},{78.9,42.5+d});
    q(c,83,48.6+d,78.5,50.5+d);q(c,69.3,55.2+d,62.5,54.6+d*.91);
    q(c,{53.7,50.5+d*.61},corner+Pt{2.5,1.2});w.strike(tint(w.shade,w.wine,.28));
    m(c,58.7,44.4+d*.54);q(c,69.6,45.1+d,79.5,43.1+d);
    l(c,80.2,48.2+d);q(c,69.9,50.5+d,58.7,44.4+d*.54);
    w.strike(tint(w.terra,w.wine,.56));
    w.paint(tint(w.glow,w.terra,.27));
    cut(c,{64.7,45.4+d*.74},{74.3,47.6+d},{79.7,44.7+d},2.5);
    cut(c,{69.7,34.8},{76.2,31},{80.4,36.3},1.69);fill(c);
    w.paint(w.shade);
    cut(c,corner+Pt{2,-1},corner+Pt{-2.1,.43},corner+Pt{-3.8,4.6},1.86);
    cut(c,{46.2,33.6},corner+Pt{-4.5,-4.1},corner+Pt{-.3,.2},.62+f.tension*1.24);fill(c);
    w.paint(w.rim);
    cut(c,{73.8,45.7+d},{77.7,45.6+d},{79.6,44.2+d},1.22);
    cut(c,{74.4,59+d},{76.1,62.6+d},{75.9,67.2+d},1.74);fill(c);
}
inline void eye(const Block&w,const Face&f){
    C c=w.c;double lift=f.peak,a=f.aperture;
    double y=-11.1-.44*f.glance+.44*f.tension;
    double s=-.38*f.yaw;
    m(c,18,-16);q(c,28,-29-lift,43,-29.9-lift);
    q(c,58.5,-31.7-lift,70.4,-26.9-lift);l(c,66.3,-20.4);
    q(c,64,-14.5,67,-5.5);q(c,60.8,-7.9,56,-7);
    q(c,41.6,-6.6,30,-3.4);l(c,33.5,-7.8);l(c,23.5,-7.4);
    l(c,27,-11.2);w.strike(tint(w.shade,w.flesh,.36));
    save(c);move(c,{s,0});
    // A low, level brow. His lower lid bears the effort of the step.
    m(c,19.7,-19.8);b(c,36.1,-31.6,43,-28.8-lift,53.7,-29.1-lift);
    l(c,64.2,-29.4-lift);q(c,67.6,-26.3-lift,64.4,-24.1-lift);
    l(c,61.6,-25.3-lift);l(c,60.5,-24.1-lift);l(c,51.6,-24.8-lift);
    q(c,41.6,-26.2-lift,29.9,-21.7);l(c,32.6,-23.6);w.strike(w.night);
    w.paint(w.shade);
    cut(c,{23.6,-22},{32.2,-30.8},{42,-29.6-lift},1.74);
    cut(c,{40,-29.6-lift},{51.1,-31.7-lift},{63,-29.3-lift},1.16);
    cut(c,{59,-35.9-lift},{63.4,-34.7-lift},{65.8,-30.6-lift},1.7+f.tension);fill(c);
    m(c,34.7,-12.1);q(c,44.1,-22.6-lift,57.4,-21.4-lift);
    q(c,63.5,-21.7-lift,65,-17.5);q(c,56.1,-16.7,48.4,-13.1);
    l(c,39,-11.9);w.strike(tint(w.flesh,w.terra,.25));
    w.paint(w.night);
    cut(c,{32.8,-13.1},{47.4,-25.4-lift},{63.6,-20.7-lift},1.85);
    cut(c,{28.5,-12.6},{34.5,-12.6},{39.1,-11.9},1.34);fill(c);
    double nearEnd=62.4, sky=y-a;
    m(c,34.1,y-1.16);q(c,40.7,y-.4,45.8,y-a*.55-1.36);
    b(c,49.3,sky-1.1,55.9,sky-3.3,nearEnd,sky-.92);
    l(c,64.5,y-.48);q(c,53.4,y+.85,44.4,y-.09);
    q(c,38.7,y+.3,34.1,y-1.16);w.strike(w.night);
    if(a>.07){
        save(c);
        m(c,43.6,y-.63);q(c,55.9,sky-1.4,nearEnd-.7,sky+.22);
        q(c,62.8,sky+1,62.4,y-.44);q(c,52.8,y+.51,41.2,y-.63);CGContextClip(c);
        w.paint(tint(w.bone,w.flesh,.26),step(0,1.,a));CGContextFillRect(c,CGRectMake(37,y-12,32,16));
        double x=56.9+.78*f.glance,cy=y-.69-3.53*f.glance;
        w.paint(tint(w.night,w.flesh,.31));dot(c,x,cy,5.41,6.9);
        w.paint(w.night);dot(c,x+1.,cy-.57,3.92,5.98);
        w.paint(w.chalk);dot(c,x+.61,cy-1.46,1.04,.91);end(c);
    }
    w.paint(w.terra);
    cut(c,{39.3,y+2.5},{51.1,y+.13},{60.7,y+1.14},2.2);
    cut(c,{37.2,-14.3},{50.4,-22.8-lift},{60.4,-19.9-lift},1.97);fill(c);
    w.paint(tint(w.glow,w.rim,.65*f.sun));cut(c,{49.4,y+1.12},{54.3,y+1.89},{60.,y+1.1},1.39);fill(c);
    w.paint(w.shade);
    cut(c,{36.3,y+6.5},{48.7,y+1.6},{60.2,y+4.1},1.15);
    cut(c,{27.7,y+1.9},{32.3,y+1.7},{41.7,y-.39},1.26);fill(c);
    w.paint(w.rim);
    cut(c,{47.5,-31.7-lift},{57.8,-33.1-lift},{63.4,-31.4-lift},1.42);
    cut(c,{42.4,3.3},{48.4,.2},{56.1,2.2},1.7);fill(c);
    end(c);
}
inline void light(const Block&w,const Face&f){
    C c=w.c;auto&p=w.p;
    if(f.sun>.001){
        // A piece of the low sun comes across the working brow. It catches
        // the lid and the damp cheek a little later, as he turns to listen.
        double travel=step(71.13,71.90,p.clock);
        double x=mix(63.,26.,travel);
        double y=-32.5-f.peak;
        save(c);
        m(c,x-2,y-2);q(c,x+12,y-11,55,y-10);
        l(c,53,y-13);q(c,65,y-9,69,y-17);
        l(c,72,y+1.4);q(c,56,y-4,x-2,y-2);w.strike(w.rim,.39*f.sun);
        m(c,x+3,y-.9);q(c,x+13,y-7,58,y-6.8);
        l(c,61,y-8.2);l(c,66,y-7.4);l(c,70,y+3.);
        q(c,62,y-4,51,y-3.2);l(c,54,y-4.4);
        q(c,44,y-5,x+3,y-.9);w.strike(w.rim,.84*f.sun);
        w.paint(w.chalk,.87*f.sun);
        cut(c,{x+4,y-2.7},{56,y-9.4},{66,y-4.2},1.79);
        cut(c,{65,y-8.9},{67,y-4},{69,y-.9},1.9);fill(c);
        w.paint(w.rim,.79*f.sun*travel);
        cut(c,{34,4.1},{48,-1.8},{56,1.5},2.63);
        cut(c,{57.8,2.1},{60.2,2.5},{62,3.8},1.58);fill(c);
        Dice fleck(12700);
        for(int i=0;i<21;i++){
            double a=fleck(33,65),b=y+fleck(-6.6,-3.6)-.0018*sq(a-47);
            if(a<x)continue;
            w.paint(i%3==0?w.terra:w.chalk,.67*f.sun);
            cut(c,{a-1.6,b+.23},{a-.3,b-.42},{a+.3,b},fleck(.52,1.51));fill(c);
        }
        end(c);
    }
    // Water takes the time of several strides to travel down the temple.
    auto bead=[&](double x,double y,double r,double h){
        if(r<.17)return;
        save(c);move(c,{x,y});CGContextScaleCTM(c,r,r);
        m(c,-1.37,-1.74);q(c,.4,-3.1,.93,-h);q(c,1.3,-5,1.6,-.63);
        q(c,1.2,3.06,-1.19,1);q(c,-1.9,-.35,-1.37,-1.74);w.strike(w.flesh);
        w.paint(w.glow);cut(c,{1,-h},{-1,-2.12},{-.62,1.36},1.37);fill(c);
        w.paint(w.rim);dot(c,0,-.72,1.11,1.52);
        w.paint(w.paper);dot(c,-.27,-1.13,.72,.62);end(c);
    };
    double t=.203*p.clock+.584;t-=std::floor(t);
    double g=seq(t,.03,.22,.74,.95),d=step(.09,.89,t);
    bead(26.8-12.7*d+.41*std::sin(12*p.clock),-55+69*d,1.63*g,4.35+4.4*d);
    bead(38.3,-67.7+.3*f.air,.81+.36*f.air,5.1);
    bead(32.1,-60.1+.18*p.wind,.69+.32*f.tension,3.3);
    bead(23.5,13.8+.12*p.wind,.86+.2*p.breathe,4.2);
    // Sparse broken cuts, positioned like a dry stroke pulled across skin.
    Dice rain(4661);
    for(int i=0;i<32;i++){
        double x=rain(26.,58.),y=7.2-.16*(x-28.)+rain(-1.8,1.4);
        w.paint(i%3==0?w.rim:w.terra,.58);
        cut(c,{x,y},{x+1.1,y-.2},{x+rain(1.3,2.9),y-.71},rain(.38,1.34));fill(c);
    }
    w.paint(w.rim);curve(c,{54,-75},{63,-61},{63,-46},{65.5,-38},2.08);
    cut(c,{65.2,-39.5},{66.9,-32.3},{69.4,-28.4},1.76);fill(c);
    if(w.style==3&&p.clock>56.31&&p.clock<57.035){
        // The slit of light in the passage crosses these same planes.
        double x=mix(94.,-20.,step(56.31,57.035,p.clock));
        double glow=seq(p.clock,56.31,56.414,56.80,57.029);
        save(c);m(c,25,-72);l(c,112,-84);l(c,120,82);
        l(c,61,86);l(c,27,42);l(c,18,9);l(c,28,-31);CGContextClip(c);
        CGContextSetBlendMode(c,kCGBlendModeScreen);
        w.paint(tint(w.rim,w.paper,.36),.48*glow);
        shape(c,{{x-40,-120},{x-17,-120},{x+47,112},{x+30,112}});
        w.paint(w.rim,.83*glow);shape(c,{{x-46,-120},{x-42,-120},{x+29,112},{x+23,112}});end(c);
    }
}
inline void skull(const Block&w){
    auto&p=w.p;auto c=w.c;Face f(p);
    align(c,p.head,p.chin);
    headPrint(c,f);w.strike(w.flesh);
    if(!w.mono()){
        save(c);headPrint(c,f);CGContextClip(c);
        planes(w,f);nose(w,f);mouth(w,f);eye(w,f);light(w,f);end(c);
    }
    crop(w);
    if(!w.mono()){
        save(c);move(c,{-1.1-.85*f.yaw,.6+.21*f.yaw});ear(w);end(c);
    }
    end(c);
}
} }
