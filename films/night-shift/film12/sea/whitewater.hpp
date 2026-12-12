#pragma once
#include "well.hpp"
#include "aeration.hpp"
namespace tide {
// A single opaque, travelling sheet of aerated water carries the camera
// from the green light below to the tidal flats. Its two very different
// edges are more than a frame-height apart as the point of view turns.
struct Whitewater{
 double t;
 double head,back,run;
 explicit Whitewater(const Lens&v):t(v.t){
  head=key(t,{{11.83,-1427,1246},{12.09,-967,2301},{12.284,-436,3169},
      {12.422,41.,3472.},{12.50,349.,3921.},{12.62,856.,4348.},{12.82,1709.,3841.},{13.31,3273.,2437.}});
  back=key(t,{{12.35,-2431.,3191.},{12.87,-824.,3122.},{13.068,-216.,3453.},
      {13.247,442.,3938.},{13.507,1415.,3262.},{13.867,2416.,2153.}});
  run=3428.*(t-12.87)-51.*sin(6.31*(t-12.71));
 }
 double edge(double x,bool arriving)const{
  double q=arriving?1.:-1.;
  auto curl=[&](double v){
   double a=(t-12.77)*2.68;
   return (132.*sin(.00531*v+q*(a-1.417))+.23*(1012.-v)+
      59.*sin(.00947*v+a*1.71)+27.*cos(.01747*v-a*2.31)+19.*cos(.0386*v+a*3.93)+
      8.76*sin(.071*v-a*4.31)+3.73*cos(.115*v+a*4.97));
  };
  double z=arriving?head:back;
  return z+curl(x)-.892*curl(1080.);
 }
 void boundary(bool arriving,double inset=0,bool forward=true,bool start=true)const{
  int n=528;
  double x0=forward?-360.:2340.,x1=forward?2340.:-360.;
  follow([&](double x){return P{x,edge(x,arriving)+(arriving?-1.:1.)*inset};},n,x0,x1,start);
 }
 void pock(P p,double az,double L,double H,int seed,C k,double strength)const{
  Rand r(seed);
  at(p,az);
  double phase=seed*.31+t*3.73;
  auto contour=[&](double a){
   double s=sin(a),c=cos(a);
   double g=1.+.183*sin(a*3.21+phase)+.128*cos(5.*a-.461*phase)+.11*cos(a*2.92-.31*phase);
   return P{L*(c*g-s*.12),H*(s*g+.216*c*c-.237*sin(2.*a)+.214*c)};
  };
  int n=int(std::clamp(11.+.224*L,12.,47.));
  // A grazed blue edge on one side only.
  follow(contour,n,0.,tau);close();fill(k,strength);
  if(L>21.){
   knife([&](double u){return contour(.813+u*2.86);},18,min(3.1,H*.28),0x448393,.62*strength);
   P a=contour(2.411),b=contour(.364);
   sweep(a,{-L*.21,-H*.54},{L*.28,-H*.69},b,min(6.2,H*.35),foam,strength*.768);
   for(int i=0;i<6;i++){
    P d=contour(r(0,tau));
    P p0=mix({0.,0.},d,r(.312,.89));
    double size=r(.02,.24)*H;
    oval(p0,size*1.37,size,foam,r(.71,.92)*strength);
   }
  }
  restore();
 }
 void cells()const{
  // Material coordinates travel with the advancing foam, so the translucent
  // lagoons persist and stretch for the entire passage over the lens.
  double t0=t-12.87;
  for(int j=-17;j<=19;j++)for(int i=-3;i<=10;i++){
   Rand r(71489+i*487+j*2711);
   double xo=(i+r.next())*264.-t0*421.+67.*sin(.44*j+3.64*t);
   double yo=(j+r.next())*183.+run+51.*cos(i*.644+1.831*t);
   if(yo< -372||yo>1452||xo< -325||xo>2245)continue;
   double phi=r(0.,tau),theta=r(.386,1.51)+.281*cos(4.33*t+phi);
   double l0=r(23.,151.),h0=l0*r(.106,.43);
   double pressure=.876+.24*sin(4.73*t+phi);

   C k=r.pick({0x5faeb1,0xaad5cf,0x6bb4b2,0x98cdbe,0xcce1ca,0x95c9c7,0xcee1ca});
   double alpha=r(.34,.58);
   pock({xo,yo},theta,l0*pressure,h0,193+i*132+j*661,k,alpha);
   int n=r.i(8)+7;
   for(int m=0;m<n;m++){
    double a=theta+r(-1.22,.88);
    double d0=l0*r(.52,1.89);
    P q={xo+d0*cos(a)+23.*cos(phi+t*1.83),yo+d0*sin(a)};
    double size0=r(.071,.54)*h0;
    C color=r.pick({0x75afae,0x5496a4,0xb0d5c9,0x96cbbd});
    pock(q,a,size0*1.63,size0*.81,i*411+j*131+m,color,r(.34,.92));
   }
   double radius=l0*r(.54,1.41);
   P start=P{xo,yo}+polar(theta+pi,radius);
   P end=P{xo,yo}+polar(theta,radius*2.43);
   P mid=P{xo,yo}+polar(theta+pi*.5,h0*4.11);
   sweep(start,mid,mix(mid,end,.32),end,r(2.,17.),0x82b9b9,.63*alpha);
   sweep(start,mix(start,mid,.78),mid,end,r(.7,5.9),0x397e90,.42*alpha);
   if(i%3==0){
    double k0=theta+.16;
    P e=P{xo,yo}+polar(k0,2.54*radius),q=P{xo,yo}+polar(k0-pi*.5,h0*2.);
    sweep(start,mix(start,q,.67),q,e,r(7.,29.),0xc0dfd0,.81);
    sweep(start,mix(start,q,.61),q,e,r(.74,3.9),0x559ca4,.77);
   }
  }
 }
 void hem(bool arriving)const{
  double base=arriving?head:back;
  if(base< -1101.||base>2267.)return;
  double q=arriving?1.:-1.;
  // Dark notches carved out of each leading shelf.
  for(int i=0;i<127;i++){
   double x=i*18.63-192.+21.*sin(7.4*t+.23*i);
   if(x< -123||x>2111)continue;
   Rand r(37361+i*533+(arriving?373:0));
   double arc=1.13+.36*sin(i*.36+6.54*t);
   double spread=r(.4,1.);
   double y=edge(x,arriving),h=arc*r(19.,159.)*spread;
   if(y< -505.||y>1647.)continue;
   P a={x,y-8*q},b={x+q*37.-r(-34.,77.),y-h*q};
   P c={mix(a.x,b.x,.46)+53.*sin(i*3.3+6.2*t),mix(a.y,b.y,.7)};
   double angle=std::atan2(b.y-a.y,b.x-a.x);
   C k=r.pick({0x488ea6,0x2e7596,0x8cc4ba,0x5da6aa,0x88c0bd});
   sweep(a,c,mix(c,b,.63),b,r(3.,33.),k,.86);
   sweep(a,c,mix(c,b,.32),b,r(.63,5.36),ink,.77);
   if(i%3==1){
    pock(mix(a,b,.72),angle,h*.31,h*r(.051,.174),i*441+84,k,.86);
   }
  }
 }
 void rush(bool arrival)const{
  double q=arrival?1.:-1.;
  double base=arrival?head:back;
  if(base< -1242.||base>2340.)return;
  // Silhouette and colour are struck separately on the same curling hands.
  for(int pass=1;pass<=3;pass++){
   for(int i=-6;i<58;i++){
    Rand r(i*1741+(arrival?31457:6329));
    double x=41.74*i+r(-26,19)+31.*sin(t*5.1+.27*i);
    double y=edge(x,arrival);
    double f0=r(-pi,pi);double phase=(t-12.5)*6.13+.27*i+.14*f0;
    double breath=.88+.19*sin(phase);
    double len=r(85.,255.)*breath*(i%6==0?1.71:1.);
    if(arrival)len*=1.-.81*bump(1081.,184.,x)*rise(12.07,12.32,12.482,12.534,t);
    double angle=q*(.908+.31*sin(phase+.17)+.83*r.next())+.327;
    double tilt=angle+r(-.34,.28);
    double width=r(.087,.22),lift=r(.014,.411),down=r(-.43,.33);
    int count=r.i(5)+2;
    P root={x,y-q*len*(.246+.163*sin(phase))};
    if(root.y>1080+len*2.3||root.y< -len*2.3)continue;
    // Turn each root back into the same sheet of white. The bottom of an
    // individual crest has no hard blue outline until it tears free.
    if(pass==2){
     double spread=width*len;
     P f=root+polar(tilt,len*.26);
     P c=root-polar(tilt,.23*len);
     P back={x-13.*q,y-.51*q*len};
     P e={x+23.*q,y-.55*q*len};
     sweep(back,c,mix(c,f,.63),f,spread*2.1,foam,.989);
     sweep(e,mix(e,root,.52),root,f,spread*1.83,foam,.98);
    }
    digit(root,tilt,len,width,lift,down,7134+97*i,t,count,foam,1.,pass);
    if(pass!=3)continue;
    for(int j=0;j<19;j++){
     double u=fra((t-12.3)/r(.78,1.62)+r.next());
     double seed=r(0.,tau);
     double rad=r(1.3,7.91)*rise(0.,.123,.72,1.,u);
     double a=tilt+r(-.69,.59)+.237*sin(phase+seed);
     double l0=len*r(.62,1.07);
     P p=root+polar(a,l0*(1.+.886*u))+P{-51.*u,q*113.*sq(u)};
     drop(p,a,rad*r(1.1,3.7),rad,foam,ink,.97);
    }
   }
  }
 }
 void draw()const{
  if(t<11.998||t>13.86)return;
  save();
  boundary(true);boundary(false,0,false,false);close();clip();
  box(-220,-610,2520,2480,0xfffae6);
  // A whorl of celadon ink; the screen is never an empty pale frame.
  Froth{t,run}.draw();
  cells();
  hem(true);hem(false);
  restore();
  for(bool incoming:{true,false}){
   boundary(incoming);stroke(0x17496c,6.91);
   boundary(incoming,4.1);stroke(0x73b1b5,9.1);
   boundary(incoming,11.4);stroke(0xb2d3c6,6.6);
   rush(incoming);
  }
 }
};
inline void whitening(const Lens&v){Whitewater(v).draw();}
} // tide
