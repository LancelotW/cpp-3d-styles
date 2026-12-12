#pragma once
#include "unshod.hpp"
namespace muster {
using namespace ford;
inline Reach relax(const Stance& p,bool near,P wrist,double pitch,double bend=1.) {
    P root=p.shoulder(near);
    P joint=limbJoint(root,wrist,31.17,26.94,bend);
    return {root,joint,wrist,wrist+vec(pitch)*6.46,pitch,near};
}
inline Ease noOrders(const View& v,int id,int side){
    double t=v.t;Ease w;w.t=t;
    w.a=livery(id,side);w.pose=id==31000?2:id%6;
    bool solo=id==11,friendship=id==12;
    if(solo)w.pose=6;if(friendship)w.pose=7;
    w.jerk=bell(t,190.451,190.714,191.31);
    w.nudge=bell(t,190.91,191.143,191.551);
    w.recoil=kick(t,190.966,21.24,5.84);
    w.swing=sin(1.531*t+id)+.27*cos(2.71*t+.47*id);
    w.fidget=bell(fract(.219*t+rnd(id,38)),.03,.21,.56);
    w.glad=step(190.946,191.33,t)+.143*bell(t,191.3,191.49,191.81);
    double rest=rnd(id,48);
    Stance& p=w.p;
    p.breathe=.73*sin(t*2.81+.61*id)+.27*cos(t*2.31-.37*id);
    p.hip={-15.84-5.96*rest+.44*w.swing,-11.86+.18*p.breathe};
    p.twist=mix(-.247,.264,rnd(id,26))+.026*w.swing+.067*w.fidget;
    p.head=.17+.23*sin(t*.93+.71*id)+.108*w.fidget;
    p.dip=2.13+.66*p.breathe+1.31*w.fidget;
    if(solo){
        p.hip.x=-17.97;
        p.twist=-.076-.116*w.jerk+.067*w.glad;
        p.head=.184+.116*w.jerk-.31*w.glad-.061*w.swing;
        p.dip=.47*p.breathe+1.21*w.jerk-1.14*w.glad;
    }else if(friendship){
        p.hip.x=-19.37;
        p.twist=-.064-.23*w.nudge-.11*w.recoil+.141*w.glad;
        p.head=.172+.25*w.nudge-.27*w.glad+.103*w.recoil;
        p.dip=1.1+.61*w.swing-1.84*w.nudge+1.18*w.recoil;
    }else if(w.pose==0||w.pose==4){
        p.twist=-.275+.047*p.breathe;p.head=-.237+.18*w.fidget+.077*w.swing;
    }else if(w.pose==2){
        p.twist=.31+.041*w.swing;p.head=.36+.093*w.fidget;
    }
    Thought& e=w.e;
    e.awake=blinker(t,id)*.91;e.proud=.01;e.wet=(solo||friendship)?.82:.31*rnd(id);
    e.gaze=.53+.23*w.swing;e.glance=.72-.98*w.fidget;e.smile=.47+.31*w.fidget;
    e.wag=.07*p.breathe;e.brow=-.06+.24*w.fidget;
    if(solo||friendship){
        e.awake*=1.-(friendship?.96*w.nudge:.44*w.jerk);
        e.gaze=.54-.21*w.nudge+.38*w.glad;
        e.glance=.93+.21*w.jerk-.97*w.glad;
        e.brow=friendship?1.21*w.nudge-.27*w.glad:.41*w.jerk-.071*w.glad;
        e.smile=solo?.37+.24*w.jerk+.33*w.glad:.27-.24*w.nudge+.67*w.glad;
        e.laugh=friendship?.73*bell(t,191.11,191.36,191.75):.33*w.glad;
    }
    for(int i=0;i<2;i++)w.legs[i]=dangling(t,p,id,i,v.pitch);
    P upper=w.legs[0].knee,lower=w.legs[1].knee;
    P restHand=p.hip+P{-23.17,5.61};
    w.seat=restHand;w.prop=p.hip+P{-35.81,-5.44};
    if(solo){
        w.horn.root=p.hip+P{-26.36,-27.47-.98*p.breathe};
        w.horn.angle=-.161+.031*w.jerk-.012*p.breathe;
        w.horn.roll=.184+.11*w.jerk;w.horn.wet=1.;w.horn.drag=.13*w.swing;
        w.far=reach(p,false,w.horn.tube(48.74),w.horn.angle+.12);
        w.near=reach(p,true,w.horn.tube(25.09),w.horn.angle-.41,1.);
    }else{
        bool prop=w.pose==0||w.pose==4;
        P farPlace=upper+P{-4.83,friendship?-10.64:-6.71};
        P nearPlace=lower+P{-8.41,-6.91};
        if(prop)w.far=relax(p,false,restHand,pi-.33,-1.);
        else w.far=relax(p,false,farPlace,.63-.24*w.swing);
        if(friendship){
            P lift=p.body({18.24,-33.16})+P{0,-3.31*w.recoil};
            w.near=relax(p,true,mix(nearPlace,lift,w.nudge),.46-1.08*w.nudge);
        }else if(w.pose==3){
            P damp=p.ear()+spin({8.2,-.47},p.head);
            w.near=relax(p,true,mix(nearPlace,damp,w.fidget),.31-1.59*w.fidget);
        }else if(w.pose==4)w.near=relax(p,true,restHand+P{2.9,2.44},pi-.16,-1.);
        else w.near=relax(p,true,nearPlace,.29+.39*w.swing);
    }
    return w;
}
// Palm at rest, with no instrument or weapon to occupy it.
inline void looseHand(const Dress& a,const Reach& r,int d,bool pressed=false) {
    Place at(r.wrist,1.,r.angle);
    C skin=r.near?a.skin:shade(a.skin,.88),shadow=shade(skin,.69),light=shade(skin,1.23);
    double bend=pressed?.03:.29;
    if(d<0){line({0,0},{10.31,1.73},skin,6.32);return;}
    Stroke palm({-.33,-2.94});
    palm.Q({3.17,-3.66},{6.43,-3.16},5)
      .Q({8.11,-2.96},{9.24,-.33},4).Q({9.06,2.41},{6.47,3.03},4)
      .Q({2.76,4.04},{-.57,2.91},5);
    paint(palm,skin,walnut,.42);
    for(int i=0;i<4;i++){
        double j=i/3.,l=3.71+1.11*sin(i*.87+.41);
        P root={5.76+.77*sin(pi*j),-2.27+1.44*i};
        P joint=root+P{l*.66,.76*j+bend*1.66};
        P end=joint+spin({l*.59,.38*j},bend*1.37);
        Stroke path(root);path.Q(joint,end,5);
        pen(path,walnut,2.08);pen(path,skin,1.58);
        ellipse(end, .644,.434,tint(skin,peach,.66),shadow,.16,.27+bend);
        if(d>=1)line(joint-P{.13,.72},joint+P{-.1,.06},shadow,.21);
    }
    Stroke turn({2.24,-1.67});
    double dy=pressed?-.39:-1.34;
    turn.Q({3.55,-3.43+dy},{7.21,-3.42+dy},6);
    pen(turn,walnut,2.94);pen(turn,skin,2.39);
    jet({3.14,-1.48},{4.17,-2.79},{6.78,-3.54+dy},light,.42,.279);
    if(d>0) {
        jet({.36,.29},{2.51,.66},{5.93,1.93},shadow,.28,.14);
        line({4.91,1.11},{5.11,1.87},light,.29);
    }
}
inline void gatheredJama(const Ease& u,int d) {
    auto& p=u.p;auto& a=u.a;
    P h=p.hip,K=u.legs[1].knee,w=p.body({0,-11.1}),r=K-P{8.54,1.31},l=h+P{-18.62,7.68};
    C dye=a.coat,low=shade(dye,.62),lit=shade(dye,1.27);
    P lower=h+P{18.11,10.03};
    Stroke skirt(w-P{13.44,1.53});
    skirt.Q(h+P{-17.43,-.64},l,6)
       .Q(h+P{-11.39,13.39},lower,6)
       .B(K+P{-13.43,27.06},K+P{1.24,13.71},r,7)
       .Q(h+P{17.76,-21.04},w+P{9.41,-7.62},5);
    paint(skirt,dye,walnut,d<0?1.25:.59);
    if(d>=0) {
        Clip cut(skirt);
        for(int j=0;j<9;j++){
            double f=(j+.39)/9.;
            P start=mix(w-P{11.,1.71},r-P{3.24,-2.},f);
            P end=mix(l+P{-4.11,3.37},K+P{-.31,19.31},f);
            P bow=mix(start,end,.41)+P{-3.71,2.7};
            blade(start,bow,end,4.18,low);
            jet(start+P{1.71,.35},bow+P{2.11,.47},end+P{1.66,-.04},lit,1.17,.26);
        }
        if(d>=2){
            // The hem has folded back on the embroidered face. The nearer
            // rows of the pattern draw closer together as they turn away.
            for(int i=0;i<11;i++)for(int j=0;j<5;j++){
                double f=(i+.33+.43*(j%2))/11., u=(j+.62)/5.;
                P foot=f<.55?mix(l,lower,f/.55):
                    bez(lower,K+P{-13.43,27.06},K+P{1.24,13.71},r,(f-.55)/.45);
                P peg=mix(w-P{11.31,2.26},K-P{4.06,8.56},f);
                P q=mix(peg,foot,u)+P{-.93*sin(4.16*f+u),-.13};
                if((i+2*j)%4==0)rosette(q,.923,tint(dye,a.trim,.71),low,0,4,.41+.29*f);
                else disk(q,.218,shade(dye,1.37));
            }
        }
        Stroke hem(l);
        hem.Q(h+P{-11.39,13.39},lower,7).B(K+P{-13.43,27.06},K+P{1.24,13.71},r,9);
        pen(hem,low,9.76);pen(hem,gold,7.17);pen(hem,dye,5.21);pen(hem,a.trim,2.79);
        if(d>=2)for(int j=1;j<16;j++)disk(hem.p[j]+P{.08,-2.68},.263,pearl);
    }
    pen(skirt,walnut,.46);
    if(d>=1) {
        P a0=w-P{6.44,2.36};
        flyingHem(a0,8.61,21.51,a.sash,leaf,-12.31+.23*u.swing,.14,5,d);
        flyingHem(a0+P{4.79,.16},8.32,22.7,a.scarf,old,-6.38,.51*u.swing,7,d);
    }
}
inline void setAside(const Ease& u,int d){
    // His slippers keep their shape. We can see the worn insole now.
    auto& a=u.a;bool main=a.herald||a.friendOf;
    if(d<0&&!main&&a.id%3!=0)return;
    P o=u.p.hip+P{a.friendOf?-61.11:a.herald?-66.31:a.id==31000?-78.31:-45.7-11.3*rnd(a.id,47),10.31};
    if(!visible(o,46.))return;
    for(int k=0;k<2;k++) {
        Step s;s.sole=o+P{(3.13+3.17*rnd(a.id,33))*k,-7.84+8.16*k};
        s.tilt=(k==0?-.18:.106)+.22*sin(.84*a.id-.243*k);
        if(d<0){line(s.sole,s.sole+P{17.31,-2.31},0x613522,4.91);continue;}
        {Opacity sh(.29);ellipse(s.sole+P{6.1,-.11},15.6,2.54,0x51281a,0,0,s.tilt);}
        slipper(a,s,d,true);
        Place at(s.sole,1.,s.tilt);
        ellipse({-.39,-5.61},6.09,1.87,0x492527,tea,.41);
        ellipse({-.39,-5.47},5.11,1.23,0xba7537);
        jet({-5.06,-5.94},{-1.87,-7.41},{3.84,-5.76},0xeaab68,.53,.11);
    }
}
} // namespace muster
