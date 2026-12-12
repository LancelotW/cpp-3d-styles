#pragma once
#include "banks.hpp"
namespace muster {
using namespace ford;
struct BareLeg {
    P thigh,knee,ankle,heel,crossing;
    double level=0,pitch=0,kick=0;
    P foot(P p)const{return heel+spin(p,pitch);}
};
struct Ease {
    Dress a;Stance p;Thought e;BareLeg legs[2];
    Reach far,near;
    P seat,prop;
    Trumpet horn;
    double t,nudge=0,jerk=0,swing=0,fidget=0,glad=0,recoil=0;
    int pose=0;
};
inline BareLeg dangling(double t,const Stance& p,int id,int index,double pitch){
    bool near=index==1,solo=id==11,friendship=id==12;
    double k=rnd(id,11+index),w=rnd(id,312);
    double u=1.16*t+id*.17+index*1.54,v=2.47*t+index*3.26+.43*id;
    double beat=fract(.2461*t+rnd(id,index,441));
    double flick=bell(beat,.348,.427,.568);
    double flap=.55*bell(beat,.58,.61,.66);
    double turn=(near?.47:.23)*(flick+flap)*(.68+.27*w);
    double rise=0;
    if(solo&&near){
        turn=bell(t,190.394,190.76,191.214);
        rise=bell(t,190.397,190.71,191.173);
    }else if(solo){
        turn=.23*bell(t,190.11,190.51,191.41);
    }else if(friendship){
        turn=(near?.39:.67)*bell(t,190.918,191.174,191.543);
        rise=turn;
    }
    double tilt=.117*sin(v)+.18*cos(u);
    BareLeg a;
    a.thigh=p.hip+P{near?-2.21:2.67,near?2.04:-2.96};
    a.kick=turn;
    a.level=(near?7.13:-7.7)*pitch+.52*sin(u*.73+v);
    a.pitch=.063+.156*tilt-.21*turn-.15*rise;
    double along=mix(24.21,36.51,k)+(near?6.57:0)+5.33*sin(u)+1.25*cos(v);
    if(solo)along=near?37.04+1.21*sin(u):21.21+1.63*sin(u);
    if(friendship)along=near?42.04+2.17*sin(u):22.37+3.71*cos(u);
    a.heel={along+18.*turn,a.level+9.31+3.26*sin(v)+1.12*cos(u)-12.47*turn-5.46*rise};
    a.ankle=a.foot({1.14,-7.61});
    a.knee=limbJoint(a.thigh,a.ankle,42.73,42.2,-1.);
    // The ring round the ankle stays on the water plane, even as the toes
    // break it. It is deliberately less eager than the moving foot.
    double dy=a.heel.y-a.knee.y;
    double k0=dy>0.?sat((a.level-a.knee.y)/dy):1.;
    a.crossing=mix(a.knee,a.ankle,k0);
    a.crossing.y=a.level;
    return a;
}
inline void ankleAndFoot(const Dress& a,const BareLeg& leg,int d,bool near,bool wet){
    P q=leg.ankle,h=leg.heel,p=leg.knee;
    P dir=(q-p).unit(),side=dir.perp();
    C base=shade(a.skin,near?1.:.81);
    C ink=0x5c2a20,light=shade(base,1.23),dark=shade(base,.72),shade2=shade(base,.52);
    if(wet){
        base=tint(base,0x49a89b,.62);ink=0x326668;
        light=tint(light,0x9ed2b4,.62);dark=tint(dark,0x347677,.69);shade2=0x345d5c;
    }
    if(d<=-1){
        line(p,q,base,10.61);
        line(q,h,base,7.84);line(h,leg.foot({15.31,-1.38}),base,6.74);return;
    }
    // Continuous outline from the bent knee, over the instep, round the
    // ball of the foot and up the Achilles tendon.
    auto F=[&](double x,double y){return leg.foot({x,y});};
    Stroke calf(p-side*6.97);
    calf.B(mix(p,q,.37)-side*6.11,mix(p,q,.73)-side*2.52,q-side*3.29,7)
        .B(q-side*3.39+dir*3.11,F(7.94,-5.61),F(11.37,-5.14),6)
        .Q(F(14.04,-4.72),F(16.78,-4.04),5)
        .Q(F(20.72,-4.86),F(20.11,-2.07),6)
        .Q(F(19.37,-.39),F(15.37,-.44),5)
        .Q(F(11.74,.38),F(8.26,-.81),5)
        .Q(F(4.91,-1.72),F(1.21,.03),6)
        .B(F(-3.07,1.06),F(-5.54,-1.18),q+side*3.52,7)
        .B(mix(p,q,.59)+side*4.03,mix(p,q,.27)+side*9.16,p+side*6.43,9);
    paint(calf,base,ink,.58);
    jet(p+side*5.14,mix(p,q,.54)+side*6.24,q+side*2.93,dark,3.51,.8);
    jet(p-side*4.91,mix(p,q,.49)-side*3.36,q-side*2.31,light,1.62,.52);
    if(d>=1){
        jet(mix(p,q,.26)-side*2.18,mix(p,q,.57)-side*2.51,q+side*.33,dark,.49,.18);
        jet(mix(p,q,.49),mix(p,q,.77)+side*1.36,q+side*1.81,light,.71,.11);
        for(int k=0;k<6;k++){
            P x=mix(p,q,.41+.401*rnd(a.id,3,k))+side*(rnd(a.id,7,k)*3.6);
            jet(x,x+dir*.73,x+dir*1.61-side*.29,shade2,.163,.048,3);
        }
    }
    Place along(h,1.,leg.pitch);
    if(near&&!wet&&d>=1){
        jet({2.11,-5.17},{5.23,-5.39},{8.18,-4.66},light,.42,.07,5);
        arc({1.72,-6.47},{2.31,0},{0,1.64},-.43,1.69,light,.34,5);
    }
    jet({-2.83,-2.26},{.69,.63},{4.36,-2.41},dark,1.61,.31);
    jet({3.75,-7.17},{7.17,-4.37},{13.63,-4.31},light,1.16,.21);
    arc({1.04,-5.83},{1.32,0},{0,1.47},-.46,2.23,dark,.37,6);
    if(d>=1){
        for(int k=0;k<4;k++){
            double y=-3.87+k*.69,x=17.36-k*.66;
            jet({x-2.91,y-.41},{x-.06,y+.21},{x+.79,y+.38},ink,.27,.07,4);
            ellipse({x+.13,y-.24},.96,.31,light);
        }
        jet({1.34,-4.27},{4.79,-1.74},{9.87,-2.76},dark,.39,.109);
    }
}
inline void breeches(const Dress& a,const BareLeg& leg,int d,bool near){
    P knee=leg.knee,hip=leg.thigh;
    P dir=norm(knee-hip),n=dir.perp();
    P shin=norm(leg.ankle-knee),r=shin.perp();
    P turn=knee+shin*(10.1+.74*sin(a.id)),bow=turn+shin*1.31;
    C cotton=near?a.pants:shade(a.pants,.831),dark=shade(cotton,.746),light=shade(cotton,1.3);
    if(d<0){
        line(hip,knee,cotton,19.44);line(knee,bow,cotton,14.07);
        line(bow-r*6.41,bow+r*6.34,dark,2.34);return;
    }
    Stroke legging(hip-n*8.34);
    legging.B(mix(hip,knee,.67)-n*11.79,knee-n*10.17,knee+dir*4.42-n*6.71,7)
         .B(knee+dir*9.57-n*1.54,turn-r*7.16-shin*6.31,turn-r*6.47,7)
         .Q(turn+shin*3.14,turn+r*7.56,6)
         .L(knee+shin*7.14+r*7.07)
         .Q(knee+n*8.74-dir*1.04,hip+n*9.61,7);
    paint(legging,cotton,walnut,.61);
    jet(hip-n*6.27,mix(hip,knee,.69)-n*10.21,knee-n*6.31,light,1.97,.62);
    jet(hip+n*7.54,knee+n*7.6-dir*8.77,knee+shin*6.78+r*5.46,dark,4.18,.83);
    for(int j=0;j<4;j++){
        P v=turn-shin*(j*1.81+.4);
        Stroke fold(v-r*(7.48+.63*sin(j)));fold.Q(v+shin*2.73,v+r*(7.11+.88*sin(j+.56)),5);
        pen(fold,j==0?walnut:dark,2.79);
        pen(fold,j%2?cotton:light,1.96);
    }
    if(d>=1) {
        jet(knee-n*7.47,knee+n*3.76-dir*7.34,turn+r*6.83-shin*5.86,dark,.36,1.31);
        jet(knee-dir*7.21-n*6.89,knee-dir*8.61,turn+r*5.17,shade(cotton,.62),.52,.187);
        jet(knee+dir*4.53-n*3.41,knee+dir*7.91,turn-r*4.87-shin*3.16,light,1.41,.18);
        for(int i=0;i<6;i++){
            P at=turn+r*(-6.76+2.41*i);
            jet(at-shin*2.11,at-r*1.31,at+shin*.77,dark,.36,.19,4);
        }
    }
}
inline void lipRing(P q,double size,double age,int id,int d){
    double s=size;P r={s,0},a={0,.19*s};
    double o=.31*sin(id+4.*age);
    arc(q,r,a,3.28+o,5.89+.31*o,0x286364,d>=1?.74:1.19,10);
    arc(q,r,a,.29+o,1.74+.13*o,riverWhite,d>=1?.9:1.24,7);
    arc(q,r,a,2.16+o,2.94,riverGlass,d>=1?.86:1.07,6);
    if(d>0){
        arc(q,r*1.09,a*1.13,3.54,5.06+o,0xc3e4d0,.49,7);
        for(int j=0;j<5;j++)disk(q+r*cos(j+.117*age)+a*sin(j+.117*age),.266,pearl);
    }
}
inline void wetLeg(const Dress& a,const BareLeg& leg,int d,double t,bool near,bool mirror) {
    double y=leg.level;P w=leg.crossing;
    if(d<0){
        line(leg.knee,w,a.skin,10.04);
        line(w,leg.foot({16.,-1.6}),tint(a.skin,0x438d80,.67),7.93);
        if(!mirror&&d==-1)lipRing(w,9.3+2.61*leg.kick,t,a.id,d);
        breeches(a,leg,d,near);return;
    }
    Stroke edge;double step=144./14;
    for(int j=0;j<=14;j++)edge.L({-33.+j*step,y+.66*sin(t*4.71+j*1.74+a.id)});
    if(!mirror){
        Stroke below=edge;below.L({112,55}).L({-33,56});
        Clip c(below);
        Place wet(P{1.16,.7});ankleAndFoot(a,leg,d,near,true);
    }
    {
        Stroke above=edge;above.L({112,-80}).L({-33,-80});
        Clip c(above);
        ankleAndFoot(a,leg,d,near,false);
    }
    if(!mirror){
        double ringSize=6.73+4.03*leg.kick+2.18*cos(t*2.73+a.id);
        lipRing(w,ringSize,t,a.id,d);
        if(d>=1) {
            double u=fract(t*.773+.317*a.id+.471*int(near));
            Opacity wave(.81-.67*u);
            lipRing(w+P{u*4.61,.26},ringSize+18.6*u,t+u,a.id+7,d);
        }
    }
    breeches(a,leg,d,near);
}
} // namespace muster
