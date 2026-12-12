#pragma once
#include "brushwork.hpp"
namespace muster {
using namespace ford;

// Everything on a standard is sewn into the same moving silk. Arris is
// measured in cm from the hoist, along a line of weft rather than on screen.
struct Silk {
    int id;
    bool western;
    double h,w,flight,gather,eddy,pitch;
    Silk(const Dress& a,double t,double breeze):id(a.id),western(a.side==RED){
        h=mix(78.,101.,rnd(id,4));w=h*(western?1.38:1.62);
        flight=4.73*t+tau*rnd(id,1)+.46*sin(1.36*t+id);
        eddy=2.1*t+tau*rnd(id,8)+.15*sin(1.71*t);
        gather=.37+.43*breeze+.17*sin(eddy);
        pitch=6.6+4.7*sin(eddy-.659)+3.54*cos(.729*t+1.411*id)-9.52*breeze;
    }
    P at(double u,double v)const{
        double yaw=flight-u*6.271-.21*v-.41*sq(u);
        double bend=sin(yaw)+.25*sin(eddy-9.1*u+1.12*v);
        double crimp=.34+.54*sin(yaw+.98);
        double roll=sin(2.*yaw+1.37)+.44*sin(.66*eddy+1.44-18.7*u);
        double x=-(w*(.966-.045*gather)+6.18*bend+3.35*v+1.83*roll)*u-.96;
        double y=h*v+u*(pitch+(.61+gather)*(6.47*bend+1.86*roll)
            +crimp*3.27*(v-.44)+sq(u)*(3.33*sin(2.13*flight-13.*u+1.48*v)));
        return {x,y};
    }
    P operator()(double u,double v)const{return at(u,v);}
    double edge(double v)const{return western?1.:1.-.273*(1.-abs(2.*v-1));}
    P hem(double v,double inset=0)const{return at(edge(v)-inset,v);}
    Stroke seam(double v,double inset=0,int n=24)const{
        Stroke s;
        for(int j=0;j<=n;j++)s.L(at(inset+double(j)/n*(edge(v)-2*inset),v));
        return s;
    }
    Stroke bolt(int n=18)const{
        Stroke s;
        for(int j=0;j<=n;++j)s.L(at(double(j)/n,0));
        for(int j=1;j<=n;++j)s.L(hem(double(j)/n));
        for(int j=n-1;j>=0;j--)s.L(at(double(j)/n,1));
        return s;
    }
};
inline void iris(const Silk& s,int d){
    // Laid with a double line of couched gold on an enamel-green roundel.
    double M=s.w/s.h;
    auto f=[&](double x,double y){return s(.493+.325*x/M,.502+.325*y);};
    auto polar=[&](double r,double q){P v=vec(q)*r;return f(-v.x,v.y);};
    auto ring=[&](double r,C ground,C edge,double nib,int n=44){
        Stroke a;for(int i=0;i<n;++i)a.L(polar(r,i*tau/n));
        paint(a,ground,edge,nib);
    };
    ring(1.064,0x295e44,walnut,1.34);
    ring(1.03,0,warmGold,1.37);
    if(d>=1)ring(.963,0,0xefebc458,.49);
    for(int i=0;i<8;i++){
        double phi=(i+.18)*tau/8;
        Stroke p(polar(.116,phi-.031));
        p.B(polar(.67,phi-.479),polar(.891,phi-.313),polar(.942,phi+.016),6)
         .B(polar(.86,phi+.397),polar(.59,phi+.38),polar(.116,phi-.031),7);
        paint(p,i%3?warmGold:gilt,tea,.51);
        if(d>=1){
            blade(polar(.256,phi+.012),polar(.553,phi+.088),polar(.901,phi+.01),2.22,glint);
            jet(polar(.237,phi-.016),polar(.573,phi-.15),polar(.832,phi-.073),0xb4904620,.99,.12);
            jet(polar(.42,phi+.31),polar(.676,phi+.204),polar(.84,phi+.156),0xffd98c2e,.53,.14);
            P p=polar(.836,phi+pi/8);
            disk(p,.75,pearl);
            disk(polar(.711,phi+pi/8),.43,gold);
            if(d>=2)for(int j=0;j<6;j++)disk(polar(.983,phi+(j-2.5)*tau/48),j==0?.51:.285,leaf);
        }
    }
    ring(.335,lac,goldink,.46,20);
    ring(.262,0x9e252b,leaf,.83,20);
    ring(.13,cream,0xeba351,.66,16);
    if(d>=1){
        boss(f(.005,.02),2.38,glint,lac,d>1);
        for(int i=0;i<16;i++)disk(polar(.302,i*pi/8),.62,electrum);
    }
}
inline void pearls(const Silk& s,int d){
    // A three-loop device with single seed pearls along each outer edge.
    auto p=[&](P q){return s(.395+.354*q.x*s.h/s.w,.492+.354*q.y);};
    auto ray=[&](double a,double x,double y){return p(spin({x,y},a));};
    for(int i=0;i<3;i++){
        double a=pi*.5+i*tau/3-.029;
        auto f=[&](double x,double y){return ray(a,x,y);};
        Stroke loop(f(.025,-.04));
        loop.B(f(.284,-.121),f(.346,-.451),f(.672,-.403),8)
            .B(f(.978,-.361),f(1.107,-.06),f(.994,.148),7)
            .B(f(.829,.458),f(.568,.503),f(.311,.278),9)
            .Q(f(.146,.134),f(.025,-.04),6);
        paint(loop,0x166267,warmGold,1.89);
        Stroke petal(f(.102,-.04));
        petal.B(f(.343,-.084),f(.519,-.221),f(.861,-.06),6)
            .B(f(.648,.124),f(.436,.105),f(.102,-.04),6);
        paint(petal,leaf,tea,.52);
        if(d>=1){
            jet(f(.174,-.01),f(.646,-.083),f(.79,-.051),old,1.21,.17);
            jet(f(.283,.144),f(.652,.279),f(.862,.077),glint,.52,.12);
            jet(f(.289,-.221),f(.567,-.479),f(.84,-.222),0x66a58e,.73,.25);
        }
        int j=0;
        for(P q:loop.p){
            if((++j&1)==0)continue;
            P from=q-p({0,0});
            double k=j<7||j>21?.69:.956;
            P knot=p({0,0})+from*(1.+k*.106);
            disk(knot,1.242*k,pearl,d>=1?goldink:0,.27);
            if(d>1)disk(knot+P{-.27,-.24},.449*k,0xfffef0d5);
        }
    }
    boss(p({0,0}),.073*s.h,warmGold,goldink,d>=1);
    disk(p({0,0}),.052*s.h,0x77283a);
    disk(p({0,0}),.021*s.h,pearl);
    if(d>0)for(int i=0;i<8;i++)disk(ray(tau*i/8,.176,.009),.73,gold);
}
inline void silkenTail(P origin,double span,double width,double phase,C dark,C lit,int d){
    auto q=[&](double u,double n){
        double drop=(6.+17.*sin(phase*.32)+5.*cos(phase-2.))*u+14.*sq(u);
        double bend=(12.1*sin(phase-5.9*u)+5.7*sin(phase*1.8-13.*u))*u;
        return origin+P{-u*span+n*1.61*u,bend+drop+n*width*(1.38-.58*u)};
    };
    int cuts=d<1?9:18;
    Stroke band;for(int i=0;i<=cuts;i++)band.L(q(i/double(cuts),-.5));
    band.L(q(.913,.03));
    for(int i=cuts;i>=0;i--)band.L(q(i/double(cuts),.5));
    paint(band,dark,walnut,.61);
    if(d>=0){
        Stroke seam;for(int i=0;i<=cuts;++i)seam.L(q(i/double(cuts),.31));
        pen(seam,lit,d>0?.98:1.31);
        if(d>=1)for(int i=1;i<=20;i++)disk(q(.045*i,-.20),.6,lit);
    }
}
inline void silk(const Dress& a,double t,double breeze,int d){
    Silk s(a,t,breeze);
    bool r=s.western;
    C tone=r?0xd33722:0x163d77;
    C lining=r?0x781a28:0x0e2754, piping=r?leaf:gold;
    if(!bounds(-244,-62,15,146))return;
    Stroke bolt=s.bolt(d<0?6:d==0?12:26);
    if(d>=0&&rnd(a.id,4)>.65){
        silkenTail({-1,1},s.w+33.,8.,s.flight+1.34,r?0x22563d:sindur,glint,d);
    }
    paint(bolt,tone,r?0x682429:0x0e2249,1.25);
    if(d<0) {
        pen(s.seam(.066,0,5),gold,3.51);
        pen(s.seam(.922,0,5),gold,2.66);
        if(r){
            disk(s(.494,.48),.297*s.h,0x246340,warmGold,3.18);
            disk(s(.494,.48),.203*s.h,leaf);
            disk(s(.494,.48),.083*s.h,cardinal);
        }else{
            for(int i=0;i<3;i++){
                P u=vec(i*tau/3+pi*.5);
                disk(s(.395,.49)+u*.212*s.h,.109*s.h,gold);
            }
        }
        return;
    }
    if(d>0){
        int n=d>=2?52:28;
        for(int j=1;j<n;++j){
            double v=(j+.67*rnd(j,a.id))/n;
            if(v<.13||v>.87)continue;
            double x=.03+.331*rnd(j,4),x2=.536+(s.edge(v)-.571)*rnd(j,11);
            quill(s(x,v),s(.393,v-.005),s(.555,v+.01),s(x2,v),
                  shade(tone,rnd(a.id,j)<.489?.932:1.073),.34,.11,6);
        }
    }
    for(int i:{0,1}){
        double v=i?.94:.06;Stroke band=s.seam(v,0,20);
        pen(band,walnut,10.31);
        pen(band,piping,9.32);
        pen(band,lining,6.71);
        for(int k=1;k<=23;k++) {
            double u=k/24.*s.edge(v); P p=s(u,v);
            if(d&&k%3==0) {
                paint({s(u-.011,v),s(u,v-.021),s(u+.011,v),s(u,v+.021)},r?warmGold:pearl);
                if(d>=2)boss(p,.62,gold,tea,false);
            }else disk(p,d>=1?.83:1.01,r?electrum:pearl);
        }
        if(d>=1){
            pen(s.seam(i?.994:.006),electrum,.72);
            pen(s.seam(i?.868:.132,.016),gold,.52);
        }
    }
    if(r)iris(s,d);else pearls(s,d);
    Stroke border;
    for(int j=0;j<=12;j++)border.L(s.hem(j/12.,.012));
    pen(border,lining,4.28);
    pen(border,gilt,2.39);
    for(int i=0;i<2;i++){
        Stroke pleat;
        for(int j=0;j<=9;j++)pleat.L(s(.025+i*.019,.994*j/9));
        pen(pleat,i?lining:gilt,i?.75:3.);
    }
    if(d>=1){
        for(int i=0;i<29;i++){
            double v=(i+.47)/29.;
            if(i%2==1)disk(s.hem(v,.032),.73,gold);
            else line(s.hem(v,.016),s.hem(v,.034),leaf,.64);
        }
        // Slender transparent glazes ride the high and low points. Draw
        // each as a single shape to avoid puddles at the joins.
        Clip print(bolt);
        for(int j=0;j<3;j++){
            double x=1.48*fract((s.flight+.34)/tau+j/3.)-.22;
            double dip=(j==1?.048:-.065)+.012*sin(s.eddy+j);
            for(int k=0;k<3;k++){
                Stroke wrap;
                auto edge=[&](int i,int face){
                    double t=i/9.,bend=.014*sin(t*4.+s.eddy+x);
                    double w=(j==2?.055:.033)*(.69+.33*sin(3.23*t+1.4))*(1.-.36*k);
                    return s(x+dip*t+bend+face*w,t);
                };
                for(int i=0;i<=9;i++)wrap.L(edge(i,1));
                for(int i=9;i>=0;i--)wrap.L(edge(i,-1));
                Opacity blend(j==2?.037:.046);
                paint(wrap,j==2?0xfbc977:0x160f29);
            }
        }
    }
    pen(bolt,lining,.78);
    if(d>=1){
        for(int i=0;i<4;i++){
            P p=s.hem((i%2)+((i/2)?(i%2?-.031:.023):0.));
            double w=4.5+rnd(i,a.id)*4.72;
            jet(p,p+P{-2.17,.63},p+P{-w,2.17*sin(s.eddy+i)},i<2?tone:old,.72,.08);
        }
    }
    for(int i=0;i<=5;i++){
        P q=s(.019,i/5.);
        line(q+P{-2,-.85},q+P{5.92,1.06},tea,3.13);
        line(q+P{-2,-.92},q+P{5.96,1.03},gilt,2.08);
        if(d>=1)disk(q+P{-2,-.85},.74,glint);
    }
}
} // namespace muster
