#pragma once
#include "ink.hpp"
namespace actor { namespace stencil {
// A single articulated side contour. Upper and lower arm are different
// coordinate frames sharing the olecranon. No piece of the outline rotates
// as a rigid lozenge. The anterior crease is the intersection of two offset
// tangents, so it deepens as the elbow closes.
struct Reach {
    const Block& w;
    int far;
    C c;
    Pt shoulder,elbow,wrist,u,n,v,h,axis,cross,root,pit,inside,outside;
    double upper,lower,drive,g,press,fatigue,swing,twist,approach;
    Colour key,deep,half,skin,mid,sun,edge,rose;
    Pt A(double x,double y)const{return shoulder+n*x+u*(y*upper);}
    Pt B(double x,double y)const{return elbow+h*x+v*(y*lower);}
    Pt D(double along,double under)const{
        // Hand coordinates run from the wrist towards the nails. The hand
        // pronates onto the real sill. Its unloaded edge recedes first.
        double folded=under*(.80-.215*step(5.,75.,along)+.087*step(90.,150.,along));
        folded+=16.9*step(-12,70,along)+4.7*step(65,143,along);
        double height=mix(under,std::min(36.,folded),press);
        return wrist+axis*(along*(1.-approach))+cross*height;
    }
    Pt T(double x,double y)const{return root+Pt{x,y};}
    Reach(const Block& ink,int index):w(ink),far(index),c(ink.c){
        auto&p=w.p;
        auto from=[&](Pt a){return relative(a,p.hip,p.lean);};
        shoulder=from(p.shoulder[far]);elbow=from(p.elbow[far]);wrist=from(p.wrist[far]);
        u=(elbow-shoulder).unit();n={u.y,-u.x};
        v=(wrist-elbow).unit();h={v.y,-v.x};
        axis=rot(down(p.hand[far],1.),-p.lean);cross=axis.perp();
        upper=(elbow-shoulder).length()/303.;lower=(wrist-elbow).length()/257.;
        drive=step(-.74,.57,u.x);
        g=p.grip[far];press=far?p.brace:0.;approach=p.reachIn[far];
        fatigue=cap(p.pain);swing=p.turn*(far?-1.:1.);
        twist=(1.-drive)*.58+.42*g;
        root=shoulder+Pt{-4.+5.*swing,-46.-3.5*drive};
        double co=std::clamp(n.x*h.x+n.y*h.y,-.82,.96);
        inside=(n+h).unit();
        outside=inside*(-1.);
        pit=elbow+inside*((35.5+2.7*fatigue)/std::sqrt((1.+co)*.5));
        key=far?w.night:w.inkBlue;
        deep=far?w.inkBlue:w.shade;
        half=far?tint(w.inkBlue,w.shade,.68):tint(w.shade,w.flesh,.52);
        skin=far?w.shade:w.flesh;
        mid=far?tint(w.shade,w.terra,.42):w.terra;
        sun=far?w.terra:w.glow;
        edge=far?w.glow:w.rim;
        rose=far?tint(w.shade,w.wine,.52):w.wine;
    }
    void outline()const{
        double tone=2.1*fatigue;
        m(c,root);
        // The deltoid rolls under its origin at the acromion.
        b(c,T(40-7*drive,-2),mix(T(62,44),A(62,35),.58),A(50,85));
        b(c,A(47,105),A(40,115),A(43,137));
        q(c,A(49+tone,174),A(42+tone,199));
        q(c,A(40,211),pit-u*8.);
        q(c,pit-inside*6.,pit+v*10.);
        b(c,B(43,94),B(32,124),B(28,155));
        b(c,B(25,179),B(21,221),B(21,236));
        q(c,B(20,248),D(10,-21));
        l(c,D(35,-23));l(c,D(34,23));l(c,D(7,20.5));
        q(c,B(-22,251),B(-22,237));
        b(c,B(-22,201),B(-28,149),B(-35,105));
        b(c,B(-40,80),B(-40,41),B(-37,20));
        // Follow the outside of the flexed joint to the insertion of triceps.
        Pt tangent=(h-n).unit();
        Pt tip=elbow+outside*33.;
        b(c,B(-36,-9),tip-tangent*12.,tip);
        b(c,tip+tangent*14.,A(-31,313),A(-31,279));
        b(c,A(-31,242),A(-42,216),A(-45,175));
        q(c,A(-47,155),A(-45,125));
        b(c,A(-45,113),A(-57,95),A(-59,55));
        b(c,A(-60,19),T(-42,-1),root);
    }
};
} }
