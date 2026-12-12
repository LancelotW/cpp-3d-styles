#pragma once
#include "residence.hpp"
namespace shore::courtArt {
using namespace ford;
// x and depth in the country. A and B are the corners of the plot, lift
// follows the little retaining walls between stepped streets.
struct Survey {
    const View&v;
    int side;
    P foot(P site,double rise=0.)const{return v.project(site.x,bed(site.x,site.y)-rise,site.y);}
    double zoom(P site)const{return v.scale(site.y);}
    Paint kilnAt(P site,double lime=0.,double haze=0.)const{return fired(v,side,site.y,lime,haze);}
    template<class F>
    void plot(P site,double rise,double scale,double radius,F build)const{
       P q=foot(site,rise);double k=zoom(site)*scale;
       if(!v.sees(q,k*radius))return;
       Place ground(q,k);build();
    }
    void tree(P site,double height,int id,int type=-1,double rise=0.,double spread=1.)const{
       P p=foot(site,rise);double h=height*zoom(site);
       if(!v.sees(p,h*1.5))return;
       auto wood=woods::hue(type<0?id:type);
       auto g=wood.veil(.034+.26*step(2060.,11200.,site.y)+.42*portrait(v)*step(930.,3940.,site.y));
       longShadow(p,h*.37,h*.69,id,g.deep);
       woods::tree(p,h,spread,id,g,(rnd(id,4)-.5)*.183,.897);
    }
    void spindle(P site,double height,int id,double rise=0.,double breadth=.122)const{
       P p=foot(site,rise);double h=height*zoom(site);
       if(!v.sees(p,h*1.31))return;
       auto g=woods::dusk.veil(.064+.17*step(2010.,7810.,site.y)+.341*portrait(v));
       longShadow(p,h*.105,h*.461,id,g.deep);
       woods::spindle(p,h,breadth,id,g);
    }
    void bush(P site,double width,int id,double rise=0.,int type=-1)const{
       P p=foot(site,rise);double w=width*zoom(site);
       if(!v.sees(p,w*1.43))return;
       auto wood=woods::hue(type<0?id:type);
       auto g=wood.veil(.054+.263*step(2410.,11320.,site.y)+.35*portrait(v));
       banks::shrub(p,w,id,g);
    }
    void bastion(P site,double w,double h,int seed,int mode=1,double rise=0.)const{
       plot(site,rise,1.,h*1.32+w*1.33,[&]{
          auto stone=kilnAt(site,.218);
          longShadow({},w,h,seed,stone.earth);
          Bastion{{},w,h,seed,stone}.paintStone(mode);
       });
    }
    void wall(P a,P b,double h,int bays,int id,bool pierced=false,double riseA=0.,double riseB=0.)const{
       P x=foot(a,riseA),y=foot(b,riseB);
       auto g=kilnAt((a+b)*.5,.087);
       double height=(zoom(a)+zoom(b))*.5*h;
       if(!bounds(min(x.x,y.x)-.17*height,min(x.y,y.y)-height*1.431,max(x.x,y.x)+height,max(x.y,y.y)+height*.46))return;
       P dir={height*.813,height*.163};
       {Opacity low(.27);paint({x,y,y+dir,x+dir},g.ink);}
       rampart(x,y,height,bays,id,g,pierced);
    }
    void street(P a,P b,int n,double meanH,int id,double riseA=0.,double riseB=0.,double offset=60.,double hush=.0)const{
       P pa=foot(a,riseA),pb=foot(b,riseB);
       double length=abs(b.x-a.x),w=length/n;
       if(!bounds(min(pa.x,pb.x)-w,min(pa.y,pb.y)-meanH*2.15-w*.93,max(pa.x,pb.x)+w*1.56,max(pa.y,pb.y)+meanH+offset))return;
       double ratio=(b.y-a.y)/(b.x-a.x);
       double tilt=std::clamp(-ratio*v.pitch*.86,-.143,.143);
       double frontage=std::clamp(1.06-.03*abs(ratio),.897,1.14);
       // Paint starting from the high end of the street.
       for(int j=0;j<n;j++){
          int k=b.y>a.y?n-j-1:j;
          int seed=id*227+k*17;
          Dice D(71149+seed);
          double u=(k+.481+D.f(-.112,.102))/n;
          P pos=mix(a,b,u)+P{0.,D.f(-offset,offset)};
          double scale=zoom(pos);
          double rise=mix(riseA,riseB,u);
          double width=w*frontage*D.f(.879,1.148);
          double h=D.f(.653,1.317)*meanH;
          auto ink=kilnAt(pos,.28,hush);
          P foot0=foot(pos,rise);
          if(!v.sees(foot0,(width+h)*scale*1.37))continue;
          double skew=tilt+D.f(-.025,.041);
          bool direct=D.p(.197);
          if(D.p(.078)){
             if(D.p(.46))spindle(pos,h*1.317,seed,rise);
             else tree(pos,h*1.02,seed,k*7,rise,.69);
             continue;
          }
          Place l(foot0,scale);
          house({},width,h,seed,ink,skew,direct,.837);
          if(D.p(.679)){
             P q={width*D.f(-.54,.527),h*D.f(.004,.057)};
             auto green=woods::hue(k+3).veil(.13);
             banks::shrub(q,min(width,h)*D.f(.093,.254),id*389+k,green);
          }
       }
    }
    void avenue(P a,P b,int n,double size,int seed,double height=0.)const{
       P pa=foot(a,height),pb=foot(b,height);
       if(!bounds(min(pa.x,pb.x)-size,min(pa.y,pb.y)-size*1.61,max(pa.x,pb.x)+size,max(pa.y,pb.y)+size*.53))return;
       for(int j=0;j<n;j++){
           int k=b.y>a.y?n-j-1:j;
           Dice d(seed*839+k);
           P p=mix(a,b,(k+.43+d.f(-.096,.096))/n)+P{d.f(-.177,.169),d.f(-.086,.096)}*size;
           double h=size*d.f(.653,1.472);
           if(k%5==4)spindle(p,h*1.107,seed*517+k,height,.119);
           else if(d.p(.74))tree(p,h,seed*83+k,k*7,height,d.f(.641,1.141));
           else bush(p,h*.76,seed*173+k,height);
       }
    }
    void ledge(P a,P b,double width,double rise,double low,int n,int id,bool trim=true)const{
       P p=foot(a,low),q=foot(b,low),u=foot(a,rise),r=foot(b,rise);
       double h=rise-low;
       if(!bounds(min(p.x,q.x)-width,min(r.y,u.y)-.49*h,max(p.x,q.x)+width,max(p.y,q.y)+.847*h))return;
       auto g=kilnAt(a,.29);
       P e=foot(a+P{0.,width},rise),f=foot(b+P{0.,width},rise);
       swatch(e,f,r,u,g.wall,g.light,g.light,g.plaster);
       swatch(p,q,r,u,g.base,g.earth,g.wall,g.light);
       line(p,q,g.ink,max(1.7,.031*h));
       line(r,u,g.plaster,max(4.,.092*h));
       line(mix(p,u,.817),mix(q,r,.817),g.earth,.061*h);
       if(trim){
          for(int j=0;j<n;j++){
             double f=(j+.5)/n;
             P x=mix(p,q,f),y=mix(u,r,f);
             P z=mix(x,y,.196);
             double step=abs(p.x-q.x)/n;
             double ht=(x-y).len();
             onyx(z,min(step*.59,ht*.54),ht*.513,g,id+j);
          }
       }
    }
    void lane(P a,P b,P c,P d,double wa,double wb,int seed,double r0=0.,double r1=0.,bool soft=false)const{
        auto verge=[&](double u,double side){
           P p=bez(a,b,c,d,u),t=bezder(a,b,c,d,u);
           double width=mix(wa,wb,u);
           double jag=.049*countrySide::rustle(u*25.+2.41*side,seed);
           return foot(p+t.unit().perp()*(width*(side+jag)),mix(r0,r1,u));
        };
        P l=verge(0.,-.5),r=verge(0.,.5);
        for(int i=1;i<=52;i++){
          double u=i/52.;
          P L=verge(u,-.5),R=verge(u,.5);
          if(v.sees(l,max(wa,wb)*1.63)){
             Opacity dust(soft?step(.031,.63,u):1.);
             C earth=tint(0xe7bd7a,0xd5ad75,.59*u);
             C light=tint(0xefd98a,0xd2b577,.68*u);
             C shadow=tint(0xaf7547,0xb8965b,.821*u);
             swatch(l,r,R,L,earth,light,earth,light);
             line(l,L,tint(shadow,earth,.36),max(1.5,.014*wa));
             line(r,R,tint(0xffdfa0,earth,.43),max(2.,.032*wa));
             for(double j:{.281,.731}){
                P t=mix(l,r,j),s=mix(L,R,j);
                Opacity rut(.197+.106*sin(i*.821));
                line(t,s,shadow,max(1.93,.017*wa));
             }
          }
          l=L;r=R;
        }
    }
};
}
