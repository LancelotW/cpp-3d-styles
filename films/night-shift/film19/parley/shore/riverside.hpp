#pragma once
#include "grove.hpp"
namespace shore::banks {
using namespace ford;
using woods::Grove;
// A geography shared by the grass line, the flights of steps and all the
// little eddies. Each decoration has an address in the bed of the river.
struct Reach {
    const View&v;
    int side;
    double z,k,size,edge,air;
    Reach(const View&v_,int s,double depth):v(v_),side(s),z(depth),k(v.scale(z)){
        size=mix(1.,.245,step(5860.,19500.,z));
        double bend=step(2250.,2910.,abs(z));
        double irregular=countrySide::rustle(z*.00352,side+632);
        double f=.851+.312*irregular+.146*sin(z*.037+side)+.044*sin(z*.128);
        edge=f*size*bend;
        air=std::min(.78,.021+.53*step(2450.,17800.,z)+
               .12*step(1750.,692.,v.span)*step(1520.,5100.,z));
    }
    P at(double in=0.,double up=0.)const{
        return bankAt(v,side,z,in*size,up*size);
    }
    P drift(double in=0.,double up=0.)const{
        return bankAt(v,side,z,in*edge,up*size);
    }
    bool seen(double radius=100.)const{
         return v.sees(at(),radius*k*size);
    }
    C veil(C c,double extra=0.)const{
        return tint(c,v.calf?0xc3d4a1:0xc6ce9f,min(.929,air+extra));
    }
    Grove leaf(const Grove&g,double extra=0)const{
        return g.veil(std::min(.84,air+extra),v.calf?0xb4d9ac:0xbecb99);
    }
};
inline void riparian(const View&v,int side,double begin,double end){
    // The marly bank shows in ochre, russet, and a bare touch of chalk
    // under the darker strip of weeds. A second line of chalk lies drowned.
    constexpr int n=10;
    struct Ribbon {P p[n];C c[n];};
    auto col=[&](double z){
        Reach r(v,side,z);
        Ribbon s;
        double scatter=countrySide::rustle(z*.0059+side*4.7,121);
        double w=87.*r.edge,h=19.*r.edge;
        double lenVariation=.21*sin(.032*z)+.17*sin(.057*z+side*.85);
        double edge=-.04+scatter*.22;
        double tide=.126*r.edge*sin(z*.091+timeL*.53);
        P dl=bankAt(v,side,z,-w*1.22);
        s.p[0]=dl;
        s.p[1]=bankAt(v,side,z,w*(-.48+edge*.17));
        s.p[2]=bankAt(v,side,z,w*(-.119+edge*.28+tide*.096));
        s.p[3]=bankAt(v,side,z,w*(.004+edge*.23));
        s.p[4]=bankAt(v,side,z,w*(.044+edge*.28),h*(.18+.071*scatter));
        s.p[5]=bankAt(v,side,z,w*(.166+edge*.31),h*(.44+.232*scatter));
        s.p[6]=bankAt(v,side,z,w*(.257+edge*.42),h*(.51+.27*scatter));
        s.p[7]=bankAt(v,side,z,w*(.702+edge*.29+lenVariation*.27),h*(.649+.44*scatter));
        s.p[8]=bankAt(v,side,z,w*(1.84+edge+lenVariation),h*.863);
        s.p[9]=bankAt(v,side,z,w*(3.94+edge+lenVariation*1.23),h*1.424);
        double light=.058*sin(z*.057)+.087*scatter;
        C dark=0x164e46,moss=v.calf?0x6f903a:0x849449;
        C base=countrySide::fieldColor(z,v);
        s.c[0]=waterTone(z,v,.05);
        s.c[1]=r.veil(shade(0x669775,.92+light));
        s.c[2]=r.veil(shade(0xbcbe80,.98+light));
        s.c[3]=r.veil(shade(dark,.92+light));
        s.c[4]=r.veil(shade(0x5b5230,.92+light));
        s.c[5]=r.veil(shade(0x97613c,.899+light));
        s.c[6]=r.veil(shade(0xe5b669,.989+light));
        s.c[7]=r.veil(shade(0xcaac5d,.97+light));
        s.c[8]=r.veil(shade(moss,.978+light));
        s.c[9]=r.veil(shade(base,.993+light));
        return s;
    };
    Ribbon a{};
    double last=begin;
    bool inFrame=false;
    for(double z=begin+16;z<=end;z+=z>11000.?32.:16.){
        P c=bankAt(v,side,last);
        double m=462.*v.scale(last);
        if(c.y<v.top()-m)break;
        if(!v.sees(c,m)){
            last=z;inFrame=false;
            continue;
        }
        if(!inFrame)a=col(last);
        Ribbon b=col(z);
        double k=step(2150.,2410.,abs(z))*step(18300.,17100.,z);
        if(k>.003){
            // Let the foreground and background feather into their surrounds.
            for(int j=0;j<n-1;j++){
                Opacity o((j==0||j==8?.36:(j==1||j==7?.83:.986))*k);
                swatch(a.p[j],a.p[j+1],b.p[j+1],b.p[j],a.c[j],a.c[j+1],b.c[j+1],b.c[j]);
            }
        }
        a=b;
        inFrame=true;last=z;
    }
}
inline void rock(P p,double w,double d,int seed,C clay,C shade,C light){
    if(!visible(p,w*1.13))return;
    Place stone(p,w,.09*sin(1.38*seed));
    double size=screen(1.);
    double k=rnd(seed,55),e=rnd(seed,37);
    P l={-1.,-.054*d},a={-.65-.22*k,-d*(.41+.19*k)},b={-.39+.17*k,-d*(.91+.19*e)},
      c={.24+.25*e,-d*(.98-.17*k)},r={.92,-d*(.32+.28*k)},f={.98,.04*d};
    P left={-.53,.14*d},g={-.14+.21*k,.142*d},t={.55,.069*d};
    paint({l,a,b,c,r,f,t,g,left},clay,size>7?tint(shade,0x292f27,.47):0,.023);
    if(size<1.13)return;
    P m={-.072+.37*e,-d*(.61-.157*k)};
    paint({l,a,b,c,m},light);
    paint({m,c,r,f,t,g},shade);
    paint({l,m,g,left},clay);
    paint({c,r,m},tint(shade,clay,.34));
    if(size>8){
        taper(Stroke({a,b,c,m}),tint(light,sugar,.47),.026,.013);
        line(m,g,tint(clay,shade,.61),.019);
        if(e>.41)pen(Stroke(m).L(m+P{.13,.074}).L(m+P{.242,-.027}).L(r+P{-.11,.073}),tint(shade,0x342b25,.4),.017);
        if(size>22.){
            Dice D(uint32_t(seed)*7531u);
            for(int j=0;j<9;j++){
                P p=mix(m,g,D.f(.08,.89))+P{D.f(-.57,.47),-.014};
                line(p,p+P{D.f(.01,.084),D.f(-.012,.009)},D.p(.42)?shade:tint(clay,light,.29),D.f(.009,.023));
            }
        }
    }
}
// A reed gesture is a lit stroke folded lengthwise, not a triangular grass.
inline void rushes(P foot,double h,int seed,double wind,const Grove& g,int n=9){
    if(!bounds(foot.x-h,foot.y-h*1.43,foot.x+h,foot.y+.17*h))return;
    Place local(foot,h);
    double size=screen(1.);
    if(size<.66)return;
    Dice D(seed+846);
    double sway=.189*woods::breath(timeL,seed*.67)*wind;
    double bend=.19*sin(seed*.463)+sway;
    for(int i=0;i<n;i++){
        double f=D.f(-.8,.808),z=(1.-.47*abs(f))*D.f(.51,1.14);
        P root={D.f(-.144,.145),.023*sin(i*2.)},q={f*.23+root.x,-z*.71},tip={root.x+bend+f*D.f(.41,.82),-z};
        if(abs(f)>.58)tip.y+=.12;
        tip.x+=.045*sin(seed*.25+i+timeL*1.84);
        double w=D.f(.025,.127);
        C skin=col3(g.deep,g.green,g.sun,D.f(),.55);
        if(i%4==0&&n>7){
           P p=mix(tip,q,.34);
           line(root,q,skin,.028);line(q,tip,skin,.017);
           line(p,tip,tint(g.bark,g.line,.24),.05);
           line(p-P{.01,.003},tip-P{.009,0},tint(g.sun,g.bark,.6),.013);
           line(tip,tip+(tip-q)*.168,g.light,.013);
        }else{
           woods::lance(root,q,tip,w,skin,tint(g.light,g.sun,.39),g.deep);
        }
    }
}
inline void shrub(P p,double w,int seed,const Grove&g){
    if(!visible(p,w*1.33))return;
    double scale=screen(w);
    if(scale<1.1)return;
    Place near(p,w);
    {Opacity shade(.49);ellipse({.171,.017},.88,.115,g.deep);}
    woods::crown({-.256,-.329},.515,-.193,seed+69,g,.46,.47);
    woods::crown({.239,-.218},.484,.132,seed+27,g,.67,.591);
    if(scale>4)woods::crown({.005,-.468},.607,.154,seed+97,g,.54,.81);
}
// A compressed stipple for very distant woodland. Tree-sized strokes become
// little marks of leaf and branch as the country falls away.
inline void coppice(P p,double w,double h,int seed,const Grove&g){
    if(!bounds(p.x-w*1.24,p.y-h*1.58,p.x+w*1.24,p.y+.14*h))return;
    Place hill(p,w);
    h/=w;
    Dice D(seed*141);
    Stroke mound;
    constexpr int n=28;
    for(int i=0;i<=n;i++){
        double x=2.*i/n-1.;
        double y=(1.-x*x)*(.64+.17*cos(x*5.+seed*.17));
        mound.L({x,-h*(y+D.f(.08,.27))});
    }
    mound.Q({.56,h*.07},{.083,h*.039}).Q({-.693,h*.07},{-1.,-h*.041});
    paint(mound,g.deep);
    double visibleW=screen(1.);
    int count=11;
    for(int k=0;k<2;k++){
       for(int i=0;i<count;i++){
         double x=(i+D.f(.096,.79))*2./count-1.,r=D.f(.083,.231);
         double dh=(1.-x*x)*(.46+.132*cos(x*5.+seed*.17))*(k?.82:1.1);
         P at={x,-h*(.08+dh+D.f(.014,.24))};
         C color=k?tint(g.shade,g.green,D.f(.12,.71)):tint(g.deep,g.green,D.f(.12,.69));
         double high=h*D.f(.19,.37);
         ellipse(at,r,high,color);
         if(visibleW>14){
             Dice sparks(uint32_t(seed)*137u+uint32_t(k)*731u+uint32_t(i)*193u);
             ellipse(at-P{r*.19,high*.24},r*.72,high*.671,tint(color,g.sun,sparks.f(.19,.62)));
             if(visibleW>37)for(int j=0;j<6;j++){
                 P c=at+P{sparks.f(-.71,.79)*r,sparks.f(-.76,.25)*high};
                 blade(c,c+P{r*.053,-high*.136},c+P{r*sparks.f(-.51,.36),-high*.34},r*.081,
                     sparks.p(.73)?g.sun:g.shade);
             }
         }
       }
    }
}
inline void pebbles(const View&v,int side,int start,int i){
          double z=start*(2301.+i*29.56+14.63*rnd(i,side,start));
          Reach r(v,side,z);
          if(!r.seen(226.))return;
          double w=r.k*r.size;
          int seed=(side+3)*7419962+(i+10)*(start+5)*257;
          Dice D(seed);
          if(D.p(.65)){
             P p=r.drift(D.f(-18.,29.),.73);double width=D.f(5.,32.)*w;
             double depth=D.f(.21,.849); C clay=r.veil(D.p(.31)?0xc6a46c:0xa6915d);
             if(screen(width)>1.2){
                {Opacity pen(.48);blade(p-P{width*.75,-1.},p+P{width*.12,.32*width},p+P{1.24*width,0},.24*width,0x3e624f);}
                rock(p,width,depth,seed,clay,r.veil(0x59523a),r.veil(0xe7d289));
             }
          }
          if(D.p(.471)){
             double d=D.f(31.,92.);
             P a=r.drift(d,D.f(1.,12.));
             rushes(a,D.f(18.,64.)*w,seed,.519,r.leaf(woods::neem),5+D.pick(6));
          }
          if(D.p(.34)){
             double phase=sin(seed*1.91+v.t*.81);
             P a=r.drift(-D.f(4.,93.)+phase*4.,1.);
             double width=w*D.f(8.,52.)*(1.+phase*.19);
             if(screen(width)<.57)return;
             Opacity glimmer(.346+.28*phase);
             blade(a-P{.71*width,.11},a+P{.13*width,-width*.069},a+P{width,0},width*.063,D.p(.51)?0xf2f0c2:glisterWhite);
          }

}
inline void shores(const View&v,bool far=false){
   if(v.top()>v.waterY(2250.)+42&&v.bottom()<v.waterY(-2250.)-61.)return;
   for(int s:{RED,BLUE}){
      if(far)riparian(v,s,6289.,18225.);
      else {riparian(v,s,2257.,6290.);riparian(v,s,-6350.,-2257.);}
   }
   for(int i=115;i>=0;i--)for(int s:{RED,BLUE}){
          double z=2332.+138.*i+54.*rnd(i,311,s);
          if(far!=(z>=6288.))continue;
          Reach r(v,s,z);
          if(!r.seen(1230.))continue;
          int id=(s+3)*18407+i*177;
          double thicket=rnd(384,i/5,s),haze=v.calf?.09:.102;
          auto distant=r.leaf(woods::hue(int(343.*rnd(s,91,i))),haze);
          double w=r.k*r.size;
          if(z>=3510.&&rnd(id,14)<.39+.31*thicket){
              double h=137.+(145.+126.*thicket)*rnd(i,584,s);
              double distance=219.+rnd(id,2)*238.;
              // These four old trees leave an opening onto the meadow behind
              // the western ruler. Their roots do not slide with the camera.
              if(!v.calf){
                  if(id==76460)distance+=245.;
                  if(id==76637)distance+=191.;
                  if(id==76814)distance-=147.;
                  if(id==77168)distance-=84.;
              }
              P p=r.at(distance,21.);
              if(!v.calf&&rnd(id,193)>.923)woods::spindle(p,h*1.26*w,.146,id+300,distant);
              else woods::tree(p,h*w,.68+.39*rnd(id,347),id,distant,.037*sin(id));
          }
          if(rnd(id,15)<.32+.38*thicket){
              P anchor=r.at(167.+rnd(id,899)*33.,12.);
              shrub(anchor,w*(92.+113.*rnd(id,83)),id,r.leaf(woods::hue(id),.086));
          }
          if(rnd(id,21)<.47){
              double x=76.+rnd(id,32)*199.;
              P p=r.at(x,14.);
              woods::crown(p-P{0.,w*16.5},w*(42.+65.*rnd(id,78)),.16*sin(id),id+881,r.leaf(woods::neem),.6,.53);
          }
          int stop=int(i*(138./29.56));
          for(int q=int((i+1)*(138./29.56))-1;q>=stop;q--)pebbles(v,s,1,q);
   }
   if(!far&&v.bottom()>=v.waterY(-2210.)-318.)for(int s:{RED,BLUE})for(int i=0;i<139;i++)pebbles(v,s,-1,i);
}
}
