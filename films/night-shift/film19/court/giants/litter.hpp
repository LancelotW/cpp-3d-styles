#pragma once
#include "drape.hpp"
#include "halter.hpp"

namespace giants::silk {
constexpr C ebony=0x351d21, wood=0x6d331e, woodLight=0x994631;
constexpr C chasedGold=0xcca46327, carved=0x6d3b21, powder=0x987146;
inline void fillet(double left,double right,double y,double h,C core,bool top=true){
    if(!bounds(left-h,y-h,right+h,y+2*h))return;
    double r=h*.497;
    Stroke p({left,y});
    p.L({right,y}).Q({right+.93*r,y+.17},{right+.942*r,y+r})
        .Q({right+.938*r,y+h-.11},{right,y+h})
        .L({left,y+h}).Q({left-r,y+h},{left-r,y+r}).Q({left-r,y},{left,y});
    paint(p,core,ebony,.274*h);
    if(screen(h)<2.)return;
    line({left-.13*r,y+h*.699},{right+.4*r,y+h*.699},top?chasedGold:wood,.217*h);
    line({left-.4*r,y+h*.24},{right+.21*r,y+h*.24},top?glint:old,.242*h);
    line({left-.49*r,y+h*.437},{left+h*.774,y+h*.439},top?milk:stemgold,.268*h);
}
inline void shortTurn(P p,double w,C metal){
    Place frame(p,w);
    ellipse({0.,0.},.599,.123,metal,ebony,.092);
    sharp(quadratic({-.55,-.027},{-.039,-.133},{.41,-.051}),palegold,.043);
}
inline void post(double x,double y0,double y1,double width,const Inks&m,bool jewelBox=false){
    double h=y1-y0;
    if(!bounds(x-width,y0-4.,x+width,y1+4.))return;
    C metal=0xc79e602a;
    Stroke spindle;
    for(int d:{-1,1}){
        auto half=sweep([&](double v){
            double r=.724+.167*(step(.0,.083,v)+step(.0,.084,1.-v));
            r+=.244*bump((v-.153)/.11)+.286*bump((v-.857)/.11);
            r-=.25*bump((v-.304)/.127)+.21*bump((v-.697)/.101);
            return P{x+d*width*.437*r,y0+v*h};
        },36);
        join(spindle,half,d>0);
    }
    paint(spindle,metal,lampblack,.878);
    {
        Clip frame(spindle);
        rect(x-.185*width,y0,.423*width,h,leaf);
        rect(x-.021*width,y0,.109*width,h,stemgold);
        rect(x-.283*width,y0,.108*width,h,gold);
        rect(x-.331*width,y0,.052*width,h,glint);
        rect(x+.265*width,y0,.136*width,h,chasedGold);
        for(double u:{.186,.341,.682,.82}){
            double k=u*h+y0;
            rect(x-width*.54,k-width*.11,width*1.08,width*.211,m.r?wood:m.border);
            line({x-.54*width,k-.11*width},{x+.54*width,k-.11*width},ebony,.57);
        }
    }
    for(double u:{.06,.148,.826,.937})shortTurn({x,y0+u*h},width*(u>.93?1.04:.89),u<.1?brass:gold);
    if(jewelBox){
        ellipse({x,y0+.51*h},width*.487,width*.71,m.border,lampblack,.81);
        stone({x,y0+.499*h},width*.381,m,m.r?m.bud:m.ground);
    }
}
inline void boss(P p,double a,const Inks&m,bool back=false){
    if(!visible(p,1.777*a))return;
    Place foot(p,a);
    Stroke dome({-.46,.858});
    dome.B({-1.63,.254},{-.744,-.83},{-.14,-.916}).Q({0.,-.998},{.21,-.902})
        .B({.993,-.633},{1.43,.356},{.468,.874}).Q({0.,.999},{-.46,.858});
    if(back){
        Stroke spike({0,-1.727});
        spike.Q({-.066,-1.19},{-.53,-.856})
            .Q({-.41,-.536},{.47,-.78})
            .Q({.183,-1.076},{0.,-1.727});
        paint(spike,leaf,zab,.127);
        line({0.,-1.41},{-.196,-.829},glint,.101);
    }
    paint(dome,chasedGold,ebony,.174);
    {
        Clip metal(dome);
        bloom({-.34,-.31},1.38,1.38,gold,.973,-.124,9);
        bloom({-.396,-.511},.81,.821,glint,.943,.143,7);
        sharp(cubic({-.971,-.062},{-.893,.514},{.261,.816},{.97,.086}),0xa77d4218,.202);
        sharp(cubic({-.861,.018},{-.641,-.791},{-.13,-.938},{.49,-.709}),0xecfff1b1,.141);
        if(back)for(int j=-3;j<=3;j++){
            double x=.221*j;
            sharp(quadratic({x*.474,-.87},{x*1.762,.116},{x*.74,.93}),husk,.057);
        }
        ellipse({-.399,-.389},.13,.183,0xfffff3bd,0,0,.62);
    }
    ellipse({0,.799},.66,.189,back?m.border:old,ebony,.111);
    sharp(quadratic({-.6,.784},{0.,.663},{.527,.782}),palegold,.107);
}
inline void pad(const Pose&g,const Inks&m){
    // The filled mattress is constrained independently at each end.
    // The litter can pitch against it without uncovering a slit of sky.
    if(!bounds(-164.,43.,111.,127.))return;
    Cover silk{g,m};
    auto bottom=[&](double u){
        P bed=g.back(silk.at(4.88+243.6*u,7.186-.91*sin(pi*u)));
        return spin(bed-g.local(g.seat),-g.angle);
    };
    auto seam=sweep(bottom,50);
    P a=seam.p.front(),b=seam.p.back();
    Stroke roll(a);
    roll.B(a+P{-9.1,-4.76},{-155.7,69.7},{-133.6,68.86},12)
        .Q({-125.36,58.71},{-92.18,57.38},10)
        .Q({-21.1,51.17},{68.37,60.48},13)
        .Q({91.43,59.66},{93.04,72.31},8)
        .B({107.53,74.41},b+P{21.61,-1.71},b,10);
    Stroke cushion=roll;join(cushion,seam,true);
    paint(cushion,m.r?0xc14526:0x226872,m.black,1.3);
    {
        Clip clip(cushion);
        bloom({-38.1,61.9},168.,26.1,m.dark,.868,.017,9);
        bloom({-31.,83.61},181.,12.54,m.fold,.861,.011,11);
        for(int j=0;j<17;j++){
            double u=(j+.5)/17.;
            P d=bottom(u);
            P h={-145.51+u*230.02,65.76};
            P p=mix(h,d,.463);
            double t=(u-.5);
            P q=mix(h,d,.829)+P{sin(14.7*u),-.36};
            auto fold=cubic(h,p+P{-.187*t,2.69},q+P{3.*t,.13},d,11);
            sharp(fold,tint(m.dark,m.ground,.3),1.76,.74);
            sharp(moved(fold,P{.991,.614}),m.r?0xe29349:0x4a9f86,.73,.61);
            P tile=mix(d,p,.682);
            Place stitch(tile,1.,t*.17);
            Stroke rhombus({-6.77,.381});
            rhombus.L({.1,-4.16}).L({6.48,-.31}).L({0.,4.37}).L({-6.77,.381});
            pen(rhombus,m.r?0xe0904f:0x75bb9b,.453);
            diskGold({0,0},1.386);
        }
        pen(moved(seam,P{-.184,-2.11}),m.dark,5.13);
        pen(moved(seam,P{-.184,-2.71}),stemgold,1.41);
        pen(moved(seam,P{-.274,-3.18}),m.thread,.46);
        for(int j=0;j<59;j++){
            P p=bottom((j+.47)/59.);
            line(p+P{-.83,-3.48},p+P{.77,-1.02},m.dark,.384);
        }
        for(int i:{-1,1}){
            P p=i<0?a:b;
            for(int k=0;k<7;k++){
                auto thread=quadratic(p+P{double(2*i),-.52-k*1.62},p+P{-7.37*i,-4.01-k*2.15},
                                      p+P{-11.18*i,-20.21});
                sharp(thread,m.r?0x812c22:0x103649,.341+.413*rnd(81,k));
            }
        }
    }
}
inline void platform(const Pose&g,const Inks&m){
    if(!bounds(-154.,27.,117.,102.))return;
    Stroke s({-118.71,48.73});
    s.B({-128.17,50.01},{-129.08,43.86},{-135.32,36.64},12)
     .B({-141.1,29.91},{-150.31,39.73},{-142.82,45.27},12)
     .Q({-139.51,47.75},{-135.18,45.31})
     .B({-132.99,53.91},{-134.87,68.42},{-122.23,73.58})
     .Q({-105.21,78.13},{-71.43,76.31}).L({63.04,76.31})
     .Q({83.41,75.91},{84.33,61.93})
     .Q({84.63,52.11},{89.11,47.72})
     .B({96.53,51.87},{102.23,42.71},{96.91,38.22},12)
     .Q({91.18,34.29},{84.46,41.08})
     .Q({78.87,49.64},{69.09,48.73}).L({-118.71,48.73});
    paint(s,m.r?wood:m.dark,m.black,1.53);
    {
        Clip cut(s);
        pen(s,old,5.71);pen(s,palegold,2.81);
        for(int k=0;k<13;k++){
            double h=50.+1.77*k;
            auto grain=cubic({-141.,h},{-117.43,h-.53*sin(k)},{-56.16,h+2.61*sin(.74*k)},{84.46,h-1.36*sin(k)});
            pen(grain,tint(m.r?wood:m.dark,m.r?0xcc5b30:m.ground,.513),.48+.07*sin(k));
        }
    }
    Stroke tablet({-119.,54.});
    tablet.L({74.01,54.}).Q({79.38,55.13},{78.99,62.67})
      .Q({78.16,71.84},{69.56,72.31}).L({-114.5,72.31})
      .Q({-124.3,70.47},{-124.33,64.02}).Q({-124.43,55.13},{-119.,54.});
    paint(tablet,m.r?0x75172a:0x112142,ebony,2.11);
    pen(tablet,stemgold,.771);
    for(int j=0;j<11;j++){
        double x=(!m.r&&j==10)?70.8:-114.3+j*18.059;
        if(!m.r&&x>=-1.12&&x<61.07)continue;
        if(j==1||j==9)continue;
        for(int dir:{-1,1}){
            P o={x+4.81*dir,63.08};
            if(!m.r&&j==10)continue;
            paired(o,o+P{4.1*dir,-5.76},1.32,m,-.61*dir,false);
            paired(o,o+P{3.58*dir,5.3},1.41,m,.521*dir,true);
        }
        if(j%2)cup({x,64.58},5.81,.12,m);
        else star({x,63.13},5.83,m,.12,8,false);
    }
    auto pin=[&](double x){
        if(x>0&&!m.r)return;
        rect(x-6.1,54.63,12.21,16.31,wood,zab,.72);
        rect(x-4.92,55.81,9.84,13.89,old,leaf,.87);
        stone({x,63.16},4.46,m,m.bud);
    };
    pin(-99.81);pin(50.27);
    fillet(-121.8,74.28,47.43,4.71,foil);
    for(int d:{-1,1}){
        P q=d<0?P{-140.3,40.27}:P{93.61,43.11};
        disk(q,4.16,m.dark,leaf,1.36);
        star(q,3.76,m,.193,6,true);
        P f=d<0?P{-128.,60.}:P{81.41,60.};
        stone(f,3.11,m,m.bud);
    }
    if(!m.r){
        // Leave a pool of indigo behind the loose gold slipper.
        Stroke dark({-.1,52.57});
        dark.L({61.13,52.57}).Q({65.3,54.58},{65.11,61.38})
            .L({64.53,72.73}).L({-.1,72.8});
        paint(dark,0x0d213f);
        Stroke inset({1.13,54.19});
        inset.L({58.18,54.19}).Q({63.46,54.39},{63.41,60.14})
              .L({63.41,66.16}).Q({63.5,70.7},{57.26,70.7}).L({1.21,70.7});
        pen(inset,0x355562,.486);
        for(int i=0;i<4;i++){
            auto grain=cubic({1.34,56.39+3.71*i},{23.23,56.7+3.67*i},
                        {38.71,54.61+3.91*i},{59.3,56.67+3.65*i});
            sharp(grain,0x152842,.467);
        }
    }
    for(int j=0;j<3;j++){
        P p={-83.6+j*43.18,75.66};
        if(!m.r&&j==2)continue;
        shortTurn(p,6.53,m.r?gold:brass);
    }
    {
        Clip enamel(s);
        dew::trickle(g,{-48.,49.71},74.11,22.43,13,217,.238,-g.angle,.918);
        dew::scattered(g,{-68.84,59.64},76.,18.,24,192,.361,.887);
    }
}
inline void rest(const Inks&m){
    if(!bounds(-16.,47.,58.,97.))return;
    Stroke tie({-3.7,53.11});
    tie.Q({-1.82,65.76},{1.3,71.96}).L({37.28,71.96})
       .Q({42.21,66.86},{42.56,53.01});
    pen(tie,ebony,2.66);pen(tie,m.r?leaf:0x8b6437,1.37);
    double x=-2.83,y=72.;
    rect(x,y,43.16,4.13,m.r?old:0x855632,ebony,.913);
    line({x+.34,y+.321},{x+42.91,y+.321},m.r?palegold:0xb88a52,.674);
    for(int j=0;j<11;j++){
        double p=x+1.51+j*4.;
        ellipse({p,y+2.57},.52,.47,m.r?stemgold:0xb07f44,0,0,0.);
    }
}
}
