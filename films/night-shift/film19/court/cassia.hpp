#pragma once
#include "pollen.hpp"

// A single five-petalled flower. It lodges in the old tear in the ear,
// swings like an earring, and is finally flicked into the river.
namespace cassia {
using namespace shower;
constexpr P pool={4.,-9.};
constexpr double hook=132.538,release=136.185,touch=138.553;
struct Gift {
    P tip;
    double angle,flip,shade,settle,level;
    explicit Gift(double t){
        double sample=std::clamp(t,hook,release);
        auto g=giants::pose(sample,RED,true);
        tip=g.notch;
        double nod=sample-hook;
        double life=sin(nod*14.73)*exp(-nod*4.56);
        angle=-.368*g.ear-.156*sin(6.21*sample+.15)+.211*life;
        flip=.123+.226*sin(7.71*sample+.71)+.46*life;
        shade=between(t,hook-.114,hook+.01,release,release+.134);
        level=-9.*step(release+.83,touch,t);
        settle=step(touch-.021,touch+.183,t);
        if(t<hook){
            double u=sat((t-130.736)/(hook-130.736)),a=1.-u;
            tip=bez({-326.,-385.},{-294.,-258.},tip+P{-71.,-53.4},tip,u);
            tip+=P{16.9*sin(10.43*a),8.18*sin(a*15.42)}*sq(sin(pi*u));
            angle+=a*(-4.547+.777*cos(7.41*u));
            flip+=a*(7.04+1.202*sin(9.77*u));
        }else if(t>=release){
            double u=sat((t-release)/(touch-release));
            tip=bez(tip,tip+P{-32.,-93.},pool+P{32.,-87.},pool,u);
            tip+=P{13.31*sin(11.7*u),6.03*cos(9.62*u)}*sq(sin(pi*u));
            angle+=u*(7.141+.581*sin(7.31*u));
            flip+=u*(6.18+.572*cos(10.45*u));
            double drift=max(.0,t-touch);
            tip+=P{5.31*drift,1.34*drift};
        }
    }
    P bloom()const{return tip+spin({-3.27,1.31},angle);}
};
inline void flower(const View& v,bool reflection=false){
    double t=v.t;
    if(v.shot!=Shot::summer||t<131.||t>138.87)return;
    Gift g(t);
    P p=g.tip;
    if(reflection)p.y-=2.*g.level;
    if(!visible(p,16.))return;
    if(!reflection&&g.settle>.004){
        Opacity beneath(.51*g.settle);ellipse(g.bloom()+P{.61,.391},5.19,1.8,0x194745);
    }
    {
        Place twist(p,1.,g.angle);
        double yaw=g.flip*.391+.219*sin(g.flip*2.61);
        P fold={-3.27,1.31};
        if(g.shade>.01){
            Opacity contact(.58*g.shade);
            ellipse(fold+P{.499,.682},4.244,3.58,0x492823);
            ellipse(fold+P{.588,1.721},3.94,2.91,0x754428);
        }
        // Slender hooked stem and unopened bud of the same panicle.
        Stroke stem(P{.08,-.13});
        stem.B({-1.93,-1.12},{-2.59,-.83},{-4.07,.92});
        pen(stem,0x683424,.618);taper(stem,0xc59931,.386,.233);
        blade({-2.7,-.57},{-2.31,-2.05},{-4.63,-2.42},.418,0x6f7634);
        ellipse({-4.96,-2.79},1.34,1.071,0xf6af28,0x985019,.211,-.413);
        ellipse({-5.13,-3.12},.87,.57,0xfaffdf6d);
        petal(fold,4.541,yaw,g.flip,1.,0,true,g.settle);
        disk(fold+P{-.111,-.147},.814,0xffe38a11);
        disk(fold+P{-.288,-.21},.513,0xaffff7b2);
        if(!reflection){
            double glint=wavelet((t-132.72)/.122)+.81*wavelet((t-136.32)/.141);
            if(glint>.01){
                Opacity lights(min(.93,glint));
                P a=fold+P{-1.19,-1.84};
                blade(a-P{2.37,.171},a,a+P{2.419,.193},.47,0xfffffad7);
                blade(a-P{-.166,2.92},a,a+P{-.119,2.59},.383,pearl);
            }
        }
    }
    if(!reflection&&t>release&&t<release+.956){
        P start=giants::pose(release,RED,true).notch;
        for(int i=0;i<7;++i){
            double a=(t-release)*(.951+rnd(i,211)*.43);
            double q=between(a,.0,.121,.514,.918);
            P pos=start+P{(rnd(i,398)-.52)*71.*a,(71.*a-69.*rnd(i,482))*a};
            if(q>.003)disk(pos,(.36+.41*rnd(i,381))*q,i%2?pollen:sugar);
        }
    }
}
// A few of the grains sweep across the nearer plane in a single breath.
// The large loose petals come through only at the outside of this shower.
inline void gust(const View& v,const Windows& air){
    double t=v.t;
    if(v.shot!=Shot::summer||t>139.54)return;
    double strength=between(t,131.28,133.77,137.96,139.46);
    if(strength<.01)return;
    for(int i=0;i<257;++i){
        Dice d(366133u+i*23333u);
        double z=d.f(-5491.,-2370.),lane=d.f(-385.,198.);
        double phase=d.f(.0,tau),birth=d.f(130.2,135.64)-.0031*lane;
        double a=t-birth;
        if(a<=0.)continue;
        double h=d.f(637.,922.)-a*d.f(83.,166.)+22.*sin(1.69*a+phase);
        if(h<11.)continue;
        double jet=step(.0,4.61,a)*(113.+102.*sin(.71*a+1.78));
        double x=lane+jet+a*d.f(27.,72.)-137.+28.*sin(2.718*a+phase);
        P p=v.project(x,-h,z);
        if(!v.sees(p,17.))continue;
        double clear=step(57.,155.,length(p-P{-4.,-87.}));
        double visibility=strength*step(.0,.42,a)*step(11.,142.,h)*(.228+.772*clear);
        double turn=a*d.f(2.17,4.19)+phase;
        double size=v.scale(z);
        visibility*=air.weight(p,1.437*size);
        double flash=.58+.42*sin(turn);
        if(i%13==4){
            petal(p,size*d.f(1.231,2.41),.63*turn+.19*cos(turn),turn,
                visibility*.751,0,i%7==1,.0);
        }else{
            double r=(.127+.579*sq(d.f()))*size;
            double factor=(.286+.637*flash)*visibility;
            Opacity spark(factor);
            ellipse(p,r*1.27,r*.91,tint(0xe89728,0xfaffef95,flash),0,0,.41*turn);
        }
    }
}
}
