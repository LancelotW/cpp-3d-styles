#pragma once
#include "reeds.hpp"
namespace wing {
using namespace ford;
constexpr C garnet=0x881b10,ruby=0xe72d17,verm=0xf04b1c,condensed=0x402125;
inline void spine(double t,double sway,double inAir){
    // Ten links including the very short terminal ring. The rise
    // travels down the abdomen from its joint with the thorax.
    P a={-.21,.105};
    double lengths[]={.24,.389,.547,.607,.657,.672,.612,.537,.304,.171};
    double widths[]={.134,.114,.085,.078,.073,.071,.072,.091,.108,.071};
    for(int i=0;i<10;i++){
        double u=i*.1,phi=pi+.088-.195*u+.78*sway+.13*sway*u+
            .023*sin(5.7*t-6.2*u)+.133*inAir*cos(13*t-5.1*u);
        double d=lengths[i],w=widths[i];
        Place turn(a,1,phi);
        // The saddle and seams wrap around the red, pin-like joints.
        Stroke s(P{-.029,-.97*w});s.B({d*.39,-.9*w},{d*.61,-.74*w},{d,-1.01*w})
            .Q({d+.027,0},{d-.006,1.021*w}).B({d*.72,.923*w},{d*.24,.864*w},{-.03,1.03*w})
            .Q({-.069,0},{-.029,-.97*w});
        ford::paint(s,i==1||i==8?verm:ruby,condensed,.021);
        ribbon({.01,-w*.728},{d*.37,-w*.68},{d*.78,-w*.56},{d,-w*.87},garnet,.046);
        ribbon({.047,w*.584},{d*.22,w*.60},{d*.37,w*.51},{d*.748,w*.555},i==8?leaf:0xffaf65,.016);
        line({d-.048,w*.72},{d-.048,-w*.876},lac,.018);
        line({d-.028,w*.72},{d-.028,w*.16},i%2?gilt:ochre,.019);
        disk({d*.78,.015},.015,carbon);
        if(i==9)for(int j:{-1,1}){
            Stroke cl(P{d,.048*j});cl.Q({d+.107,.112*j},{d+.17,.017*j});
            taper(cl,carbon,.052,.012);
        }
        a+=vec(phi)*d;
    }
}
inline void shoulder(double t){
    Stroke shell(P{-.38,.078});
    shell.B({-.37,-.16},{-.116,-.293},{.17,-.29}).Q({.321,-.304},{.389,-.183})
      .B({.509,.046},{.303,.24},{.064,.238}).Q({-.269,.251},{-.38,.078});
    ford::paint(shell,verm,carbon,.035);
    ford::paint(Stroke({-.359,.143}).Q({-.085,.316},{.282,.192}).L({.398,.052})
           .B({.237,.11},{-.012,.069},{-.359,.143}),garnet);
    for(int i=0;i<3;i++){
        double x=i*.19-.294;
        Stroke s(P{x,.12});s.Q({x+.213,-.072},{x+.218,-.266-.026*(i==1)});
        taper(s,carbon,.014,.065);
        Stroke g(P{x+.045,.091});g.Q({x+.233,-.064},{x+.24,-.191});
        pen(g,i==2?gold:0xfed589,.024);
    }
    disk({-.225,.003},.039,gold);disk({-.243,-.013},.011,white);
    ribbon({.19,-.14},{.35,-.16},{.4,-.142},{.463,-.09},ink,.129);
    line({.29,-.151},{.449,-.138},coral,.036);
}
inline void head(double look,double t){
    Place joint({.436,-.097},1,look);
    ellipse({.122,-.067},.223,.188,0x99201c,carbon,.036,-.38);
    ellipse({.128,-.099},.176,.149,sindur);
    for(int i=0;i<2;i++){
        P p={.259-i*.103,-.166-.02*i};
        Stroke h(p);
        h.L(p+P{.112,-.189}).Q({.39+.044*i,-.443},{.493+.091*i,-.478+look*.17});
        taper(h,ink,.028,.012);
        disk(h.p.back(),.016,ink);
    }
    // Ivory lower face, copper eye with a dark transverse band.
    ellipse({.235,.102},.147,.124,ochre,ink,.029,-.19);
    ribbon({.292,.079},{.36,.121},{.37,.142},{.322,.191},carbon,.029);
    blade({.22,.101},{.29,.14},{.393,.103},.036,gold);
    ellipse({.131,-.031},.206,.203,0x3c231b,carbon,.034);
    ellipse({.122,-.043},.193,.182,0xaf311d);
    ellipse({.108,-.071},.168,.146,0xd9552a);
    ellipse({.099,-.095},.154,.114,0xfd9a3a);
    ellipse({.106,-.113},.126,.078,0xecbb64);
    for(int k=0;k<4;k++)for(int i=0;i<7;i++){
        double x=(i-3)*.041+((k%2)-.5)*.012;
        disk({.112+x,k*.046-.102+sq(x)*1.77},.008,tint(0xb44a25,claret,k*.25));
    }
    ellipse({.204+.008*cos(11*t),-.048},.044,.083,carbon,0,.01,.223);
    arc({.107,-.051},{.155,0},{0,.137},3.439,5.026,glint,.023,12);
    disk({.18,-.146},.039,pearl);disk({.216,-.101},.018,white);
    ellipse({.17,.144},.058,.021,verm);
}
inline void foot(double t,int choice,bool far,double air,P chest,double slope,double action){
    // End of the tarsus is planted on the perch in contact space. The
    // rotated thorax gives us the coxa. Pick one of the two knees.
    int j=choice-1;
    double side=far?1:-1;
    P coxa=chest+spin({.174*j+.04,.142},action);
    P pad=vec(slope)*(.43*j+side*.080+.063);
    double d=step(.15,1.,air);
    P target=chest+spin({.34*j-.099,.387-.104*abs(j)},action);
    pad=mix(pad,target,d);
    P axis=pad-coxa;
    double k=choice==2?.196:choice==1?.159:.223;
    P knee=mix(coxa,pad,.39)+axis.perp().unit()*(k*(far?.79:1.)*(choice==0?1.:-1.));
    knee+=P{-.012,.013}*(air*sin(t*38.-side*choice));
    C tone=far?0x7b4125:carbon;
    Stroke femur(coxa);femur.Q(mix(coxa,knee,.45)+P{0,-.02},knee);
    taper(femur,tone,.059,.029);
    disk(knee,.0255,tone);
    P pivot=mix(knee,pad,.84)+P{-.024,.003};
    taper(Stroke(knee).L(pivot),tone,.036,.021);
    Stroke wrist(pivot);wrist.Q(pad+P{-.041,-.025},pad).L(pad+P{.066,.026}).L(pad+P{.079,-.02});pen(wrist,tone,.020);
    if(!far){
        line(mix(coxa,knee,.52)+P{0,-.012},mix(coxa,knee,.883)+P{0,-.012},brass,.011);
        for(int i=0;i<4;i++){
            P q=mix(knee,pivot,.23+.159*i);
            line(q,q+P{.035,-.007},carbon,.008);
        }
    }
}
inline void paint(const View& v,P perch,double angle){
    if(v.t>7&&v.t<202)return;
    double t=v.t;
    Wake q=path(t);
    if(!visible(perch+q.pos,6.2))return;
    double slope=atan2(sin(angle),cos(angle));
    if(slope>pi*.5)slope-=pi;if(slope< -pi*.5)slope+=pi;
    double air=step(.004,.53,q.pos.len());
    P axis=vec(slope);
    P chest=axis.perp()*(-.581+q.pressure+.009*cos(t*9.65));
    if(air>0)chest=mix(chest,{0,-.59+q.pressure},air);
    Place flight(perch+q.pos,q.z);
    double posture=.304*slope*(1-air)+q.pitch+q.lean;
    for(int j=0;j<3;j++)foot(t,j,true,air,chest,slope,posture);
    {
        Place on(chest,1,posture);
        fan(t,-1,q.whir,q.sweep);fan(t,-2,q.whir,q.sweep);
        spine(t,q.tail,q.whir);
        shoulder(t);
        head(q.look,t);
    }
    for(int j=0;j<3;j++)foot(t,j,false,air,chest,slope,posture);
    {
        Place on(chest,1,posture);
        fan(t,1,q.whir,q.sweep);fan(t,2,q.whir,q.sweep);
        for(int i=0;i<2;i++)ellipse({-.037+i*.236,-.216},.061,.035,leaf,ink,.014,-.28);
    }
}
}
