#pragma once
#include "ward.hpp"
namespace shore::courtArt {
using namespace ford;
// The watered gardens are set out with a line and pegs on the ground.
// Planes are projected individually to keep perspective through the rise.
struct Garden {
    const Survey&s;
    P origin;
    double w,d,turn,rise;
    int seed;
    P soil(double u,double v)const{
       P delta={w*u,d*v};
       return origin+spin(delta,turn);
    }
    P at(double u,double v,double h=0.)const{return s.foot(soil(u,v),rise+h);}
    double scale()const{return s.zoom(origin);}
    void plot(double l,double a,double r,double b,C c,C e=0,double width=1.,double h=0.)const{
       paint({at(l,a,h),at(r,a,h),at(r,b,h),at(l,b,h)},c,e,width*scale());
    }
    void channel(double l,double a,double r,double b,const Paint&g,bool rim=true)const{
       double e=13./w,f=13./d;
       plot(l-e,a-f,r+e,b+f,g.plaster,g.earth,7.);
       plot(l,a,r,b,0x38716c,g.base,4.);
       if(rim)plot(l+.63*e,a+.24*f,r-.63*e,b-1.01*f,0x659c82);
       line(at(l,a),at(r,a),0xa7c69d,4.4*scale());
       if(screen(w*(r-l)*scale())<1.4)return;
       Dice D(4712+seed*573+int(l*1545));
       for(int i=0;i<35;i++){
          double x=D.f(l,r),y=D.f(a,b);
          double extent=min((r-l)*.129,D.f(.009,.061));
          Opacity relief(.41+.242*cos(timeL*1.643+i*1.65));
          line(at(max(x-extent,l),y),at(min(r,x+extent*.357),y),i%3?0xb8d9b0:glisterWhite,2.74*scale());
       }
    }
    void flower(double x,double y,double h,int id,C bloom)const{
       P base=at(x,y);double k=scale()*h;
       if(!s.v.sees(base,k*1.16)||screen(k)<.43)return;
       Place local(base,k);
       double sway=.064*woods::breath(timeL,id);
       P tip={sway,-.86};
       C stem=0x405831;
       line({},tip,stem,.086);
       for(int i:{-1,1}){
           P up={sway*.54,-.39},end={sway+i*.421,-.61+.11*i};
           blade(up,up+P{i*.16,-.31},end,.154,0x78923d);
       }
       woods::bloomlet(tip,.224,id,bloom,0x6d3521);
    }
    void bed(double u,double v,double a,double b,int id,int position)const{
       C bloom=(position%2==0?0xd44927:0xf1c345);
       double x=.5*(u+a),z=.5*(v+b);
       P origin=at(x,z);
       double w0=(a-u)*w,d0=(b-v)*d;
       double unit=scale();
       if(!s.v.sees(origin,max(w0,d0)*unit))return;
       plot(u,v,a,b,0x5a7038,0x35462b,6.13);
       double inset=.028;
       double dx=(a-u)*inset,dz=(b-v)*inset;
       plot(u+dx,v+dz,a-dx,b-dz,0x8b9f42,0xc3bc5c,5.56);
       double height=34.;
       for(int j:{0,1}){
          double h=j==0?b:v;
          plot(u,h,a,h,0x466334);
          P l=at(u,h),r=at(a,h);
          P hem={0.,-14.*unit};
          paint({l,r,r+hem,l+hem},0x37522d);
          line(l+hem,r+hem,0xa3b243,6.8*unit);
       }
       // An oval flower carpet, arranged as four veined leaves.
       P p=at(x,z,2.);
       P xAxis=(at(a,z)-at(u,z))*.43;
       P yAxis=(at(x,v)-at(x,b))*.437;
       {
          Place patch(p,xAxis,yAxis);
          double phase=rnd(id,111);
          if(screen(1.)>=3.1){
             for(int i=0;i<4;i++){
                double a=pi*i*.5+.68+phase*.213;
                P tip=vec(a)*1.13;
                Stroke leaf=Stroke(tip*.133).Q(vec(a+.76)*.841,tip,8).Q(vec(a-.74)*.857,tip*.133,8);
                paint(leaf,i%2?0x3d6334:0x487334,0xced065,.031);
                line(tip*.221,tip*.897,0x92a848,.034);
             }
             disk({},.157,0x6e963d,0xe2ce77,.037);
          }
       }
       Dice D(1952+id);
       int n=int(max(9.,.097*abs(w0)));
       for(int j=0;j<n;j++){
          double a1=D.f(.094,.911),a2=D.f(.026,.977);
          double xx=mix(u,a,a1),yy=mix(v,b,a2);
          int s=D.pick(4);
          if(s<2)yy=mix(v,b,s==0?.111:.905);
          else xx=mix(u,a,s==2?.112:.89);
          double l=D.f(.341,1.455);
          flower(xx,yy,height*l,id*171+j,j%7==0?0xffe3a8:bloom);
       }
    }
    void lineOfTrees(double x,double v,double b,double h,int n,int id)const{
       for(int i=n-1;i>=0;i--){
           double z=mix(v,b,(i+.49)/n);
           P site=soil(x,z);
           double size=h*(.971+.091*rnd(id,i));
           if(i%4!=2)s.spindle(site,size,id+i,rise,.126);
           else s.tree(site,size*.737,id+17*i,3,rise,.497);
       }
    }
    void formal(int n,bool pools=true)const{
       if(!s.v.sees(at(.5,.5),max(w,d)*scale()))return;
       Paint g=s.kilnAt(origin,.619);
       plot(-.031,-.027,1.028,1.027,g.light,g.earth,11.);
       plot(-.026,-.023,1.023,1.023,0xc6b665,g.plaster,3.);
       plot(.033,.025,.968,.971,0xdfba76,0x887741,8.);
       for(int j=0;j<n;j++){
          double v=.047+.91*j/n,f=.91/n-.041;
          for(int k=0;k<2;k++){
             double x=.104+.476*k;
             bed(x,v,x+.317,v+f,seed*97+j*9+k,k+j);
          }
       }
       if(pools){
            channel(.477,.023,.523,.989,g,true);
            double y=.47;
            if(n%2==0)channel(.119,y,.882,y+.036,g,false);
            P p=at(.5,y+.013,7.);
            double size=scale()*min(w,d);
            fountain(p,size*.211,size*.131,seed,g.milk(.66));
       }
       for(double x:{.039,.964})lineOfTrees(x,.02,.976,min(w,d)*.172,5,seed+int(19*x));
       for(double x:{.367,.631}){
          for(double z:{.051,.948}){
              int id=seed+int(x*13)+int(z*3);
              s.bush(soil(x,z),std::min(71.,w*.063),id,rise,id*19);
          }
       }
       line(at(-.014,-.013,11.),at(1.018,-.013,11.),g.earth,16.*scale());
       line(at(-.014,-.013,17.),at(1.018,-.013,17.),g.light,7.*scale());
    }
};
}
