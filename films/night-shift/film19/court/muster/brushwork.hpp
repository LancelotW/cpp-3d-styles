#pragma once
#include "parade.hpp"
namespace muster {
using namespace ford;
constexpr C walnut=0x451f20, tea=0x69331f, bayBlack=0x271a1e, lilacInk=0x47313d, soot=0x19151b,
   warmGold=0xe7dfab47, electrum=0xb5fcd47d, murex=0x7d273a, lead=0xc9cac1,
   rice=0xfff3ce, bee=0xe49428, amber=0xdcb15c, coffeegold=0xb091572d,
   canal=0x247577, pollen=0xfabf4b, cream=0xf8e4b4;
inline double bell(double t,double lo,double hi,double tail) {
    return t<hi?step(lo,hi,t):step(tail,hi,t);
}
inline double window(double t,double start,double peak,double plateau,double end){
    return step(start,peak,t)*step(end,plateau,t);
}
inline double kick(double t,double when,double omega,double damping) {
    double u=t-when;
    if(u<0||u*damping>12)return 0;
    return sin(omega*u)*exp(-damping*u);
}
inline double sag(double t,double when,double howLong) {
    return step(when,when+howLong,t)-.155*kick(t,when+howLong,15,7);
}
inline double blinker(double t,int id) {
    double period=mix(2.58,4.15,rnd(id,234)),x=fract(t/period+rnd(id,74))*period;
    return 1-max(bell(x,0.,.07,.177),rnd(id,11)>.74?.89*bell(x,.23,.31,.418):0.);
}
inline P limbJoint(P a,P b,double u,double v,double bend=1.) {
     P e=b-a; double L=e.len();if(L<1.e-5)return a+P{0,u};
     if(u+v<L){double extend=L/(u+v);u*=extend;v*=extend;}
     double m=(u*u-v*v+L*L)/(2*L);m=std::clamp(m,.11*L,.89*L);
     return a+e*(m/L)+e.perp()*(sqrt(max(0.,u*u-m*m))*bend/L);
}
inline void jet(P a,P c,P b,C pigment,double wa,double wb=.048,int n=9) {
    Stroke s(a);s.Q(c,b,n);taper(s,pigment,wa,wb);
}
inline void quill(P a,P c,P d,P b,C pigment,double wa,double wb=.048,int n=11) {
    Stroke s(a);s.B(c,d,b,n);taper(s,pigment,wa,wb);
}
inline void leafMark(P a,P b,P c,C pigment,double w) {
    blade(a,b,c,w,pigment);
}
inline void rosette(P q, double radius,C fill,C heart,C rim=0,int n=6,double angle=0){
    if(!visible(q,radius*1.2))return;
    for(int i=0;i<n;i++) {
        double a=i*tau/n+angle;
        ellipse(q+vec(a)*(.59*radius),.46*radius,.22*radius,fill,rim,.075,a);
    }
    disk(q,radius*.255,heart,rim,.1);
}
inline void boss(P q,double r,C base=warmGold,C edge=tea,bool fine=true){
    if(!visible(q,r+.5))return;
    disk(q,r,base,edge,max(.1,r*.14));
    if(!fine)return;
    disk(q+P{-.12,-.18}*r,r*.67,shade(base,1.19),shade(base,.67),.079);
    disk(q+P{-.26,-.42}*r,r*.25,0xffffedbd);
    disk(q+P{.41,.26}*r,r*.115,tea);
}
inline void drop(P q,double size,C dark=0x246361,double rot=0.) {
    Place at(q,size,rot);
    Stroke d({.1,-1.36});
    d.B({.03,-.26},{-1.07,.01},{-.72,.88},7).B({-.24,1.88},{1.03,1.21},{.71,.28},7).Q({.57,-.24},{.1,-1.36},4);
    paint(d,0x6aaea8,dark,.162);
    blade({.2,1.05},{.59,.7},{.56,.21},.27,pale);
    ellipse({-.31,.23},.18,.314,pearl,0,0,.25);
    disk({-.14,-.38},.085,rice);
}
inline void beadString(P a,P b,P c,P d,double r,int n,C bead=pearl,C rim=goldink,bool fine=false) {
    ribbon(a,b,c,d,rim,r*.85,10);
    for(int i=0;i<n;++i) {
        P w=bez(a,b,c,d,(i+.44)/n);
        disk(w,r,bead,rim,.12);
        if(fine) {
            disk(w+P{-.29,-.31}*r,.39*r,rice);
            arc(w,{.71*r,0},{0,.71*r},.2,1.87,0x9f9882,.16,4);
        }
    }
}
// A length of gathered silk. The two splays have their own mass and period.
inline void tassel(P p,double length,C fill,double angle,bool fine=true,int seed=0){
    if(!visible(p,1.22*length+1.))return;
    Place t(p,length/10.,angle);
    C deepFold=shade(fill,.57),lit=shade(fill,1.29);
    double wave=.6*sin(timeL*5.2+seed*.452), w2=.45*sin(timeL*6.5+seed);
    Stroke f({-.69,1.28});
    f.B({-1.31,4.86},{-2.66+wave,6.48},{-3.4+wave,8.63},5)
     .L({-2.16+wave,8.65}).L({-2.16+wave,9.25}).L({-.66+wave,9.78})
     .L({-.33+wave,9.04}).L({-.08+wave,10}).L({1.27+wave,9.86})
     .L({1.45+wave,9.31}).L({2.89+wave,9.51}).L({2.52+wave,8.75})
     .L({3.77+wave,8.18}).Q({1.4+wave,4.39},{.52,1.31},5);
    paint(f,fill,deepFold,.27);
    blade({-.35,1.5},{-1.75+.54*wave,5.64},{-2.3+wave,8.8},.97,lit);
    blade({.41,2},{1.4,5.98},{2.5+wave,8.78},1.15,deepFold);
    if(fine){
        for(int i=0;i<13;i++){
            double u=mix(-2.94,3.53,i/12.);
            jet({u*.2,1.74},{u*.59+.31*w2,6.4},{u+wave+w2*.29,9.59+rnd(seed,i)-.09*sq(u)},
                i%3?shade(fill,.73):shade(fill,1.49),.187,.054,5);
        }
        jet({-.62,1.33},{-2.2,7.1},{-3.97+wave+w2,9.84},deepFold,.16,.09,5);
    }
    ellipse({0,1.19},1.28,.67,warmGold,tea,.26);
    disk({0,0},1.01,cream,tea,.22);
    disk({-.22,-.24},.33,pearl);
}
struct Dress {
    int id=0,side=RED,beard=1;
    C skin=0xde9b64,coat=cardinal,sash=jade,cap=white,pants=0xe4d8b4,trim=warmGold,scarf=turquoise;
    bool herald=false,friendOf=false;
};
inline Dress livery(int id,int side,bool captain=false) {
    Dress a;a.id=id;a.side=side;bool left=side==RED;
    Dice d(id+385);
    constexpr C reds[]={madder,cardinal,0xca3722,sindur,0x992a2d,sindur,0xb13028,lac,0xd43d20};
    constexpr C blues[]={sapphire,lapisblue,nil,0x1b4977,0x366da3,peacock,lapis,0x23498b,0x122c62};
    constexpr C skins[]={0xb87249,0xb65f39,0xd8874c,0xeaaf72,0xb16540,0xba774b,0xd2844f,0xd9965d,0xde975a,0x9f5837};
    constexpr C wraps[]={ivory,shell,0xe6bb6f,0xffdfa2,0xde8041,sindur,madder,0xb33126,cardinal,sugar};
    constexpr C caps[]={ivory,shell,0x899db0,0x9ec0ce,0x526f97,peacock,lapisblue,0x114f8a,sapphire,sugar};
    a.coat=left?reds[d.pick(9)]:blues[d.pick(9)];a.skin=skins[d.pick(10)];a.cap=left?wraps[d.pick(10)]:caps[d.pick(10)];
    a.pants=d.p(.64)?ivory:(left?0xe5a243:0x87aea4);a.trim=left?warmGold:(d.p(.27)?warmGold:0x919bcbc4);
    a.sash=left?(d.p(.67)?(d.p(.6)?0xf0a83d:ivory):d.p(.51)?malachite:murex):
                     (d.p(.6)?(d.p(.6)?0x71bdb0:pearl):d.p(.74)?0xd27a45:nil);
    a.scarf=left?0xfdbc4b:0x8cc9c3;
    a.beard=d.pick(5);
    if(captain){a.cap=left?ivory:0x476996; a.trim=warmGold;a.pants=left?shell:0xbfc6bc;}
    if(id==11){
        a.herald=true;a.skin=0xd8975d;a.beard=1;a.coat=0xb72326;a.cap=0xf7e7be;a.pants=0xeedab1;
        a.sash=0x156f64;a.scarf=0x2a9d86;
    }
    if(id==33){
        a.cap=0x315978;a.beard=4;a.coat=0x133961;a.trim=0xcfc6954a;a.skin=0xb46a41;
        a.sash=0x80c5ba;a.scarf=0xdaa846;a.pants=0xd1d0b4;
    }
    if(id==12){
        a.friendOf=true;a.skin=0xab603d;a.beard=3;a.cap=0xbc2d22;a.coat=0xebcd88;a.pants=0xbb3632;
        a.sash=0xa3262c;a.scarf=0xdf4623;
    }
    return a;
}
} // namespace muster
