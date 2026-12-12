#pragma once
#include "brush.hpp"

namespace giants::silk {
// These ornaments are worked at three scales. Silk thread and the gilt
// edge run with the curve of each leaf. A different, malleable outline
// is used for the same flowers when a carver has put them into wood.
constexpr C stemgold=0x88e6aa49, palegold=0xb3ffdc82, zab=0x532615;
constexpr C clove=0x57201e, kern=0x5c2132, husk=0xaf652a;
constexpr C citron=0xe7b839, milk=0xffefc3, green=0x315944, leek=0x89a452;
constexpr C mallard=0x196365, lagoon=0x5fbaa2, shellwhite=0xefe7cc;
inline void chased(const Stroke&h,C dark,C middle,C glint,double w){
    pen(h,dark,w*1.53);
    pen(h,middle,w);
    if(screen(w)>.883)pen(moved(h,P{-.14,-.234}*w),glint,.286*w);
}
inline void branch(const Stroke&h,const Inks&m,double w){
    pen(h,m.r?clove:m.dark,1.729*w);
    pen(h,m.r?stemgold:0x9ab295,w);
    if(screen(w)>.857)sharp(moved(h,P{-.267,-.17}*w),m.r?palegold:milk,.393*w);
}
inline void paired(P a,P b,double size,const Inks&m,double bend=0.,bool silk=true){
    if(!visible(mix(a,b,.5),length(b-a)*.713+size))return;
    P along=norm(b-a),n=along.perp();
    P c=mix(a,b,.62)+n*bend;
    P d=mix(a,b,.348)+n*bend*.751;
    Stroke side(a);
    side.B(d+n*size*.86,c+n*size*.8,b,8);
    side.B(c-n*size*.61,d-n*.959*size,a,8);
    C core=silk?(m.r?green:mallard):husk;
    C upper=silk?(m.r?leek:lagoon):palegold;
    C thread=silk?(m.r?0xdcaa4e:0xd1cf94):0xffdfac;
    paint(side,core,thread,.151*size);
    Stroke light(a);
    light.B(d+n*size*.71,c+n*size*.68,b,6).B(c,d,a,6);
    paint(light,upper);
    if(screen(size)>1.03){
        sharp(cubic(a,d,c,b),thread,.114*size,.24);
        if(screen(size)>4.){
            for(int i=0;i<4;i++){
                double u=(i+1.)*.143;
                P o=bez(a,d,c,b,u);
                sharp(quadratic(o,o+along*size*.31-n*.44*size,
                    bez(a,d,c,b,u+.21)-n*size*(.33+.21*sin(pi*u))),thread,.078*size);
            }
        }
    }
}
inline void almond(P p,P t,P offset,double w,C c,C edge){
    P n=norm(t-p).perp();
    Stroke petal(p);
    petal.B(mix(p,t,.32)+offset+n*w*.8,mix(p,t,.74)+offset+n*w,t,7)
        .B(mix(p,t,.73)+offset-n*w,mix(p,t,.31)+offset-n*w*.76,p,7);
    paint(petal,c,edge,.153*w);
}
inline void star(P o,double r,const Inks&m,double angle=0.,int n=9,bool bright=false){
    if(!visible(o,r*1.27))return;
    if(screen(r)<1.34){disk(o,r*.84,m.thread);return;}
    C soft=m.r?(bright?0xffe9b5:0xed8c4c):(bright?milk:0x96c7b5);
    C light=m.r?(bright?milk:0xffc573):(bright?shellwhite:0xdfefd6);
    C trim=m.r?0x76271e:0x12314f;
    Place blossom(o,r,angle);
    for(int j=0;j<n;j++){
        double arc=j*tau/n;
        P t=vec(arc),p=t.perp()*(pi/n);
        double l=.93+.061*sin(j*2.01);
        Stroke blade(t*.16);
        blade.B(t*.446-p*.789,t*.911-p*1.17,t*l-p*.188,6)
             .Q(t*(l+.141),t*l+p*.213,4)
             .B(t*.89+p*1.12,t*.611+p*.93,t*.16,6);
        paint(blade,j%2?soft:light,trim,.081);
        if(screen(.391)>.944){
            sharp(quadratic(t*.217,t*.56+p*.19,t*.861),bright?husk:m.border,.069);
            if(screen(1.)>7.)sharp(quadratic(t*.56+p*.38,t*.766+p*.65,t*.862+p*.229),milk,.044);
        }
    }
    disk({0,0},.431,trim);
    disk({0,0},.344,stemgold);
    if(screen(1.)>3.39){
        for(int j=0;j<7;j++)disk(vec(j*tau/7.)*.298,.064,palegold);
        disk({-.01,0},.184,m.r?(bright?m.ground:green):m.border);
        disk({-.068,-.056},.069,milk);
    }
}
inline void cup(P o,double r,double angle,const Inks&m,bool opening=true){
    if(!visible(o,r*1.76))return;
    Place corolla(o,r,angle);
    C base=m.r?0xcf442a:0x29817e;
    C foil=m.r?0xf69642:0x73c3ad;
    C cold=m.r?clove:0x0e4055;
    C high=m.r?0xffda7e:0xffedc4;
    P root={0,.156};
    double space=opening?1.:.59;
    for(int j=0;j<5;j++){
        int i=std::array<int,5>{-2,2,-1,1,0}[j];
        double u=i*.5;
        P t={u*space*(.817+.03*i),-1.09+.53*u*u};
        P c={.079*i,.012+.221*abs(u)};
        almond(root,t,c,(.287-.051*abs(u))*space,(i==0||abs(i)==2)?high:foil,cold);
        if(screen(1.)>4.08)sharp(quadratic(root,mix(root,t,.493)+c,t*.912),base,.051);
    }
    for(int d:{-1,1}){
        double x=d;
        Stroke fold({.0,.27});
        fold.B({x*.636,.34},{x*.544,-.119},{x*space*1.091,-.282},7)
            .Q({x*.612*space,-.391},{0.,.0},6).Q({x*-.271,.082},{0.,.27},5);
        paint(fold,foil,cold,.063);
        sharp(quadratic({0.,.233},{x*.439,.086},{x*.811*space,-.232}),high,.093);
    }
    almond({0,.329},{0,-.451},{-.016,0},.27,base,cold);
    if(screen(1.)>3.)sharp(quadratic({-.111,.172},{-.147,-.087},{0,-.416}),high,.049);
    arc({0,.24},{.39,0},{0,.107},0.,pi,cold,.126,8);
    arc({0,.24},{.39,0},{0,.107},0.,pi,palegold,.069,8);
}
inline void culm(const Inks&m,bool toward=true){
    // A sprig the size of a hand, with the stem running up the cloth.
    double k=toward?1.:-1.;
    Stroke stem({0,0});
    stem.B({12.*k,-11.},{-6.2*k,-21.},{.26*k,-33.4},13);
    branch(stem,m,1.07);
    for(int side:{-1,1}){
        double d=side;
        P q={d*11.81,-21.3+1.66*d};
        auto bow=cubic({2.69*k,-7.36},{d*1.13,-15.76},{d*8.11,-13.71},q);
        branch(bow,m,.677);
        paired({2.04*k,-4.4},{d*12.63,-12.51},3.39,m,1.22*d);
        paired({d*7.12,-15.39},{d*14.51,-17.08},1.91,m,.36*d);
        paired({-1.*k,-21.64},{d*6.21,-29.61},2.71,m,d*.67);
        if(m.r)star(q,3.41,m,.31*d,7,true);
        else cup(q,3.31,d*.448,m,false);
    }
    if(m.r)cup({0.,-35.},7.44,.08*k,m);
    else star({0.,-34.23},6.417,m,.21*k,9,true);
    for(int j=-1;j<=1;j++)disk({1.57*j,-1.11-abs(j)*1.216},.821,stemgold);
}
inline void arbor(const Inks&m,double phase){
    // The central red field. Two bent branches carry the two large
    // flowers. An isolated third stem emerges between them.
    for(int d:{-1,1}){
        Place mirror({0.,0.},1.,0.,d<0);
        double r=1.61*d;
        auto outer=cubic({1.06,-1.9},{19.42,-19.37},{55.07,-10.4},{48.12,-44.61});
        auto main=cubic({2.24,-2.31},{26.73,-17.64},{15.72,-43.94},{30.36+r,-56.02});
        auto low=cubic({2.78,-3.11},{17.62,-8.13},{37.4,.41},{48.41,-13.11});
        branch(outer,m,1.17);branch(main,m,1.48);branch(low,m,.931);
        paired({16.84,-13.51},{34.28,-12.84},4.76,m,2.53);
        paired({14.21,-12.94},{29.29,-24.11},3.81,m,1.91);
        paired({16.06,-26.4},{32.61,-34.26},4.27,m,1.54);
        paired({16.53,-34.42},{10.46,-48.19},3.62,m,-2.12);
        paired({22.68,-46.6},{33.14,-46.32},3.23,m,-.77);
        paired({10.52,-16.92},{5.71,-29.12},2.61,m,-.94);
        paired({42.48,-26.81},{38.04,-40.17},3.96,m,-1.54);
        paired({48.04,-32.48},{53.78,-37.63},2.43,m,1.71);
        auto tendril=cubic({49.2,-17.23},{39.83,-24.36},{35.78,-14.38},{41.18,-15.39});
        branch(tendril,m,.73);disk({41.18,-15.39},1.24,palegold);
        star({48.57,-44.91},5.56,m,.41,8,true);
        star({47.17,-11.04},4.49,m,.18,7,true);
        star({34.24,-30.03},4.16,m,.27,9);
        cup({29.22+r,-55.46},10.87,.263+phase*.012*d,m);
        auto vine=cubic({11.,-15.86},{17.46,-39.11},{-6.38,-39.31},{9.91,-59.24});
        branch(vine,m,.791);star({9.6,-59.91},4.64,m,.2,7,true);
        paired({9.47,-45.13},{4.81,-50.51},1.73,m,.36);
        for(int j=0;j<7;j++){
            P q=bez({3.63,-1.32},{17.9,-3.71},{37.14,1.78},{49.61,-9.143},(j+.31)/7.);
            disk(q,.91+.37*cos(1.962*j),stemgold);
        }
    }
    star({0.,-35.7},7.64,m,.23,10,true);
    star({0.,-4.78},6.81,m,.11,9);
    almond({0,-48.81},{0,-67.3},{-.11,.01},3.14,leaf,kern);
    almond({0,-52.4},{0,-63.4},{-.07,.072},1.61,m.bud,0);
}
inline void lakebed(const Inks&m){
    // The blue field carries an open flower above smaller bud sprays.
    // The water lines recur in the pearl rail above it.
    for(int s:{-1,1}){
        Place reverse({0,0},1.,0.,s<0);
        for(int j=0;j<3;j++){
            double x=6.26+j*1.6,y=-2.7-j*3.88;
            auto stream=cubic({x,y},{15.,y-3.19},{34.,y+3.21},{48.-3.11*j,y-.97});
            pen(stream,j==0?stemgold:0x9aced0,.73-.12*j);
        }
        auto a=cubic({1.15,-1.41},{3.31,-21.04},{18.56,-12.14},{25.94,-41.41});
        auto b=cubic({19.31,-14.26},{41.59,-14.34},{49.72,-20.75},{49.1,-34.81});
        auto c=cubic({20.4,-16.9},{18.17,-22.84},{32.91,-29.73},{36.01,-27.25});
        branch(a,m,1.27);branch(b,m,1.051);branch(c,m,.787);
        paired({8.11,-12.73},{13.81,-28.13},4.01,m,-2.);
        paired({20.27,-28.69},{17.34,-39.48},2.69,m,-1.89);
        paired({24.72,-15.8},{37.19,-25.7},3.87,m,-.723);
        paired({35.91,-17.78},{48.22,-12.89},3.1,m,.88);
        paired({46.62,-25.29},{52.74,-19.44},2.63,m,.62);
        cup({26.53,-42.68},9.37,.36,m);
        cup({49.1,-35.51},6.66,-.31,m,false);
        star({36.91,-27.04},4.19,m,-.11,8,true);
        star({44.56,-53.4},4.02,m,.23,8,true);
        for(int j=0;j<6;j++){
            P q=bez({32.55,-44.71},{41.5,-42.27},{43.7,-51.04},{50.,-47.53},j/5.);
            disk(q,1.12-.083*j,shellwhite);
        }
    }
    branch(cubic({0,0},{-1.04,-15.56},{2.93,-28.54},{0,-49.86}),m,2.01);
    cup({0,-51.11},15.41,-.07,m);
    star({0,-8.61},6.68,m,0,9,true);
    for(int j=-1;j<=1;j++)star({j*9.91,-32.1+3.6*abs(j)},2.74,m,.23,6);
}
}
