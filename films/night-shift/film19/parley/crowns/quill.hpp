#pragma once
#include "atelier.hpp"
namespace crowns::quill {
using namespace ford;
using namespace atelier;
// The only piece of either crown that succeeds in crossing the ford.
// The bare shaft is an absolute line of action. Barbs on opposite sides
// have slightly different lengths, gap positions and convection lag.
struct Rib{
    P a,b,c,d;
    P at(double v)const{return bez(a,b,c,d,v);}
};
struct Vane {
    const Feather& f;double t=0;
    double roll,reach,flatness,hiss;
    int sign;
    Vane(const Feather& c,double clock,int side):f(c),t(clock),sign(side){
        roll=.29+.71*c.roll;
        reach=c.breadth*(side==1?6.18:6.67)*roll;
        flatness=c.wet;
        hiss=.63+.37*sin(4.217*t+.287*side);
    }
    double loss(double u)const{
       auto incision=[&](double q,double w){return step(w,0.,abs(u-q));};
       if(sign==1)return .44*incision(.413,.012)+.24*incision(.441,.013)
          +.61*incision(.717,.013)+.12*incision(.804,.012)+.33*incision(.824,.019)
          +.31*incision(.562,.011)+.41*incision(.927,.023);
       return .25*incision(.292,.009)+.68*incision(.575,.015)+.25*incision(.596,.018)
          +.33*incision(.683,.013)+.64*incision(.887,.018)+.19*incision(.852,.012);
    }
    Rib rib(double u,double extension=1.,double noise=0.)const{
        const double S=sign;
        double origin=sign<0?.182:.198;
        double p=sat((u-origin)/(1.-origin));
        double h=sin(pi*(.88*p+.12*p*p));
        double w=reach*pow(max(0.,h),.674);
        // Split vane and clotted tips. Some barbs do not reach the rim.
        double chop=loss(u);
        w*=1.-.841*chop;
        w*=1.+.043*sin(24.32*u+1.91*S)+.037*sin(39.19*u-.87*S)
            +.022*sin(83.82*u+4.218*S)+.043*sin(15.24*u-3.26*t+.38*S)*hiss*(1.-flatness);
        w*=extension;
        double headway=(.14+.018*S)*(1.-.37*chop);
        double at=u-headway*(.619*h+.43*sin(pi*pow(p,.53)));
        at=max(origin+.018*p,at);
        P center=f.at(at);
        P end=f.at(u),d=f.tangent(u),n=d.perp()*S;
        double aero=(1.-flatness)*.19*hiss*sin(17.73*u-3.326*t);
        double lift=h*(.267*sin(32.9*u+1.13*S-2.689*t)*(1.-flatness)+.224*sin(76.6*u)+.275*noise);
        P lateral=f.tangent(at).perp()*S;
        P rim=end+n*w+d*lift;
        P p1=center+lateral*(w*(.48+.12*cos(u*24.+S)))+f.tangent(at)*(.714*h-.828*noise*h);
        P p2=mix(center,rim,.64)+n*w*(.142+aero*.43+.077*noise);
        p2-=d*(.684+.39*sin(43.*u+.17*S))*h;
        return {center,p1,p2,rim};
    }
    void light(C shade0,C shade1,C white0)const{
       // Two continuous vanes underneath the fine calligraphic marks.
       int groups=screen(1.)<2.66?68:162;
       double start=sign<0?.182:.198;
       std::array<Rib,163> web;
       for(int j=0;j<=groups;j++)
           web[j]=rib(mix(start,1.,double(j)/groups));
       auto mass=[&](double a,double b,C body,C stroke=0,double k=.077){
            Stroke path;
            for(int j=0;j<=groups;j++)path.L(web[j].at(a));
            for(int j=groups;j>=0;j--)path.L(web[j].at(b));
            paint(path,body,stroke,k);
       };
       mass(.0,.975,shade0,0x786b50,width(.085,.44));
       mass(.21,.928,shade1);
       mass(.367,.719,white0);
       // Irregular broken counter-strokes suggest the rough underside.
       if(screen(1.)>2.14){
          int total=screen(1.)>7.4?192:115;
          for(int i=0;i<total;i++){
              int coin=311+sign*49;
              double u=mix(start,.994,(i+.8)/total);
              auto r=rib(u,.971+.119*rnd(i,coin),2.*rnd(i,coin+1)-1.);
              if(!visible(r.c,6.8))continue;
              double k=rnd(i,coin,31);
              C shade=tint(k<.37?white0:shade1,sign<0?0xfffdf0:0xf2edd0,.416+.384*k);
              if(i%9==1)shade=tint(shade0,0xcaa96b,.33);
              if(i%11==2)shade=tint(shade1,0x95ccbd,.72*f.wet);
              if(i%37==4)shade=0xa8fae4a2;
              auto z=r.at(.775);
              auto q=r.d;
              double thickness=(.081+.091*k)*(.78+.22*f.roll);
              hair(r.a,r.b,r.c,q,shade,thickness,.033);
              if(screen(1.)>6.13&&i%3){
                 P bend=r.at(.655);
                 hair(bend,z,mix(z,q,.83)+P{.019*sign,-.022},q,i%5?satin:shade1,.071,.014);
              }
          }
       }
       if(screen(1.)<3.25)return;
       for(int j=0;j<37;j++){
          double u=mix(start+.013,.964,rnd(j,sign+83));
          double arc=.118+.193*rnd(j,541);
          Rib a=rib(u+.011*rnd(j,67),1.035+.092*rnd(j,773),1.114*sin(4.015*j));
          if(!visible(a.c,6.81))continue;
          P tang=f.tangent(u);
          P n=tang.perp()*sign;
          P c=a.c+tang*(.33+.21*sin(3.65*t-.71*j));
          P e=a.d+tang*arc+ n*.416;
          hair(a.at(.211),a.b,c,e,j%5?white0:shade0,.089,.013);
          if(j%2)hair(a.at(.408),a.b+n*.19,c+n*.303,e+P{.27,.051},shade1,.053,.016);
       }
    }
};
inline void wetShadow(const Feather& f,double t){
    if(t<mime::water)return;
    double u=t-mime::water;
    double alpha=step(0.,.371,u);
    for(int i=0;i<3;i++){
        double w=i/2.;
        Stroke band;
        for(int j=0;j<=36;j++){
          double q=j/36.;
          band.L(f.at(q)+P{-.091,.31+.308*w});
        }
        Vane lower(f,t,1);
        for(int j=36;j>=0;j--){
          double q=.198+.799*j/36.;
          P p=lower.rib(q,1.04).d;
          band.L(p+P{.237*w,.332+.517*w+.093*sin(56.*q+2.31*t)});
        }
        band.L(f.perch+P{.12,.6+.55*w});
        band.L(f.root+P{.12,.572+.12*w});
        Opacity film(alpha*(.203-.049*w));
        paint(band,0x123932);
    }
    // The thread of water held between the first loose barbs.
    {
        Opacity mirror(alpha*.531);
        Vane lower(f,t,1);
        for(int j=0;j<6;j++){
            double a=.144*j+.194;
            P b=lower.rib(a).d,d=lower.rib(a+.089).d;
            thread(b+P{.06,.478},lower.rib(a+.031).d+P{.13,.574},d+P{.21,.41},0xa3d5b4,.121,.038);
        }
        thread(f.root+P{0,.429},f.at(.086)+P{0,.644},f.at(.203)+P{0,.54},0xf3ffde,.113,.047);
    }
}
inline void stem(const Feather& f,double t,bool attached){
   double start=attached?.054:0.;
   int n=screen(1.)>4.?43:19;
   auto track=[&](double from,double to,double lateral){
       Stroke s;
       for(int j=0;j<=n;j++){
           double u=mix(from,to,j/double(n));
           double edge=1.-.766*u;
           s.L(f.at(u)+f.tangent(u).perp()*(lateral*edge));
       }
       return s;
   };
   taper(track(start,1.,0.),0x967d50,width(.809,.706),width(.083,.47));
   taper(track(start,1.,-.022),0xe7c68c,width(.668,.512),.057);
   taper(track(start,.944,-.104),0xfff5d2,width(.312,.42),.039);
   if(!hairline())return;
   taper(track(start,.931,-.187),pearlHi,.084,.014);
   taper(track(start,.657,.206),0xae9a6c,.055,.011);
   double tilt=atan2(f.tangent(.01).y,f.tangent(.01).x);
   if(!attached){
      Place end(f.root,f.breadth,tilt);
      paint(Stroke({.69,-.312}).Q({-.316,-.388},{-.101,.089}).Q({.357,.465},{1.552,.323})
          .Q({1.644,-.047},{1.506,-.429}),0xe4bc7c,0x89643c,.061);
      slanted({.272,-.054},.433,.207,.006,0x916944);
      slanted({.29,-.024},.285,.092,.006,0x442b24);
      blade({.553,-.082},{.729,-.036},{1.027,.184},.096,goldink);
      line({.173,.198},{.871,.326},satin,.055);
      line({1.178,-.243},{1.336,.021},0xfcf3c9,.073);
   }
   // Short sheaf of hand-wound silk beneath the bare length. The tiny
   // crimson detail is all that is left of the fluttering field of reds.
   {
      P p=f.at(.083);
      Place binding(p,f.breadth,atan2(f.tangent(.081).y,f.tangent(.081).x));
      paint(Stroke({-.748,-.371}).Q({-.253,-.501},{.599,-.364})
          .L({.648,.397}).Q({-.029,.431},{-.68,.396}),0x5a182d,0x391723,.041);
      blade({-.672,.065},{-.096,.411},{.542,.193},.122,0x351529);
      for(int i=0;i<7;i++){
         double h=.166*i-.561;
         bool turn=(i==1||i==5);
         hair({h,-.394},{h+.079,-.017},{h-.019,.117},{h+.099,.392},turn?leaf:i%2?0x83223b:0x762033,turn?.113:.086,.051);
         if(jewelScale())line({h-.021,-.257},{h+.056,-.086},turn?glint:0x9b3941,.051);
      }
      line({-.734,.312},{-.756,-.307},0x421525,.059);
      // One thread has worked free. It crops up behind the binding on
      // the high road. In the water the short strand becomes a tiny tow.
      double soaked=f.wet;
      P loose=mix(P{-.752,-.982},P{-1.344+.052*sin(t*2.91),.523+.061*sin(t*3.27)},soaked);
      hair(mix(P{-.645,-.339},P{-.645,.27},soaked),
           mix(P{-.753,-.686},P{-.873,.514},soaked),
           mix(P{-.573,-.731},P{-1.123,.473},soaked),loose,
           tint(0x722239,0xc35d35,.27),.071,.023);
   }
   if(!attached&&f.wet>.021){
        Opacity q((.77+.042*cos(t*2.43))*f.wet);
        for(int i=0;i<6;i++){
           double u=.023+.022*i;
           P a=f.at(u);
           if(i!=5)sap(a+P{0,.214},.043+.088*rnd(i,117),-.21);
        }
   }
}
inline void driftingDown(const Feather& f,double t){
   for(int side:{-1,1}){
       // Fine paired whiskers grow in loose tufts. Leave the insect room
       // on the naked calamus at exactly .128 of the spine.
       for(int i=0;i<25;i++){
          double random=rnd(i,917,side);
          double h=side==1?.195:.185;
          double u=h+.00568*i;
          P a=f.at(u),d=f.tangent(u),n=d.perp()*side;
          double p=.74+.34*sin(3.1*t+i*.646+side*2.23);
          double length=(2.32+.119*i+.97*rnd(i,60))*(.30+.7*f.roll);
          P b=a+n*(length*.7)+d*(.55-p-.216*i/24.);
          P c=a+n*(length*.98)+d*(.76+.739*cos(i*8.3));
          P e=a+n*length+d*(.317+1.99*random+.29*p);
          if(!visible(c,4.1))continue;
          C tint1=side>0?0xd5d9bd:0xf9efdb;
          if(hairline()){
              hair(a,b,c,e,i%3?tint1:ivory,.142,.013);
              hair(a,b+d*.23,c+n*.066,e+n*.197,pearlE,.069,.012);
          }else if(i%3==0)hair(a,b,c,e,tint1,.251,.036);
       }
   }
}
inline void paintQuill(const Feather& f,double t,bool attached){
    if(!visible(f.at(.5),33.1*f.breadth))return;
    double ratio=screen(1.);
    if(!attached)wetShadow(f,t);
    if(ratio<.27){
       ribbon(f.root,f.lo,f.hi,f.tip,0xe7dfc8,2.11);
       blade(f.at(.176),f.hi,f.tip,11.17,0xfff7de,0x675743,1.4);
       return;
    }
    double wet=f.wet;
    Vane far(f,t,-1),near(f,t,1);
    far.light(tint(0xb4b7a7,0x80ac9f,wet),tint(0xf6eed2,0xcbe2cd,wet),0xfffbe6);
    near.light(tint(0xb1a995,0x729b88,wet),tint(0xe0d7b6,0xb4cebd,wet),0xf6efd0);
    if(!attached&&wet>.003){
        Opacity moist(wet);
        for(int j=0;j<43;j++){
           double u=.311+.62*rnd(97,j);P a=(j%2?far:near).rib(u).at(.21+.71*rnd(j,57));
           if(!visible(a,1.))continue;
           sap(a,.038+.137*rnd(86,j),.12);
        }
    }
    driftingDown(f,t);
    stem(f,t,attached);
}
}
namespace crowns {
inline void plume(double t){
   if(t>=mime::release)quill::paintQuill(feather(t),t,false);
}
}
