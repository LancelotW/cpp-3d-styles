#pragma once
#include "incline.hpp"
namespace album {
constexpr C current=0x368f9a,foam=0xd0e7cf,ripple=0x7dcdc7,water=0x166b8c,wateredge=0x0e445f;
inline void koi(P p,double l,double a,int seed,C body){
    if(!visible(p,l*1.24))return;
    Place fish(p,l/43.,a);
    double t=seed+timeL*(5.4+rnd(seed)*1.7),tail=sin(t)*2.1;
    auto out=tint(body,night,.63);
    Stroke fin({-13,0});fin.Q({-18,-1},{-25,-7.+tail}).Q({-23,-1.+tail},{-19,tail}).Q({-22,1.+tail},{-25,6.+tail}).Q({-16,3},{-13,0});
    paint(fin,body,out,.65);
    for(int i=0;i<4;i++)line({-15,0},{-22.,(i-1.46)*2.42+tail},shade(body,.65),.43);
    for(double j:{-1.,1.}){
       P a={5,3*j},b={-4.-.81*tail,(9.+.55*tail)*j};
       blade(a,{.4,6.*j},b,5.0,body,out,.62);
       line(a,b,shade(body,.7),.46);
    }
    Stroke fl({-17,0});fl.B({-1.,-6.62+tail*.31},{14.,-9},{21,.26}).B({13.,9},{-3.,6.76+tail*.63},{-17.,0});
    paint(fl,body,out,.87);
    Stroke keel({-11.,.24*tail});keel.Q({1.5,-2.13},{17.,-.4});pen(keel,tint(body,ivory,.57),.9);
    for(int i=0;i<6;i++){
       P u={i*2.9-9.,.6*sin(t+i)};
       line(u+P{-.22,0},u+P{-2.1,2.3},shade(body,.65),.44);
       line(u,u+P{2.4,-2.39},shade(body,.65),.44);
    }
    for(int i:{-1,1}){disk({15.1,i*2.61},1.21,ivory,out,.45);disk({15.41,i*2.53},.59,ink);}
}
inline void lotusWater(P p,double r,int seed){
   if(!visible(p,r*1.79))return;
   Place a(p,{r,0},{0,r*.56});
   double miss=.389+.08*sin(timeL+seed);
   Stroke pad({0,0});pad.A({0,0},{1,0},{0,.83},1.31+seed,1.31+tau-miss+seed,26);
   paint(pad,0x63945f,pine,.052);
   for(int i=0;i<9;i++){
      P q=vec(i*tau/9+seed);q.y*=.83;line(q*.10,q*.87,pistachio,.027);
   }
   if(seed%4!=0)return;
   ellipse({-.43,-.19},.18,.139,glint);
   lotus({.22,-.76},.87,.123,ivory,rose,claret,true);
}
inline void rill(P a,P b,double height,int seed,C color=water){
   P d=b-a;
   Place root(a,1,atan2(d.y,d.x));
   double w=length(d);
   if(!bounds(0,-height*.44,w,height*1.44))return;
   rect(0,-height*.081,w,height*1.162,gold,ink,.92);
   rect(0,0,w,height,color,wateredge,.93);
   Clip edge(box(0,0,w,height));
   int n=max(1,int(w/48.)),m=max(3,int(height/7.));
   for(int j=0;j<m;j++){
       for(int i=-1;i<=n;i++){
          double x=i*w/n;
          if(!bounds(x-53,0,x+120,height))continue;
          Dice g(seed+j*71+i*93121);
          double p=g.f(-19.,19.)+x;
          double e=g.f(.73,1.39);
          double v=g.f(-.19,.19)+j;
          double q=fract(timeL*(.21+.008*j)+g.f());
          double y=height*(v+.48)/m;
          double l=g.f(7.,47.)*(.76+.22*sin(tau*q));
          double r=p+8.*sin(tau*q+1.23)+4.*sin(j+timeL*4.41);
          if(g.p(.38))line({r,y},{r+l*.57,y+.36},ripple,e*.63);
          else{
             double h=g.f(1.03,3.92)*sin(tau*q+j);
             ribbon({r,y},{r+l*.3,y+h},{r+l*.64,y-h},{r+l,y},g.p(.5)?ripple:tint(color,night,.28),e,7);
             if(g.p(.36))line({r+l*.5,y+2.2},{r+l*.89,y+2.2},foam,.56);
          }
       }
   }
   for(int i=0;i<w/116.;i++){
      double x=(i+.5)*116+47.*sin(timeL*.99+i*4.1);
      if(!visible({x,height*.5},height+56))continue;
      double y=height*(.50+.213*sin(timeL*1.73+i*19));
      koi({x,y},30.+16*rnd(seed,i),.25*cos(1.73*timeL+i*19)+(i%3?0:pi),i,i%3==0?coral:(i%3==1?leaf:ivory));
   }
   for(int i=0;i<w/155.+1;i++){
      double x=i*155+24.,y=height*(.73+.12*sin(i*313));
      lotusWater({x+4*sin(1.84*timeL+i),y},height*(.168+.113*rnd(i)),i+seed);
      lotusWater({x+18-3*sin(1.67*timeL+i),y+height*.084},height*.143,i*7+1);
   }
}
inline void gardenWalk(){
   if(!bounds(-956,-151,stairS+112,509))return;
   rect(-935,-25,stairS+983,681,0xb1c78a);
   meadow(-614,98,3531,374,26.,77,0xaec682,0x687353);
   rill({-704,45},{2655,45},43.,203,0x298695);
   band({-704,96},{2655,96},13,lapis,leaf,turquoise,0);
   band({-704,-25},{2655,-25},12,lapis,leaf,turquoise,4);
   {
      double x=-700,w=stairS-x;
      Place floor({x,0},{1,0},{-.83,1});
      flagstone(-20,-17,w+44,43.,0xf5dca3,0xc09d78,15.,319);
      for(int i=0;i<w/42.;i++){
         P p={i*42.,3.};
         if(!visible(p,33.))continue;
         diamond(p,11.31,5.12,0xe9c997,0xbd9b73,.52);
         line({p.x+17.,p.y-1.3},{p.x+26.,p.y-1.3},0xb69369,.48);
         if(i%2==0)floret(p,2.48,0xcfae7e,shell,4);
      }
   }
   arabesque({-682,31.5},{2641,31.5},19.,lapis,leaf,ivory,turquoise,3);
   line({-682,21},{2644,21},ink,1.15);line({-682,19.6},{2641,19.6},gold,1.66);
   for(int i=0;i<12;i++){
     double x=i*229.-388;
     if(i%3==2)eglantine({x,189.},67.+24*rnd(i,3),9132+i,carmine);
     else iris({x,176},74.,78+i,0x65539b);
   }
}
inline Stroke octagon(P p,double r,double h,double x=.70){
    double y=.49;
    return {{p.x-r,p.y-h*y},{p.x-r*x,p.y-h},{p.x+r*x,p.y-h},{p.x+r,p.y-h*y},{p.x+r,p.y+h*y},{p.x+r*x,p.y+h},{p.x-r*x,p.y+h},{p.x-r,p.y+h*y}};
}
inline void trough(P p,double r,double h,C body,C shadow,int n=6){
   if(!visible(p,r*1.31))return;
   Place local(p);
   Stroke de({-r,0});de.B({-r*.87,h*.72},{-r*.36,h*.46},{-r*.21,h}).L({r*.21,h}).B({r*.34,h*.51},{r*.93,h*.69},{r,0});
   paint(de,body,ink,.99);
   for(int i=-n;i<n;i++){
      double a=i/double(n),b=(i+1.)/n;
      double y=h*(1.-.35*abs(a)),z=h*(1.-.35*abs(b));
      paint(Stroke({a*r,0}).Q({a*.67*r,y*.53},{a*r*.22,y},6).L({b*r*.22,z}).Q({b*.67*r,z*.53},{b*r,0},6),i&1?body:shadow,umber,.61);
   }
   ellipse({0,0},r,r*.111,leaf,ink,.84);
   ellipse({0,-.26},r*.927,r*.080,0x318997,wateredge,.68);
   arc({0,-.5},{r*.715,0},{0,r*.042},.1,2.3,foam,.65,13);
   line({-r*.84,.39},{-r*.55,.46},foam,.75);
}
inline void teardrop(P p,P v,double size,C inside=foam){
   if(!visible(p,size*3.1))return;
   Place b(p,size,atan2(v.y,v.x));
   Stroke s({-1.91,0});s.Q({.232,-1.31},{.83,-.25},5).Q({1.33,.49},{.15,.61},5).Q({-.64,.53},{-1.91,0},5);
   paint(s,inside,wateredge,.203);disk({.17,-.16},.24,ivory);
}
inline void filament(P p,P a,P d,double u,double v,double width,C blueC,int n=18){
    auto q=[&](double s){
        return mix(mix(p,a,s),mix(a,d,s),s);
    };
    Stroke edge,hi;
    for(int j=0;j<=n;j++){
       double t=mix(u,v,j/double(n));
       P r=q(t)+P{.19*width*sin(t*17+timeL*9),0};
       edge.L(r);hi.L(r+P{-.31*width,.07*width});
    }
    pen(edge,wateredge,width*1.25);pen(edge,blueC,width);pen(hi,foam,width*.30);
}
#include "jet.hpp"
inline void jet(){
    // At 36.5 s the pearl in the top of the jet becomes a bright red ball.
    if(!bounds(fx-281,-676,fx+449,179))return;
    double t=timeL-2.5;
    jetCrown(t);
    for(int side:{-1,1})for(int j=0;j<6;j++){
       P p={fx+side*(1.9+j*1.),-56};
       P c={fx+side*(36.+j*8.2),-113.-10.*sin(timeL*2+j)-2.14*j};
       P d={fx+side*(57.+j*19.4),11.+j*7.5};
       double l=.79+.103*sin(timeL*7+j);
       filament(p,c,d,0,l,2.53+.41*j,j%2?ripple:foam,25);
       for(int i=0;i<5;i++){
          double s=mix(l,1.,fract(timeL*2.25+i*.217));
          auto pt=mix(mix(p,c,s),mix(c,d,s),s);
          teardrop(pt,d-c,1.95+.51*sin(i+timeL),i%2?ripple:foam);
       }
       for(int i=0;i<2;i++){
          double f=fract(timeL*2.54+j*.63+.5*i);
          arc(d,{3.+12.3*f,0},{0,1.+4.1*f},.33+f,5.-1.89*f,foam,.93-.55*f,12);
       }
    }
    if(t>-.015&&t<1.65){
        for(int j=0;j<87;j++){
           double delay=.31*rnd(j,72),u=(t-delay)/(.64+.55*rnd(j,14));
           if(u<0||u>=1.)continue;
           double sign=rnd(j,451)<.5?-1.:1.;
           P st=marble(2.5+delay)+P{0,8.73};
           P end={fx+sign*mix(39.,238.,rnd(j,90)),mix(-35.,65.,rnd(j,21))};
           P c={mix(st.x,end.x,.52)+42.*sign,-286.-464.*rnd(j,24)};
           auto pt=[&](double v){return mix(mix(st,c,v),mix(c,end,v),v);};
           double w=mix(1.18,4.25,rnd(j,7))*(.48+.48*sin(pi*u));
           if(j%5==0&&u<.68){
              filament(st,c,end,max(0.,u-.29),u,w,ripple,10);
           }
           teardrop(pt(u),pt(u+.01)-pt(u),w,j%2?ivory:foam);
           if(j%3==0)disk(pt(max(.0,u-.033)),w*.45,foam,wateredge,.4);
        }
    }
}
inline void steppingStone(P p,double scale,int seed){
   // The last hind paw leaves the small square and the first comes down
   // on the lip opposite. The surrounding rings lag both impacts.
   Place q(p,scale);
   for(int j=0;j<2;j++){
       double f=fract(timeL*1.69+seed*.762+.5*j);
       arc({0,10},{24.+17*f,0},{0,7.6+7.*f},.58*f,pi*(1.03-.31*f),foam,.91-.59*f,20);
   }
   paint(octagon({0,7.6},21.7,9.1),jade,wateredge,.97);
   paint(octagon({0,4.1},22.1,9.5),lapis,ink,.67);
   for(int j=-2;j<=2;j++)diamond({j*6.4,10.7},2.33,1.87,turquoise,leaf,.38);
   paint(octagon({0,0},22.3,8.6),gold,ink,.81);
   paint(octagon({0,-.61},19.8,7.21),shell,umber,.52);
   Place b({0,-.56},{1,0},{0,.44});roseWindow({0,0},13.7,0x7bafa0,old,ivory,8);
}
inline void fountain(){
   P p={fx,19.};double r=263,h=108;
   if(!bounds(fx-r-37,-677,fx+r+89,220))return;
   Stroke base=octagon(p+P{0,33},r+14,h+7);
   paint(base,lapis,ink,1.37);
   for(int i=3;i<7;i++){
       P a=base.p[i],b=base.p[(i+1)%8];
       auto d=a-b;
       Place side(b,norm(d),{0,1});
       double len=length(d);
       rect(0,-39,len,39,lapis,ink,1.05);
       band({0,-14},{len,-14},23.,lapis,leaf,turquoise,2);
       line({0,-2},{len,-2},old,2.01);
   }
   for(int i=0;i<4;i++){
       C c[]={gold,ivory,jade,gold};paint(octagon(p,r+13-i*4.1,h+7-i*2.64),c[i],ink,.82);
   }
   Stroke water=octagon(p,r-5,h-5);
   paint(water,current,wateredge,1.27);
   {
      Clip crop(water);
      rill({fx-320,-110},{fx+320,-110},273.,1917,current);
      for(int i=0;i<11;i++){
          double t=fract(timeL*1.04+.087*i);
          double y=i*.65+22;
          arc({fx+15.*sin(.91*i),y},{35.+180.*t,0},{0,15.+77.*t},i*1.57,i*1.57+2.56-.16*t,i%2?foam:album::water,1.15-.59*t,38);
          arc({fx,y+3},{35.+180.*t,0},{0,15.+77.*t},i*1.57+.45,i*1.57+1.86-.16*t,foam,.71-.41*t,28);
      }
      for(int side:{-1,1}){
         lotusWater({fx+side*202.+4*sin(timeL),59.},21,24);
         lotusWater({fx+side*167.-3.8*sin(timeL*2.),73.},18,35);
         lotusWater({fx+side*122.,95.},12,18);
      }
   }
   for(auto s:stones)steppingStone(s.centre,s.scale,s.seed);
   ellipse({fx,14.},69.,15.2,indigo,ink,1.18);
   ellipse({fx,10.},67.,12.7,gold,ink,.92);ellipse({fx,8.2},45.,8.,mint.tile,ink,.87);
   buttress({fx,8.},42,54.,almondwall,2);
   trough({fx,-18},86.,38.,gold,old,10);
   trough({fx,-33},55.,28.,turquoise,jade,8);
   trough({fx,-53},23.,28.,gold,old,5);
   for(int i:{-1,1}){
       for(int j=0;j<7;j++){
           double phase=i*5+j*1.66;
           P a={fx+i*mix(52.,84.,j/6.),-15.};
           P b={a.x+i*(7.+.3*j),33.+sin(phase)*14.};
           P c={mix(a.x,b.x,.57)+i*8.+2.*sin(phase+timeL*4.),-16};
           filament(a,c,b,0,1.,2.41+1.1*sin(phase),j%2?foam:ripple,11);
           arc(b,{7.+3.5*sin(phase+timeL*4.),0},{0,2.4},0,pi*1.61,foam,.71,9);
       }
   }
   jet();
   toeSplash({1899.,0.},2.594,871,false);
   toeSplash({2360.,0.},3.432,173,true);
}
inline void spray(){
   // Several of the drops have come towards the eye, caught for a moment
   // in front of the dog as he passes the jet.
   double dt=timeL-2.5;
   if(dt<.03||dt>1.32)return;
   for(int i=0;i<37;i++){
      double t=(dt-rnd(i,13)*.34-(i<12?.105:.023))/(.493+.379*rnd(i,516));
      if(t<=0||t>=1.)continue;
      P a=i<12?P{1897.,-1.}:P{fx+18.*rnd(i,2),-53.-123.*rnd(i,101)};
      P b=a+P{(i<12?-58.:192.)*(rnd(i,4)-.32),-(i<12?52.:128.)*rnd(i,124)};
      P c={a.x+(i<12?103.:339.)*(rnd(i,14)-.361),19.+33.*rnd(i,38)};
      P p=mix(mix(a,b,t),mix(b,c,t),t);P v=mix(b-a,c-b,t);
      double r=(.79+rnd(i,86)*1.76)*sin(pi*t*.93);
      if(length(cam.aim-cam.film(p))<26.||length(cam.pet.eye-cam.film(p))<17.)continue;
      teardrop(p,v,max(.23,r),i%2?foam:ivory);
   }
}
}
