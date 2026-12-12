#pragma once
#include "canopy.hpp"
#include "arms.hpp"
namespace muster {
using namespace ford;

enum class Service : uint8_t {
    lance, shield, bowman, colours, shade, trumpet, sweptHorn,
    horse, naubat, theHerald, theFriend
};
struct Duty {
    Service job;
    int id,side;
    double travel,pace,z,back,slope=.041;
    // A step across the page follows the projected tangent of the road.
    // This extra displacement belongs to the footprint alone, allowing the
    // figure to stay upright as a file widens or winds towards the gate.
    P drift{};
    void along(P d,double right){
        drift={std::clamp(d.x/right-1.,-.83,.53),std::clamp(d.y-slope,-.478,.478)};
    }
    bool riding()const{return job==Service::horse||job==Service::naubat;}
    bool sign()const{return job==Service::colours||job==Service::shade;}
    bool reed()const{return job==Service::trumpet||job==Service::sweptHorn;}
};
// The orders travel by eye. The relaxation which finally overtakes them
// starts at the wet shield and passes down each line, then up the bank.
struct Commands {
    double rally=0,call=0,march=0,duck=0,hit=0,halt=0,turn=0;
    double atEase=0,release=0,drop=0,joy=0,wet=0,delay=0,sweat=0,listen=0;
};
inline Commands respond(const Duty& m,double t){
    int n=m.id;
    bool west=m.side==RED;

    double az=rnd(n,62),ax=rnd(n,31);
    double behind=max(0.,m.back);
    double edge=sqrt(sq(.00111*(behind-158.))+sq((m.z+320.)*.00091));
    double arrival=min(4.61,edge);
    double worry=.055+.29*ax+.118*arrival;
    double signal=(west?42.20:44.)+worry;
    double brake=(west?59.04:60.20)+worry;
    double wet=(west?164.16:152.94)+worry+.00023*behind;
    double loose=175.82+(west?0.:.97)+min(4.12,2.42*pow(arrival,.71))+.38*(az-.5);
    Commands b;
    b.delay=arrival;b.atEase=loose;
    b.march=m.pace;
    double last=window(t,141.21+worry,141.83+worry,144.55+worry,146.41+worry);
    b.rally=window(t,signal-.12,signal+.42,brake-.15,brake+.7)+last;
    b.call=bell(t,signal-.34,signal+.33,signal+1.84)
          +bell(t,144.24+worry,144.79+worry,145.66+worry);
    b.halt=bell(t,brake-.03,brake+.26,brake+.94);
    b.duck=bell(t,wet-.04,wet+.256,wet+.98+.43*az)*max(.06,1.-behind*.00092);
    b.wet=step(wet-.06,wet+.29,t)*step(1100.,90.,behind)*(west?1.:.26);
    b.release=step(loose,loose+.81+.37*ax,t);
    b.drop=sag(t,loose+.06,.59+.36*az);
    b.joy=step(loose+.084,loose+.441,t)*(.31+.69*ax);
    // The few archers with a hand free brush the heat from their eyes.
    if(m.job==Service::bowman&&rnd(m.id,525)<.154){
        double begin=loose+.36+.77*rnd(n,126);
        b.sweat=window(t,begin,begin+.56,begin+1.06,begin+1.81);
    }
    b.turn=window(t,loose-.119,loose+.52,loose+1.4,loose+2.04);
    b.listen=bell(t,(west?86.12:89.91)+worry,(west?86.92:90.92)+worry,(west?88.41:92.2)+worry);
    if(t>140.72&&t<146.2){
        double dt=t-(west?141.54:142.375)-.028*ax;
        b.hit=(dt<0?step(-.154,0.,dt):step(.21,0.,dt))*last;
    }
    return b;
}
inline Thought listening(const Duty& m,const Commands& s,double t){
    int id=m.id;
    Thought e;
    e.awake=blinker(t,id)*(1.-.78*s.duck)*(1.-.49*s.joy);
    e.proud=.36+.23*rnd(id,84)+.37*s.rally-.31*s.release;
    e.brow=.18+.74*s.halt+.41*s.duck+.36*s.turn+.51*s.listen;
    e.wet=s.wet;e.glance=s.turn*(.7-rnd(id,74))*1.06;
    e.gaze=.43+.28*rnd(id,53)-.45*s.rally+.42*s.release;
    e.smile=s.joy;
    e.laugh=s.joy*rnd(id,81)*(.72+.28*sin(t*13.+id));
    if(m.reed())e.wind=.94*(window(t,9.91,10.14,11.51,11.82)
             +window(t,41.93,42.25,43.52,44.03)+window(t,43.81,44.09,44.81,45.17));
    e.wag=.23*sin(t*4.3+.793*id);
    return e;
}
struct Footman {
    Dress a;
    Commands s;
    Stance p;
    Thought e;
    Reach left,right;
    // upper/lower, left/right refer to the arms in the unmirrored drawing
    P lead,other;
    P point,heel;
    double angle=0,second=0,span=0,draw=0,shield=0,scarf=0,flag=0;
    bool shoulder=false;
};
// Move just one shoe. The other carries him while the files close up, and
// the heel of the moving foot rolls off the step before it can travel.
inline void collectFeet(Stance& p,const Duty& m,const Commands& b,double t) {
    if(t<b.atEase+.09)return;
    double q=rnd(m.id,87),a=rnd(m.id,19);
    int move=rnd(m.id,651)>.5?1:0;
    double begin=b.atEase+.199+.254*q,duration=.433+.227*a;
    double s=sat((t-begin)/duration);
    double rock=bell(t,begin-.127,begin+duration*.47,begin+duration*1.34);
    double land=kick(t,begin+duration-.022,17.,6.14);
    Step& f=p.foot[move];
    Step& support=p.foot[1-move];
    double direction=f.sole.x<support.sole.x?-1.:1.;
    double part=step(.02,.98,s);
    double spacing=m.sign()?24.1+8.1*q:14.21+19.31*a+7.64*(m.id%7==0);
    double advance=(support.sole.x+spacing*direction-f.sole.x)*part;
    double raise=(5.17+3.36*a)*sin(pi*s)*(.87+.13*cos(pi*s));
    double roll=direction*(.273*bell(s,.02,.29,.63)-.117*bell(s,.48,.81,1.));
    double x=f.sole.x+advance,pivot=roll>0?14.21:-5.71;
    f.ground={x,x*m.slope};
    f.sole=f.ground+P{pivot,-raise}-spin({pivot,0},roll);
    f.lift=raise;f.tilt=atan(m.slope)+roll;
    f.planted=s==0.||s==1.;
    f.ankle=f.sole+spin({0.,-7.18},f.tilt);
    p.hip.x+=.47*advance-direction*(4.19+2.47*q)*rock;
    p.hip.y+=1.13*rock+1.78*land-.64*part;
    p.twist-=direction*(.053*rock+.021*land);
    p.head+=.081*rock-.037*land;
    p.dip+=1.21*land;
    for(int k=0;k<2;k++){
        Step& u=p.foot[k];
        u.knee=limbJoint(p.hip+P{k?-2.7:1.64,0},u.ankle,44.,43.,-1.);
    }
}
inline Footman duty(const Duty& m,double t){
    Footman b;
    const int id=m.id;
    b.a=livery(id,m.side,m.sign()||m.reed());
    double stride=101.5+10.4*rnd(id,4);
    b.p=walk(t,id,m.travel,m.pace,stride,m.slope,m.drift);
    b.s=respond(m,t);b.e=listening(m,b.s,t);
    Stance& p=b.p; const Commands& s=b.s;
    double a=rnd(id,4),q=rnd(id,96),r=rnd(id,62),l=rnd(id,361);
    double stepper=sin(tau*p.cycle),swing=stepper*m.pace;
    double breath=sin(1.98*t+id),shake=sin(.94*id+3.87*t);
    double crowd=sin(.003*m.z-.002*m.back+t*3.71);
    b.scarf=.31*shake+.13*breath-.59*swing+.16*crowd;
    p.twist+=.039*(a-.5)+.064*s.rally-.048*s.halt+.093*s.duck+(.229*r-.079)*s.release;
    p.head+=.071*(q-.42)-.102*s.call-.136*s.halt+.19*s.duck-.076*s.listen+
             (.23*s.release-.141*s.turn)*(.63+1.13*l)-.188*s.joy*(1.+.32*shake);
    p.hip.y+=1.51*s.halt+4.07*s.duck+.63*s.rally+1.11*s.release;
    p.hip.x+=-1.68*s.halt-1.26*s.duck+1.41*s.rally+.16*swing;
    p.dip+=2.31*s.duck-1.11*s.halt+1.48*s.drop+1.35*s.joy*shake;
    // The shade is the first witness. Two inheld laughs pass through
    // his shoulders. The silk at the end of his pole catches up later.
    if(id==20){
        double gasp=bell(t,176.683,176.95,177.24)+.64*bell(t,177.23,177.47,177.77);
        p.dip-=1.74*gasp;p.head-=.104*gasp;
        b.e.awake*=1.-.68*gasp;b.e.brow+=.24*gasp;
        b.e.laugh=max(b.e.laugh,.76*gasp);
    }
    collectFeet(p,m,s,t);
    b.shield=20.1+6.66*r;
    P pulse=p.hip+P{0,88.42};
    bool flag=m.sign();
    if(m.job==Service::lance||flag){
        double march=.043*swing+.013*shake+.011*crowd;
        double axis=flag?-.01+.101*(r-.5):.041+.107*r;
        double ready=flag?.123:.593+.122*l;
        // The pikeman next to the shade takes his lance over the shoulder
        // instead of swinging the point across his neighbour's eyes.
        b.shoulder=flag||l<.524||id==6742;
        double easy=flag?-.13+.194*r:(b.shoulder?-.46+.28*r:1.12+.19*q);
        double trigger=.066*s.call-.122*s.halt+.10*s.duck;
        b.angle=mix(axis+march+ready*s.rally+trigger,easy+.029*breath,s.drop);
        if(id==20)b.angle=-.036+.034*shake+.035*swing+.037*crowd+.057*s.release
                               -.091*window(t,170.04,170.84,174.69,175.96)
                               +.066*bell(t,176.69,177.43,178.93);
        if(id==7343)b.angle-=.216*window(t,11.84,12.419,14.53,16.21);
        double high=m.job==Service::shade?241.:
               m.job==Service::colours?336.+54.*q:238.+45.*q;
        if(id==20)high=239.;
        if(id==21)high=408.;
        b.span=high;
        double along=112.46+9.46*q;
        double x=25.16+3.17*stepper*m.pace+4.63*r+5.13*s.rally-4.76*s.release;
        double y=-along-8.4-6.7*s.rally-1.97*swing-4.48*s.call+3.16*s.duck+5.66*s.release;
        b.lead=pulse+P{x,y};
        // At ease the butt meets the ground if the pike is held upright.
        P up=spin({0.,-1.},b.angle);
        double lowerY=(b.lead.x-along*up.x)*m.slope;
        if(b.lead.y-along*up.y>lowerY-1.08)b.lead.y=lowerY+along*up.y-1.08;
        b.point=b.lead+up*(high-along);
        b.heel=b.lead-up*along;
        b.flag=.48+.413*m.pace+.12*sin(.97*t+id)-.17*s.release;
        if(flag){
            b.other=b.lead-up*(25.54+2.16*r);
            b.right=reach(p,true,b.lead,b.angle-.06);
            b.left=reach(p,false,b.other,b.angle-.11);
        }else{
            b.other=p.body({14.1+2.16*shake+9.8*s.rally-8.61*s.release,-14.8-8.66*s.rally+10.89*s.drop-5.33*q+5.74*swing});
            b.right=reach(p,true,b.other,-.22);
            b.left=reach(p,false,b.lead,b.angle-.06);
        }
    }else if(m.job==Service::bowman){
        double tense=s.rally*(1.-.36*l);
        b.angle=.25+.14*a+.067*swing-.338*tense-.146*s.halt+
                   (.23+.19*l)*s.drop+.056*breath;
        b.lead=p.body({30.62+2.15*swing+16.46*tense,-25.61-28.89*tense+1.27*shake+7.11*s.release});
        b.draw=.117+.622*tense;
        P drawHand=b.lead+spin({mix(-20.7,-50.46,b.draw),-1.47},b.angle);
        b.other=mix(p.body({8.42+3.61*swing,-8.64-1.81*swing}),drawHand,step(.045,.55,tense));
        if(s.sweat>0){
            double w=s.sweat, pass=step(.69,1.16,t-s.atEase-.77*rnd(id,126));
            p.head+=.124*w;b.e.awake*=1.-.94*w;
            P temple=p.ear()+spin({10.8-8.62*pass,-4.71+1.41*pass},p.head);
            // Bend the path round the chest. His sleeve skims the forehead
            // from the outside of the brow back towards his ear.
            b.other=mix(b.other,temple,w)+P{81.6*w*(1.-w),0};
        }
        b.left=reach(p,false,b.lead,b.angle+.17);
        b.right=reach(p,true,b.other,.33-1.17*s.sweat,1.);
    }else if(m.reed()){
        double toot=b.e.wind;
        b.angle=mix(.19+.09*shake,-.19,toot)+.61*s.drop;
        b.point=p.mouth(b.e)+P{.36,0};
        b.point+=P{6.14-4.36*s.release,25.41+6.67*s.release}*(1.-toot);
        b.lead=b.point+vec(b.angle)*34.46;
        b.other=b.point+vec(b.angle)*12.47;
        b.left=reach(p,false,b.lead,b.angle);
        b.right=reach(p,true,b.other,b.angle+.16);
    }else{
        double slash=s.hit;
        b.angle=-.72-.29*a-.72*s.rally+.144*swing+.044*breath+
                  .29*s.duck-.13*s.halt+1.21*slash;
        b.angle=mix(b.angle,1.17+.24*r,s.drop);
        b.lead=p.body({24.+4.16*swing+5.28*q+7.24*s.rally-9.8*s.drop,
                         -36.41-14.71*s.rally+11.15*slash+22.36*s.drop+3.44*swing});
        b.other=p.body({8.18+6.43*a+20.57*s.rally-6.27*swing-5.71*s.release,
                         -13.11-15.47*s.rally-3.13*slash+11.18*s.drop});
        b.left=reach(p,false,b.lead,b.angle+1.17,1.);
        b.right=reach(p,true,b.other,-.16);
    }
    return b;
}
} // namespace muster
