#pragma once
#include "grove.hpp"

namespace shore::courtArt {
using namespace ford;
// Rose sandstone in shadow goes a little violet. Whitewashed summer rooms
// are set above it. The coloured tile and the pennon tell us whose gate.
struct Paint {
   C ink,deep,earth,base,wall,light,plaster,trim,roofDark,roof,roofLight,silk,silkLit,fillet,shine;
   int side;
   Paint mist(double a,C c=0xd7cc9e)const{
      auto veil=[&](C p){return tint(p,c,sat(a));};
      return {veil(ink),veil(deep),veil(earth),veil(base),veil(wall),veil(light),veil(plaster),
              veil(trim),veil(roofDark),veil(roof),veil(roofLight),veil(silk),veil(silkLit),veil(fillet),veil(shine),side};
   }
   Paint milk(double f)const{
       auto coat=*this;
       coat.earth=tint(earth,0x916c56,f);coat.base=tint(base,0xc99572,f);
       coat.wall=tint(wall,0xf1cea2,f);coat.light=tint(light,0xf9e4af,f);coat.plaster=tint(plaster,0xffefcd,f);
       coat.deep=tint(deep,0x48353c,.66*f);
       return coat;
   }
};
constexpr Paint jasper{0x592c27,0x3d2626,0x8c4631,0xb05b37,0xe19258,0xf4bd80,0xffe2a4,
   0xc33e2b,0x7f331f,0xd56831,0xf4b855,0xa72323,0xe65024,0xb9d59839,0xdaf8d468,RED};
constexpr Paint lapisTile{0x4c3027,0x32252d,0x894b3a,0xaf6749,0xd59060,0xf0b275,0xf7d99c,
   0x285675,0x1c3e54,0x35757a,0x9fc3ab,0x1b4282,0x3893aa,0xb8cb8b36,0xc5f9d876,BLUE};
inline const Paint& kiln(int side){return side==RED?jasper:lapisTile;}
inline double portrait(const View&v){return step(.219,.111,v.pitch)*step(2040.,373.,v.span);}
inline Paint fired(const View&v,int side,double depth,double white=0.,double more=0.){
    double air=.021+.276*step(2140.,11950.,depth)+.56*portrait(v)*step(1020.,3370.,depth);
    return kiln(side).milk(white).mist(min(.79,air+more),tint(0xd9d1ab,0xc4d5b0,.22*step(3950.,9000.,depth)));
}
// The trefoil and the solar flower are the courts' own two painted devices.
inline void seal(P p,double radius,const Paint&g,C color,bool dark=false){
    if(!visible(p,radius))return;
    Place badge(p,radius);
    C glint=dark?g.wall:g.shine;
    double px=screen(1.);
    if(px<1.67){disk({},.71,glint);return;}
    disk({},1.,color,g.ink,.067);
    arc({},{.892,0},{0,.892},0,tau,glint,.047,18);
    int n=g.side==RED?10:3;
    for(int i=0;i<n;i++){
       Place turn({},1.,i*tau/n+pi/7);
       if(g.side==RED)blade({0,-.126},{.06,-.407},{0,-.788},.211,glint);
       else {
            Stroke loop({.015,-.13});
            loop.B({-.577,-.34},{-.279,-.947},{.141,-.771},5)
             .Q({.587,-.548},{.015,-.13},6);
            paint(loop,g.roof,glint,.054);
            blade({.016,-.226},{-.087,-.41},{.002,-.69},.117,glint);
       }
    }
    disk({},.194,g.trim,glint,.058);
    if(px>5.4)disk({-.042,-.019},.096,glint);
}
inline void pennon(P foot,double h,double reach,int seed,const Paint&g,bool split=true){
    if(!bounds(foot.x-h*.09,foot.y-h*1.17,foot.x+reach*1.45,foot.y+h*.04))return;
    Place station(foot,h);
    double depth=.201+.16*rnd(seed,77),w=reach/h;
    line({0,.015},{0,-1.036},g.ink,.029);
    line({-.007,-.008},{-.007,-1.03},g.fillet,.014);
    double t=timeL;
    double ph=seed*1.47;
    auto fly=[&](double u,double v){
        double a=.058*sin(6.92*u-2.17*t+ph)+.034*cos(13.76*u-3.78*t+1.13*ph);
        double shift=.11*sin(1.41*t+.95*ph);
        double b=1.-.42*u;
        double l=split?1.-.233*sq(sin(pi*v))*u*u:1.;
        double x=w*(u*l+.037*sin(t*2.17-9.34*u+ph)*u);
        double y=-.954+u*(a+shift+.043)+depth*v*b;
        return P{x,y};
    };
    Stroke edge;
    for(int i=0;i<=22;i++)edge.L(fly(i/22.,0.));
    for(int i=1;i<9;i++)edge.L(fly(1.,i/9.));
    for(int i=22;i>=0;i--)edge.L(fly(i/22.,1.));
    paint(edge,g.silk,g.ink,.008);
    for(int j=1;j<=19;j++){
       double a=(j-1)/19.,b=j/19.;
       C fill=tint(g.silk,g.silkLit,.359+.293*cos(10.1*(a+b)*.5-2.9*t+ph));
       paint({fly(a,.056),fly(b,.056),fly(b,.925),fly(a,.925)},fill);
    }
    for(double v:{.072,.91}){
       Stroke hem;
       for(int j=0;j<=16;j++)hem.L(fly(j/16.,v));pen(hem,g.shine,.014);
    }
    if(screen(h*.002)>.1)seal(fly(.271,.476),depth*.281,g,g.silk);
    disk({0.,-1.017},.036,g.fillet,g.ink,.009);
    blade({0,-1.014},{-.002,-1.09},{0,-1.13},.061,g.shine,g.ink,.009);
}
// Scallops have their own points of inflection. The moulded edge follows
// the true opening all the way back down to the plinth.
inline Stroke arch(P p,double radius,double h,int degree=1){
    double lift=min(radius*1.131,h*.719);
    double y=p.y-h+lift;
    auto at=[&](double x,double v){return P{p.x+radius*x,y-lift*v};};
    Stroke a({p.x-radius,p.y});
    a.L(at(-1.,0));
    if(!degree){
       a.B(at(-1.,.577),at(-.564,.794),at(0,1),7)
        .B(at(.564,.794),at(1.,.577),at(1.,0),7);
    }else{
       int n=degree==1?4:6;
       a.Q(at(-1.025,.211),at(-.834,.295),n)
        .Q(at(-.928,.494),at(-.647,.583),n)
        .Q(at(-.714,.753),at(-.39,.798),n)
        .Q(at(-.397,.909),at(-.166,.905),n)
        .Q(at(-.106,.964),at(0.,1.),n)
        .Q(at(.106,.964),at(.166,.905),n)
        .Q(at(.397,.909),at(.39,.798),n)
        .Q(at(.714,.753),at(.647,.583),n)
        .Q(at(.928,.494),at(.834,.295),n)
        .Q(at(1.025,.211),at(1.,0),n);
    }
    a.L({p.x+radius,p.y});
    return a;
}
inline void onyx(P p,double width,double h,const Paint&g,int variant=0,C inside=0){
    if(!bounds(p.x-width*.77,p.y-h*1.31,p.x+width*.77,p.y+h*.09))return;
    double size=screen(width),r=width*.5;
    C dark=inside?inside:g.deep;
    C fill=variant%4==2?tint(dark,g.roofDark,.46):dark;
    if(size<2.1){rect(p.x-r,p.y-h,width,h,fill);return;}
    int mode=size>9.27;
    auto slit=arch(p,r,h,mode);
    if(variant%2==0&&size>6.1)pen(arch(p,r*1.183,h+.129*width,mode),g.plaster,width*.067);
    paint(slit,fill,g.ink,width*.036);
    if(size<3.7)return;
    // A narrow sunlit jamb on the right-hand reveal.
    paint({p+P{r,-.68*h},p+P{r,0},p+P{.746*r,0},p+P{.779*r,-.49*h}},g.earth);
    line({p.x+r*.883,p.y-h*.474},{p.x+r*.883,p.y},g.wall,.027*width);
    if(variant%4==1)rect(p.x-r,p.y-h*.18,width,h*.18,g.trim,g.ink,width*.016);
    if(variant%5==1&&size>6.3){
        // A small square of folded silk over the grille.
        rect(p.x-r*.7,p.y-h*.33,r*1.14,h*.41,g.silk);
        line({p.x-r*.677,p.y-h*.053},{p.x+r*.397,p.y-h*.053},g.fillet,.038*width);
        line({p.x-r*.481,p.y-h*.33},{p.x-r*.438,p.y-h*.029},g.silkLit,.067*width);
    }
    if(size>11.5){
        P left=p+P{-r,-h*.061},right=p+P{r,-h*.061};
        line(left,right,g.base,width*.059);
        line(left-P{0,.023*h},right-P{0,.023*h},g.light,width*.028);
        if(variant%3==0){
            for(int k=0;k<5;k++){
                double x=p.x-r*(.76-.38*k);
                line({x,p.y-.089*h},{x,p.y-.517*h},tint(g.earth,g.light,.49),width*.027);
            }
        }
    }
}
inline void jaali(P p,double w,double h,const Paint&g,int columns,bool silk=false){
    if(!bounds(p.x-.538*w,p.y-h*1.1,p.x+.54*w,p.y+.03*h))return;
    Place frame(p);
    double x=-w*.5;
    rect(x,-h,w,h,g.earth,g.ink,h*.072);
    double d=w/columns;
    if(screen(d)>1.13){
       for(int j=0;j<columns;j++){
           double k=x+d*j;
           paint({{k+.06*d,-.48*h},{k+.479*d,-.92*h},{k+.91*d,-.49*h},{k+.49*d,-.12*h}},silk?g.silk:g.deep);
           line({k,-h},{k+d,0.},g.light,.061*h);
           line({k,0.},{k+d,-h},g.wall,.041*h);
           if(screen(d)>5.1)disk({k+d*.481,-.54*h},.139*min(h,d),g.wall);
       }
    }
    line({x,-h},{x+w,-h},g.plaster,.123*h);
    line({x,.01*h},{x+w,.01*h},g.base,.108*h);
}
inline void plinth(P p,double w,double h,const Paint&g){
    Place cornice(p);
    double x=w*.5;
    rect(-x,-h,w,h,g.earth,g.ink,.054*h);
    rect(-x*.98,-.86*h,.98*w,.44*h,g.wall);
    rect(-x*.985,-.29*h,.985*w,.106*h,g.base);
    line({-x,-.91*h},{x,-.91*h},g.plaster,.139*h);
    line({-x,-.476*h},{x,-.476*h},g.light,.079*h);
    line({-x,-.12*h},{x,-.12*h},g.ink,.064*h);
}
inline void eave(P p,double w,double h,const Paint&g,int n=0){
    if(!bounds(p.x-w*.673,p.y-h*2.,p.x+w*.673,p.y+h*2.))return;
    Place roof(p);
    double r=.5*w;
    if(n>=3&&screen(w/n)>2.3){
       for(int i=0;i<n;i++){
          double x=mix(-r*.927,r*.927,(i+.241)/(n-.51));
          paint({{x-h*.168,-h*.22},{x+h*.169,-h*.22},{x+h*.111,h*.43},
                 {x+.016*h,h*.721},{x-h*.116,h*.468}},g.wall,g.ink,min(h*.036,w*.001));
       }
    }
    paint({{-r,-.43*h},{r,-.43*h},{r*.941,h*.124},{-r*.947,h*.124}},g.deep,g.ink,.051*h);
    paint({{-r,-.41*h},{-.902*r,-h},{.89*r,-h},{r,-.41*h}},g.light,g.earth,.043*h);
    paint({{-.84*r,-.947*h},{.924*r,-.823*h},{r,-.423*h},{-.936*r,-.427*h}},tint(g.wall,g.light,.43));
    line({-r,-.376*h},{r,-.376*h},g.plaster,.167*h);
    line({-r*.971,-.136*h},{r*.968,-.136*h},g.base,.091*h);
}
inline void merlon(P p,double r,double h,const Paint&g,int variant){
    Place point(p,r);
    double b=h/r;
    if(screen(1.)<1.65){rect(-.797,-.79*b,1.594,.79*b,g.wall);return;}
    Stroke a({-.83,0});
    a.L({-.81,-b*.57});
    if(variant%2)a.Q({-.811,-b*.923},{-.441,-b*.826},4).L({-.012,-b}).L({.377,-b*.835}).Q({.813,-b*.973},{.813,-b*.612},4);
    else a.L({-.47,-b*.891}).L({0.,-b}).L({.511,-b*.893}).L({.81,-b*.573});
    a.L({.81,0.});
    paint(a,g.wall,g.ink,.049);
    line({-.67,-.19*b},{-.674,-.59*b},g.light,.124);
    if(screen(1.)>3.)line({.036,-.278*b},{.036,-.647*b},g.earth,.186);
}
inline void battlement(P p,double width,double h,int count,const Paint&g,bool raised=true){
   if(!bounds(p.x-width*.54,p.y-h*1.17,p.x+width*.54,p.y+h*.37))return;
   double r=width*.5/count;
   rect(p.x-width*.5,p.y-h*.17,width,h*.31,g.base,g.ink,h*.049);
   for(int j=0;j<count;j++)merlon({p.x+(-count+1+2*j)*r,p.y-.132*h},r,h*.893,g,raised);
   line(p-P{.501*width,.12*h},p+P{.501*width,-.12*h},g.light,h*.093);
   line(p-P{.501*width,-.071*h},p+P{.501*width,.071*h},g.earth,h*.084);
}
inline void pinnacle(P p,double h,const Paint&g){
    if(!visible(p-P{0,h*.5},h*.73))return;
    Place shaft(p,h);
    double px=screen(1.);
    line({0,-.05},{0.,-.921},g.ink,.06);
    line({-.012,-.086},{-.02,-.896},g.shine,.038);
    for(int j=0;j<3;j++){
       P b={0.,-.123-.17*j};
       double w=.281-.046*j;
       ellipse(b,w,w*.36,g.fillet,g.ink,.017);
       line(b-P{.66*w,.009},b+P{.69*w,-.013},g.shine,.32*w);
    }
    ellipse({0.,-.602},.129,.115,g.fillet,g.ink,.017);
    blade({0.,-.633},{-.028,-.813},{0.,-1.114},.156,g.fillet,g.ink,.014);
    if(px>4){disk({-.049,-.669},.021,g.shine);line({-.024,-.79},{-.013,-.973},g.shine,.021);}
}
}
