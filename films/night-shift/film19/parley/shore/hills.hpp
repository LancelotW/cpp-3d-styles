#pragma once
#include "clouds.hpp"
namespace shore::countrySide {
using namespace ford;
// Silver-green receding folds. Elevations are compressed as the view
// approaches the waterline. The valley remains visible between the shoulders.
inline double reveal(const View&v){return pow(std::max(.035,v.pitch/.485),.731);}
inline double haze(const View&v,double z){
    return sat(.12+.28*step(6400.,20000.,z)+.14*step(2000.,485.,v.span));
}
inline double rustle(double x,int seed){
    return .56*sin(x*1.04+seed*1.28)+.28*sin(2.835*x+seed*2.34)+.104*sin(6.453*x+seed*.57)+.061*cos(10.9198*x+seed*4.423);
}
inline double spire(double u,int seed){
    double h=.44+.18*cos(u*11.+seed*2.11)+.13*cos(u*23.93+seed*1.8)
                     +.09*sin(u*32.667-seed)+.034*sin(u*88.+seed*1.67)+.021*cos(u*137.+seed);
    return h+.022*rustle(u*70.,seed+4)+.011*rustle(u*186.,seed-14);
}
struct Layer {
    double z,crest,wide,phase;
    C bottom,haze,glow,edge;
    int id;
    P at(const View&v,double x,double down=0.)const{
        double u=(x+phase)*(.98/wide);
        double a=.316+.887*spire(u,id);
        double h=crest*reveal(v)*(1.-down)*a;
        double dist=z-2180.*down;
        return v.project(x,-h,dist);
    }
    void draw(const View&v)const{
        if(v.top()>v.waterY(z-2260.)+100||v.bottom()<v.waterY(z)-1.75*crest*v.scale(z)*reveal(v))return;
        double left=v.center.x-.72*v.span/v.scale(z),right=v.center.x+.72*v.span/v.scale(z);
        double stepX=wide/326.;int begin=int(floor(left/stepX)),end=int(ceil(right/stepX));
        Stroke ridge;vector<P> base;vector<C> caps,feet;
        for(int k=begin;k<=end;k++){
           double x=k*stepX;
           P p=at(v,x);
           P q=at(v,x,1.);q.y+=2.;
           ridge.L(p);base.push_back(q);
           double light=sat(.46+.24*rustle(x*.0014,id)+.24*rustle(x*.005,id-32));
           caps.push_back(tint(haze,glow,light*.811));
           feet.push_back(tint(bottom,haze,.317*light));
        }
        for(int j=1;j<(int)base.size();j++){
            swatch(ridge.p[j-1],ridge.p[j],base[j],base[j-1],caps[j-1],caps[j],feet[j],feet[j-1]);
        }
        if(id>0){
            // Long facets fall away from the skein of light on the ridge.
            for(int j=3+(3-(begin%3+3)%3)%3;j<(int)base.size()-4;j+=3){
                int k=j+begin;
                if(rnd(k,id,4)<.4)continue;
                P a=ridge.p[j],b=ridge.p[j+3];
                double h=base[j].y-a.y;
                if(h<.4)continue;
                P f={a.x+rnd(k,id,2)*h*.81,a.y+h*(.35+.57*rnd(k,id,1))};
                double w=.234+rnd(k,id,69)*.48;
                P y=mix(a,f,w)-P{h*.064,0};
                Stroke s(a);s.L(ridge.p[j+1]).L(ridge.p[j+2]).L(b).Q(mix(b,f,.518)+P{h*.13,0},f,4).L(y);
                Opacity shadow(.29+.1*rnd(k,id,3));paint(s,rnd(k,id,5)>.68?glow:bottom);
            }
        }
        if(screen(crest)>.8)pen(ridge,edge,min(5.,.006*crest));
        if(id>0){
            Opacity sun(.48);
            for(int j=2+(6-((begin+2)%6+6)%6)%6;j<(int)base.size()-4;j+=6){
                if(ridge.p[j+2].y>ridge.p[j].y)continue;
                taper(Stroke({ridge.p[j-1],ridge.p[j],ridge.p[j+1],ridge.p[j+2],ridge.p[j+3]}),glow,4.7,1.);
            }
        }
    }
};
inline C fieldColor(double z,const View&v){
    double u=step(-5600.,18100.,z);
    C a=col3(0x94a058,0xcac578,0x638d6c,u,.212);
    C b=col3(0x446f47,0xa5b159,0x54866b,u,.34);
    C color=tint(a,b,v.calf?.93:.42);
    color=tint(color,0x246453,.36*step(-1840.,-4600.,z));
    color=tint(color,0xb5b679,.48*step(9500.,18600.,z));
    return tint(color,0xc3913e,.187*sun(v.t));
}
inline void fields(const View&v){
   // Pigment runs over broad undulations under the cut terraces.
   auto point=[&](double x,double z){
      double r=.177*rustle(x*.00147+z*.000531,170);
      C c=fieldColor(z,v);
      return shade(c,1.+r*.487);
   };
   for(int j=-9;j<24;j++){
       double z=j*886.,z1=z+886.;
       if(v.waterY(z)<v.top()-5||v.waterY(z1)>v.bottom()+5)continue;
       double x0=v.center.x-.62*v.span/v.scale(z1),x1=v.center.x+.62*v.span/v.scale(z1);
       if(z1<0){x0=v.center.x-.62*v.span/v.scale(z1);x1=v.center.x+.62*v.span/v.scale(z1);}
       int a=int(floor(x0/980.))-1,b=int(ceil(x1/980.))+1;
       for(int k=a;k<b;k++){
          double x=k*980.,y=x+980.;
          swatch(v.project(x,0,z),v.project(y,0,z),v.project(y,0,z1),v.project(x,0,z1),
                  point(x,z),point(y,z),point(y,z1),point(x,z1));
       }
   }
   // Different ploughed inclinations around the two estates.
   for(int row=0;row<22;row++){
      double z=2440.+row*725.;
      if(v.waterY(z-500.)<v.top()||v.waterY(z+1470.)>v.bottom())continue;
      int i0=int(floor((v.center.x-v.span*.654/v.scale(z)-2400.)/1900.));
      int i1=int(ceil((v.center.x+v.span*.654/v.scale(z)+2400.)/1900.));
      for(int j=i0;j<=i1;j++){
         Dice pen(761+rnd(j,row,72)*42872);
         double a=j*1900.+pen.f(-410.,480.),b=a+pen.f(1180.,2730.),s=pen.f(-310.,420.),t=pen.f(390.,1090.);
         if(pen.p(.24)||v.calf)continue;
         auto now=[&](double u,double h){
            double x=mix(a,b,u)+h*s;
            double y=z+61.*rustle(x*.001,row)+h*t;
            return v.project(x,0.,y);
         };
         C soil=col3(0x406b54,0x8ba659,0xd6c05d,pen.f());
         C color=tint(fieldColor(z,v),soil,.334+pen.f(.0,.192));
         C seam=tint(color,0xc9c96b,.48);
         Stroke earth(now(0.,0.));
         for(int i=1;i<=8;i++)earth.L(now(i*.125,0));
         earth.L(now(1.,1.));
         for(int i=7;i>=0;i--)earth.L(now(i*.125,1.));
         paint(earth,color);
         if(pen.p(.52)){
            int number=pen.pick(12)+5;
            Opacity o(.32);
            for(int i=0;i<number;i++){
                double u=i/double(number);
                line(now(u,.084),now(u,.95),seam,6.2);
            }
         }
      }
   }
}
inline void distant(const View&v){
   Layer a{25200,1985,18800,-1900,0xc3b59d,0xb3aba7,0xfcddb3,0xb49e8c,-1};
   Layer b{22080,1760,20100,1950,0x89a498,0x799898,0xb8c5ac,0x8da9a2,2};
   Layer c{20700,1410,13700,430,0x6d8e72,0x73998c,0xabc190,0x8ea782,4};
   Layer d{18780,1120,15200,3100,0x658965,0x547f73,0x98ae76,0x648b73,5};
   a.draw(v);b.draw(v);c.draw(v);d.draw(v);
}
// Folds of forest on a hillside. The nearest few are pierced by the ridge
// road and coloured according to the court on that side of the river.
struct Ridge {
   double x,z,w,h;
   int seed,kind;
   P spine(const View&v,double u,double drop)const{
       double g=max(0.,4.*u*(1.-u)),l=abs(u-.5)*2.;
       double k=kind==2?.19:.63;
       double power=pow(g,k);
       double a=(kind==2?.91:.74)+(kind==2?.072:.29)*(spire(u*.84,seed)-.51);
       double f=kind==2?pow(max(0.,1.-pow(l,4.21)),.61):power;
       double b=h*f*(a+.028*cos(u*19.-seed))*(1.-drop);
       double slide=drop*w*f*(.054*cos(9.*u+seed)+.046*sin(12.57*u+2.*seed));
       double dx=w*(2.*u-1.)+slide;
       double y=b*reveal(v);
       // Both ends of a ridge die down into the foothill. A constant depth
       // here would leave an abrupt straight edge beside the upper river.
       double tongue=step(0.,.088,u)*step(1.,.903,u);
       return v.project(x+dx,-y,z-(.29*drop*tongue+.084*rustle(4.*u,seed))*w);
   }
   void paintfold(const View&v)const{
      if(v.bottom()<v.waterY(z+.14*w)-1.37*h*reveal(v)*v.scale(z-.46*w)||v.top()>v.waterY(z-.47*w)+10)return;
      if(v.project(x-w*1.21,0,z+.2*w).x>v.right()+.36*w||v.project(x+w*1.21,0,z+.2*w).x<v.left()-.36*w)return;
      double veil=haze(v,z);
      C ledge=tint(kind==1?0xb5aa5d:0x7fa75f,0xd4cc96,veil);
      C light=tint(kind==1?0xcf9954:0x9eae62,0xe7cc8a,.37*veil);
      C dark=tint(kind==1?0x775335:0x205849,0x8fa188,veil);
      C bush=tint(kind==1?0x7a6838:0x407653,0x96ac83,veil);
      C scar=tint(kind==1?0xe8b96f:0xc1bf64,0xd3c786,veil);
      int N=140;
      Stroke h0,h1;vector<P> m;
      for(int j=0;j<=N;j++){
          double u=j/double(N);
          h0.L(spine(v,u,0.));h1.L(spine(v,u,1.));m.push_back(spine(v,u,.31));
      }
      Stroke b=join(h0,reversed(h1));paint(b,bush);
      for(int j=0;j<N;j++){
          double l=rustle(j*.26,seed),l1=rustle((j+1)*.26,seed);
          C a=tint(ledge,light,.5+.44*l),d=tint(ledge,light,.5+.44*l1);
          C b0=tint(dark,bush,.59+.27*l),b1=tint(dark,bush,.59+.27*l1);
          C q0=tint(bush,ledge,.53+.4*l),q1=tint(bush,ledge,.53+.4*l1);
          swatch(h0.p[j],h0.p[j+1],m[j+1],m[j],a,d,q1,q0);
          swatch(m[j],m[j+1],h1.p[j+1],h1.p[j],q0,q1,b1,b0);
      }
      if(screen(w*v.scale(z))>51){
          for(int i=1;i<N-3;){
              double r=rnd(seed,i,31);int next=min(i+2+int(r*11),N-1);
              C moss=tint(rnd(seed,i)> .38?dark:light,bush,.48);
              double darken=.88*rnd(i,seed,.0);
              Stroke fault(h0.p[i]);
              for(int j=i+1;j<=next;j++)fault.L(h0.p[j]);
              P q=spine(v,(i+next)*.5/N,.53+.31*rnd(seed,i,8));
              P y=mix(h0.p[next],q,.36);y.x+=.016*w*v.scale(z);
              fault.Q(y,q,6).Q(mix(h0.p[i],q,.34)-P{.008*w*v.scale(z),0},h0.p[i],6);
              {Opacity o(.11+.33*darken);paint(fault,moss);}
              i=next+1;
          }
          for(int k=0;k<10;k++){
             double u=.04+.88*rnd(k,seed,16),len=.031+.155*rnd(k,seed,53),dep=.15+.69*rnd(k,seed,566);
             Stroke scarline;
             for(int j=0;j<17;j++)scarline.L(spine(v,min(.999,u+len*j/16.),dep+.017*sin(j*.63+k*.24)));
             {Opacity trace(.35);taper(scarline,k%3?bush:scar,7.3*v.scale(z),1.);}
          }
      }
      pen(h0,tint(ledge,dark,.46),4.2*v.scale(z));
   }
};
template<class Decorate>
inline void foldedLand(const View&v,const Decorate& decorate){
    const Ridge hills[]={
       {-18900,19910,11200,2540,317,0},{16400,19100,13800,2630,817,0},{3100,18200,5390,840,916,0},
       {-12650,17400,7800,2130,201,0},{13900,17100,10640,1940,617,1},{3070,16600,4150,870,409,0},
       {-2780,15180,6400,1380,228,0},{-16700,14100,11160,3290,184,1},{12100,14040,10300,2610,447,0},
       {-8190,12400,4480,1420,418,0},{-120,11900,4040,1010,41,1},{13820,10900,13370,3760,116,1},
       {-13340,10910,8470,3420,24,0},{-7250,9350,4370,1710,192,0},{17380,8240,6210,3120,234,0},
       {-14830,7300,8380,2950,72,1},{-7850,6300,4520,1020,764,0},{11640,5280,2790,1790,72,0}
    };
    for(auto&c:hills){c.paintfold(v);decorate(c);}
}
}
