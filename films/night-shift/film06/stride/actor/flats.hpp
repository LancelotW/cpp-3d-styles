#pragma once
#include "ink.hpp"
namespace actor { namespace stencil {
// Racing flats. The bend at the ball keeps the tip off the track as the
// heel comes up. Both the sole and the leather deform around the same last.
struct Last {
    C c;double lift,weight;
    Pt operator()(double x,double y)const{
        double a=-lift*step(93,173,x);
        double squash=weight*step(0,-38,y)*step(11,-58,x);
        Pt delta=rot({x-167,y+squash*3.1},a);
        return {delta.x+167,delta.y};
    }
    void start(double x,double y)const{m(c,(*this)(x,y));}
    void line(double x,double y)const{l(c,(*this)(x,y));}
    void bow(double x,double y,double u,double v)const{q(c,(*this)(x,y),(*this)(u,v));}
    void bend(double x,double y,double a,double d,double u,double v)const{b(c,(*this)(x,y),(*this)(a,d),(*this)(u,v));}
    void scar(double x,double y,double u,double v,double r,double k=0)const{flick(c,(*this)(x,y),(*this)(u,v),r,k);}
    void seam(double x,double y,double a,double d,double u,double v,double r)const{cut(c,(*this)(x,y),(*this)(a,d),(*this)(u,v),r);}
};
inline void ties(const Block&w,int side,const Last&f){
    C c=w.c;auto&p=w.p;
    Colour edge=side?w.bone:w.chalk,shadow=side?w.lapis:w.cold,mid=side?w.cold:w.bone;
    double t=p.phase+(side?pi:0),angle=p.pitch[side],speed=step(.5,2.05,p.speed);
    double a=(.48+.52*speed)*(5.6*std::sin(3*t-.29)+1.48*p.wind);
    double kick=std::sin(2*t+.7)*speed*5.+6*angle;
    if(!w.mono()){
        // Tongue. The slight jogs in the profile are intentional.
        f.start(24,-82);f.line(41,-105);f.bow(47,-111,54,-93);
        f.line(65,-75);f.line(80,-65);f.line(101,-59);f.line(103,-48);
        f.line(70,-51);f.line(53,-57);f.line(21,-65);w.strike(mid);
        f.start(39,-98);f.line(47,-105);f.line(56,-90);
        f.line(52,-82);f.line(29,-85);w.strike(edge);
        f.start(20,-77);f.bow(46,-75,65,-63);f.line(105,-49);
        f.line(101,-42);f.bow(59,-58,35,-58);f.line(14,-65);w.strike(shadow);
        f.start(10,-65);f.line(18,-76);f.bow(56,-73,97,-49);
        f.line(101,-42);f.bow(42,-60,26,-59);w.strike(mid);
        f.seam(12,-63,45,-60,91,-41,1.72);w.strike(shadow);
        for(int j=0;j<5;++j){
            double x=28+14*j,y=-66+2.87*j+.53*j*j;
            Pt hole=f(x,y);w.paint(side?w.inkBlue:w.lapis);
            dot(c,hole.x,hole.y,2.86,2.89);
            f.start(x-1.6,y);f.bow(x+2,y-12,x+13,y-16.7+j*.8);
            f.line(x+15,y-14.3+j*.87);f.bow(x+4,y-8,x+1.3,y+1.34);w.strike(edge);
            f.scar(x+1,y-4,x+9,y-13.7+j*.83,1.12,-1.1);w.strike(w.paper);
        }
    }
    // Loop and two aglets. They spring off the shoe at impact.
    double x=47,y=-87,fall=5.4*std::sin(t+.52)+kick;
    m(c,x,y);b(c,x-29+a,y-12+fall,x-20+a,y-36+fall,x-5,y-18);
    q(c,x+3,y-10,x+3,y-2);l(c,x-1,y-1);
    b(c,x-1,y-13,x-14+a,y-27+fall,x-15+a,y-17+fall);
    q(c,x-16+a,y-9+fall,x,y+4);w.strike(edge);
    m(c,x-1,y);b(c,64,-112+a,79,-115+a,73,-99+a);
    q(c,70,-89+a,48,-87);l(c,51,-91);
    b(c,72,-96+a,75,-113+a,65,-103+a);l(c,50,-87);w.strike(edge);
    m(c,x+1,y-4);q(c,33,-89,18+a,-81-kick);l(c,3+a,-90-kick);l(c,2+a,-86-kick);
    q(c,19+a,-71-kick,31,-81);l(c,47,-85);w.strike(edge);
    m(c,45,-87);b(c,44,-65+kick,11-kick,-72-a,7-kick,-42-a);
    l(c,4-kick,-39-a);b(c,5-kick,-71-a,37,-67+kick,42,-86);w.strike(edge);
    if(!w.mono()){
        w.paint(shadow);flick(c,{4.-kick,-39.-a},{9.-kick,-51.-a},1.89,-.7);
        flick(c,{4.+a,-87.-kick},{16.+a,-81.-kick},2.);fill(c);
        w.paint(mid);dot(c,46,-86,6.8,4.7);w.paint(edge);dot(c,46,-88,5.2,2.67);
    }
}
inline void shoe(const Block& w,int side){
    const Pose&p=w.p;C c=w.c;
    align(c,p.sole[side],p.pitch[side]);
    double load=p.contact[side]?seq(p.strike[side],0,.055,.11,.23):0.;
    Last f{c,.75*std::max(0.,p.pitch[side]-.324),load};
    Colour raw=side?w.bone:w.paper,white=side?w.paper:w.chalk,clay=side?w.cold:w.bone,
        wet=side?tint(w.cold,w.inkBlue,.38):w.cold,inked=side?w.inkBlue:w.lapis;
    // Leather flats with a stitched heel counter and a rolled topline.
    f.start(-63,-54);f.bow(-60,-72,-44,-86);f.line(-40,-96);
    f.bow(-25,-100,-18,-90);f.bow(-7,-78,18,-85);f.line(41,-105);
    f.bow(47,-108,55,-94);f.line(63,-80);f.bow(79,-60,119,-53);
    f.line(139,-51);f.bend(159,-50,178,-46,189,-34);
    f.bow(194,-26,187,-18);f.line(168,-1);f.line(167,0);
    f.bow(155,0,143,0);f.bow(112,0,90,-4);f.bow(65,-8,49,-5);
    f.line(23,-1);f.bow(0,0,-55,0);f.bow(-65,-3,-68,-11);
    f.bow(-72,-29,-63,-54);w.strike(raw);
    if(w.mono()){ties(w,side,f);end(c);return;}
    f.start(-64,-52);f.bow(-60,-69,-44,-86);f.line(-40,-95);f.line(-28,-93);
    f.bow(-37,-81,-21,-72);f.line(-4,-77);f.line(10,-65);f.line(-2,-48);
    f.line(12,-35);f.line(52,-38);f.line(86,-21);
    f.line(110,-27);f.line(125,-22);f.line(152,-24);
    f.line(149,-30);f.line(188,-35);f.line(188,-21);
    f.bow(166,-10,144,-9);f.line(80,-13);f.line(39,-14);
    f.line(0,-13);f.line(-46,-14);f.line(-66,-21);w.strike(clay);
    f.start(-64,-46);f.line(-57,-61);f.line(-40,-76);f.line(-33,-75);
    f.bow(-46,-54,-41,-41);f.line(-20,-47);f.line(-30,-34);
    f.line(-12,-35);f.line(-18,-28);f.line(-20,-24);f.line(12,-22);
    f.line(-26,-17);f.line(-57,-15);f.line(-67,-21);w.strike(wet);
    f.start(-42,-91);f.bow(-20,-99,-18,-89);f.bow(-4,-77,17,-85);f.line(39,-105);
    f.line(27,-86);f.bow(-3,-61,-28,-81);f.line(-38,-80);w.strike(wet);
    f.start(-43,-91);f.bow(-37,-101,-24,-94);f.line(-16,-87);f.line(-32,-90);f.line(-46,-81);w.strike(white);
    f.start(-48,-76);f.bow(-49,-39,-26,-29);f.line(1,-26);f.bow(19,-33,24,-51);
    f.line(17,-47);f.line(8,-39);f.line(-1,-41);f.line(-13,-31);
    f.line(-32,-40);f.line(-45,-53);w.strike(raw);
    // The slit in the backstay and the folded top of the quarter.
    f.start(-59,-63);f.line(-54,-76);f.line(-38,-85);
    f.bow(-44,-79,-45,-61);f.line(-48,-52);f.line(-49,-68);w.strike(inked);
    f.start(-58,-49);f.line(-63,-26);f.line(-58,-26);f.line(-57,-41);w.strike(inked);
    f.seam(-52,-73,-48,-57,-44,-44,1.8);f.scar(-48,-43,-27,-28,1.54);
    f.seam(-30,-84,-7,-64,26,-84,2.42);w.strike(white);
    f.seam(-39,-69,-37,-48,-24,-41,1.63);f.seam(-32,-73,-23,-63,-2,-66,1.22);
    f.scar(-29,-38,-13,-34,1.3,-2.2);w.strike(wet);
    f.start(-12,-73);f.line(10,-74);f.bow(15,-55,38,-55);
    f.line(70,-49);f.line(47,-33);f.line(56,-32);f.line(44,-23);
    f.line(20,-24);f.line(29,-32);f.line(10,-31);f.line(9,-39);
    f.line(1,-35);w.strike(white);
    f.start(57,-48);f.line(73,-47);f.line(87,-40);f.line(74,-38);
    f.line(82,-35);f.line(65,-31);f.line(48,-31);w.strike(white);
    f.start(78,-65);f.line(112,-55);f.bow(144,-52,160,-47);
    f.line(139,-45);f.line(129,-36);f.line(117,-33);f.line(124,-47);
    f.line(113,-39);f.line(96,-41);f.line(103,-49);w.strike(white);
    // Toecap forms wrinkles as the foot leaves the ground.
    f.start(151,-48);f.bow(181,-47,189,-34);f.line(185,-26);
    f.line(174,-25);f.line(163,-29);f.line(147,-27);
    f.line(135,-33);f.line(139,-39);w.strike(clay);
    f.start(149,-46);f.line(164,-46);f.line(178,-41);
    f.line(165,-42);f.line(155,-39);f.line(146,-40);f.line(135,-36);w.strike(white);
    f.seam(111,-29,126,-51,150,-49,2.37);
    f.scar(107,-42,97,-26,2.8,-4.45);f.scar(103,-34,103,-24,1.65,2.);
    f.scar(133,-46,118,-34,1.24,-1.);w.strike(wet);
    f.seam(126,-35,151,-51,172,-41,1.63);
    f.scar(61,-38,51,-23,2.43,-1.3);f.scar(40,-41,34,-28,1.36);w.strike(white);
    // A very low sole of gum, bonded and stitched. The heel compresses
    // into the ground, without an independent slip of the contact point.
    f.start(-68,-20);f.bow(-51,-15,-23,-17);f.line(23,-19);
    f.bow(51,-25,73,-19);f.bow(126,-10,167,-18);
    f.line(190,-29);f.line(187,-18);f.line(168,-1);f.line(167,0);
    f.bow(155,0,143,0);f.bow(112,0,90,-4);f.bow(65,-8,49,-5);
    f.line(23,-1);f.bow(0,0,-55,0);f.bow(-65,-3,-68,-11);w.strike(w.inkBlue);
    f.start(-68,-23);f.bow(-37,-18,-12,-20);f.bow(29,-22,50,-25);
    f.line(77,-23);f.bow(134,-12,165,-21);f.line(188,-32);
    f.line(189,-23);f.line(163,-10);f.bow(124,-6,71,-15);f.line(47,-15);
    f.line(19,-11);f.line(-36,-9);f.line(-64,-11);w.strike(wet);
    f.start(-67,-19);f.bow(-44,-15,4,-18);f.bow(52,-24,81,-19);
    f.bow(148,-10,172,-20);f.line(186,-26);f.line(179,-20);
    f.line(165,-13);f.bow(134,-7,98,-13);
    f.bow(57,-21,26,-14);f.bow(-16,-9,-66,-14);w.strike(raw);
    f.scar(-57,-10,-23,-10,2.15,1.2);f.scar(2,-11,21,-13,1.56);
    f.scar(97,-10,171,-13,2.13,4.7);w.strike(clay);
    for(int n=0;n<6;++n){
        double x=-52+11.9*n;f.start(x,-1.3);f.line(x+1.72,-6);
        f.line(x+5.67,-9);f.line(x+3.39,-1.3);w.strike(inked);
        x=107+9.35*n;f.start(x,-2.71);f.line(x+2.2,-7);
        f.line(x+4.1,-7);f.line(x+2.1,-2.1);w.strike(inked);
    }
    Dice rng(9381+side*1937);
    w.paint(wet);
    for(int j=0;j<33;++j){
        double x=j<12?rng(-38,11):rng(102,174),y=rng(-34,-21);
        f.scar(x,y,x+rng(1.3,8.4),y+rng(-2.8,2.),rng(.42,1.72));
    }
    fill(c);
    w.paint(clay);
    for(int j=0;j<13;++j){
        double x=rng(7,82),y=rng(-49,-29);
        f.scar(x,y,x+rng(1.3,5.7),y+rng(-4.2,2.8),rng(.71,1.49));
    }
    fill(c);
    ties(w,side,f);end(c);
}
} }
