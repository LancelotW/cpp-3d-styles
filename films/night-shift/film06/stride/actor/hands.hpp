#pragma once
#include "armature.hpp"
namespace actor { namespace stencil {
struct Hand {
    const Reach&r; C c;
    const Block&w;
    double g,t,press;
    Pt p(double x,double y)const{return r.D(x,y);}
    explicit Hand(const Reach&frame):r(frame),c(r.c),w(r.w),g(r.g),t(r.twist),press(r.press){}
    void digit(int i)const{
        // The last two fingers fold first. The index retains an extra
        // phalanx in profile. His palm stays cupped even on the upswing.
        double grip=cap(g+.065*i*(1.-press)+.021*t*(1.-press));
        double bend=step(.016,.795,grip);
        double base[]={69,71,67,60};
        double reach[]={159,166,152,132};
        double retracted[]={109,107,98,87};
        double angle[]={-2.4,-1.6,-2.5,.7};
        double a=base[i],x=mix(reach[i],retracted[i],bend);
        double y=-20.3+13.72*i;
        double half=9.4-.39*i;
        double h=y+angle[i]*(1.-bend)+bend*(4.6-.55*i);
        double k=mix(a,x,.56)-5.6*bend;
        double z=mix(y,h,.71)-2.6*bend;
        double turn=3.46*bend;
        // The joints fold far more than the visible ends of the fingers.
        // Narrow their tips and keep a little of the nail plane for the light.
        double tip=6.36-.23*i+1.71*bend+2.28*press;
        double bendAtTip=(1.9+3.7*bend)*(1.-press);
        z=mix(z,-8.6+6.9*i,press);h=mix(h,15.4+1.96*i,press);
        // Curl into the depth of the palm. The middle and distal joints
        // disappear behind the knuckles, leaving short blunt silhouettes.
        auto edge=[&](){
            m(c,p(a-10,y-half));
            q(c,p(a+6,y-half-1.1),p(k,z-half));
            q(c,p(k+5.1,z-half-1.74),p(k+9,z-half-.08));
            q(c,p(x-9.1,h-tip-1.9-turn),p(x-4.6,h-tip+.6-turn*.43));
            b(c,p(x+.7,h-tip+2.5),p(x+1.1,h+3.3),p(x-2.7-bendAtTip*.49,h+tip-.4));
            q(c,p(x-6.5-bendAtTip,h+tip+1.4),p(x-13.6,h+tip+.1));
            b(c,p(k+3.2,z+half-1.),p(a+12,y+half+.1),p(a-8,y+half-.3));
        };
        edge();w.strike(i==3?r.deep:r.half);
        if(w.mono())return;
        save(c);edge();CGContextClip(c);
        m(c,p(a-9,y-half-2));l(c,p(k,z-half-3));l(c,p(x,h-half-3));
        l(c,p(x+1.8,h+2.9));l(c,p(x-4.2,h+.4));
        q(c,p(x-8,h+3.3),p(k-1,z+2));l(c,p(k-4,z-.3));
        l(c,p(a-5,y+5));w.strike(i==3?r.half:r.skin);
        m(c,p(a-11,y-half-2));l(c,p(k+4.5,z-half-3.5));
        l(c,p(k+8.6,z-3.4));l(c,p(k+1,z-1.5));l(c,p(k-8,z-3.8));
        l(c,p(a-5,y+.7));w.strike(i>1?r.skin:r.mid);
        w.paint(r.mid);cut(c,p(k+6,z-4.5),p(x-7,h-8.2),p(x-3.4,h-3.7),2.31);fill(c);
        if(bend<.84){
            m(c,p(x-13,h-tip+2.1));q(c,p(x-7,h-tip-.35),p(x-4.1,h-tip+2.3));
            l(c,p(x-3,h-.8));q(c,p(x-8,h+1.5),p(x-13.6,h+.3));
            w.strike(tint(r.skin,r.mid,.73),.82*(1.-bend));
            w.paint(r.sun,.68*(1.-bend));cut(c,p(x-13.5,h-tip+1.8),p(x-7.5,h-tip+.2),p(x-3.6,h-tip+2.4),1.68);fill(c);
        }
        w.paint(r.deep);
        cut(c,p(k+4,z-5.2),p(k+1,z-1.3),p(k-1,z+4.7),1.43);
        cut(c,p(x-13.4,h+5.5),p(x-5,h+5.4),p(x-3.4,h+2.4),1.56);fill(c);
        w.paint(i>1?r.mid:r.sun);
        cut(c,p(a+1,y-half+1.2),p(k-4,z-half+.4),p(k+3.5,z-half+1.6),2.2);fill(c);
        end(c);
    }
    void palm()const{
        auto body=[&](){
            m(c,r.B(17,229));q(c,r.B(18,249),p(5,-21.1));
            b(c,p(19,-24),p(33,-30.4),p(49,-29.1));
            q(c,p(64,-31.6),p(76,-28.8));
            l(c,p(84,-13));l(c,p(80.5,1.7));l(c,p(77.5,15.5));
            q(c,p(76.3,27),p(64,32));
            q(c,p(52,36),p(37,31));q(c,p(16,21.4),p(4.4,20.6));
            q(c,r.B(-21.4,254),r.B(-20.6,235));
        };
        body();w.strike(r.skin);if(w.mono())return;
        save(c);body();CGContextClip(c);
        m(c,r.B(-16,235));q(c,p(7,10),p(32,14.4));l(c,p(43,21));
        l(c,p(44,17));l(c,p(61,22));l(c,p(71,18.4));
        l(c,p(82,28));l(c,p(48,39));l(c,p(4,22));l(c,r.B(-25,248));w.strike(r.half);
        m(c,p(2,-20.7));q(c,p(29,-35.2),p(56,-30));
        l(c,p(79,-30));l(c,p(72,-17.2));l(c,p(67,-16.1));
        l(c,p(61,-18.7));l(c,p(52,-16));l(c,p(55,-18));
        q(c,p(27,-16.6),p(14,-9));l(c,p(-9,-1));w.strike(r.mid);
        if(!r.far){
            // Extensor tendons, ending in four different knuckle planes.
            for(int j=0;j<4;++j){
                double x=72.-1.6*j-1.1*j*j,y=-22.+14.7*j;
                m(c,p(x-10,y+3));l(c,p(x-3,y-5.9));l(c,p(x+4.1,y-5));
                l(c,p(x+9.2,y+1.2));l(c,p(x+6.7,y+3.7));
                l(c,p(x-1,y+1.1));l(c,p(x-3.5,y+3.3));w.strike(j>1?r.skin:r.mid);
                w.paint(j>1?r.mid:r.sun);
                cut(c,p(5+j*3,-11+5.4*j),p(36+j,-13+8*j),p(x-2.7,y-1),2.1);
                cut(c,p(x-7,y+1),p(x-1,y-6.1),p(x+3.8,y-3.2),2.3);fill(c);
                w.paint(r.deep);cut(c,p(x-19,y+6.2),p(x-8,y+9.4),p(x+4.9,y+6.9),1.8);fill(c);
            }
        }else{
            m(c,p(8,-15));q(c,p(35,-28),p(53,-11));
            q(c,p(51,5),p(34,8.4));q(c,p(21,9.6),p(8,-15));w.strike(r.mid);
            m(c,p(15,-6));q(c,p(29,10),p(43,1));
            l(c,p(38,5.3));q(c,p(24,12.8),p(15,-6));w.strike(r.skin);
            w.paint(r.deep);cut(c,p(58,-16),p(53,6),p(34,10.7),3.2);
            cut(c,p(69,-7),p(65,6.7),p(51,15.2),2.57);fill(c);
            w.paint(r.mid);cut(c,p(26,17),p(50,25),p(69,19.1),6.6);
            cut(c,p(5,-5),p(17,6.2),p(18,14.5),2.71);fill(c);
            w.paint(r.sun);cut(c,p(8,-18.7),p(34,-19.9),p(44,-13.1),3.6);fill(c);
        }
        w.paint(r.rose);cut(c,p(9,15),p(43,31),p(54,29),2.4);fill(c);
        end(c);
    }
    void thumb()const{
        double x=102.-13*g+5*press,y=-21.4+7.8*g+31*press;
        double j=62.-5*g,k=-43.1+6.4*g+25*press;
        auto edge=[&](){
            m(c,p(4,-19));q(c,p(19,-20),p(31,-28.6));
            b(c,p(40,-33.3),p(j-8,k-1),p(j,k));
            q(c,p(j+6.8,k+.1),p(j+12,k+5));
            b(c,p(x-4,y-8),p(x+7.1,y-5.3),p(x+5.4,y+1));
            q(c,p(x+3.3,y+7),p(x-5,y+5.6));
            l(c,p(j+1.2,k+17.3));l(c,p(j-9,k+19));
            q(c,p(43,-12.7),p(34,-10));l(c,p(15,-9.1));
        };
        edge();w.strike(r.skin);if(w.mono())return;
        save(c);edge();CGContextClip(c);
        m(c,p(12,-18));l(c,p(42,k));l(c,p(j,k-2.5));
        q(c,p(j+9,k-1),p(x+7,y-2.1));l(c,p(x+4.1,y+1.1));
        l(c,p(x-5,y-3.1));l(c,p(j+4,k+8.1));l(c,p(j-7,k+7));
        q(c,p(42,-17.5),p(12,-18));w.strike(r.mid);
        m(c,p(14,-9));l(c,p(43,-18));l(c,p(j-11,k+13.8));
        l(c,p(j-1,k+12.7));l(c,p(x+5.4,y+4));l(c,p(x+2,y+8.6));l(c,p(34,-4));w.strike(r.half);
        w.paint(r.sun);cut(c,p(21,-22),p(j-12,k+.4),p(j+1,k+3),3.2);
        cut(c,p(j+5,k+4),p(x-5,y-9),p(x+3,y-4),2.05);fill(c);
        w.paint(r.edge);cut(c,p(40,k+8),p(j-5,k-1.3),p(j+3.3,k+2.4),1.63);fill(c);
        w.paint(r.deep);cut(c,p(j+10,k+5),p(j+8,k+8),p(j+4,k+15),1.6);fill(c);
        m(c,p(x-10.5,y-6.7));q(c,p(x-4.3,y-7.9),p(x+1.8,y-4.4));
        q(c,p(x+4.6,y-1.7),p(x+1.3,y+1.6));
        q(c,p(x-5,y+1.7),p(x-10.1,y-2.2));w.strike(tint(r.mid,r.skin,.47));
        w.paint(r.sun);cut(c,p(x-9.7,y-5.8),p(x-.9,y-5.1),p(x+2.6,y-1.7),1.3);fill(c);
        end(c);
    }
    void draw()const{
        for(int i=3;i>=0;i--)digit(i);
        palm();thumb();
        if(press>.05&&!w.mono()){
            // Knuckles stand proud of the resting fingers. The upper plane
            // receives light from the passage as the thumb pronates.
            double bearing=seq(w.p.clock,motion::railTouch,53.44,54.19,motion::railRelease);
            w.paint(tint(r.mid,w.rim,.71),.88*press);
            cut(c,r.B(18,198),r.B(22,238),p(19,-23),4.3);
            cut(c,p(16,-24),p(44,-32),p(68,-29.1),4.5+1.6*bearing);
            cut(c,p(75,-27.4),p(94,-20.4),p(104,-18.1),3.8);
            cut(c,p(113,-15),p(127,-7.6),p(143,2.5),3.2);fill(c);
            w.paint(tint(r.skin,r.mid,.49),.89*press);
            cut(c,p(72,-20.2),p(88,-11.2),p(103,3.3),5.);
            cut(c,p(98,-10.5),p(114,-7.9),p(144,11.4),4.3);fill(c);
            // The green of the sill returns under the heel and fingertips.
            w.paint(tint(w.light,w.paper,.45),.71*press);
            cut(c,p(33,28.5),p(56,31.2),p(84.,24.5),2.11);
            cut(c,p(92,21.1),p(126.,21.3),p(146.,17.7),1.71);fill(c);
        }
    }
};
} }
