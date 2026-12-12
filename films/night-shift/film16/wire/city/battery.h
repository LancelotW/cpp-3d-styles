#pragma once
#include "people.h"
#include "isles.h"
namespace wire::town {
inline void batteryGreen(Brush& s){
    if(!s.see({94.,-991.},351.,17.))return;
    // Cut through the green with broad pale, irregular walks. The tip
    // narrows at Whitehall while West Street bends to the Castle.
    auto limit=[](double v){return min(293.,(v+856.)*-.383+175.);};
    auto left=[](double v){return banks(island,v).w;};
    auto bank=[&](double y){
        double x=left(y),u=max(x+3.,limit(y));
        return std::pair<P,P>{{x,y},{u,y}};
    };
    constexpr int n=41;
    for(int i=0;i<n;i++){
        double v=-1151.+i*8.,r=v+8.;
        auto [a,b]=bank(v);auto [d,c]=bank(r);
        auto green=[&](P p){return s.wash(tint(0x8d924f,23.*noise(p.x*.081,p.y*.037,61)),p,.0,.7);};
        s.p.quad(W(a,-.106),W(b,-.106),W(c,-.106),W(d,-.106),green(a),green(b),green(c),green(d));
        P p=a+E*3.64,q=d+E*3.64;
        s.line(p,q,.023,7.227,s.wash(0xc39d6c,p,.04));
        s.pen(a,d,.068,.822,0xc3a180);
        if(i%2==0){
            P u=p+E*2.83;
            archLamp(s,W(u,.051),-E,.691,i);
        }
    }
    struct Walk {double x,y,u,v,r;};
    static constexpr Walk alleys[]={
        {-68.,-841.,-83.,-941.,6.31},{-86.,-937.,-11.,-1037.,6.314},
        {-92.,-899.,-16.,-927.,4.88},{-29.,-985.,17.,-901.,7.2},
        {-13.,-1019.,84.,-951.,5.7},{-12.,-1011.,91.,-1082.,6.61},
        {9.,-901.,133.,-896.,5.33},{18.,-919.,39.,-838.,6.28},
        {69.,-1071.,201.,-1103.,4.73},{45.,-1061.,126.,-990.,4.85},
        {125.,-991.,222.,-984.,5.76},{143.,-991.,191.,-1101.,4.23},
        {125.,-991.,73.,-885.,7.4},{93.,-941.,158.,-865.,4.64},
        {97.,-941.,-63.,-865.,4.71},{103.,-1012.,38.,-1004.,4.46},
        {136.,-886.,245.,-1057.,7.1},{252.,-1052.,227.,-1136.,6.89},
        {214.,-1087.,245.,-1058.,7.441}
    };
    for(int j=0;j<191;j++){
        Dice r(734,j);
        double v=r(-1108.,-842.);
        double lo=left(v)+21.61,hi=limit(v)-23.;
        if(lo>=hi)continue;
        P c{r(lo,hi),v};
        s.disk(c,-.081,r(5.1,18.837),r(5.27,15.37),s.wash(j%3?C(0x6f7d45):C(0xaca65c),c,.0,.6).alpha(.334),.029,8);
    }
    for(auto& e:alleys){
        P a{e.x,e.y},b{e.u,e.v};
        P d=unit(b-a).turn()*(.54*e.r);
        int m=int(size(a-b)/14.)+1;
        for(int i=0;i<m;i++){
            P p=mixP(a,b,i/double(m)),q=mixP(a,b,(i+1.)/m);
            s.line(p,q,.033,e.r,s.wash(0xc7a675,(p+q)*.5,.03,.872),.069);
            s.line(p+d,q+d,.047,.217,C(0x574c42,.624),.127);
        }
    }
    // The open round sandstone fort and its inner path.
    P c{-39.41,-958.17};
    s.disk(c,.08,48.,48.,s.wash(0xb6986f,c),.1,37);
    s.disk(c,.093,39.1,39.1,s.wash(0x8e7754,c),.118,37);
    drum(s,c,.157,9.62,35.7,34.61,0x915542,0xb0573d,39);
    s.disk(c,9.75,27.1,27.1,0x564047,.144,37);
    s.disk(c,9.93,22.767,22.767,0x916f59,.16,37);
    for(int i=0;i<41;i++){
        P a=bearing(i*tau/41.);
        s.p.dot(W(c+a*35.14,6.371),1.041,0x302d3b);
        s.p.line(W(c+a*31.,10.),W(c+a*34.956,10.),.437,0xb78062);
    }
    s.solid({c+N*31.,16.,7.},.35,11.23,0xc48b66,0x9f5d40,0x6d3c43);
    s.edge(c+N*35.-E*4.31,c+N*35.+E*4.31,.25,7.61,0x49353b,.416);
    for(int i=0;i<113;i++){
        Dice r(i,462);
        double y=r(-1114.,-837.);
        double x=r(left(y)+18.4,limit(y)-23.);
        P p{x,y};
        if(size(p-c)<47.||left(y)+15.>=x||x>limit(y)-14.)continue;
        for(int j=0;j<5;j++){
            P a=p+P{r(-12.,13.174),r(-11.313,11.077)};
            double t=r(4.93,17.64);
            tree(s,a,.088,t,t*r(.39,.582),r.next(),.578);
        }
    }
    // A memorial flag and the limestone pylons in front of the water.
    P fp{127.,-1071.};
    s.p.line(W(fp,.14),W(fp,34.43),.732,0x4a3e43);
    pennant(s,W(fp,33.82),10.11,0xb94032,59,true);
    Rect path{P{202.,-1092.},59.,55.,bearing(-.394)};
    s.rect(path,.115,0xb78e61);
    for(int j=-1;j<=2;j++)for(int side:{-1,1}){
        Rect r{path.a(j*10.7-5.35,side*16.9),7.74,2.41,path.u};
        s.solid(r,.159,6.548,0xefdbac,0xbfb098,0x7b6965);
        s.pen(r.q(),r.j(),6.68,.847,foil);
    }
    drum(s,path.p,.06,3.77,3.53,3.21,0x6e6559,0xb89063,8);
    s.p.taper(W(path.a(-3.91,.0),6.31),W(path.p,5.011),.331,2.714,0x373c3b);
    s.p.taper(W(path.a(3.91,.0),6.31),W(path.p,5.011),.331,2.714,0x373c3b);
}
inline void pierA(Brush& s){
    P u=unit(P{-.884,-.468});
    P p{-108.7,-875.4};
    Patch deck{p,u,u.turn(),.47};
    if(!s.see(deck.b(51.,.0),143.,10.))return;
    Rect r=deck.rect(40.2,0.,117.,23.8);
    s.solid(r,water-.03,.474,0xb78762,0x915c4d,ink);
    C roof=0x546e68,paint=0xb27b57,trim=0xf2c795;
    shed(s,deck.rect(44.,0.,101.,16.96),.48,7.36,3.842,paint,roof,63);
    for(int side:{-1,1}){
        auto u=deck.b(-13.,side*11.3),v=deck.b(97.,side*11.3);
        floats(s,u,v,762);
        for(int i=0;i<17;i++){
            double x=(i+.27)*5.64;
            s.p.line(deck.a(x,side*8.71,2.13),deck.a(x,side*8.71,5.13),2.78,0x33404a);
            s.p.line(deck.a(x,side*8.91,6.459),deck.a(x+4.77,side*8.91,6.441),.759,trim);
        }
    }
    P tower=deck.b(87.,.0);
    Rect clock{tower,9.47,9.47,deck.u};
    s.solid(clock,.4,17.92,paint,paint,0x685154);
    s.solid(clock.grow(1.04),15.77,16.11,trim,trim,0xb68b6d);
    s.solid(clock.grow(.8),17.43,18.7,trim,trim,0x916045);
    drum(s,tower,18.51,25.62,6.12,3.65,roof,roof,8);
    drum(s,tower,25.58,27.63,3.28,3.11,paint,paint,8);
    drum(s,tower,27.57,31.86,3.7,.16,roof,roof,8);
    s.p.line(W(tower,30.73),W(tower,36.11),.217,ink);
    pennant(s,W(tower,35.91),5.1,0xae4c3a,13,true);
    for(int i=0;i<4;i++){
        P q=bearing(pi*i*.5+std::atan2(u.y,u.x));
        s.p.dot(W(tower+q*4.76,13.392),1.938,0x422f3c);
        s.p.dot(W(tower+q*5.02,13.481),1.632,0xffe2af,.383);
        hands(s,W(tower+q*5.16,13.481),q.turn(),1.59);
    }
    Ship pilot(s,deck.b(73.,-18.11),-deck.u,823,0x993e2c);pilot.tug(.0,false,false);
    Ship extra(s,deck.b(32.,-16.56),-deck.u,556,0xe9bb66);extra.tug(.0,false,false);
    for(int i=0;i<5;i++){
        P a={-147.62+17.61*i,-823.72+6.1*i};
        deck.p=a;
        floats(s,a,a+u*58.21,806+i);
    }
}
inline void whitehall(Brush& s){
    P seaward=unit(P{-.406,-.9139});P dock{324.,-1072.};
    Patch a{dock,seaward,seaward.turn(),.817};
    if(!s.see(dock,316.,25.))return;
    C roof=0x8e7f72,base=0x9f604b,trim=0xe1ae6e;
    s.solid(a.rect(23.,0,130.,201.),water-.3,.81,0xaa8263,0x764a41,0x3f3643);
    s.solid(a.rect(19.,0,64.,134.),.811,17.37,roof,base,0x61444e);
    for(int i=-4;i<=4;i++){
        Rect r=a.rect(1.,i*17.7,62.,16.7);
        shed(s,r,16.853,.71,3.36,base,i%3?C(0x8e7061):C(0xa19b82),829+i);
    }
    Rect g=a.rect(-13.,7.,15.,183.);
    s.solid(g,.82,21.34,0xa6907a,0xb38a71,0x786566);
    for(int i=-2;i<=2;i++){
        P root=a.b(42.,i*34.72),end=a.b(154.,i*36.71);
        floats(s,root,end,221+i);
        s.line(root,end,.519,2.72,0x6d544b);
        if(i<2){
            Rect b=a.rect(66.,i*34.72+17.36,48.,32.);
            shed(s,b,.82,9.84,4.14,base,roof,339+i);
            auto f=a.move(84.,i*34.72+17.36);
            s.p.quad(f.a(7.342,-11.,0),f.a(7.342,11.,0),f.a(7.342,11.,7.9),f.a(7.342,-11.,7.9),0x383442);
            for(int j:{-1,1}){
                s.p.line(f.a(8.,j*11.88,.0),f.a(8.,j*11.88,14.72),1.217,0x63454a);
                s.p.line(f.a(8.,j*11.88,12.17),f.a(8.,j*11.88,14.37),1.221,trim);
            }
        }
    }
    Ship boat(s,a.b(126.,-17.36),-seaward,471,0xf29a45);
    boat.ghost(83.4,19.61,5.71);boat.hull(83.4,19.61,3.41,0xad4736,0x382e32,2);
    for(double i:{0.,1.}){
        double h=3.38+3.41*i;
        boat.box(0.,0.,69.-i*8.,15.94-i,h,h+3.39,0xe08b36,0xe07926,0x82452d);
        for(int j:{-1,1}){
            boat.yard(-33.+i*4,j*(8.05-.5*i),h+1.91,33.-i*4,j*(8.05-.5*i),h+1.91,1.377,0x3f3d43);
            for(int m=-10;m<=10;m++)boat.yard(2.87*m,j*(8.25-.5*i),h+.96,2.87*m,j*(8.25-.5*i),h+2.79,.318,0xffbb54);
        }
    }
    for(int side:{-1,1}){
        boat.wheelhouse(22.37*side,6.41,10.84,10.29,3.94,0xe98731);
        boat.funnel(5.34*side,0,10.24,3.81,6.7,0x3d3842,false);
        boat.flag(29.*side,0.,10.14,20.18,4.1);
    }
    floats(s,a.b(57.,82.),a.b(154.,96.),824);
}
inline void battery(Brush& s){
    if(!s.see({141.,-1030.},823.,10.))return;
    batteryGreen(s);pierA(s);whitehall(s);
    // An arc of headlamps round the old hotel frontage. The winding
    // byway is a single length of pavement, not a grid continued in water.
    Trace t{s,387,17.};
    auto curve=[&](double v){return t.curve({-112.,-805.},{-76.,-882.},{101.,-799.},{214.,-884.},v);};
    for(int i=0;i<53;i++){
        double u=i/53.,v=(i+1.)/53.;
        P a=curve(u),b=curve(v);
        if(!s.see(a,24.3))continue;
        P side=unit(b-a).turn();
        C asphalt=s.wash(0x786861,a);
        s.line(a,b,.117,17.16,s.wash(0xc7ab82,a),.095);
        s.line(a,b,.214,14.44,asphalt,.157);
        s.pen(a,b,.293,.871,s.wash(0xf5c979,a),.187);
        for(int j:{-1,1}){
            s.pen(a+side*7.05*j,b+side*7.05*j,.314,.63,ink,.19);
            if(i%3==0)s.line(a+side*4.17*j,b+side*4.17*j,.334,.192,s.wash(0xeae4c8,a),.211);
        }
    }
    for(int n:{-1,1}){
        for(int j=0;j<27;j++){
            double f=fract((j*.997+(.231+.31*nrand(j,17)))/27.+n*s.f.t*(.02171+.0017*n));
            P a=curve(f),d=unit(curve(f+.01)-curve(f-.01));
            P at=a+d.turn()*(n*(j%3?2.76:5.21));
            if(!s.see(at,8.))continue;
            carriage(s,at,d*double(n),hash(n,j,103),j%3==0?1:j%7==0?2:0,.144);
        }
    }
    for(int i=0;i<13;i++){
        double x=348.+i*43.12;
        if(x>699.)break;
        double y=-1089.+(x-357.)*.683;
        P p{x,y};
        if(!s.see(p,111.))continue;
        Pier{{x,y},107.+(i%3)*17.,28.3,-1.196,i%3==0?0:2,U(413+i)}.paint(s);
    }
}
}
