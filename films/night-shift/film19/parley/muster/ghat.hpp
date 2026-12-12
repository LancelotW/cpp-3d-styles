#pragma once
#include "atrest.hpp"
namespace muster {
using namespace ford;
inline void tiredLeftovers(const Ease& u,int d,bool reflected) {
    auto& a=u.a;auto& p=u.p;
    if(!reflected){
        Opacity shade(.24);
        ellipse({-28.31,2.91},33.46,5.16,0x6c3725);
        ellipse(p.hip+P{1.88,11.94},19.33,2.36,0x462738);
        if(u.pose>=6)ellipse(p.hip+P{-16.34,10.91},16.27,2.48,0x452635);
    }
    if(a.friendOf&&d>=0) {
        Catch g;
        g.shield=p.hip+P{-101.4,-1.81};
        g.tilt=-.038;g.depth=.72;
        if(!reflected){
            Opacity wash(.31);ellipse(g.shield+P{-1.04,5.21},27.73,6.41,0x522128);
        }
        shield(g,d,u.t);
    }else if(a.friendOf||u.pose==1||u.pose==5) {
        P above=p.hip+P{-32.1,-6.3};
        double tilt=-.34+.11*sin(a.id);
        if(d>=0)buckler(above,21.34,.94,tilt,a.side,a.id,d);
        else smallShield(above,19.3,a,d);
    }
    if(u.pose==3&&d>=0){
        // A cased sword lies along the step.
        P base=p.hip-P{27.14,-10.14};
        bladeAndHilt(base,pi+.03,.77,a.side,d,true);
    }
    if(!reflected)setAside(u,d);
}
inline void settled(const View& v,int id,int side,int d,bool reflected){
    auto u=noOrders(v,id,side);
    auto& p=u.p;auto& a=u.a;
    bool full=d>=0;
    tiredLeftovers(u,d,reflected);
    wetLeg(a,u.legs[0],d,v.t,false,reflected);
    auto hand=[&](const Reach& arm){
        if(full)sleeve(a,arm,d);else shortArm(a,arm,d);
        if(a.herald&&full)grip(a,arm,d,false);
        else looseHand(a,arm,d,arm.wrist.y>-8.1);
    };
    hand(u.far);
    wetLeg(a,u.legs[1],d,v.t,true,reflected);
    gatheredJama(u,d);
    if(full)torso(a,p,d);else shortCoat(a,p,d,true);
    if(full){
        Place face(p.ear(),P{a.friendOf?1.063:1.,0},P{0,a.friendOf?.984:1.});
        Place nod(P{},1.,p.head);portrait(a,u.e,d);
    }else fractionFace(a,p,u.e,d);
    hand(u.near);
    if(a.herald) {
        if(full){
            instrument(u.horn,d);
            grip(a,u.far,d,true);grip(a,u.near,d,true);
        }else {
            auto q=u.horn.root,b=u.horn.tube(57.31),lip=u.horn.tube(86.);
            line(q,b,old,5.17);line(b,lip,warmGold,7.47);
            line(lip+P{-8.83,-10.},lip+P{8.81,9.61},gilt,6.);
        }
    }
}
// The first two in the steps have been on their feet for a long time.
struct Bath {
    int id,side;
    double z,s;
    P at(const View& v)const {
        return v.project(shoreX(side,z),0,z);
    }
};
constexpr Bath firstSeat{11,RED,353.61,1.};
constexpr Bath otherSeat{12,RED,511.61,1.};
inline const std::vector<Bath>& riverLine(){
    static const auto all=[]{
        std::vector<Bath> a;
        for(int side:{RED,BLUE})for(int sign:{1,-1}){
            bool scene=side==RED&&sign==1;
            int a0=(side==RED?31000:32000)+(sign<0?430:0);
            Dice d(a0+456);
            double z=scene?760.3:344.6+d.f(-4.16,15.34);
            if(scene){
                a.push_back(firstSeat);a.push_back(otherSeat);
            }
            for(int i=0;z<2200;++i) {
                int id=a0+i;
                a.push_back({id,side,z*sign,d.f(.932,1.052)});
                z+=d.f(73.72,101.82)+(i%7==4?d.f(7.,39.):0.);
            }
        }
        std::sort(a.begin(),a.end(),[](const Bath& a,const Bath& b){return a.z>b.z;});
        return a;
    }();
    return all;
}
inline P ripplePoint(const View& v,const Bath& b,P foot) {
    return b.at(v)+P{foot.x*b.side,foot.y}*(v.scale(b.z)*b.s);
}
inline void skimDrop(P p,P tangent,double r,int d) {
    double angle=atan2(tangent.y,tangent.x)-pi*.5;
    if(d>0&&r>.72)drop(p,r,riverDark,angle);
    else ellipse(p,r,r*1.27,riverGlass,riverDark,.52,angle);
}
inline void flickWater(const View& v,int d){
    if(v.t<190.492||v.t>192.3||v.take!=0)return;
    auto leg=[&](const Bath& b,double time){
        Stance s;s.hip=b.id==11?P{-17.97,-11.81}:P{-19.37,-11.81};
        return dangling(time,s,b.id,1,v.pitch);
    };
    auto here=[&](double t){
        BareLeg l=leg(firstSeat,t);
        return ripplePoint(v,firstSeat,{l.foot({16.1,-2.46}).x,l.level});
    };
    auto there=[&](double t){
        BareLeg l=leg(otherSeat,t);
        return ripplePoint(v,otherSeat,{l.foot({9.1,-2.46}).x,l.level});
    };
    double t=v.t;
    // Small hammer of water lifted by the toes, followed by a fan of
    // droplets. They fall back towards his neighbour on the next step.
    for(int i=0;i<26;i++){
        double start=190.573+rnd(i,115)*.134,span=.218+.151*rnd(i,776);
        double dt=t-start;if(dt<0||dt>span+.24)continue;
        double kick=rnd(i,34),width=rnd(i,152)*2.-1.;
        auto q=leg(firstSeat,start);
        P launch=ripplePoint(v,firstSeat,q.foot({15.3+3.21*width,-2.97-.39*kick}));
        P finish=mix(launch,there(start+span),.48+.61*kick)+P{6.41+width*14.39,3.3*rnd(i,7)};
        if(dt<=span){
            double ratio=dt/span;
            P p=mix(launch,finish,ratio)+P{0,-.5*928.*dt*(span-dt)};
            P speed=(finish-launch)/span+P{0,928.*(dt-.5*span)};
            double size=(.47+1.33*rnd(i,88))*(1.-.39*ratio);
            skimDrop(p,speed,size,d);
        }else if(i%4==0){
            double age=(dt-span)/.24;
            Opacity dim(1.-age*.76);
            lipRing(finish,.93+8.41*age,t,i,d);
        }
    }
    for(int j=0;j<2;j++){
        double start=j?190.926:190.566;
        double f=t-start;
        if(f<0||f>1.11)continue;
        P q=j?there(start):here(start);
        double rise=bell(f,.0,.11,.25);
        if(rise>.13){
            for(int i=0;i<8;i++){
                double angle=pi*(1.+(i+.51)/8.),n=4.1+rnd(i,18)*8.72;
                P z=q+P{(i-3.51)*1.64,0};
                P p=z+vec(angle)*(rise*n);
                blade(z,mix(z,p,.58)+P{.78,-2.11*rise},p,2.74*rise,riverGlass,riverDark,.45);
                jet(z,mix(z,p,.52)+P{.41,-1.61*rise},p,riverWhite,.79,.19,4);
            }
        }
        double s=f/1.11;
        Opacity wash(1.-s);
        lipRing(q+P{1.61*f,0},9.31+32.16*s,t,j,d);
    }
}
inline void bathing(const View& v,Layer layer){
    bool reflected=layer==Layer::water;
    for(auto& b:riverLine()){
        if(!pass(layer,b.z))continue;
        P a=b.at(v);double k=v.scale(b.z)*b.s;
        if(!v.sees(a,131.1*k))continue;
        int d=-1;
        if(v.take==0&&b.side==RED&&abs(b.z)<1100.)d=reflected?0:1;
        if(!reflected&&b.id<13&&v.take==0)d=2;
        if(v.take==0&&b.z>1100.)d=0;
        if(reflected){
            Place at(a,P{b.side*k,0},P{-.46*b.side*k,-k});settled(v,b.id,b.side,d,true);
        }else{
            Place at(a,k,0,b.side==BLUE);settled(v,b.id,b.side,d,false);
        }
    }
    if(layer==Layer::behind)flickWater(v,2);
}
} // namespace muster
