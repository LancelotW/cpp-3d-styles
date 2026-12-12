#pragma once
#include "breviary.hpp"
namespace muster {
using namespace ford;
inline void kettledCall(const Footman& m,bool looping,int d){
    Place at(m.point,1.,m.angle);
    P end=looping?P{77.63,-34.81}:P{97.1,-.41};
    P axis=looping?P{-.46,-.89}:P{1.,0};
    Stroke post({0,0});post.L({44.11,.04});
    if(looping)post.B({68.37,.57},{87.31,-12.1},end,d<0?6:13);
    else post.L(end);
    pen(post,d<-1?gold:walnut,d<-1?4.29:5.71);
    if(d>=-1)pen(post,warmGold,3.86);
    if(d>=0){
        pen(post,0xc78140,1.71);
        line({1,-.91},{42.71,-.91},0xfff0c165,.81);
        for(double x:{2.13,7.74,19.41,31.11,40.92}){
            line({x,-2.62},{x,2.46},tea,1.97);
            line({x-.33,-2.21},{x-.33,2.03},glint,.86);
        }
    }
    P v=axis.perp();
    Place endpiece(end,axis,v);
    Stroke bell({-2.07,-2.2});bell.Q({9.4,-3.61},{14.41,-9.79},5)
       .L({14.41,9.79}).Q({8.8,3.46},{-1.78,2.14},5);
    paint(bell,gold,tea,.83);
    ellipse({14.41,0},2.67,9.83,0x663323,electrum,1.11);
    if(d>=0) {
        jet({.37,-1.19},{10.46,-1.77},{12.23,-5.19},glint,.61,1.51);
        jet({2.19,.89},{8.43,1.26},{12.73,4.96},0x975228,1.06,.89);
        line({5.68,-3.09},{5.68,3.03},old,1.41);
    }
}
inline void forestry(const Footman& b,const Duty& m,double t,int d){
    bool standard=m.job==Service::colours,shadeBearer=m.job==Service::shade;
    Place at(b.point,1.,b.angle);
    if(standard||shadeBearer) {
        int scale=d<-1?d:d+1;
        shaft({0,0},b.span,m.side,d,true);
        if(shadeBearer){
            shadeTop(m.id,t,(-.24*b.angle)+.108*b.scarf,d,m.id==20);
        }else{
            bulb({0,0},m.side,d,m.side==BLUE);
            if(visible({-64,51},139)){
                double spread=.77+.404*rnd(m.id,647);
                if(m.id<32)spread=1.13;
                if(m.id>=100000)spread=1.12+.23*rnd(m.id,24);
                Place lower(P{0,4.94},spread);
                silk(b.a,t,b.flag,scale);
            }
        }
    }else {
        if(d<-1){
            line({0,-14.37},{0,b.span},m.side==RED?0x59332d:0x423039,2.62);
            paint({{0.,-24.47},{-3.76,-5.13},{0.,1.19},{3.82,-5.13}},0x547e8182);
            line({0,1.19},{0,9.1},gold,3.97);
            if(m.id%7==0)paint({{0.,8.2},{-34.21,13.31+5.76*b.scarf},{-.1,21.47}},b.a.coat);
            return;
        }
        shaft({0,0},b.span,m.side,d,false);
        spearPoint({0,0},m.side,d,true);
        if(m.id%7==0&&m.id!=7707){
            silkenTail({-.1,9.12},62.8,16.31,t*4.41+.73*m.id,b.a.coat,leaf,d);
            silkenTail({.12,9.01},42.17,6.83,t*4.21+.8*m.id,b.a.sash,warmGold,d);
        }else if(m.id%3==0||m.id==7707){
            tassel({0,7.7},16.51,b.a.coat,.19+.43*b.scarf,d>0,m.id);
        }
    }
}
inline void lightBow(const Footman& b,int d) {
    Place at(b.lead,1.,b.angle);
    P top={-19.23+13.41*b.draw,-46.74},bottom={-18.14+12.41*b.draw,53.74};
    P finger={mix(-20.7,-50.46,b.draw),-1.47};
    Stroke arc(top);arc.Q({1.64,-24.51},{0,.1},4).Q({.91,25.81},bottom,4);
    pen(arc,walnut,d<-1?2.57:3.73);
    if(d>=-1)pen(arc,gilt,1.72);
    line(top,finger,tea,1.08);
    line(bottom,finger,tea,1.08);
}
inline void robeKnot(const Footman& b,int d) {
    if(b.a.id%4==1||d<0)return;
    P hip=b.p.body({-9.3,-3.44});
    bladeAndHilt(hip,2.81-.31*b.p.gait+.119*b.scarf,.811,b.a.side,d,true);
}
inline void shoesShadow(const Footman& b,int d){
    auto& p=b.p;
    if(d>=-1) {
        {
           Opacity wash(.123);
           ellipse({11.41,2.11},38.19,4.47,0x743928);
        }
        for(auto& f:p.foot){
            Opacity shade(.29-.014*f.lift);
            ellipse(f.ground+P{4.11,.61},14.71,1.67,0x512626);
        }
    }else if(d>=-2)line({-16.,1.61},{30.,3.04},0xab7440,2.61);
}
// Body order is as important as the uniform. The fist of a standard
// bearer closes in two layers. A shield overlaps the sword arm.
inline void levies(const Duty& m,double t,int d,bool reflection=false) {
    if(!bounds(m.sign()?-312.:-187.,m.sign()?-459.:-350.,m.sign()?282.:273.,20.))return;
    Footman b=duty(m,t);
    auto& p=b.p;auto& a=b.a;
    bool high=d>=0, weapon=m.job==Service::lance||m.job==Service::shield;
    bool armed=m.job==Service::bowman;
    bool top=visible({4,-146},75.), middle=visible({12,-106},102.);
    bool low=visible({0,-41},91.);
    if(low&&!reflection)shoesShadow(b,d);
    if(low)for(int i=0;i<2;i++) {
        if(high)oneLeg(a,p,i,d);else lightLeg(a,p,i,d);
    }
    if(low&&high){
        jama(a,p,d);
        if(!d){
            P q=p.body({-6,-8.41});
            P e=q+P{-4.91-16.*p.gait+3.69*b.scarf,37.16+2.31*b.scarf};
            P z=mix(q,e,.56)+P{.79,1.21};
            jet(q,z,e,shade(a.sash,.52),6.41,8.09,5);
            jet(q,z,e,a.sash,5.03,6.41,5);
            jet(q+P{1.63,1.1},z+P{2.,.11},e+P{2.11,-.43},a.scarf,.94,1.73,5);
            line(e+P{-3.11,-.84},e+P{2.71,-1.11},a.trim,1.43);
        }
    }
    if(middle&&armed){
        P back=p.body({-15.66,-41.31});
        if(high)arrows(back,a,d,-.41);
        else {
            line(back+P{-9.61,-21.17},back+P{13.21,32.11},walnut,8.81);
            line(back+P{-9.41,-20.81},back+P{-7.13,-16.8},shell,7.12);
            line(back+P{-1.84,-.61},back+P{1.93,6.4},old,10.67);
        }
    }
    auto forearm=[&](const Reach& r){
        if(!middle)return;
        if(high){sleeve(a,r,d);grip(a,r,d,false);}
        else shortArm(a,r,d);
    };
    auto fingertips=[&](const Reach& r){
        if(!middle)return;
        if(high)grip(a,r,d,true);
        else disk(r.fist,4.61,a.skin,d==-1?walnut:0,.82);
    };
    forearm(b.left);
    if(m.job==Service::lance)forestry(b,m,t,d);
    if(m.job==Service::shield) {
        if(high)bladeAndHilt(b.lead,b.angle,.928,a.side,d);
        else scimitar(b.lead,b.angle,.928,a.side,d);
    }
    if(armed){
        if(high)bow(b.lead,b.angle,b.draw,a,d);
        else lightBow(b,d);
    }
    if(!m.sign()&&!m.reed())fingertips(b.left);
    if(middle||top){
        if(high)torso(a,p,d);else shortCoat(a,p,d);
        if(middle&&high)robeKnot(b,d);
    }else if(low&&!high)shortCoat(a,p,d);
    if(top) {
        if(high){Place at(p.ear(),1.,p.head);portrait(a,b.e,d);}
        else fractionFace(a,p,b.e,d);
    }
    forearm(b.right);
    if(m.sign()||m.reed()){
        if(m.sign())forestry(b,m,t,d);
        else kettledCall(b,m.job==Service::sweptHorn,d);
        fingertips(b.left);
    }
    fingertips(b.right);
    if(weapon&&middle){
        if(high)buckler(b.other,b.shield,.84+.094*sin(m.id+.71),.094+.26*b.s.release+1.04*b.s.drop*(m.id%4==1),
                         a.side,a.id,d);
        else smallShield(b.other,b.shield,a,d);
    }
}
} // namespace muster
