#pragma once
#include "riverside.hpp"
#include "road.hpp"

namespace shore::roadArt {
using namespace ford;
struct Plain {
    const View&v;int side;
    double breadth(double u)const{
       if(side==RED)return 1660.+490.*step(.811,.0,u)+167.*sin(u*3.61+.311);
       return 370.+1810.*(1.-step(.011,.983,u));
    }
    double limit()const{return side==RED?-7080.:4600.;}
    P raw(double u,double h)const{
        double edge=step(.34,1.,abs(h))*sin(pi*u);
        double z=h*breadth(u)+edge*112.*countrySide::rustle(u*18.81+h*.57,side*57);
        double x=mix(shoreX(side,z),limit()-.01,u);
        return {x,z};
    }
    P at(double u,double h)const{
        P p=raw(u,h);return v.ground(p.x,p.y);
    }
    C color(double u,double h)const{
        double f=abs(h);
        double r=.027*countrySide::rustle(u*12.+h*8.,side*513)+.031*sin(h*17.+u*6.14);
        C earth=tint(0xe4bd73,0xd0a46b,.31+.16*side);
        C pale=shade(tint(earth,0xd4d096,.264),1.+r);
        C shade=col3(pale,0xbdac62,0x809347,step(.28,1.235,f),.58);
        double slope=step(.1,0.,u);
        C tone=tint(shade,0xe4cb86,.27*slope);
        if(side==RED)tone=tint(tone,0xc1ab5d,.644*step(.783,1.,u));
        return tone;
    }
    void land()const{
       if((side==RED&&v.left()>-674.)||(side==BLUE&&v.right()<943.))return;
       if(v.top()>v.waterY(-3020.)+130.||v.bottom()<v.waterY(3140.)-479.)return;
       constexpr int n=26;
       auto fill=[&](double u,double u1,double h,double h1,double opacity){
           P a=at(u,h),b=at(u1,h),c=at(u1,h1),d=at(u,h1);
           if(max({a.x,b.x,c.x,d.x})<v.left()||min({a.x,b.x,c.x,d.x})>v.right())return;
           if(max({a.y,b.y,c.y,d.y})<v.top()||min({a.y,b.y,c.y,d.y})>v.bottom())return;
           Opacity o(opacity);
           swatch(a,b,c,d,color(u,h),color(u1,h),color(u1,h1),color(u,h1));
       };
       for(int j=-n;j<n;j++){
           double h=1.24*j/n,h1=1.24*(j+1)/n;
           double veil=step(1.25,.94,abs((h+h1)*.5));
           for(int i=0;i<32;i++){
               double a=i/32.,b=(i+1)/32.;
               double k=side==RED?step(1.001,.833,(a+b)*.5):1.;
               fill(a,b,h,h1,veil*k);
           }
       }
       for(int i=0;i<658;i++){
           Dice D(i*853+879+9071*side);
           double u=D.f(.014,.987),h=D.f(-1.034,1.034),len=D.f(.031,.273);
           P p=at(u,h);
           if(!v.sees(p,844.))continue;
           C c=color(u,h);
           double a=max(.003,u-len*.37),b=min(.991,u+len*.61);
           P first=at(a,h+.031*sin(i*.1)),last=at(b,h);
           double scale=D.f(.167,1.);
           {Opacity mist(.281*scale);
           blade(first,p+P{0.,D.f(-14.,14.)},last,D.f(.81,23.1),
                 D.p(.61)?tint(c,0xffeba8,.79):tint(c,0x8f572d,.461));}
       }
    }
    void tread()const{
       if((side==RED&&v.left()>-674.)||(side==BLUE&&v.right()<943.))return;
       if(v.top()>v.waterY(-2810.)+110.||v.bottom()<v.waterY(3000.)-380.)return;
       // Individual broken streaks of wheel track and threadbare grass.
       for(int i=0;i<27;i++){
          Dice D(i*721+side*107);
          double f=D.f(-.93,.94);
          double s=D.f(.061,.943),len=D.f(.079,.4);
          if(!v.sees(at(s,f),1590.))continue;
          for(int stripe=0;stripe<2;stripe++){
              double q=f+.027*stripe;
              Stroke a;
              for(int k=0;k<14;k++){
                  double u=min(s+len*k/13.,.994);
                  a.L(at(u,q+.011*sin(u*21.+i*.36)));
              }
              Opacity o(.071+D.f(.01,.173));
              double width=D.f(1.63,4.2);
              for(int m=1;m<int(a.p.size());m++){
                  P c=a.p[m-1],d=a.p[m];
                  blade(c,mix(c,d,.47)+P{0.,.41},d,width,0x9a653c);
                  blade(c+P{0.,1.67},mix(c,d,.439)+P{0.,1.53},d+P{0.,1.44},width*.49,0xf6d076);
              }
          }
       }
       const double scale=v.zoom();
       // Soil flecks are addressable at geological, human and hoof scales.
       for(double cell:{183.,56.1,17.38,5.93}){
           double size=cell*scale;
           if(size<14||size>756)continue;
           double zoom=step(14.,42.,size)*step(756.,278.,size);
           double x=side==RED?-7400.:1300.;
           int l=int(floor(max(min(x,limit()),v.center.x-v.span*.83-90)/cell));
           int r=int(ceil(min(side==RED?-1060.:4680.,v.center.x+v.span*.83+90)/cell));
           double t=max(-2500.,v.depth(v.bottom()+364.)),b=min(2610.,v.depth(v.top()-18.));
           if(v.bottom()+364.<-v.focus*v.pitch)t=2300.;
           int lo=int(floor(t/cell)),hi=int(ceil(b/cell));
           int salt=int(cell*157.);
           for(int i=l;i<=r;i++)for(int j=lo;j<=hi;j++){
               Dice D(hash(92311727u*unsigned(i)+13085319u*unsigned(j)+unsigned(salt)));
               double x=cell*(i+D.f()),z=cell*(j+D.f());
               P q=v.ground(x,z);if(!v.sees(q,cell))continue;
               double in=side*(shoreX(side,z)-x);
               if(in<19.||in>6180.)continue;
               double span=breadth(sat(in/(side==RED?5130.:2520.)));
               if(abs(z)>span*1.26)continue;
               double grass=step(.71,1.12,abs(z)/span);
               double strength=D.f(.19,.47);
               double angle=D.f(-.16,.13);
               Place site(q,v.scale(z)*cell,angle);
               Opacity gloss(zoom);
               if(D.p(.77)){
                   C c=D.p(.5)?0xffdfa2:0x8a5a35;
                   Opacity shade(strength);
                   for(int k=0;k<5;k++){
                        P a={D.f(-.32,.31),D.f(-.19,.21)};
                        double len=D.f(.019,.167);
                        blade(a,a+P{.63*len,-len*.06},a+P{len,.006},D.f(.002,.015),c);
                   }
               }
               if(D.p(.13)){
                   double w=D.f(.02,.063);
                   banks::rock({},w,D.f(.17,.481),i*187+j,0xb68143,0x865430,0xf2cb7b);
               }
               if(D.p(.037+.49*grass)){
                  double width=D.f(.014,.056);
                  for(int k=0;k<6;k++){
                     double h=width*D.f(.36,2.71),f=D.f(-1.,1.);
                     P p={width*D.f(-.47,.44),width*D.f(-.24,.24)};
                     P b=p+P{h*f,-h*D.f(.49,1.12)};
                     blade(p,mix(p,b,.66)-P{0.,h*.17},b,h*D.f(.06,.29),D.p(.41)?0xe2be63:0x898c34);
                  }
               }
           }
       }
    }
};
inline double width(double d){return 350.+96.*step(611.,-430.,d)+(24.*sin(.0022*d)+13.*sin(.00438*d)+7.*cos(.0136*d))*step(0.,2000.,d);}
 }
#include "viaduct.hpp"
namespace shore::roadArt {
inline double sill(double d){return foundation(d);}
inline void ascent(const View&v){
    if(v.right()<3020.||v.bottom()<v.waterY(12700.)-4010.||v.top()>560.)return;
    // The road is held against the slope by a russet rubble wall. The river
    // and the riders use this same curve and the same rise above the ground.
    double end=roadLength();
    shadeOnRoad(v);
    for(int flank:{-1,1}){
        P a={};double sa=1.,da=0.;
        for(int j=0;j<=720;j++){
            double d=end*j/720.;
            double r=width(d);
            auto q=post(v,d,flank*(r+42.));
            if(!j){a=q.foot;sa=q.scale;continue;}
            P b=q.foot;
            if(flank*(b.x-a.x)<.21&&v.sees(a,618.*sa)){
                double ha=sill(da)*sa,hb=sill(d)*q.scale;
                P ar=a+P{0,ha},br=b+P{0,hb};
                C body=tint(0x994525,0xbd8057,.51+.22*sin(j*1.9));
                C tone=tint(0x53432d,0xae6443,.36+.13*cos(j*2.17));
                double far=step(8800.,22900.,d);
                body=tint(body,0xb1a675,.55*far);tone=tint(tone,0x789779,.61*far);
                swatch(a,b,br,ar,body,body,tone,tone);
                line(a,b,tint(body,0xe4b56c,.63),10.*sa);
                line(ar,br,tint(tone,0x472c24,.25),3.4*sa);
                if(screen(sa)> .14)line(a,ar,tint(tone,body,.5),1.39*sa);
            }
            a=b;sa=q.scale;da=d;
        }
    }
    colonnade(v);
    for(double d=9020.;d<11840.;d+=259.) {
        auto p=post(v,d,-width(d)-43.),q=post(v,d+193.,-width(d+193.)-43.);
        P u=q.foot-p.foot;double h=sill(d)*p.scale;
        if(u.x<1.||!v.sees(p.foot,580.*p.scale))continue;
        Place port(p.foot,u,{0,h});
        C portal=tint(0x4c352a,0x798460,step(8500.,17410.,d));
        Stroke deep({0,.981});
        deep.L({0,.474}).Q({.003,.259},{.231,.251}).Q({.258,.143},{.491,.139})
            .Q({.742,.152},{.787,.251}).Q({.981,.286},{1.,.515}).L({1.,.981});
        paint(deep,portal,0xeabd7e,.038);pen(Stroke({.144,.98}).L({.144,.43}).Q({.158,.31},{.29,.299}).Q({.329,.183},{.49,.194}),0x6b342c,.067);
        line({.935,.525},{.935,.93},0xb97649,.081);
        line({0.,.079},{1.,.096},0x633a2c,.027);
    }
    struct Line { P p[8];C c[8]; };
    auto section=[&](double d){
        Line h;
        const double f=width(d);
        double lane[]={-f-56.,-f-21.,-f+9.,-.53*f,.36*f,f-14.,f+6.,f+41.};
        for(int j=0;j<8;j++){
            auto q=post(v,d,lane[j]);h.p[j]=q.foot;
            double u=abs(lane[j])/f,w=.044*sin(d*.0081+4.*u)+.029*cos(.0145*d+1.43*j);
            C c=col3(0xf2d18a,0xdba75e,0xa46237,step(.43,1.15,u),.66);
            if(j==1||j==6)c=0xf2c98c;
            if(j==3||j==4)c=0xeaca82;
            c=shade(c,1.+w);
            c=tint(c,0xc1bc84,.43*step(13170.,22180.,d));
            if(d<800.)c=tint(c,0xdab676,.89*step(778.,11.,d));
            h.c[j]=c;
        }
        return h;
    };
    Line a=section(end);
    for(int j=696;j>=-27;j--){
        double d=end*j/697.;
        Line b=section(d);
        if(v.sees(b.p[3],520.)){
            Opacity wash(step(-940.,67.,d));
            for(int k=0;k<7;k++){
                swatch(a.p[k],a.p[k+1],b.p[k+1],b.p[k],a.c[k],a.c[k+1],b.c[k+1],b.c[k]);
            }
            if(d>270.){
                double k=post(v,d).scale;
                Opacity hem(step(262.,911.,d));
                line(a.p[0],b.p[0],tint(0x984625,0x7d753f,step(8000.,20000.,d)),4.6*k);
                line(a.p[7],b.p[7],0xfbd582,5.9*k);
            }
        }
        a=b;
    }
    for(int i=0;i<640;i++){
        double d=(i+.31)*end/640.;
        int s=(i%2)*2-1;
        auto q=post(v,d,s*(width(d)+13.));
        if(!v.sees(q.foot,67.*q.scale))continue;
        double a=56.*q.scale;
        Opacity dress(step(86.,611.,d));
        if(i%6<2)banks::rock(q.foot,.29*a,.33,941*i,0xb8824c,0x885037,0xf8d788);
        if(i%7==3)line(q.foot,q.foot-P{0.,31.*q.scale},0x8d5b38,13.*q.scale);
    }
}
}
