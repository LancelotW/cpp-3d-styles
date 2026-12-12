#pragma once
namespace cranes { namespace relief {
// An occasional near-invisible breath and a much quicker double blink.
inline double span(double u,double a,double b){return lim((u-a)/(b-a));}
inline double through(double x,double a,double b,double c,double d){return sm(a,b,x)*(1-sm(c,d,x));}
inline double lift(double x,double a,double b){return std::sin(pi*span(x,a,b));}
inline double blink(double t,double beat,double len=.20){return through(t,beat-.37*len,beat,beat+.1*len,beat+.65*len);}
inline double lilt(double t){return .57*std::sin(1.86*t)+.32*std::sin(3.41*t)+.11*std::sin(6.73*t);}
inline Pose printPose(int id, bool pair, bool flawed=false){
    Pose p;p.body.x+=540*id;p.id=id;
    if(pair){
        if(!id){
            p.dir=1;p.head={126,-353};p.neck={85,-220};p.tipIn={86,-324};p.billAngle=.302;
            p.legsX[0]=-68;p.legsX[1]=12;
        }else{
            p.head={105,-263};p.neck={45,-169};p.tipIn={62,-248};p.neckIn={136,-131};p.billAngle=-.341;
            p.body.y=643;p.angle=.095;p.legsX[0]=-5;p.legsX[1]=77;p.wind=.35;p.ruffle=1.1;
        }
    }else if(id&&flawed){p.eyes=.042;}
    return p;
}
inline void foldHead(Pose&p,Pt target,Pt bend,Pt approach,Pt base,double tilt,double f){
    p.head=lerp(p.head,target,f);p.neck=lerp(p.neck,bend,f);
    p.tipIn=lerp(p.tipIn,approach,f);p.neckIn=lerp(p.neckIn,base,f);
    p.billAngle=mix(p.billAngle,tilt,f);
}
inline void breath(Pose&p,double t,double gain){
    double w=lilt(t);
    p.wind+=gain*(lilt(.937*t)+.13*std::sin(12*t));p.ruffle+=gain*lilt(t+3.1)*.33;
    p.head=p.head+Pt{3.74*lilt(t-.6),2.55*w}*gain;
    p.tipIn=p.tipIn+Pt{3.19*lilt(t-.4),2.2*w}*gain;
    p.neck=p.neck+Pt{2.*lilt(t+.1),1.4*w}*gain;
    p.billAngle+=gain*(.016*w+.013*std::cos(2.6*t));
}
inline void step(Pose&p,int leg,Pt from,Pt to,double t,double start,double end,double h,double sweep){
    double x=span(t,start,end),a=sm(.04,.94,x),high=std::pow(std::max(0.,std::sin(pi*x)),.93);
    Pt loc=lerp(from,to,a);loc.y-=h*high*(1.14-.31*x);
    loc.x+=p.dir*sweep*high*std::sin(pi*(x-.56));
    p.plant(leg,loc,1.56*std::pow(std::max(0.,std::sin(pi*sm(0,.88,x))),.85)*(1.28-.56*x));
}
inline void song(Pose&p,double x,double length,bool small){
    double t=x/length;
    double windup=through(t,-.63,-.04,.84,1.6),fling=lift(t,-.21,.22);
    double voice=through(t,-.032,.07,.8,1.);
    p.call=voice;p.gape=(small?.18:.251)*voice*(.98+.086*std::sin(43*x)+.037*std::sin(98*x))+.022*fling;
    double hold=std::sin(23*x)*voice;
    foldHead(p,small?Pt{116,-372}:Pt{133,-391},small?Pt{96,-235}:Pt{118,-239},
        small?Pt{112,-325}:Pt{132,-333},small?Pt{132,-131}:Pt{147,-123},
        small?-.587:-.955,windup);
    p.head.y-=7*fling+1.35*voice+.49*hold;
    p.billAngle+=windup*.019*std::cos(4*x)+.008*hold-.058*fling;
    p.head.x+=5*lift(t,.25,1.19);p.neck.x+=2*hold;
    p.eyes*=1-.43*voice-.42*blink(t,.28);
}
inline Pose solitary(double t){
    Pose p=printPose(0,false);
    double m=sm(-.98,1.49,t),n=sm(.85,2.93,t),k=sm(2.19,4.49,t);
    double w=lift(t,-.08,1.08)+lift(t,1.30,2.46)+lift(t,2.72,3.98);
    double load=lift(t,1.02,1.35)+lift(t,2.41,2.82)+lift(t,3.88,4.33);
    p.body.x=1097.-170*m-116*n-119*k;
    p.body.y=619.-9.7*w+5.8*load-4*lift(t,4.56,6.36);
    p.angle=.016+.047*w-.021*load-.052*sm(3.27,4.92,t)+.025*sm(6.71,7.54,t);
    if(t<2.6)step(p,0,{1121,920},{886,920},t,-.05,1.05,59,26);
    else step(p,0,{886,920},{670,920},t,2.73,3.92,64,24);
    step(p,1,{1010,920},{760,920},t,1.37,2.44,72,28);
    double walk=1-sm(3.74,4.61,t);
    foldHead(p,{166,-282},{97,-204},{116,-274},{148,-114},.229,.81*walk);
    p.head.x+=walk*(17*w-7*load);p.head.y+=walk*(4*w+7*load);
    p.tipIn.x+=walk*(8*w-4*load);p.neck.x+=7*walk*w;p.billAngle+=.041*load;
    p.eyes=1-blink(t,1.81)-blink(t,4.23,.17)-blink(t,6.37,.3);
    breath(p,t,.99);song(p,t-5.10,1.14,false);
    // The bill stays poised, listening, long after the call has died.
    foldHead(p,{147,-350},{105,-229},{113,-334},{142,-117},-.2,through(t,6.29,6.92,7.73,8.46));
    return p;
}
inline Pose awaken(double t,int id){
    Pose p=printPose(id,false,true);
    if(!id)return p; // Ordinary dry ink until the new impression speaks.
    double stir=sm(3.21,3.53,t),s=sm(3.46,5.80,t),r=sm(5.19,6.54,t);
    double shake=through(t,3.24,3.65,5.47,6.12);
    p.eyes=mix(p.eyes,1.,stir)*(1-.43*blink(t,3.75,.14)-.87*blink(t,6.29,.22));
    p.head.y-=2.6*lift(t,3.2,3.6);
    foldHead(p,{98,-365},{72,-221},{64,-349},{124,-137},-.086,s);
    p.head.x+=shake*(2.1*std::sin(13.2*t)+1.23*std::sin(27*t));p.neck.x+=1.41*shake*std::cos(13.2*t);
    p.body.x-=20*r;p.body.y+=-6*lift(t,5.03,5.91)+4.6*lift(t,5.88,6.46);
    step(p,0,{1236,920},{1108,920},t,5.03,5.93,37,10);
    p.plant(1,{1156,920});
    // Let the foot nearest us actually take the load.

    p.angle=-.071*s+.048*r;
    breath(p,t,sm(3.2,6.62,t)*.72);p.ruffle+=shake*.72;
    return p;
}
inline Pose listen(double t,int id){
    Pose p=awaken(7,id);
    if(id){
        breath(p,t,.79);song(p,t-1.90,.82,true);
        p.eyes*=1-blink(t,3.96)-blink(t,5.47);return p;
    }
    const double clock=t;
    t-=.30*(1.-sm(2.34,3.26,t)); // Hold through the first syllable, then catch up within the turn.
    double snap=sm(2.08,2.27,t),rise=sm(2.11,2.43,t),shift=sm(2.34,2.94,t),lean=sm(3.34,4.79,t);
    // At 42.90 the little bird calls. Leave just enough dead air to hear it.
    if(t<2.04)return p;
    p.billAngle+=.042*sm(2.04,2.28,t);
    breath(p,t,.94*sm(2.04,2.36,t));
    p.eyes=1-blink(t,2.24,.14)-blink(t,4.13,.14)-blink(t,6.61,.23);
    p.head.x+=15*lift(t,2.08,2.34);p.head.y-=16.8*rise;
    p.billAngle+=-.18*snap+.057*rise;
    p.look=std::cos(pi*sm(2.24,2.82,t));
    foldHead(p,{-54,-344},{51,-243},{-19,-339},{143,-124},.127,shift);
    foldHead(p,{-85,-307},{28,-225},{-37,-312},{139,-118},.056,lean);
    p.billAngle*=.13+.87*std::abs(p.look);
    p.billAngle+=.071*sm(5.7,6.25,t)-.048*sm(6.5,6.8,t);
    p.head.y-=13.2*lift(t,2.3,3.04);p.head.x+=2.1*lilt(t+.21)*lean;
    p.wind+=.43*lift(t,2.22,2.84);p.ruffle+=3.15*through(t,2.04,2.44,2.77,3.72);
    p.neck.x+=3.83*std::sin(t*2.5)*lean;
    // One answer, lower in register. Even on mute it should be a conversation.
    const double q=clock-3.25, sound=through(q,-1./24.,.125,19./24.,25.5/24.);
    const double arch=through(q,-.15,.18,.73,1.26);
    p.gape+=.216*sound*(.97+.047*std::sin(22*q)+.032*std::sin(53*q));
    p.call+=sound; p.billAngle-=.237*arch+.006*sound*std::sin(30*q);
    p.head.y-=13.5*arch+sound*1.14*std::sin(21*q);p.head.x+=3.4*arch;
    p.tipIn.y-=7.*arch; p.neck.x+=5.*arch;
    p.eyes*=1.-.28*sound-.3*blink(q,.31,.21);
    return p;
}
inline Pose invite(double t,int id){
    Pose p=printPose(id,true);
    double tau=t-(id?3.07:0), x0=id?1260.:540.,walk=sm(.21,1.44,tau);
    double s1=lift(tau,.18,.78),s2=lift(tau,.89,1.36);
    p.body.x=x0+p.dir*45*walk;p.body.y+=-5.6*s1-7*s2;
    double sign=p.dir;
    step(p,0,{x0-sign*52,920},{x0+sign*45,920},tau,.18,.78,25,9);
    step(p,1,{x0+sign*8,920},{x0+sign*95,920},tau,.89,1.36,30,9);
    breath(p,t+id*.38,.86);
    double begin=id?4.29:1.46,low=id?4.9:2.15;
    double bow=sm(begin,low,t);
    // The first bird holds an unacknowledged bow. Its partner almost starts
    // twice, looking at the stem before finally lowering its head.
    if(!id)bow*=1-.41*sm(2.53,3.59,t)-.59*sm(5.18,6.49,t);
    else bow*=1-sm(5.38,6.91,t);
    double maybe=id?( .14*lift(t,2.64,3.14)+.10*lift(t,3.51,3.9)):0;
    double f=bow+maybe;p.bow=f;
    p.body.y+=f*(id?32.:48.);p.angle+=f*(id?.22:.282);
    double tilt=id?.817:1.02;
    foldHead(p,id?Pt{238,19}:Pt{254,48},id?Pt{179,-151}:Pt{194,-129},id?Pt{242,-100}:Pt{267,-87},id?Pt{116,-149}:Pt{117,-148},tilt,f);
    double wait=through(t,2.14,2.42,4.5,5.72);
    if(!id){
        p.head.y+=4.3*wait*lilt(t*1.7);p.billAngle+=.036*wait*lilt(t*2.23);
        p.gape=.061*through(t,1.82,2.04,2.12,2.28)+.035*through(t,2.13,2.28,5.52,5.79)+.13*lift(t,5.62,6.03);
    }else{
        p.billAngle+=.21*wait;p.head.x+=11*wait;p.neck.x+=2.7*wait;
        p.eyes*=1-blink(t,2.42,.3)-blink(t,3.19,.16);
        p.gape=.127*through(t,6.16,6.32,6.38,6.54)+.032*through(t,6.37,6.53,7.27,7.57)+.106*lift(t,7.31,7.63);
        p.head.y+=9.56*lift(t,6.36,6.82);p.billAngle+=.161*through(t,6.22,6.43,6.61,7.13);
    }
    p.eyes*=1-blink(t,id?4.9:2.2,.26)-blink(t,id?6.61:5.79,.2);
    p.ruffle+=.88*f+.32*wait;p.wind+=.3*f;
    p.wingOpen=.052*f+.035*lift(t,6.45,7.45);
    return p;
}
} }
#include "crane_dance.h"
namespace cranes { namespace relief {
inline Pose pose(const char* s,double f,int id){
    double t=f/24.;
    if(is(s,"C"))return printPose(id,false,true);
    if(is(s,"D")||is(s,"title"))return printPose(id,true);
    if(is(s,"alone"))return solitary(t);
    if(is(s,"stain"))return awaken(t,id);
    if(is(s,"answer"))return listen(t,id);
    if(is(s,"invitation"))return invite(t,id);
    if(is(s,"dance"))return dance(t,id);
    if(is(s,"air"))return air(t,id);
    if(is(s,"settle"))return settle(t,id);
    return printPose(id,false);
}
} }
