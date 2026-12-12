#pragma once
#include "gates.hpp"
#include "riverside.hpp"
namespace shore::courtArt {
using namespace ford;
// An island of weathered quartzite. Each fissure goes right round its
// spur. The pale upturned planes are cut again with a fine, rusty nib.
struct StoneLight {
   C seam,shadow,deep,plain,light,sun,moss;
   StoneLight dim(double u)const{
       auto f=[&](C c){return tint(c,0xbcbd94,u);};
       return {f(seam),f(shadow),f(deep),f(plain),f(light),f(sun),f(moss)};
   }
};
constexpr StoneLight ochres{0x563531,0x764330,0x984e38,0xb87743,0xd59e52,0xf1c77a,0x656533};
constexpr StoneLight clay{0x513338,0x6f4238,0x995340,0xbe7f52,0xe49e65,0xebc180,0x628143};
inline void rockFace(P p,double w,double h,int id,const StoneLight&g,double aspect=0.){
   if(!bounds(p.x-w*.74,p.y-h*1.21,p.x+w*.74,p.y+.31*h))return;
   Place place(p,P{w,0},P{aspect*w,h});
   double size=screen(1.);
   Dice D(id*53+763);
   double l=D.f(-.491,-.367),x=D.f(-.36,-.23),y=D.f(-.14,.27);
   P foot={-.537,.035},s={l,-.286},plinth={l-.052,-.346},break1={x,-.374},
      corner={x-D.f(-.02,.104),-.711},edge={x+.047,D.f(-.94,-.78)},point={y,-D.f(.838,1.094)},
      r={D.f(.28,.431),-.739},b={.411,-.44},c={.536,-.253},d={.439,.023};
   P seam={D.f(-.09,.115),-.658},knee={D.f(-.21,.067),-.395},toe={-.138,.066};
   C grain=tint(g.deep,g.plain,D.f(.19,.87));
   Stroke shield({foot,s,plinth,break1,corner,edge,point,r,b,c,d,toe});
   paint(shield,grain,g.seam,.009);
   swatch(foot,plinth,break1,toe,g.shadow,g.light,g.plain,g.deep);
   paint({break1,corner,edge,point,seam,knee},g.light);
   swatch(point,seam,knee,r,g.plain,g.deep,g.deep,g.shadow);
   paint({point,r,b,seam},g.shadow);
   paint({seam,b,c,{.247,-.181},{.16,-.263},knee},g.deep);
   paint({knee,{.16,-.263},{.248,-.179},d,toe},g.plain);
   paint({knee,{.048,-.174},toe,foot,break1},grain);
   paint({corner,edge,point,seam,{seam.x-.078,seam.y-.089}},g.sun);
   paint({edge,{edge.x+.046,edge.y+.068},seam,point},tint(g.sun,g.light,.43));
   paint({c,d,toe,{.193,-.166}},g.shadow);
   paint({c,{.301,-.17},{.267,-.39}},g.plain);
   paint({plinth,s,foot,break1},g.light);
   if(size<5.2)return;
   {
       Clip limit(shield);
       for(int i=0;i<13;i++){
          P a={D.f(-.52,.286),D.f(-1.037,-.063)};
          P b=a+P{D.f(.073,.429),D.f(-.096,.084)};
          P mid=mix(a,b,.5)+P{.013,D.f(-.052,.043)};
          Opacity o(D.f(.17,.48));
          blade(a,mid,b,D.f(.007,.044),D.p(.48)?g.shadow:g.sun);
       }
       for(int j=0;j<5;j++){
          P a={D.f(-.473,.48),D.f(-.996,-.451)};
          P b=a+P{D.f(-.072,.051),D.f(.241,.838)};
          P u=mix(a,b,.413)+P{D.f(-.081,.062),D.f(-.06,.08)};
          Stroke f(a);f.L(u).L(u+P{-.047,.036}).L(b);
          {Opacity area(.321);paint(f,g.shadow);}
          taper(f,tint(g.seam,grain,.468),.0081,.0031);
       }
       if(size>27.){
          for(int i=0;i<49;i++){
              P a={D.f(-.53,.477),D.f(-1.131,.041)};
              double width=D.f(.003,.021),len=D.f(.016,.136);
              P b=a+P{len,D.f(-.027,.017)};
              Opacity scratch(D.f(.26,.66));
              blade(a,mix(a,b,.47)+P{.017,.011},b,width,D.p(.6)?g.deep:g.sun);
          }
       }
   }
   taper(Stroke({foot,s,plinth,break1,corner,edge,point}),g.seam,.012,.006);
   taper(Stroke({foot+P{.021,-.017},break1+P{.011,-.004},corner+P{.016,.013},edge,point}),g.sun,.006,.021);
   taper(Stroke({point,seam,knee,toe}),g.seam,.012,.0023);
   if(size>12.)taper(Stroke({edge+P{.023,.026},seam-P{.021,.018},knee+P{-.016,.031},foot}),g.light,.012,.0063);
}
inline void boulder(P p,double h,int id,const StoneLight&g,const woods::Grove&trees){
   if(!visible(p,h*1.76))return;
   Dice D(id*937+86);
   Place ledge(p,h);
   rockFace({.091,-.121},1.475,1.16,id+13,g,D.f(-.191,.121));
   rockFace({-.487,-.062},.694,.761,id+63,g,D.f(-.097,.071));
   rockFace({.363,.017},.819,.617,id+12,g,D.f(-.177,.14));
   if(screen(1.)>9.){
       for(int i=0;i<5;i++){
           P p={D.f(-.966,.876),D.f(-.113,.087)};
           banks::rock(p,D.f(.067,.257),D.f(.346,.99),id*73+i,g.plain,g.shadow,g.light);
       }
       if(D.p(.71))woods::crown({D.f(-.436,.29),-.691},.183,.119,id,trees,.375,.519);
   }
}
inline void cliff(P o,double w,double h,int id,const StoneLight&g,const woods::Grove&green){
    if(!bounds(o.x-w*1.28,o.y-h*1.34,o.x+w*1.28,o.y+h*.44))return;
    Place local(o);
    double s=screen(w);
    std::array<P,19> face={
        P{-1.01,.06},P{-.927,-.277},P{-.763,-.381},P{-.738,-.582},P{-.61,-.597},P{-.6,-.817},
        P{-.43,-.914},P{-.331,-.949},P{-.242,-1.06},P{.113,-1.082},P{.321,-1.023},
        P{.499,-.842},P{.579,-.813},P{.641,-.593},P{.797,-.455},P{.822,-.31},P{.923,-.171},P{1.,-.062},P{1.05,.113}
    };
    auto up=[&](int i){return P{w*face[i].x,h*face[i].y};};
    auto base=[&](int i){return P{w*(face[i].x-.096*sin(i*.31)),h*(.134+.034*cos(id*.75+i*.44))};};
    Stroke outline;
    for(int i=0;i<19;i++)outline.L(up(i));
    for(int i=18;i>=0;i--)outline.L(base(i));
    paint(outline,g.plain,g.deep,2.);
    for(int i=1;i<19;i++){
        double f=.28+.48*rnd(id,i);
        C l=tint(g.light,g.plain,f),b=tint(g.shadow,g.deep,f);
        swatch(base(i-1),base(i),up(i),up(i-1),b,g.deep,l,g.light);
    }
    {
       Clip cut(outline);
       Dice D(id*91+307);
       for(int i=0;i<145;i++){
          P a={D.f(-w,w),D.f(-1.21*h,.19*h)};
          P b=a+P{D.f(.014,.374)*w,D.f(-.041,.053)*h};
          Opacity faint(D.f(.127,.523));
          blade(a,mix(a,b,D.f(.14,.81))-P{.031*w,.02*h},b,h*D.f(.002,.046),D.p(.51)?g.sun:g.shadow);
       }
    }
    // Alternating knuckles and little pockets of soil under the walls.
    for(int i=1;i<18;i++){
       P a=up(i),b=base(i);
       int n=1+max(0,int((b.y-a.y)/(h*.34)));
       for(int j=0;j<n;j++){
           Dice D(1395*i+j+id*173);
           double depth=j/double(n);
           P c=mix(a,b,depth+.247);
           c+=P{D.f(-.068,.067)*w,D.f(-.029,.103)*h};
           double width=D.f(.094,.233)*w;
           double rise=D.f(.316,.519)*h*min(1.,.281+abs(face[i].y));
           if(!visible(c,width+rise))continue;
           rockFace(c,width,rise,id*17+53*i+j,g,D.f(-.33,.21));
           if(D.p(.54)){
               double scale=D.f(.107,.417)*rise;
               banks::shrub(c+P{width*D.f(-.42,.48),-rise*.04},scale,id*33+i+j,green);
           }
       }
    }
    if(s>40.){
       for(int i=0;i<24;i++){
          P p=base(i*18/24)+P{w*(rnd(id,i,5)-.37)*.15,h*.019*sin(i*.854)};
          double size=(.034+.11*rnd(id,i,62))*h;
          boulder(p,size,id*32+i,g,green);
       }
    }
}
}
