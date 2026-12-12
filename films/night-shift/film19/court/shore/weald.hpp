#pragma once
#include "residence.hpp"
namespace shore::weald {
using namespace ford;
using countrySide::Ridge;
using woods::Grove;
// Each hillside is woven through with stems at a different scale. Very
// far trees are two pressure changes and a touch of yellow at the peak.
inline void seedling(P p,double h,double span,int id,const Grove&g,bool trunk=true){
   double sx=screen(h);
   if(sx<.35||!visible(p,h*1.5))return;
   if(sx<2.31){
       P top=p-P{0.,h};
       blade(p,top+P{.133*h,.497*h},top,h*span,g.shade);
       return;
   }
   Place place(p,h);
   double bend=.146*cos(id*.737);
   C crown=tint(g.green,g.shade,.33+.32*sin(id*1.346));
   if(span<.41){
       P q={bend*.56,-1.};
       blade({0.,.034},{.031,-.139},q,span,g.deep);
       blade({-.026,0.},{-.021,-.387},q*.977,span*.671,crown);
       if(sx>7.)blade(q*.177,q*.513+P{-span*.243,.0},q*.947,span*.271,g.sun);
       return;
   }
   if(trunk){
       P q={bend,-.63};
       blade({0.,.013},{bend*.36,-.116},q,.078,g.bark);
       if(sx>5.8){
          line({.01,-.157},{-.177*span,-.619},g.deep,.041);
          line({.04,-.187},{.277*span,-.496},g.deep,.037);
       }
   }
   double top=trunk?-.616:-.367;
   double l=.498*span;
   if(sx<5.){
       ellipse({bend,top},l,.361,crown);
       ellipse({bend-.092,top-.113},l*.644,.221,g.sun);
       return;
   }
   Stroke cap;
   for(int j=0;j<22;j++){
       double a=2.*pi*j/22.;
       double v=.884+.136*cos(6.*a+id)+.095*sin(3.*a+id*1.37)+.083*rnd(id,j);
       cap.L({bend+l*v*cos(a),top+.37*v*sin(a)});
   }
   paint(cap,crown,g.deep,.017);
   for(int i=0;i<5;i++){
       double a=i*.557+3.17;
       P q={bend+l*cos(a)*.633,top+sin(a)*.231};
       double f=(i+1)*.179;
       ellipse(q,l*.421,.128,tint(g.sun,crown,f*.76));
       if(sx>12.7){
           blade(q+P{-.019,.031},q+P{-.14,-.058},q+P{-.119,-.091},.039,g.light);
           blade(q,q+P{.066,.023},q+P{.021,-.069},.027,g.sun);
       }
   }
}
inline void thicket(P p,double w,double h,double lean,int id,const Grove&g){
   if(!bounds(p.x-w*1.26,p.y-h*1.78,p.x+w*1.27,p.y+h*.47))return;
   Place at(p,w,lean);
   double tall=h/w;
   double worth=screen(1.);
   if(worth<1.)return;
   auto atHeight=[&](double x){
      return pow(max(.0,1.-x*x),.631)*(.754+.137*cos(x*5.917+id)+.086*cos(10.73*x-id*1.13));
   };
   Stroke rise;
   for(int j=0;j<=27;j++){
      double x=-1.+2.*j/27.;
      double y=atHeight(x)-.036+.211*rnd(j,id);
      rise.L({x,-tall*y});
   }
   rise.Q({-.071,tall*.193},{-1.,-.026*tall},8);
   paint(rise,g.shade);
   if(worth<4.13)return;
   for(int i=0;i<16;i++){
      double x=-1.+(i+.336+.311*rnd(i,id,369))/8.;
      double swell=.19+.51*rnd(id,i,3131);
      double y=-tall*(.56*atHeight(x)+.039+.13*rnd(i,id,33));
      double height=tall*min(.76,atHeight(x)*.367+.241*swell);
      C c=tint(g.shade,g.sun,.397+.543*rnd(id,i,17));
      P q={x,y};double a=(.058+.081*swell)*min(1.,tall*2.934);
      ellipse(q,a,height,c);
      if(worth>18.4){
         ellipse(q+P{a*.63,height*.6},a*.7,height*.664,tint(c,g.green,.471));
         blade(q-P{a*.841,.11*height},q-P{a*.277,height*.841},q+P{.36*a,-.531*height},height*.183,g.sun);
      }
      if(worth>37.&&i%4==2)seedling({x,y*.51},height*1.78,.826,id+i,g,false);
   }
   if(worth>7.){
      Stroke border;
      for(int j=0;j<=19;j++){
          double x=(j+.27)/9.887-1.;
          border.L({x,tall*(.027-.14*sin(j*2.76)-.18*atHeight(x))});
      }
      border.L({.941,.06*tall}).L({-.956,.036*tall});
      Opacity shade(.54);paint(border,g.deep);
   }
}
struct Hill {
   const View&v;
   const Ridge&ridge;
   double scale,extent,veil;
   bool brown;
   C shade,dust,sage,limestone,glow,forest;
   Hill(const View&camera,const Ridge&r):v(camera),ridge(r){
      scale=v.scale(r.z);
      extent=screen(scale*r.w);
      veil=std::min(.827,countrySide::haze(v,r.z)+.109+.252*step(2050.,860.,v.span));
      brown=r.kind==1;
      auto mineral=[&](C c){return tint(c,0xc6cb99,veil*.648);};
      shade=mineral(brown?0x714336:0x175248);
      dust=mineral(brown?0xe1ac61:0x8eae53);
      sage=mineral(brown?0xad9b56:0x607b48);
      limestone=mineral(brown?0xf3d389:0xc9c878);
      glow=mineral(brown?0xffdb9b:0xdfd185);
      forest=mineral(brown?0x56552c:0x164b42);
   }
   P at(double u,double v0)const{return ridge.spine(v,u,v0);}
   bool here()const{
      if(extent<1.3)return false;
      double R=ridge.w;
      double y=v.waterY(ridge.z-.473*R)+.08*R*scale;
      double z=v.waterY(ridge.z+.163*R)-(1.49*ridge.h*countrySide::reveal(v)+.074*R)*v.scale(ridge.z-.46*R);
      return v.top()<=y&&v.bottom()>=z&&
          v.project(ridge.x-1.29*R,0,ridge.z+.213*R).x<v.right()+.49*R&&
          v.project(ridge.x+1.29*R,0,ridge.z+.213*R).x>v.left()-.49*R;
   }
   void contours()const{
      if(extent<23.)return;
      // Broken scratched traces of earlier river levels. A trace is finely
      // lined at its crest and then allowed to run into the paper below.
      double st=scale*min(7.96,ridge.w*.0014);
      for(int j=0;j<98;j++){
          int id=ridge.seed*601+j*71;
          Dice D(id+521);
          double start=D.f(.023,.931),length=D.f(.013,.137),fall=D.f(.019,.911);
          double end=min(start+length,.976),yaw=D.f(-.071,.06);
          P p=at(start,fall);
          if(!v.sees(p,ridge.w*scale*.443))continue;
          double thickness=st*D.f(.366,2.671);
          Stroke a,b;
          for(int k=0;k<15;k++){
             double f=k/14.;
             double u=mix(start,end,f);
             double y=fall+yaw*f+.029*countrySide::rustle(f*3.63+1.73,id);
             P q=at(u,y);
             a.L(q);
             b.L(q+P{0.,thickness*(1.31-.713*f)});
          }
          Opacity fine(D.f(.149,.419));
          if(j%3==1)taper(b,shade,thickness*1.543,st*.366);
          taper(a,j%4?limestone:sage,thickness,.113*st);
       }
   }
   // The narrow harvest fields are cut with a knife edge on the downhill
   // side. A little notch of earth is left between one and the next.
   void crops(double u,double f,double w,double h,int count,int id)const{
      if(!v.sees(at(u,f),w*ridge.w*scale*3.31))return;
      Dice K(id*177+413);
      double angle=K.f(-.127,.111);
      auto p=[&](double step,double z){
          double t=step/double(count);
          double x=u+w*(t+.106*sin(pi*z+id)*cos(t*2.73+id));
          double a=f+z*h+angle*(t-.5)+.011*sin(t*5.187+id+.67*z);
          return at(x,a);
      };
      double height=std::max(.81,scale*ridge.h*h);
      for(int j=0;j<count;j++){
         int k=id*54+j*611;
         Dice D(k);
         int n=D.pick(5)+6;
         double gap=D.f(.011,.043);
         double v0=(j+1)%3?.0:.048;
         P a=p(j,.984),b=p(j+1.-gap,.984),c=p(j+1.-gap,v0),d=p(j,v0);
         if(!v.sees((a+c)*.5,(a-c).len()+63.*scale))continue;
         C yellow=tint(0xe7bd62,0xb5c26c,D.f(.136,.867));
         C dark=tint(forest,sage,D.f(.16,.83));
         C green=tint(sage,dust,D.f(.23,.87));
         if(D.p(.29))green=tint(green,yellow,.631);
         C skin=tint(green,dark,D.f(.04,.246));
         {Opacity glaze(.774-.61*veil);swatch(a,b,c,d,skin,green,green,tint(green,limestone,.231));}
         P edge={.017*height,.049*height};
         {Opacity cut(.573-.189*veil);paint({a,b,b+edge,a+edge},forest);line(a,b,limestone,max(1.,scale*7.1));}
         if(screen((a-b).len())>2.87){
            Opacity rut(.362);
            for(int i=0;i<n;i++){
               double t=j+(i+.256)/n*(1.-gap);
               line(p(t,.937),p(t,.083),D.p(.371)?shade:glow,3.19*scale);
            }
         }
      }
   }
   // Each dry-field ledge follows the contour of the spur. An embankment
   // levelled by hand turns the corner into a little ramp at the headland.
   void hillsidePlot(double u,double d,double width,double fall,int count,int id)const{
      if(!v.sees(at(u,d),scale*ridge.w*width*3.17)||width*extent<8.4)return;
      double length=scale*ridge.w*width;
      double bank=scale*ridge.h*fall;
      auto layer=[&](double s,double t){
         double w=width*(.916-.084*t);
         double q=u+s*w+.091*width*t+.049*width*sin(3.51*t+id);
         double v0=d+t*fall+fall*((.136+.121*cos(id*.313))*sin(5.9*s+id+t*.761)+.29*(s-.45));
         return at(q,v0);
      };
      auto g=woods::fig.veil(min(.891,.216+.907*veil),brown?0xb5a26a:0x90a369);
      for(int j=0;j<count;j++){
         Dice yr(31415u*uint32_t(id)+uint32_t(j));
         double a=yr.f(-.03,.122),b=yr.f(.75,.99);
         double ledge=yr.f(.032,.109);
         double slant=yr.f(-.096,.044);
         double skew=yr.f(-.137,.118);
         auto p=[&](double x,double y){return layer(mix(a,b,x)+slant*y,j+y+skew*x);};
         C base=tint(sage,limestone,yr.f(.063,.621));
         if(j%3==1)base=tint(base,0x749749,.593);
         if(j%4==3)base=tint(base,0xc58246,.521);
         C back=tint(base,forest,yr.f(.144,.369));
         C tip=tint(base,glow,yr.f(.113,.351));
         const int N=13;
         Stroke lip,cut;
         for(int i=0;i<=N;i++){
             double f=i/double(N);
             P q=p(f,1.),r=p(f,1.+ledge);
             lip.L(q);cut.L(r);
             if(i>0){
                double x=(i-1)/double(N);
                Opacity earth(.401);
                swatch(p(x,.047),p(f,.047),q,lip.p[i-1],back,back,tip,tip);
                swatch(lip.p[i-1],q,r,cut.p[i-1],shade,shade,forest,forest);
             }
         }
         {Opacity edge(.519);taper(lip,glow,scale*7.5,scale*.93);}
         {Opacity edge(.322);taper(cut,forest,scale*.92,scale*7.3);}
         if(screen(length)>23.4){
             int fields=19+yr.pick(9);
             for(int i=0;i<fields;i++){
                 double x=(.513+i)/fields;
                 Opacity grain(.183+.207*rnd(i,id,13+j));
                 taper(Stroke(p(x,.081)).Q(p(x+.006,.47),p(x,.871),4),
                       i%5?limestone:shade,scale*4.9,scale*.69);
             }
         }
         if(j%3==0){
             for(int i=0;i<4;i++){
                 double f=.061+.073*i+.06*sin(1.431*i+id);
                 P foot=p(f,.867);
                 double h=bank*(.286+.384*rnd(id,j,i));
                 seedling(foot,h,.96,id+3+i,g,false);
             }
         }
         if(j%3==1)seedling(p(.914,.88),bank*1.131,.359,id+7,g);
      }
      {
         Opacity o(.53);
         Stroke track(layer(-.013,-.14));
         for(int i=0;i<=15;i++){
             double j=i*count*(1./15.);
             track.L(layer(-.007-.073*cos(j*2.),j));
         }
         taper(shore::offset(track,{.011*bank,.077*bank}),forest,scale*9.,scale*2.4);
         taper(track,tint(glow,limestone,.547),scale*15.,scale*4.9);
      }
   }
   void scrubs()const{
      int n=std::clamp(int(ridge.w/374.),14,47);
      for(int j=0;j<n;j++){
          int id=ridge.seed*1057+j*137;
          Dice D(id+364);
          double u=(j+D.f(.21,.91))/n,d=D.f(.037,1.021);
          double w=scale*D.f(.013,.049)*ridge.w,h=w*D.f(.151,.51);
          double f=.617+.443*step(4500.,18000.,ridge.z);
          w*=f;h*=f;
          P p=at(u,d);
          if(!v.sees(p,h+w*1.31))continue;
          const auto c=woods::hue(id);
          auto g=c.veil(std::min(.927,veil*.871+.221),brown?0xb9a266:0xa8bc81);
          double q=D.f(.1,.513);
          g.shade=tint(g.shade,forest,q*.43);
          if(!brown||D.p(.627)){
              thicket(p,w,h,D.f(-.127,.104),id,g);
          }
          int count=1+D.pick(6);
          for(int i=0;i<count;i++){
              P a=at(std::clamp(u+D.f(-.021,.024),.003,.997),d+D.f(-.039,.027));
              double height=std::min(h*D.f(.47,1.16),ridge.h*scale*.161);
              seedling(a,height,D.p(.19)?.226:D.f(.586,1.031),id+i,g,.461<D.f());
          }
      }
   }
   void marks()const{
      if(!here()||v.calf)return;
      contours();
      if(ridge.z<17000.){
         Dice D(13142+ridge.seed);
         int n=1+D.pick(3)+(brown?2:0);
         for(int i=0;i<n;i++){
            double width=D.f(.061,.159);
            double u=D.f(.061,.936-width),d=D.f(.137,.813);
            double h=D.f(.079,.183);
            crops(u,d,width,h,5+D.pick(6),i*711+ridge.seed);
         }
      }
      if(brown&&ridge.seed==116){
          // A grove picks out the lower edge of the apron by the confluence.
          // A few taller stems rise above its line of tawny brush.
          double heat=step(1850.,4370.,v.span);
          if(heat>.007){
              Opacity mist(heat);
              for(int j=0;j<14;j++){
                  int key=4319+j*147;
                  double u=.003+.00319*j;
                  P p=at(u,.996-.064*sin(j*1.71));
                  auto g=woods::hue(key).veil(.478+.161*rnd(key,33),0xadb066);
                  double h=(64.+83.*rnd(key,38))*scale;
                  thicket(p,h*(1.31+.511*rnd(key,51)),h*.611,.059,key,g);
                  if(j%4!=2)seedling(p,h*(.867+.439*rnd(key,43)),j%5?.884:.247,key+32,g);
              }
          }
          hillsidePlot(.060,.571,.048,.042,3,4151);
          hillsidePlot(.125,.317,.047,.041,4,199);
          hillsidePlot(.282,.141,.067,.031,3,488);
          hillsidePlot(.414,.351,.052,.044,3,288);
      }
      if(!brown&&ridge.seed==418)hillsidePlot(.576,.217,.061,.044,3,413);
      scrubs();
   }
};
}
