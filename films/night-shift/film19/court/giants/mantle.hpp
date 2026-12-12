#pragma once
#include "limbs.hpp"
namespace giants {
inline void tail(const Pose&g,const Inks&m){
    Place scale({0,0},{g.calf?.848:1.,0.},{0.,g.calf?1.076:1.});
    double beat=.5+.5*g.pulse(m.r?1.28:1.373,g.side);
    double whip=g.pulse(3.634,g.side+.21)*(.33+.37*g.vigour+.21*g.blow);
    double halt=g.pull;
    double curl=mix(-.42,.178,beat)+.247*whip;
    P root=g.back({-286.,27.4});
    P b=g.back({-349.,49.7});
    P c={-312.-21.*whip-34.*g.vigour,129.3+6.01*beat};
    P end=g.calf?P{-315.9-18.44*whip,165.1-6.54*beat}:
        P{-338.3-29.*whip-26.32*beat-16.81*g.vigour+24.08*halt,203.6-12.48*whip-19.22*beat-9.81*g.vigour};
    if(!bounds(-461.,2.,-219.,293.))return;
    Stroke path=cubic(root,b,c,end,39);
    taper(path,m.black,9.34,3.93);taper(path,m.hide,7.52,2.91);
    taper(moved(path,P{-1.94,.188}),m.haze,2.34,.21);
    P d=norm(end-c);
    double theta=atan2(d.y,d.x)-pi*.5+curl*.59;
    Place brush(end,g.calf?.67:1.,theta);
    if(!g.calf){
        ellipse({0,-.98},2.03,3.22,gold,goldink,.646);
        ellipse({0,.977},2.52,1.268,m.ground,m.black,.842);
    }
    Stroke t({-.85,1.41});
    t.B({-4.57,8.16},{-10.13,20.9},{curl*31.-3.2,42.16},15)
     .B({curl*13.56+1.77,23.75},{6.7,13.14},{1.82,1.44},15);
    paint(t,m.black);
    for(int i=0;i<26;i++){
        double f=rnd(i,629);
        double r=mix(-8.,7.,f);
        auto hair=cubic({-.67+r*.17,-.36},{r,7.28},{r-.36+curl*11.,23.41},
                      {r*.27+curl*34.+2.91*sin(i),37.36+15.8*rnd(i,721)});
        sharp(hair,i%5?m.black:tint(m.shade,m.haze,.573),.317+.281*rnd(i,713),.34);
    }
}
inline void barrel(const Pose&g,const Inks&m){
    Place tilt({0,0},1.,g.pitch);
    Place scale({0,0},{g.calf?.848:1.,0.},{0.,g.calf?1.097:1.});
    if(!bounds(-349.,-57.,150.,217.))return;
    double inhale=g.breath+1.61*g.call;
    Stroke back({68.,1.71});
    back.B({24.4,14.2},{17.7,-2.91},{-9.56,-.94})
        .B({-59.61,3.97},{-92.32,-13.96},{-154.69,-16.28},21)
        .B({-235.61,-22.1},{-293.61,-9.45},{-311.82,49.18},24)
        .B({-324.17,85.86},{-308.73,123.61},{-280.34,150.36},18);
    P throat=spin(g.face({89.47,107.64}),-g.pitch);
    if(g.calf){throat.x/=.848;throat.y/=1.097;}
    Stroke chest(back.p.back());
    chest.B({-263.11,159.3},{-231.66,169.3},{-199.72,170.22})
        .B({-138.34,192.16+inhale},{-71.7,175.2+inhale},{-39.33,157.91},28)
        .B({-16.1,147.62},{14.14,158.73},{44.59,140.64})
        .B({66.31,129.82},throat+P{-28.11,7.33},throat);
    Stroke body=back;join(body,chest);body.Q({126.71,7.43},{68.,1.71});
    paint(body,m.hide);
    {
        Clip clip(body);
        bloom({-213.8,31.14},133.,117.,m.haze,.638,-.16,11);
        bloom({-102.65,14.7},226.,111.,m.smoke,.544,-.064,10);
        bloom({-97.3,174.3},236.,89.,m.coal,.76,-.031,12);
        bloom({-1.3,83.07},76.,108.,m.haze,.432,-.06,8);
        bloom({-263.9,107.1},68.,128.,m.shade,.552,.487,8);
        bloom({-159.,-6.31},152.,34.,m.haze,.442);
        pen(chest,m.coal,12.41);pen(chest,tint(m.shade,m.flush,.367),5.);
        pen(back,m.smoke,5.54);
        for(int k=0;k<15;k++){
            double x=-188.11+14.31*k;
            auto fold=cubic({x-27.,21.41},{x-11.,67.43},{x+24.17,104.14},
                {x+1.64,153.43-14.21*sin(k*2.45)+2.07*inhale});
            sharp(fold,tint(m.shade,m.hide,.516+.326*rnd(k,738)),.63,.614);
        }
        for(int j=0;j<11;j++){
            auto fold=cubic({-197.54+6.14*j,160.14+1.01*j},{-163.14,178.22-2.31*j},
              {-76.8,163.6-3.12*j},{-53.6-4.7*j,151.21-2.53*j});
            seam(fold,tint(m.shade,m.hide,.216+.51*rnd(j,553)),.566,{-.32,1.214},tint(m.haze,m.hide,.464));
        }
        for(int k=0;k<17;k++){
            P p={-307.+1.9*k,68.-2.7*k};
            auto fold=cubic(p+P{29.,-57.},p-P{18.,-42.},p+P{44.,53.},p+P{41.,112.85-4.16*k});
            seam(fold,tint(m.hide,m.shade,.283+.387*rnd(k,153)),.633,{1.24,-.17},tint(m.haze,m.hide,.68));
        }
        speckle({-126.,64.},215.,166.,m.shade,m.haze,2867,78119,.47);
        if(g.calf){
            dew::trickle(g,{-41.,-1.},76.,127.,11,843,.276,-g.pitch,.73);
            dew::scattered(g,{-43.,53.},95.,64.,38,274,.311,.72);
        }
    }
    pen(back,m.black,1.237);pen(chest,m.black,1.456);
    sharp(moved(back,P{-.177,-1.06}),tint(m.black,m.hide,.423),.391,.51);
    if(screen(1.)>.64){
        for(int j=0;j<236;j++){
            double s=(j+.546)/236.;
            int i=std::clamp(int(s*(back.p.size()-1)),0,int(back.p.size())-2);
            P a=mix(back.p[i],back.p[i+1],fract(s*(back.p.size()-1)));
            P t=norm(back.p[i+1]-back.p[i]),n=t.perp();
            P d=n*(.659+2.41*sq(rnd(j,5)))*(g.calf?1.784:1.);
            sharp(quadratic(a-d*.221,a+.673*d+t*.649,a+d+t*(.671+1.93*rnd(8,j))),
                j%7?m.coal:m.pallid,.18+.087*rnd(281,j),.09);
        }
    }
}
}
