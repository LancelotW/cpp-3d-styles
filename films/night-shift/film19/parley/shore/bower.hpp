#pragma once
#include <tuple>
#include "cassia.hpp"
#include "riverside.hpp"
#include "palm.hpp"
namespace shore::wild {
using namespace ford;
using woods::Grove;
using golden::Bough;
constexpr Grove cool{0x1a2927,0x775234,0x0b3332,0x104537,0x2c6144,0x80a04e,0xd8ce65,0};
constexpr Grove jadeShade{0x1c2a29,0x67462f,0x0e3535,0x11493d,0x18604e,0x579556,0x9dc955,0};
constexpr Grove sap{0x272627,0x6f4426,0x113728,0x205532,0x3f7737,0x85aa3e,0xd7d555,0};
constexpr Grove palm{0x212725,0x69452b,0x0c2d30,0x133e39,0x1f5a41,0x739039,0xd7c445,0xee9028};
constexpr Grove iron{0x232727,0x80532f,0x13362a,0x254c32,0x436a3b,0x739541,0xd7ba66,0xce4540};
constexpr Grove fern{0x213426,0x875628,0x0e3f3b,0x21573b,0x397b41,0x93b242,0xd7d65a,0};
constexpr Grove cinnabar{0x292527,0x7b452b,0x10392e,0x1b5131,0x2d7437,0x78983a,0xc6c440,0xd13e2c};
constexpr Grove star{0x1b2525,0x77482b,0x0e3333,0x164c3c,0x2c7245,0x74a449,0xc8cf6a,0xffebbc};
// Soft vortices in the canopy have a much longer period than an individual
// leaf. The extra breath halfway through the play is the one that brings
// pollen down over the pool.
inline double gust(double t,double phase){
    double shake=step(130.31,133.84,t)*step(138.21,134.34,t);
    return .46*woods::breath(t*.631,.37+phase*.037)+.19*sin(t*1.314+phase)
         +shake*(.341+.41*sin(t*3.57+phase*.44));
}
inline P wind(P p,double strength,int phase){return p+P{gust(timeL,phase+.0091*p.x+.0047*p.y),.273*gust(timeL,phase*1.13+.007*p.x)}*strength;}
// A liana is pinned at each end. At the low point it carries a turn of
// coiled vine and pairs of small heart-shaped leaves.
inline void creeper(const Bough& vine,double width,int seed,const Grove&g,double fresh=1.){
   if(!visible(mix(vine.a,vine.d,.5),(vine.a-vine.d).len()+length(vine.c-vine.d)+56.))return;
   Stroke rope=vine.stroke(21);
   pen(rope,g.line,width*1.397);
   pen(offset(rope,{-.131*width,-.071*width}),tint(g.bark,g.sun,.43),width*.634);
   Dice d(uint32_t(seed)*157u+9u);
   int count=9+d.pick(12);
   for(int k=0;k<count;k++){
       double f=(k+d.f(.05,.88))/count;
       P o=vine.at(f),axis=vine.slope(f);
       double a=d.f(-1.02,1.02)+.19*woods::breath(timeL*1.229,k+seed);
       P dir=spin(P{.16*axis.x,.963},a);
       double reach=d.f(5.,17.)*fresh;
       P p=o+dir*(reach*.42);
       line(o,p,g.sun,.091*reach);
       int j=seed+733*k;
       golden::leaflet(p,p+dir*reach,reach*d.f(.216,.376),j,g,d.f(.26,.92));
       if(d.p(.417)){
          P mate=spin(dir,1.31);
          golden::leaflet(p,p+mate*reach*.813,reach*.197,j+37,g,d.f(.24,.63));
       }
       if(d.p(.169)){
          P q=vine.at(.981*f)+P{.078,1.}*reach;
          P dx=vec(d.f(-.16,.16));
          Stroke curl(o);
          curl.Q(q+P{-.91,-.203}*reach,q,7).A(q+P{0.,-.33*reach},dx*(-.29*reach),{0.,.33*reach},pi*.5,pi*1.99,14);
          taper(curl,tint(g.light,g.green,.61),reach*.071,reach*.012);
       }
   }
}
inline void tassel(P p,double h,int id,double width,const Grove& g,bool wet=false){
   if(!bounds(p.x-.29*h,p.y-.02*h,p.x+.31*h,p.y+1.12*h))return;
   Dice d(uint32_t(id)*37u+93u);
   int n=2+d.pick(4);
   for(int j=0;j<n;j++){
       double w=width*d.f(.18,.77),r=h*(j==0?1.:d.f(.341,.897));
       P base=p+P{width*d.f(-1.13,1.31),.0};
       double pull=wet&&j==0?.017:.081;
       double wind=pull*gust(timeL*1.137,id+.741*j);
       P down=base+P{wind+.057*sin(id+156*j),1.}*r;
       Stroke fiber;
       int m=19;
       for(int k=0;k<=m;k++){
           double u=double(k)/m;
           double knot=.043*r*sin(pi*u)*(sin(4.*u+id)+.223*cos(12.51*u+id+j)+wind*.81);
           P o=mix(base,down,u)+P{knot+.332*w*sin(16.*u+id*2.311),.31*w*cos(13.*u+id)};
           fiber.L(o);
       }
       taper(fiber,g.line,w*1.28,w*.041);
       taper(offset(fiber,{-w*.147,.0}),tint(g.bark,g.sun,.21),w*.684,w*.023);
       if(j==1&&screen(h)>22.){
           for(int k=0;k<4;k++){
               double a=2.+(m-5)*d.f();
               P q=fiber.p[int(a)];
               P f=q+P{d.f(-.049,.047),d.f(.019,.116)}*r;
               taper(Stroke(q).Q(q+P{.031,.022}*r,f,6),g.bark,w*.426,.03*w);
           }
       }
   }
}
// A gnarl carries a raised lip of sapwood, two or three broken fissures,
// flecks of grey-green lichen and the first little epiphytes.
inline void whorl(P p,double w,double yaw,int id,const Grove&g){
   if(!visible(p,w*1.92))return;
   Place local(p,w,yaw);
   Stroke seat({-.061,-1.761});
   seat.B({-.056,-.829},{-.786,-.824},{-.666,.059},13)
       .Q({-.561,.71},{.0,1.59},10)
       .B({.127,.49},{.772,.321},{.542,-.176},9)
       .Q({.261,-.887},{-.061,-1.761},8);
   C umber=tint(g.line,g.bark,.346);
   paint(seat,umber,g.line,.119);
   Stroke ray({-.046,-1.253});
   ray.B({.124,-.373},{1.041,.213},{.247,.343},10)
      .B({-.391,.581},{-.819,-.436},{-.099,-.583},10)
      .Q({.157,-.54},{.191,-.073},7)
      .Q({.107,.281},{-.133,.061},7);
   taper(ray,tint(g.bark,g.light,.291),.201,.043);
   taper(Stroke({-.063,-1.591}).Q({-1.213,-.524},{-.47,.542},9),tint(g.bark,g.light,.361),.031,.19);
   taper(Stroke({.371,.394}).Q({-.091,.957},{.14,1.742},10),g.bark,.117,.023);
   Dice d(uint32_t(id)*1171u+13u);
   for(int j=0;j<17;j++){
      double h=d.f(.03,.91);
      P q=quad({-.361,-.982},{-.963,.091},{.0,1.381},h);
      q.x+=d.f(-.331,.026);
      ellipse(q,d.f(.041,.181),d.f(.057,.201),d.p(.55)?tint(g.bark,g.shade,.679):tint(g.bark,g.light,.434),g.line,.012);
   }
}
inline void epiphyte(P p,double s,int id,const Grove&g){
   if(!visible(p,s*1.61))return;
   Dice d(uint32_t(id)*131u+351u);
   Place rosette(p,s,-.14);
   double breeze=woods::breath(timeL*.977,id);
   for(int j=0;j<14;j++){
       double x=d.f(-1.1,1.21),h=d.f(.47,1.14);
       P o={d.f(-.086,.118),d.f(-.05,.036)};
       P q={x*.249,-h*(1.144+.114*abs(x))};
       P tip={x+breeze*.041,-h*(.991-.911*x*x)+.037*cos(j*2.19+timeL*1.24)};
       double light=d.f(.141,.819)+.04*(1.-abs(x));
       C c=col3(g.deep,g.green,g.sun,light);
       woods::lance(o,q,tip,d.f(.089,.244),c,tint(c,g.light,.41),g.line);
   }
   for(int j=0;j<5;j++){
       double n=d.f(-.76,.84);
       P end={n,.19+d.f(-.047,.209)};
       taper(Stroke({0,0}).Q({n*.72,-.548},end,8),g.deep,.033,.007);
   }
}
// Worn earth inside the fan of trunk flutes. Some of the roots enter
// the river. Their lower edge takes a little painted line of reflected sky.
inline void buttress(P base,double size,int id,const Grove&g){
   if(!visible(base,1.77*size))return;
   Place local(base,size);
   Dice d(uint32_t(id)*1361u+7491u);
   C bark=tint(g.bark,g.line,.211);
   for(int i=0;i<9;i++){
      double u=mix(-1.,1.,i/8.);
      P a={.191+.081*u,-d.f(.25,1.11)},c={.041+.638*u,-d.f(.0,.239)},e={u*d.f(.67,1.377),d.f(-.113,.096)};
      P b={.04+u*.17,-.14};
      double w=d.f(.097,.294);
      Stroke q(a);q.B(b,c,e,15);
      woods::twig(q,w,g,.074,true,id+i);
      P m=q.p[8];
      P tip=e+P{d.f(.04,.17)*u,d.f(-.083,.038)};
      taper(Stroke(m).Q(e,tip,8),bark,w*.47,.016);
      if(abs(u)>.38){
          Stroke toe(e+P{-.116,.023});
          toe.Q(e+P{.032,.035},e+P{.28,.026},5);
          {Opacity slip(.491);taper(toe,0x174841,.041,.017);}
          {Opacity glint(.629);taper(offset(toe,{-.019,-.021}),0xcad6a4,.016,.002);}
      }
   }
   if(screen(1.)>24.){
      for(int i=0;i<29;i++){
         double t=d.f(.21,.98);
         P p=quad({.061,-.97},{-.16,-.24},{-.46,-.05},t);
         p.x+=d.f(-.063,.082);
         double r=d.f(.007,.031);
         C c=col3(bark,g.green,g.light,d.f(.19,.74));
         ellipse(p,r*1.32,r,c);
      }
   }
}
inline void ochreTree(P base,double k){
   if(!bounds(base.x-471.*k,base.y-871.*k,base.x+968.*k,base.y+38.*k))return;
   Place tree(base,k);
   const Grove&g=golden::laburnum;
   auto at=[&](P p,int phase=121){return wind(p,-.0183*p.y,phase);};
   // The two great elbows, one rising out of the folio, one reaching
   // almost across the whole pool.
   Bough low{{0.,0.},{59.,-74.},{8.,-217.},{107.,-273.}};
   Bough reach{low.at(.713),{132.,-195.},{141.,-294.},at({292.,-303.})};
   Bough longArm{reach.d,at({396.,-334.}),at({594.,-271.}),at({761.,-458.})};
   Bough rootArm{low.at(.31),{-48.,-137.},{-31.,-295.},at({-97.,-396.})};
   Bough upright{low.d,{136.,-391.},at({9.,-418.}),at({142.,-673.})};
   Bough above{reach.at(.36),at({219.,-270.}),at({173.,-410.}),at({328.,-529.})};
   Bough sky{above.at(.76),at({319.,-514.}),at({493.,-543.}),at({507.,-756.})};
   Bough fork{longArm.at(.615),at({637.,-389.}),at({574.,-443.}),at({748.,-544.})};
   for(int j=0;j<21;j++){
       Dice d(j*731u+3921u);
       double x=mix(-231.,743.,(j+d.f(.06,.87))/21.);
       P p={x,-d.f(388.,529.)-138.*step(296.,788.,x)};
       p.y+=29.*cos(x*.041);
       woods::crown(at(p),d.f(97.,214.),d.f(-.31,.26),29122+j,
          j%3==1?cool:golden::greenShade,.523,d.f(.026,.533));
   }
   for(auto [b,w,var]:{std::tuple{rootArm,46.,2781},std::tuple{above,47.,7836},
       std::tuple{sky,31.,3489},std::tuple{fork,24.,4531}})woods::twig(b.stroke(29),w,g,.077,true,var,1);
   Bough c1{at({57.,-451.}),at({112.,-321.}),at({234.,-331.}),at({301.,-527.})};
   creeper(c1,2.77,238,cool,1.113);
   Bough c2{at({29.,-446.}),at({136.,-181.}),at({247.,-416.}),at({267.,-446.})};
   creeper(c2,1.31,442,golden::lime,.713);
   for(int j=0;j<9;j++){
       Dice d(j*723u+382u);
       double f=d.f(.073,.945);
       P p=longArm.at(f)-P{0.,d.f(79.,216.)};
       double w=d.f(68.,111.);
       P q=longArm.at(f);
       woods::twig(Stroke(q).Q(q+P{d.f(-84.,87.),-57.},p,12),d.f(5.,18.),g,.11,true,6831+j);
       woods::crown(p,w,d.f(-.32,.21),5371+j,j%2?golden::greenShade:cool,.53,d.f(.21,.613));
   }
   for(int j=0;j<5;j++){
        P q=longArm.at(.26+.173*j);
        P r=q+P{58.+11.*sin(j*1.71),-94.+64.*cos(3.*j)};
        golden::garland({q,mix(q,r,.29)+P{7.,47.},r-P{63.,-4.},r},7.,74.+21.*sin(1.23*j),3,2347+j*157,golden::greenShade,.367);
   }
   Stroke overhang=reach.stroke(21);
   overhang.B(longArm.b,longArm.c,longArm.d,39);
   woods::twig(overhang,57.,g,.073,true,278,1);
   Stroke great=low.stroke(31);
   great.B(upright.b,upright.c,upright.d,46);
   {
      Clip ground(Stroke({{-610.,-1200.},{1190.,-1200.},{1190.,27.},{56.,8.},{-116.,3.},{-620.,12.}}));
      woods::twig(great,81.,g,.147,true,277,1);
   }
   buttress({},143.,71,g);
   // The porous side of the trunk and moss over the forks.
   whorl(low.at(.319)+P{10.,-6.},13.,.261,626,g);
   whorl(reach.at(.54)+P{-2.,-3.},7.3,.812,764,g);
   epiphyte(low.at(.522)+P{-34.,0.},27.,1983,fern);
   epiphyte(reach.at(.686)+P{1.,-16.},31.,1281,sap);
   epiphyte(longArm.at(.223)+P{-2.,-17.},18.,782,fern);
   creeper({reach.at(.706),reach.at(.706)+P{57.,149.},longArm.at(.31)+P{-63.,109.},longArm.at(.31)},2.33,37,cool);
   for(int j=0;j<16;j++){
      int id=1734+j;
      P q=longArm.at(.037+.06*j);
      P top=q-P{46.*sin(j*4.73),59.+68.*rnd(j,81)};
      top=wind(top,3.31,id);
      woods::twig(Stroke(q).Q(mix(q,top,.41)+P{18.,-3.},top,11),6.+5.*rnd(j,77),g,.163,true,id);
      auto& b=j%4==1?golden::lime:j%3==1?cool:g;
      woods::crown(top,58.+47.*rnd(j,871),.176*sin(3.*j),id,b,.74,.527+.381*rnd(j,413));
      if(j%3==0)golden::spray(top+P{29.,7.},76.,.663,id,b,.81);
   }
   auto banner=[&](const Bough& limb,double u,P delta,double size,int id,int count,double light){
      P p=limb.at(u),q=at(p+delta,id);
      P b=p+P{.217*delta.x,23.},c=q-P{.389*delta.x,23.*cos(id*.71)};
      golden::garland({p,b,c,q},9.,size,count,id,g,light);
   };
   banner(rootArm,.698,{122.,-6.},94.,3727,4,.677);
   banner(low,.93,{111.,19.},106.,3731,4,.692);
   banner(above,.488,{169.,17.},97.,3788,5,.58);
   banner(reach,.85,{137.,11.},89.,4103,4,.536);
   banner(longArm,.146,{151.,-3.},99.,4511,5,.697);
   banner(longArm,.548,{-116.,4.},67.,4782,3,.481);
   banner(longArm,.588,{173.,19.},107.,4124,5,.843);
   banner(longArm,.816,{134.,36.},64.,4168,4,.701);
   banner(fork,.664,{128.,5.},107.,4421,5,.614);
   // Little attendants, with much more air between the florets.
   golden::raceme(longArm.at(.492),114.,1819,.711,.819,.11);
   golden::raceme(longArm.at(.573),84.,4149,.653,.876,-.06);
   golden::raceme(longArm.at(.78),142.,8146,.82,.839,-.126);
}
}
