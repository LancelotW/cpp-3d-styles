#pragma once
#include "glass.hpp"
#include "beads.hpp"
namespace mirrors {
using namespace current;
inline Plate second;
inline void turncrest(P origin,double radius,double oval,double phase,double weight,int seed){
    if(radius<.8||weight<.007)return;
    double t=timeL;
    double unit=std::clamp(radius*.013,.21,2.34);
    auto rim=[&](double a,double d){
        double h=radius*(1.+.021*sin(11.*a+phase+t*4.33)+.011*sin(16.*a-phase-2.7*t)+.019*cos(5.*a+t));
        return origin+P{(h+d)*cos(a),oval*(h+d)*sin(a)};
    };
    for(int k=-2;k<=3;k++){
        int m=31;
        double r=k*unit*2.31;
        for(int j=0;j<m;j++){
            Dice d(seed+j*2011+k*19);double offset=d.f(.0,tau);
            double h=tau/m;
            double a=(j+d.f(-.819,.17))*h+phase+.112*t;
            double b=a+d.f(.329,1.63)*h;
            double q=d.f(.28,.84)+.19*sin(offset+2.87*t);
            if(k==0)q=.786+.19*sin(offset+3.97*t);
            if(d.p(.14)&&k!=0)continue;
            C shade=d.p(.612)?0xb6e0cb:k==0?pearl:0x6ab6a6;
            double width=unit*d.f(.488,1.513)*(k==0?1.529:.843);
            auto curve=[&](double u){return rim(u,r+unit*(.459*sin(23.*u+offset+4.1*t)+.383*sin(33.*u-phase-.792*t)));};
            P focus=curve(.5*(a+b));if(!visible(focus,abs(b-a)*radius+9.*unit))continue;
            {Opacity light(q*weight);swipe(a,b,width,shade,13,curve);}
            if(k==0||d.p(.441)){
                auto edge=[&](double u){return curve(u)+P{0,-.69*unit};};
                Opacity light(q*weight);
                swipe(a+.01,b-.009,width*.647,d.p(.183)?leaf:liquid::cream,13,edge);
            }
            if(k==1||k==-1){
                for(int dot=0;dot<4;dot++){
                    double theta=d.f(a,b),rr=unit*d.f(.313,1.46);
                    P p=rim(theta,r+unit*(d.f(-6.,6.)+2.3*sin(3.17*t+offset+dot*1.22)));
                    Opacity a(weight*q*.973);
                    disk(p,rr,d.p(.33)?foam:clear,liquid::ice,rr*.218);
                }
            }
        }
    }
}
inline void oldReflection(const View& v){
    if(v.shot!=Shot::old||v.t<103.36||v.t>105.124)return;
    double m=.64*between(v.t,103.36,103.67,104.87,105.124);
    turncrest({2.,151.},oldFront(v.t),.648,.0,m,84411);
}
// Guide the fold through the trunks themselves. On this one passage the
// line of the reflected skin bends to meet the corresponding line in the
// upright figures. The edges stay joined as the picture turns right-side up.
inline vector<double> stitch(const View& v,int width,double radius,double weight){
    Pair p(v);vector<double> d(width+1);
    for(int i=0;i<=width;i++){
        double x=v.left()+(i+.5)*v.span/width;
        auto& g=x<0?p.red:p.blue;
        double end=g.trunk(.72).y;
        double anchor=end;
        for(int k=0;k<20;k++){
            const auto& a=g.chain[k];const auto& b=g.chain[k+1];
            if((x-a.x)*(x-b.x)>0.||abs(a.x-b.x)<1.e-4)continue;
            anchor=mix(a.y,b.y,(x-a.x)/(b.x-a.x));break;
        }
        double u=step(54.,103.,abs(x));
        anchor=mix(anchor,g.eye.y+5.,u);
        double near=.881+.119*step(2.,30.,abs(x));
        double m=(anchor-v.center.y)*near;
        d[i]=2.*m*width/v.span*weight*step(189.,121.,abs(x));
    }
    return d;
}
// Both paintings remain alive, including the young reflected poses under
// the older ones. Moving inwards the eye crosses the front of the wave.
// On the way back it is the water itself that carries the earlier world away.
template<class Painter>inline void through(const View& v,Painter full){
    bool summer=v.shot==Shot::summer&&v.t>=138.558;
    bool below=v.shot==Shot::below&&v.t<107.54;
    if(!(summer||below))return;
    View other=v;
    other.shot=summer?Shot::signal:Shot::old;other.calf=false;
    double t=v.t;
    if(summer){
       double u=step(138.55,141.1,t);
       other.lens({1.4,145.-42.*u},683.+431.*u,.209);
    }else{
       other.lens({v.center.x/.48,32./.48-32.-v.center.y/.48},v.span/.48,.47);
    }
    double u=summer?step(cassia::touch,140.849,t):step(105.02,107.492,t);
    double tilt=summer?.582:.672;
    P center=summer?cassia::pool:P{.96,-55.84};
    double phase=summer?.83:1.02;
    double radius=v.span*(summer?1.183:1.082)*u;
    auto wave=aperture(center,radius,tilt,t,phase);
    int width=page.w,height=page.h;
    {
       Plate::Session layer(second,other,page.ss,sugar);
       full(other);
    }
    if(!summer)std::swap(page.raster,second.table.raster);
    if(radius<.21)return;
    double weight=step(.0,.048,u)*step(.943,.535,u);
    vector<double> shift;
    double scale=v.span/width;
    double softness=v.span*.164;
    auto fold=[&](int i,int j,bool after){
       if(shift.empty())return .0;
       double x=v.left()+(i+.5)*scale-center.x;
       double y=v.top()+(j+.5)*scale-center.y;
       double gap=hypot(x,y/tilt)-radius;
       double k=step(softness,-softness,gap);
       double m=shift[std::clamp(i,0,width)]*step(v.height()*.491,v.height()*.271,abs(y));
       return m*(after?1.-k:-k);
    };
    if(!summer&&weight>.001){
       shift=stitch(v,width,radius,weight);
       auto previous=page.raster;
       int jump=page.ss*5;
       for(int j=0;j<height;j++){
          auto p=page.raster.data()+j*width;
          double dy=fold(0,j,false);
          for(int i=0;i<width;i+=jump){
             double next=fold(i+jump,j,false),d=(next-dy)/jump;
             if(abs(dy)+abs(next)>.28){
               for(int x=i;x<min(i+jump,width);x++,dy+=d){
                   int y=std::clamp(int(j+.5+dy),0,height-1);p[x]=previous[x+y*width];
               }
             }
             dy=next;
          }
       }
    }
    {
      Clip passage(wave);
      auto input=second.table.raster.data();
      auto output=page.raster.data();
      const int k=page.ss;
      double widthCm=v.span/width,shimmer=std::min(widthCm*9.,widthCm*sqrt(radius)*.997)*weight;
      auto scan=[&](int j,int from,int to){
         if(from>=to)return;
         int row=j*page.w;
         if(weight<.008){std::copy(input+row+from,input+row+to,output+row+from);return;}
         double dy=(v.top()+(j+.5)*widthCm-center.y)/tilt;
         double arc=.229*dy+3.63*t;
         int jump=page.ss*4;
         auto sample=[&](int i){
            double dx=v.left()+(i+.5)*widthCm-center.x;
            double d=hypot(dx,dy);
            double ph=12.2*t-.32*d+.572*sin(.217*dx-3.5*t);
            double front=wavelet((radius-d)/std::max(4.,radius*.155));
            double pressure=shimmer/widthCm*(.36+.903*front);
            return P{pressure*(sin(ph)+.513*sin(arc+.03*dx)),
                  pressure*(1.481*cos(ph)+.254*sin(1.07*arc+.053*dx))+fold(i,j,true)};
         };
         P last=sample(from);
         for(int i=from;i<to;i+=jump){
            auto b=sample(i+jump);P o=last,d=(b-last)/jump;
            for(int x=i;x<min(to,i+jump);x++){
                int sx=std::clamp(int(x+.5+o.x),0,width-1),sy=std::clamp(int(j+.5+o.y),0,height-1);
                output[row+x]=input[sx+width*sy];o+=d;
            }
            last=b;
         }
      };
      for(int j=page.top;j<page.bot;j++){
         const auto& spans=page.extra[j];
         if(spans.empty())scan(j,page.left[j],page.right[j]);
         else for(auto p:spans)scan(j,p.first,p.second);
      }
    }
    turncrest(center,radius,tilt,phase,weight*(summer?.83:.746),24141);
    double delayed=radius-.066*v.span*(.571+.434*u);
    if(delayed>0)turncrest(center,delayed,tilt,phase+.26,.251*weight,21913);
}
}
