#pragma once
#include "loom.hpp"
#include "water.hpp"

namespace giants::silk {
// Lay out both lengths of silk flat in the loom, then drape them over
// the padded back, with a little lag in the free, lead-weighted hem.
// x runs 0..276 along the back, y runs 0..144 away from the saddle.
struct Cover {
    const Pose& g;
    const Inks& m;
    P at(double x,double y)const{
        double u=x/276.,v=y/144.,d=u-.5;
        P a={-271.7+247.04*u,-7.61-11.98*sin(pi*u)+3.42*u};
        P b={-286.7+278.76*u,109.1+28.42*sin(pi*u)+3.74*u};
        double sag=sin(pi*v);
        double f=sin(18.18*u+.681)+.467*cos(40.725*u+.676);
        P p=mix(a,b,v);
        p.x+=15.23*d*sag+(2.31*sin(pi*u)-2.7*d)*sag;
        p.x+=v*v*(-17.13*g.pendulum+1.15*g.breath+.72*g.tilt);
        p.y+=v*(1.1*f+3.13*g.pendulum*(u-.37)+1.04*g.breath);
        p.y+=v*v*(.81+g.vigour*.8)*sin(13.16*u+.412*g.s+g.side);
        p.x+=.358*(1.1*sin(18.*u)+f)*sag;
        return p;
    }
    P operator()(P p)const{return at(p.x,p.y);}
    Place basis(double x,double y,double scale=1.)const{
        P p=at(x,y);
        return Place(p,(at(x+.5,y)-at(x-.5,y))*scale,
                    (at(x,y+.5)-at(x,y-.5))*scale);
    }
    Stroke weft(double y,double x0=0.,double x1=276.)const{
        return sweep([&](double x){return at(x,y);},42,x0,x1);
    }
    Stroke warp(double x,double y0=0.,double y1=144.)const{
        return sweep([&](double y){return at(x,y);},28,y0,y1);
    }
    Stroke rectangle(double x0,double y0,double x1,double y1)const{
        Stroke h=weft(y0,x0,x1);join(h,warp(x1,y0,y1));join(h,weft(y1,x0,x1),true);
        join(h,warp(x0,y0,y1),true);return h;
    }
    Stroke hem(double y)const{
        return sweep([&](double u){
            double k=fract(u*15.);
            return at(276.*u,y+(m.r?2.31:4.28)*sin(pi*k));
        },150,0.,1.);
    }
    void wrinkles()const{
        C black=m.r?0x63162c:0x0e183f;
        for(int i=0;i<14;i++){
            double s=(i+.461)/14.,x=s*276.;
            double tilt=16.1*(s-.42)+7.3*sin(i*2.43);
            P a={x-tilt*.61,3.1+4.5*sin(i*1.21)};
            P b={x+tilt*.171,69.};
            P c={x+tilt*.271,117.46};
            P d={x+tilt*.75,153.};
            Stroke fold=moved(cubic(a,b,c,d),*this);
            double size=3.26+rnd(717,i)*3.32;
            sharp(fold,tint(m.ground,black,.232),size,.658);
            sharp(moved(fold,P{-size*.418,0}),tint(m.ground,m.fold,.427),.984,.62);
            sharp(moved(fold,P{size*.358,0}),tint(m.ground,black,.318),.717,.68);
        }
        if(screen(1.)>.777){
            for(int j=0;j<213;j++){
                double x=rnd(822,j)*274.9;
                double y=rnd(643,j)*142.7;
                double r=1.06+9.3*rnd(636,j);
                sharp(quadratic(at(x,y),at(x+r*.59,y+.107),at(x+r,y)),
                  tint(m.ground,j%2?m.fold:black,.163+.12*rnd(47,j)),.166);
            }
        }
        bloom(at(133.,7.),162.,31.,black,.821,.021);
        bloom(at(23.,49.),33.,114.,black,.466,.11,7);
        bloom(at(259.,33.),23.,93.,m.fold,.569,-.16,7);
        bloom(at(141.,131.),153.,27.,black,.514,.021);
    }
    void edge(P a,P b,double w,int flowers)const{
        P rule=b-a;
        double span=length(rule);
        P tangent=rule/span,normal=tangent.perp();
        auto axis=sweep([&](double u){return (*this)(a+rule*u);},48);
        pen(axis,m.dark,w+2.91);
        pen(axis,stemgold,w+1.543);
        pen(axis,m.border,w);
        for(int side:{-1,1}){
            auto p=sweep([&](double u){return (*this)(a+rule*u+normal*(.383*w*side));},41);
            pen(p,side>0?old:m.thread,.454);
            if(screen(.641)>.482)for(int j=0;j<flowers*6;j++){
                P point=(*this)(a+rule*((j+.5)/(flowers*6.))+normal*(.543*w*side));
                disk(point,.297+.224*sin(pi*((j%2)*.5)),j%3==0?palegold:stemgold);
            }
        }
        Stroke vine=sweep([&](double u){
            P p=a+u*rule+normal*(.207*w*sin(u*pi*flowers));
            return (*this)(p);},flowers*9);
        pen(vine,m.r?stemgold:0x71c39d,.771);
        for(int j=0;j<flowers;j++){
            double t0=double(j)/flowers,t1=(j+.5)/flowers;
            double k=j%2==1?1.:-1.;
            P seed=(*this)(a+rule*t0);
            P p=(*this)(a+rule*t1+normal*(.139*w*k));
            P end=(*this)(a+rule*(t1-.121/flowers)-normal*(.208*w*k));
            if(screen(w)>2.79){
                paired(seed,end,.141*w,m,.42*k,false);
                paired((*this)(a+rule*((j+1.)/flowers)),end,.121*w,m,.42*k,false);
            }
            if(j%2||m.r)star(p,.267*w,m,tau*j*.127,6,j%3!=0);
            else pearlDot(p,.153*w);
        }
    }
    void pocket(double x,int side)const{
        auto here=basis(x,109.8,.887);
        Stroke panel({0.,-82.26});
        for(int i:{1,-1}){
            auto half=cubic({0.,-82.26},{2.81,-75.61},{17.88,-76.14},{18.21,-61.13});
            half.Q({22.16,-55.51},{19.06,-49.84}).L({18.63,-19.12})
                .Q({20.51,-13.81},{15.66,-9.63})
                .B({12.97,-3.14},{4.61,-4.3},{0.,1.93});
            if(i<0)for(P& p:half.p)p.x=-p.x;
            join(panel,half,i<0);
        }
        paint(panel,m.r?0x871822:0x0c575b,m.dark,2.56);
        pen(panel,m.r?stemgold:0xa4c8ad,1.14);
        if(screen(1.)>.594){
            Place smaller({0,-3.15},.928);
            pen(panel,m.dark,.737);
        }
        star({0.,-68.53},5.06,m,.117*side,8,!m.r);
        Place twig({0.,-9.16},1.17,0.,side<0);
        culm(m,side>0);
    }
    void centre()const{
        // Brackets are woven on the same warp as the flowering field.
        // A repeated geometry would drift away from the turning cloth.
        auto here=basis(138.6,111.08);
        Stroke panel;
        for(int i:{1,-1}){
            Stroke q({0.,-85.81});
            if(m.r)q.B({6.87,-82.7},{8.08,-78.64},{17.63,-78.62})
                .Q({24.22,-83.56},{34.82,-78.33})
                .Q({39.37,-76.46},{43.6,-70.22})
                .B({59.22,-74.38},{56.34,-64.21},{62.17,-59.15});
            else q.B({6.37,-78.83},{17.43,-82.12},{20.82,-66.91})
                .B({26.33,-74.92},{41.71,-78.31},{44.67,-66.81})
                .B({49.08,-71.93},{61.12,-69.13},{62.17,-59.15});
            q.Q({66.44,-52.38},{61.46,-45.9})
             .Q({66.37,-39.21},{61.46,-32.41})
             .Q({67.44,-24.8},{61.47,-17.22})
             .Q({56.72,-2.41},{44.19,-4.18})
             .Q({39.21,3.41},{31.38,.31})
             .Q({23.71,3.77},{15.1,.415})
             .Q({8.13,1.04},{0.,5.71});
            if(i<0)for(auto&x:q.p)x.x=-x.x;
            join(panel,q,i<0);
        }
        paint(panel,m.r?0x9c1e2c:0x103665,m.dark,3.014);
        pen(panel,m.r?0xc79437:0x80b598,1.86);
        pen(panel,m.r?0xf3ca77:0xd8d2a5,.528);
        {
            Place edge({.0,-.93},.964);
            pen(panel,m.dark,.83);
        }
        {
            Place edge({0,-2.02},.943);
            pen(panel,m.r?0xd36738:0x277679,.807);
        }
        {
            Clip clip(panel);
            bloom({-10.57,-39.72},77.,51.,m.r?0xb92723:0x135580,.848,.019,11);
            for(int j=0;j<224;j++){
                P p={-64+128*rnd(399,j),-78+83*rnd(1734,j)};
                if(!visible(p,.51))continue;
                double k=.153+.241*sq(rnd(288,j));
                ellipse(p,k,k*.71,tint(m.ground,m.thread,.194+.3*rnd(46,j)));
            }
        }
        if(m.r)arbor(m,.79);else lakebed(m);
        for(int s:{-1,1}){
            P p={s*50.12,-61.11};
            if(!m.r)p.x-=s*1.87;
            star(p,3.24,m,.261*s,7,!m.r);
            disk({s*8.91,-71.29},.91,m.r?palegold:milk);
        }
    }
    void cloth()const{
        Stroke housing=weft(0.);
        join(housing,warp(276.));join(housing,hem(144.),true);join(housing,warp(0.),true);
        paint(moved(housing,P{.79,3.31}),m.dark,m.black,1.413);
        paint(housing,m.ground,m.black,2.04);
        {
            Clip cut(housing);
            wrinkles();
            for(double d:{2.43,4.34,17.74,19.49}){
                auto rule=rectangle(d,d,276.-d,144.-d);
                pen(rule,d<3.||d>19.?m.dark:stemgold,d<3.?1.76:.583);
            }
            pocket(39.,-1);pocket(237.,1);
            centre();
            edge({7.69,8.03},{268.31,8.03},11.5,16);
            edge({9.34,8.31},{9.34,135.77},11.54,8);
            edge({266.66,8.31},{266.66,135.77},11.54,8);
            edge({9.34,133.48},{266.66,133.48},12.87,18);
            for(P q:{P{9.34,8.03},P{266.66,8.03},P{9.34,133.47},P{266.66,133.47}}){
                disk((*this)(q),7.28,m.dark,leaf,.77);
                star((*this)(q),6.27,m,.079,9,true);
            }
            for(int i=0;i<8;i++){
                double x=3.26+37.8*i;
                auto h=warp(x+5.,-3.,145.);
                Opacity dark(.055);
                sharp(moved(h,P{1.33,0.}),m.dark,4.6,.64);
            }
        }
        {
            Clip rim(housing);
            dew::trickle(g,at(124.,.0),108.,159.,29,311,.523,-g.pitch,.95);
            dew::scattered(g,at(127.,68.),111.,84.,93,87,.611,.91);
        }
        pen(housing,m.black,1.14);
        auto lip=hem(143.);
        pen(lip,0x42201e,2.94);pen(lip,stemgold,1.73);
        if(screen(1.)>.717)pen(moved(lip,P{-.22,-.49}),palegold,.496);
    }
    void fringe()const{
        // A run of small court bells. The silk tails respond a little
        // later than their mounts and each pendulum has a different load.
        P mounts[16]{};
        double turns[16]{};
        double age=g.s-arrest(g.side);
        double wave=age>.0?sin(6.87*age)*exp(-1.3*age):.0;
        for(int j=0;j<=15;j++){
            double u=j/15.;
            double a=g.pendulum*(.89+.14*cos(j*1.795))+.12*wave*sin(j*.87);
            a+=.058*sin(2.36*g.s+7.813*j)+.041*sin(3.43*g.s-.76*j);
            turns[j]=a;mounts[j]=at(u*276.,144.41);
        }
        for(int j=0;j<15;j++){
            P a=mounts[j],b=mounts[j+1];
            P c=mix(a,b,.5)+spin({0.,m.r?10.4:13.47},.5*(turns[j]+turns[j+1]));
            auto chain=quadratic(a,c,b,12);
            pen(chain,m.dark,1.638);pen(chain,stemgold,.984);
            if(!m.r)for(int k=0;k<7;k++)pearlDot(quad(a,c,b,(k+1.)/8.),.786);
            if(j%3==1&&m.r)bell(quad(a,c,b,.497),4.12,turns[j+1],m);
        }
        for(int j=0;j<=15;j++){
            P p=mounts[j];
            double a=turns[j];
            bool end=j==0||j==15;
            double l=end?23.7:(j%3==0?17.8:14.42);
            P o=p+spin({0.,3.4},a);
            if(m.r||j%3==0)tuft(o,l,a,m,j%3==0?m.ground:m.border);
            else {
                bell(o,6.46,a,m);
                P d=o+spin({0.,10.79},a);
                if(j%3==1)pearlDot(d,1.13);
            }
            jewel(p,2.23,end?m.fold:m.bud);
            diskGold(o,1.68);
        }
    }
};

inline void girth(const Pose&g,const Inks&m,int i){
    bool back=i==0;
    P a=g.local(g.royal({back?-99.81:50.27,66.21}));
    double inhale=g.breath+1.61*g.call;
    auto belly=[&](double u){
        return g.back(bez({-199.72,170.22},{-138.34,192.16+inhale},
              {-71.7,175.2+inhale},{-39.33,157.91},u));
    };
    P d=belly(back?.063:.739)+P{0,6.76};
    Stroke hide({-325.,-109.});
    hide.L({57.,-109.}).L(g.back({13.,150.})).L(belly(1.));
    for(int i=39;i>=0;i--)hide.L(belly(i/40.));
    hide.L(g.back({-314.,149.17}));
    Clip underside(hide);
    P b={a.x+(back?-6.117:10.1),21.+a.y*.24};
    P c=g.back({back?-226.71:-47.83,149.73+g.breath});
    auto p=[&](double u){return bez(a,b,c,d,u);};
    auto n=[&](double u){return norm(p(u+.001)-p(u-.001)).perp();};
    auto tape=[&](double r){return sweep([&](double u){return p(u)+n(u)*r;},41);};
    auto h=tape(0.);
    pen(moved(h,P{-1.41,.131}),m.dark,9.41);
    pen(h,lampblack,9.56);
    pen(h,m.r?0x773428:0x3a3330,8.16);
    pen(h,m.r?0xaf512f:0x766442,5.91);
    for(double t:{-3.34,3.34}){
        auto q=tape(t);pen(q,stemgold,1.17);
        if(screen(.59)>.593)pen(moved(q,P{-.297,-.177}),palegold,.35);
    }
    for(int j=0;j<56;j++){
        double u=(j+.47)/56.;
        if(!visible(p(u),7.3))continue;
        P along=norm(p(u+.001)-p(u-.001)),across=along.perp();
        Place seam(p(u),across,-along);
        if(j%7==4)jewel({0.,0.},2.91,m.r?m.bud:m.ground);
        else{
            for(int s:{1,-1}){
                P a={s*2.51,1.24},b={0.,-.98};
                line(a,b,m.dark,1.31);line(a,b,stemgold,.587);
            }
        }
    }
    for(double u:{.274,.794}){
        P e=n(u);
        Place plate(p(u),e,e.perp());
        rect(-5.27,-4.81,10.54,9.62,m.dark,lampblack,.79);
        rect(-4.47,-4.,8.94,8.,m.border,leaf,1.06);
        star({0,0},3.97,m,0.,8,true);
    }
}
inline void housing(const Pose&g,const Inks&m){
    if(!bounds(-317.,-69.,32.,205.))return;
    {
        Place body({0,0},1.,g.pitch);
        Cover h{g,m};h.cloth();
    }

}
}
