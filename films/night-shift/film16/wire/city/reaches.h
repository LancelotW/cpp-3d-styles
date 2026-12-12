#pragma once
#include "iron.h"
namespace wire::town::outer {

// At this distance the engraved edge dissolves almost to a vapour. Keep
// the suspended arc, the ship under it and the two pale masses of land at
// their real distances. The film's common air decides how much survives.
inline void narrows(Brush& s){
    constexpr P centre=geo(40.6066,-74.0456);
    if(!s.see(centre,2330.,107.))return;
    P u=bearing(.592);
    Patch a{centre,u,u.turn(),water};
    C steel=0x364254,lit=0x79817d;
    double half=649.224,ht=211.226;
    for(double j:{-1.,1.}){
        double x=half*j;
        Rect skirt=a.rect(x,0.,46.72,98.48);
        s.solid(skirt,water-.21,6.43,0xb7a892,0x837566,0x454653);
        for(double side:{-1.,1.}){
            auto p=a.a(x,side*32.8,6.),q=a.a(x,side*26.41,ht);
            s.p.taper(p,q,16.93,10.41,steel);
            s.p.taper(p+axis(u)*4.42,q+axis(u)*3.31,6.2,4.1,lit,.281);
        }
        for(double h:{44.3,73.24,137.61,190.23,209.74}){
            double r=32.7-6.2*h/ht;
            auto x0=a.a(x,-r,h),x1=a.a(x,r,h);
            s.p.line(x0,x1,h>190.?6.87:4.73,steel);
        }
        auto cap=a.rect(2.*x,0.,76.,83.2);
        s.solid(cap,water-.22,62.,0xb39875,0x64535b,0x423949);
        for(int j=0;j<5;j++){
            double f=1.+j*.189;
            s.p.line(a.a(x*f,-18.,.0),a.a(x*f,-18.,61.),7.2,steel);
            s.p.line(a.a(x*f,18.,.0),a.a(x*f,18.,61.),6.8,steel);
        }
    }
    auto deck=[&](double x){return 82.-24.*sq(x/(half*2.));};
    auto cable=[&](double x){
        double t=std::abs(x/half);
        return t<=1.?91.+(ht-91.)*t*t:60.+(ht-60.)*sq(2.-t);
    };
    for(double y:{-21.6,21.6}){
        for(int j=-56;j<56;j++){
            double x=j*half/28.,t=(j+1)*half/28.;
            V a0=a.a(x,y,deck(x)),a1=a.a(t,y,deck(t));
            V p=a.a(x,1.12*y,cable(x)),q=a.a(t,1.12*y,cable(t));
            s.p.pen(p,q,1.13,steel);
            if(j%2==0)s.p.pen(p,a0,.576,steel);
            s.p.line(a0,a1,8.13,steel);
            s.p.line(a0-Y*11.31,a1-Y*11.31,5.67,steel);
            s.p.line(a0,a1-Y*11.31,2.68,steel);
            if(y<0.)s.p.quad(a0,a1,a.a(t,-y,deck(t)),a.a(x,-y,deck(x)),lit);
        }
    }
    for(int sign:{-1,1}){
        for(int i=0;i<6;i++){
            double x=sign*(i+10.)*half*.2,t=sign*(11.+i)*half*.2;
            auto l=a.a(x,0.,58.-i*6.2),d=a.a(t,0.,58.-(i+1)*6.2);
            s.p.line(l,d,8.8,steel);s.p.line(d,a.a(t,0.,.0),7.,steel);
        }
    }
}

// Tides enter the steel towns through Newark Bay. The paired truss
// crossings are two pale, long strokes beyond the remains of the yards.
struct Section {P p;double radius;};
template<size_t n> inline void channel(Brush& s,const std::array<Section,n>& banks){
    C cold=0x415f71,waterline=0x344452;
    P a{},b{};
    for(int i=0;i<(int)n;i++){
        auto& c=banks[i];
        P u=unit(banks[min(i+1,int(n)-1)].p-banks[max(0,i-1)].p);
        P l=c.p+u.turn()*c.radius,r=c.p-u.turn()*c.radius;
        if(i){
            s.p.quad(W(a,-.257),W(b,-.257),W(r,-.257),W(l,-.257),cold);
            s.pen(a,l,-.117,1.08,waterline);s.pen(b,r,-.117,.88,waterline);
            for(int j=0;j<4;j++){
                Dice dice(i,j+312);
                P p=mixP(a,l,dice()),q=mixP(b,r,dice());
                P v=mixP(p,q,dice(.13,.81));
                s.line(v-u*6.,v+u*36.,-.138,dice(2.,8.),C(0xabbdb6,.55));
            }
        }
        a=l;b=r;
    }
}
inline void trestle(Brush& s,Patch a,double width,double span,double height){
    if(!s.see(a.p,1260.,32.))return;
    auto grade=[&](double t){
        return height-29.43*smooth(span*.88,span*4.83,std::abs(t));
    };
    auto girder=[&](double x){
        double f=std::abs(x)/span;
        return f<.5?16.8+31.74*sq(2.*f):14.41+34.13*sq(sat(1.-(f-.5)*1.587));
    };
    C iron=0x2c3242,glow=0x7e6c61;
    for(int i=-16;i<16;i++){
        double x=i*span/12.,q=(i+1)*span/12.;
        for(double side:{-1.,1.}){
            double y=side*width*.5;
            V p=a.a(x,y,grade(x)),r=a.a(q,y,grade(q));
            V l=p+Y*girder(x),h=r+Y*girder(q);
            s.p.line(p,r,6.41,iron);
            s.p.line(l,h,4.41,iron);
            s.p.line(l,p,2.71,iron);
            s.p.line(i%2?p:l,i%2?h:r,2.63,iron);
            if(y<0)s.p.quad(p,r,a.a(q,-y,grade(q)),a.a(x,-y,grade(x)),glow);
        }
    }
    for(double side:{-1.,1.}){
        auto b=a.a(side*span*.5,0.,-.5);
        s.p.taper(b,b+Y*height,15.75,11.9,iron);
        for(int k=0;k<10;k++){
            double x=side*(16.+k*4.)*span/12.,t=side*(20.+k*4.)*span/12.;
            auto p=a.a(x,0.,grade(x)),q=a.a(t,0.,grade(t));
            s.p.line(p,q,9.68,iron);
            s.p.line(a.a(x,0.,-.4),p,6.58,iron);
            if(k%2==0)s.p.line(p,a.a(t,0.,12.),1.71,iron);
        }
    }
}
inline void skyway(Brush& s){
    if(!s.see({-8184.,-2867.},5977.,57.))return;
    const P central=geo(40.738,-74.114);
    const P bay=geo(40.6889,-74.1189);
    std::array<Section,14> main{{
        {{-7748.,-6713.},371.},{{-8041.,-6123.},576.},{{-8114.,-5722.},742.},
        {bay,756.},{{-8132.,-4313.},682.},{{-8478.,-3726.},591.},{{-8568.,-2966.},328.},
        {{-8923.,-2634.},202.},{{-8718.,-1962.},178.},{{-9054.,-1114.},116.},{{-9007.,-438.},119.},
        {central,101.},{{-8974.,1132.},157.},{{-8843.,1612.},186.}
    }};
    channel(s,main);
    std::array<Section,6> roadstead{{
        {{-2198.,-7108.},368.},{{-3611.,-7122.},272.},
        {{-4926.,-7041.},332.},{{-6274.,-6828.},219.},
        {{-7416.,-6807.},354.},{{-8060.,-6246.},377.}
    }};
    channel(s,roadstead);
    P u=bearing(.257),v=bearing(.42);
    trestle(s,{central,u,u.turn(),0.},17.37,228.6,47.4);
    trestle(s,{bay,v,v.turn(),0.},24.7,316.1,48.6);
    // Several barges are bound up the cut. The wake is a short line,
    // scarcely the width of a stroke by the time it reaches the camera.
    for(int j=0;j<6;j++){
        double t=s.f.t-(j%2?43.:111.);
        auto d=j<2?P{.043,1.}:j%2?P{-.212,.974}:P{.16,-.986};
        P c=j<2?central+E*(j?42.:-43.):bay+E*((j-3.5)*183.);
        c+=d*(1.78*t+(j==0?186.:j==4?-336.:0.));
        s.line(c-d*82.,c+d*53.,2.27,18.1,0x583a3a,.067);
        s.line(c-d*119.,c-d*80.,.12,4.2,0xe3ceb1,.055);
        s.line(c-d*63.,c-d*44.,6.47,13.51,0xffd198);
        s.p.line(W(c-d*53.,4.19),W(c-d*53.,16.1),4.57,0x282a3b);
    }
    for(int j=0;j<41;j++){
        double y=-6134.+173.*j;
        Dice d(j,1718);
        P c{-6813.+d(-218.,267.),y};
        if(!s.see(c,227.,24.))continue;
        for(int i=0;i<5;i++){
            P p=c+P{d(-148.,141.),d(-78.,81.)};
            double h=d(9.,36.);
            s.solid({p,d(62.,154.),d(41.,67.),bearing(-.234)},-.14,h,i%3?C(0x7e7572):C(0x524c59),0x754841,ink);
            if(i%3==1&&d.chance(.41)){
                auto q=W(p,h),top=W(p,d(63.,130.));
                s.p.taper(q,top,10.7,5.57,0x45353c);
                s.p.line(mix(q,top,.83),mix(q,top,.91),6.527,0xf9debe);
            }
        }
    }
}

// The bluff on Staten Island is visible only as a low line behind the
// tug routes. Break it up with wooded slopes and pale detached roofs.
inline void bluffs(Brush& s){
    if(!s.see({-3134.,-9562.},4793.,73.))return;
    constexpr int sections=49,contours=14;
    std::array<V,sections+1> last{};
    for(int j=0;j<=contours;j++){
        double y=-7595.-j*253.;
        Row g=banks(staten,y);
        V previous{};
        for(int k=0;k<=sections;k++){
            double x=mix(-8687.,g.e-10.,k*1./sections);
            double peak=b((x+2947.)/1778.)*b((y+10134.)/1822.);
            double n=rough(x*.003,y*.003,481);
            double h=(13.4+99.*peak+21.7*n)*smooth(1.,23.,k)*smooth(0.,250.,g.e-x)*smooth(0.,3.1,j);
            auto q=W({x,y},h-.123);
            if(j&&k){
                C body=mix(C(0x364751),C(0x95865c),sat(.51+.72*n));
                s.p.quad(last[k-1],last[k],q,previous,body);
            }
            if(k>0)last[k-1]=previous;
            previous=q;
            if(j>0&&k>24){
                Dice r(k,j+155);
                P p{x+r(-76.,75.),y+r(-98.,113.)};
                if(p.x<g.e-34.&&s.see(p,73.,h)){
                    s.solid({p,r(23.6,77.1),r(19.6,56.),bearing(.326)},h-3.,h+r(4.7,22.64),r.chance(.43)?C(0x6e5a62):C(0xb2977b),0x8d5e47,0x4f4a4c);
                }
            }
        }
        last[sections]=previous;
    }
}
inline void reaches(Brush& s){narrows(s);skyway(s);bluffs(s);}
}
