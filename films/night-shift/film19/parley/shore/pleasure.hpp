#pragma once
#include "masonry.hpp"

namespace shore::courtArt {
using namespace ford;
// Water is lifted all the way to the top terrace. In the heat a little
// shower of drops follows each bow, with its own phase in the sunlight.
inline void fountain(P p,double w,double h,int id,const Paint&g){
    if(!bounds(p.x-w*.89,p.y-h*1.36,p.x+w*.87,p.y+w*.37))return;
    Place place(p,w);
    double rise=h/w;
    C stone=tint(g.light,g.plaster,.61);
    C jade=tint(0x499588,g.wall,.102);
    double s=screen(1.);
    ellipse({0.,.027},.516,.161,g.base,g.ink,.012);
    ellipse({},.51,.141,stone,g.earth,.009);
    ellipse({0.,-.004},.47,.126,jade,g.ink,.008);
    for(int k=0;k<3;k++){
        double z=fract(.96*timeL+.33*k);
        Opacity light(.7*(1.-z));
        arc({-.03,.003},{.087+.29*z,0},{0,.036+.058*z},.04,pi-.24,0xb8e2c7,.011);
    }
    ellipse({0.,-.027},.11,.043,g.light,g.earth,.009);
    line({0.,-.019},{0.,-.247*rise},g.ink,.042);
    line({-.004,-.031},{-.004,-.243*rise},g.light,.028);
    ellipse({0.,-.239*rise},.082,.037,g.fillet,g.ink,.009);
    ellipse({0.,-.252*rise},.091,.021,g.shine);
    for(int j=0;j<7;j++){
        double t=(j-3.)/3.;
        double r=rise*(1.-.39*t*t);
        P lip={0.,-.256*rise},tip={.15*t,-1.21*r},fall={.35*t,.019*cos(j*.619)};
        double bend=.03*cos(timeL*2.87+id+j);
        tip.x+=bend;fall.x+=bend*.54;
        C hue=j%2?0xc5dcc6:0xfffbde;
        {Opacity light(.79);
            taper(Stroke(lip).Q(tip,fall,11),hue,.0117,.0026);
        }
        if(s>15.){
            for(int i=0;i<6;i++){
               double u=fract(i/6.+1.07*timeL+rnd(i,j+id));
               P drop=quad(lip,tip,fall,u);
               drop.x+=.009*cos(i*12.36+u*8.17);
               disk(drop,.0039*(1.+u),hue);
            }
        }
        disk(fall,.0091,hue);
    }
}
// Striped awnings stretch between two iron brackets set into the walls.
// The sewn valance at the edge moves more than the body of the cloth.
inline void awning(P p,double w,double h,int seed,const Paint&g,bool striped=true){
   if(!bounds(p.x-w*.67,p.y-h*1.34,p.x+w*.67,p.y+h*.52))return;
   Place shade(p,w);
   double r=h/w;
   double wave=sin(timeL*2.32+seed*1.237);
   auto high=[&](double u){return P{.91*(u-.5),-r*(.928+.073*sq(2.*u-1.))};};
   auto edge=[&](double u){
      double x=u-.51;
      return P{1.04*x+.006*wave,r*(.029*sin(u*11.51+seed+timeL*1.37)-.099*4.*x*x)};
   };
   Stroke shadow({-.56,.114*r});
   shadow.L({.422,.183*r}).L({.516,-.077*r}).L({-.418,-.634*r});
   {Opacity o(.413);paint(shadow,g.ink);}
   for(double u:{0.,1.}){
       P a=high(u),b=edge(u);
       line(a,b,g.ink,r*.046);
       line(b,b+P{.051*(.4-u),.194*r},g.earth,.009);
       disk(b,.013,g.fillet,g.ink,.004);
   }
   int n=striped?13:9;
   for(int j=0;j<n;j++){
      double a=double(j)/n,b=(j+1.)/n;
      P l=high(a),rr=high(b),f=edge(a),e=edge(b),m=(f+e)*.5;
      C c=striped&&j%2?g.plaster:g.silk;
      C d=striped&&j%2?g.light:g.silkLit;
      swatch(l,rr,e,f,c,c,d,tint(c,d,.57));
      line(l,f,tint(d,g.ink,.198),.0027);
      double scallop=(.17+.057*sin(timeL*3.71+seed*2.931-j*.887))*r;
      Stroke tail(f);
      tail.Q(m+P{.007*wave,scallop*2.},e,5);
      paint(tail,tint(c,g.ink,.187),g.fillet,.0042);
      if(screen(1.)>27&&j%2==0)disk(m+P{.003*wave,scallop},.009,g.shine);
   }
   line(high(0),high(1),g.roofDark,.008);
}
// The octagonal music room on the high roof. Its ceiling can be seen
// above the double arcade, carried on two ranks of white marble posts.
inline void musicRoom(P p,double w,double h,int id,const Paint&g,int mode,bool flag){
   if(!bounds(p.x-w*.74,p.y-h*1.49-w,p.x+w*1.19,p.y+h*.14))return;
   Place seat(p,w);
   double b=h/w;
   auto side=[&](int s){
      P a={.349*s,.006*b},f={.501*s,-b*.228},u=f-P{0.,b*.799},t=a-P{0.,b*.821};
      Paint stone=s<0?g:g.mist(.171,g.deep);
      paint({a,f,u,t},stone.base,stone.ink,.0087);
      P dx=(f-a)*(s<0?-1.:1.);
      Place archway(s<0?f:a,dx,P{0.,1.});
      onyx({.511,-b*.086},.71,b*.649,stone,id-3,tint(g.deep,g.roofDark,.39));
      line({0.,-.027*b},{1.,-.027*b},stone.light,.047*b);
   };
   for(int s:{-1,1})side(s);
   portico({},.712,.914*b,3,g,id,false);
   for(int s:{-1,1})pillar({s*.492,-.184*b},.742*b,.031,g);
   jaali({0.,0.},.728,.141*b,g,18);
   eave({0.,-.837*b},1.161,.157*b,g,17);
   plinth({0.,-.97*b},.906,.176*b,g);
   double cap=mode==1?.592:.631;
   Dome{{0.,-1.162*b},.929,cap,mode,g}.draw();
   for(int j:{-1,1}){
       P q={j*.453,-1.063*b};
       plinth(q,.163,.051,g);pinnacle(q-P{0.,.053},.177,g);
   }
   if(flag)pennon({0.,-1.162*b-cap*1.195},.453,.647,id+101,g,false);
}
// A line of lamps along the parapet, each with a little marble hood.
inline void courtRail(P p,double width,double depth,double h,const Paint&g,int n,int seed){
   if(!bounds(p.x-.644*width,p.y-h*1.741-depth,p.x+.82*width,p.y+h*.21))return;
   double half=width*.5;
   P a=p-P{half,0},b=p+P{half,0},delta={depth*.403,-depth};
   C ground=tint(g.light,0xedd19c,.293);
   swatch(a,b,b+delta,a+delta,ground,tint(ground,g.base,.59),g.base,g.light);
   line(a+delta,b+delta,g.wall,5.);
   line(a,b,g.ink,5.);
   for(int side:{-1,1}){
      P m=side<0?a:b;
      paint({m,m+delta,m+delta-P{0.,h*.677},m-P{0.,h}},g.earth,g.ink,.026*h);
      line(m-P{0.,h},m+delta-P{0.,h*.677},g.plaster,.119*h);
   }
   for(int i=0;i<=n;i++){
       P q=mix(a,b,i/double(n));
       if(i%3==0){
          plinth(q,h*.526,h*.323,g);
          pillar(q-P{0.,h*.164},h*.827,.251*h,g);
          Dome{q-P{0.,h*.947},h*.53,h*.334,seed%2,g}.draw();
       }
   }
}
inline Paint ivory(const Paint&g,double amount=1.){
   Paint w=g.milk(.811*amount);
   w.wall=tint(w.wall,0xffedc0,.832*amount);
   w.light=tint(w.light,0xfff6d9,.931*amount);
   w.base=tint(w.base,0xc38f6e,.42*amount);
   w.plaster=tint(w.plaster,0xfff6d6,.74*amount);
   w.earth=tint(w.earth,0xd9986a,.46*amount);
   return w;
}
}
