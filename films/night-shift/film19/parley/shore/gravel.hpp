#pragma once
#include "roads.hpp"
namespace shore::ghat {
using namespace ford;
struct Cutline {
    const View&v;
    int side;
    double shore(double z)const{
        double s=side*1.61;
        double swell=5.73*sin(z*.026+s)+3.36*cos(.074*z+s)+1.61*sin(z*.194+.55*s)+.87*sin(.324*z+.099*v.t)+.351*sin(.718*z-.15*v.t);
        double surge=step(47.,50.,v.t)*step(60.,54.,v.t);
        return swell+(1.14+1.1*surge)*sin(v.t*1.83+.038*z+s);
    }
    P at(double z,double d=0)const{
        return bankAt(v,side,z,d+shore(z),.022*max(0.,d));
    }
    void beach()const {
       if(!v.sees(v.bank(side,0),553.))return;
       constexpr double cut[]={-137.,-122.,-98.,-80.,-65.,-51.,-39.,-28.,-19.,-12.,-7.,-3.,0.,1.6,3.5,6.,8.,12.,17.,24.,33.,46.,61.,78.,99.,113.,137.,160.};
       constexpr int count=sizeof(cut)/sizeof(double);
       struct Frame {P p[count];C c[count];double a[count];};
       auto section=[&](double z){
          Frame r;
          double scatter=countrySide::rustle(z*.045,side*137+944);
          double wet=1.015+.144*scatter;
          double dry=.978+.178*sin(z*.057+.151*side);
          double sun=1.+.021*sin(z*.49+side)+.024*scatter+.019*sin(z*.181+side*.46);
          for(int i=0;i<count;i++){
             double d=cut[i];
             r.p[i]=at(z,d*(d<0?wet:dry));
             double wash=sat(.5+scatter*.16+.207*cos(.137*z+d*.174));
             C damp=col3(0x9ab587,0xc9ae72,0xaa824f,inc(-71.,1.1,d),.73);
             C sand=col3(0x856039,0xcfa35e,0xdec17a,inc(.47,58.,d),.36);
             C c=tint(damp,sand,step(-1.4,3.6,d));
             c=tint(c,0x2a7569,.396*step(-22.,-108.,d));
             c=tint(c,0x756b3d,.18*step(-23.,-2.,d)*step(4.,0.,d));
             c=shade(c,sun+.061*(wash-.5));
             // The shoal disappears around the two end piers, latest
             // where dry sand lies against the step and first in deep water.
             double tip=237.+46.*step(-81.,5.,d)+4.76*sin(.109*d+side);
             r.c[i]=c;r.a[i]=step(-137.,-8.,d)*step(154.,8.,d)*step(320.,tip,abs(z));
          }
          return r;
       };
       Frame a=section(-322.);
       for(int j=1;j<=230;j++){
            double z=-322.+j*2.8;
            Frame b=section(z);
            if(v.sees(a.p[12],169.)){
                for(int k=1;k<count;k++){
                   Opacity opacity(.5*(a.a[k-1]+a.a[k]));
                   swatch(a.p[k-1],a.p[k],b.p[k],b.p[k-1],a.c[k-1],a.c[k],b.c[k],b.c[k-1]);
                }
            }
            a=b;
       }
    }
    void stone(double z,double d,double w,int id)const{
        P p=at(z,d);double k=w*v.scale(z);
        if(!v.sees(p,k*1.7)||screen(k)<.17)return;
        Place chip(p,k,.084*cos(id*3.17));
        Dice D(id);
        double pea=D.f(.4,1.17),flat=D.f(.537,.873);
        double ss=step(-51.,9.,d);
        double lens=screen(1.);
        C tones[]={0x7b5638,0x7e6742,0xad7141,0xa99768,0xc1a870,0x725845,0x796960,0x8b8239,0xae8c57,0xb5754d,0xb7975e};
        C base=tint(0x668363,tones[D.pick(11)],.27+.71*ss);
        C shadow=tint(0x4b6e58,0x533723,.28+.66*ss);
        C shine=tint(base,0xffedb4,D.f(.29,.83));
        if(lens<1.5){ellipse({},.843,.573*flat,base);return;}
        // The landward sides of the rounder pebbles are damp amber.
        {
            Opacity o(.35);
            ellipse({.23,.125},1.03,.357,shadow);
            ellipse({-.02,.082},.839,.328,shadow);
        }
        Stroke a({-.93,.057});
        a.B({-1.092,-.19*pea},{-.675,-flat*pea},{-.243,-flat*pea},6)
         .Q({.669,-flat*pea},{.931,-.17*pea},6).Q({1.097,.143},{.321,.163},5).B({.034,.197},{-.757,.256},{-.93,.057},4);
        paint(a,base,shadow,.049);
        paint(Stroke({-.964,-.067}).Q({-.697,-flat*pea},{-.251,-flat*pea},6)
              .Q({.47,-flat*pea},{.771,-.323*pea},6).Q({.098,-.526*pea},{-.231,-.226*pea},5)
              .Q({-.434,-.156*pea},{-.964,-.067},6),tint(base,shine,.87));
        paint(Stroke({.839,-.247*pea}).Q({.552,-.012},{-.39,.129},5).Q({.791,.247},{.91,-.031},5),tint(base,shadow,.66));
        if(lens>4.3){
            taper(Stroke({-.789,-.259*pea}).Q({-.649,-.547*flat*pea-.13},{-.21,-flat*pea+.047},7),
                  shade(shine,1.211),.068,.023);
            for(int i=0;i<6;i++){
               P p={D.f(-.64,.69),D.f(-.327*pea,.067)};disk(p,D.f(.013,.047),D.p(.54)?shine:tint(shadow,base,.47));
            }
        }
    }
    void shingle()const{
        if(!v.sees(v.bank(side,0),536.))return;
        // Small intermittent groups leave room for the foot's imprint.
        for(int i=0;i<196;i++){
           int id=61467+77*i+side*2611;
           Dice D(id);
           double z=D.f(-305.,305.);
           double size=D.f(.48,1.27);
           double in=D.p(.63)?D.f(-48.,42.):D.f(-106.,112.);
           if(!v.sees(at(z,in),49.))continue;
           double width=(pow(D.f(),2)*2.675+.16)*(.94+.077*size);
           double count=1+D.pick(8);
           if(D.p(.33))count*=1.7;
           double wet=step(-77.,4.,in);
           {
              Opacity glaze(.22+.651*wet);
              for(int j=0;j<count;j++){
                 double a=z+D.f(-1.,1.)*D.f(.59,16.),d=in+D.f(-1.,1.)*D.f(.74,14.3);
                 double w=j==0?width:width*D.f(.09,.57);
                 stone(a,d,w,id*11+j);
              }
           }
           if(abs(in)<24.1){
               double k=v.scale(z);
               double a=D.f(.61,5.12)*k;
               P p=at(z,in);
               Opacity dry(.22+.36*wet);
               blade(p-P{a*.611,0.},p-P{.15*a,a*.131},p+P{.7*a,0.},.12*a,D.p(.38)?0xfad994:0x85693a);
           }else if(in>34.&&D.p(.081)){
              banks::rushes(at(z,in),D.f(2.9,7.5)*v.scale(z),id,.22,woods::cinder,5);
           }
        }
        for(int j=0;j<76;j++){
           double z=-293.+j*7.9;
           double k=v.scale(z);
           P p=at(z);
           if(!v.sees(p,36.))continue;
           double u=sin(z*.27+timeL*2.21);
           int id=819+48*j+side*17;
           Stroke f(p);for(int i=1;i<=7;i++)f.L(at(z+i*1.16,.29*sin(i*2.4+timeL*.78)));
           {Opacity dark(.378+.187*abs(u));pen(f,0x755c34,.761*k);}
           {Opacity bright(.274+.22*u);pen(offset(f,{-.924*k*side,0}),0xf6db96,.595*k);}
           double l=(.62+.981*rnd(id))*k;
           double d=-2.-9.82*rnd(id,71);
           if(rnd(id,43)>.18){
              double x=(.78+.16*cos(6.*u))*l;
              P hot=at(z,d);
              Opacity flash(.47+.31*u);
              arc(hot,{x,0},{0,x*.23},.19,2.44,0xfdebbb,.38*k,7);
              disk(hot+P{.64*l,-.17*l},.186*l,glisterWhite);
           }
           if(rnd(id,63)>.43){
              P stem=at(z-1.7,-18.-21.*rnd(j,13)+1.12*u);
              Opacity glaze(.341+.25*u);
              blade(stem-P{2.56*l,0},stem+P{0.,-.44*l},stem+P{3.71*l,.017},.197*l,0xc7ddac);
           }
        }
    }
};
inline void toe(const View&v,int side){
    Cutline edge{v,side};
    edge.beach();edge.shingle();
}
}
