#pragma once
#include "riverline.hpp"
namespace shore::air {
// A last scrap of high cloud blows against the wind below. The strokes
// turn in on themselves at the lip and thin to hairlines as they unravel.
inline void fanOfCloud(P p,double size,double t){
   if(!bounds(p.x-size*10.6,p.y-size*2.04,p.x+size*10.67,p.y+1.69*size))return;
   Place bank(p,P{size*(1.088+.013*sin(t*.069)),size*.007},
                P{size*(.08+.059*sin(t*.117)),size*.923});
   const C pear=0xffedbe,nacre=0xfff6d9,ice=0xe2efdb,
           sky=0x6b9c9c,cool=0x9ec8c6,haze=0xcad7bc,shadow=0x779f9f;
   auto trace=[&](Stroke path,C col,double height,double density){
        Opacity o(density);
        int n=int(path.p.size());if(n<4)return;
        Stroke a,b;
        for(int i=0;i<=n/3;++i)a.L(path.p[i]);
        for(int i=n/3;i<n;++i)b.L(path.p[i]);
        taper(a,col,height*.12,height);
        taper(b,col,height,height*.024);
   };
   Stroke crest({-9.74,.328});
   crest.B({-9.1,.343},{-8.519,.28},{-7.87,.309})
        .B({-6.48,.354},{-6.46,.147},{-5.71,.187})
        .B({-5.04,.231},{-5.39,-.023},{-4.73,.012})
        .B({-4.36,-.133},{-4.16,-.153},{-3.83,-.099})
        .B({-3.51,-.207},{-3.28,-.407},{-3.01,-.307})
        .B({-2.91,-.401},{-2.72,-.517},{-2.43,-.487})
        .B({-2.06,-.96},{-1.699,-.841},{-1.407,-.84})
        .B({-.957,-1.372},{-.226,-1.332},{.154,-1.043})
        .B({.559,-1.229},{.86,-.99},{1.133,-.763})
        .B({1.353,-.791},{1.571,-.641},{1.607,-.516})
        .B({2.024,-.59},{2.176,-.373},{2.312,-.19})
        .B({2.693,-.328},{3.216,-.183},{3.69,.059})
        .B({4.227,.189},{4.649,.111},{5.147,.134})
        .B({6.373,.181},{7.643,.113},{9.73,.312});
   auto lower=crest;
   lower.B({8.587,.28},{6.08,.318},{4.68,.34})
        .B({4.42,.43},{3.72,.409},{3.53,.42})
        .B({2.624,.36},{1.626,.751},{.741,.471})
        .B({1.021,.737},{1.652,.741},{2.353,.737})
        .B({1.191,.941},{-.221,.364},{-1.213,.412})
        .B({-2.334,.472},{-3.168,.319},{-4.746,.351})
        .B({-6.36,.394},{-8.84,.407},{-9.74,.328});
   {Opacity white(.807);paint(lower,ice);}
   {
      Clip inside(lower);
      Stroke core;
      for(P q:crest.p){
         double x=q.x,y=q.y;
         core.L({x*.941+.081,.617*y+.143+.067*sin(x*1.68-.97)});
      }
      core.L({11.,2.}).L({-10.,2.});
      {Opacity o(.532);paint(core,cool);}
      Stroke core2;
      for(P q:crest.p){
         double x=q.x,y=q.y;
         core2.L({x*.907-.104,.476*y+.342+.073*sin(x*1.721+.241)});
      }
      core2.L({11.,2.}).L({-10.,2.});
      {Opacity o(.381);paint(core2,haze);}
      Opacity glimmer(.447);
      blade({-4.351,.297},{-1.441,-.041},{2.667,.581},.277,pear);
      blade({.418,.993},{-1.48,.399},{4.47,.426},.214,shadow);
   }
   trace(crest,nacre,.056,.829);
   trace(offset(crest,{.0,-.036}),pear,.027,.528);
   // The light winds into the cloud like a wave breaking in the air.
   trace(Stroke({-4.94,.226}).B({-2.29,.396},{-2.364,-.536},{-.978,-.709})
         .B({.075,-.84},{.006,-.301},{-.331,-.303})
         .B({-.526,-.303},{-.501,-.479},{-.349,-.477}),
         nacre,.109,.849);
   trace(Stroke({-2.102,-.117}).B({-1.962,-.421},{-1.022,-.714},{-.716,-.59})
         .B({-.337,-.541},{-.669,-.223},{-.754,-.443}),cool,.061,.653);
   trace(Stroke({-.076,-1.073}).B({.514,-.798},{.719,-.381},{1.41,-.352})
         .B({2.69,-.349},{1.344,.096},{4.817,.142}),nacre,.092,.713);
   trace(Stroke({-6.748,.627}).B({-5.471,.663},{-3.494,.244},{-2.039,.459})
         .B({-.421,.714},{.864,.908},{1.696,.879}),pear,.057,.796);
   trace(Stroke({2.173,.063}).Q({3.577,.337},{5.007,.264})
         .Q({6.794,.14},{8.767,.364}),nacre,.044,.911);
   trace(Stroke({-7.427,.414}).Q({-6.817,.217},{-5.679,.324})
         .Q({-3.487,.527},{-2.461,.607}),sky,.026,.653);
   for(int j=0;j<19;j++){
      double x=mix(-7.73,5.512,rnd(981,j)),y=.17+.457*rnd(776,j);
      double w=.257+1.49*rnd(1129,j);
      Opacity skirr(.173+.297*rnd(71,j));
      blade({x,y},{x+w*.293,y+.104*cos(j*3.716)},{x+w,y+.01},.032+.06*rnd(301,j),j%4==1?sky:nacre);
   }
}
}
