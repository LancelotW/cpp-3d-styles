#pragma once
#include "hills.hpp"
namespace shore::woods {
using namespace ford;
struct Grove {
    C line,bark,deep,shade,green,sun,light,bloom;
    Grove veil(double q,C air=0xc7c99a)const{
        return {tint(line,air,q),tint(bark,air,q),tint(deep,air,q),
                tint(shade,air,q),tint(green,air,q),tint(sun,air,q),
                tint(light,air,q),bloom?tint(bloom,air,q):0};
    }
};
constexpr Grove banyan{0x25332b,0x875233,0x123f36,0x205d40,0x387955,0x87a949,0xdecd67,0};
constexpr Grove mango{0x302e22,0x955834,0x1e4330,0x365d35,0x66852f,0xb0b736,0xf2d76c,0xf2a137};
constexpr Grove cinder{0x3b3024,0x9d6741,0x344b32,0x446b3e,0x6a9247,0x94af64,0xdfd471,0};
constexpr Grove blossom{0x3d3226,0x8e512a,0x254330,0x3f6533,0x57803e,0xa9b84e,0xeee090,0xfadeb3};
constexpr Grove flame{0x3c2527,0x905537,0x352e26,0x584325,0x93452b,0xd75128,0xfeb044,0xf16931};
constexpr Grove fig{0x1f2c28,0x70452a,0x12372f,0x18503c,0x286f4c,0x719c4e,0xc4cd70,0xcf6944};
constexpr Grove pistil{0x2e3d27,0x815336,0x2a4934,0x446742,0x789c56,0xa5bd55,0xe8da7c,0xf5deb3};
constexpr Grove dusk{0x242730,0x6c4939,0x10393b,0x215652,0x3b7663,0x73a45c,0xc7d06a,0};
constexpr Grove neem{0x243c2b,0x734b31,0x244431,0x396941,0x5f8442,0xa3b453,0xe2d578,0};
inline const Grove& hue(int i){
   static const Grove p[]={banyan,neem,fig,cinder,banyan,mango,dusk,cinder,blossom,pistil,fig};
   return p[(i%11+11)%11];
}
inline double breath(double t,double phase){
    return .61*sin(t*1.41+phase)+.32*sin(t*2.33+phase*2.15)+.114*cos(t*4.53-phase*4.14);
}
inline void lance(P a,P b,P tip,double width,C tone,C nerve,C hem,double shine=1.){
   double len=(a-tip).len(),s=screen(len);
   if(s<.66)return;
   P n=(tip-a).unit().perp();
   P u=-n*(width*.98);
   if(s<4.6){paint({a,b+u*.59,tip,b-u*.64},tone);return;}
   Stroke edge(a);edge.Q(b+u,tip,5).Q(b-u*.811,a,5);
   paint(edge,tone,s>=13.?hem:0,len*.016);
   if(s>6){
      Stroke half(a);half.Q(b+u,tip,6).Q(b+.14*u,a,6);
      {Opacity light(.48*shine);paint(half,nerve);}
      if(s>=15){
         taper(Stroke(a).Q(b,tip,8),tint(nerve,hem,.21),.026*len,.005*len);
         if(s>41){
             for(int k=0;k<5;k++){
                 double h=.153+.131*k,dh=.118-.08*h;
                 for(int d:{-1,1}){
                     P p=quad(a,b,tip,h),q=quad(a,b+u*d*.81,tip,h+dh);
                     line(p,q,tint(nerve,tone,.32),len*.009);
                 }
             }
         }
      }
   }
}
inline void bloomlet(P center,double w,int seed,C flower,C shadow){
   if(!visible(center,w*1.4)||screen(w)<.32)return;
   if(screen(w)<2.07){disk(center,w,flower);return;}
   double a=rnd(seed)*tau;
   int n=5+(seed%2);
   for(int k=0;k<n;k++){
       P p=center+vec(k*tau/n+a)*(.528*w);
       disk(p,w*.525,k%2?shade(flower,.917):flower);
   }
   disk(center,.377*w,shadow);
   disk(center-P{.035,.079}*w,.274*w,0xf6b038);
   if(screen(w)>3.5)disk(center-P{.18,.12}*w,.113*w,0xffed9a);
}
inline P lobe(double angle,int seed){
   double t=angle,s=seed*.371;
   double r=.913+.094*sin(3.*t+s)+.066*cos(5.*t-s*.72)+.043*sin(9.*t-s*.36)
      +.031*sin(15.*t+.43*cos(4.*t+s))+.027*cos(26.*t+.83*sin(9.*t-s));
   return el(t,r,.781+.051*cos(s));
}
inline void crown(P root,double width,double tilt,int seed,const Grove& wood,double sway=1.,double frost=.5){
   if(!visible(root,width*1.41))return;
   Place place(root,width,tilt);
   double px=screen(1.);
   if(px<.43)return;
   const double wind=breath(timeL,seed*2.15)*sway;
   C underside=tint(wood.deep,wood.shade,.24+.44*frost);
   C color=tint(wood.shade,wood.green,.39+.46*frost);
   C lime=tint(wood.green,wood.sun,.24+.61*frost);
   C lines=tint(wood.line,wood.shade,.36);
   if(px<2.3){ellipse({},1.,.771,color);ellipse({-.16,-.235},.78,.451,lime);return;}
   Stroke skin;
   int n=px>22.?96:43;
   for(int k=0;k<n;k++){
       double t=k*tau/n;
       P p=lobe(t,seed);p.x+=(.037-.046*p.y)*wind;
       skin.L(p);
   }
   paint(skin,underside,px>11.?lines:0,.019);
   // The underside is left almost bare. Moving leaves around the edge
   // receive the warm glints, the small, steady branch is in the heart.
   Stroke cap;
   for(int i=0;i<n;i++){
       double a=i*tau/n;
       P p=skin.p[i];
       p.x=.9*p.x-.041+.053*cos(7.*a+seed);
       p.y=.801*p.y-.088-.058*sin(4.*a+.51*seed);
       cap.L(p);
   }
   paint(cap,color);
   Stroke top;
   for(int i=0;i<n;i++){
      double a=i*tau/n;
      P p=cap.p[i];p.x=.816*p.x-.119+.04*sin(6.*a+.15*seed);
      p.y=.621*p.y-.204-.05*cos(5.*a+.21*seed);
      top.L(p);
   }
   paint(top,tint(color,lime,.647));
   if(px<4)return;
   {
      Opacity pigment(step(4.,9.,px));
      Dice D(uint32_t(seed)*101u+1231u);
      for(int j=0;j<21;j++){
          double a=tau*rnd(seed,391,j),r=sqrt(D.f(.06,.984));
          P p=lobe(a,seed);p=p*r+P{.026*wind,-.021};
          double radius=D.f(.049,.198);
          C c=col3(underside,color,lime,sat(.48-.41*p.y-.12*p.x+D.f(-.237,.24)));
          ellipse(p,radius,radius*D.f(.47,.891),c);
      }
   }
   if(px<6.)return;
   // Sprays alternate at the nodes. Each follows the roll of its parent branch.
   double detail=step(12.,32.,px),tiny=step(32.,76.,px);
   for(int k=0;k<3;k++){
      double layer=k==0?step(6.,13.,px):k==1?detail:tiny;
      if(layer<.005)continue;
      int n=k?23:18;
      Dice D(uint32_t(seed)*59u+81249u+k*371u);
      Opacity veil(layer);
      for(int j=0;j<n;j++){
         double a=tau*(j+D.f(-.33,.31))/n;
         double f=k==0?D.f(.78,.996):k==1?D.f(.481,.761):D.f(.11,.596);
         P o=lobe(a,seed)*f;
         double y=.036-.022*o.y;
         o.x+=y*wind;
         double reach=D.f(.112,.229)*(1.-.17*k);
         double sway=.223*breath(timeL*1.04,seed*13.+j*1.51+3.*k);
         double theta=a+.17*cos(a)+D.f(-.57,.57)+sway;
         double scatter=D.f(-.13,.17);
         double light=sat(.49-.43*o.y-.17*o.x+scatter+.16*frost);
         C face=col3(wood.shade,wood.green,wood.sun,light,.45);
         C lit=tint(face,wood.light,D.f(.14,.46));
         C edge=tint(face,wood.line,.39);
         P b=o+vec(theta)*reach;
         double width=reach*D.f(.349,.609);
         if(px*reach<3.7){
            blade(o,mix(b,o,.5)+P{0,-reach*.13},b,width,light>.711?lit:face);
            continue;
         }
         int count=k==2?3:4;
         for(int i=0;i<count;i++){
             double t=mix(-1.,1.,i/(count-1.)),angle=theta+t*.785;
             P tip=o+vec(angle)*(reach*(1.-.24*t*t));
             P c=mix(o,tip,.52)+vec(angle).perp()*(.154*reach*t);
             C fruit=light>.728&&i==0?lit:face;
             if(i==count-1)fruit=tint(face,lime,.21);
             lance(o,c,tip,width*.64,fruit,lit,edge);
         }
         Dice petal(uint32_t(seed)*19u+uint32_t(j)*731u+uint32_t(k)*11677u);
         if(petal.p(.213)&&wood.bloom){
            P p=o+vec(theta-.8)*.043;
            bloomlet(p,petal.f(.041,.079),seed*11+j,wood.bloom,wood.deep);
            if(petal.p(.5))bloomlet(p+P{.053,.081},.032,seed*83+j,tint(wood.bloom,wood.light,.26),wood.deep);
         }
      }
   }
}
inline void twig(const Stroke& p,double width,const Grove& g,double finish=.14,bool show=true,int seed=111,int trunk=0){
   if(p.p.size()<2)return;
   double inkWidth=screen(width);
   if(inkWidth<1.41){taper(p,g.line,width,width*finish);return;}
   int size=int(p.p.size());
   auto at=[&](int j,double side){
       P a=p.p[max(0,j-1)],b=p.p[min(j+1,size-1)],n=(b-a).unit().perp();
       double t=j/double(size-1);
       double swell=1.+.049*sin(23.*t+seed*.68)+.133*sin(7.*t+seed*.19)+trunk*(.51*exp(-13.*t)+.104*cos(16*t+seed*2.));
       double w=width*(finish+(1.-finish)*pow(1.-t,.78));
       return p.p[j]+n*(side*w*swell*.5);
   };
   auto strip=[&](double a,double b,C tone){
       Stroke s;
       for(int i=0;i<size;i++)s.L(at(i,a));
       for(int i=size-1;i>=0;i--)s.L(at(i,b));
       paint(s,tone);
   };
   strip(-1.,1.,g.line);
   if(inkWidth<2.47)return;
   strip(-.81,.711,tint(g.bark,g.line,.13));
   strip(-.66,-.05,tint(g.bark,g.light,.28));
   strip(.25,.67,tint(g.line,g.bark,.42));
   if(!show||inkWidth<4.7)return;
   Dice D(uint32_t(seed)*823u+411u);
   int n=trunk?15:6;
   for(int k=0;k<n;k++){
       double d=D.f(-.73,.68),weight=D.f(.011,.055)*width;
       int a=D.pick(max(1,size-2)),end=min(size-1,a+2+D.pick(6));
       Stroke s;
       for(int j=a;j<=end;j++)s.L(at(j,d+.07*sin(j*.86+seed+6.*d)));
       taper(s,d<-.29&&k%3?tint(g.light,g.bark,.48):tint(g.line,g.bark,D.f(.09,.56)),weight,.002*weight);
   }
   if(inkWidth>=9.5&&trunk){
       int k=2+D.pick(max(1,size/3));
       P a=at(k,.283);
       P axis=(p.p[k+1]-p.p[k-1]).unit();
       Place knot(a,axis.perp()*width,-axis*width);
       ellipse({},.126,.282,g.line,tint(g.bark,g.line,.37),.032,-.274);
       arc({.01,-.08},{.18,0},{-.06,.36},1.15,4.34,tint(g.light,g.bark,.52),.029,16);
       blade({-.06,.24},{-.019,-.001},{.12,-.243},.095,tint(g.bark,g.light,.17));
       line({-.092,-.344},{-.063,-.643},g.line,.031);
   }
}
inline void snag(P foot,double height,int seed,const Grove& g,const Stroke& trunk){
   Dice D(uint32_t(seed)*713u+9239u);
   for(int i=0;i<5;i++){
        double u=(i-2)*D.f(.055,.085);
        P q=foot+P{u,.021*sin(seed+i*3.)}*height;
        P b=trunk.p[1+D.pick(3)];
        Stroke root(b);
        root.B(b+P{u*.13,.011}*height,foot+P{u*.42,.013}*height,q,7);
        twig(root,D.f(.023,.067)*height,g,.077,true,seed+i);
        if(i!=2) {
           P p=root.p[4];Stroke twiglet(p);
           twiglet.Q(mix(p,q,.56)+P{.013,.024}*height,q+P{u*.151,.012}*height,5);
           taper(twiglet,tint(g.bark,g.line,.77),.009*height,.0005*height);
        }
   }
}
inline void tree(P foot,double h,double spread,int seed,const Grove& g,double slant=.0,double action=1.){
   if(!bounds(foot.x-h*(spread+.7),foot.y-h*1.61,foot.x+h*(spread+.7),foot.y+h*.214))return;
   Place local(foot,h);
   double extent=screen(1.);
   if(extent<1.2)return;
   double phase=seed*2.417;
   double wind=.029*breath(timeL,seed*.93)*action;
   double lean=slant+.119*sin(seed*1.71)+.033*cos(phase*1.3);
   double twist=.067*sin(seed*.43)-.017;
   P bare={-.103*cos(phase)+lean*.33,-.289+.052*sin(phase)};
   P fork={.079*cos(phase)+lean*.61+wind*.35,-.457+twist};
   P upper={lean+wind,-.821};
   if(extent>14){
       double shade=step(14.,27.,extent);
       {Opacity shadow(.31*shade);
       Stroke pool;
       for(int i=0;i<27;i++){double a=i*tau/27.;P p=lobe(a,seed);pool.L({.184+p.x*spread*.55+lean*.411,p.y*.089+.045});}
       paint(pool,g.deep);}
       {Opacity shadow(.33*shade);
       blade({-.11,-.007},{.076,.027},{.437,.043},.061,g.deep);
       ellipse({.014,.013},.19,.029,tint(g.line,g.deep,.67));}

   }
   Stroke main({0,.005});
   main.B({-.019+lean*.709,-.112},bare,fork,12).B(fork+P{.098*sin(phase),-.137},upper+P{-.057,.083},upper,9);
   // Outer branch peaks break the symmetry of each crown. Even a tree only
   // a few millimetres high on the folio has its own characteristic lean.
   auto limb=[&](int i){
       double u=i/8.,s=2.*u-1.;
       Dice D(seed*97+i*5207);
       double size=spread*D.f(.167,.279);
       double y=.867-s*s*(.244+.116*cos(phase))+D.f(-.12,.128)+s*twist;
       P o={lean+spread*(.396*s+D.f(-.044,.051))+wind*y+.038*D.f(-1,1),-y};
       return std::make_pair(o,size);
   };
   if(extent<7.6){
      twig(main,.058,g,.27,false);
      crown(upper,spread*.483,wind,seed,g,1.,.61);
      crown(upper+P{-.25*spread,.158},.31*spread,-.14,seed+13,g,1.,.497);
      crown(upper+P{.28*spread,.198},.28*spread,.34,seed+47,g,.76,.55);
      return;
   }
   for(int i:{1,3,5,7}){
       auto [o,size]=limb(i);
       crown(o-P{0.,.03},size*1.21,.19*cos(phase+i),seed*31+i,g,.76,.22);
   }
   for(int i:{0,8,2,6,3,5,1,7,4}){
       auto [o,size]=limb(i);
       double s=(i-4)/4.;
       Dice D(seed*85+271*i);
       int j=7+D.pick(6)+int((1.-s*s)*3);
       P a=main.p[j];
       P tangent=(main.p[j+1]-main.p[j-1]).unit();
       P b=a+tangent*D.f(.04,.17)+P{.033*s,-.028},c=o+P{-D.f(.14,.38)*s*spread+.059*cos(phase-i),D.f(.09,.211)};
       Stroke branch(a);branch.B(b,c,o,11);
       twig(branch,(.027+.009*abs(s)+.005*sin(i+phase)),g,.08,true,seed+i);
       if(extent>27.){
          P m=branch.p[5],n=o+P{D.f(.092,.175)*s,.114*sin(i+phase)};
          Stroke side(m);side.B(mix(m,n,.38)+P{-.016,.046},n+P{-.05*s,.091},n,8);
          twig(side,.018,g,.092,true,seed*359+i);
          if(extent>76){
             P d=side.p[4],q=o+P{-.113*s,.06};
             twig(Stroke(d).Q(mix(d,q,.48)+P{.054*s,-.003},q,6),.009,g,.087,false);
          }
       }
   }
   if(extent>14)snag({},1.,seed,g,main);
   twig(main,.078+.016*sin(phase),g,.144,true,seed,1);
   // Paint the far side of the crown, then the independently moving sprays in front.
   for(int i:{0,2,6,8,4,1,7,3,5}){
       auto [o,size]=limb(i);
       double tilt=.343*sin(i+phase)+wind;
       double swell=.82+.22*rnd(seed,i,4);
       crown(o+P{.016,.041}*swell,size*swell,tilt,seed*17+i,g,action,.51+.35*rnd(seed,i,56));
   }
   if(extent>23){
       Opacity detail(step(23.,58.,extent));
       for(int i=0;i<5;i++){
           double u=(i-2)*.151*spread;
           P o={lean+u+.016*wind,-.77+.33*abs(u)+.139*sin(phase+i*.7)};
           crown(o,spread*(.081+.063*rnd(seed,4,i)),.4*sin(phase+i),seed*61+i,g,.91*action,.67-.15*cos(phase-i));
       }
   }
   if(extent>46){
       Opacity shadow(step(46.,84.,extent));
       for(int i=0;i<22;i++){
          P p={.214*(rnd(i,seed)-.51),.046*rnd(i,seed,371)};
          double h=.009+.028*rnd(i,seed,2);
          blade(p,p+P{h*.23,-h*.73},p+P{h*cos(i*1.67),-h},h*.29,
             i%5==0?g.sun:(i%2?g.green:g.shade));
       }
   }
}
inline void spindle(P foot,double h,double breadth,int seed,const Grove& g){
    if(!bounds(foot.x-.38*h,foot.y-h*1.08,foot.x+.38*h,foot.y+.13*h))return;
    double roll=.026*breath(timeL,seed*.66);
    Place local(foot,h,roll*.37);
    double size=screen(1.);
    if(size<2.1)return;
    double w=breadth*(.92+.12*cos(seed*1.12));
    line({0,0},{0,-.43},g.line,.035);
    auto at=[&](double f,double side){
       double ww=pow(max(0.,4.*f*(1.-f)),.46)*(.601+.885*f);
       double r=ww*w*side*(.947+.057*sin(48.*f+seed+side)+.027*cos(186.*f-seed+side*.76));
       return P{r+.012*sin(seed*1.24+3.4*f)+roll*sq(1.-f),-.998+.973*f};
    };
    Stroke body;
    for(int i=0;i<=82;i++)body.L(at(i/82.,-1.));
    for(int i=81;i>=0;i--)body.L(at(i/82.,1.));
    paint(body,g.shade,g.line,.009);
    for(int layer=0;layer<2;layer++){
       Stroke light;
       for(int i=1;i<=35;i++)light.L(at(i/36.,-.93+.11*layer));
       for(int i=35;i>=1;i--)light.L(at(i/36.,.226-.735*layer+.17*cos(i*.47+seed)));
       paint(light,layer?tint(g.green,g.sun,.48):g.green);
    }
    if(size>20){
        Dice D(1137+seed);
        for(int i=0;i<112;i++){
            double f=D.f(.045,.974),s=D.f(-.94,.94);
            P p=at(f,s);
            double wave=D.f(.027,.083);
            P q=at(max(.004,f-wave),s+D.f(-.34,.34));
            C c=tint(s<-.23?g.sun:g.green,s>.63?g.deep:g.shade,D.f(.13,.77));
            blade(p,mix(p,q,.48)+P{wave*.25,0},q,wave*.32,c);
        }
        for(int i=0;i<24;i++){
           double f=(i+.6)/25.;
           for(int k:{-1,1}){
              P q=at(f,.91*k),a=at(min(f+.084,.991),.032*k);
              C coat=k==1?tint(g.green,g.shade,.31):tint(g.green,g.sun,.883);
              {
                Opacity o(.58);
                blade(a,mix(a,q,.58)+P{.02*k,.01},q,.011,coat);
                for(int j=0;j<6;j++){
                   P p=mix(a,q,D.f(.081,1.)),z=p+P{D.f(-.01,.025)*k,-D.f(.018,.046)};
                   blade(p,mix(p,z,.46)+P{.007*k,0},z,D.f(.004,.011),D.p(.36)?g.green:coat);
                }
              }
           }
        }
    }
}
}
