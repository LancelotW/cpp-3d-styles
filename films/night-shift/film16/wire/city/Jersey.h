#pragma once
#include "wharf.h"
#include <string_view>
namespace wire::town {
inline void chimney(Brush& s,P base,double h,double top,double diameter,U id,C clay,int stripe=0,bool fire=false){
    if(!s.see(base,(top-h)*.61+diameter+25.,.5*(h+top)))return;
    double r=diameter*.5;
    drum(s,base,h,top,r,r*.713,clay,0x332f3e,9);
    if(stripe){
        int n=stripe;
        for(int i=0;i<n;i++){
            double q=(i*2+2)/double(2*n+2);
            double t=top-(top-h)*q;
            drum(s,base,t,min(top,t+(top-h)*.5/(n+1)),(.767+q*.31)*r,(.759+q*.306)*r,0xefd6ab,0xcbab84,8);
        }
    }
    drum(s,base,top-.33*diameter,top,r*.897,r*.837,0x4c3942,0x282d3b,9);
    s.p.pen(W(base+N*(.66*r),h),W(base+N*(.49*r),top),.647,C(0xd6a071,.79));
    if(fire)smoke(s,W(base,top),3.48,id,0x68606b,2.5);
}
inline void soap(Brush& s){
    P building{-1748,-365.},a=bearing(-.202);
    Patch sign{building+a*34.6,a,a.turn(),33.41};
    if(!s.see(building,178.,34.))return;
    auto q=[&](double x,double h){return sign.a(.0,x,h);};
    for(int j=-4;j<6;j++){
        double x=j*8.89+.237;
        s.p.line(q(x,0.),q(x,10.68),.393,0x45323b);
        s.p.line(sign.a(-8.13,x,.37),q(x,10.68),.33,0x49333a);
        if(j<5)s.p.line(q(x,0.),q(x+8.89,8.7),.242,0x493944);
    }
    // The large 1924 octagonal clock still lived on the roof in August.
    V c=q(-26.15,10.73),axis=wire::town::axis(sign.v);
    auto face=[&](double radians,double r){return c+(axis*std::sin(radians)+Y*std::cos(radians))*r;};
    for(int i=0;i<8;i++){
        double x=tau*(i-.5)/8.,y=tau*(i+.5)/8.;
        V d=face(x,8.72),e=face(y,8.72);
        s.p.tri(c,d,e,0x41383c);s.p.line(d,e,.711,0x4f3138,.246);
        s.p.tri(c,face(x,7.76),face(y,7.76),0xece2bb,.319);
        s.p.pen(face(x,7.73),face(y,7.73),.69,ink,.422);
    }
    for(int j=0;j<12;j++)s.p.line(face(tau*j/12.,5.98),face(tau*j/12.,7.1),.679,ink,.56);
    double minute=harbourMinute(s);
    s.p.line(c,face(tau*minute/60.,6.27),.749,ink,.71);
    s.p.line(c,face(tau*(7.+minute/60.)/12.,4.3),1.007,ink,.78);
    // Painted letterforms in iron outlines above the river. No bitmap atlas.
    auto alphabet=[&](char ch,double x,double y,double w,double h,C c){
        auto line=[&](int a,int b){
            auto p=[&](int j){return q(x+(j%3)*w*.5,y+h*(2-j/3)*.5);};
            s.p.line(p(a),p(b),h*.159,c,.41);
        };
        switch(ch){
            case 'C':line(2,0);line(0,6);line(6,8);break;
            case 'O':line(0,2);line(2,8);line(8,6);line(6,0);break;
            case 'L':line(0,6);line(6,8);break;
            case 'G':line(2,0);line(0,6);line(6,8);line(8,5);line(5,4);break;
            case 'A':line(1,6);line(1,8);line(3,5);break;
            case 'T':line(0,2);line(1,7);break;
            case 'E':line(0,2);line(0,6);line(3,5);line(6,8);break;
        }
    };
    for(double h:{3.07,11.14})s.p.line(q(-14.8,h),q(44.37,h),.53,ink);
    int j=0;for(char c:std::string_view{"COLGATE"}){
        alphabet(c,-13.31+j*8.31,3.722,5.73,7.31,0xa32e27);j++;
    }
    for(int j=0;j<4;j++){
        double y=-309.+j*25.83;
        chimney(s,{-1859.+j*5.64,y},22.,j==2?69.5:53.+j*2.42,4.78,278+j,0x8b493f,0,j==2);
    }
}
inline void power(Brush& s){
    P c{-2068.,415.};
    if(!s.see(c,204.,45.))return;
    P u=bearing(-.212);Patch w{c,u,u.turn(),38.92};
    for(int j=0;j<4;j++){
        Rect r=w.rect(-11.+j*10.,0,9.98,107.);
        s.solid(r,38.9,42.7,0x8c6b64,0x994c3f,0x5c3f45);
        for(int i=0;i<16;i++)s.line(r.r(-.81,(i-7.5)*.12),r.r(.79,(i-7.5)*.12),42.74,2.41,C(0xb4b4a1,.72));
    }
    for(int j=0;j<3;j++){
        P m=w.b(-22.07,-38.4+j*38.41);
        chimney(s,m,34.1,88.4,6.51,412+j,0x934b3f,0,false);
    }
    for(int j=0;j<11;j++){
        P a=w.b(36.52,j*9.863-49.31);
        V p=W(a,9.31),q=W(a,31.32);
        s.p.line(p,q,5.76,0x433740);
        s.p.line(p,q,3.71,0x4e525c,.37);
        s.p.line(p,q,.48,0xd6b079,.483);
        s.p.line(q+Y*4.297,q+Y*4.9,3.271,0xd29d69);
    }
}
inline void transfer(Brush& s,P o,double angle,U id){
    if(!s.see(o,117.,14.))return;
    P u=bearing(angle);
    Patch m{o,u,u.turn(),.11};
    FrameWork g{s,C(0x40323c),C(0x8c4f3f)};
    Rect r=m.rect(21.,0,52.,13.);
    s.solid(r,water-.3,1.37,0xaa8b6a,0x83594b,ink);
    for(int side:{-1,1}){
        V a=m.a(4.,6.71*side,1.),b=m.a(47.,6.71*side,1.),c=b+Y*4.9,d=a+Y*4.9;
        g.truss(a,b,c,d,11,.51);
        s.line(m.b(-4.,1.22*side),m.b(48.,1.22*side),1.38,.311,0x45323b);
        for(int j=0;j<2;j++){
            double q=j?36.:12.;
            V v=m.a(q,side*6.71,0.);
            g.truss(v,v+Y*18.8,v+Y*18.8+axis(u)*3.65,v+axis(u)*3.65,6,.47,true);
        }
    }
    for(double x:{12.,36.}){
        Rect cap=m.rect(x+1.784,0,5.81,16.43);
        s.solid(cap,17.14,20.79,0xb38657,0x8e4a36,ink);
        s.p.line(m.a(x+1.73,-6.77,20.85),m.a(x+1.73,6.77,20.85),.568,foil);
    }
    floats(s,m.b(46.,8.),m.b(84.,9.4),id);
    floats(s,m.b(46.,-8.),m.b(82.,-9.4),id+17);
}
inline void gasworks(Brush& s,P c,double r,double h,U key,int kind=0){
    if(!s.see(c,1.51*r+h,5.))return;
    double k=s.detail(c);
    if(r*k<1.6)return;
    C body=kind?C(0x76666a):C(0x909586),cap=kind?C(0x74605e):C(0xc3b293);
    drum(s,c,-.34,h,r,r,tint(body,-13.+nrand(key,101)*24.),cap,13,true);
    if(k*r<4.)return;
    for(int i=0;i<13;i++){
        P a=c+bearing(tau*i/13)*r,b=c+bearing(tau*(i+1)/13)*r;
        s.p.line(W(a,-.24),W(a,h+1.11),.483,ink);
        if(kind){
            for(int j=0;j<4;j++){
                double z=1.5+h*j*.25;
                s.pen(a,b,z,.531,ink);
                s.p.pen(W(a,z),W(b,z+h*.224),.59,ink);
            }
        }
        s.pen(a,b,h,.512,foil);
    }
    s.p.dot(W(c,h+.85),r*.12,0x6c625e);
}
inline void inland(Brush& s){
    if(!s.see({-2782,-216},2670.,52.))return;
    // Pigment blooms across marshy made ground and darker yards.
    const auto& lots=s.map.lots;
    for(auto& b:lots){
        if(b.p.x>-1576.||b.p.x<-4687.||b.p.y<-3712||b.p.y>4670.)continue;
        if(!s.see(b.p,b.r+b.h*2.1,b.h*.38))continue;
        auto& m=s.map.mass[b.first];
        if(b.h>24.72||((m.key&3)==1)){
            double h=min(39.,b.h*.64);
            bleed(s,m.lot,-.387,h,C(0x493747,.51),.012);
        }
    }
    for(int j=-34;j<47;j++){
        double y=j*114.76;
        Row shore=banks(jersey,y);P skin{shore.e,y};
        if(!s.see(skin-E*428.,772.,15.))continue;
        Dice r(j,8923);
        if(y<-2010.||y>2239.){
            for(int i=0;i<(y<0?5:2);i++){
                P pos=skin+P{-62.-i*51.8,r(-16.,19.)};
                if(r.chance(.43))gasworks(s,pos,r(12.1,24.4),r(10.,22.),r.next(),i==3?1:0);
                else shed(s,{pos,r(34.3,48.),r(37.,63.),bearing(-.193)},-.29,r(6.,11.),r(1.74,5.36),0xa3634c,0xa98d73,r.next());
            }
            if(r.chance(.51)){
                P p=skin+P{r(-727.,-259.),r(-51.,43.)};
                chimney(s,p,.0,r(55.,101.),r(5.,8.6),r.next(),0x8c4d42,3,j%3);
            }
        }

        for(int i=0;i<9;i++){
            double v=y+(i-4)*12.31;
            P p{banks(jersey,v).e,v};
            P u=p-E*r(5.57,72.31);
            if(!s.see(u,92.,1.))continue;
            s.line(p-E*.9,u,-.392,r(1.48,8.37),C(r.chance(.41)?0x513b43:0xc89263,r(.18,.58)),.021);
        }
    }
    // Frontages, cobbled alleys, roof cameras and loading roads.
    P along=bearing(-.215);
    for(int j=-7;j<=6;j++){
        double y=j*99.4;
        P q{banks(jersey,y).e-31.,y};
        double length=446.;
        s.line(q,q-along*length,-.335,11.,0x645b5b,.064);
        s.line(q+N*5.91,q-along*length+N*5.91,-.332,.52,0x9e8771,.08);
        s.line(q-N*5.76,q-along*length-N*5.76,-.329,.831,0x493d46,.08);
        for(int i=0;i<9;i++){
            Dice r(j+75,i+73);
            double shift=fract((s.f.t*r(3.,6.)+r(0.,length))/length);
            P c=q-along*(shift*length)-N*2.3;
            if(!s.see(c,6.))continue;
            s.line(c,c-along*r(4.32,8.29),1.32,r(1.95,2.51),r.chance(.37)?C(0xf3d3a3):C(0x493e48));
        }
    }
    // The gaps of suspended cargo and freight trackage are a very
    // different grain from the tenements a couple of streets above it.
    for(int j=-17;j<=23;j++){
        double y=j*102.14;
        double e=banks(jersey,y).e;
        if(y<-1600.||y>1420.)continue;
        if(y>-1520.&&y<-770.)continue;
        if(y>290.&&y<1310.)continue;
        U id=hash(j,917);
        for(int i=0;i<5;i++){
            if(j<=-15&&i>=2)continue;
            Dice d(i,id);
            P p{e-81.-i*97.,y+d(-12.,15.)};
            if(!s.see(p,145.))continue;
            if(y> -500.&&y<303.){
                if(i<3||i>3)continue;
                if(j>=-2&&j<=2)continue;
            }
            if(d.chance(.49)){
                int n=d.pick(4)+2;
                Rect r{p,78.4,62.5,along};
                s.rect(r,-.236,0x725958);cargoStack(s,r,-.176,n*3,id+i,2);
            }else{
                shed(s,{p,d(62.,88.),d(37.,61.),along},-.22,d(6.,13.),d(2.13,5.06),0xa0664d,0x8f7562,id+i);
            }
        }
    }
    for(int i=0;i<11;i++){
        for(int j=0;j<3;j++){
            Dice d(i*5+j,441);
            P c{-1992.+212.*(i/11.)-j*89.,-1288.+i*268.};
            c.x=banks(jersey,c.y).e-46.-j*75.5;
            if(c.y<309&&c.y>-610.)continue;
            if(c.y>-1190&&c.y< -835.)continue;
            if(i==0)c={-1881.-j*74.,-1161.5+j*14.45};
            if(!s.see(c,139.))continue;
            gasworks(s,c,d(16.5,26.),d(8.,17.),d.next(),j==2);
        }
    }
    soap(s);power(s);
    transfer(s,{-1806.,-1226.},-.18,99);
    transfer(s,{-1768.,394.},-.181,116);
    transfer(s,{-1822.,627.},-.24,817);
    transfer(s,{-1874.,1243.},-.27,513);
    transfer(s,{-2033.,1808.},-.21,681);
    for(int j=0;j<14;j++){
        Dice d(j,113);
        double v=-1450.+j*237.73;
        P c{banks(jersey,v).e-d(190.,664.),v};
        if(!s.see(c,141.,45.))continue;
        if(j%3==0){
            double h=d(48.,96.);
            if(v<-814.||v>820.){
                for(int i=0;i<2;i++)chimney(s,c+N*(i*12.3),.0,h,d(4.3,6.03),183+j*2+i,0x904f3b,2,i==1&&j!=0);
            }
        }else{
            chimney(s,c,.18,d(34.,82.),d(2.1,4.33),853+j,0x813f3a,0,j%4==1);
        }
    }
}
}
