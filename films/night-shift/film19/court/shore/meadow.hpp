#pragma once
#include "ridge_road.hpp"
#include "palm.hpp"
namespace shore::meadow {
using namespace ford;
using woods::Grove;
using courtArt::Survey;
// Thin washes worked in the undulating direction of the ground. At the
// top of a little rise they give way to green and yellow dry brush.
inline void hillside(P p,double w,double depth,double slant,int seed,C light,C shadow,double strength=.67){
    if(!bounds(p.x-w*1.58,p.y-depth*1.49-w*abs(slant),p.x+w*1.58,p.y+depth*1.48+w*abs(slant)))return;
    Place plot(p,P{w,w*slant},P{0.,depth});
    double size=screen(1.);
    double phase=seed*2.169;
    auto contour=[&](double x,double y){
        double mm=pow(max(0.,1.-x*x),.638);
        double ridge=.129*cos(3.14*x+phase)+.046*sin(13.63*x+phase);
        double q=mm*y*(.841+.214*cos(4.01*x-phase+y*.67));
        return P{x+.141*y*mm,ridge+q+.079*sin(11.63*x+seed)*mm*y};
    };
    for(int k=-4;k<4;k++){
       double y=k*.25,b=y+.25;
       C down=tint(light,shadow,.49+.51*sat(y+.41));
       C high=tint(light,shadow,.16+.54*sat(b+.24));
       for(int j=0;j<15;j++){
           double x=-1.+j*(2./15.),q=x+2./15.;
           double opacity=strength*step(1.14,.054,abs(.5*(y+b)))*step(1.19,.62,abs(.5*(x+q)));
           Opacity o(opacity);
           swatch(contour(x,y),contour(q,y),contour(q,b),contour(x,b),high,high,down,down);
       }
    }
    if(size>12.){
       Dice D(seed+862);
       for(int i=0;i<38;i++){
           double x=D.f(-1.,.617),y=D.f(-.911,.731);
           double l=D.f(.083,.571);
           P a=contour(x,y),b=contour(min(.96,x+l),y+.097*cos(i));
           C c=D.p(.37)?tint(shadow,0x362f21,.41):tint(light,0xd7be64,.497);
           Opacity o(strength*D.f(.073,.411));
           blade(a,mix(a,b,.619)-P{0.,D.f(.004,.126)},b,D.f(.003,.036),c);
       }
    }
}
inline void swale(const View&v,P site,double w,double h,int seed,bool wild,double slope=.021){
   P p=v.ground(site.x,site.y);
   double k=v.scale(site.y);
   if(!v.sees(p,1.59*w*k))return;
   C light=wild?0x8ba046:0xc7ac58;
   C dark=wild?0x365c34:0x7b7a35;
   hillside(p,w*k,h*k,slope,seed,light,dark,.721);
}
// A thistle, a flower or a little goat's-beard caught in the speargrass.
inline void grass(P root,double h,int seed,const Grove&g,double dry,double wind=1.) {
    if(!bounds(root.x-h,root.y-h*1.26,root.x+h,root.y+h*.16))return;
    double size=screen(h);
    if(size<.31)return;
    Place here(root,h);
    Dice d(seed*67u);
    C deep=tint(g.deep,0x80562e,dry*.81);
    C straw=tint(g.green,0xc49d39,dry*.79);
    C sun=tint(g.sun,0xf3d26a,dry*.84);
    C hue=tint(g.light,0xf7cf6d,dry);
    double roll=wind*(.167*woods::breath(timeL,seed*.369)+.096);
    int k=5+d.pick(6);
    if(size<1.69){
       blade({-.41,0.},{-.14,-.318},{.91,-.044},.471,straw);
       line({-.031,.021},{roll+.041,-.67},sun,.164);return;
    }
    {Opacity shadow(.497);blade({-.491,.015},{.057,.106},{.87,.031},.173,deep);}
    for(int j=0;j<k;j++){
        double a=(j+.21+d.f(-.366,.31))/k*2.-1.;
        P p={d.f(-.181,.194),d.f(-.039,.061)};
        P tip={a*d.f(.42,.961)+roll,d.f(-1.093,-.51)*(.99-.47*abs(a))};
        P mid={p.x+.066*a+roll*.21,tip.y*d.f(.73,1.171)};
        double w=d.f(.033,.148);
        C color=col3(deep,straw,sun,d.f(),.369);
        blade(p,mid,tip,w,color);
        if(j%3&&size>6.5)taper(Stroke(p).Q(mid,tip,5),tint(color,hue,.53),w*.204,w*.041);
        Dice bloom(uint32_t(seed)*97u+uint32_t(j)*113u);
        if(size>4.&&j==k/2&&bloom.p(.297)){
            P q=tip+(tip-mid)*.413;
            line(tip,q,sun,.026);
            if(dry<.58&&g.bloom)woods::bloomlet(q,.126,seed,g.bloom,g.deep);
            else {
                P s=mix(mid,tip,.774);
                blade(s,tip,q,.084,tint(sun,0xd96b26,bloom.f(.014,.467)));
                line(q,q+(q-tip)*.413,hue,.019);
                if(size>11.6){
                    for(int f=0;f<6;f++){
                        P u=mix(s,q,f*.127);
                        P v=u+P{(.119-.012*f)*(f%2?1.:-1.),-.114};
                        blade(u,mix(u,v,.419)+P{.021,-.036},v,.046,sun);
                    }
                }
            }
        }
    }
}
inline void meadowPatch(const View&v,P center,double width,double depth,double size,int amount,int seed,double dry=.33){
   P p=v.ground(center.x,center.y);
   double k=v.scale(center.y);
   if(!v.sees(p,max(width,depth)*k*1.64+size))return;
   for(int i=0;i<amount;i++){
      int id=seed*311+i*19;
      Dice d(id);
      double a=d.f(.0,tau);
      double t=pow(d.f(.0,1.),.697);
      P q=center+P{cos(a)*width,sin(a)*depth}*t;
      double h=size*d.f(.27,1.41);
      if(!v.sees(v.ground(q.x,q.y),h*v.scale(q.y)*1.73))continue;
      double f=std::clamp(dry+d.f(-.221,.146),.01,1.);
      auto tone=woods::hue(id);
      grass(v.ground(q.x,q.y),h*v.scale(q.y),id,tone,f);
   }
}
inline void meadowBank(const View&v,int side){
    double n=v.waterY(-730.);
    if(v.bottom()<n-693.||v.top()>v.waterY(-5620.)+149.)return;
    for(int i=0;i<57;i++){
       int seed=6117+i*91+side*1037;
       Dice d(seed);
       double z=d.f(-5410.,-2394.),x=d.f(159.,4371.);
       P p={shoreX(side,z)-side*x,z};
       double w=d.f(194.,733.);
       if(!v.sees(v.ground(p.x,p.y),w*1.67*v.scale(z)))continue;
       double slope=(d.f(-.161,.143)-.087*side);
       swale(v,p,w,d.f(.21,.51)*w,seed,d.p(.806),slope);
       meadowPatch(v,p,w*.74,w*.473,d.f(12.,54.),d.pick(25)+12,seed,d.f(.144,.521));
    }
}
// Receding crops run down to fairly bare soil in the foreground. Long
// narrow curves imply the path by which the horses arrived.
inline void pastures(const View&v){
   if(v.calf||v.bottom()<v.waterY(2110.)-261.||v.top()>v.waterY(-5580.)+218.)return;
   for(int side:{RED,BLUE})meadowBank(v,side);
   if(v.right()>2470.){
       for(int i=0;i<87;i++){
          int id=i*13+433;
          Dice d(17517+i*591);
          P p={d.f(3530.,12710.),d.f(-4370.,1147.)};
          if(p.x<4040.&&p.y>-1270.&&p.y<911.)continue;
          double h=d.f(73.,338.),w=h*d.f(2.2,5.6);
          if(!v.sees(v.ground(p.x,p.y),w*1.46*v.scale(p.y)))continue;
          bool wild=p.y<-1360.||p.x>7400.;
          swale(v,p,w,h,id,wild,.149*sin(id*1.81));
          meadowPatch(v,p,w*.564,h*.839,d.f(11.,37.),d.pick(47)+11,id,.24+.36*(1.-wild));
       }
   }
   if(v.left()<-2840.){
       for(int i=0;i<34;i++){
          int id=1613+i*479;
          Dice d(17891+i*531);
          P p={d.f(-10000.,-6150.),d.f(-3540.,2017.)};
          double h=d.f(116.,393.),w=h*d.f(2.54,4.89);
          if(!v.sees(v.ground(p.x,p.y),w*1.71*v.scale(p.y)))continue;
          swale(v,p,w,h,id,d.p(.69),d.f(-.17,.11));
          meadowPatch(v,p,w*.563,h*.829,d.f(18.,49.),d.pick(44)+17,id,.16+.46*d.f());
       }
   }
}
inline void roadside(const View&v){
   if(v.calf||v.right()<3430.||v.top()>v.waterY(-780.)+183.||v.bottom()<v.waterY(2900.)-237.)return;
   for(int i=0;i<281;i++){
       double d=.917+i*15.737;
       int flank=i%2?1:-1,seed=1913+i*689;
       Dice D(seed);
       auto q=post(v,d,flank*(roadArt::width(d)+D.f(63.,373.)));
       double lift=q.scale*roadArt::foundation(d);
       P base=q.foot+P{0.,lift};
       if(!v.sees(base,137.*q.scale))continue;
       int count=2+D.pick(11);
       for(int j=0;j<count;j++){
           P a=base+P{D.f(-71.,67.),D.f(-17.,27.)}*q.scale;
           double h=q.scale*D.f(4.,27.);
           auto g=woods::hue(i*67+j);
           grass(a,h,seed*11+j,g,D.f(.319,.961));
       }
       if(D.p(.381)){
          double size=D.f(5.,21.)*q.scale;
          P a=base+P{D.f(-47.,41.),D.f(-7.,24.)}*q.scale;
          {Opacity o(.41);ellipse(a+P{.31*size,.07*size},size,.24*size,0x65522c);}
          banks::rock(a,size,D.f(.23,.57),seed,0xba954b,0x826334,0xe4b86a);
       }
   }
}
inline void palm(const Survey&town,P location,double h,int id,bool fan=false,double slope=0.,double breadth=1.,double lift=0.){
    P p=town.foot(location,lift);double size=h*town.zoom(location);
    if(!town.v.sees(p,size*1.63))return;
    const bool cool=id%2==0;
    double haze=.014+.287*step(1620.,11100.,location.y)+.451*step(.197,.091,town.v.pitch)*step(1780.,582.,town.v.span);
    Grove g=(fan?woods::palmyra:(cool?woods::palmGreen:woods::date)).veil(haze);
    if(fan)woods::fanTree(p,size,id,g,slope,breadth);
    else woods::dateTree(p,size,id,g,slope,breadth);
}
}
