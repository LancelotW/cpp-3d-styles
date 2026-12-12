#pragma once
#include "bay.hpp"
#include "splash.hpp"
namespace tide {
// A very low camera on the mirror of sand. The relative velocity of each
// roller follows its distance to the eye instead of a uniform translation.
struct Flat{
 const Lens& v;
 double h,t,g,pitch,offset;
 explicit Flat(const Lens& lens):v(lens),h(v.horizon+7.),t(v.t),g(v.g),pitch(v.y-h),
   offset(v.follow.x-(v.x-960.)/v.g){}
 void begin()const{at({v.x,v.y},v.angle);move(-v.x,-v.y);}
 double local(double x,double depth)const{
  return offset+(x-960.)/(v.g*(.254+.701*depth));
 }
 // Three retreating veils and the line of the nearest sheet. The last
 // one advances towards us while he is out of sight. It stalls, hangs
 // for a beat and then begins to leave long fingers of white on the sand.
 double plane(int j)const{return .367+.119*j;}
 double limb(double x,int j=3)const{
  double f=local(x,plane(j)),a=3.732*j;
  double shortWind=.199*cos(.91*f-2.66*t+a)+.11*sin(1.511*f+1.478*t-a);
  double curve=.67*sin(f*.472+t*.614+a)+.31*cos(.824*f-t*.79-.711*a)+shortWind;
  double slope=sin(.174*f-t*.569+j*1.47);
  double reach=.266+.132*j+.041*curve+.043*slope;
  if(j==3){
   double tongue=.5+.5*cos(.719*f-.78*t-.78);
   double pull=sin(1.44*(t-14.62)+.19*sin(.57*f));
   reach+=.059*sq(tongue)+.038*pull+.0094*sin(f*1.947-t*1.91);
  }else reach+=.028*sin(1.13*t+a+.17*f);
  double a0=.56+.129*j;
  return h+pitch*reach+a0*(2.13*cos(3.267*f+1.61*t+a)+1.56*sin(5.77*f-3.98*t-.37*a)+
    .717*cos(13.13*f+t*3.742+a)+1.211*sin(9.37*f+2.418*t));
 }
 void inside()const{
  follow([&](double x){return P{x,limb(x)-3.};},331,-301.,2244.);
  L(2291,1471);L(-391,1471);close();clip();
 }
 void breakers()const{
  for(int j=0;j<4;j++){
   bool front=j==3;
   double dep=plane(j),proj=g*(.254+.701*dep);
   double phase0=j*2.412;
   auto force=[&](double x){
    double f=local(x,dep);
    double crest=.411*sin(.781*f+phase0-1.167*t)+.31*cos(1.391*f-1.71*phase0-1.826*t)+.38*sin(.321*f+phase0+.89*t);
    return smooth(-.52,.42,crest);
   };
   auto height=[&](double x){
    double f=local(x,dep);
    double q=force(x);
    return front?(18.4+14.6*q+5.44*sin(.91*f+3.71*t))*(1.+.077*sin(f*3.19-t*4.1)):
         (6.71+4.92*j)*(.081+q*1.51);
   };
   auto up=[&](double x){return P{x,limb(x,j)-height(x)*(front?.137:.36)};};
   auto bottom=[&](double x){
    double a=local(x,dep),thickness=.824+.172*sin(a*3.72+1.872*t+phase0)+.131*cos(a*6.29-3.51*t+phase0)+
      .071*cos(11.57*a-4.91*t);
    return P{x,limb(x,j)+height(x)*thickness};
   };
   auto lace=[&](double x){
    double f=local(x,dep);
    return P{x,limb(x,j)+height(x)*(.146+.134*sin(5.18*f-2.397*t+phase0)+.099*cos(8.381*f+3.169*t))};
   };
   auto blade=[&](double x){
    double f=local(x,dep);
    return P{x,limb(x,j)+height(x)*(.206+.087*cos(.578*f+2.34*t)+.028*sin(2.68*f+1.19*t))};
   };
   if(front){
    follow(bottom,414,-301.,2241.);stroke(0x896048,5.3,.71);
    follow([&](double x){return bottom(x)+P{0.,2.27};},414,-301.,2241.);stroke(0xecd092,2.11,.91);
   }else{
    follow(up,381,-301.,2241.);follow(bottom,381,2241.,-301.,false);
    fill(j==0?0x346e91:0x347e94,.77);
    follow(bottom,267,-301.,2241.);stroke(j%2?0x346e84:0x428698,1.42,.69);
   }
   follow(up,392,-301.,2241.);follow(bottom,392,2241.,-301.,false);
   fill(front?0xa0cabc:j==1?0x68b8b6:0x76b6b6,front?.841:.643);
   follow(blade,372,-301.,2241.);follow(bottom,372,2241.,-301.,false);
   fill(front?0xe5e0bd:j==1?0x519da2:0x84c1b8,front?.62:.634);
   follow(up,377,-301.,2241.);follow(lace,377,2241.,-301.,false);
   fill(j%2?foam:0xe7f0dd,front?.933:.769);
   if(front){
    follow(bottom,411,-301.,2241.);stroke(foam,2.67,.96);
    follow([&](double x){return mix(up(x),bottom(x),.743);},397,-301.,2241.);
    stroke(0x699d9d,1.16,.68);
   }
   // Wavelets in a family travel together from one flattened tip to
   // the next. Leave little ochre windows where the near water is thin.
   double cell=.25+.116*j,flux=(front?-.121:.217)*(t-15.)*(j%2?1:-1);
   int n0=int(std::floor((local(-620.,dep)-flux)/cell));
   int n1=int(std::ceil((local(2388.,dep)-flux)/cell));
   for(int k=n0;k<=n1;k++){
    Rand r((327+k)*1883+j*4717);
    double x=960.+proj*((k+r.next())*cell+flux-offset+.065*sin(2.83*t+1.45*k));
    double span=proj*cell*r(.48,2.19);
    double dist=r(-.28,1.14),q=force(x);
    double pressure=front?.62+.38*q:.176+.824*q;
    auto f=[&](double u){
     double a=x+span*u;
     return mix(up(a),bottom(a),dist+.081*cos(5.56*u+t*1.611+k));
    };
    C c=r.pick({0x629197,foam,0xcee0d2,foam,0x38778a,0x4e9298,0xc9dec9});
    double size=r(1.13,6.47);
    knife(f,29,size*pressure,c,r(.62,.98)*pressure);
    if(k%3!=0){
     double s=r(.084,.836),d=r(.096,.58);
     double bias=r(-.169,.12);
     P a=f(s),b=f(s+d);
     P mid=mix(a,b,.47)+P{.0,height(a.x)*bias};
     double w=r(.071,.352)*height(a.x);
     C hue=front&&dist>.46?0xcaa57c:r.pick({0x458d9d,0xa3cbc1,0x75acaa});
     sweep(a,mid,mid,b,w*1.44,foam,.92*pressure);
     sweep(a+P{0.,w*.183},mid,mid,b,w,hue,.86*pressure);
    }
    for(int n=0;n<(front?27:12);n++){
     double z=r(-.22,1.12),x0=x+r(.01,1.13)*span;
     P a=mix(up(x0),bottom(x0),z);
     double cw=r(.814,6.71),ch=cw*r(.279,.921);
     C c0=n%4?foam:(z<.51?0x4a94a1:0x69a19e);
     oval(a,cw*pressure,ch*pressure,c0,r(.59,.97)*pressure);
     if(n%4==0){
      P b=a+P{r(7.,43.),r(-2.94,3.34)};
      nick(a,b,r(.71,2.42),foam,.86*pressure,r(-1.76,2.31));
     }
    }
    if(front&&k%2!=0){
     Rand r0(k*9413+51173);
     double a=x+r0(.14,.83)*span,dx=r0(8.,97.);
     P start=bottom(a),end=bottom(a+dx);
     double lean=sin(t*2.1+.57*k);
     P p=mix(start,end,.28)+P{4.,12.61+8.3*lean};
     P h=mix(start,end,.783)+P{8.,1.42+8.81*lean};
     sweep(start,p,h,end,r0(1.51,4.63),foam,.914);
     sweep(start+P{0.,2.3},p,h+P{0.,3.4},end,1.33,0x785b4f,.63);
    }
   }
  }
 }
 void flats()const{
  save();inside();
  double water=h+.696*pitch;
  // Wet gold sand, deepening to warm umber near the picture edge.
  wash(water-23.,1110.,0xf1c694,0xbc8763);
  wash(water-21.,water+115.,0x629dac,0xd0c3a4,.73,.0);
  wash(772.,1160.,0xb4b49b,0x91715c,.0,.29);
  // The sky is reflected from the sand in pale horizontal runs.
  double xx=1416.+v.x*.089+v.follow.x*19.;
  for(int i=0;i<23;i++){
   double width=i*34.81+74.;
   M(xx-width*.38,water-104.);L(xx+width*.47,water-104.);
   L(xx+.79*width,1241.);L(xx-width*.72,1241.);close();
   fill(0xffdf97,.037);
  }
  // Lacy shadows of the mountain and the trees, broken by the current.
  double cone=345.+(v.x-1080.)*.071+v.follow.x*10.;
  double shrine=1538.+(v.x-1236.)*.17-v.follow.x*29.;
  for(int i=0;i<263;i++){
   Rand r(17121+i*113);
   double center=(i%3==2?shrine:cone);
   double range=i%3==2?337.:581.;
   double d=r(0.,1.);
   double shape=(1.-d)*(1.-.5*d);
   double y=water-34.+d*277.*(i%3==2?.72:1.);
   double x=center+r(-1.,1.)*range*shape+23.*sin(2.56*t+i);
   double len=r(.18,.66)*range*(.162+shape*.72);
   double wd=r(.97,12.22);
   C hue=r.pick({0x4b7588,0x68919b,0x5b6d81,0x728797,0x316581,0x2b6076,0x6a8b90});
   nick({x-len*.6,y},{x+len*.4,y+r(-4,5)},wd,hue,r(.12,.35),r(-3.38,4.11));
  }
  for(int j=0;j<13;j++){
   double d=(j+.53)/13.;
   double y=mix(water-17.,1182.,d);
   double bow=sin(j*.933+t*1.23)*21.;
   auto a=[&](double x){
    double q=local(x,.65+d*.66);
    return y+(11+11*d)*sin(.581*q-t*.91+j)+4.24*cos(q*1.226+t*.904+j)+bow;
   };
   auto ridge=[&](double x){return P{x,a(x)};};
   double unit=g*(.254+.701*(.65+d*.66));
   double drift=offset*unit-960.;
   double f=unit*(.643+.53*d);
   int first=int(std::floor((drift-4.9*f)/f)),last=int(std::ceil((drift+2600)/f));
   for(int i=first;i<=last;i++){
    Rand r(38661+j*7741+173*i);
    double x=(i+r(-.53,.83))*f-drift;
    double s=r(.39,3.96)*f,y0=r(-21.,14.);
    double h0=r(.5,17.);
    auto rub=[&](double u){P p=ridge(x+s*u);p.y+=y0;return p;};
    C ink=r.pick({0x6d8e91,0x7a908d,0x73999b,0x8d6a56,0xf6d395,0x63848e,0xffffdd});
    knife(rub,22,h0,ink,r(.178,.51),.88);
    if(i%2){
     knife([&](double u){return rub(u)+P{0.,h0*.48};},23,r(.71,2.096),0xffe8ad,.637);
    }
    for(int q=0;q<9;q++){
     double x0=x+r(-.47,.87)*s;
     P a={x0,ridge(x0).y+y0+r(-22.94,22.)};
     P b=a+P{r(.067,.74)*min(291.,f),r(-3.36,3.24)};
     nick(a,b,r(.55,3.61),q%3?0xffe2a8:0x965738,r(.217,.68),r(-2.34,3.09));
    }
   }
  }
  // Broken silver-gilt column of sun on the flats.
  for(int i=0;i<207;i++){
   Rand r(35875+i*73);
   double f=r.next(),y=mix(water-102.,1175.,f);
   double x=xx+r(-1.,1.)*mix(113.,311.,f)+34.*sin(i*1.764+2.31*t);
   double len=r(11.,155.),dy=r(-2.31,1.71);
   double pulse=.74+.26*sin(4.73*t+i*.243);
   nick({x-len*.53,y},{x+len*.47,y+dy},r(.71,4.66),i%3?0xffecb5:0xf7c77e,r(.51,.96)*pulse,r(-1.71,1.17));
  }
  restore();
 }
};
inline void beach(const Lens&v){
 air(v);reach(v);
 Flat f(v);f.begin();f.flats();f.breakers();restore();
}
} // tide
