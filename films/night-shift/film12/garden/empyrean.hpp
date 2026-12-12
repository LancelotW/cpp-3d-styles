#pragma once
#include "hills.hpp"
namespace album {
inline void landscape(){
   // Three sets of distant silhouettes move at different angular speeds.
   for(int layer=0;layer<3;layer++){
       double depth[]={.219,.327,.448};
       Place edge(cam.camera(1,1,{},depth[layer]));
       double left=br.inv({0,0}).x,right=br.inv({double(page.w),0}).x;
       double y=layer==0?-1080:layer==1?-1007:-960;
       const C palette[][3]={{0x998fb2,0xa2a1b2,0xafa8be},{0xb58086,0xd69783,0xb3869c},{0x9fba88,0x91a780,0x77ab9d}};
       C lower[]={0xa6ad9e,0xcdaf8f,0x9cba83};
       rect(left-10,y,right-left+20,9300,lower[layer]);
       double step=layer==0?928:layer==1?694:665;
       int i0=int(floor(left/step))-2,i1=int(ceil(right/step))+3;
       for(int j=i0;j<i1;j++){
          Dice g(12317+j*27+layer*11893);
          double x=j*step+g.f(-.15,.15)*step;
          double h=layer==0?g.f(922.,1598.):layer==1?g.f(675.,1051.):g.f(450.,832.);
          h*=.88+.24*cos(x*.0027+layer);
          if(layer==0)h*=.907-.243*album::step(8430.,10090.,x);
          if(layer==1)h*=1.-.18*album::step(8710.,9910.,x);
          crag({x,y+g.f(-53,48)},step*g.f(.71,1.16),h,338+j*177+layer*221,palette[layer][g.pick(3)],layer);
       }
       if(layer==2){
          for(int k=i0;k<i1;k++){
             double x=k*step;
             if(!bounds(x-61,-1774,x+step,-836))continue;
             for(int i=0;i<7;i++){
                double q=x+i*step/7+43.*rnd(i,k);
                cypress({q,-1094.-195*rnd(k,i)},175.+146*rnd(i,k+5),46.+19*rnd(i,k+6),k*113+i,0x507b69);
             }
             if(k%2==0){
                 dome({x+187,-1431},141,156,mint,k+9,0);
                 pavilion(x-56,-1151,476,285,4,almondwall,k+90,1,true,false);
                 turret(x+400,-1192,91,291,lilawall,k+188,0);
             }
          }
       }
   }
}
inline void twistedLine(Stroke s,C outer,C leafC,C light,double thick){
    pen(s,outer,thick*1.33);pen(s,leafC,thick);
    for(auto& p:s.p)p.y-=.205*thick;
    pen(s,light,thick*.16);
}
inline void distantSky(){
   page.flood(0x89bfc5);
   {
      Place vault(cam.camera(1,1,{},.29));
      double left=br.inv({0,0}).x,right=br.inv({double(page.w),0}).x;
      double top=br.inv({0,0}).y,bot=br.inv({0.,double(page.h)}).y;
      double stride=21;
      for(int j=int(floor(top/stride));j*stride<bot;j++){
          double y=j*stride;
          double z=step(-2170.,-3640.,y+.47*stride);
          C f=tint(0xa8ceca,0x275990,z);
          f=tint(f,0x134071,step(-3480.,-4520.,y));
          f=shade(f,.996+.009*rnd(j,22));
          rect(left-12,y,right-left+24,stride+.1,f);
      }
      int start=int(floor(left/120.))-2,finish=int(ceil(right/120.))+3;
      for(int i=start;i<finish;i++)for(int j=0;j<18;j++){
          Dice g(287+i*171+j*20883);
          P p={i*120.+g.f(0,120),-2381.-j*144.+g.f(-97.,91.)};
          if(!visible(p,76))continue;
          if(g.p(.29))star(p,g.f(4.9,11.7),g.p(.53)?6:8,.42,leaf,old,.85,g.f());
          else disk(p,g.f(1.3,3.4),g.p(.8)?leaf:ivory);
          P q=p+P{g.f(19.,35.),g.f(-34,31)};
          line(q,q+P{g.f(10.,31),-.5},0xc5dac5,1.39);
      }
      highSilks();
   }
   landscape();
}
inline void distantMist(){
   {
      Place lo(cam.camera(1,1,{},.672));
      for(int k=0;k<14;k++){
          double x=6878.+k*387.;
          double t=.61*timeL+k*7.13;
          double y=crest.y+152.+83.*cos(k*1.2)+11.*sin(t*1.45);
          if(k%4!=0)cloudSpray({x+42.*sin(t),y+66.},136.+138.*rnd(k),.15*sin(t),k%2,pearlcloud,k+55);
          if(k%4==1)cloudSpray({x+99.,crest.y-584.+74.*sin(t)-(k==1?167.:0.)},204.+92.*rnd(k,6),-.16+.073*sin(t),true,saffron,k+95);
      }
   }
}
inline void cloudWalk(){
   if(cam.right()<6310)return;
   if(bounds(6510,-2278,8482,-1260)){
       for(int j=0;j<13;j++){
           double x=6735.+j*127.+9.*sin(j);
           cypress({x,crest.y+724.},742.+92.*sin(j*131.1),182.+74.*rnd(j),188+j,j%2?pine:hunter);
       }
       fruitTree({7519,crest.y+572.},559.,506.,617,0xffefcf,0xe88f92);
       fruitTree({8028,crest.y+547.},452.,497.,661,0xf8cfaf,rose,1);
   }
   island(cloud1,last1,h1,0);
   island(cloud2,last2,h2,1);
   island(cloud3,12430,h3,2);
}
}
