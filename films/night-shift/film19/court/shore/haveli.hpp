#pragma once
#include "stone.hpp"
namespace shore::courtArt {
using namespace ford;
struct Dome {
    P base;
    double w,h;
    int mode;
    const Paint&g;
    double radius(double u)const{
       if(mode==2)return (1.-u*.34)*pow(std::max(0.,1.-u*u),.591);
       if(u<.341){
          double f=u/.341;return .849+.151*ease(f);
       }
       double f=(u-.341)/.659;
       return 1.-.54*f*f-.213*f*f*f-.247*pow(f,5.);
    }
    P at(double t,double u,double lip=0.)const{
       // Ribs rise from the drum, full at the shoulder and drawn together
       // under the gold fitting. The section at the base is elliptical.
       double a=radius(u),b=.073+.029*(mode%2);
       return base+P{(1.+lip)*w*.5*a*sin(t),-u*h+cos(t)*a*w*b*(1.-u)};
    }
    void draw()const{
       double size=screen(w);
       if(size<.37||!bounds(base.x-.61*w,base.y-h*1.87,base.x+.61*w,base.y+.33*h))return;
       C light=mode==1?g.plaster:g.roofLight,tile=mode==1?g.light:g.roof,shadow=mode==1?g.base:g.roofDark;
       if(mode==3){light=g.shine;tile=g.fillet;shadow=g.earth;}
       if(size<4.5){
          Place crown(base);
          Stroke q({-.47*w,0});
          q.Q({-.626*w,-h*.697},{0.,-h},6).Q({.626*w,-h*.661},{.47*w,0.},6);
          paint(q,tile,g.ink,.039*w);line({0.,-h*.85},{0.,-h*1.41},g.fillet,.071*w);
          return;
       }
       int ribs=size>24.?14:8,levels=size>24.?14:7;
       auto tone=[&](double a,double u){
           double f=sat(.48-.36*sin(a)+.11*cos(a*2.47)+.09*u);
           double shine=.168*step(.71,.96,f)+.097*step(.66,.98,u);
           double q=.23*step(0.,.31,u)-.123;
           return shade(col3(shadow,tile,light,f,.5),1.+q+shine);
       };
       Stroke dome(at(-pi*.5,0.));
       for(int j=1;j<=levels;j++)dome.L(at(-pi*.5,j/double(levels)));
       for(int j=levels-1;j>=0;j--)dome.L(at(pi*.5,j/double(levels)));
       for(int i=ribs-1;i>=0;i--)dome.L(at(-pi*.5+i*pi/ribs,0.));
       paint(dome,tile,g.ink,w*.018);
       for(int i=0;i<ribs;i++){
          double f0=-pi*.5+i*pi/ribs,f1=f0+pi/ribs;
          P a=at(f0,0),b=at(f1,0);
          C aa=tone(f0,0),bb=tone(f1,0);
          for(int j=1;j<=levels;j++){
             double y=j/double(levels);
             P c=at(f0,y),d=at(f1,y);
             C cc=tone(f0,y),dd=tone(f1,y);
             swatch(a,b,d,c,aa,bb,dd,cc);a=c;b=d;aa=cc;bb=dd;
          }
       }
       if(size>9){
          for(int i=1;i<ribs;i++){
             double f=-pi*.5+i*pi/ribs;
             Stroke rib,gleam;
             for(int j=0;j<=12;j++){
                double u=j/12.;rib.L(at(f,u));gleam.L(at(f+.037,u));
             }
             C stroke=tint(shadow,tile,.344+.273*(i%2));
             {Opacity glaze(.62);taper(rib,stroke,w*.008,w*.002);}
             if(i%2==1){Opacity glaze(.74);taper(gleam,tint(light,g.shine,.27),w*.009,w*.001);}
          }
       }
       if(size>9.){
          Stroke baseLine,curve;
          for(int j=0;j<=19;j++){
             double a=-pi*.5+j*pi/19.;
             baseLine.L(at(a,0.));curve.L(at(a,.078));
          }
          pen(baseLine,g.earth,w*.032);pen(curve,g.plaster,w*.014);
          if(size>27)for(int j=0;j<ribs;j++){
             double a=-pi*.5+(j+.5)*pi/ribs;
             disk(at(a,.144),w*.012,j%2?g.shine:g.plaster);
          }
       }
       P q=base-P{0.,h};
       // The peak of the cap is a little upturned lotus.
       if(size>14.)for(int j=-3;j<=3;j++){
           P t=q+P{.053*w*j,.114*h+.009*h*abs(j)};
           blade(q,t-P{0.,.05*h},t,w*.036,g.fillet,g.ink,.0028*w);
       }
       pinnacle(q+P{0.,.036*h},.382*h,g);
    }
};
inline void pillar(P p,double h,double w,const Paint&g,bool round=true){
    if(!bounds(p.x-w*1.77,p.y-h*1.03,p.x+w*1.77,p.y+h*.041))return;
    Place column(p);
    double q=w*.5;
    if(screen(w)<1.4){line({0,0},{0,-h},g.light,w);return;}
    paint({{-q,0.},{-.81*q,-h},{.82*q,-h},{q,0.}},g.wall,g.earth,.054*w);
    swatch({-.91*q,-h*.096},{.911*q,-h*.096},{.819*q,-h*.944},{-.817*q,-h*.944},
            g.plaster,g.base,g.base,g.light);
    line({-.497*q,-h*.117},{-.451*q,-h*.897},g.plaster,w*.16);
    line({.593*q,-h*.121},{.536*q,-h*.937},g.earth,w*.114);
    plinth({0.,0.},w*1.59,h*.105,g);
    plinth({0.,-.808*h},w*1.31,h*.092,g);
    paint({{-w*1.14,-h},{w*1.14,-h},{w*.76,-h*.943},{w*.352,-h*.821},{-.472*w,-h*.821},{-w*.777,-h*.945}},g.light,g.earth,.064*w);
    if(screen(w)>4.6){
       line({-.68*w,-h*.945},{.74*w,-h*.945},g.earth,.113*w);
       rect(-q,-h*.173,w,h*.026,g.trim);
       if(round)ellipse({0.,-h*.836},w*.812,h*.034,g.plaster,g.ink,.057*w);
    }
}
inline void portico(P p,double w,double h,int bays,const Paint&g,int seed,bool screenWork=false){
    if(!bounds(p.x-.567*w,p.y-h*1.15,p.x+.589*w,p.y+h*.152))return;
    double span=w/bays;
    double pier=span*.126;
    // Behind the sunlit columns the dark courtyard remains almost black.
    rect(p.x-.501*w,p.y-h,w,h,g.base,g.ink,min(w*.007,h*.013));
    rect(p.x-.489*w,p.y-h*.862,w*.953,h*.765,g.earth);
    for(int i=0;i<bays;i++){
       P q=p+P{-w*.5+(i+.5)*span,-.033*h};
       C shadow=tint(g.deep,g.earth,.052+.169*rnd(seed,i,123));
       Stroke opening=arch(q,span*.436,h*.764,screen(span)>.8?1:0);
       paint(opening,shadow,g.ink,span*.023);
       if(screen(span)>3.34){
          P baseCenter=q-P{0.,.029*h};
          P a=baseCenter+P{.359*span,0.},b=baseCenter-P{.414*span,0.};
          paint({a,b,b-P{0.,.083*h},a-P{0.,.207*h}},tint(shadow,g.base,.24));
          line(a,a-P{0.,.591*h},g.earth,.057*span);
          line(b,b-P{0.,.392*h},tint(g.earth,g.base,.359),.029*span);
          if((i+seed)%3==0&&screen(h)>24.){
              P jamb=q+P{.111*span,0.};
              Stroke vault=arch(jamb,span*.198,h*.57,0);
              paint(vault,tint(g.earth,g.deep,.714),tint(g.earth,g.deep,.33),.03*span);
          }
          Stroke v=arch(q,span*.447,h*.778,1);
          pen(v,g.light,span*.039);
          if((i+seed)%4==0){
             P a=q-P{.471*span,h*.51};
             Stroke curtain(a);
             curtain.Q(q+P{-.246*span,-.429*h},q-P{.113*span,0.},5).L(q-P{.448*span,0.});
             paint(curtain,g.trim);
             taper(Stroke(a).Q(q+P{-.203*span,-.316*h},q-P{.258*span,0.}),g.plaster,.022*span,.012*span);
          }
       }
    }
    for(int i=0;i<=bays;i++){
       P o={p.x-.5*w+i*span,p.y};
       pillar(o,.898*h,pier,g);
    }
    if(screenWork)jaali(p,1.028*w,.214*h,g,bays*5);
    plinth(p+P{0.,.062*h},w*1.037,.114*h,g);
    eave(p-P{0.,.898*h},1.128*w,h*.129,g,bays*3);
}
inline void bangla(P p,double w,double h,const Paint&g){
    if(!bounds(p.x-w*.78,p.y-h*1.37,p.x+w*.745,p.y+h*.43))return;
    Place eaves(p,w);
    double q=h/w;
    Stroke roof({-.561,0});
    roof.B({-.367,-q*.9},{-.246,-q*.786},{0,-q},9)
       .B({.246,-q*.786},{.367,-q*.91},{.561,0},9).Q({0.,-.158*q},{-.561,0},9);
    paint(roof,g.roof,g.ink,.011);
    Stroke ridge({-.561,-.006});
    ridge.B({-.366,-q*.91},{-.246,-q*.816},{0.,-q},9).B({.246,-q*.816},{.37,-q*.923},{.561,-.006},9);
    pen(ridge,g.fillet,.019);
    for(int k=0;k<15;k++){
       double u=k/14.,x=(u-.5)*.988;
       double f=.997-pow(abs(2.*u-1.),1.638);
       P a={x*.941,-q*(.107+.737*f)};
       P b={x,-q*(.04+.077*f)};
       pen(Stroke(a).Q(mix(a,b,.7)+P{.021*x,0.},b,5),k%3?g.roofDark:g.roofLight,.0069);
    }
    for(int i:{-1,1})pinnacle({i*.414,-.427*q},q*.28,g);
    pinnacle({0.,-q*.945},q*.46,g);
}
// Open-sided pavilions. The walls behind remain visible between the columns.
// A dark second row is painted a little higher under the canopy.
inline void openHall(P p,double w,double h,int bays,const Paint& g,int seed){
    if(!bounds(p.x-.66*w,p.y-h*1.117,p.x+.66*w,p.y+.3*h))return;
    double span=w/bays;
    double column=.134*span;
    double r=.5*w;
    Paint shade=g.mist(.38,g.deep);
    P roof=p-P{0.,h*.877};
    paint({p-P{r,0},p+P{r,0},p+P{r*.89,-h*.123},p-P{r*.89,h*.123}},g.light,g.ink,h*.014);
    paint({roof-P{r,0},roof+P{r,0},roof+P{r*.849,h*.188},roof+P{-.887*r,h*.188}},g.earth,g.ink,h*.016);
    for(int i=0;i<=bays;i++){
       P q=p+P{mix(-.823*r,.893*r,i/double(bays)),-.09*h};
       if(i==0||i==bays||bays>2) pillar(q,h*.689,column*.861,shade);
    }
    for(int i=0;i<bays;i++){
       double x=-r+(i+.5)*span;
       P q=p+P{x,-.017*h};
       double height=.762*h,ap=span*.439;
       auto rim=arch(q,ap,height,1);
       rim.L(q+P{.515*span,.014*h}).L(q+P{.515*span,-.896*h})
          .L(q+P{-.515*span,-.896*h}).L(q-P{.515*span,0.});
       paint(rim,g.wall,g.earth,.014*span);
       pen(arch(q,ap,height,1),g.light,.038*span);
       if(screen(span)>9.4&&i!=bays/2&&(i+seed)%3==1){
          // A fold of silk tied off at the side of a column.
          P a=q+P{-.403*span,-.637*h};
          Stroke fabric(a);
          fabric.B(q+P{-.054*span,-.452*h},q+P{-.28*span,-.371*h},q+P{-.319*span,-.301*h},7)
                .L(q+P{-.241*span,-.046*h}).L(q+P{-.406*span,-.049*h});
          paint(fabric,g.silk,g.ink,.013*span);
          ribbon(a,q+P{-.251*span,-.527*h},q+P{-.359*span,-.233*h},q+P{-.297*span,-.138*h},g.silkLit,.053*span);
          line(q+P{-.439*span,-.307*h},q+P{-.273*span,-.307*h},g.shine,.03*span);
       }
    }
    for(int i=0;i<=bays;i++)pillar({p.x-r+span*i,p.y},.893*h,column,g);
    if(seed%4!=1)jaali(p,w*1.013,h*.179,g,bays*4);
    plinth(p+P{0.,h*.086},w*1.086,h*.157,g);
    eave(roof,w*1.203,h*.151,g,bays*3+1);
}
inline void pavilion(P p,double w,double h,int id,const Paint&g,int mode=1,int bays=2,bool flag=false){
   if(!bounds(p.x-.83*w,p.y-h*2.32-w*.48,p.x+1.68*w,p.y+h*.29))return;
   double cap=w*(bays>2?.39:.52);
   openHall(p,w,h,bays,g,id);
   if(mode==4){
      rect(p.x-w*.48,p.y-h*1.157,w*.96,h*.192,g.base,g.earth,h*.021);
      plinth(p-P{0.,h*.99},w*1.01,h*.109,g);
      bangla(p-P{0.,h*1.039},w*1.14,cap*.923,g);
   }else{
      plinth(p-P{0.,h*.96},w*.923,h*.141,g);
      Dome{p-P{0.,h*1.099},w*.994,cap,mode,g}.draw();
   }
   if(flag){
      double y=h*1.071+cap*(mode==4?1.07:1.204);
      pennon(p-P{0.,y},w*.676,w*.836,id,g);
   }
}
inline void oriel(P p,double w,double h,const Paint&g,int seed,bool domed=false){
    if(!bounds(p.x-.84*w,p.y-h-w,p.x+.84*w,p.y+h*.59))return;
    double s=screen(w);
    if(s<3.6){onyx(p,w,h,g,seed);return;}
    Stroke bracket(p-P{w*.54,0.});
    bracket.L(p+P{-.212*w,h*.19}).L(p+P{0.,h*.281}).L(p+P{.212*w,h*.19}).L(p+P{.541*w,0.});
    paint(bracket,g.base,g.ink,w*.018);
    for(int k:{-1,0,1}){
       P a=p+P{k*w*.16,h*.199};
       line(a,p+P{k*w*.364,h*.02},g.light,.071*w);
    }
    plinth(p+P{0.,.02*h},1.152*w,h*.132,g);
    portico(p-P{0.,h*.07},w,h*.773,seed%2==0?2:1,g,seed,true);
    if(domed)bangla(p-P{0.,h*.865},w*1.02,h*.389,g);
}
inline void wall(P p,double w,double h,int id,const Paint&g,bool facing=false){
    if(!bounds(p.x-w*.76,p.y-h*1.13,p.x+w*.76,p.y+h*.24))return;
    double r=w*.5;
    P a=p-P{r,0},b=p+P{r,0},c=b-P{0.,h},d=a-P{0.,h};
    C shade=tint(g.wall,g.earth,.441);
    C light=tint(g.wall,g.light,.23);
    C north=facing?tint(g.light,g.wall,.42):tint(g.wall,g.base,.31);
    swatch(a,b,c,d,facing?north:g.base,tint(shade,g.earth,.19),north,light);
    double xx=min(w,h);
    line(a,d,g.ink,xx*.009);
    line(c,b,g.ink,xx*.015);
    line(d,c,g.earth,xx*.013);
    line(a,b,g.ink,xx*.013);
    if(screen(w)<7.)return;
    Dice D(id*613+1993);
    if(screen(w)>26.){
       Opacity dust(.289);
       for(int i=0;i<24;i++){
          double u=D.f(.02,.936),v=D.f(.01,.98);
          P y=p+P{-r+w*u,-h*v};
          C c=D.p(.6)?g.earth:g.plaster;
          double span=min((1.-u)*w,D.f(.014,.136)*w);
          blade(y,y+P{span*.63,.003*h},y+P{span,.0},D.f(.001,.012)*xx,c);
       }
       for(int i=0;i<9;i++){
          P m=mix(a,b,D.f(.03,.962));
          blade(m-P{0.,h*.041},m-P{xx*.001,h*.061},m-P{xx*.01,h*D.f(.091,.316)},xx*.017,g.base);
       }
    }
    line(a+P{w*.016,-h*.019},d+P{w*.016,h*.066},g.light,xx*.018);
    line(b-P{.03*w,0.},c-P{.03*w,0.},g.earth,xx*.026);
}
inline void corner(P p,double w,double h,double d,double tilt,int seed,const Paint&g){
   if(!bounds(p.x-w*.54,p.y-h-abs(tilt)*d-16,p.x+w*.58+d,p.y+12.))return;
   double r=.5*w;
   P edge={d,-d*tilt};
   P a=p+P{r,0},b=a+edge,c=b-P{0.,h},e=a-P{0.,h};
   paint({a,b,c,e},g.earth,g.ink,h*.012);
   if(d>0){
      P x=p+P{-r,-h},y=p+P{r,-h};
      paint({x,y,y+edge,x+edge},g.light,g.ink,.008*h);
      line(y+edge,x+edge,g.plaster,.018*h);
      paint({mix(a,b,.691),mix(a,b,.843),mix(e,c,.843),mix(e,c,.691)},g.base);
      line(mix(a,b,.911),mix(e,c,.911),g.ink,min(.011*h,.042*d));
      if(screen(d)>7){
         for(int j=0;j<4;j++){
            P l=mix(mix(a,b,.134),mix(e,c,.134),.14+j*.21);
            P r=l+edge*.74;
            line(l,r,tint(g.earth,g.base,.54),h*.017);
         }
      }
   }
   wall(p,w,h,seed,g);
}
}
