#pragma once
#include "ink.hpp"
namespace actor { namespace stencil {
// The cloth is laid over two continuous, moving contours. The inside of
// the knee gathers and the outside opens as the tibia turns. The weave,
// discolouration and loose edges follow the same folds as the large bands.
struct Dressing {
    C c;
    Pt ux,uy,vx,vy;
    double flex,co;
    Pt U(double x,double y)const{return ux*x+uy*y;}
    Pt V(double x,double y)const{return vx*x+vy*y;}
    Dressing(C c,Pt a,Pt b):c(c){
        uy=a.unit();vy=b.unit();Pt y=(uy+vy).unit();
        double ang=tangent(y);uy=rot(uy,ang);vy=rot(vy,ang);
        ux=uy.perp()*-1.;vx=vy.perp()*-1.;
        flex=std::abs(uy.x);co=std::max(.52,uy.y);
    }
    static Pt cubic(Pt a,Pt b,Pt d,Pt e,double u){
        double v=1.-u;return a*(v*v*v)+b*(3*v*v*u)+d*(3*v*u*u)+e*(u*u*u);
    }
    Pt operator()(double x,double y)const{
        // y ranges from the top turn (0) to the bottom turn (1).
        Pt left,right;
        double cinch=51./co+2.;
        double fold=cap(1.06-1.17*flex,.11,1.);
        Pt lo{-cinch,2},hi{59+5*flex,-1};
        if(y<.414){
            double u=y/.414;
            left=cubic(U(-58,-98),U(-57,-81+17*fold),lo+Pt{-5*flex,-32*fold},lo,u);
            right=cubic(U(63,-98),U(63,-59),hi+Pt{0.,-45.-7*flex},hi,u);
        }else{
            double u=(y-.414)/.586;
            left=cubic(lo,lo+Pt{-2.-4*flex,32*fold},V(-75,94),V(-58,137),u);
            right=cubic(hi,hi+Pt{1.,40.+15*flex},V(55,101),V(44,143),u);
        }
        Pt mid=mix(left,right,x);
        double bow=6.7*std::cos(4.1*y+.45)+1.9;
        return mid+Pt{0,bow*4*x*(1.-x)};
    }
    void to(double x,double y,bool first=false)const{
        Pt a=(*this)(x,y);if(first)m(c,a);else l(c,a);
    }
    void area(std::initializer_list<Pt> shape)const{
        auto a=shape.begin();to(a->x,a->y,true);
        auto start=*a;Pt last=start;
        while(++a!=shape.end()){
            int count=std::max(1,int(std::abs(a->y-last.y)*21+std::abs(a->x-last.x)*6));
            for(int i=1;i<=count;i++)l(c,(*this)(mix(last.x,a->x,1.*i/count),mix(last.y,a->y,1.*i/count)));
            last=*a;
        }
        int count=std::max(1,int(std::abs(start.y-last.y)*21+std::abs(start.x-last.x)*6));
        for(int i=1;i<=count;i++)l(c,(*this)(mix(last.x,start.x,1.*i/count),mix(last.y,start.y,1.*i/count)));
    }
    void across(double rear,double front,double bow,double w,double start=0,double finish=1)const{
        auto at=[&](double x){return (*this)(x,mix(rear,front,x)+4*bow*x*(1-x));};
        Pt a=at(start),d=at(finish);cut(c,a,at(.5*(start+finish))*2-(a+d)*.5,d,w);
    }
    void strip(double rear,double front,double width,double bow,Colour raw,Colour edge,Colour crease)const{
        auto y=[&](double x){return mix(rear,front,x)+4*bow*x*(1-x);};
        for(int i=0;i<=14;++i){double x=i/14.;to(x,y(x),i==0);}
        for(int i=14;i>=0;--i){double x=i/14.;to(x,y(x)+width);}
        ink(c,raw);fill(c);
        across(rear,front,bow,4.51,.0,.97);ink(c,crease);fill(c);
        across(rear+.017,front+.012,bow,2.51,.15,.95);ink(c,edge);fill(c);
    }
};
inline void wrap(const Block&w){
    auto&p=w.p;C c=w.c;auto a=p.thigh[0],k=p.knee[0],z=p.ankle[0];
    Pt u=(k-a).unit(),v=(z-k).unit(),axis=(u+v).unit();
    align(c,k,-tangent(axis));Dressing f{c,u,v};
    f.area({{0,.003},{.16,.008},{.31,.005},{.49,.013},{.6,.008},{.73,.013},{.84,.002},{1,-.002},
            {1.01,.091},{.99,.164},{1.013,.184},{1.,.293},{1.019,.312},{1.,.428},
            {1.021,.512},{.998,.64},{1.016,.741},{.995,.819},{1.,.982},{.94,.992},{.85,.989},
            {.71,1.002},{.56,.992},{.41,1.003},{.27,.995},{.1,.992},{0,1.},{-.012,.881},
            {.004,.776},{-.025,.747},{.003,.658},{-.028,.62},{0,.558},{-.017,.49},{.006,.361},{-.024,.282},
            {0,.247},{-.017,.167},{-.01,.066}});
    save(c);
    if(w.mono()){fill(c);end(c);end(c);return;}
    CGContextClip(c);w.paint(w.bone);CGContextFillRect(c,CGRectMake(-222,-191,444,400));
    Colour flax=tint(w.bone,w.paper,.33),sage=tint(w.bone,w.cold,.52),brown=tint(w.cold,w.shade,.29),
        tea=tint(w.honey,w.bone,.57);
    if(w.style==5){flax=tint(w.bone,w.paper,.15);sage=tint(w.cold,w.bone,.34);brown=w.inkBlue;tea=w.honey;}
    // A first turn around the tibia. The next rises towards the kneecap.
    f.strip(.82,.723,.20,.026,w.paper,w.chalk,sage);
    f.strip(.656,.741,.134,-.013,flax,w.paper,sage);
    f.strip(.435,.675,.201,.026,w.paper,w.chalk,w.cold);
    f.strip(.382,.496,.182,.031,flax,w.chalk,sage);
    f.strip(.398,.154,.191,-.021,w.paper,w.chalk,w.cold);
    f.strip(.138,.335,.181,.012,flax,w.chalk,sage);
    f.strip(.028,.039,.148,.011,w.paper,w.chalk,sage);
    f.strip(.112,.014,.11,.026,w.paper,w.chalk,flax);
    // Cool light on the back of the knee. The dark cuts pick up the
    // compression in the creases as he brings the heel towards the thigh.
    f.area({{0,0},{.29,0},{.31,.034},{.23,.060},{.26,.123},{.41,.177},
            {.27,.162},{.37,.206},{.28,.198},{.23,.241},{.43,.295},{.29,.285},
            {.26,.33},{.37,.371},{.23,.358},{.34,.384},{.17,.424},{.24,.476},
            {.29,.496},{.24,.528},{.32,.599},{.27,.604},{.34,.681},{.19,.639},
            {.28,.693},{.31,.754},{.38,.788},{.27,.791},{.22,.841},{.35,.873},
            {.23,.882},{.26,.953},{.16,1.02},{-.06,1.02},{-.06,-.04}});w.strike(sage);
    f.area({{0,.001},{.16,0},{.1,.111},{.18,.163},{.13,.209},{.3,.262},{.12,.225},
            {.08,.275},{.15,.284},{.04,.293},{.19,.35},{.08,.333},{.29,.403},
            {.11,.402},{.23,.442},{.09,.44},{.17,.528},{.05,.512},{.03,.579},
            {.14,.626},{.08,.647},{.17,.716},{.06,.722},{.18,.778},{.05,.774},
            {.12,.809},{.12,.909},{.04,.932},{.11,1.},{-.045,1.05},{-.04,-.025}});w.strike(w.cold);
    f.area({{-.04,.274},{.19,.328},{.05,.332},{.27,.391},{.05,.374},{.24,.421},
            {.03,.413},{.21,.455},{.04,.456},{.13,.512},{-.03,.475}});w.strike(brown);
    f.area({{.53,.096},{.85,.044},{1,.056},{.96,.107},{.99,.167},{.89,.183},{.83,.144},
            {.87,.095},{.77,.122},{.6,.122}});w.strike(w.chalk);
    f.area({{.7,.252},{.84,.27},{.92,.298},{.94,.379},{.89,.33},{.65,.312},
            {.48,.274},{.53,.249},{.59,.282}});w.strike(w.chalk);
    f.area({{.6,.382},{.82,.427},{.98,.482},{.95,.567},{.9,.54},
            {.67,.5},{.46,.467},{.59,.473},{.44,.404}});w.strike(w.chalk);
    f.area({{.65,.61},{.88,.54},{.99,.55},{.95,.607},{.84,.616},
            {.72,.692},{.58,.682},{.73,.644}});w.strike(w.chalk);
    f.area({{.69,.785},{.97,.765},{.92,.895},{.81,.931},
            {.85,.864},{.65,.855},{.42,.849},{.62,.827}});w.strike(w.chalk);
    // The loose opposing turns press down on the first layer.
    w.paint(sage);
    f.across(.209,.422,.012,3.97,.0,.86);f.across(.389,.628,.021,3.1,.18,.98);
    f.across(.622,.443,-.022,3.2,.38,1);f.across(.804,.756,.015,3.45,.0,.82);
    f.across(.151,.122,.021,2.57,.23,.96);fill(c);
    w.paint(w.cold);
    f.across(.279,.485,-.003,2.9,.0,.52);f.across(.408,.645,.032,3.3,.03,.54);
    f.across(.618,.442,.002,3.1,.16,.58);f.across(.775,.803,.026,2.88,.0,.39);
    f.across(.926,.923,.027,3.47,.0,.53);fill(c);
    w.paint(w.paper);
    f.across(.154,.025,.014,2.6,.03,.91);
    f.across(.271,.479,.008,2.1,.1,.75);f.across(.402,.643,.029,2.27,.05,.91);
    f.across(.632,.455,-.017,2.31,.24,1);f.across(.83,.766,.019,2.71,.05,1);fill(c);
    // Ochre cinder in the cloth, seen at close range.
    f.area({{.31,.336},{.47,.358},{.45,.375},{.54,.396},{.35,.381},{.42,.391},
            {.27,.381},{.44,.367}});w.strike(tea);
    f.area({{.09,.687},{.14,.715},{.28,.731},{.36,.77},{.26,.752},{.24,.772},
            {.17,.743},{.1,.748}});w.strike(tea);
    f.area({{.84,.57},{.91,.546},{.98,.552},{.92,.565},{.96,.591},{.88,.586}});w.strike(tea);
    Dice rnd(1012);
    for(int i=0;i<160;i++){
        double x=rnd(.01,.991),y=rnd(.009,.992);
        double dir=y<.26?-.12:y<.436?.205:y<.593?-.21:y<.735?.19:-.075;
        double scale=.34+rnd();w.paint(i%5==0?tea:(i%3==1?w.chalk:sage));
        double d=rnd(.016,.083);
        if(i%4==1)flick(c,f(x,y),f(x-.01,y+.023),.63*scale);
        else flick(c,f(x,y),f(x+d,y+dir*d),.93*scale);
        fill(c);
    }
    // A stitched hem and one small split.
    w.paint(sage);
    f.across(.047,.031,.011,1.52,.18,.95);f.across(.966,.967,-.014,1.84,.06,.92);
    for(int i=0;i<21;i++){
        double x=.037+i*.045;
        flick(c,f(x,.969+.013*std::sin(x*3.1)),f(x+.006,.993),.79);
        flick(c,f(x,.016),f(x+.002,.032),.58);
    }
    fill(c);
    f.area({{.935,.729},{.974,.712},{1.,.732},{1.,.763},{.964,.744},{.926,.758},{.95,.739}});w.strike(w.cold);
    w.paint(w.paper);f.across(.19,.03,.013,1.76,.21,.81);f.across(.618,.644,.02,1.93,.21,.73);fill(c);
    end(c);
    double drift=p.wind*4.-7*p.pitch[0];
    auto fiber=[&](Pt at,double dx,double dy,double sway,double width){
        curve(c,at,at+Pt{dx*.7,1.+sway},at+Pt{dx*.59,dy*.82},at+Pt{dx,dy},width);
    };
    w.paint(w.bone);fiber(f(.04,.64),-16,7+drift,-6,1.64);fiber(f(.01,.68),-13,11+drift,1.,1.18);
    fiber(f(.1,.997),-7,5.+drift*.4,1.,1.2);
    fiber(f(.96,.733),5,9.,-3.,1.27);fill(c);
    w.paint(w.chalk);fiber(f(.13,.994),-9,7+drift*.7,1.,.88);
    fiber(f(.28,.995),-7,3.,.35,.94);fiber(f(.19,.014),-12,-4.,-5.,1.);fill(c);
    end(c);
}
} }
