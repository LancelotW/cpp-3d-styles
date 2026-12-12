#pragma once
#include "hands.hpp"
namespace actor { namespace stencil {
struct Gesture : Reach {
    using Reach::Reach;
    void reflected()const{
        // A dark side of the arm, one pull from the posterior deltoid
        // around the olecranon and all the way to the heel of the hand.
        m(c,T(-27,4));l(c,T(-89,2));l(c,A(-91,162));l(c,A(-66,280));
        l(c,elbow+outside*93.);l(c,B(-77,67));l(c,B(-52,188));
        l(c,D(20,32));l(c,D(25,12));
        b(c,B(-9,229),B(-14,205),B(-10,158));l(c,B(-16,173));
        q(c,B(-12,143),B(-18,103));l(c,B(-11,119));
        q(c,B(-18,71),B(-12,48));l(c,B(-5,59));
        q(c,B(-11,24),elbow+outside*10.);
        q(c,A(-11,268),A(-5,233));l(c,A(-11,248));l(c,A(-15,218));
        l(c,A(-17,222));q(c,A(-28,180),A(-18,149));l(c,A(-25,159));
        q(c,A(-22,137),A(-6,112));l(c,A(-17,118));
        q(c,A(-3,94),A(15,69));l(c,A(-10,82));
        q(c,A(-33,73),T(-27,4));w.strike(half);
        m(c,T(-38,8));l(c,A(-86,50));l(c,A(-65,160));l(c,A(-45,278));
        l(c,elbow+outside*49.);l(c,B(-60,52));l(c,B(-34,179));
        l(c,B(-25,242));l(c,B(-15,225));q(c,B(-20,186),B(-23,154));
        l(c,B(-17,168));l(c,B(-26,104));q(c,B(-33,58),B(-26,31));
        l(c,B(-22,37));q(c,B(-20,16),elbow+outside*18.);
        q(c,A(-22,282),A(-24,240));
        l(c,A(-29,250));q(c,A(-37,173),A(-29,143));
        l(c,A(-33,149));q(c,A(-31,124),A(-23,110));
        q(c,A(-45,49),T(-38,8));w.strike(deep);
        m(c,A(-59,53));q(c,A(-56,102),A(-46,125));
        q(c,A(-47,188),A(-38,214));l(c,A(-38,177));l(c,A(-34,189));
        q(c,A(-40,147),A(-33,130));l(c,A(-34,117));w.strike(key);
        m(c,A(-33,248));q(c,A(-27,281),A(-36,300));
        l(c,elbow+outside*43.);l(c,B(-47,88));l(c,B(-36,75));
        q(c,B(-38,43),B(-30,35));l(c,B(-31,21));
        q(c,elbow+outside*22.,A(-21,293));w.strike(key);
        w.paint(rose);
        curve(c,A(-41,118),A(-47,151),A(-35,181),A(-35,201),5.36);
        cut(c,A(-39,204),A(-31,219),A(-29,249),3.88);
        cut(c,A(-50,30),A(-53,67),A(-37,85),4.2);
        curve(c,B(-26,16),B(-37,43),B(-25,84),B(-27,107),5.46);
        cut(c,B(-27,131),B(-20,155),B(-22,190),3.68);fill(c);
    }
    void biceps()const{
        // On the backswing the long head rolls into the light. A softer
        // opposing plane of the triceps slips behind the skin of the socket.
        m(c,A(42,62));l(c,A(54,82));l(c,A(61,194));l(c,A(35,239));
        q(c,A(20,246),A(15,253));l(c,A(17,226));l(c,A(10,236));
        q(c,A(15,210),A(8,191));l(c,A(9,175));l(c,A(5,184));
        b(c,A(4,145),A(28,122),A(42,62));w.strike(mid);
        m(c,A(47,102));q(c,A(49,170),A(42,193));
        q(c,A(39,202),A(28,217));l(c,A(34,193));l(c,A(26,206));
        q(c,A(40,161),A(34,143));l(c,A(31,154));
        q(c,A(32,123),A(47,102));w.strike(sun);
        m(c,A(-19,139));q(c,A(-8,124),A(6,116));
        l(c,A(1,138));l(c,A(4,152));l(c,A(-3,173));
        l(c,A(-1,195));l(c,A(-10,181));l(c,A(-10,202));
        q(c,A(-23,174),A(-19,139));w.strike(tint(mid,skin,.31));
        m(c,A(-11,217));q(c,A(-6,230),A(5,237));
        l(c,A(6,251));l(c,A(12,247));q(c,A(9,268),A(2,279));
        l(c,A(-7,284));q(c,A(-2,266),A(-11,217));w.strike(half);
        w.paint(sun);cut(c,A(1,116),A(-12,137),A(-11,159),3.);
        cut(c,A(-8,163),A(-8,190),A(-3,198),2.84);
        cut(c,A(37,194),A(32,211),A(17,228),3.2);fill(c);
        w.paint(edge);cut(c,A(43,131),A(51,160),A(42,190),2.35);fill(c);
        w.paint(deep);
        cut(c,A(12,209),A(19,232),pit-inside*10.,3.3);
        cut(c,A(20,226),pit-u*13.-inside*3.,pit,2.71);fill(c);
    }
    void shoulderPlate()const{
        // No ring drawn around the shoulder. Anterior and middle fibres
        // converge in one long wedge whose root stays fixed to the collar.
        double turn=drive*9.;
        m(c,T(-45,26));q(c,T(-30,-10),T(4,-5));
        l(c,T(56,0));l(c,A(73,53));l(c,A(48,103));
        q(c,A(40,123),A(19,142));l(c,A(24,121));
        q(c,A(12,135),A(8,149));l(c,A(8,117));
        l(c,A(-5,127));q(c,A(0,109),A(21,79));
        q(c,A(1,96),A(-16,101));l(c,A(-10,88));l(c,A(-26,94));
        q(c,A(-13,73),A(-12,57));l(c,A(-27,69));
        q(c,A(-38,65),T(-45,26));w.strike(mid);
        m(c,T(-40,14));q(c,T(-18,-9),T(16,-3));
        q(c,T(51,3),A(56,38));
        l(c,A(46,63));l(c,A(48,43));
        q(c,A(38,51),A(29,72));l(c,A(28,56));
        q(c,A(33,37),A(29,26));l(c,A(13,40));
        q(c,T(17,21),T(-8+turn,26));l(c,T(-2,22));
        q(c,T(-19,22),T(-30,34));l(c,T(-28,28));w.strike(sun);
        m(c,A(-47,18));q(c,A(-48,53),A(-35,88));
        q(c,A(-26,102),A(-16,111));
        l(c,A(-17,97));l(c,A(-7,91));l(c,A(-23,94));
        q(c,A(-33,78),A(-29,63));l(c,A(-32,66));
        q(c,A(-32,41),A(-18,28));l(c,A(-35,36));w.strike(skin);
        w.paint(sun);
        curve(c,T(-29,36),T(-9+turn,19),A(6,6),A(20,33),4.5);
        cut(c,A(-22,59),A(-12,31),A(8,24),4.06);
        cut(c,A(6,79),A(23,55),A(24,37),3.65);
        cut(c,A(-20,95),A(-6,85),A(-4,75),3.24);fill(c);
        w.paint(edge);
        curve(c,T(-32,14),T(-9,-5),T(18,-3),T(35,16),3.94);
        cut(c,T(29,10),T(38,16),T(43,29),2.88);
        cut(c,A(45,57),A(47,69),A(39,85),2.06);fill(c);
        if(!far){
            // Small glancing strokes on the damp cap, not moving noise.
            w.paint(w.rim,.71);
            flick(c,T(3,13),T(9,13.6),2.46,-.74);flick(c,T(14,20),T(18,22.7),1.9);fill(c);
            w.paint(w.paper,.84);dot(c,T(4,12.7).x,T(4,12.7).y,1.09,.72);
            double rake=seq(w.p.clock,71.29,71.68,72.08,72.93);
            if(rake>0.){
                w.paint(w.rim,.78*rake);
                curve(c,T(-15,8),T(-3,1),T(22,4),T(32,14),4.5);
                cut(c,T(15,13),T(24,15),T(29,20),2.4);fill(c);
                w.paint(w.paper,.77*rake);
                cut(c,T(-10,4.5),T(1,.6),T(14,3.8),1.98);fill(c);
            }
        }
    }
    void insertion()const{
        if(far)return;
        // Deltoid fibres fan from the lateral clavicle into the arm. The
        // blade of the scapula turns with them. Print these planes across
        // both silhouettes, leaving no circular border at the joint.
        save(c);Opening opening(w);opening.reversePath();outline();CGContextClip(c);
        double f=step(-.6,.54,u.x);
        Pt anchor=opening.top+Pt{-5,17};
        Pt back=opening.back;
        Pt from=back+Pt{-22,-40},to=A(-19,76);
        m(c,from);q(c,anchor-Pt{6,14},T(-8,7));q(c,T(10,7),T(17,34));
        q(c,A(-11,34),to);l(c,A(-19,60));l(c,A(-32,77));
        q(c,back+Pt{10,11},back-Pt{4,5});w.strike(w.terra,.88*f);
        m(c,back-Pt{5,31});b(c,anchor+Pt{4,-13},T(5,7),T(23,21));
        q(c,T(-2,18),T(-20,29));l(c,T(-15,25));q(c,back+Pt{4,-22},back+Pt{6,4});
        w.strike(w.glow,.81*f);
        m(c,A(-36,75));q(c,back+Pt{10,13},back-Pt{9,28});
        q(c,back+Pt{20,6},A(-29,46));l(c,A(-29,37));l(c,A(-22,48));w.strike(w.flesh,.91*f);
        w.paint(w.glow,.73*f);cut(c,back-Pt{3,3},T(-39,34),T(-9,30),3.4);fill(c);
        w.paint(w.rim,.92*f);cut(c,anchor+Pt{-16,18},T(-28,-1),T(5,5),2.94);fill(c);
        // At the back of the swing the front fold of the axilla lengthens.
        Pt chest=opening.heel+Pt{5,-19};
        Pt throat=opening.front+Pt{6,4};
        m(c,T(20,16));q(c,T(50,35),throat);
        q(c,opening.front+Pt{21,28},chest);
        q(c,opening.heel+Pt{-4,-10},A(29,112));
        q(c,A(49,65),T(20,16));w.strike(tint(w.terra,w.flesh,.23),.93*(1.-f));
        w.paint(w.glow,.84*(1.-f));
        cut(c,A(27,83),A(48,73),mix(chest,throat,.42),3.38);
        cut(c,A(28,92),A(38,89),mix(chest,throat,.12),1.93);fill(c);
        end(c);
    }
    void radius()const{
        // Extensors cross the outside of the hinge. Their tonic shape
        // begins on the humerus rather than on a separate forearm.
        m(c,A(-14,268));q(c,A(1,241),pit-u*13.);
        q(c,pit+inside*7.,pit+v*15.);
        l(c,B(52,86));l(c,B(31,155));l(c,B(20,220));l(c,D(12,-19));
        l(c,D(8,-9));q(c,B(17,196),B(11,157));
        l(c,B(7,171));l(c,B(9,123));l(c,B(2,135));l(c,B(4,104));
        q(c,B(-4,89),B(-1,64));l(c,B(-6,74));
        q(c,B(-11,39),B(-2,28));l(c,B(-12,33));
        l(c,elbow+outside*2.);q(c,A(-14,281),A(-14,268));w.strike(mid);
        m(c,elbow+outside*14.);q(c,B(-12,-2),B(7,22));
        l(c,B(8,44));l(c,B(1,35));l(c,B(-1,54));
        l(c,B(-14,30));l(c,B(-18,49));
        q(c,B(-22,24),elbow+outside*14.);w.strike(skin);
        m(c,pit-u*18.);q(c,pit+inside*5.,pit+v*12.);
        q(c,B(42,88),B(31,132));l(c,B(31,106));l(c,B(24,121));
        q(c,B(32,88),B(26,67));l(c,B(21,71));l(c,B(23,56));
        q(c,B(15,49),B(9,29));l(c,B(6,40));q(c,B(1,31),A(0,263));
        l(c,A(5,272));q(c,A(10,257),pit-u*18.);w.strike(sun);
        m(c,B(1,66));q(c,B(9,106),B(-4,135));l(c,B(-5,164));
        l(c,B(-11,138));q(c,B(-3,95),B(-9,82));w.strike(tint(mid,skin,.27));
        w.paint(sun);
        cut(c,B(26,89),B(18,125),B(12,156),3.45);
        cut(c,B(17,168),B(22,183),B(12,211),3.12);
        cut(c,B(2,144),B(0,186),B(2,212),3.15);
        cut(c,A(-6,268),A(-2,255),pit-inside*9.,2.86);fill(c);
        w.paint(edge);
        curve(c,pit-inside*3.,B(47,90),B(33,110),B(30,128),3.24);
        cut(c,B(24,161),B(20,187),B(19,209),1.77);fill(c);
        w.paint(half);
        cut(c,B(-6,68),B(-10,100),B(-4,112),3.45);
        curve(c,B(-16,157),B(-8,202),B(-13,214),D(11,12),3.72);fill(c);
        w.paint(deep);
        cut(c,elbow+outside*14.,B(-13,9),B(-11,20),2.76);
        cut(c,A(-11,273),A(-6,262),A(-9,249),1.9);fill(c);
    }
};
} }
