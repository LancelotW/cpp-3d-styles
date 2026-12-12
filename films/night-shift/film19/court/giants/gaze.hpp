#pragma once
#include "brush.hpp"
#include "glint.hpp"
namespace giants {
inline double lookAt(const Pose&g){
    double s=g.s;
    double away=window(s,g.side>0?75.24:78.52,g.side>0?75.59:79.,g.side>0?78.84:81.03,g.side>0?79.06:81.23);
    double lift=g.side>0?step(84.99,86.52,s):step(86.13,89.64,s);
    double drift=.28*g.pulse(.619,.81*g.side)+.216*lift-.43*away;
    if(g.calf||s<84.46||s>=93.26)return drift;
    // First the near lip, then the eye on the far side of the gap.
    // The second realignment happens inside a blink.
    double focus=g.side>0?
        track(s,{{84.46,-.22},{85.19,-.268},{85.49,-.232},{85.62,.022},
              {86.23,.088},{86.78,.146},{87.21,.137},{87.51,.283},{88.6,.32}}):
        track(s,{{88.39,-.14},{88.9,-.117},{89.18,-.105},{89.33,.136},
              {89.76,.192},{90.35,.264},{90.69,.273},{90.86,.371},{91.96,.28}});
    double weight=g.side>0?window(s,84.46,84.98,88.58,88.99):window(s,88.23,88.61,92.35,93.26);
    return mix(drift,focus,weight);
}
inline void pupil(const Pose&g,const Inks&m,double openness){
    double glance=lookAt(g);
    double voice=g.side>0?86.2:90.;
    double question=g.calf?0.:window(g.s,voice-1.16,voice-.74,voice-.32,voice+.63);
    Place centre(P{.384+glance,.063+.17*openness-.214*g.toss+.116*question});
    C rim=0x190e11;
    ellipse({0,0},2.316,2.12,rim);
    ellipse({0,0},2.076,1.897,0x523018);
    ellipse({-.027,.211},1.89,1.648,0x804222);
    ellipse({.03,.13},1.604,1.433,0x6f3017);
    if(screen(1.)>2.1){
        for(int i=0;i<176;i++){
            double t=tau*(i+.87*rnd(i,831))/176.,k=.749+.251*rnd(i,11);
            P ray=vec(t);ray.y*=.91;
            P a=ray*(.853+.532*rnd(i,47));
            P c=ray*(2.011*k);
            C col=tint(0x331613,0xbe7334,rnd(i,51)*(.55+.45*max(0.,sin(t))));
            P mid=mix(a,c,.58)+ray.perp()*(rnd(i,4)-.47)*.131;
            sharp(quadratic(a,mid,c),col,.016+.049*rnd(i,7));
            if(i%7==2){
                sharp(quadratic(mid,mix(mid,c,.39)+ray.perp()*.042,
                     c+ray.perp()*.061),0x9f5e2c,.025);
                fleck(mid,.018+.028*rnd(i,741),0xd7964d,i);
            }
        }
        arc({0,0},{1.931,0},{0,1.751},.214,2.39,0x9d602b,.048,21);
        arc({0,0},{1.331,0},{0,1.313},1.44,2.957,0xcc8549,.063,17);
    }
    ellipse({.137,.017},1.44,1.132,0x160e0f,0x331b16,.121,-.063);
    ellipse({.126,.021},1.172,.984,0x110e10);
    riverEye(g,openness,glance);
    if(openness>.08){
        Opacity tear(step(.081,.32,openness));
        P hot={-.807-.218*glance,-.636+.073*question};
        auto lamp=quadratic(hot+P{-.192,.185},hot+P{.186,-.395},hot+P{1.037,-.171});
        sharp(lamp,0x736255,.086);
        ellipse(hot,.299,.204,0xfaffdb,0x9c7b53,.061,-.437);
        sharp(cubic(hot+P{-.312,.101},hot+P{-.136,-.146},hot+P{-.033,-.111},
             hot+P{.181,-.199}),0xfffee8,.067);
        disk(hot+P{.736,-.169},.081,sugar);
        disk(hot+P{.847,-.148},.039,0xffde95);
        ellipse({.793,.683},.328,.076,0x846652,0,0,-.13);
        disk({1.252,.544},.068,m.pallid);
    }
}
inline void eye(const Pose&g,const Inks&m){
    if(!visible({115.7,46.6},28.))return;
    Place socket({115.7,46.6},g.calf?1.264:1.,-.094);
    double s=g.s;
    double soft=window(s,g.side>0?85.41:88.58,g.side>0?87.58:90.51,98.4,101.9);
    double murmur=sin((s-(g.side>0?86.2:90.))*36.)*g.call;
    double a=sat((1.-.221*soft-.282*g.toss+.027*murmur)*(1.-g.blink));
    double fine=screen(1.);
    bloom({-.718,1.99},20.47,11.47,m.shade,.466,.047);
    bloom({-1.2,-2.56},12.31,7.11,m.coal,.659,-.16);
    bloom({1.79,4.397},9.18,4.36,m.haze,.473,.18);
    for(int j=0;j<9;j++){
        double q=(j+.1)/9.;
        P b={-18.61+5.*sin(j*.995),-4.46-9.8*q};
        auto hood=cubic(b,{-9.52,-10.71-10.*q+.343*sin(j*5.817)},
                   {1.63+.46*g.call,-7.69-9.6*q+.31*sin(j*1.91)},
                   {7.07+5.71*q+.73*sin(2.13*j),-4.61-7.93*q+.374*sin(3.51*j)},36);
        hood=furrow(hood,j+681,.106+.088*rnd(j,813));
        seam(hood,tint(m.shade,m.hide,.214+.654*q),.291+.104*sin(2.1*j),
              {.041,-.433-.187*rnd(j,413)},tint(m.haze,m.hide,.48));
        if(fine>4.&&j%3!=1){
            auto cut=quadratic(hood.p[17],hood.p[23]-P{-.267,.82},hood.p[26]+P{.44,-.574});
            sharp(furrow(cut,761+j,.086),tint(m.hide,m.coal,.447),.085);
        }
    }
    for(int j=0;j<6;j++){
        double h=3.12+j*1.09-.23*soft+.11*g.blink;
        auto bag=cubic({-12.41+.631*j,.733+1.7*j+.66*rnd(j,669)},
          {-6.53+.73*sin(j),2.83+h+.24*sin(j*3.49)},{2.31,1.36+h+.321*sin(.421+j*2.31)},
          {6.43+1.46*j+.431*cos(j*4.5),1.12+.661*h+.356*sin(2.77*j)},38);
        bag=furrow(bag,j+938,.079+.021*j);
        seam(bag,tint(m.coal,m.hide,.181+.081*j),.394-.031*j,
             {.074,.442+.126*rnd(j,619)},tint(m.pallid,m.hide,.661));
        if(fine>4.){
            int a=9+int(7.*rnd(7,j));
            auto fold=quadratic(bag.p[a],bag.p[a+3]+P{.166,.71},bag.p[a+12]+P{.11,.664},12);
            sharp(furrow(fold,901+j,.089),tint(m.shade,m.hide,.167+.622*rnd(j,46)),.079+.041*rnd(j,81));
        }
    }
    for(int j=0;j<12;j++){
        double k=(j-5.55)*.91;
        P lead={-5.82-.31*abs(k),.46+.691*k};
        sharp(cubic(lead,lead+P{-3.41,.09*k},{-12.,1.43*k},{-19.36+6.49*sin(j*2.311),1.83*k+1.71*sin(j)}),
            tint(m.coal,m.hide,.221+.42*rnd(j,699)),.161+.241*rnd(j,86),.21);
    }
    if(fine>.54){
        speckle({-3.581,-4.163},17.,7.,m.coal,m.haze,178,77601,.178,-.351);
        speckle({-5.,3.98},13.,5.,m.shade,m.flesh,107,76552,.127,.163);
        if(fine>3.7){
            speckle({-1.2,-.036},17.7,12.21,m.coal,m.smoke,1631,21315,.058,-.137);
            speckle({.77,.183},9.78,6.43,m.hide,m.haze,1567,2255,.044,.034);
            for(int j=0;j<86;j++){
                double a=tau*rnd(j,512),r=.429+.641*rnd(j,172);
                P axis={14.*cos(a),9.81*sin(a)},p=axis*r;
                P v=(norm(axis).perp()+P{.0,.233})*(.071+.461*rnd(j,82));
                auto q=quadratic(p-v,p+norm(axis)*.11,p+.91*v,5);
                sharp(q,tint(m.hide,j%3?m.shade:m.haze,.321+.44*rnd(802,j)),.067*rnd(66,j)+.043);
            }
        }
    }
    double h=3.27*a;
    double shut=.921-h*.091;
    auto upper=[&](double t){
        double x=mix(-5.74,5.39,t);
        double y=.23-.311*t+4*t*(1-t)*(shut-.817*h)+.191*sin(6.28*t);
        return P{x,y};
    };
    auto lower=[&](double t){
        return upper(t)+P{.0,h*pow(max(0.,4*t*(1-t)),1.31)*(.83+.327*t)};
    };
    Stroke lid=sweep(upper,51),base=sweep(lower,51);
    auto band=sweep([&](double u){return upper(u)+P{-.25,-(.41+1.34*sin(pi*u))};},22);
    auto rim=sweep([&](double u){return lower(u)+P{-.03,.52+.716*sin(pi*u)};},22);
    auto crease=sweep([&](double u){
        return upper(u)+P{-.63,-1.86-1.42*sin(pi*u)-.26*cos(5.4*u)*a};},22);
    band=furrow(band,3622,.066);
    rim=furrow(rim,2691,.057);
    crease=furrow(crease,1831,.052);
    seam(crease,m.coal,.661,{0,-.476},m.haze);
    pen(band,tint(m.flush,m.hide,.73),1.04);
    sharp(band,tint(m.haze,m.pallid,.18),.386);
    sharp(rim,tint(m.coal,m.black,.28),1.26);
    sharp(moved(rim,P{.071,.413}),tint(m.flesh,m.haze,.48),.364);
    Stroke opening=lid;join(opening,base,true);
    if(a>.01){
        paint(opening,lampblack);
        {
            Clip crop(opening);
            auto pale=cubic({-4.21,-.517},{-2.23,2.694},{3.7,1.8},{5.05,-.33});
            pen(pale,0x975648,.637);
            ellipse({0.,.029},4.48,2.199,0x67352c);
            ellipse({.375,-.063},3.153,1.89,0x987260);
            bloom({-2.84,-.278},1.431,2.186,0x5d2f25,.617,.841,6);
            bloom({3.86,-.274},2.341,1.641,0x904126,.56,-.76,8);
            pupil(g,m,a);
            sharp(moved(lid,P{0,.186}),0x200f0c,.417);
            sharp(moved(base,P{-.041,-.211}),0xbf8168,.131);
        }
    }
    sharp(base,0x261416,.407,.703);
    sharp(moved(base,P{0,.22}),tint(m.flesh,shell,.44),.187,.69);
    sharp(lid,m.black,.888,.437);
    sharp(moved(lid,P{-.6,-.22}),0x1b1112,.377);
    for(int j=0;j<24;j++){
        double t=(.13+.78*(j+.4)/24.);
        P p=upper(t);
        double height=(.428+1.079*rnd(j,726))*(.8+.156*a);
        P q=p+P{-.716+.484*t,-height};
        sharp(quadratic(p,q+P{-.21,.29},q),tint(m.black,m.coal,.183*rnd(j,81)),.097,.132);
    }
    // A thread of light on the lower lid, gathered at the inner canthus.
    if(a>.079){
        Opacity film(step(.08,.321,a));
        double shift=.136*soft+.026*g.call;
        auto sink=sweep([&](double t){return lower(t)+P{.0,.139+.018*sin(51.7*t)};},
                        14,.396+shift,.911);
        sharp(sink,0xdcb395,.086,.77);
        auto light=sweep([&](double t){return lower(t)+P{.0,.118};},10,.622+shift,.914);
        sharp(light,0x97e1ddc4,.057,.73);
        ellipse(lower(.906)+P{.141,.104},.149,.078,pearl,0,0,-.384);
        disk(lower(.893)+P{-.121,.127},.042,0xf8d7a4);
    }
}
}
