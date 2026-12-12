#pragma once
#include "litter.hpp"
namespace giants::silk {
inline void screenwork(P o,double w,double h,const Inks&m,bool trellis){
    if(!visible(o,max(w,h)*1.24))return;
    Place inset(o,{w,0.},{0.,h});
    Stroke arch;
    for(int d:{1,-1}){
        auto side=cubic({0.,-1.},{.161,-.782},{.58,-.961},{.643,-.686},8);
        side.Q({1.01,-.671},{.916,-.37}).Q({1.08,-.333},{.976,.031})
          .L({.976,.767}).Q({.889,.971},{.681,.976}).L({0.,.976});
        if(d<0)for(P&p:side.p)p.x=-p.x;
        join(arch,side,d<0);
    }
    paint(arch,m.r?0x52131e:0x0f2138,ebony,.194);
    pen(arch,m.r?stemgold:0x7fae9f,.11);
    if(screen(1.)>2.4)pen(moved(arch,P{-.011,-.031}),m.r?palegold:m.thread,.044);
    if(trellis){
        Clip cut(arch);
        Place trueSize({0.,0.},{1./w,.0},{0.,1./h});
        double u=5.08;
        for(int d:{1,-1})for(int j=-8;j<=8;j++){
            P a={j*u-d*h,-h},b={j*u+d*h,h};
            line(a,b,m.r?0x99522b:0x337265,1.31);
            line(a+P{.0,-.397},b+P{.0,-.397},m.r?0xebaa42:0xceb989,.444);
        }
        if(screen(1.)>.931){
            for(int i=-3;i<=3;i++)for(int j=-3;j<=3;j++){
                P p={u*(j+.5*(i%2)),u*i*.5};
                if((i+j)%2==0)disk(p,.572,m.r?0xc3772b:milk);
            }
        }
    }else{
        Place trueSize({0.,0.},{1./w,0.},{0.,1./h});
        for(int d:{-1,1})paired({0.,h*.78},{d*w*.69,-.14*h},w*.227,m,.81*d,false);
        cup({0.,-.261*h},min(h*.484,w*.724),-.063,m);
        star({0.,.462*h},w*.389,m,0.,6,true);
    }
}
inline void upright(const Pose&g,const Inks&m){
    // The far side of the open litter appears behind the king's wrap.
    if(!bounds(-153.,-111.,71.,88.))return;
    Stroke edge({-94.14,46.8});
    edge.Q({-101.7,42.3},{-99.6,28.91})
        .B({-94.47,5.16},{-95.3,-24.3},{-99.7,-52.61})
        .Q({-100.4,-64.38},{-87.4,-62.51})
        .Q({-61.24,-62.71},{-57.38,-43.51})
        .L({-49.61,-6.21}).Q({-38.1,3.76},{-31.81,8.3})
        .L({41.4,9.13}).L({47.91,46.8}).L({-94.14,46.8});
    paint(edge,m.r?0x60201f:0x132b3f,m.black,1.43);
    pen(moved(edge,P{.0,.281}),old,.91);
    auto lip=cubic({-91.33,-56.27},{-76.14,-65.21},{-70.71,-48.86},{-65.53,-33.17});
    chased(lip,zab,foil,palegold,2.62);
    for(int j=0;j<7;j++){
        double t=(j+.36)/7.;
        P p=bez({-91.33,-56.27},{-76.14,-65.21},{-70.71,-48.86},{-65.53,-33.17},t);
        if(j%2==1)jewel(p,1.624,m.bud);else pearlDot(p,1.376);
    }
    Stroke back({-82.71,5.16});
    back.Q({-80.28,-6.47},{-81.37,-35.11})
      .Q({-78.31,-52.38},{-65.49,-51.29})
      .Q({-48.06,-50.43},{-39.74,-39.07})
      .B({-33.74,-31.23},{-29.01,-9.36},{-15.13,-5.41})
      .L({-11.44,2.91}).Q({-37.1,12.64},{-82.71,5.16});
    paint(back,m.r?0x992128:0x124758,m.black,1.2);
    {
        Clip bolster(back);
        bloom({-58.,-37.21},37.,31.,m.fold,.847,.061);
        bloom({-25.,-8.26},42.,28.,m.dark,.87,.613);
        for(int j=0;j<6;j++){
            double x=-84.41+9.77*j;
            auto fold=cubic({x-4.8,-53.},{x,-46.44},{x+11.1,-29.17},{x+14.41,1.21});
            pen(fold,m.r?0xc0452e:0x266670,.841);
            for(int k=0;k<3;k++){
                P p={x+.591+4.627*k,-41.181+12.174*k};
                if(m.r)star(p,2.01,m,.17,7,true);
                else {
                    ellipse(p,1.91,1.51,m.bud,m.dark,.17,-.131);
                    disk(p,.711,m.thread);
                }
            }
        }
        pen(back,m.dark,5.28);
        pen(back,stemgold,2.81);
        pen(back,m.thread,1.13);
    }
    pen(back,m.black,.793);
    post(-90.16,-60.14,49.56,10.4,m,true);
    fillet(-102.46,-73.34,-62.8,4.81,foil);
    boss({-90.16,-66.17},5.371,m,true);
    P loop={-101.919,-59.47};
    double swing=g.pendulum-.098*g.vigour+.212+.052*sin(3.765*g.s+.433*g.side);
    P beard=loop+spin({0.,11.67},swing);
    auto cord=quadratic(loop,mix(loop,beard,.71)+P{-1.23,.51},beard);
    plait(cord,2.61,m);
    flyWhisk(beard,32.94,swing+.173,m,.112*sin(g.s*3.17)-.241*g.vigour,
             m.r?0xa82625:0x0e4967);
    // The seat proper. Its lower carved apron is visible under the rail.
    Stroke bench({-96.41,-1.37});
    bench.L({43.81,-1.37}).Q({54.18,-.116},{53.34,7.1})
         .L({50.18,48.13}).L({-93.14,48.13}).L({-96.41,-1.37});
    paint(bench,m.r?0x641327:0x112743,m.black,1.41);
    {
        Clip cut(bench);
        bloom({-11.,7.13},99.72,22.43,m.dark,.81,.023);
        for(int j=0;j<7;j++){
            double x=-82.92+20.87*j;
            if(!m.r&&j>=4)continue;
            screenwork({x,25.84},8.63,17.41,m,j%3!=0);
            if(j%3==0)continue;
            star({x,28.36},4.42,m,0.,8,false);
        }
        for(int j=0;j<11;j++){
            double x=-93.+13.372*j;
            if(!m.r&&j>6)break;
            pearlDot({x,44.921},.887);
        }
    }
    fillet(-99.11,51.89,43.96,3.47,old);
    fillet(-92.93,46.3,4.87,3.42,leaf);
    post(-95.51,-.26,47.64,6.77,m,false);
    // Saffron lace around the low cushion.
    Stroke top({-87.34,1.43});
    top.Q({-88.22,-4.37},{-81.32,-6.13})
       .Q({-39.62,-8.61},{-13.66,-4.72})
       .Q({-6.16,-2.98},{1.3,-4.19})
       .Q({18.61,-6.23},{41.39,-4.71})
       .Q({51.82,-4.08},{49.1,1.41}).Q({48.79,5.37},{40.61,5.48})
       .L({-78.96,5.69}).Q({-85.74,5.68},{-87.34,1.43});
    paint(top,m.r?0xe7bd7b:0xa1b6ae,m.black,.77);
    {
        Clip cut(top);
        bloom({7.91,-3.71},52.,8.61,m.r?0xffedc4:0xf7e5bd,.886,.003);
        line({-94.,2.4},{52.31,2.4},m.border,2.06);
        for(int i=0;i<30;i++){
            double x=-82.64+4.41*i;
            line({x,.49},{x+1.49,1.737},husk,.483);
            line({x+1.49,1.737},{x+3.31,.67},brass,.489);
        }
    }
    pen(top,m.black,.713);
}
// Near railing and the open bay for the king's leg. The round handle and
// the tread are also the actual palm and slipper targets for the riders.
inline void guard(const Pose&g,const Inks&m){
    if(!bounds(-127.,-53.,62.,104.))return;
    Stroke slab({-86.93,-24.82});
    slab.L({-16.43,-24.82}).Q({-13.41,-13.16},{-16.82,9.13})
        .Q({-21.49,13.43},{-24.53,18.74})
        .Q({-39.11,17.26},{-48.13,24.14})
        .Q({-59.91,17.36},{-73.73,18.14})
        .Q({-84.34,17.71},{-86.36,9.711}).L({-86.93,-24.82});
    paint(slab,m.border,lampblack,1.31);
    {
        Clip frame(slab);
        pen(slab,leaf,5.36);pen(slab,m.dark,3.18);pen(slab,old,1.464);
        if(m.r){
            for(int j=0;j<3;j++){
                P p={-72.04+j*21.14,-4.641};
                screenwork(p,j==1?10.7:7.99,16.74,m,j!=1);
            }
            for(int d:{-1,1}){
                for(int j=0;j<3;j++)diskGold({-51.+d*11.91,-18.41+11.*j},1.047);
            }
        }else{
            screenwork({-51.28,-3.4},27.73,18.64,m,true);
            ellipse({-51.21,-2.31},12.84,11.11,m.dark,palegold,1.11);
            star({-51.21,-2.31},10.13,m,.146,10,true);
            stone({-51.21,-2.31},4.18,m,m.bud);
            for(int d:{-1,1})pearlDot({-51.43+d*19.71,1.67},2.21);
        }
    }
    for(double x:{-84.61,-17.78})post(x,-25.31,15.91,6.01,m);
    auto lip=cubic({-85.61,10.36},{-72.67,14.59},{-57.61,10.72},{-48.11,19.11});
    lip.B({-42.73,12.53},{-24.94,13.4},{-17.43,10.11});
    chased(lip,ebony,leaf,palegold,2.33);
    for(int i=1;i<17;i++){
        P p=lip.p[(lip.p.size()-1)*i/17];
        if(m.r)diskGold(p,1.144);else pearlDot(p,1.173);
    }
    fillet(-90.32,-13.73,-29.11,6.04,old);
    fillet(-91.56,-12.89,-29.21,2.34,foil);
    boss({-84.61,-31.24},3.41,m,true);
    boss({-17.71,-30.91},2.941,m,false);
    for(double x:{-83.97,-48.04,-19.93}){
        P p={x,x<-75.?15.4:x<-26.?20.48:14.41};
        double swing=g.pendulum-.63*g.angle+.113*sin(g.s*7.02+x);
        P q=p+spin({.0,6.83},swing);
        line(p,q,ebony,2.48);line(p,q,gold,1.22);
        jewel(p,2.181,m.bud);
        if(m.r)tuft(q,11.4,swing,m,m.ground);else stone(q,3.54,m,m.bud);
    }
    post(40.,-24.34,49.32,8.41,m,true);
    shortTurn({40.,-21.89},9.01,foil);
    boss({40.,-27.},5.13,m);
    rest(m);
}
}
