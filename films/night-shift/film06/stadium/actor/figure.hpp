#pragma once
#include "legs.hpp"
#include "singlet.hpp"
namespace actor { namespace stencil {
inline void hand(const Block& w,int i){
    auto&p=w.p;C c=w.c;double g=p.grip[i];
    align(c,p.wrist[i],-p.hand[i]);
    if(i&&p.brace>0.){
        // Pronation turns the broad hand edge-on as it lies on the sill.
        double t=p.brace;
        auto v=(p.wrist[i]-p.elbow[i]).unit();
        auto radius=[&](double x,double y){return rot(v*y-v.perp()*x,p.hand[i]);};
        // The wrist is in extension. Merge the raised end of the radius
        // into the heel of the hand before foreshortening the fingers.
        m(c,radius(18,-59));b(c,radius(22,-33),radius(18,-16),{16-4*t,3});
        q(c,11,26,12-14*t,55);l(c,-19,62);l(c,-23,26);
        l(c,radius(-19,-25));w.strike(w.shade);
        if(!w.mono()){
            w.paint(w.flesh);cut(c,radius(13,-38),{12,3},{2,45},3.7*t);fill(c);
        }
        CGContextConcatCTM(c,CGAffineTransformMake(1.-.54*t,0,-.029*t,1.,-17.67*t,0));
    }
    Colour skin=i?w.shade:w.flesh,shade=i?w.inkBlue:w.shade,clay=i?w.flesh:w.terra,orange=i?w.terra:w.glow;
    m(c,-21,-9);q(c,-17,11,-27,31);q(c,-38,56,-34,76);
    q(c,-29,98,8,99);q(c,34,100,35,74);q(c,38,53,28,30);
    q(c,21,12,21,-10);w.strike(skin);
    double y=156-52*g,j=7*g,h=10-6*g;
    // Three overlapping folds open and close around the pad of his thumb.
    m(c,-33,62);q(c,-35,76,-31,85);
    l(c,-32-j*.47,y-28);q(c,-34-j*.4,y-20,-29-j*.8,y-17);
    q(c,-26-j,y-14,-20-j*.6,y-18);l(c,-18-j*.35,y-29);
    l(c,-17-j*.49,y-17);q(c,-18-j,y-8,-12-j,y-6);
    q(c,-6-j,y-3,-3-j,y-9);l(c,-2-j,y-19);
    l(c,0-j,y-7);q(c,1-j,y+3,8-j,y+3);
    q(c,14-j,y+3,15-j,y-5);l(c,16-j,y-15);
    l(c,18-j,y-10);q(c,21-j,y-4,27-j,y-h);q(c,36-j,y-h-1,35-j*.3,y-24);
    l(c,37,83-8*g);l(c,33,63);l(c,28,54);w.strike(skin);
    if(!w.mono()){
        m(c,-22,-6);q(c,-17,11,-27,31);q(c,-37,56,-33,76);l(c,-32-j*.47,y-28);
        l(c,-29-j*.8,y-17);l(c,-21-j*.6,y-18);l(c,-17-j*.2,y-29);
        l(c,-11-j*.7,y-12);l(c,-5-j,y-7);l(c,-2-j,y-19);
        l(c,3-j,y-3);l(c,11-j,y+1);l(c,14-j,y-10);
        l(c,21-j,y-15);l(c,31-j,y-16);l(c,31-j*.3,y-25);
        l(c,18-j,y-22);l(c,13-j,y-13);l(c,14-j,y-29);
        l(c,1-j,y-20);l(c,4-j,y-33);l(c,-12-j,y-33);
        l(c,-18,73);l(c,-23,71);l(c,-15,44);l(c,-15,22);w.strike(shade);
        m(c,-11,-3);l(c,11,-40);l(c,15,-24);l(c,19,16);l(c,30,54);l(c,23,63);
        l(c,16,46);l(c,16,55);l(c,1,28);l(c,4,46);l(c,-13,23);
        q(c,-7,8,-11,-3);w.strike(clay);
        // Tendons converge at the wrist, the knuckles break the light.
        m(c,23,59);l(c,35,70);l(c,33,y-27);l(c,27-j,y-16);
        l(c,21-j,y-14);l(c,17-j,y-25);l(c,22,84);l(c,19,74);w.strike(clay);
        m(c,-12,65);l(c,-7,56);l(c,4,62);l(c,12,76);l(c,8,94-17*g);
        l(c,3,82);l(c,-2,81);l(c,2,68);l(c,-7,71);w.strike(clay);
        m(c,-25,53);l(c,-17,48);l(c,-13,64);l(c,-18,72);
        l(c,-24,67);w.strike(clay);
        w.paint(orange);
        flick(c,{-9,9},{18,52},3.5,-4);flick(c,{-12,28},{4,57},3.1,-4.7);
        flick(c,{-26,56},{-17,52},2.8,-1);flick(c,{-9,65},{-2,59},3);
        flick(c,{17,69},{29,65},3.9,-4);flick(c,{33,72},{31,y-35},2.5);fill(c);
        w.paint(shade);cut(c,{11,69},{20,78},{15-j,y-14},3.46);
        cut(c,{-5,71},{2,77},{-2-j,y-16},3.3);
        cut(c,{-18,67},{-13,75},{-17-j,y-27},3.13);fill(c);
    }
    double out=15.-16.5*g-(i?18*p.brace:0.),tip=100.-8*g-(i?4*p.brace:0.);
    m(c,12,12);q(c,35,22,41,43);l(c,47+out,62);
    q(c,49+out,71,43+out,78);l(c,37+out*.83,tip-4);
    q(c,33+out*.82,tip+1,28+out*.75,tip-5);l(c,36+out*.92,72);
    l(c,21,59);l(c,12,48);w.strike(skin);
    if(!w.mono()){
        m(c,17,18);q(c,36,27,41,43);l(c,47+out,62);l(c,44+out,73);
        l(c,37+out,tip-6);l(c,33+out,tip-7);l(c,37+out,66);
        l(c,31+out,55);l(c,27,60);q(c,29,45,17,18);w.strike(clay);
        m(c,0,24);q(c,16,53,26,59);l(c,31,72);l(c,23,tip-5);
        l(c,29,tip-2);l(c,17,tip-4);l(c,20,73);l(c,12,56);w.strike(shade);
        w.paint(orange);cut(c,{15,17},{37,29},{42,52},3.31);
        flick(c,{39+out,60},{48+out,66},3.53,0);fill(c);
        w.paint(i?w.glow:w.rim);
        flick(c,{28,28},{40,45},1.8,-1.4);
        flick(c,{38+out,70},{45+out,65},1.75,-1.3);
        flick(c,{-11,64},{-5,59},1.48);fill(c);
    }
    end(c);
}
inline void upperArm(const Block&w,int i){
    auto&p=w.p;auto c=w.c;auto a=p.shoulder[i],e=p.elbow[i];
    Colour sk=i?w.shade:w.flesh,dark=i?w.inkBlue:w.shade,mid=i?w.flesh:w.terra,hot=i?w.terra:w.glow;
    double r=(i?-1.:1.)*p.turn,crest=3.5*r+3.4*p.pain;
    bone(c,a,e,303);
    m(c,-47,-27);q(c,-63,-3,-58,48);q(c,-57,87,-45,113);
    b(c,-43,145,-46,194,-33,240);l(c,-31,289);
    q(c,-39,312,-20,326);q(c,14,340,31,315);
    q(c,30,283,33,255);q(c,39,226,48+crest,211);
    q(c,51+crest,169,45,124);q(c,46,91,51,74);
    b(c,66,43,61,-8,47,-34);q(c,14,-69,-20,-52);q(c,-39,-46,-47,-27);w.strike(sk);
    if(!w.mono()){
        m(c,-45,-28);q(c,-61,-3,-58,46);q(c,-55,85,-45,113);
        b(c,-43,145,-46,194,-33,240);l(c,-31,289);
        q(c,-34,310,-17,322);l(c,5,313);l(c,-6,255);l(c,-15,267);
        l(c,-21,239);l(c,-15,249);l(c,-24,193);l(c,-12,204);
        l(c,-21,165);l(c,-8,126);l(c,-11,99);l(c,-2,97);l(c,4,75);
        l(c,-17,90);l(c,-12,62);l(c,-31,37);w.strike(dark);
        m(c,-57,39);q(c,-55,92,-46,114);l(c,-42,176);l(c,-39,160);
        l(c,-33,174);l(c,-35,116);l(c,-40,77);l(c,-38,84);l(c,-35,65);w.strike(i?w.night:w.inkBlue);
        m(c,-43,-27);q(c,-27,-53,5,-55);q(c,48,-52,56,-5);
        q(c,61,33,48,65);l(c,30,83);l(c,36,60);l(c,18,75);l(c,10,66);
        l(c,15,39);l(c,3,54);l(c,0,46);l(c,-24,70);l(c,-9,32);
        l(c,-30,46);l(c,-23,9);l(c,-42,19);w.strike(mid);
        // The round of the deltoid rolls with the swing.
        m(c,-34,-35);q(c,-10,-61,22,-47);q(c,51,-35,53,3);
        l(c,51,24);l(c,44,5);l(c,39,13);l(c,28,-10);
        l(c,17,-12);l(c,24,-20);l(c,0,-25);l(c,-17,-13);l(c,-11,-28);w.strike(hot);
        m(c,-29,98);l(c,-7,81);l(c,19,62);l(c,7,92);l(c,-11,123);
        l(c,-3,150);l(c,-18,144);l(c,-23,126);w.strike(sk);
        m(c,46,75);l(c,40,102);l(c,45,143);q(c,54+crest,182,43+crest,212);
        l(c,32,232);l(c,24,241);l(c,20,254);l(c,18,218);l(c,9,232);
        l(c,7,201);l(c,12,173);l(c,9,178);l(c,18,133);l(c,30,117);w.strike(mid);
        m(c,34,110);l(c,45,88);l(c,42,132);q(c,50+crest,183,43+crest,198);
        l(c,34,213);l(c,39,176);l(c,34,189);l(c,37,157);w.strike(hot);
        m(c,-24,160);l(c,-14,117);l(c,-6,158);l(c,-9,176);
        l(c,-3,215);l(c,-15,199);l(c,-12,217);l(c,-19,204);w.strike(mid);
        m(c,-10,232);l(c,-6,210);l(c,9,233);l(c,18,261);
        l(c,4,287);l(c,10,295);l(c,-13,290);l(c,-22,254);w.strike(dark);
        w.paint(i?w.flesh:w.wine);cut(c,{-38,94},{-47,170},{-34,226},5.4);
        cut(c,{-37,34},{-42,71},{-34,82},4.1);fill(c);
        w.paint(hot);cut(c,{13,74},{29,50},{35,34},3.6);
        cut(c,{-27,23},{-18,6},{4,1},3.5);
        flick(c,{-12,124},{-7,164},3.27,-4);
        cut(c,{37,203},{29,226},{18,237},4.2);fill(c);
        w.paint(i?w.glow:w.rim);curve(c,{-37,-33},{-12,-57},{25,-60},{43,-24},3.9);
        flick(c,{44,-18},{55,13},3.4,-3.6);
        cut(c,{41,108},{51,165},{47+crest,188},2.1);fill(c);
    }
    end(c);
}
inline void arm(const Block&w,int i){
    C c=w.c;auto&p=w.p;Pt e=p.elbow[i],k=p.wrist[i];
    Colour sk=i?w.shade:w.flesh,dark=i?w.inkBlue:w.shade,mid=i?w.flesh:w.terra,hot=i?w.terra:w.glow;
    upperArm(w,i);
    double press=i?p.brace:0.;
    bone(c,e,k,257);
    m(c,-31,-16);q(c,-45,19,-39,63);q(c,-27,134,-25,195);
    l(c,-24,246);q(c,-23,261,-16,274);l(c,23-16*press,267-6*press);
    q(c,18+4*press,218,29,162);b(c,36,123,48,82,44,48);
    q(c,38,4,25,-14);q(c,-1,-34,-31,-16);w.strike(sk);
    if(!w.mono()){
        m(c,-29,-16);q(c,-44,23,-38,63);q(c,-26,146,-25,192);
        l(c,-23,243);l(c,-16,256);l(c,-12,204);l(c,-17,162);
        l(c,-12,175);l(c,-17,125);l(c,-11,137);l(c,-18,84);
        l(c,-10,68);l(c,-15,42);l(c,-9,24);l(c,-14,-1);l(c,4,-14);
        l(c,-8,-23);w.strike(dark);
        m(c,-26,7);q(c,-31,56,-31,78);l(c,-20,127);
        l(c,-21,96);l(c,-19,78);l(c,-22,42);l(c,-16,31);w.strike(sk);
        m(c,16,-11);q(c,41,7,44,52);q(c,44,82,30,145);
        l(c,21,200);l(c,19-7*press,235);l(c,7,222);l(c,12,181);l(c,9,186);
        l(c,15,133);l(c,4,155);l(c,5,117);l(c,-5,102);l(c,-3,73);
        l(c,3,83);l(c,-1,42);l(c,10,25);w.strike(mid);
        m(c,2,-5);q(c,21,2,16,33);l(c,5,43);l(c,0,26);l(c,-11,37);
        l(c,-3,21);l(c,-16,9);w.strike(mid);
        m(c,25,2);q(c,34,10,42,49);q(c,45,67,32,111);
        l(c,33,76);l(c,26,98);l(c,28,66);l(c,19,74);
        l(c,25,34);l(c,19,22);w.strike(hot);
        m(c,0,73);l(c,11,95);l(c,-2,150);l(c,-1,164);
        l(c,-8,154);l(c,-2,126);l(c,-5,101);w.strike(mid);
        w.paint(i?w.night:w.inkBlue);cut(c,{-31,-2},{-43,35},{-36,70},4.9);
        flick(c,{-33,59},{-27,108},3.9,.69);fill(c);
        w.paint(i?w.flesh:w.wine);
        cut(c,{-26,21},{-26,60},{-18,79},4.7);flick(c,{-25,147},{-21,200},4.3,-.6);fill(c);
        w.paint(hot);
        cut(c,{22,97},{24,137},{13,174},3.35);flick(c,{23,181},{16,223},3.35,-1.2);
        flick(c,{0,174},{0,217},3.2,1.5);flick(c,{18,5},{24,25},3.42,-4);fill(c);
        w.paint(i?w.glow:w.rim);
        curve(c,{33,7},{49,50},{41,80},{34,104},2.88);
        flick(c,{31,136},{22,187},1.86);fill(c);
    }
    end(c);hand(w,i);
}
} }
