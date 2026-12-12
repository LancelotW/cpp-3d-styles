#pragma once
#include "pose.hpp"
namespace giants {
constexpr C lampblack=0x21191a, darksepia=0x38221f, kola=0x503129,
    shellac=0x8e5838, foil=0xedca8d33, aureole=0xffe4b151, enamel=0x250f7377,
    mica=0x99ffd894, fillet=0x9f5c2e, buff=0xdeaf74, fleece=0xffedc5;
struct Inks {
    bool r;
    C hide,shade,black,coal,haze,flush,flesh,smoke,jaw,mud,pallid;
    C ground,border,dark,thread,fold,bud,fruit,flash;
    explicit Inks(const Pose&g):r(g.side>0){
        hide=r?0x746f67:0x70584a;
        if(g.calf)hide=r?0x898177:0x866a54;
        hide=tint(hide,0x23313b,.261*g.wet);
        shade=tint(hide,r?0x34282a:0x391f1d,.634);
        black=r?0x211b20:0x281815;
        coal=tint(black,hide,.43);
        haze=tint(hide,r?0xdbc49e:0xe3ad7f,.29);
        smoke=tint(hide,0xcad9c3,.189);
        flush=tint(r?0xac7161:0xa5644d,hide,g.calf?.35:.13);
        flesh=tint(r?0xd68b74:0xd38b66,hide,g.calf?.406:.075);
        pallid=tint(r?0xe1b190:0xf0bd8e,hide,g.calf?.216:.066);
        jaw=tint(shade,0xa94f31,.28);
        mud=tint(shade,0x493e32,.49);
        ground=r?0xb82126:0x183876;dark=r?0x5c1724:0x112346;
        border=r?0x7d1826:0x0c575b;thread=r?0xf3c77d:0xd1e1c8;
        fold=r?0xe34124:0x2e619a;bud=r?0x24664f:0x34a58d;
        fruit=r?0xf8e7bb:0xefa46f;flash=r?0xe9982f:0x52b9a3;
    }
};
inline Stroke cubic(P a,P b,P c,P d,int n=13){Stroke h(a);h.B(b,c,d,n);return h;}
inline Stroke quadratic(P a,P b,P c,int n=9){Stroke h(a);h.Q(b,c,n);return h;}
inline Stroke segment(P a,P b){return Stroke({a,b});}
template<class F>inline Stroke sweep(F at,int divisions=18,double a=0.,double b=1.){
    Stroke h;h.p.reserve(divisions+1);
    for(int i=0;i<=divisions;i++)h.L(at(mix(a,b,double(i)/divisions)));
    return h;
}
inline void join(Stroke&h,const Stroke&q,bool reverse=false){
    if(!reverse)h.p.insert(h.p.end(),q.p.begin(),q.p.end());
    else h.p.insert(h.p.end(),q.p.rbegin(),q.p.rend());
}
inline Stroke moved(Stroke h,P d){for(auto&p:h.p)p+=d;return h;}
template<class F>inline Stroke moved(Stroke h,F fn){for(auto&p:h.p)p=fn(p);return h;}
inline void sharp(const Stroke&h,C col,double width=.5,double bias=.5){
    int n=int(h.p.size());
    if(n<2)return;
    if(n==2){line(h.p[0],h.p[1],col,width);return;}
    int k=std::clamp(int(bias*(n-1)),1,n-2);
    P q=br(h.p[0]);
    for(int i=1;i<n;i++){
        P p=br(h.p[i]);
        double u=i<=k?(i-.5)/k:(n-.5-i)/(n-1.-k);
        page.strand(q,p,radius(width*(.045+.955*u*(2.-u))),col);
        q=p;
    }
}
inline void seam(const Stroke&h,C col,double w,P glimmer,C warm,double ratio=.65){
    sharp(moved(h,glimmer),warm,w*ratio);sharp(h,col,w);
}
// Soft deposits of diluted pigment. A few visible contour lines are left
// between the batches, as on repeatedly washed handmade paper.
inline void bloom(P center,double a,double b,C c,double density,double angle=0.,int n=8){
    if(!visible(center,max(a,b)))return;
    Opacity inkload(1-pow(max(.001,1.-density),1./n));
    for(int j=0;j<n;j++){
        double r=(j+.2)/n;double k=1.-.834*r;
        ellipse(center+P{-.031*a,.093*b}*r,a*k,b*k,c,0,0,angle);
    }
}
// Irregular islands of pale skin. Each stain has a fixed contour in
// the parent drawing. The same edge can be repeated in a darker wash.
inline void fleck(P o,double radius,C color,unsigned key){
    if(!visible(o,1.39*radius))return;
    double px=screen(radius);
    if(px<1.21){disk(o,radius,color);return;}
    static const auto nibs=[]{
        std::array<std::array<P,30>,53> shapes{};
        for(int k=0;k<53;k++){
            double phase=tau*rnd(k,412),a=.067+.181*rnd(k,621);
            double b=.063+.136*rnd(k,762);
            for(int j=0;j<30;j++){
                double angle=double(j)/30.*tau;
                double r=1.+a*sin(2.*angle+phase)+b*cos(3.*angle+4.21*phase)
                    +.061*cos(5.*angle+8.*phase)+.072*(rnd(k,j,264)-.5);
                shapes[k][j]=vec(angle)*r;
            }
        }
        return shapes;
    }();
    auto& shape=nibs[key%53];
    Stroke q;q.p.reserve(30);
    for(int j=0;j<30;j+=px>7.61?1:2)q.L(o+radius*shape[j]);
    paint(q,color);
}
// The edge of a crease is a little rougher than the edge of a blade.
inline Stroke furrow(Stroke path,int seed,double amount){
    int n=int(path.p.size());
    P old=path.p[0];
    double u=6.28*rnd(seed,711),v=6.28*rnd(seed,482);
    for(int i=1;i<n-1;i++){
        P p=path.p[i],d=norm(path.p[i+1]-old);
        double t=double(i)/(n-1);
        double k=.38*sin(v+14.71*t)+.657*sin(u+24.21*t)+.62*(rnd(i,seed,734)-.5);
        path.p[i]+=d.perp()*(amount*sin(t*pi)*k);
        old=p;
    }
    return path;
}
inline void speckle(P o,double rx,double ry,C a,C b,int number,int seed,double sz=.27,double tilt=0.){
    if(!visible(o,max(rx,ry)+sz)||screen(sz)<.10)return;
    Dice d(seed);
    for(int i=0;i<number;i++){
        double t=d.f(-pi,pi),r=sqrt(d.f()),size=d.f(.28,1.3)*sz;
        P pt=o+spin(P{cos(t)*rx,sin(t)*ry}*r,tilt);
        C c=tint(a,b,d.f());
        if(visible(pt,size))fleck(pt,size,c,hash(uint32_t(i+seed)));
    }
}
inline void droplet(P p,double r,double angle=0.,C color=0x77e9f0d8){
    P axis=vec(angle),a=axis.perp()*r;
    P tip=p-axis*1.76*r;
    Stroke h(tip);h.B(p-axis*.57*r+a*1.61,p+axis*1.19*r+a,p+axis*r,7)
        .B(p+axis*1.28*r-a,p-axis*.52*r-a*1.12,tip,7);
    paint(h,0x47666a,0x282529,r*.146);
    line(p-a*.45,p-a*.46-axis*.65*r,color,.19*r);
}
inline void jewel(P p,double r,C c,bool light=true){
    if(!visible(p,r*1.31))return;
    disk(p,r*1.04,goldink,lampblack,.117*r);
    disk(p,r*.892,aureole);
    disk(p,r*.674,c,goldink,.137*r);
    if(light)disk(p+P{-.245,-.261}*r,.211*r,sugar);
}
inline void pearlDot(P p,double r){
    if(!visible(p,1.31*r))return;
    disk(p,r,0xbeaf8f,0x482a1f,.224*r);
    disk(p+P{-.092,-.15}*r,.78*r,pearl);
    if(screen(r)>.91)disk(p-P{.35,.459}*r,.238*r,0x72fffcf0);
}
inline void diskGold(P p,double r){
    disk(p,r,old,0x58321e,.214*r);
    disk(p+P{-.098,-.131}*r,.743*r,aureole);
    if(screen(r)>.86)disk(p+P{-.261,-.36}*r,.278*r,glint);
}
inline void flower(P p,double r,const Inks&m,bool inverse=false,int n=7,double angle=.05){
    if(!visible(p,r*1.115))return;
    C c=inverse?m.bud:m.fruit;
    if(screen(r)<1.2){disk(p,r*.74,c);return;}
    for(int j=0;j<n;j++){
        double a=angle+tau*j/n;
        P e=vec(a);
        ellipse(p+e*(r*.571),r*.419,r*.183,c,m.dark,.067*r,a);
        if(screen(r)>6.4)line(p+e*.337*r,p+e*.693*r,inverse?m.flash:old,.078*r);
    }
    diskGold(p,r*.323);
    if(screen(r)>4.2)disk(p,r*.119,inverse?m.ground:m.dark);
}
inline void bell(P p,double r,double turn,const Inks&m){
    if(!visible(p,2.78*r))return;
    Place b(p,r,turn);
    ellipse({0,.12},.185,.248,0,0x4a2114,.14);
    ellipse({0,.12},.17,.212,0,old,.071);
    ellipse({0,1.68},.159,.212,0x9b4a1e,lampblack,.106);
    Stroke h({-.638,1.411});
    h.Q({-.384,1.26},{-.39,.98}).B({-.403,.207},{.378,.204},{.398,.963})
      .Q({.414,1.239},{.646,1.377}).Q({.062,1.642},{-.638,1.411});
    paint(h,foil,darksepia,.114);
    pen(quadratic({-.493,1.24},{.021,1.361},{.486,1.213}),goldink,.084);
    sharp(quadratic({-.28,1.24},{-.312,.579},{-.118,.523}),glint,.173);
    ellipse({0,1.441},.65,.113,gold,darksepia,.087);
    pen(quadratic({-.34,.811},{0,.911},{.34,.798}),m.dark,.078);
    disk({0,.395},.152,leaf,darksepia,.056);
}
inline void tuft(P p,double l,double turn,const Inks&m,C c=0){
    if(!visible(p,l*1.313))return;
    Place b(p,l,turn);
    if(!c)c=m.ground;
    Stroke h({0,.105});h.Q({.157,.162},{.148,.49}).Q({.16,.821},{.327,.968})
        .Q({.037,1.052},{-.295,.954}).Q({-.148,.684},{-.132,.427}).Q({-.154,.179},{0,.105});
    paint(h,c,lampblack,.028);
    paint({{-.12,.277},{-.169,.689},{-.214,.96},{-.039,.985},{-.034,.313}},tint(c,m.fold,.63));
    for(int i=0;i<6;i++){
        double x=(i-2.5)*.079;
        sharp(quadratic({x*.395,.241},{x*.624,.764},{x*1.12,1.024}),i%2?m.thread:m.dark,.014);
    }
    ellipse({0,.223},.175,.069,gold,darksepia,.027);diskGold({0,.084},.116);
}
}
