#pragma once
#include "../api.hpp"

namespace giants {
using namespace ford;
struct Mark {
    double t,x,v=0;
};
inline double track(double s,std::initializer_list<Mark> list){
    const Mark* b=list.begin();
    if(s<b->t)return b->x+(s-b->t)*b->v;
    for(++b;b!=list.end();++b){
        const Mark&a=b[-1];
        if(s<=b->t){
            double h=b->t-a.t,u=(s-a.t)/h,v=1-u;
            return mix(a.x,b->x,u*u*(3-2*u))+h*u*v*(v*a.v-u*b->v);
        }
    }
    return b[-1].x+(s-b[-1].t)*b[-1].v;
}
inline double window(double s,double a,double b,double c,double d){
    return step(a,b,s)*step(d,c,s);
}
inline double bump(double x){return exp(-x*x);}
inline double entry(int side){return side>0?48.2:50.;}
inline double arrest(int side){return side>0?59.:60.2;}
inline double demand(int side){return side>0?42.2:44.;}
inline double arrival(int side){return side>0?-344.:-377.;}
// Sagittal station of each shoulder in the facing-right drawing. The two
// strides have different lengths, pitches and accents all the way in.
inline double advance(double s,int side){
    if(side>0)return track(s,{{0,-5150,72},{15,-4058,75},{25,-3375,52},
        {35,-2930,53},{40,-2665,32},{40.94,-2649},{42.2,-2649},{42.97,-2629,59},
        {48.2,-2114,113},{53.1,-1487,147},{56.05,-988,192},{58.64,-434,222},
        {59.47,-344}});
    return track(s,{{0,-5350,78},{16,-4132,73},{25,-3520,55},{35,-3070,57},
        {40,-2770,46},{41.62,-2732},{44,-2732},{44.98,-2695,80},
        {50,-2115,118},{54.01,-1564,157},{57.16,-1015,196},{59.81,-473,226},
        {60.69,-377}});
}
inline double bodyAdvance(double s,int side){
    return advance(s,side)+(side<0?44.*step(92.07,94.12,s):0.);
}
inline double juvenile(double s,int side){
    if(side>0)return track(s,{{116.9,-344},{118.52,-414,-42},{119.73,-436},
        {121.12,-428,14},{122.13,-398,8},{124.9,-388},{126.47,-389},
        {127.14,-398,-66},{128.76,-509},{130.25,-488,37},{131.9,-314,132},
        {133.12,-176},{134.33,-185,22},{135.34,-151},{136.57,-211,-40},
        {138.2,-272},{139.84,-183},{141,-198}});
    return track(s,{{117.02,-333},{118.85,-410},{121.41,-401},{122.29,-399},
        {122.96,-449,-97},{124.18,-487},{125.17,-456,68},{126.72,-365},
        {128.84,-407},{130.67,-361,81},{132.46,-209,75},{133.15,-177},
        {134.02,-143},{135.67,-225},{136.75,-171},{138.92,-260},{141,-209}});
}
inline double beatCount(double s,int side){
    double q=s-entry(side);
    double b=arrest(side)-.18-entry(side);
    double r=side>0?.542:.566;
    if(q<0){
        double relaxed=side>0?.441:.456;
        double smooth=max(q,-6.);
        return relaxed*q+(r-relaxed)*smooth*(1+smooth/12.);
    }
    double a=(7.-r*b)/(b*b);
    return q<b?r*q+a*q*q:7+(q-b)*(r+2*a*b);
}
inline double landing(double u,int side){
    double r=side>0?.542:.566;
    if(u<0){
        double slow=side>0?.441:.456;
        double a=(r-slow)/12.,c=-6.*slow-3.*(r-slow);
        if(u<c)return entry(side)+(u+3.*(r-slow))/slow;
        return entry(side)+2*u/(r+sqrt(r*r+4*a*u));
    }
    double b=arrest(side)-.18-entry(side),a=(7.-r*b)/(b*b);
    if(u>7)return entry(side)+b+(u-7.)/(r+2*a*b);
    return entry(side)+2*u/(r+sqrt(r*r+4*a*u));
}
struct Print {
    P pad;
    double lift=0, pitch=0, weight=1, cycle=0, down=-1.e4, up=1.e4;
};
inline double lastPrint(int side,int f){
    static constexpr double red[4]={30,-27,-265,-220};
    static constexpr double blue[4]={17,-34,-204,-254};
    return side>0?red[f]:blue[f];
}
inline double lead(int i){return i<2?6.:-232.;}
inline double stagger(int i){return i%2==0?0.:.50;}
inline double contactPhase(int i,int n){
    return n+stagger(i)-(i<2?0.:.164+.068*step(-1.,6.,n+.5));
}
inline double put(int side,int i,int n){
    double u=contactPhase(i,n);
    if(n>=7)return arrival(side)+lastPrint(side,i);
    double t=landing(u,side),h=landing(contactPhase(i,n+1),side)-t;
    if(n==0&&i==0)return -2028.;
    double bias=(i%2==0?-1.:1.)*(i<2?3.3:-3.);
    double pace=advance(t+.64*h,side)-advance(t,side);
    double idle=1-step(7.,76.,abs(pace));
    double shift=mix(.346,.284,step(95.,205.,pace));
    return advance(t+h*shift,side)+lead(i)+bias+idle*(i%2==0?20.:-19.);
}
inline Print footfall(double s,int side,int i,double scale){
    Print z;
    double cycle=beatCount(s,side),offset=stagger(i);
    int n=int(floor(cycle-offset));
    if(contactPhase(i,n+1)<=cycle)n++;
    if(n>7)n=7;
    double last=landing(contactPhase(i,n),side),next=landing(contactPhase(i,n+1),side);
    double x0=put(side,i,n),x1=put(side,i,n+1);
    if(n==7)next=1.e5;
    double k=step(78.,283.,abs(x1-x0)),dur=next-last;
    double plant=mix(.704,.574,k)-(i>=2?.028:0.);
    double start=last+dur*plant;
    if(side<0&&i==1&&s>=91.6){
        if(s<93.5){next=93.5;start=92.11;x1=x0+106.;}
        else{last=93.5;start=1.e5;next=2.e5;x1=x0=x0+106.;}
    }
    double q=sat((s-start)/max(.01,next-start));
    double ease=q*q*(3-2*q),h=sin(pi*q);
    double strength=step(.0,97.,abs(x1-x0));
    double peak=(15.3+14.*k+(i>=2?2.2:0.))*strength;
    if(s>=91.6)peak=14.7*strength;
    double roll=h*h*(1.13-.26*q);
    double x=mix(x0,x1,ease)+h*h*(.061*(x1-x0)+1.1*strength);
    z.lift=peak*roll;
    z.pitch=roll*(.31-.684*q)*strength;
    z.weight=(1.-step(.0,.199,q)*step(1.,.879,q)*strength);
    z.cycle=q;
    z.down=last;z.up=start;
    double depth=(i%2==0?0.:-11.)*scale;
    z.pad={side*x,bed(side*x)+depth-z.lift*scale};
    return z;
}
inline Print youngStep(double s,int side,int i,double scale){
    Print z;
    double d=side>0?.978:.956;
    double shift=(i==0?.024:i==1?.506:i==2?-.141:.329);
    double phi=(s-117.)/d-shift,n=floor(phi),t=117.+(n+shift)*d;
    auto mark=[&](double t){
        double u=juvenile(t+d*.308,side);
        double gap=abs(juvenile(t+d*.65,side)-juvenile(t,side));
        double offset=mix(i%2==0?22.:-23.,i%2==0?5.:-4.,step(3.,97.,gap));
        if(i>=2)offset=-offset*.875;
        return u*.48+scale*((i<2?4.:-192.)+offset);
    };
    double v=mark(t),w=mark(t+d);
    double q=step(.575,1.,phi-n);
    double delta=abs(v-w);
    // Even an adjustment of a few millimetres comes off the toe first.
    double g=delta>1.?step(1.,33.,delta):(delta>1.e-8?.021+.048*delta:0.);
    double bounce=sin(pi*q);
    z.lift=(19.+15.*step(41.,79.,abs(v-w)))*g*bounce;
    z.pitch=bounce*(.41-.83*q)*g;
    z.cycle=q;z.down=t;z.up=t+.575*d;
    z.weight=1.-step(0.,.18,q)*step(1.,.862,q)*g;
    z.pad={side*mix(v,w,q),32.-scale*((i%2?10.:0.)+z.lift)};
    return z;
}
}
