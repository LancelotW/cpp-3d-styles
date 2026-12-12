#pragma once
#include "brush.hpp"

namespace giants::dew {
// Runs of cool ink are drawn in the skin's own coordinates. A drop
// travels with gravity while it moves, then stays in its crease. All
// airborne drops and the far part of each jet belong to the river pass.
inline double hit(const Pose&g){
    if(g.calf)return g.side>0?127.03:122.29;
    return g.side>0?163.38:152.08;
}
inline double drink(const Pose&g){
    if(g.calf)return g.side>0?120.16:124.85;
    return g.side>0?146.25:156.03;
}
inline double throwAt(const Pose&g){
    if(g.calf)return g.side>0?121.75:126.40;
    return g.side>0?151.25:162.50;
}
inline void bead(P p,double r,double tilt,double energy){
    if(screen(r)<.237||!visible(p,r*2.31))return;
    Place fall(p,r,tilt);
    Opacity veil(energy);
    ellipse({.101,.16},.59,.943,0x234042,0,0,-.141);
    ellipse({-.024,.0},.492,.811,0x748b7a,0,0,.166);
    ellipse({-.211,-.291},.171,.361,0x77def5e7,0,0,.431);
    sharp(quadratic({-.301,.455},{.016,.859},{.348,.172}),0x84bbe1d0,.161);
}
// A transparent train is a single wash. Building this from independent
// round-ended lines pools the pigment at every joint of a moving droplet.
inline void ribbon(const Stroke& h,C c,double width,double bias){
    int n=int(h.p.size());
    if(n<3||screen(width)<.183)return;
    double extent=length(h.p.back()-h.p.front());
    if(extent<.017)return;
    double r=.5*min(width,extent*.79);
    Stroke wash;
    wash.p.resize(n*2);
    for(int i=0;i<n;i++){
        P p=h.p[i];
        P normal=norm(h.p[min(n-1,i+2)]-h.p[max(0,i-2)]).perp();
        double u=double(i)/(n-1);
        double v=u<bias?u/bias:(1.-u)/(1.-bias);
        P shift=normal*(r*sqrt(max(0.,v*(2.-v))));
        wash.p[i]=p+shift;
        wash.p[n*2-1-i]=p-shift;
    }
    paint(wash,c);
}
inline void trickle(const Pose&g,P source,double width,double height,
             int count,int seed,double delay,double tilt,double strength=1.){
    double age=g.s-hit(g)-delay;
    if(age<0.||age>19.||!visible(source,height+width+27.))return;
    if(!g.calf&&g.side<0)strength*=.791;
    if(g.calf&&g.side<0)strength*=.666;
    P d=vec(pi*.5+tilt),n=d.perp();
    for(int i=0;i<count;i++){
        // The delay is tied to the wetting front itself, independent of
        // whether a stroke is large enough to be resolved in this view.
        double spread=(2.*rnd(i,seed,518)-1.);
        double phase=rnd(i,seed,62);
        double t=age-(.061+.187*abs(spread))*(g.calf?.41:1.)-phase*(g.calf?.38:1.31);
        if(t<0.)continue;
        double l=height*(.268+.797*rnd(i,seed,78));
        double x=spread*width;
        P start=source+n*x+d*((rnd(seed,i,88)-.31)*.4*height);
        double turn=(rnd(i,seed,4123)-.5)*height*.166;
        double bend=1.1+2.71*rnd(i,seed,73);
        double run=(g.calf?.53:.706)+.599*rnd(i,5,seed);
        double phaseTime=sat(t/run);
        double u=phaseTime*phaseTime*(1.974-.974*phaseTime);
        double diam=(.516+1.123*sq(rnd(i,seed,87)))*(g.calf?1.09:1.);
        double hold=rnd(seed,622,i);
        double wet=step(1.12+hold*2.36,-.065,t)*strength;
        auto at=[&](double s){
            double shake=.504*sin(19.161*s+seed+i)+.414*sin(26.133*s+4.72*i);
            return start+d*(l*s)+n*(turn*s+bend*s*sin(4.176*s+phase)+shake*s);
        };
        P tip=at(u);
        if(wet>.002&&u>.008){
            double last=max(0.,u-.514-.214*hold);
            auto line=sweep(at,14,last,u);
            {
                Opacity water(.331*wet);
                ribbon(line,0x112934,diam*2.73,.731);
            }
            {
                Opacity edge(.618*wet);
                ribbon(moved(line,n*(diam*.619)),0x8edaf1e2,diam*.463,.657);
            }
        }
        double late=step(3.6+hold*11.5,run*.71,t);
        double body=step(.0,.063,t)*late*strength;
        if(body>.025){
            bead(tip,diam*(1.253-.391*u),tilt,body);
            if(u>.35&&i%3!=0)bead(at(.309),diam*.57,tilt,.824*body);
            if(u>.69&&i%2!=0)bead(at(.619)+n*1.43,diam*.43,tilt,.826*body);
        }
    }
}
inline void scattered(const Pose&g,P centre,double rx,double ry,int count,int seed,double delay,double power){
    double age=g.s-hit(g)-delay;
    if(age<0||age>27.||!visible(centre,max(rx,ry)+3.87))return;
    for(int i=0;i<count;i++){
        double r=sqrt(rnd(i,918,seed)),a=tau*rnd(seed,651,i);
        P p=centre+P{rx*r*cos(a),ry*r*sin(a)};
        double off=r*.314+rnd(seed,i,778)*.811;
        double wet=step(off,off+.071,age)*step(3.47+22.71*rnd(i,312,seed),1.1,age)*power;
        if(wet<.037)continue;
        double s=.194+1.13*sq(rnd(678,i,seed));
        if(screen(s)<.191)continue;
        if(i%6==1)bead(p,s,.15*sqrt(r),wet);
        else{
            Opacity bright(wet);
            ellipse(p,s*.62,s*.851,i%3?0x8adfe7c9:0x6c8a7b,0,0,r-.51);
        }
    }
}
inline void dampFoot(const Pose&g,int i){
    P p=g.local(g.foot[i]);
    double wet=step(2050.,1913.,abs(g.foot[i].x));
    if(wet<.01||!bounds(p.x-61.,p.y-84.,p.x+61.,p.y+28.))return;
    double level=(g.calf?76.41:39.41)-10.2*(i%2);
    double t=g.gait[i].cycle;
    auto edge=[&](double k){
        return p+P{k*69.-34.11,-level+1.31*sin(34.7*k+i)+1.71*sin(9.36*k-1.478*i)+.971*cos(11.31*k+.44)};
    };
    auto q=sweep(edge,47);
    Stroke strip=q;
    strip.L(p+P{53.,17.11}).L(p-P{57.,-18.});
    {
        Opacity ink(.221*wet);
        paint(strip,0x16252c);
    }
    for(int j=0;j<35;j++){
        double z=rnd(i,j,36),a=rnd(i,j,735);
        P r=edge(z)+P{1.31*a,(a-.11)*14.2+1.51*t};
        double op=.183+.422*sq(rnd(i,j,168));
        double size=.193+1.281*sq(rnd(52,i,j));
        if(j%5==1)bead(r,size,-.143,op*wet);
        else {
            Opacity color(op*wet);
            ellipse(r,size*1.131,size*.67,j%3?0x6fb2ab94:0x132633);
        }
    }
}
}
