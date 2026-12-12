#pragma once
#include "grove.hpp"
namespace shore::golden {
using namespace ford;
using woods::Grove;
constexpr Grove laburnum{0x272827,0x8c5b37,0x113932,0x1c5337,0x477636,0x87a63b,0xdccd61,0};
constexpr Grove greenShade{0x202827,0x61492d,0x123535,0x174334,0x2e5b32,0x648c39,0xb7b853,0};
constexpr Grove lime{0x313126,0xa26838,0x21432b,0x40642f,0x738e32,0xaeb532,0xe0ca51,0};
constexpr C orange=0xd9741e,topaz=0xf4bd2b,citrine=0xffe477;
inline void leaflet(P seat,P tip,double half,int id,const Grove&g,double light){
   P across=tip-seat;
   if(!visible(mix(seat,tip,.5),across.len()*.67))return;
   P side=across.unit().perp()*half;
   Place leaf(seat,across,side);
   double angle=cos(4.87*id);
   C skin=col3(g.shade,g.green,g.sun,sat(light),.61);
   C pale=tint(skin,g.light,.14+.19*light);
   C under=tint(skin,g.deep,.37);
   C rim=tint(g.line,g.deep,.41);
   double size=screen(1.);
   if(size<1.67){paint({{0,0},{.46,-1.13},{1.,0},{.52,.816}},skin);return;}
   double bow=.21*angle;
   P shoulder={.627,-1.016+bow};
   P point={1.,.091*angle};
   Stroke q;
   q.L({0.,0.}).B({.094,-.779},{.354,-1.25+bow},shoulder,4)
      .Q({.912,-.813+bow},point,4).B({.752,.886+bow},{.548,1.131+bow},{.237,.719},5)
      .Q({.109,.546},{0.,0.},4);
   paint(q,under,size>6.?rim:0,.036);
   Stroke middle({0,0});
   middle.B({.094,-.779},{.354,-1.25+bow},shoulder,5)
      .Q({.912,-.813+bow},point,5).Q({.48,bow-.081},{0.,0.},5);
   paint(middle,skin);
   if(size>4.1){
      taper(Stroke({0.,0.}).Q({.48,bow-.081},point,7),pale,.094,.008);
      taper(Stroke({.047,-.217}).Q({.287,-1.1+bow},shoulder,7),tint(skin,pale,.63),.033,.006);
      if(size>9.)for(int i=0;i<5;i++){
         double f=.16+.128*i;
         P n=quad({0.,0.},{.48,bow-.081},point,f);
         for(int s:{-1,1}){
           double w=s*sqrt(1.-sq((f-.433)*1.75));
           P t=n+P{.176-.026*i,w*(.85-.029*i)};
           taper(Stroke(n).Q(n+P{.089,w*.179},t,4),tint(skin,s==-1?pale:g.sun,.54),.031,.003);
         }
      }
   }
}
// A single compound leaf. The uppermost leaflet catches the gold from
// its neighbour. The lower pairs turn so far they show their underside.
inline void spray(P seat,double length,double angle,int id,const Grove&g,double light=.625){
   if(!visible(seat,length*1.63))return;
   Dice d(uint32_t(id)*59u+71u);
   double gust=woods::breath(timeL*.884,id*.913);
   Place frond(seat,length,angle+gust*.067);
   P c={.427,d.f(-.269,.043)},tip={1.,d.f(.05,.303)+.081*gust};
   auto at=[&](double u){return quad(P{},c,tip,u);};
   taper(Stroke({0.,0.}).Q(c,tip,9),tint(g.sun,g.bark,.36),.022,.005);
   int n=3+d.pick(2);
   for(int i=0;i<n;i++){
       for(int s:{-1,1}){
          double u=.119+(.756*i)/n+d.f(-.04,.04);
          P o=at(u),axis=(at(u+.11)-o).unit();
          double sway=woods::breath(timeL*1.123,1.222*i+2.19*s+.61*id);
          double a=s*(.412+.687*(1.-u)+d.f(-.263,.173)+.139*sway);
          double r=d.f(.294,.462)*(.896+.178*sin(pi*u));
          P stem=spin(axis,a)*r;
          line(o,o+stem*.16,tint(g.bark,g.light,.346),.009);
          double sun=sat(light+d.f(-.169,.186)+.093*stem.x-.2*stem.y);
          leaflet(o+stem*.141,o+stem,r*d.f(.131,.214),id+i*73+s,g,sun);
       }
   }
   P stem=(tip-at(.873)).unit();
   leaflet(at(.878),tip+stem*d.f(.186,.292),.064,id,g,light+.051);
}
// The long lower stamens, the red recurved tips and the little veins
// around the throat have separate marks on the large blossoms.
inline void floret(P o,double radius,double angle,double opening,int id,double light){
   if(!visible(o,radius*1.36))return;
   double size=screen(radius);
   C pale=col3(orange,topaz,citrine,light,.39);
   C low=col3(0x913f1a,0xd9741e,0xfcb423,light,.43);
   C heart=col3(0x834220,0xb85016,0xec8021,light,.51);
   if(size<1.21){disk(o,radius*.881,pale);return;}
   Place flower(o,radius,angle);
   if(opening<.241){
      ellipse({0.,.071},.656,.99,low,0x814821,.044,.31);
      ellipse({-.087,-.108},.43,.72,pale,0,.1,.28);
      blade({-.413,.544},{-.046,.84},{.218,.917},.444,0x646223);
      return;
   }
   double fold=.49+.51*opening;
   Place bend({},P{1.,0.},P{0.,fold});
   double turn=rnd(id,776)*tau;
   for(int i=0;i<5;i++){
      double phi=turn+i*tau/5.+.147*cos(id*1.594+i);
      double w=(.387+.132*rnd(id,7281,i))*(.671+.329*opening);
      double far=(.82+.296*rnd(id,51,i));
      C fill=tint(low,pale,sat(.743-.27*sin(phi)+.15*cos(3.081*i+id*1.523)));
      if(size<2.271){disk(vec(phi)*.561,w*1.076,fill);continue;}
      Place petal({},1.,phi);
      Stroke oval({.043,-.047});
      oval.B({.46,-.073},{.338,-w},{.677,-w},4)
          .B({far+.046,-w},{far+.024,-w*.385},{far-.026,-.017},4)
          .B({far+.167,w*.671},{.753,w*1.148},{.571,w*.812},4)
          .Q({.374,w*.607},{.043,.064},4);
      paint(oval,fill,size>5.1?low:0,.044);
      if(size>3.62){
         taper(Stroke({.064,.02}).Q({.356,-.071},{.728,.093},5),low,.098,.006);
         if(i%2==0)taper(Stroke({.473,-w*.671}).Q({.842,-w*1.17},{far,-.063},6),tint(pale,sugar,.421),.119,.012);
      }
   }
   disk({.013,.029},.287,heart);
   disk({-.046,-.014},.146,0xffd82b);
   if(size<2.701)return;
   for(int i=0;i<3;i++){
       double x=(i-1.)*.213;
       P tip={x+.247,.697+.091*sin(id*2.117+i)};
       taper(Stroke({-.019,.051}).Q({x-.108,1.049},tip,6),citrine,.066,.036);
       ellipse(tip,.115,.057,heart,0,.1,-.74);
   }
   if(size>4.4)disk({-.199,-.187},.079,glisterWhite);
}
inline void pod(P o,double length,int id){
   if(!visible(o,length*1.28))return;
   double gust=woods::breath(timeL*.773,id*.83);
   Place husk(o,length,.103*sin(id*3.73)+.122*gust);
   P b={.063,.413},c={.122,1.};
   pen(Stroke({0,0}).Q({.017,.09},{.003,.154},5),0x857236,.014);
   Stroke body({.003,.138});body.Q(b,c,13);
   pen(body,0x3b2f27,.062);
   pen(offset(body,{-.011,0.}),0x724528,.033);
   taper(offset(body,{-.017,.006}),0xbd813e,.011,.001);
   for(int i=0;i<11;i++){
      P p=quad({.003,.138},b,c,.041+.079*i);line(p-P{.019,.002},p+P{.009,.007},0x523527,.0054);
   }
}
// A raceme hangs under its own weight. Its swinging stem trails the branch
// and the flowers turn on smaller pedicels. The buds open from the top.
inline void raceme(P o,double length,int id,double light,double reach=1.,double bend=0.){
   if(!visible(o,length*1.261))return;
   double phase=id*.0712;
   double sway=woods::breath(timeL*.7,phase)+.113*sin(timeL*2.1+id*.643);
   double quiver=woods::breath(timeL*1.018,phase+4.079);
   Place bunch(o,length);
   P b={-.04+bend,.273};
   P c={bend*1.18+.057*sway+.043*quiver,.623},end={bend+.104*sway,.993-.009*sway*sway};
   auto at=[&](double u){return bez(P{},b,c,end,u);};
   Stroke stem({0.,0.});stem.B(b,c,end,18);
   taper(stem,tint(0x67542b,0xada036,light),.017,.003);
   int n=18+int(rnd(id,98)*14);
   for(int pass=0;pass<2;pass++)for(int j=0;j<n;j++){
       Dice d(uint32_t(id)*2431u+j*1487u+49u);
       double u=.078+(j+d.f(.046,.89))*.861/n,h=sq(u);
       double phi=j*2.39996+.353*phase+.25*sin(timeL*1.31+.79*j+phase);
       double side=cos(phi),front=sin(phi);
       if((front>=0.)!=bool(pass))continue;
       double opening=step(1.07,.637,u+d.f(-.07,.14));
       double spread=(1.-.613*h)*d.f(.066,.142)*reach;
       double r=(.058+.029*d.f())*(.581+.463*opening)*reach;
       double wind=.16*woods::breath(timeL*1.362,phase+j*.811);
       P p=at(u),q=p+P{side*spread+wind*.03,d.f(.049,.092)+.024*front};
       P m=mix(p,q,.51)+P{side*.021,-.012};
       taper(Stroke(p).Q(m,q,4),0xa58c25,.008,.003);
       double glow=sat(light-.091*h-.123*side+.196*front+d.f(-.237,.139));
       floret(q,r,phi*.463+.81+wind,opening,id+j*119,glow);
   }
   disk(end,.017,0xf6ab29,0x6b6524,.0049);
}
struct Bough{
  P a,b,c,d;
  P at(double t)const{return bez(a,b,c,d,t);}
  P slope(double t)const{return bezder(a,b,c,d,t).unit();}
  Stroke stroke(int n=19)const{Stroke s(a);s.B(b,c,d,n);return s;}
};
inline void garland(const Bough&branch,double wood,double size,int n,int seed,const Grove&g=laburnum,double light=.715){
   // Fruit retained from last year hangs almost black among the new flowers.
   woods::twig(branch.stroke(),wood,g,.046,true,seed);
   for(int pass=0;pass<2;pass++){
       for(int i=0;i<n;i++){
           int id=seed+1163*i;
           Dice d(uint32_t(id)*119u+97897u);
           double u=.126+(i+d.f(.07,.851))*.837/n;
           P p=branch.at(u);
           double sign=d.p(.47)?1.:-1.;
           P v=branch.slope(u);
           P tip=p+P{sign*d.f(.035,.451),d.f(-.143,.209)}*size;
           tip.x+=.037*size*woods::breath(timeL*.78,id*.591);
           P q=mix(p,tip,.544)+v*(size*.14);
           double len=d.f(.53,1.114)*size;
           if(!pass){
               taper(Stroke(p).Q(q,tip,7),g.bark,wood*.29,wood*.077);
               if(d.p(.17))pod(tip,len*d.f(.66,1.21),id+13);
               if(d.p(.38))spray(tip,size*d.f(.333,.586),d.f(-2.51,-.244),id,g,light*.72);
               if(d.p(.61))raceme(tip,len*d.f(.679,.937),id+31,light*.632,.879,d.f(-.23,.123));
           }else{
               spray(tip,size*d.f(.339,.618),sign>0?d.f(-.921,.612):d.f(2.317,3.937),id+47,g,.847*light);
               raceme(tip,len,id,light+d.f(-.089,.151),.947+.159*d.f(),d.f(-.146,.108));
               if(d.p(.41))spray(p,size*d.f(.317,.463),d.f(.291,2.701),id+81,g,light*1.1);
           }
       }
   }
}
}
