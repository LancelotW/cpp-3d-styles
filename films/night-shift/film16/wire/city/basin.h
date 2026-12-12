#pragma once
#include "yards.h"
namespace wire::town::yard {
inline void roundhouse(Brush& s){
    P centre{-3236.,-1219.};
    if(!s.see(centre,645.,31.))return;
    P u=bearing(-.188),v=u.turn();
    Patch w{centre,u,v,-.231};
    ballast(s,w.move(-1.,-4.),468.,241.,701);
    C tar=0x333440,brick=0x90463e,dark=0x59373f,top=0x60535a;
    s.disk(centre,-.107,25.9,25.9,0x473b44,.022,34);
    s.disk(centre,-.049,23.2,23.2,0xa98f70,.047,34);
    s.disk(centre,.029,21.07,21.07,0x4c4248,.063,32);
    // The motionless table. One spoke is rusty where the canopy has gone.
    for(int i=-2;i<=2;i++){
        P a=centre+v*(.735*i),b=centre+u*(249.-std::abs(i)*2.41)+v*(.735*i);
        s.pen(a-u*21.74,b,.14,.665,i==0?C(0x393341):C(0xbc9a76));
    }
    s.line(centre-u*22.17,centre+u*22.17,.7,3.83,0x503938);
    s.pen(centre-u*22.17,centre+u*22.17,1.03,.591,0xd6a15e);
    s.solid(w.rect(-19.7,-3.47,4.4,3.7),-.13,3.11,0xb8956e,brick,dark);
    constexpr int count=25;
    for(int j=0;j<count;j++){
        double a=-.188+pi+.1491*(j-12.);
        P d=bearing(a),t=d.turn();
        Dice rng(j,817);
        auto pin=[&](double r,double side,double h){
            return W(centre+bearing(a+.07455*side)*r,h);
        };
        auto wall=[&](double x,double z,double h,C body){
            s.p.quad(pin(x,-1.,z),pin(x,1.,z),pin(x,1.,h),pin(x,-1.,h),body);
        };
        auto cover=[&](double l,double r,double z,double h,C c){
            s.p.quad(pin(l,-1.,z),pin(l,1.,z),pin(r,1.,h),pin(r,-1.,h),c);
        };
        s.line(centre+d*21.9,centre+d*54.,.11,2.96,0x614b47,.041);
        for(double edge:{-.729,.729})s.pen(centre+d*21.9+t*edge,centre+d*54.+t*edge,.182,.619,0xc29562,.061);
        double r=j<8?82.94:88.79;
        wall(r,-.31,11.73,dot2(d,s.light.to)>.1?brick:dark);
        if(j%4!=2)wall(48.7,-.1,9.22,0x5c3640);
        s.p.line(pin(48.6,0.,.91),pin(48.6,0.,7.97),4.771,j%7?C(0x393842):C(0x93504b));
        for(double side:{-1.,1.}){
            auto a=pin(48.7,side,-.17),b=pin(48.7,side,9.48);
            s.p.line(a,b,.965,brick);
            s.p.line(b,pin(r,side,11.75),.495,C(0x4d3841));
        }
        if(j==7||j==8||j==12)continue;
        C roof=tint(top,rng(-9.,9.));
        cover(48.7,67.92,9.34,13.41,roof);
        wall(67.92,13.25,15.74,tar);
        cover(67.92,r,15.748,11.72,tint(roof,21.71));
        s.p.pen(pin(48.7,-1.,9.34),pin(48.7,1.,9.34),.764,0xe2b67e);
        s.p.pen(pin(67.91,-1.,15.82),pin(67.91,1.,15.82),.747,0xe2b67e);
        s.p.pen(pin(r,-1.,11.75),pin(r,1.,11.75),.688,tar);
        s.p.line(pin(52.,.351,10.04),pin(60.2,.351,12.17),1.52,0x8d9390);
        s.p.line(pin(77.,0.,12.13),pin(77.,0.,17.11),1.137,tar);
    }
    for(int j=0;j<4;j++){
        double y=-126.7-j*24.36;
        shed(s,w.rect(26.,y,183.,23.94),-.172,8.845,4.625,brick,top,281+j);
        shed(s,w.rect(-129.,y,104.,23.41),-.162,9.63,4.011,brick,0x927663,936+j);
    }
    chimney(s,w.b(104.,-216.),.32,64.,5.16,491,0x794234);
    chimney(s,w.b(87.,-214.),.32,56.,5.26,492,0x8d4437);
    for(int i=0;i<2;i++){
        shed(s,w.rect(-99.2+i*117.,118.,114.,42.),-.17,12.6,3.82,0x87413c,0x86594b,348+i);
        shed(s,w.rect(-124.52+i*144.,171.,123.,36.),-.13,7.82,4.31,0x9a503e,0x655457,459+i);
    }
    P t=w.b(-97.3,-61.);
    for(int side:{-1,1}){
        for(int i:{-1,1}){
            auto a=W(t+u*(i*4.61)+v*(side*4.61),.2);
            auto b=W(t+u*(i*3.61)+v*(side*3.61),23.41);
            s.p.line(a,b,1.219,0x473039);
            s.p.line(a,b-axis(v)*(side*7.219),.783,0x59383a);
        }
    }
    drum(s,t,21.81,33.91,7.96,7.96,0x903f30,0x553a40,13,true);
    drum(s,t,33.62,37.7,8.45,.31,0x52434b,0x61525c,13);
    for(int j=0;j<5;j++)grove(s,w.b(71.+j*31.,92.-j*10.),-.09,59.,27.,u,24,11.37,j+317,.49);
    crossing(s,w.move(181.,61.),-78.,448.,10,0,3,438);
    crossing(s,w.move(191.,-74.),-88.,427.,9,0,4,761);
    crossing(s,w.move(-329.,-49.),-176.,182.,8,0,3,353);
    crossing(s,w.move(-312.,-101.),-197.,157.,7,0,4,473);
}

// Black timber legs, raking iron girders and two chutes above a floating
// string of coal scows. The coal dust has stained the stone apron purple.
inline void coal(Brush& s){
    P p{-1918.,-1482.},u=bearing(-.247);
    if(!s.see(p,458.,21.))return;
    Patch w{p,u,u.turn(),.32};
    FrameWork iron{s,C(0x41333d),C(0x9b5b39)};
    for(int row:{-1,1}){
        double y=row*8.61;
        for(double sign:{-1.,1.}){
            double r=y+sign*.74;
            s.pen(w.b(-353.,r),w.b(166.,r),.42,.731,0x594049,.284);
            s.pen(w.b(-353.,r-.43),w.b(166.,r-.43),.429,.472,0xebbb71,.298);
        }
        Patch a=w.move(row==1?119.:47.,y,0.);
        for(int side:{-1,1}){
            double v=side*5.31;
            auto l=a.a(-12.41,v,0.),m=a.a(12.41,v,0.);
            auto q=a.a(9.56,v*.834,33.45),k=a.a(-9.56,v*.834,33.45);
            iron.truss(l,k,q,m,7,.923,true);
            s.p.line(k+Y*3.19,q+Y*3.19,1.843,0x71453d);
            s.p.line(k,q,1.371,0x59404a);
        }
        s.solid(a.rect(0,0,21.3,11.86),31.49,37.18,0xa75d38,0x913d34,0x533139);
        shed(s,a.rect(0,0,21.76,12.76),37.17,.52,3.76,0x965345,0x6f4a44,816+row);
        V hinge=a.a(2.11,row*3.2,23.34),end=a.a(1.86,row*23.93,10.6);
        V tip=a.a(1.1,row*25.34,9.7);
        s.p.line(hinge,end,3.88,ink);
        s.p.line(hinge+Y*.49,end+Y*.49,2.77,0x9c5b40,.571);
        s.p.line(end,tip,4.07,0x503741);
        for(int j:{-1,1}){
            auto t=a.a(j*9.1,row*4.13,33.09);
            s.p.pen(t,end,.786,0x352d39);
            s.p.pen(t,hinge,.71,ink);
        }
        for(double k:{20.,87.,152.}){
            Rect bay=w.rect(k,y,13.8,3.3);
            s.solid(bay,.81,3.61,0x45353a,0x70413d,0x4a3741);
            s.pen(bay.d(),bay.q(),3.77,.693,0xb77545);
        }
        for(int j=-1;j<2;j++){
            double x=83.5+j*51.3;
            P c=w.b(x,row*32.387);
            Patch deck{c,u,u.turn(),water+2.113};
            Ship barge(s,c,u,441+j+row*86,0x53333b);
            barge.ghost(50.,13.83,2.31);
            s.solid(deck.rect(0,0,50.1,13.73),water-.04,water+2.07,0x734332,0x68403b,0x2a3141);
            s.solid(deck.rect(0,0,48.22,11.84),water+1.63,water+2.53,0x39313c,0x60403b,0x4e3738);
            for(int m=-2;m<=2;m++){
                auto q=deck.a(8.89*m,0.,1.68),l=deck.a(8.89*m-4.2,-5.52,.61),d=deck.a(8.89*m-4.2,5.52,.61);
                s.p.tri(l,d,q,0x342b36);
                s.p.tri(d,q,d+axis(u)*8.39,0x2c2b36);
                s.p.tri(l,q,l+axis(u)*8.39,0x38313c);
                s.pen(deck.b(m*8.89+4.17,-6.21),deck.b(m*8.89+4.17,6.21),water+2.55,.533,0xbc7040);
            }
        }
        shed(s,w.rect(-110.,y,126.,16.3),-.174,8.214,3.54,0x905039,0x69525a,319+row);
        for(int i=0;i<12;i++){
            auto end=w.b(-216.-i*12.,y);
            s.line(end,end+u*10.67,2.146,3.291,i%3?C(0x824536):C(0x674144));
            s.pen(end,end+u*10.67,2.8,.872,0x39383b);
        }
    }
    P c=w.b(-69.,-31.);
    shed(s,w.rect(-68.,-28.,51.,16.),-.28,13.6,4.4,0x914b38,0x81483a,163);
    for(int i=0;i<2;i++)chimney(s,c+u*(12.19*i),6.34,34.+2.67*i,3.81,887+i,0x743f33);
}
// Several sizes of tug are ashore. Only the travelling crane is active.
inline void drydock(Brush& s){
    P u=bearing(-.262);Patch base{{-1979.,-1663.},u,u.turn(),.156};
    if(!s.see(base.p,376.,18.))return;
    for(int j=0;j<3;j++){
        double l=86.-18.*j,w=21.2-2.7*j;
        double x=64.-6.*j,y=-27.2*j;
        Patch bed=base.move(x,y);
        s.solid(bed.rect(0,0,l,w),water-.33,water+.821,0x694638,0x523536,0x3d303c);
        for(int side:{-1,1}){
            auto wall=bed.rect(0.,side*(w*.5-1.48),l,2.96);
            s.solid(wall,water+.03,3.433,0xa85c40,0x6c3a36,0x423038);
            s.pen(wall.l(),wall.d(),3.511,.739,0x332c38);
            for(int k=0;k<13;k++){
                double v=(k-6)*l/13.;
                auto foot=bed.b(v,side*w*.37),head=bed.b(v,side*w*.497);
                s.pen(foot,head,3.57,.574,0xf7cc85);
            }
        }
        if(j!=1){
            Ship work(s,bed.b(-8.,0.),bed.u,836+j,0xaa654a);
            work.deck.h=water+.87;
            work.tug(0.,false,false);
            if(j==0){
                Ship second(s,bed.b(22.,0.),-bed.u,623,0xf4be63);
                second.deck.h=water+.87;
                second.tug(0.,false,false);
            }
        }
        floats(s,base.b(-3.1,y+w*.54),bed.b(-l*.31,w*.54),1687+j);
    }
    for(int j=0;j<4;j++){
        double y=-7.99-j*24.62;
        auto r=base.rect(-63.,y,83.7,19.41);
        shed(s,r,-.21,j%2?7.21:9.36,3.66,0x93443a,0x614846,273+j,j==0);
    }
    for(int side:{-1,1}){
        auto a=base.b(-7.+side*2.8,17.5),b=base.b(-7.+side*2.8,-110.);
        s.line(a,b,.1,.731,0x44323a);
    }
    double y=-57.+13.71*std::sin(.061*s.f.t+.391);
    crane(s,base.b(-7.,y),.25,u,38.6,.793,2741,1,true);
}
inline void outskirts(Brush& s){
    // Wavy strips of marsh grass run into the old freight approaches.
    if(!s.see({-2544.,-1673.},1150.,9.))return;
    for(int j=0;j<15;j++){
        Dice r(j,162);P a{-2310.-j*46.3,-1767.+j*11.81};
        P u=bearing(-.22);
        if(j<6)a.x+=62.;
        P b=a-u*r(39.,126.);
        double w=r(10.,26.);
        s.line(a,b,-.123,w,C(0x696b42,.7),.023);
        s.line(a,b-u*35.,-.11,w*.46,C(0x454e40,.64),.027);
        grove(s,mixP(a,b,.421),-.079,size(a-b),w*.61,u,18,8.6,388+j,.51);
    }
    for(int j=0;j<12;j++){
        P u=bearing(-.247);
        P c{-2211.-38.*j,-1540.+9.41*j};
        grove(s,c,-.121,42.87,12.51,u,13,11.35,1617+j,.61);
    }
    for(int j=0;j<7;j++){
        P a={-2193.-j*67.,-1143.+j*16.91};
        P u=bearing(-.218);
        grove(s,a,-.16,49.,9.91,u,11,10.16,821+j,.47);
    }
}
inline void industry(Brush& s){
    sidings(s);roundhouse(s);coal(s);drydock(s);outskirts(s);
}
}
