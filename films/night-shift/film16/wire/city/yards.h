#pragma once
#include "Jersey.h"
#include "trees.h"
namespace wire::town::yard {

// The track fan folds round the empty passenger platforms. These last
// sidings are being lifted. Cinders, thin rails, cut timbers and long
// grass all have a direction, even a quarter of a mile above them.
inline void ballast(Brush& s,Patch r,double length,double span,U seed){
    Dice m(seed,551);
    if(!s.see(r.p,.7*length+.7*span,0))return;
    s.rect(r.rect(0.,0.,length,span),r.h,C(0x6c5652,.39),.018);
    for(int i=0;i<112;i++){
        double x=m(-.47,.45)*length,y=m(-.51,.5)*span;
        double l=min(.498*length-x,m(6.,.239*length));
        if(l<=1.)continue;
        C coat=m.pick(3)?C(0x443d45):C(0xd6a36c);
        s.line(r.b(x,y),r.b(x+l,y+m(-.86,.75)),r.h+.022,m(.38,4.),coat.alpha(m(.14,.38)),.044);
    }
}
inline void crossing(Brush& s,Patch p,double lo,double hi,int n,int lower,int upper,U key){
    P v=p.v;
    double span=5.864*(n-1);
    Patch base=p.move(.5*(lo+hi),0.,-.03);
    double w=hi-lo;
    ballast(s,base,w+3.,span+4.16,key);
    for(int j=0;j<n;j++){
        Dice d(key,j);
        double y=j*5.864-span*.5;
        double gather=d(.164,.342);
        auto at=[&](double t){
            double f=smooth(.0,gather,t);
            return p.b(mix(lo,hi,t),y*f+.228*y*(1.-f)-.309*y*smooth(.677,.967,t));
        };
        P a=at(.0);
        for(int i=1;i<=13;i++){
            double u=i/13.;
            P b=at(u);
            s.line(a,b,p.h,3.37,C(0x624b47,.71),.087);
            for(int edge:{-1,1}){
                P r=v*(.724*edge);
                s.pen(a+r,b+r,p.h+.043,.542,edge==1?C(0xb88965):C(0x353543),.097);
            }
            a=b;
        }
        int count=lower+d.pick(upper-lower+1);
        double x=mix(lo,hi,d(.329,.511));
        for(int j=0;j<count;j++){
            if(x>mix(lo,hi,.681))break;
            double l=d(9.8,15.31);
            P a=p.b(x,y),b=p.b(x+l,y);
            C body=(j%7)?C(0x783c39):C(0x9b704a);
            if(d.chance(.24))body=d.chance(.57)?C(0x525056):C(0xb86a42);
            s.line(a,b,p.h+1.,3.35,ink);
            s.line(a,b,p.h+d(2.92,4.18),3.14,tint(body,d(-5.,41.)));
            s.pen(a,b,p.h+4.18,.63,C(0xe0ac70,.787));
            s.pen(a-v*1.33,a+v*1.33,p.h+4.19,.689,C(0x51363b,.84));
            x+=l+.85;
        }
    }
}

// Short west-bank car float. A diesel switcher pushes the cut out over
// the jointed bridge. Its two empty idlers keep the engine on the bank.
struct FloatTrack {
    Patch road;
    U key;
    static double crown(double x){return -.21+1.69*smooth(-173.,6.,x);}
    V pin(double x,double y,double dh=0)const{return W(road.b(x,y),crown(x)+dh);}
    void stock(Brush& s,double x,int n,double speed)const{
        Dice r(key,n);
        bool engine=n==8;
        bool empty=n==6||n==7;
        double length=engine?15.1:14.31;
        double h=crown(x);
        Patch p=road.move(x,0.,h-road.h);
        if(!s.see(p.p,14.3,h))return;
        Rect wagon{p.p,length,3.072,p.u};
        s.line(p.b(-7.712,0.),p.b(7.712,0),h+.684,.631,0x292d37);
        for(int side:{-1,1}){
            s.line(p.b(side*5.1-1.67,0),p.b(side*5.1+1.67,0),h+.547,2.83,0x36323d);
        }
        s.solid(wagon,h+.762,h+1.271,0xa77d5c,0x643538,0x2f2a39);
        if(empty){
            s.line(p.b(-7.,0.),p.b(7.,0.),h+1.436,.89,ink);
            for(int i=-5;i<6;i++){
                s.pen(p.b(i*1.29,-1.45),p.b(i*1.29,1.45),h+1.401,.485,0x664837);
            }
        }else if(engine){
            s.solid(p.rect(-1.,0.,12.28,2.52),h+1.27,h+3.89,0x76554a,0x704042,0x573139);
            s.solid(p.rect(-5.02,0,3.37,3.11),h+1.28,h+4.417,0xf0b361,0xb24e33,0x542c2d);
            for(double y:{-1.62,1.62}){
                s.line(p.b(-6.41,y),p.b(-3.67,y),h+3.57,.81,0x373a47);
                s.pen(p.b(-6.79,y),p.b(6.79,y),h+1.88,.649,0xe89847);
            }
            P chimney=p.b(-1.34,0.);
            s.p.line(W(chimney,h+3.64),W(chimney,h+4.27),.614,0x28242e);
            for(double dx:{1.1,2.51,3.93})s.p.dot(p.a(dx,0.,3.958),.59,0x443638);
            if(speed>.12)smoke(s,W(chimney,h+4.22),.61,key,0x47505e,.694);
        }else{
            U coats[]={0x993d33,0xc27935,0x743f38,0xb04d35,0xa05d48,0x864343};
            C pigment=coats[r.pick(6)];
            if(n==3){
                s.line(p.b(-6.2,0),p.b(6.2,0),h+2.51,2.637,0x433a44);
                s.pen(p.b(-5.6,-.42),p.b(5.6,-.42),h+3.738,.754,0xb29a80);
                s.p.dot(p.a(0,0,3.931),.6,0x56444b);
                return;
            }
            s.solid(wagon.grow(-.11),h+1.241,h+4.536,tint(pigment,29.),pigment,tint(pigment,-31.));
            s.pen(wagon.l(),wagon.d(),h+4.61,.59,0x3b2d36);
            s.pen(wagon.j(),wagon.q(),h+4.61,.543,0xeeb678);
            s.pen(wagon.d(),wagon.q(),h+4.61,.718,0x3c2934);
            s.line(p.b(-7.,.0),p.b(7.,.0),h+4.66,.562,0xc2936b);
        }
    }
    void draw(Brush& s)const{
        if(!s.see(road.b(-127.,0.),611.,5.))return;
        double t=s.f.t;
        auto rail=[&](double a,double b){
            s.p.line(pin(a,0.,-.12),pin(b,.0,-.12),3.4,0x55454a,.07);
            for(int side:{-1,1}){
                auto l=pin(a,.72*side,.08),r=pin(b,.72*side,.08);
                s.p.pen(l,r,.813,side==1?C(0xb49a7d):C(0x423238),.12);
            }
        };
        P centre=road.b(106.87,0.);
        Patch deck{centre,road.u,road.v,1.258};
        if(s.see(centre,117.,4.)){
            auto a=deck.rect(0.,0.,120.,13.67);
            Ship float0(s,centre,deck.u,key,0x77574a);
            float0.ghost(120.,13.7,5.8);
            s.solid(a,water-.12,.51,0x825441,0x5c3836,0x2f303e);
            s.solid(a.grow(.45),.45,1.33,0x9b7152,0xad593f,0x573334);
            for(int side:{-1,1}){
                double y=6.48*side;
                s.pen(deck.b(-60.,y),deck.b(60.,y),1.46,.871,0xf2b076);
                for(double offset:{-1.,1.}){
                    double u=side*4.06+.72*offset;
                    s.pen(deck.b(-48.,u),deck.b(59.,u),1.46,.574,offset<0?C(0xc6a67a):C(0x392f3d));
                }
            }
            for(int j=0;j<22;j++){
                double x=-54.12+j*5.19;
                s.p.dot(deck.a(x,6.99,.19),.86,0x352c35);
            }
            Ship assist(s,deck.b(13.,-11.942),-deck.u,key+37,0xd29542);
            assist.tug(0.,false,false);
            for(int sign:{-1,1}){
                s.p.pen(deck.a(11.+sign*11.,-8.27,.23),deck.a(13.+sign*16.,-6.78,.31),.64,ink);
            }
        }
        double last=-557.;
        for(double x:{-336.,-173.,-140.,-110.,-70.,-27.,0.,44.,166.}){
            rail(last,x);last=x;
        }
        // A long family of switches above the old float loop.
        for(int j=0;j<6;j++){
            double x0=-211.-j*36.42;
            double y1=7.77+j*6.89;
            V o=pin(x0,0.);
            for(int k=1;k<=8;k++){
                double x=x0-k*44.;
                V q=pin(x,y1*smooth(0.,.61,k/8.));
                s.p.line(o,q,2.78,C(0x553e45,.76),.043);
                s.p.pen(o,q,.581,C(0xe5b583,.89),.093);
                o=q;
            }
        }
        double nose=mix(-174.,111.,smooth(-7.,149.6,t));
        double speed=mix(-174.,111.,smooth(-7.,149.6,t+.5))-mix(-174.,111.,smooth(-7.,149.6,t-.5));
        for(int j=0;j<9;j++)stock(s,nose-15.33*j,j,speed);
    }
};
inline void sidings(Brush& s){
    // Small wedge of the Harsimus yard and the turning basin. The top
    // edge of the roof ridge and the railheads both catch the morning sun.
    if(s.see({-2260.,924.},991.,11.)){
        auto u=bearing(-.218);Patch p{{-2513.,655.},u,u.turn(),-.218};
        crossing(s,p,0.,582.,11,0,4,721);
        crossing(s,p.move(-72.,548.),-130.,577.,10,1,4,502);
        for(int i=0;i<5;i++){
            P pos={-2154.+i*68.,1286.-i*15.25};
            shed(s,{pos,57.4,29.72,u},-.231,7.42,4.42,0x8d463b,0x997b65,611+i);
        }
    }
    if(!s.see({-2393.,-1192.},1168.,11.))return;
    P u=bearing(-.18);
    const Patch gantry{{-1806.,-1226.},u,u.turn(),0.};
    FloatTrack{gantry,9541}.draw(s);
    auto bank=[&](P p,double bearing0){P u=bearing(bearing0);return Patch{p,u,u.turn(),-.197};};
    crossing(s,bank({-2849.,-1445.},-.239),-.0,758.,15,0,7,568);
    crossing(s,bank({-2704.,-1479.},-.348),-.0,614.,12,0,6,313);
    crossing(s,bank({-2691.,-710.},-.217),.0,519.,12,3,8,877);
    // Corrugated sheds for less than carload freight and a freight house.
    for(int i=0;i<4;i++){
        Patch r=bank({-2338.+i*63.,-1589.-i*15.17},-.239);
        shed(s,r.rect(3.,11.2,57.7,16.3),-.14,8.67,3.91,0x99614b,0x645358,631+i,1);
        s.solid(r.rect(-1.3,-5.,48.4,11.2),-.15,1.63,0xac8760,0x785749,ink);
        for(int j=0;j<5;j++){
            P v=r.b(-17.4+j*7.96,-6.);
            s.solid({v,6.31,3.72,u},1.61,3.721,0xd08f54,j%2?C(0x9f5c38):C(0x874535),ink);
        }
    }
    // Splayed cart track and the two tin-roofed buildings at the end.
    for(int j=0;j<7;j++){
        Dice d(822,j);
        double x=-2227.+j*38.7,y=-740.-j*8.56;
        Patch r=bank({x,y},-.193);
        shed(s,r.rect(0.,0.,34.7,43.),-.22,d(5.9,12.3),d(2.11,5.2),0x9d5b45,d.chance(.39)?C(0x615562):C(0x8d7666),314+j);
    }
    for(double y:{-1792.,-1698.,-1398.,-1182.,-1067.,-712.}){
        P p{banks(jersey,y).e-26.,y};
        P q=p-bearing(-.205)*526.;
        s.line(p,q,-.158,6.478,C(0x796059,.78),.018);
        s.pen(p,q,-.122,.654,C(0x3e3b46,.78),.059);
    }
}
} // namespace wire::town::yard
