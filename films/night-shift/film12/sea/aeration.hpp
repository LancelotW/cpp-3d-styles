#pragma once
#include "bench.hpp"
namespace tide {
// A patch of foam in material coordinates. Carve away the water trapped
// between the white filaments, before the whole patch is stretched by the
// eddies. Its cells share boundaries even at the rim of a turning eddy.
struct Froth{
 double t,scroll;
 using Poly=std::vector<P>;
 static P centre(int i,int j){
  Rand r(7311+(53+i)*7867+(j+517)*191);
  return {(i+r(-.184,1.148))*85.,(j+r(-.187,1.204))*122.};
 }
 static Poly tile(int i,int j,P p){
  Poly cell,temp;
  cell.reserve(19);temp.reserve(19);
  cell={{p.x-241,p.y-362},{p.x+241,p.y-362},{p.x+241,p.y+362},{p.x-241,p.y+362}};
  for(int b=j-2;b<=j+2;b++)for(int a=i-3;a<=i+3;a++){
   if(a==i&&b==j)continue;
   P q=centre(a,b),mid=mix(p,q,.5),norm=(q-p);
   norm.y*=.57;
   if(cell.empty())return cell;
   P old=cell.back();
   double d=dot(old-mid,norm);
   temp.clear();
   for(P z:cell){
    double k=dot(z-mid,norm);
    if((d<0.)!=(k<0.))temp.push_back(mix(old,z,d/(d-k)));
    if(k<=0.)temp.push_back(z);
    old=z;d=k;
   }
   cell.swap(temp);
  }
  return cell;
 }
 P carried(P a)const{
  double dt=t-12.91;
  // The same parcel of water is released on the other side of the lens.
  P q={a.x-316.*dt,a.y};
  double s=.53+.19*sin(3.68*dt);
  auto vortex=[&](P c,double radius,double rate){
   P v=q-c;
   double v2=dot(v,v)/(radius*radius);
   if(v2<5.4)q=c+dog::rotate(v,rate*sq(max(0.,1.-v2/5.4))*std::exp(-v2));
  };
  vortex({477.,636.},432.,2.51*s);
  vortex({1507.,807.},414.,-2.13*s);
  vortex({1064.,-327.},328.,1.33*s);
  vortex({1837.,1721.},386.,.87*s);
  q.x+=54.*sin(q.y*.0076+dt*5.43)+31.*sin(.0031*q.y+.0071*q.x+dt*3.92);
  q.y+=43.*sin(.011*q.x-dt*6.11)+29.*sin(.0112*q.y-.004*q.x-dt*3.19);
  q.x+=12.*sin(q.y*.0311+q.x*.0081+dt*7.44);
  q.y+=scroll;
  return q;
 }
 void draw()const{
  double dt=t-12.91;
  int lo=static_cast<int>(std::floor((-scroll-430.)/122.));
  int hi=static_cast<int>(std::ceil((1500.-scroll)/122.));
  for(int j=lo;j<=hi;j++)for(int i=-7;i<=29;i++){
   P p=centre(i,j),pos=carried(p);
   if(pos.x< -281||pos.x>2201||pos.y< -253||pos.y>1333)continue;
   Rand r(78511+17731*i+26773*j);
   double phase=r(-pi,pi)+dt*3.13;
   double amp0=.50+.29*sin(p.y*.009+dt*2.315)+.208*cos(p.x*.013-2.781*dt);
   double weight=smooth(.05,.88,amp0);
   double open=r(.161,.947)*(.43+.49*weight+.123*sin(phase));
   if(open<.103)continue;
   Poly cell=tile(i,j,p);
   int n=int(cell.size());
   if(n<3)continue;
   P bary{};for(P a:cell)bary=bary+a;
   P centre=mix(p,bary/double(n),.479);
   auto map=[&](P a,double z=1.){
    P h=a-centre;
    double k=open*z*(1.+.046*sin(phase+.073*h.x-.069*h.y)+.027*cos(.151*h.x+.12*h.y-phase));
    return carried(centre+h*k);
   };
   auto point=[&](double f,double scale=1.){
    double u=fra(f)*n;int a=(int)std::floor(u);
    u-=a;
    P x=cell[a],y=cell[(a+1)%n],z=cell[(a+2)%n];
    return map(mix(mix(x,y,.5+.5*u),mix(y,z,.5*u),u),scale);
   };
   C k=r.pick({0x40919f,0x6eacad,0x86c3bb,0xb2d2bc,0x85bfbc,0x68a9ab,0x4b9ea6});
   double intensity=r(.38,.72)*(.46+.54*weight);
   auto shape=[&](double u){return point(u);};
   follow(shape,n*7);close();fill(k,intensity);
   double a=r(0.,1.),d=r(.269,.83);
   auto crescent=[&](double u){return point(a+d*u,1.-.18*sin(pi*u));};
   knife(crescent,n*3,r(1.4,7.3)*open,0x317c94,.69*intensity);
   if(open>.334){
    double k0=r(.062,.41);
    auto counter=[&](double u){return point(.44+a+.31*u,.956-k0*sin(pi*u));};
    knife(counter,11,r(2.4,13.2)*open,foam,r(.59,.96));
   }
   for(int a=0;a<6;a++){
    P q=point(r.next(),r(.47,1.25));
    double r0=open*r(1.861,10.1);
    oval(q,r0,r0*r(.77,1.34),a%5?foam:0x559baa,r(.52,.94));
   }
  }
 }
};
} // tide
