#pragma once
#include "court.hpp"
namespace album {
// Oranges and rosewater on a carpet. The seated figures are the first
// witnesses, closer to the reader than the galleries of the palace.
inline void carpet(P p,double w,double h,int seed,C center=claret){
    if(!bounds(p.x-w*.79,p.y-h*.72,p.x+w*.79,p.y+h*.77))return;
    Place r(p,{w/320,0},{-h*.46/95.,h/95.});
    rect(-160,-47.5,320,95.,old,ink,1.05);
    rect(-158,-45.5,316,91.,lapis,ink,.89);
    for(int side:{-1,1}){
       for(int j=0;j<47;j++){
          double y=mix(-46,46.,j/46.);
          P a={160.*side,y},b=a+P{side*(5.+rnd(seed,j)*3.5),.84*sin(j*5.882)};
          line(a,b,j&1?old:ivory,.88);
          if(j%4==0)disk(a+P{side*2.,0.},.69,lapis);
       }
       arabesque({-157,side*40.},{157,side*40.},10.,lapis,leaf,ivory,turquoise,seed);
       band({side*151.7,-35.},{side*151.7,35.},10.,lapis,leaf,jadite,0);
    }
    rect(-146,-34,292,68,center,glint,.83);
    rect(-143.,-31.,286.,62.,0,old,.73);
    for(int i=-7;i<=7;i++){
       for(int j=-1;j<2;j++){
          P q={i*18.4,18.7*j+3.42*sin(i*8.3)};
          if((i+j)%2==0)lotus(q,6.66,i%2?pi:0,tulip,lapis,gold,false);
          else floret(q,4.21,pink,leaf,5);
       }
    }
    for(int j=-1;j<2;j++){
       Place medallion({j*91.,0},{1.33,0},{0,1});
       star({0,0},29.,12,.73,lapis,gold,1.33);
       roseWindow({0,0},20.,turquoise,leaf,pink,8);
    }
}
inline void orangePlatter(P p,double s){
    if(!visible(p,34*s))return;
    Place at(p,s);
    ellipse({0.,.0},16.7,4.4,old,ink,.71);
    ellipse({0.,-2.31},23.6,7.41,lapis,ink,.78);
    ellipse({0.,-2.53},21.8,5.49,ivory,gold,.62);
    for(int j=0;j<8;j++){
       double x=j<4?(j-1.5)*8.2:(j%4-1.33)*6.4;
       double y=j<4?-5.2:-9.14;
       P p={x,y};disk(p,4.38,shade(ochre,.94+.16*sin(j*5.53)),umber,.49);
       disk(p+P{-1.42,-1.67},1.19,peach);
       if(j%2)blade(p+P{.26,-3.92},p+P{.54,-6.93},p+P{4.86,-6.9},2.99,jade,hunter,.48);
    }
    arc({0.,-2.91},{22.7,0},{0,5.66},0,pi,white,1.17,16);
}
inline void gardenSalon(){
    if(!bounds(-387,-375,1093,-96))return;
    carpet({-14,-179},347,98.,419);
    observer({-111,-166},151,false,3,0,Office::Music,14,.073,true);
    observer({82,-168},142,true,2,3,Office::Perfume,28,.117,true);
    observer({10,-194},104,true,5,4,Office::Wine,713,.037,true);
    orangePlatter({-11,-155},.92);
    ewer({34,-157},.93,.08,false,lapis);
    goblet({-39,-159},.83,-.09);
    goblet({-66,-185},.63,.07,turquoise);
    iris({-202,-120},62,477);
    eglantine({186,-166},.83*98.,488,0xb64958);
    if(bounds(345,-315.,930,-102.)){
        carpet({599,-156},228,78,53,0x704161);
        observer({646,-147},145,true,5,3,Office::Wine,49,.61);
        observer({519,-149},151,false,0,2,Office::Pour,43,.50);
        orangePlatter({583,-131},.77);
        ewer({697,-126},.73,-.077,true);
    }
}
inline void openBranch(P o,double s,int seed,double phi=0,bool flip=false,C tintA=0xffead6,C tintB=pink){
   if(!visible(o,223.*s))return;
   Place v(o,s,phi,flip);Dice g(seed);
   double wind=4.*breeze(o,seed);
   P u={47,-24},a={88,-117.+wind},k={136,-94.+wind};
   P l={184.,-86.+wind*.68};
   C bark=0x6e4235;
   barkStroke({0,0},u,a,k,5.1,.92,bark,ink,27,true);
   barkStroke(k,{149,-87},{152,-101.+wind},l,1.5,.37,bark,ink,9,false);
   vector<Sprig> tips;
   for(int j=0;j<17;j++){
      double t=g.f(.20,1.19),dir=j%2?-1.:1.;
      P b=bez({0,0},u,a,k,min(1.,t));
      if(t>1.)b=mix(k,l,(t-1.)/.19);
      P w=b+P{g.f(7.,33.),g.f(11.,51.)*dir+.96*sin(seed+j*2.85+timeL*3)};
      P c=b+P{2.,(w.y-b.y)*.62};P e=mix(b,w,.72)+P{6.3,-1.17};
      barkStroke(b,c,e,w,1.19,.25,bark,ink,9,false);
      int n=g.pick(4)+2;
      for(int i=0;i<n;i++){
         P q=bez(b,c,e,w,g.f(.12,.94));
         P r=q+P{g.f(-10.,14.),g.f(-12.,16.)};
         pen(Stroke(q).Q(mix(q,r,.55)+P{1.9,0},r,5),ink,.49);
         tips.push_back({r,g.f(2.44,4.89),seed*83+j*471+i*39,g.f(-1,1),0});
      }
      tips.push_back({w,g.f(3.71,5.08),seed*71+j*337,g.f(-1,1),0});
   }
   for(auto& q:tips){
      for(int i=0;i<2;i++){
         P a=q.point+vec(i*1.67+q.seed)*q.r*3.57;
         blade(q.point,mix(q.point,a,.47)+P{2.,-1.74},a,q.r*1.29,i%2?jade:hunter,ink,.51);
      }
      blossom(q.point,q.r,q.seed,tintA,tintB);
   }
   for(int j=0;j<19;j++){
       double f=fract(timeL*(.39+.05*g.f())+g.f());
       P p=mix(a,l,g.f(.0,1.))+P{13.*sin(f*8+seed+j)+f*48.,f*158.};
       if(p.y>=18)continue;
       double angle=4.*sin(6.6*f+j);
       almond(p,1.87+.76*sin(j),.97+.47*cos(angle*4.2),angle,j%2?tintA:tintB,tint(tintB,carmine,.31),.33);
   }
}
inline void violetFan(P o,double r,double phi,C c,int seed){
    Place k(o,r,phi);Dice g(seed);
    for(int i=0;i<6;i++){
       auto a=vec(i*tau/6.+g.f(-.16,.14));
       P v=a.perp();
       Stroke p({0,0});p.B(a*.44-v*.161,a*.83-v*.69,a*.96-v*.25,6).Q(a*1.12+v*.17,a*.82+v*.42,5).Q(a*.37+v*.51,{0,0},5);
       paint(p,shade(c,g.f(.85,1.18)),tint(c,ink,.56),.042);
       for(int j=0;j<3;j++){
          P q=a*g.f(.49,.79)+v*g.f(-.22,.22);
          line(q*.33,q,tint(c,ivory,.54),.023);
       }
    }
    disk({0,0},.231,ochre,ink,.046);
    for(int j=0;j<7;j++){auto a=vec(j*tau/7.);disk(a*.254,.055,leaf,umber,.019);}
    disk({0,0},.138,umber);
}
inline void herbaceous(P o,double scale,int seed,C c){
   if(!visible(o,scale*113))return;
   Dice g(seed);Place k(o,scale,g.f(-.123,.18));
   double wave=breeze(o,seed),swish=backdraft(cam.center.x-o.x);
   int n=g.pick(5)+6;
   for(int j=0;j<n;j++){
       double a=mix(-1.,1.,(j+.23)/n);
       P t={a*g.f(36.,61.)+6.*wave+8.*swish,-g.f(46.,89.)+18.*abs(a)};
       P p={g.f(-4.,4.),0};
       P u={a*14.,-38.},v={t.x+g.f(-14.,9.),t.y+18.};
       Stroke stem(p);stem.B(u,v,t,12);pen(stem,ink,1.17);pen(stem,hunter,.61);
       for(int i=0;i<8;i++){
          P a=bez(p,u,v,t,.13+.103*i);
          auto e=vec(g.f(-1.02,.37))*g.f(8.,16.);if(i%2)e.x=-e.x;
          C col=i%2?0x307266:0x50804f;
          blade(a,a+e*.63+P{0,-4.},a+e,.43*length(e),col,hunter,.52);
          pen(Stroke(a).Q(a+e*.56+P{0,-3.1},a+e,5),shade(col,1.51),.34);
       }
       violetFan(t,g.f(4.1,9.11),g.f(0.,3.),g.p(.64)?c:(j%2?ivory:rose),seed+63*j);
   }
   leaflets({0,0},39,seed,0x176757,jade);
}
// Small pots brought up to the roof terrace at dusk. The plant stems pass
// behind the decorated mouth and remain attached in a gust.
inline void sherbetPot(P foot,double height,int seed,int type,bool lily=false){
    if(!visible(foot,height*6.2))return;
    Place b(foot,height/36.);
    constexpr C fired[]={0xb4523b,0x215a91,0x1d796b,0xae6c43,0x783452};
    C c=fired[type%5],edge=tint(c,ink,.65);
    double draft=1.33*sin(timeL+seed);
    ellipse({2.31,0},17.6,2.12,0xba9161);
    Stroke basin({-13.,-.81});
    basin.L({-9.2,-4.11}).B({-16.44,-7.32},{-21.13,-17.55},{-16.8,-25.43})
         .Q({-12.61,-31.8},{-15.7,-34.33}).L({15.7,-34.33})
         .Q({12.61,-31.8},{16.8,-25.43}).B({21.13,-17.55},{16.44,-7.32},{9.2,-4.11})
         .L({13.,-.81}).Q({0,1.77},{-13.,-.81});
    paint(basin,c,ink,.87);
    {
       Clip on(basin);
       for(int j=-2;j<=2;j++){
           double v=j*.4;
           P a={15.5*v,-31.6},b={9.32*v,-3.91};
           pen(Stroke(a).B({17.*v,-27.},{22.*v,-12.},b),shade(c,.77),.69);
       }
       for(int j=0;j<2;j++){
           double y=j?-9.12:-25.6;
           auto loop=Stroke({-19.22,y}).Q({0,y+3.31},{19.22,y});
           pen(loop,ink,4.2);pen(loop,gold,3.);pen(loop,ivory,.87);
       }
       for(int j=-2;j<=2;j++){
           P p={j*7.47,-15.65-.27*j*j};
           if(type%2)lotus(p,4.11,0,pink,leaf,glint,false);
           else floret(p,3.49,ivory,gold,7,edge,.43*j);
       }
       line({-11.,-3.} ,{11.,-3.},old,1.43);
    }
    ellipse({0,-34.},18.1,4.01,gold,ink,.91);
    ellipse({0,-34.},16.5,2.99,0x3a3726,umber,.57);
    P p={0.,-34.18};
    if(lily)iris(p,83.+draft,seed,plum);
    else eglantine(p,53.+17.*rnd(seed,7),seed,type%3==0?pink:type%3==1?0xb53751:0xffdba8);
    arc({0,-34.},{18.,0},{0,4.21},0,pi,ink,4.,14);
    arc({0,-34.},{18.,0},{0,4.21},0,pi,leaf,2.6,14);
    arc({0,-34.},{18.,0},{0,3.81},.57,2.56,white,.81,9);
}
}
