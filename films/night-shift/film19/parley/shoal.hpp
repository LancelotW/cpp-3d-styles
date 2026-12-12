#pragma once
#include "events.hpp"
#include "splash.hpp"
// Paler, lower, slower. A tiny bow wave and the long slow ruffle behind
// the quill. In the final seconds sunlight crosses the path of the plume.
namespace skiff {
using namespace liquid;
inline void heliograph(const View& v){
    double t=v.t;
    if(v.shot!=Shot::regalia)return;
    double golden=step(205.1,209.07,t);
    for(int i=0;i<1136;i++){
        Dice d(111270+i*1313);
        double x=d.f(-168.,-47.),y=d.f(127.,204.);
        double phase=d.f(0,tau),w=d.f(.821,2.46);
        x+=.71*sin(w*t+phase)+.581*cos(t*.362+phase);
        y+=.203*sin(phase-.752*t);
        double seed=d.f();
        double length=.239+seed*seed*7.56;
        if(!v.sees({x,y},length))continue;
        double hit=sunband(x,y,t);
        double lit=step(.31,.919,hit+.277*golden);
        if(lit<.061&&i%7)continue;
        double density=.449+.521*lit+.157*golden;
        double lobe=sat((.621+.455*sin(2.414*w*t+phase)+.291*cos(4.159*w*t+2.78*phase))*density);
        double body=(i%7?.828*lit:.33+.334*lit)*lobe;
        if(body<.036)continue;
        double r=(.013+.057*d.f())*(.471+.749*lit);
        P p{x,y};auto thread=[&](double u){
            return p+P{length*(u-.43),r*(1.467*sin(5.43*u+w*t+phase)+.652*cos(u*11.23+phase-t))};
        };
        C c=d.p(.678)?0xfaf3d0:0x99edbc6b;
        {
            Opacity light(body);
            swipe(.0,1.,r*(1.017+d.f()),c,15,thread);
            if(body>.33)swipe(.09,.68,.58*r,0x9cfff8e3,10,[&](double u){return thread(u)+P{0,-1.481*r};});
            if(d.p(.37))
                blade(thread(.24)+P{0,r*3.76},thread(.51)+P{0,r*4.111},thread(1.08)+P{0,r*2.998},.94*r,0xacd89339);
        }
        if(d.p(.219)&&lobe>.34){
            double u=d.f(.24,.77);
            double rr=(.031+d.f()*.172)*body;
            P q=thread(u);
            Opacity beams(.814*body);
            ellipse(q,1.913*rr,.788*rr,0xcff9edbd);
            if(d.p(.53))disk(q+P{.35+.183*seed,.061},.62*rr,0x8dfffcdd);
        }
    }
    // The last small glissando catches the edge of the water.
    for(int i=0;i<16;i++){
        double age=t-(207.34+.114*i);
        double reach=.84*wavelet(age/.138);
        if(reach<.02)continue;
        P p{-117.5+i*1.526,180.21+1.881*sin(1.37*i)+.533*age};
        Opacity edge(reach);
        double s=reach*reach;
        blade(p-P{4.1*s,.014},p-P{.11,.127*s},p+P{4.52*s,.01},.13*reach,0xbffff9d8);
        ellipse(p,.712*s,.113*reach,0x92fffbdb);
        ellipse(p+P{.304,.194},1.11*s,.034*reach,0xffedc45c);
    }
}
inline void lostPetals(const View& v){
    if(v.shot!=Shot::regalia)return;
    double t=v.t-202.;
    for(int i=0;i<5;i++){
        P p=std::array<P,5>{{{-141.4,173.3},{-145.1,177.5},{-146.8,172.12},{-96.2,143.6},{-87.,141.92}}}[i];
        p+=P{(.96+.271*sin(i*1.39))*t+.427*sin(t+i*.46),1.12*t+.47*cos(t*.98+i*.73)};
        if(!visible(p,4.))continue;
        Place piece(p,i==0?1.08:.43+.11*i,.11*sin(t+i)+.062*i,i&1);
        {Opacity o(.64);ellipse({.04,.184},1.339,.12,0x1f504b);}
        Stroke h({-1.38,.05});h.Q({-.824,-.47},{.39,-.316}).Q({1.19,-.072},{1.27,.053}).Q({-.33,.214},{-1.38,.05});
        paint(h,i%2?0xe48e88:0xf5b8a1,0x694244,.038);
        ribbon({-1.24,.046},{-.63,-.33},{.74,-.28},{1.04,-.041},0xffebbb,.041);
        blade({-1.29,.237},{-.081,.301},{1.741,.141},.046,pale);
    }
}
inline void flight(const View& v){
    double t=v.t;
    if(t<169.72||v.shot==Shot::trumpet||v.shot==Shot::dignity)return;
    auto f=crowns::feather(t);
    if(!visible(f.at(.5),64.))return;
    double age=t-169.72;
    if(age<1.88){
        for(int i=0;i<4;i++){
            double q=age-i*.094;if(q<0.)continue;
            double r=2.4+(1.-exp(-1.87*q))*47.2;
            double power=.991*step(.0,.071,q)*step(1.38,.27,q)*(1.-.122*i);
            ring({-176.,115.},r,r*.301,q*4.3,power,2043+79*i);
        }
        for(int j=0;j<33;j++){
            Dice g(j*17313);double u=age-g.f(.0,.127);if(u<0.)continue;
            double v=g.f(31.,96.),dx=g.f(-71.,71.),h=(v-350.*u)*u;
            if(h<0.)continue;
            P p={-176.+dx*u,115.-h};
            drop(p,{dx,700.*u-v},g.f(.09,.39));
        }
    }
    double weight=step(0.,.69,age);
    if(v.zoom()<2.65)weight*=.61;
    if(weight<.01)return;
    P tail=f.at(.93);
    P bow=f.at(.104);
    double wave=.73*sin(t*1.836);
    for(int k=0;k<5;k++){
        double f=.523*k,dist=7.6+.79*k;
        P drift={-.63*k,-.141*k};
        double alpha=(.469+.117*sin(t*1.372+k))*(1.-.166*k)*weight;
        ring(tail+drift,dist,dist*.284,f+t*2.7,alpha,7922+48*k,-.041);
        ring(bow+drift*.72,dist*.68,dist*.153,f-t*1.843,alpha*.786,779+91*k,.061);
    }
    // Wake leaves the barbs obliquely. A pulse runs back along it on
    // contact of the damselfly's feet with the bare quill.
    for(int i=0;i<15;i++){
        Dice d(113.18+i*917);
        double h=d.f(.291,.71);
        double width=d.f(.011,.098);
        double length=d.f(5.,24.);
        double phase=d.f(0.,tau);
        double alpha=weight*sat(.42+.224*sin(2.*t+phase)-.071*cos(3.87*t-phase));
        int side=i%3?1:-1;
        double v0=d.f(.095,.861);
        P keel=f.at(v0)+P{0.,side*(.824+3.62*sin(v0*pi))};
        auto pressure=[&](double u){
            return keel+P{-length*u,.091*u*length*side+.231*sin(7.76*u+phase+.9*t)+.047*sin(19.*u+1.32*t)};
        };
        Opacity veil(alpha*weight);
        swipe(.0,1.,width,i%3?0xd9e9b7:0x165459,20,pressure);
        if(i%3==2)swipe(.07,.49,width*.81,waterPearl,9,[&](double u){return pressure(u)+P{0,.112};});
    }
    if(v.shot==Shot::regalia){
        if(t>=204.666&&t<206.31){
            double u=t-204.666;
            P origin=crowns::feather(204.666).perch;
            for(int j=0;j<3;j++){
                double a=u-j*.079;if(a<0.)break;
                double radius=1.182+17.*a;
                ring(origin,radius,radius*.283,a*5.6,step(1.41,.16,a)*step(0.,.091,a)*.837,7854+j*213);
            }
        }
        if(t>203.7){
            Place down(f.perch+P{-.06,.614},P{.983,.076},P{.078,-.74});
            Opacity o(.259*step(203.7,204.69,t));
            wing::paint(v,{},f.angle);
        }
    }
}
}
