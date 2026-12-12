#pragma once
#include "sand.h"
#include "viaduct.h"
#include "wharf.h"
namespace wire::town {
inline void chain(Brush& s,P a,P b,double h,U key,int flag=0){
    double l=size(a-b);
    if(!s.see((a+b)*.5,l*.56+11.,h))return;
    int n=std::max(1,(int)std::round(l/3.77));
    P u=(b-a)/n,side=unit(u).turn();
    for(int i=0;i<n;i++){
        P d=a+u*i,v=d+u;
        if(!s.see(d,11.))continue;
        C brown=s.wash(0x696052,d,1.1),dark=s.wash(0x3d3b42,d,1.1),lit=s.wash(0xcda878,d,1.1);
        double shade=s.light.query(d,1.7);
        P e=d-s.light.reach*(h*.88);
        s.line(d,e,-.038,.253,C(0x312f37,.331*(1.-shade)));
        s.pen(e,e+u,-.026,.671,C(0x352b38,.336*(1.-shade)),.027);
        s.p.line(W(d,-.114),W(d,h+.31),.182,dark);
        s.p.dot(W(d,h+.372),.104,lit);
        s.pen(d,v,h,.677,brown);s.pen(d,v,.25,.53,dark);
        if(flag==1){
            s.edge(d,v,.116,h-.119,tint(brown,6.*nrand(key,i)));
            s.pen(d,v,h-.413,.83,lit,.31);
        }else if(flag==2){
            s.edge(d,v,.426,h-.391,s.wash(C(0xbb6440),d,.5));
            s.p.pen(W(d,.17),W(v,h-.33),.941,lit,.319);
        }else for(int j=0;j<4;j++){
            P a0=d+u*(j*.25),b0=a0+u*.25;
            s.p.pen(W(a0,.24),W(b0,h),.376,dark.alpha(.59));
            s.p.pen(W(b0,.24),W(a0,h),.376,dark.alpha(.59));
        }
        if(i%13==5&&flag!=2){
            P q=d+side*.117;
            s.edge(q,q+u*.54,.61,h-.37,s.wash(0xe5ddd0,d));
            for(int side:{-1,1})s.line(q+u*.07,q+u*.486,1.281+side*.143,.174,s.wash(0xaf563b,d));
        }
    }
}
inline void hut(Brush& s,Rect r,double z,double ht,C paint,C metal,U key){
    if(!s.see(r.p,r.w+r.h+ht*3.72,z))return;
    Dice d(key);
    auto w=[&](C c){return s.wash(c,r.p,z+ht);};
    C dark=w(mix(paint,ink,.52));
    bleed(s,r,z+.013,ht,C(0x393142,.44*(1.-.63*s.light.query(r.p,ht))),.045);
    s.solid(r,z+.09,z+ht,w(metal),w(paint),dark);
    auto cap=r.grow(.49);
    s.solid(cap,z+ht-.117,z+ht+.126,w(metal),w(tint(metal,-28.)),dark);
    s.pen(cap.l(),cap.d(),z+ht+.14,.816,dark);
    s.pen(cap.d(),cap.q(),z+ht+.14,.78,w(foil));
    int m=std::max(1,(int)(r.w/.566));
    for(int j=0;j<m;j++){
        double k=(j+.5)/m*2.-1.;
        s.pen(r.r(k,-1.),r.r(k,1.),z+ht+.151,.477,ink.alpha(d(.094,.47)));
    }
    if(r.w>8.33){
        P o=r.r(-.52,.31);
        s.solid({o,1.3,1.04,r.u},z+ht+.14,z+ht+.651,w(0x88938f),w(0xc0bbb0),dark);
        s.p.dot(W(o,z+ht+.713),.384,ink);
    }
    for(int side:{-1,1}){
        int n=max(1,int(r.w/2.44));
        for(int i=0;i<n;i++){
            double t=(i+.5)/n*2.-1.;
            P c=r.r(t,side);
            s.edge(c-r.u*.68,c+r.u*.68,i==1?z+.19:z+.97,z+2.37,w(i==1?C(0x71403e):C(0x3a525d)),.227);
            s.line(c-r.u*.77,c+r.u*.77,z+2.46,.147,w(foil),.31);
        }
    }
}
inline void stockyard(Brush& s,Patch a,int kind,U id){
    if(!s.see(a.p,23.,a.h))return;
    Dice d(id,72);
    auto c=[&](C col){return s.wash(col,a.p,a.h+1.6);};
    auto& p=s.p;
    double length=d(8.17,15.44);
    P shadow=a.p-s.light.reach*1.52;
    s.rect({shadow,length,6.3,a.u},a.h+.04,C(0x433340,.387));
    if(kind==0){
        for(int j=0;j<3;j++)for(int i=0;i<5-j;i++){
            double x=d(-.55,.55),y=(i-(4-j)*.5)*1.434,z=.724+j*1.27;
            V u=a.a(x-.5*length,y,z),v=a.a(x+.5*length,y,z);
            p.line(u,v,1.314,c(0xc1a084));p.line(u+Y*.394,v+Y*.394,.407,c(0xefd2a1),.371);
            for(V point:{u,v}){
                p.dot(point,.697,c(0xb39980),.423);p.dot(point,.51,c(0x453641),.537);
            }
        }
    }else if(kind==1){
        double w=d(3.41,5.93),ht=d(.873,1.87);
        C iron=c(0x834737);
        s.solid(a.rect(0,0,length,w),a.h,a.h+ht,iron,c(0x75463a),ink);
        for(int j=0;j<8;j++){
            double y=((j+.5)/8.-.5)*w;
            p.line(a.a(-length*.518,y,ht+.13),a.a(length*.503,y,ht+.13),.311,c(j%2?C(0xb97040):C(0x744539)));
        }
        for(int j:{-1,1})p.line(a.a(length*.266*j,-w*.51,ht+.18),a.a(length*.266*j,w*.51,ht+.18),.177,c(0x3d373b));
    }else{
        for(int j=0;j<4;j++){
            double x=(j-1.5)*3.12;
            C wood=c(0xb47a49);
            p.line(a.a(x,-1.17,1.369),a.a(x,1.17,1.369),2.277,c(0x41363c));
            for(int side:{-1,1}){
                V e=a.a(x,1.18*side,1.369);
                p.line(e,e+axis(a.v)*(.168*side),2.795,wood);
                p.dot(e,.351,c(0x533b43),.42);
            }
        }
    }
}
inline void lorry(Brush& s,P c,P dir,C paint,U key,double lift=0.,double dust=0.,double b=-.056){
    if(!s.see(c,dust>0?38.:14.,1.5))return;
    Patch m{c,dir,dir.turn(),b};
    auto point=[&](double x,double y,double z){return m.a(x,y,z);};
    auto& p=s.p;
    double sh=s.light.query(c,1.69);
    auto w=[&](C q){return darken(q,sh*.76);};
    C black=w(0x30303a),chrome=w(0xd0ac72),red=w(paint),clay=w(0xb77e51);
    s.rect(m.rect(-.321,0,9.816,3.292),b+.014,C(0x382d39,.72),.031);
    bleed(s,m.rect(.11,.0,9.41,2.92),b+.031,2.43,C(0x3a2f39,.52*(1.-.73*sh)));
    s.solid(m.rect(0,0,8.54,2.612),b+.57,b+1.261,black,black,black);
    for(int j:{-1,1})for(double x:{-3.689,-2.231,3.08}){
        double y=j*1.392;
        V h=point(x,y,.639);
        p.line(h,h+axis(m.v)*(.194*j),1.19,black);
        p.dot(h+axis(m.v)*(.25*j),.287,chrome,.439);
    }
    s.solid(m.rect(3.62,0,2.19,2.58),b+.936,b+1.83,red,red,black);
    s.solid(m.rect(1.978,0,2.141,2.966),b+.943,b+3.15,red,w(0xb87035),black);
    s.solid(m.rect(2.031,0,2.279,3.08),b+2.022,b+2.829,w(0x45586a),w(0x426075),w(0x313645));
    p.line(point(3.17,-1.49,2.92),point(3.17,1.49,2.92),.217,w(foil));
    p.line(point(4.77,-1.383,.883),point(4.77,1.383,.883),.315,chrome);
    p.line(point(1.414,-1.57,1.02),point(1.414,-1.57,3.82),.214,black);
    p.dot(point(1.414,-1.57,3.83),.17,w(foil));
    for(int side:{-1,1}){
        p.dot(point(4.786,1.026*side,1.456),.256,w(foil));
        p.line(point(2.68,.88*side,2.61),point(2.88,1.846*side,2.65),.113,black);
        p.dot(point(2.88,1.846*side,2.65),.21,chrome);
    }
    double rot=.931*lift;
    auto bed=[&](double x,double y,double z){return point(-4.648+x*std::cos(rot)-z*std::sin(rot),y,1.61+x*std::sin(rot)+z*std::cos(rot));};
    auto side=[&](double y){p.quad(bed(.0,y,0.),bed(5.17,y,0.),bed(5.17,y,1.61),bed(0.,y,1.61),w(0xa66639));
        p.line(bed(0,y,1.63),bed(5.17,y,1.63),.161,chrome);
        for(int i=0;i<5;i++)p.line(bed(i*1.266,y,0.),bed(i*1.266,y,1.6),.162,red,.373);
    };
    p.quad(bed(0.,-1.512,.0),bed(.0,1.512,.0),bed(5.17,1.512,.0),bed(5.17,-1.512,.0),w(0x62403a));
    p.quad(bed(.0,-1.57,1.1),bed(0.,1.57,1.1),bed(5.16,1.57,1.1),bed(5.16,-1.57,1.1),clay);
    for(double x:{0.,5.17})p.quad(bed(x,-1.52,0.),bed(x,1.52,0.),bed(x,1.52,1.57),bed(x,-1.52,1.57),red);
    side(-1.477);side(1.477);
    Dice d(key,45);
    for(int i=0;i<31;i++){
        double x=d(.0,4.77),y=d(-1.27,1.27);
        p.dot(bed(x,y,d(1.04,1.51)),d(.276,.524),tint(clay,d(-24.,17.)));
    }
    if(dust>0.)for(int j=0;j<64;j++){
        double u=fract(d()+s.f.t*.173);
        double x=-4.72-u*17.55;
        V v=point(x,d(-1.39,1.39)+u*d(-2.34,2.24),.64+u*d(.46,3.61));
        p.dot(v,d(.27,.86)+u*1.921,w(0xe4b77d).alpha(.129*dust*(1.-u)*smooth(.0,.16,u)),.273);
    }
}
inline void crawler(Brush& s,P c,P look,U id){
    if(!s.see(c,24.,3.6))return;
    double t=s.f.t;
    double offset=.961*std::sin(t*.309+id)*(.21+.79*smooth(16.,22.,t));
    Patch track{c,look,look.turn(),-.078};
    P aim=look*std::cos(offset)+look.turn()*std::sin(offset);
    Patch arm{c,aim,aim.turn(),1.17};
    auto w=[&](C a){return s.wash(a,c,2.49,.834);};
    auto& p=s.p;
    C metal=w(0xcb7739),ink=w(0x39313a),enamel=w(0xf2ac36),rams=w(0xe4d49d);
    s.rect(track.rect(.1,0,6.728,4.51),-.061,C(0x312836,.67));
    for(int j:{-1,1}){
        p.line(track.a(-2.38,j*1.792,.617),track.a(2.38,j*1.792,.617),1.259,ink);
        for(int i=-5;i<=5;i++)p.line(track.a(i*.51,j*1.271,1.125),track.a(i*.51,j*2.37,1.125),.119,w(0x85755d));
    }
    drum(s,c,.82,1.43,1.86,1.74,ink,enamel);
    s.solid(arm.rect(-.612,0,5.17,3.792),1.31,3.274,enamel,metal,ink);
    s.solid(arm.rect(.723,-1.148,2.41,1.553),2.43,4.29,enamel,metal,ink);
    s.solid(arm.rect(.764,-1.172,2.481,1.614),2.66,4.03,w(0x436171),w(0x43596a),ink);
    for(int i=-3;i<=3;i++)p.line(arm.a(-1.74,i*.391,2.167),arm.a(-2.71,i*.391,2.162),.151,ink);
    double x=6.31+.793*std::sin(t*.586+id),h=5.91+.871*std::sin(t*.637+.3*id);
    V base=arm.a(.97,.45,1.3),a=arm.a(x*.547,.45,h*.757),b=arm.a(x,.45,h);
    V wrist=arm.a(x+1.957+1.16*std::cos(t*.65+id),.45,.021+.91*std::sin(t*.52+id*.98));
    auto segment=[&](V a,V b,double width){
        p.line(a,b,width,metal);
        p.line(a+Y*.276,b+Y*.276,width*.53,enamel,.387);
        p.dot(a,width*.43,ink,.461);p.dot(a,width*.193,rams,.52);
    };
    segment(base,a,.87);segment(a,b,.736);segment(b,wrist,.562);
    p.line(base+Y*.4,a-axis(aim)*.57,.314,ink);
    p.line(a-axis(aim)*.46,b+Y*.582,.276,rams);
    p.line(b+Y*.492,wrist+Y*.483,.242,rams);
    p.line(wrist-axis(arm.v)*1.1,wrist+axis(arm.v)*1.1,1.41,ink);
    p.line(wrist-axis(aim)*.907-axis(arm.v)*1.1,wrist-axis(aim)*.907+axis(arm.v)*1.1,.387,metal);
    auto dark=[&](V a){return W(G(a)-s.light.reach*(a.y-concourse),-.062);};
    p.line(dark(base),dark(a),.714,C(0x3f303c,.374));p.line(dark(a),dark(b),.594,C(0x372332,.368));
    p.line(dark(b),dark(wrist),.492,C(0x49303a,.373));
}
inline void storage(Brush& s){
    // A patched green board fence near the lorries. The panels break at
    // each working gate and in a few places the rails have disappeared.
    constexpr double sections[][2]={{-816,-713},{-692,-619},{-603,-480},{-451,-339},{-326,-243},{-207,-122},{-93,28},{41,116},{139,198},{229,391},{419,617},{654,719}};
    for(auto& r:sections){
        double v=.5*(r[0]+r[1]);
        P a{-156.28,r[0]},b{-156.28,r[1]};
        if(!s.see((a+b)*.5,size(b-a)*.62+41.))continue;
        chain(s,a,b,2.11,hash((int)v,102),r[1]<-270.?1:0);
        chain(s,a,a-E*14.,2.11,hash((int)v,779));
        if(v<-760.||v>650.)continue;
        for(int j=0;j<5;j++){
            Dice d(int(v),j+163);
            P c{-162.457,d(r[0]+7.,r[1]-7.)};
            if(!s.see(c,18.,2.))continue;
            if(d.chance(.63)){
                P bend=unit(P{.91,d(-.42,.72)});
                carriage(s,c,bend,hash(j,630,int(v)),d.chance(.17)?2:0,.013);
            }
        }
    }
    static constexpr int huts[][3]={
        {-177,-633,1},{-186,-581,1},{-174,-551,0},{-198,-499,0},{-200,-477,1},{-196,-451,2},
        {-181,-392,1},{-176,-351,0},{-184,-282,2},{-171,-264,1},{-187,-238,1},
        {-185,-188,2},{-173,-169,1},{-173,-146,0},{-173,-48,1},{-174,-26,1},
        {-222,121,0},{-237,159,2},{-185,176,0},{-167,234,1},{-174,275,0},{-188,289,2},
        {-184,346,1},{-197,365,0},{-194,385,0},{-193,442,1},{-184,462,2},
        {-304,-504,2},{-344,-571,0},{-281,-573,0},{-288,-548,2},{-276,-312,1},
        {-378,-238,1},{-367,-222,2},{-356,-201,0},{-403,62,1},{-399,102,0}
    };
    int j=0;
    for(auto& h:huts){
        Dice d(++j,813);P p{double(h[0]),double(h[1])};
        if(!s.see(p,28.,2.7))continue;
        P dir=bearing(pi*.5+d(-.141,.114));
        if(h[2]==2){
            stockyard(s,{p,dir,dir.turn(),-.066},d.pick(3),713+j);
        }else{
            U roof[]={0x477a78,0x998771,0xd1be99,0x9e523d,0x976c57,0xbf7551};
            hut(s,{p,d(11.4,18.39),d(4.02,8.65),dir},-.066,d(2.779,4.14),h[2]?C(0xb88b58):C(0x86604c),roof[d.pick(6)],935+j);
        }
    }
    for(int i=0;i<87;i++){
        Dice d(i,6611);
        P c{d(-215.,-161.),d(-731.,581.)};
        if(!s.see(c,24.))continue;
        if(i%8==0)stockyard(s,{c,N,-E,-.063},d.pick(3),567+i);
        else{
            for(int j=0;j<13;j++){
                P u=c+P{d(-3.,2.7),d(-4.,5.76)};
                double l=d(.58,4.316);
                s.line(u,u+P{d(-2.9,1.54),l},-.019,d(.104,.53),s.wash(d.chance(.524)?C(0x7d4b3d):C(0xbb9b67),u,.42));
            }
        }
    }
}
inline void tipSite(Brush& s){
    storage(s);
    // Battered concrete spuds and a crane scow tied close to the new bank.
    for(auto& c:std::array<P,4>{P{-409.,-523.},P{-438.,-272.},P{-449.,-63.},P{-457.,129.}}){
        if(!s.see(c,101.,5.))continue;
        P d=unit(P{c.y<-240.?-.181:-.041,1.});
        P m={banks(fill,c.y).w-6.81,c.y};
        floats(s,m-d*33.,m+d*32.,hash((int)c.y,912));
        for(int side:{-1,1}){
            P v=m+d*(31.*side);
            s.p.line(W(v,water),W(v,4.6),.861,0x5f4a42);
            s.p.line(W(v,4.6),W(v,5.72),.868,0xc5b586);
            s.p.line(W(v,2.),W(v+E*9.,-.1),.141,0x46414a);
        }
    }
    for(int i=0;i<3;i++){
        P target=i==0?P{-480.,-59.}:i==1?P{-445.,-271.}:P{-406.,-521.};
        if(!s.see(target,139.,6.))continue;
        P along=unit(P{i==0?-.028:-.189,1.});
        P c={banks(fill,target.y).w-(i==0?23.77:21.04),target.y};
        Patch deck{c,along,along.turn(),water};
        if(i==0){
            Ship scow(s,c,along,303,0xad7148);
            scow.ghost(57.,18.2,2.48);scow.hull(59.,19.77,2.287,0x95674c,0x5e4345,0);
            crane(s,deck.b(1.,-.2),water+2.31,unit(P{.94,-.571}),57.43,.795,812,1,true);
            for(int side:{-1,1}){
                P a=deck.b(-20.,6.89*side);
                s.p.line(W(a,water+.671),W(a,12.4),1.23,0x473e43);
                s.p.line(W(a,11.5),W(a,12.8),1.236,0xe5c081);
                s.p.pen(W(a,11.97),deck.a(-7.68,.57*side,4.),.779,ink);
            }
            hut(s,deck.rect(-17.8,0,10.47,7.6),water+2.34,4.01,0x984d36,0xe3c792,192);
            Ship assist(s,deck.b(-39.7,7.73),along,830,0xb56437);assist.tug(0,false,false);
        }else{
            Ship barge(s,c,along,626+i,0x9f5a46);
            barge.barge(i==1?60.:74.,i==1?14.9:17.06,i==1);
            for(int side:{-1,1}){
                V v=deck.a(25.*side,-4.11,2.11);
                s.p.line(v,deck.a(31.*side,-13.4,5.26),.194,0x44363b);
            }
        }
    }
    // The two yellow lattice jibs sit at opposite ends of the work.
    crane(s,{-373.,-493.},.11,unit(P{-.963,-.342}),54.7,.687,1515,2,true);
    crane(s,{-409.,-268.},.12,unit(P{-.951,.36}),46.7,.549,5141,2,true);
    crane(s,{-391.,287.},.11,unit(P{-.73,.68}),48.32,.85,656,2,true);
    crane(s,{-208.,-421.},.077,unit(P{-.37,-.91}),40.3,.72,7667,2);
    crawler(s,{-313.,-293.},unit(P{.81,-.48}),573);
    crawler(s,{-397.,-187.},unit(P{.862,.074}),887);
    crawler(s,{-348.,208.},unit(P{.33,.76}),634);
    crawler(s,{-268.,-602.},unit(P{.84,-.48}),562);
    crawler(s,{-386.,-13.},unit(P{-.13,-.91}),434);
    static constexpr double trucks[][4]={{-395.,-289.,1.86,0.},{-398.,-303.,1.86,0.},{-227.,-297.,1.23,0.},{-391.,-121.,1.81,.61},{-319.,-311.,.262,.811},{-423.,59.,1.54,.75},{-419.,93.,1.63,.0},{-183.,-151.,-1.66,.0},{-217.,-373.,1.81,.0},{-208.,-346.,1.62,.0},{-234.,79.,-1.19,.0},{-197.,169.,1.43,.0}};
    int i=0;
    for(auto& a:trucks){
        double lift=a[3]+.132*std::sin(s.f.t*.489+i)*(a[3]>0);
        lorry(s,{a[0],a[1]},bearing(a[2]),i%3==1?C(0xa8412b):C(0xe6a333),311+i,lift);i++;
    }
    Trace tr{s,13,7.69};
    for(int j=0;j<2;j++){
        auto path=[&](double t){
            if(j==0)return tr.curve({-149.,-441.},{-297.,-428.},{-236.,-176.},{-287.,-129.},t);
            return tr.curve({-423.,-17.},{-438.,72.},{-429.,286.},{-398.,479.},t);
        };
        double u=sat((s.f.t+(j?43.5:12.1))/(j?133.64:92.41));
        P a=path(u),d=unit(path(u+.0001)-path(u-.0001));
        lorry(s,a,d,j==1?C(0xa84634):C(0xe8a931),910+j,0.,.67*smooth(0.,.13,u)*smooth(1.,.91,u));
    }
}
}
