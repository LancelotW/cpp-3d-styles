#pragma once
#include "splash.hpp"
namespace trifle {
using namespace liquid;
struct Throw {
    int id,side;
    double start,stop,land;
    P bank;
    double pressure;
    struct Stamp{P lip,aim;};
    static constexpr int count=17;
    std::array<Stamp,count+1> source;
    Throw(int j):id(j){
        const auto &salute=giants::game[j];
        start=salute.send;stop=salute.stop;side=salute.side;
        land=std::array<double,3>{171.44,196.33,197.83}[id];
        bank=P{std::array<double,3>{-1990.,-180.,164.}[id],id==0?-165.:0.};
        pressure=std::array<double,3>{2.027,1.31,1.14}[id];
        for(int i=0;i<=count;i++){
            auto g=giants::pose(mix(start,stop,i/double(count)),side);
            source[i]={g.tip,g.jet};
        }
    }
    Stamp stamp(double born)const{
        double u=sat((born-start)/(stop-start))*count;
        int i=std::min(count-1,int(u));
        auto l=source[i],r=source[i+1];
        return {mix(l.lip,r.lip,u-i),norm(mix(l.aim,r.aim,u-i))};
    }
    static double level(double depth,double u){return depth*9.34*u;}
    P arc(double birth,double u,double off,double loft,double depth,bool mirror=false)const{
        auto w=stamp(birth);
        double f=sat((birth-start)/(stop-start));
        double loose=step(.0,.613,f)*pressure;
        P end=bank+P{side*(off*34.+loose*(12.77*sin(5.64*f+id)-36.43*sq(f))),level(depth,1.)};
        P d=end-w.lip;
        double slope=w.aim.y/w.aim.x;
        double H=(d.y-d.x*slope)*(1.+loft*.39);
        double roll=pressure*loose*sin(8.71*f+id)*2.8;
        // The reflected pass already has its Y axis reversed. Return
        // both arcs to the actual, projected level of the splash.
        double below=mirror?2.*level(depth,u):0.;
        return w.lip+P{d.x*u+roll*sq(u),d.y*u-H*u*(1.-u)-below};
    }
    void stream(double t,bool mirror)const{
        if(t>land+(stop-start)+.23)return;
        for(int j=0;j<12;j++){
            Dice d(102391u+j*751u+17393u*id);
            double delayed=j?d.f(.021,.153)*(j/12.):0.;
            double first=start+delayed,last=stop-(j?d.f(.023,.11):0.);
            double vol=j?d.f(.131,.567):1.;
            double life=(land-start)*(j?d.f(.98,1.128):1.);
            double lo=max(.0,(t-last)/life),hi=min(1.,(t-first)/life);
            if(hi<=lo+.0009)continue;
            double bias=j?d.f(-.89,.75):.0;
            double height=j?d.f(-.981,.98)*(id==0?.49:1.):.0;
            double depth=j?d.f(-1.,1.):.0;
            double phase=d.f(.0,tau);
            double power=step(.0,.047,hi-lo)*d.f(.713,.979);
            auto points=[&](double s){
                double u=mix(lo,hi,s);
                double born=t-u*life;
                double twist=.07*sin(27.71*born+phase)*u*step(.0,.087,born-first);
                if(id==0)twist+=.067*sin(16.46*born+phase)*step(.0,.117,u);
                P b=arc(born,u,bias+twist,height,depth,mirror);
                if(id==0)b.y+=step(.0,.118,u)*(3.5*sin(17.*born+phase)+1.7*cos(31.*born-phase));
                return b;
            };
            auto size=[&](double s){
                double u=mix(lo,hi,s);
                double born=t-u*life;
                double speed=.27+.73*step(.0,.043,born-first);
                double end=step(.0,.093,last-born);
                return (4.123+1.169*u)*vol*pressure*speed*end*(.92+.158*sin(23.97*born-.141*phase)+.089*sin(12.7*u-phase));
            };
            filament(points,size,30,j?.824:.521,power,j<4);
            double r=size(.957);
            if(hi<.997&&r>.01)drop(points(1.),(points(1.)-points(.941))*33.,r*.761,.793,.88,power);
        }
        int n=id==0?1120:386;
        for(int i=0;i<n;i++){
            Dice d(138431u+i*31847u+id*773u);
            double birth=mix(start,stop,d.f());
            if(t<=birth)continue;
            double age=t-birth;
            double duration=(land-start)*d.f(.913,1.228);
            double u=age/duration;if(u>1.)continue;
            double x=d.f(-1.26,1.698),loft=d.f(-1.12,1.91),depth=d.f(-1.,1.);
            P p=arc(birth,u,x,loft,depth,mirror);
            double r=(.231+1.413*pow(d.f(),3.31))*pressure*step(.03,.24,u);
            if(screen(r)<.311||!visible(p,8.))continue;
            P vel=(p-arc(birth,u-.015,x,loft,depth,mirror))/(.015*duration);
            drop(p,vel,r,d.f(.601,1.471),d.f(.4,.97),.919);
        }
    }
    void burst(double t,bool mirror)const{
        double age=t-land;if(age<.0)return;
        int n=196;
        for(int i=0;i<n;i++){
            Dice d(642073u+17713u*id+6727u*i);
            double delay=d.f()*(stop-start+.074),a=age-delay;
            if(a<=0.||a>.516)continue;
            double velocity=d.f(64.,228.)*pressure;
            double angle=d.f(-2.71,-.324);
            double x=d.f(-.78,.83),depth=d.f(-.78,.78);
            P root=arc(start+delay,1.,x,0.,depth,mirror);
            P dir{side*velocity*(cos(angle)+.28),velocity*sin(angle)};
            P q=root+dir*a+P{0,476.*a*a};
            if(q.y>root.y)continue;
            double size=d.f(.332,1.46)*step(.0,.013,a);
            double k=.633+.313*d.f();
            if(i%9==0){
                auto bank=[&](double f){return root+dir*(f*a)+P{0,476.*sq(f*a)};};
                Opacity shimmer(.73);
                swipe(.04,1.,1.51*size,i%2?waterPearl:jade,11,bank);
            }
            drop(q,dir+P{0,952.*a},size,.719,.746,k);
        }
        double live=step(.0,.119,age)*step(stop-start+.45,stop-start-.061,age);
        if(live<.01)return;
        P root=arc(stop+.009,1.,-.21,.0,.1,mirror);
        double w=72.*pressure;
        splashFilm(mix(bank,root,.26)+P{-side*31.,0},w,43.*pressure*live,11.,age,74591+id*3637,side,live*.927,mirror);
    }
};
inline void answer(const View&v,bool mirror=false){
    if(v.shot!=Shot::evening&&v.shot!=Shot::second)return;
    for(int j=0;j<3;j++){
        if(v.t<giants::game[j].send||v.t>giants::game[j].stop+1.29)continue;
        Throw a(j);
        a.stream(v.t,mirror);
        a.burst(v.t,mirror);
    }
}
// When four dark pads step free of their reflections, a slim eddy catches
// the gold from the vanishing anklets. It softens and then runs clear.
inline void division(const View&v,const Pair& elder){
    if(v.shot!=Shot::evening||v.t<197.36)return;
    double t=v.t;
    double power=step(197.37,198.82,t);
    for(int s:{1,-1}){
        auto calf=giants::pose(v.t,s,true);
        auto& g=s>0?elder.red:elder.blue;
        for(int j=0;j<4;j++){
            P a=g.foot[j],b=calf.foot[j]/.48;
            double strength=power*step(.71,31.44,abs(b.x-a.x));
            if(strength<=.001)continue;
            double p0=a.x,p1=b.x;
            for(int n=0;n<6;n++){
                Dice index(5812u+313u*j+751u*n+643u*(s+1));
                double rise=t-197.31;
                double u=fract(.29*rise+index.f());
                double shift=index.f(-.12,.136)*sin(2.7*t+index.f());
                double turbulent=step(-.0,.26,u)*step(1.,.67,u);
                double k=strength*turbulent;
                P c{mix(p0,p1,u+shift),5.27+u*21.+index.f(-3.,4.)};
                double radius=index.f(6.,33.);
                double theta=index.f(.0,tau);
                auto line=[&](double h){return c+P{radius*h,1.166*sin(2.481*h+theta+t)+.714*sin(h*6.3-theta-.39*t)};};
                Opacity soft(k*index.f(.4,.931));
                swipe(-.93,1.1,index.f(.427,1.53),n%3?ice:filmBlue,15,line);
                if(n%3==0)swipe(-.36,.219,.946,gold,11,[&](double h){return line(h)+P{.31,1.71};});
            }
        }
    }
}
}
