#pragma once
#include "figs.hpp"
namespace shore::wild {
// The same bend, years earlier. An uncut bank and a shallow reed-grown
// inlet occupy the site of the palace garden. Each screen-space point
// along the mud edge has a persistent address incised into the bend.
inline double inlet(double x){
   constexpr P bends[]={{-2600.,2310.},{-1560.,2670.},{-1113.,2820.},{-931.,3210.},{-724.,3391.},
       {-618.,3350.},{-554.,3547.},{-428.,4117.},{-303.,4220.},{-181.,4536.},{-103.,4678.},{26.,4704.},
       {141.,4941.},{236.,5259.},{282.,5816.},{327.,6554.},{402.,6774.},{461.,6431.},{547.,5660.},
       {596.,4770.},{663.,4514.},{740.,3936.},{861.,3561.},{1067.,3506.},{1520.,3017.},{2710.,2880.}};
   constexpr int n=sizeof bends/sizeof *bends;
   int i=1;while(i<n-3&&bends[i+1].x<x)i++;
   P a=bends[i-1],b=bends[i],c=bends[i+1],d=bends[i+2];
   double dx=c.x-b.x;
   double a1=dx*(c.y-a.y)/(c.x-a.x),a2=dx*(d.y-b.y)/(d.x-b.x);
   double u=sat((x-b.x)/dx);
   double z=mix(b.y,c.y,sm(u))+u*(1.-u)*(a1*(1.-u)-a2*u);
   return z+34.*sin(x*.053+.87)+19.*sin(.121*x+.7*sin(.034*x))+6.7*cos(.299*x+.427);
}
struct ShorePoint {
    const View&v;
    double x,z,k,light;
    P p;
    ShorePoint(const View& v_,double x_):v(v_),x(x_),z(inlet(x)),k(v.scale(z)){
        p=v.project(x,0,z);
        double shoreLight=.6*step(-780.,224.,x)*step(796.,371.,x);
        light=sat(.149+shoreLight+.212*step(4970.,6630.,z)+.054*sin(x*.031));
    }
    P at(double dx=0.,double height=0.)const{return p+P{dx,-height}*k;}
};
inline void basin(const View& v){
    if(v.top()>v.waterY(2650.)+156.){
       rect(v.left()-3.,v.top()-3.,v.span+6.,v.height()+6.,0x4e9285);return;
    }
    // A brushful of mint behind the farthest shallows, with no hard
    // meeting between the colour of the water and the upstream mist.
    double y=v.waterY(6431.);
    C bottom=0x548f7e;
    C top=0xa8c6a3;
    double w=v.right()+6.,x=v.left()-6.;
    double a=min(y-1.,v.top()-4.),b=max(v.bottom()+3.,y+1.);
    swatch({x,a},{w,a},{w,y},{x,y},0x8bb68e,0xbdd4a1,top,top);
    swatch({x,y},{w,y},{w,b},{x,b},top,top,bottom,bottom);
}
struct Bank {
   const View&v;
   double x0=-1310.,x1=1340.;
   bool seen()const{return v.top()<v.waterY(2230.)+143.;}
   // The luminous gap narrows upwards between two vast trees. The matte
   // is painted all the way to the deckle to keep the oblique rise alive.
   void coat()const {
      struct Edge {
          P p[12];
          C c[12];
      };
      auto at=[&](double x){
          ShorePoint b{v,x}; Edge e;
          double s=b.light;
          double corr=.511*cos(x*.159)+.39*sin(x*.021)+.19*sin(x*.339);
          double bump=.51*sin(x*.109)+.441*cos(.273*x)+.26*cos(x*.71);
          double patch=.60*sin(x*.014)+.36*cos(x*.031-2.71)+.17*sin(x*.092);
          double sunbeam=step(-343.,264.,x)*step(714.,397.,x);
          double fringe=3.8+1.74*bump;
          double h=7.3+1.5*bump+1.26*corr;
          auto q=[&](double dy){return b.at(0.,dy);};
          e.p[0]=q(.0);
          e.p[1]=q(.71+.33*bump);
          e.p[2]=q(2.19+1.21*bump);
          e.p[3]=q(fringe);
          e.p[4]=q(h);
          e.p[5]=q(13.3+2.72*corr);
          e.p[6]=q(21.7+5.93*patch);
          e.p[7]=q(52.+7.8*corr+6.91*patch);
          e.p[8]=q(114.+17.*patch);
          e.p[9]=q(239.+14.*patch);
          e.p[10]=q(437.+41.*patch);
          e.p[11]=q(1077.);
          auto m=[&](C c){return shade(c,1.+.093*corr);};
          e.c[0]=m(tint(0xb4c585,0xe9eaba,s));
          e.c[1]=m(tint(0x305547,0xb0c491,s));
          e.c[2]=m(tint(0x1a302a,0x516242,s));
          e.c[3]=m(tint(0x433421,0xaf8647,s));
          e.c[4]=m(tint(0x92582a,0xeeb65d,s));
          e.c[5]=m(tint(0x595029,0xd5ab4c,s));
          e.c[6]=m(tint(0x1e4932,0x9ca949,s));
          e.c[7]=shade(tint(0x123c39,0xadc463,s),1.+.043*patch);
          e.c[8]=shade(tint(0x1c5646,0x9fbb71,sunbeam),1.+.051*patch);
          e.c[9]=shade(tint(0x367554,0xc7d384,sunbeam),1.+.037*patch);
          e.c[10]=shade(tint(0x789e6c,0xffe8ab,sunbeam),1.+.021*patch);
          e.c[11]=0x92c3a8;
          return e;
      };
      Edge a=at(x0);
      for(double x=x0+3.5;x<=x1;x+=3.5){
          Edge b=at(x);
          if(b.p[0].x+51.>=v.left()&&b.p[0].x-51.<=v.right()&&b.p[0].y+5.>=v.top()){
             for(int j=0;j<11;j++){
                if(std::max(a.p[j].y,b.p[j].y)<v.top()-2.)break;
                swatch(a.p[j],b.p[j],b.p[j+1],a.p[j+1],a.c[j],b.c[j],b.c[j+1],a.c[j+1]);
             }
          }
          a=b;
      }
   }
   void brokenShadow()const{
      for(int j=0;j<94;j++){
          int seed=8914+j;
          Dice d(seed);
          double x=-1013.+j*21.71+d.f(-12.,9.);
          ShorePoint b{v,x};
          double w=d.f(37.,139.)*b.k;
          double h=w*d.f(.097,.339);
          if(!v.sees(b.p,1.38*w))continue;
          double air=(.391-.144*b.light)*step(.031,.061,v.pitch);
          for(int layer=0;layer<2;layer++){
             C c=tint(layer?0x104b44:0x0b5147,0x51825c,b.light);
             Opacity shadow(air*(layer?.68:.367));
             double n=sin(v.t*.771+seed*1.617);
             blade(b.p+P{-w*.98,-h*.1},b.p+P{w*(.17+.091*n),h*.416},b.p+P{w*.84,h*.031},h*(layer?.76:1.43),c);
          }
          for(int k=0;k<5;k++){
             double f=d.f(.026,1.147);
             double day=sin(v.t*d.f(.57,1.321)+seed*.31+k*9.);
             P p=b.p+P{d.f(-.72,.61)*w+.083*w*day,h*f};
             double span=d.f(.039,.517)*w;
             {Opacity line(.247+.156*day);
             blade(p-P{span*.74,0},p+P{span*.077,-.021*span},p+P{span*.743,.17},
                d.f(.17,1.283),d.p(.337)?0xe2e1ad:0x20544d);}
          }
      }
   }
   void valley()const{
      double y=v.waterY(6741.);
      if(v.top()>y+42.)return;
      // Four folds of distant forest. A thin wash of light between them
      // makes a window among the dark leaves without an exposed horizon.
      for(int layer=0;layer<4;layer++){
         int seed=layer*2881+173;
         double depth=13360.-layer*1014.;
         double k=v.scale(depth);
         auto at=[&](double x,double amount=1.){
            double a=x*.00391;
            double h=(108.+32.*layer+73.*cos(a*1.71+seed)+71.*sin(a*.91-4.81*layer)
                +11.*cos(6.173*a+seed)+23.*sin(2.911*a+seed))*(1.-.082*layer);
            double lift=216.-64.*layer;
            P p=v.project(x,0.,depth);
            p.y=y-k*(h*amount+lift)+7.31*sin(a*11.71+layer)+2.1*sin(a*47.+layer);
            return p;
         };
         C far=layer==0?0xc1cd92:layer==1?0xa8be80:layer==2?0x7ca873:0x548e66;
         C bottom=layer==0?0xede2a3:layer==1?0xc4ce88:layer==2?0xa1bc79:0x8baa69;
         P p=at(-1214.);
         for(double x=-1203.;x<1580.;x+=11.){
             P q=at(x);
             if(q.x>v.left()-7.&&p.x<v.right()+7.&&p.y<y){
                swatch(p,q,{q.x,y+17.},{p.x,y+17.},far,far,bottom,bottom);
             }
             p=q;
         }
         copse(layer,at,k);
      }
      // A pale strip of yellow sky lights the back of the glade.
      P lamp=v.project(339.,-412.,8920.);
      lamp.y=y-231.;
      for(int j=10;j>0;j--){
          Opacity veil(.031); double r=58.+22.*j;
          ellipse(lamp,r,r*1.33,0xffe59c);
      }
   }
   template<typename F>void copse(int layer,const F& hill,double k)const{
      const C air=layer%2?0xd4d493:0xc7d39e;
      for(int j=0;j<43;j++){
         int seed=872+7321*layer+j*147;
         Dice d(seed);
         P p=hill(-814.+d.f(-23.,27.)+j*49.);
         double w=k*d.f(22.,64.);
         if(!v.sees(p,w*2.))continue;
         double stem=d.f(.437,1.477);
         auto g=woods::hue(seed).veil(.826-.106*layer,air);
         banks::coppice(p+P{0.,.34*w},w*1.21,w*stem,seed,g);
         if(d.p(.137))woods::spindle(p+P{0.,.24*w},w*d.f(1.271,2.184),.137,seed+51,g);
      }
   }
   void farGrove()const{
      if(v.top()>v.waterY(3360.)+39.)return;
      // Across the inlet small sunlit feet of trees emerge from three
      // layers of shadow. The high palms keep the sliver of sky open.
      for(int j=0;j<22;j++){
         int seed=8172+j*927;
         Dice d(seed);
         double x=-917.+j*91.+d.f(-39.,26.);
         ShorePoint b{v,x};
         double high=d.f(89.,297.)*(1.-.371*b.light);
         P foot=b.at(0.,d.f(28.,79.));
         double haze=sat(.17+.51*b.light+.039*sin(j));
         auto g=(j%4==0?cool:j%4==1?iron:j%4==2?sap:jadeShade).veil(haze,0xc8d680);
         if(!v.sees(foot,high*b.k*1.81))continue;
         woods::tree(foot,high*b.k,d.f(.66,1.136),seed,g,d.f(-.023,.069),.571);
      }
      for(auto [x,h,id,t]:{std::tuple{-464.,336.,352,.17},std::tuple{-138.,231.,9943,-.082},
          std::tuple{121.,308.,137,-.076},std::tuple{173.,264.,381,.161},std::tuple{456.,312.,417,-.147},
          std::tuple{491.,282.,748,.217},std::tuple{779.,461.,9164,-.273}}){
         ShorePoint b{v,x};
         auto g=palm.veil(.22+.433*b.light,0xcad787);
         P foot=b.at(0.,27.);
         if(id%2)woods::dateTree(foot,b.k*h,id,g,t,.83);
         else woods::fanTree(foot,b.k*h,id,g,t,.861);
      }
      for(int j=0;j<31;j++){
         int id=7323+41*j;
         Dice d(id);
         double x=-914.+j*61.+d.f(-12.,16.);
         ShorePoint b{v,x};
         double w=d.f(43.,144.)*b.k*(1.-.371*b.light);
         P p=b.at(0.,d.f(12.,24.));
         if(!v.sees(p,1.63*w))continue;
         auto g=(j%3==1?jadeShade:j%2?sap:star).veil(.057+.346*b.light,0xc6cd7e);
         banks::shrub(p,w,id,g);
      }
   }
   void shadeTrees()const{
      for(auto [x,h,id]:{std::tuple{-848.,241.,717},std::tuple{-518.,168.,639},std::tuple{-291.,174.,1227},std::tuple{-244.,136.,462},std::tuple{397.,95.,1541},std::tuple{617.,113.,981},std::tuple{788.,166.,1359}}){
         ShorePoint b{v,x};
         auto green=(id%2?fern:jadeShade).veil(.036+.211*b.light,0xbccc6e);
         canes(b.at(0.,14.),h*b.k,id,green,id%2?11:6);
      }
      {
         ShorePoint b{v,728.};
         figTree(b.at(0.,8.),b.k);
      }
      {
         ShorePoint b{v,-654.};
         ochreTree(b.at(0.,9.),b.k);
      }
      for(auto [x,h,id]:{std::tuple{-779.,211.,8342},std::tuple{-536.,117.,973},std::tuple{-471.,76.,737},std::tuple{-399.,91.,644},std::tuple{-138.,64.,317},std::tuple{97.,59.,641},std::tuple{571.,118.,762},std::tuple{624.,84.,318},std::tuple{805.,171.,69}}){
         ShorePoint b{v,x};
         auto green=(id%2?sap:jadeShade).veil(.036+.211*b.light,0xd2d587);
         plantain(b.at(0.,4.),h*b.k,id,green);
      }
   }
   void loam()const{
      for(int j=0;j<163;j++){
          int id=1454+j*123;
          Dice d(id);
          double x=-1051.+j*13.37+d.f(-5.,6.);
          ShorePoint b{v,x};
          if(!v.sees(b.p,155.))continue;
          double reach=1.2-.57*b.light;
          double bush=37.+26.*sin(x*.027)+11.*sin(.036*x+1.43);
          const auto& g=j%8==1?star:j%9==2?cinnabar:j%2?fern:cool;
          Grove wood=g.veil(.051+b.light*.259,0xc8d379);
          if(d.p(.347)){
             double r=d.f(.34,1.32)*bush*reach;
             woods::crown(b.at(-4.,.43*r+4.),r*b.k,.317*sin(j*1.597),id,wood,.94,d.f(.236,.691));
          }
          if(d.p(.244))epiphyte(b.at(0.,d.f(.0,9.)),d.f(21.,43.)*b.k*reach,id,wood);
          if(d.p(.74))banks::rushes(b.at(0.,d.f(2.,7.)),d.f(12.,36.)*b.k*reach,id,.733,wood,5+d.pick(7));
          int n=1+d.pick(4);
          for(int i=0;i<n;i++){
             int seed=id+9923*i;
             double r=d.f(2.,13.)*reach;
             P q=b.at(d.f(-9.,11.),d.f(-4.,6.));
             double f=d.f();
             C stone=tint(0x615239,0xc69752,f);
             C light=tint(0xa78844,0xe1cb74,f);
             C dark=tint(0x302e27,0x5f502d,f);
             {Opacity low(.49);ellipse(q+P{r*.127,r*.122},r*1.17,r*.192,0x1a3e35);}
             banks::rock(q,r*b.k,d.f(.27,.76),seed,stone,dark,light);
          }
          if(d.p(.32))golden::spray(b.at(0.,d.f(2.,11.)),b.k*d.f(13.,36.),d.f(-2.991,-.147),id,wood,.742);
          double sun=sin(.891*v.t+.713*id);
          if(d.p(.72)){
              P q=b.at(d.f(-3.,6.),d.f(-6.,.02));
              double r=(.84+.21*sun)*b.k*d.f(6.,23.);
              Opacity light(.53+.41*sun);
              blade(q-P{.846*r,.011*r},q+P{.076*r,-.041*r},q+P{r,0},d.f(.35,1.53),d.p(.18)?glisterWhite:0xe5e6ad);
          }
      }
   }
   void draw()const{
       if(!seen())return;
       brokenShadow();
       coat();
       // Distant plants are bounded at the water. The airborne and rooted
       // foreground is drawn over that edge, with feet in the water.
       Stroke lip({-3017.,-1841.});
       for(double x=x0;x<x1;x+=7.){ShorePoint b{v,x};lip.L(b.p+P{0.,-.16});}
       lip.L({2294.,-1841.});
       {
          Clip dry(lip);
          valley();farGrove();
       }
       shadeTrees();
       loam();
   }
};
}
