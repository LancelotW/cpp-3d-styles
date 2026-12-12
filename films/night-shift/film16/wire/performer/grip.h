#pragma once
#include "knit.h"

namespace wire::artist {
struct Rod {
  Brush& b;
  const Cane& pole;
  V across,up;
  double detail;
  Rod(Brush& p):b(p),pole(b.a.pole),across(pole.axis.d),up(pole.axis.u){
    detail=smooth(61.,222.,b.scale(pole.mid));
  }
  static double radius(double q){
     double length=std::abs(q);
     return .0189-.0028*smooth(.731,4.25,length)+.00134*press(4.247,.037,length);
  }
  V surface(double s,double phi,double add=0.)const{
    V c=pole.at(s);
    V tangent=pole.tangent(s);
    V u=norm(cross(tangent,across)),d=cross(u,tangent);
    return c+(d*cos(phi)+u*sin(phi))*(radius(s)+add);
  }
  void band(double s0,double width,double thickness,unsigned type){
    // Several sections make up the stave. Short sleeves bind them with
    // the cloudy shine of old aluminium. No bright white paint.
    int m=type==1?8:5,n=15;
    b.cloth(m,n,[&](double u,double v){
       double rim=smooth(.0,.17,u)*smooth(1.,.81,u);
       return surface(s0+width*(u-.5),v*tau,.00041+thickness*rim);
    },[&](double u,double v,V,V n){
       double l=dot(n,b.sun)*.52+.48;
       double high=sat(n.y*.63+l*.49);
       C color=type==1?mix(C(0x30242a),C(0xb69671),high):mix(C(0x1c1b22),C(0x695f52),high);
       double front=std::abs(std::cos(v*tau+u*.54));
       return mix(color,ink,.21*(1.-front)+.31*press(.061,.067,u));
    },-1.,true,.049);
    for(int side:{-1,1}){
       auto at=[&](double u){return surface(s0+side*width*.436,u*tau,thickness+.0008);};
       b.brush(at,n,type==1?.0058:.0047,ink,.207,.23);
    }
  }
  void head(int side){
    double hi=side*Cane::half;
    band(hi-.037*side,.067,.00297,0);
    V stop=pole.at(hi);
    for(int k=0;k<20;k++){
       V q=surface(hi,tau*k/20.,.0014),r=surface(hi,tau*(k+1)/20.,.0014);
       b.c.tri(q,r,stop,C(0x1e1a1d));
    }
    b.c.line(pole.at(hi),pole.at(hi+.002*side),.014,C(0x514a45),.14);
  }
  void draw(){
    if(!b.c.visible(pole.mid,Cane::half+.1))return;
    auto near=[&](double u){return mix(-Cane::half,Cane::half,u);};
    // Varying density in the continuous dark core keeps it legible as
    // the rod and the cable get thinner than a single printed stroke.
    int m=111;
    for(int i=0;i<m;i++){
       double s=near(i/double(m)),q=near((i+1)/double(m));
       V p=pole.at(s),r=pole.at(q);
       double h=b.scale(mix(p,r,.5))*.0297;
       if(h<1.85)b.c.pen(p,r,std::max(.981,h),ink,-.11);
    }
    b.cloth(m,20,[&](double u,double v){return surface(near(u),tau*v);},
       [&](double u,double v,V p,V n){
          double s=near(u),l=dot(n,b.sun);
          double shine=dot(n,bisect(b.eye(p),b.sun));
          double sky=sat(.3+.75*n.y),sc=dot(n,b.sky);
          double mark=grain(u*52.,v*18.+s*.63);
          C c=mix(C(0x171620),C(0x313440),sat(.39+.46*l+.19*sky+.07*mark));
          c=mix(c,C(0x5a687a),.51*std::max(sc,0.));
          c=mix(c,C(0xac9383),.51*smooth(.36,.91,n.y+.043*mark));
          c=mix(c,C(0xffd898),.81*smooth(.928,.998,shine+.007*mark));
          c=mix(c,C(0x110e19),.8*press(Cane::hold,.073,std::abs(s)));
          return c;
       },-1.,true);
    for(int side:{-1,1}){
       head(side);
       for(double s:{.932,2.618})band(side*s,.084,.00142,1);
       for(double s:{.789,.822,2.737})band(side*s,.019,.00091,0);
       // Fine wraps under the fingers are almost the colour of the bar.
       band(side*Cane::hold,.183,.00087,0);
       if(detail>.003){
         for(int k=0;k<21;k++){
            auto at=[&](double u){return surface(side*(Cane::hold-.088+.0081*k+.0081*u),tau*u,.00191);};
            b.brush(at,19,.00142,C(0x100d12,detail*.84),.27,.11);
         }
       }
    }
    // Openings in the long, rolled reflection. All positions are fixed
    // in steel, not in screen coordinates, so that they move with the pole.
    Seed seed{337719};
    for(int i=0;i<155;i++){
       double s=seed(-Cane::half+.06,Cane::half-.116);
       double phi=seed(.51,2.651),length=std::min(seed(.041,.711),Cane::half-s);
       auto glint=[&](double u){return surface(s+length*u,phi+.083*u,.00023);};
       double k=dot(b.sun,up)*.283+.59;
       C co=seed()>.413?mix(C(0x9c9594),paper,k):ink;
       b.trace(glint,7,seed(.41,.9),co.alpha((.11+.79*detail)*seed(.16,.74)),.14,.974);
    }
    for(int i=0;i<29;i++){
       double s=seed(-Cane::half+.115,Cane::half-.17);
       double p=seed(-2.85,-1.548),len=std::min(seed(.051,.969),Cane::half-s);
       b.trace([&](double u){return surface(s+len*u,p-.135*u,.00067);},
           8,seed(.5,1.04),ink.alpha(.87),.175,.949);
    }
  }
};

// Bony palm, four tapering finger pads. A 45-pound pole is borne by the
// folded distal phalanges, not by a ball pasted to either end of an arm.
inline constexpr double knuckles[][5]={
  {-.124,.008,.025,.023,.001},{-.110,.010,.027,.024,.000},
  {-.095,.011,.030,.025,-.001},{-.085,.012,.031,.025,-.003},
  {-.072,.013,.034,.025,-.004},{-.064,.014,.035,.026,-.004},
  {-.052,.016,.038,.027,-.004},{-.043,.019,.040,.025,-.003},
  {-.035,.022,.041,.022,-.003},{-.026,.025,.042,.017,-.001},
  {-.017,.028,.043,.014,.000},{-.009,.031,.043,.012,.000},
  {-.004,.032,.041,.012,.000},{ .003,.032,.035,.011,.000},
  { .010,.032,.021,.008,.000},{ .013,.031,.007,.002,.001}
};
struct Palm {
  Brush& b;
  const Actor& a;
  const int id,sign;
  V hand;
  Basis ax,lower;
  double flex,strain,detail,shift;
  Palm(Brush& brush,int leg):b(brush),a(b.a),id(leg),sign(leg?1:-1){
     hand=a.grip[id];ax=a.pole.axis;
     lower=bone(a.wrist[id],a.elbow[id],bisect(a.pole.axis.r,a.torso.r));
     strain=.51+.19*a.clock.stance*sign+.39*a.clock.pitch+.29*beat(112.466,.493,b.t)
           +.13*beat(116.572,.554,b.t)*sign;
     flex=.036*sin(4.17*b.t+sign)+.066*strain+.078*a.wind;
     // After a correction he unweights the little finger and draws it
     // back into place. The palm and first three fingers keep their hold.
     double phase=b.t+(id?-.113:.032);
     shift=push(52.519,52.803,52.878,53.343,phase)+.51*push(62.066,62.447,62.607,63.422,phase)
            +.74*push(74.356,74.668,74.979,75.314,phase)+.63*push(108.671,109.113,109.38,110.135,phase)
            +.92*push(119.866,120.278,120.601,121.158,phase);
     detail=smooth(91.,185.,b.scale(hand));
  }
  V to(double x,double y,double z)const{
     return hand+ax.at(x,y,z*sign);
  }
  V handAt(double x,double phi,double over=0.)const{
      double rise=spline(knuckles,x,1),w=spline(knuckles,x,2),r=spline(knuckles,x,3);
      double z=spline(knuckles,x,4),c=cos(phi),s=sin(phi);
      double wr=smooth(-.052,-.079,x);
      double bulge=.00184*press(-.009,.013,x)*(.72+.5*cos(2.8*pi*s));
      double arch=.00161*sin(2.51*phi)*smooth(-.116,-.03,x);
      V p=to(x,rise+cord(c)*(r+over+bulge+arch),z+cord(s)*(w+over));
      V wrist=a.wrist[id]-a.grip[id];
      V offset=wrist-ax.at(-.084,.011,-.003*sign);
      // The metacarpals fan out from the same cuff as the forearm. Their
      // rotation into the bar unwinds in the last two inches of the wrist.
      V joint=a.wrist[id]+lower.at(.0248*cord(c),-.083-x,.0279*cord(s)*sign);
      p=mix(p+offset*wr,joint,smooth(-.062,-.095,x));
      if(x<-.026)return p;
      V d=off(p-hand,ax.r);
      return p+norm(d)*std::max(0.,.02039-len(d));
  }
  V finger(int j,double q)const{
    // Angles are measured around the stave. The creases between the
    // individual joints press flat and the outer knuckles stand proud.
    static constexpr double wrap[][3]={
       {-.1,2.117,.0346},{0.,1.913,.0351},{.102,1.64,.0344},
       {.249,1.188,.03199},{.392,.702,.03333},{.473,.456,.03287},
       {.59,.083,.03024},{.686,-.246,.03072},{.744,-.451,.03112},
       {.839,-.775,.02977},{.958,-1.184,.02871},{1.037,-1.408,.02813}};
    double fan=j-1.5;
    constexpr double fingerArc[4]={-.123,-.327,-.192,.255};
    double little=j==3?shift:0.;
    double ease=flex+.0213*std::sin(3.51*b.t+1.67*j+id)+.117*sq(q)*little;
    double angle=spline(wrap,q,1)+(fingerArc[j]-.085*ease)*q-.052*fan+.208*little*sq(q);
    double squeeze=.00115*(1.-strain)*sq(sin(pi*q));
    double radius=spline(wrap,q,2)+squeeze-(j==3?.00111:0.)+.0064*little*smooth(.18,.852,q);
    double z=fan*(.02067-.00066*q)+.00073*sin(q*4.43+fan)+.00054*fan*q+.00283*little*q+.00061*cos(2.2*j+4.81*q);
    double x=radius*cos(angle)+.00022*fan;
    double y=radius*sin(angle)+.00037*sq(sin(pi*q));
    return to(x,y,z);
  }
  template<class Where> void digit(Where at,double radius,int which){
    static constexpr double girth[][2]={
       {0.,1.024},{.098,1.106},{.28,.94},{.372,.97},{.418,1.033},{.492,.93},
       {.607,.886},{.689,.918},{.736,.942},{.806,.84},{.882,.868},{.931,.81},{1.,.03}};
    double joint=.0121*sin(3.71*which+1.29)+.0043*sign;
    double knuckle=.041*joint+.00017*(strain-.3);
    double adjust=.084*which+.081;
    auto point=[&](double u,double v,double add=0.){
      V p=at(u),d=norm(at(u+.0036)-at(u-.0036));
      V right=norm(off(ax.r*sign,d)),up=cross(right,d)*sign;
      double phi=tau*v;
      double cap=sqrt(std::max(.0,1.-sq(sat((u-.907)/.093))));
      double r=radius*spline(girth,std::min(.922,u),1)*cap;
      double c=cos(phi),s=sin(phi);
      double fold=sat(c)*(-.00071*press(.443+joint,.031,u)-.00061*press(.761-joint,.021,u)
                          +knuckle*press(.361+.041*s,.122,u));
      V pose=p+(up*(cord(c)*(r+add+fold))+right*cord(s)*(r+add)*.956);
      V delta=off(pose-hand,ax.r);
      double rad=len(delta);
      // A flattened finger pad touches the surface of the thin grip wrap.
      double press=std::max(.0,.02049-rad);
      if(press>.0)pose+=norm(delta)*press;
      return pose;
    };
    b.cloth(24,13,[&](double x,double v){return point(x,v);},[&](double u,double v,V p,V n){
       double tint=.112+.278*press(.41+joint,.073,u)+.201*press(.74-joint,.091,u);
       double shadow=.034+.139*smooth(.46,.81,u)+.46*sq(sin(v*tau))
                    +.28*smooth(.026,.02056,len(off(p-hand,ax.r)));
       return b.bare(p,n,tint,sat(shadow));
    },-sign,true);
    if(detail>.003){
       for(double t:{.372+joint,.423+joint,.717-joint,.75-joint}){
          double slant=.013*cos(5.32*t+adjust);
          double w=t<.5?.362:.282;
          b.brush([&](double u){return point(t-.012*sin(pi*u)+slant*(u-.5),w*(u-.53)-.01*which,.00031);},7,
               .000821,C(0x743126,.601*detail),.357,.946);
       }
       b.brush([&](double u){return point(.073+joint+u*(.241+.039*cos(4.71*which)),.009*which+.013*sin(adjust+pi*u),.00036);},7,
               .00123,C(0xffdaad,(.53+.092*cos(which+1.73))*detail),.21,.946);
       b.brush([&](double u){return point(.296+u*.14+joint,.087+u*.021,.00035);},5,
               .00089,C(0xe6936f,.42*detail),.213,.97);
       // Opaque cuticle, nail, one thin reflected light.
       {
          auto atnail=[&](double u,double v){
            double q=ellipse(v*2.-1.);
            double centre=which<0?.546:0.;
            return point(.855+joint+.138*(u-.46)*q,centre+(v-.5)*.205,.00053);
          };
          b.cloth(5,6,atnail,[&](double u,double,V p,V n){
             C c=b.bare(p,n,.14,.098);
             return mix(c,C(0xffddb0),u*.47);
          },-sign,false,.21);
          b.brush([&](double u){return atnail(.96,u);},5,.00083,C(0xffceb6,.766*detail),.28,.72);
       }
    }
  }
  void draw(){
    if(!b.c.visible(hand,.151))return;
    auto pt=[&](double u,double v){return handAt(mix(-.119,.013,u),v*tau);};
    b.cloth(17,24,pt,[&](double u,double v,V p,V n){
       double shadow=.49*press(.15,.26,u)+.17*sat(-cos(v*tau));
       return b.bare(p,n,.079+.071*press(.812,.151,u),shadow);
    },-sign,true);
    for(int j=0;j<4;j++){
       constexpr double radius[]={.01052,.01089,.01016,.00887};
       digit([&](double q){return finger(j,q);},radius[j],j);
       // Tendon and a small cleft between the heads of the fingers.
       double phi=asin((j-1.5)*.452);
       auto tendon=[&](double u){
           double d=.046*sin(u*4.49+.73*j);
           return handAt(mix(-.069+.009*sin(2.3*j),-.012,u),phi*(.612+.388*u)+d,.00087);
       };
       b.brush(tendon,11,.00127,C(0xf6b472,(.273+.135*strain+.071*sin(1.28*j))*detail),.297,.981);
       b.trace([&](double u){return handAt(-.025+.016*u,phi-.146,.00043);},
                   5,.69,C(0x5d302c,.77*detail),.31,.97);
    }
    auto thumb=[&](double u){
       return bez(to(-.061,.007,-.021),to(-.044,-.019,-.041),
                  to(-.014,-.031,-.047),to(.0093,-.026-.00135*flex,-.0435+.0014*strain),u);
    };
    digit(thumb,.0142,-1);
  }
};
}
