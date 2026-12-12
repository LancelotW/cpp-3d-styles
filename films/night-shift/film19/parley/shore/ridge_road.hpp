#pragma once
#include "footpaths.hpp"
#include "roads.hpp"
namespace shore::ridgeRoad {
using namespace ford;
using namespace courtArt;
// Tiny outposts of the two kingdoms. At this height the towers are quiet
// white and the trees and the houses are nearly the same size.
inline void hillVillage(P p,double scale,double lift,int id,const Paint&base,int n,bool lookout){
   if(!visible(p,(n*.739+1.53)*scale))return;
   Place hamlet(p,scale);
   auto distant=base.mist(.161,0xb5ba91);
   slopes(n,lift,id,distant);
   auto green=woods::neem.veil(.377);
   Dice clusters(id*438);
   double lean=lift,a=-.5*n*.76;
   auto seat=[&](double x){
      return P{x,lean*x+.076*cos(x*2.32+id)};
   };
   for(int j=-1;j<n+2;j++){
       double x=a+.721*j;
       P foot=seat(x)+P{0.,-.39+.121*cos(id+j*.657)};
       auto g=woods::hue(j+id).veil(.384);
       weald::seedling(foot,clusters.f(.967,1.59),clusters.f(.69,1.07),id+j,g);
   }
   {Opacity shadow(.41);blade(seat(a-.93),seat(-.166)+P{0.,.093},seat(-a+1.23),.463,green.deep);}
   for(int j=0;j<n;j++){
       int seed=id*11+56*j;
       double x=a+.743*j;
       P bottom=seat(x)+P{.066,.079*cos(j*.713)};
       double w=clusters.f(.71,1.013),h=clusters.f(.514,.873),d=clusters.f(.136,.271);
       Paint g=lime(distant,seed,.341);
       if(screen(w)<5.7){
           rect(bottom.x-w*.48,bottom.y-h,.96*w,h,g.wall);
           paint({bottom+P{w*.468,0.},bottom+P{w*.687,-.09},bottom+P{w*.687,-h-.09},bottom+P{w*.468,-h}},g.earth);
           line(bottom+P{-w*.507,-h},bottom+P{w*.621,-h},g.plaster,h*.157);
           if(screen(w)>=2.1)line(bottom,bottom-P{0.,.427*h},g.deep,.193*w);
       }else{
           corner(bottom,w,h,d,.32,seed,g);
           onyx(bottom+P{.131*w,-.03*h},.214*w,.512*h,g,j+id);
           onyx(bottom+P{-.257*w,-.36*h},.15*w,.237*h,g,seed);
           plinth(bottom-P{0.,h*.961},1.11*w,h*.136,g);
           if(j%3==2)Dome{bottom-P{.133,h*1.133},w*.51,w*.277,1,g}.draw();
       }
   }
   double x=-.114*n;
   if(lookout){
       P f=seat(x);
       Paint white=ivory(distant,.61);
       if(screen(1.)>4.29){
           Bastion{f,.968,1.489,id+413,distant}.paintStone(1);
           pavilion(f-P{0.,1.521},.769,.57,id+71,white,id%3,2,true);
       }else{
           rect(f.x-.39,f.y-1.731,.78,1.82,distant.base);
           ellipse(f-P{0.,1.802},.552,.434,white.plaster);
           line(f-P{0.,1.621},f-P{0.,2.547},white.fillet,.083);
       }
   }
   weald::seedling(seat(-a-.431),1.292,.266,id,green);
   weald::seedling(seat(-a+.041),.968,.197,id+71,green);
   weald::thicket(seat(a+.42),1.23,.477,.13,id+7,green);
}
inline void beyond(const View&v){
    if(v.calf||v.top()>v.waterY(8700.)+523.)return;
    auto site=[&](double x,double z,double h,double width,int n,int id,int side,bool look,double slope){
        P p=v.project(x,-h*countrySide::reveal(v),z);
        double s=v.scale(z)*width;
        if(!v.sees(p,s*(1.473+n*.741)))return;
        Paint g=fired(v,side,z,.441,.183);
        hillVillage(p,s,slope,id,g,n,look);
    };
    site(-13670,12250,1531,196.,9,713,RED,true,-.037);
    site(-10733,10381,991,187.,7,381,RED,false,-.053);
    site(-13120,15171,1897,159.,5,427,RED,true,.131);
    site(-8031,13280,824,168.,6,197,RED,true,-.131);
    site(-5622,15630,913,131.,5,713,RED,false,.027);
    site(-2290,14387,418,91.,8,141,RED,true,.167);
    site(735.,13538.,401.,151.,6,43,BLUE,true,-.066);
    site(2737.,10391.,541.,144.,8,181,BLUE,true,.071);
    site(2484.,12441.,831.,111.,5,186,BLUE,false,-.061);
    site(5700.,13494.,1638.,167.,9,147,BLUE,false,-.193);
    site(15287.,8401.,1226.,218.,9,583,BLUE,true,.109);
}
inline void farTrack(const View&v){
   if(v.right()<3820.||v.calf||v.top()>v.waterY(5200.)+549.)return;
   // On a precipitous road it is the undercut, widening in each hollow,
   // which tells the eye how far it stands above the cleft.
   struct Side{P top,foot,base;};
   auto cut=[&](double d,int side){
       double width=roadArt::width(d);
       auto q=post(v,d,side*(width+43.));
       double deep=step(11460.,15330.,d);
       double h0=q.scale*roadArt::foundation(d);
       double h1=(131.+209.*(.46+.52*countrySide::rustle(d*.0028,19)))*v.scale(q.z);
       double h=mix(h0,h1,.79*deep);
       double shift=h*(.186+.187*countrySide::rustle(d*.0019,672));
       return Side{q.foot,q.foot+P{shift*.231,h*.499},q.foot+P{shift,h}};
   };
   for(int s:{-1,1}){
       double end=roadLength();
       Side a=cut(end,s);
       for(int j=1;j<490;j++){
           double d=mix(end,11240.,j/489.);
           Side b=cut(d,s);
           if((b.top.x-a.top.x)*s>.03&&v.sees(a.top,465.)){
              double lift=step(11440.,14680.,d);
              double fog=.2+.35*step(10890.,24633.,d);
              C soil=tint(0x804021,0xb4b16e,fog);
              C skin=tint(0xb9753e,0xcfac65,fog);
              C cool=tint(0x52442c,0x88904a,fog);
              C foot=tint(0x67402f,0xa69542,fog);
              {
                  Opacity shadow(.59*lift);
                  swatch(a.top,b.top,b.foot,a.foot,skin,skin,soil,soil);
                  swatch(a.foot,b.foot,b.base,a.base,soil,soil,cool,foot);
              }
              if(j%4==0){
                 double x=.126+.644*rnd(j,5);
                 P p=mix(a.top,b.top,x);
                 P q=mix(a.base,b.base,x);
                 Opacity stone(.46*lift);
                 blade(p,mix(p,q,.42)+P{.0,3.71},q,7.1*v.scale(5810.),cool);
              }
           }
           a=b;
       }
   }
}
inline void verge(const View&v){
    if(v.right()<3303.||v.top()>v.waterY(2307.)+322.||v.calf)return;
    // Thin scrub, broken stone and the occasional cypress border the
    // column. Trees thin out where the two sharpest turns have been cut.
    for(int i=0;i<231;i++){
       int seed=1951*i+19827;
       Dice D(seed);
       double d=roadLength()-D.f(-57.,54.)-i*66.;
       double sh=step(11277.,24401.,d);
       int s=D.p(.51)?1:-1;
       double inset=D.f(137.,1009.)/track::reduce(d);
       double half=roadArt::width(d);
       auto u=post(v,d,s*(half+inset*.744));
       double scale0=v.scale(u.z);
       double size=scale0*D.f(23.,187.)*(.991-.47*sh);
       if(!v.sees(u.foot,size*3.03))continue;
       auto g=woods::hue(seed).veil(.169+.31*sh,0xb7b475);
       double h=D.f(.053,.139);
       P p=u.foot+P{h*size,(s==-1?1.:-1.)*size*.23};
       if(i%9==1||i%13==3){
          weald::thicket(p,size*1.917,size*.777,.17*sin(i*2.42),seed,g);
       }else if(i%4==1){
          weald::seedling(p,size*1.236,.291,seed,g);
       }else if(i%5==0||i%11==3){
          banks::rock(p,size*.911,.517,seed,0xa7824b,0x725731,0xe5bb68);
          weald::seedling(p+P{size*.31,-size*.09},size*.91,.653,seed,g,false);
       }else {
          weald::seedling(p,size,D.f(.591,1.33),seed,g,i%3==1);
       }
    }
    farTrack(v);
}
inline void upperRoad(const View&v){
   if(v.right()<3531.||v.calf||v.top()>v.waterY(5190.)+416.)return;
   // The azure line begins far up in a pass, below a tiny gatehouse.
   auto settlement=[&](double d,double side,double size,int n,int id,double lift=0.){
       auto q=post(v,d,side/track::reduce(d));
       double scale=v.scale(q.z)*size;
       Paint g=fired(v,BLUE,q.z,.286,.189);
       hillVillage(q.foot,scale,lift,id,g,n,true);
   };
   settlement(13710.,-888.,139.,7,159,-.111);
   settlement(17110.,-639.,121.,5,316,.051);
   settlement(18310.,-919.,81.,6,72,-.044);
   settlement(22490.,1307.,139.,7,58,.106);
   settlement(roadLength(),-186.,106.,7,63,.11);
}
inline void sentry(const View&v){
   if(v.calf||v.right()<4591.)return;
   auto p=post(v,roadLength());
   double s=p.scale;
   if(!v.sees(p.foot,s*1931.))return;
   Place outpost(p.foot,s);
   Paint g=fired(v,BLUE,p.z,.41,.147);
   for(int k:{-1,1})Bastion{{676.*k,101.},476.,901.,861+k,g}.paintStone(1);
   auto opening=arch({0.,10.},431.,693.,0);
   opening.L({469.,11.}).L({469.,-816.}).L({-468.,-816.}).L({-468.,11.});
   paint(opening,g.wall,g.ink,17.);
   plinth({0.,-804.},1017.,141.,g);
   pavilion({0.,-943.},713.,457.,94,ivory(g,.56),1,2,false);
}
}
