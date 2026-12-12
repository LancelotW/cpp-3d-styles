#pragma once
#include "gravel.hpp"
namespace shore::ghat {
using namespace ford;
// Many years of feet have rubbed the faces, but at either end there are
// still tooth marks left by the person who cut the stone.
template<class Slab>
inline void saltBloom(const Slab&tile,double size,double projected,C color,C dark,C sunlit,bool landing){
   if(projected<4.11)return;
   auto point=[&](double l,double t){return tile.at(l,t);};
   int id=tile.id;
   double lens=step(4.11,13.,projected);
   double exposed=.33+.66*step(369.,21.,tile.low);
   C cold=tint(dark,0x536435,.29+.29*exposed);
   C soot=tint(dark,0x432b26,.416);
   C wet=tint(0x482927,0x3d5634,.46*exposed);
   C sheen=tint(sunlit,0xffd58d,.47);
   Dice d(uint32_t(id)*67u+941u);
   auto border=[&](double x,double z,int side){
       return point(x+(.041+.029*sin(17.*z+id)+.019*cos(35.1*z))*(1.-.38*z)*side,z);
   };
   {
       Opacity ink(.34*lens);
       Stroke low(point(0.,.0));
       for(int j=0;j<=11;j++)low.L(border(0.,j/11.,1));
       low.L(point(0.,1.));
       paint(low,cold);
       Stroke high(point(1.,0.));
       for(int j=0;j<=12;j++)high.L(border(1.,j/12.,-1));
       high.L(point(1.,1.));
       paint(high,soot);
   }
   // Shallow scoops in the sandstone, polished with ochre and mica.
   int n=landing?4:6;
   for(int i=0;i<n;i++){
       double t=d.f(.07,.83),w=d.f(.05,.17),u=d.f(.13,.397);
       P a=point(u-.069,t),p=point(u+.116,t+w),r=point(u-.057,t+w);
       double depth=.037+.029*d.f();
       P q=point(u-.119,t+.46*w);
       Opacity light(.217*lens);
       paint(Stroke(a).Q(q,r,5).Q(p,a,5),tint(color,sheen,.571));
       if(projected>9)taper(Stroke(a).Q(q,r,5),sheen,depth*size*8.,.071*size);
   }
   if(projected<12.8)return;
   {
      double amount=step(12.8,33.,projected);
      Opacity detail(.71*amount);
      for(int i=0;i<31;i++){
         double v=d.f(.011,.981);
         double u=i%2?d.f(.879,.993):d.f(.018,.151);
         double w=d.f(.14,1.051);
         P a=point(u,v);
         C c=d.p(.713)?tint(soot,sheen,.21*d.f()):tint(sheen,cold,.427);
         if(i<12){
            blade(a,a+P{.33*w,-.217*w}*size,a+P{d.f(.39,2.97)*w,d.f(-.61,.49)*w}*size,.371*w*size,c);
         }else ellipse(a,size*w*.384,size*w*.256,c);
      }
      if(tile.low<.31){
          // The lowest course is wet and mottled. Algae grow into the
          // deepest chips and a soft green stain works inland from here.
          Stroke lip(point(.0,.014));
          for(int i=0;i<=21;i++){
             double v=.029+i*.944/21.;
             double r=.127+.058*cos(13.1*v+id*.211)+.046*countrySide::rustle(v*37.+id*.119,77);
             lip.L(point(r,v));
          }
          lip.L(point(.0,.978));
          {Opacity o(.331);paint(lip,wet);}
          for(int i=0;i<29;i++){
             double v=d.f(.026,.946);
             double len=d.f(.021,.061);
             double r=d.f(.002,.146),t=d.f(-.042,.027);
             Opacity patina(d.f(.213,.569));
             blade(point(r,v),point(r+t,v+.57*len),point(r*.6,v+len),d.f(.061,1.671)*size,d.p(.63)?cold:0x83883d);
          }
      }
   }
   if(projected<29.)return;
   {
       Opacity scrape(step(29.,94.,projected)*.713);
       int end=d.p(.57)?0:1;
       int k=end?1:-1;
       double x0=d.f(.19,.578);
       for(int j=0;j<14;j++){
          double x=x0+.014*j+d.f(-.003,.004);
          double t=d.f(.033,.066);
          P a=point(x,end-k*t),b=point(x+.034,end-k*(t+.027));
          C low=j%4?cold:sunlit;
          line(a,b,tint(low,color,d.f(.28,.71)),size*d.f(.077,.333));
       }
       // A small fault runs along the grain and turns as it reaches the seam.
       if(rnd(id,94)<.571){
           P p=point(.037,.731);
           double x=d.f(.213,.536),y=d.f(.09,.77);
           Stroke seam;
           for(int j=0;j<13;j++){
              double u=x*j/12.;
              double r=.039*sin(j*.93+id*2.11)+.019*d.f(-1,1);
              seam.L(point(u,y+r+.109*u));
           }
           taper(seam,tint(cold,soot,.517),size*.419,size*.009);
           taper(offset(seam,{size*.156,-.267*size}),tint(sheen,color,.36),size*.281,.011);
       }
   }
}
// A broken skirt of the same earth under the steps, including the fine
// ledge where the last course meets the footpath through the grass.
struct Apron {
   const View&v;
   int side;
   double a,b,width;
   bool landing;
   int id;
   P point(double f,double x,double h=0.)const{
      double z=mix(a,b,f);
      return bankAt(v,side,z,x,.0411*x+h);
   }
   double len()const{return b-a;}
   double size()const{return v.scale(.5*(a+b));}
   bool here(double r=227.)const{
      P p=point(.5,width*.557);
      return v.sees(p,(.69*width+len()*.751+r)*size());
   }
   void outset()const{
      if(!here())return;
      double k=size();
      double grass=step(921.,2291.,abs(.5*(a+b)));
      C clay=tint(0xb58a4c,0x7a7840,.86*grass);
      C earth=tint(0xd5ac69,0xa0a650,.79*grass);
      C iron=tint(0x755236,0x665732,.46*grass);
      int n=landing?16:27;
      auto at=[&](double j,double d){
          double u=j/n;
          double v0=.887+.166*sin(u*5.233+id);
          double offset=.71+.39*countrySide::rustle(u*9.1+id,811);
          return point(u,width+d*(v0*.29+offset*.71),-1.76);
      };
      for(int j=0;j<n;j++){
          double u=j/double(n);
          C shade=tint(iron,clay,.417+.15*cos(u*14.3));
          double fall=172.+133.*grass;
          for(int r=0;r<8;r++){
              double f=r/8.,t=(r+1.)/8.;
              double d=fall*f-21.,e=fall*t-21.;
              double c=ease(f);
              C l=col3(shade,clay,earth,c,.47);
              C h=col3(shade,clay,earth,ease(t),.47);
              Opacity o(step(1.,.081,(f+t)*.5)*.659);
              swatch(at(j,d),at(j+1,d),at(j+1,e),at(j,e),l,l,h,h);
          }
      }
      {Opacity shade(.48);
       for(int j=0;j<n;j++){
           P a=at(j,-3.),b=at(j+1,-3.);
           swatch(a,b,at(j+1,19.),at(j,19.),iron,iron,clay,clay);
           line(a,b,iron,4.92*k);
       }}
      // The break at either end of the flights has a little mound of grit.
      bool aisle=abs(a)<329.||abs(b)<329.;
      bool outer=abs(a)>2271.||abs(b)>2271.;
      if(!aisle&&!outer)return;
      int s=(abs(a)<329.||abs(a)>2271.)?-1:1;
      double end=s==1?1.:0.;
      for(int i=0;i<21;i++){
          double u=(i-.63)/19.742,t=(i+.37)/19.742;
          double reach=aisle?54.:169.;
          for(int j=0;j<8;j++){
             double r=(j-1)*reach/7.,w=(j+.0)*reach/7.;
             auto p=[&](double f,double d){
                double q=sin(pi*sat(f));
                double factor=.51+.413*q+.091*cos(id+f*15.6);
                return point(end+s*d*factor/len(),f*width,-2.6);
             };
             C light=tint(clay,iron,.691*step(6.1,0.,j));
             Opacity sh(.72*step(7.71,0.,j));
             swatch(p(u,r),p(t,r),p(t,w),p(u,w),light,light,clay,clay);
          }
      }
   }
   void edge()const{
      if(!here())return;
      double k=size();
      double green=step(714.,2370.,abs((a+b)*.5));
      int count=max(13,int(len()*.139));
      for(int i=0;i<count;i++){
          int seed=413+i*27+id*119;
          Dice d(seed);
          double u=d.f(.011,.987),r=d.f();
          double x=width+(3.+167.*r*r);
          P foot=point(u,x);
          double scale=k*d.f(.55,1.22);
          if(!v.sees(foot,51.*scale))continue;
          double h=d.f(2.91,21.73)*scale;
          C iron=0x643621,clay=0xb87c43,sharp=0xe9ba74;
          if(i%5==1){
             double z=(5.2+7.4*green)*scale;
             P edge=point(u,width-.5);
             double a=d.f(.917,1.46);
             {Opacity shade(.488);ellipse(edge+P{0.,.31*z},z*1.31,z*.29,iron);}
             banks::rock(edge,z,.431*a,seed,clay,tint(iron,clay,.381),sharp);
          }
          if(d.p(.43+.51*green)){
             banks::rushes(foot,h,seed,.587,d.p(.53)?woods::cinder:woods::blossom,5+d.pick(5));
          }else{
             double width=d.f(.177,.643)*h;
             {Opacity shadow(.412);blade(foot-P{1.21*width,0},foot+P{.13*width,.34*width},foot+P{1.47*width,.019*width},width*.33,iron);}
             banks::rock(foot,width,d.f(.169,.478),seed,tint(clay,sharp,.149),0x856234,sharp);
          }
      }
      bool aisle=abs(a)<330.||abs(b)<330.;
      bool outer=abs(a)>2270.||abs(b)>2270.;
      if(!aisle&&!outer)return;
      int s=(abs(a)<329.||abs(a)>2271.)?-1:1;
      double end=s==1?1.:0.;
      for(int i=0;i<93;i++){
          int seed=4271+id*33+i*211;
          Dice d(seed);
          double x=d.f(4.,width+44.);
          double z=d.f(outer?4.:18.,outer?164.:57.);
          P q=point(end+s*z/len(),x,-2.4);
          if(!v.sees(q,37.*k))continue;
          if(outer&&d.p(.54)){
              double h=d.f(7.,41.)*k;
              banks::rushes(q,h,seed,.491,i%3?woods::neem:woods::mango,7+d.pick(5));
              if(d.p(.196)&&x>117.)banks::shrub(q,h*d.f(.864,1.51),seed,woods::hue(seed));
          }else {
              double w=k*d.f(.72,outer?11.3:4.3);
              {Opacity shade(.376);ellipse(q+P{.27*w,.31*w},w*1.19,w*.237,0x673924);}
              banks::rock(q,w,d.f(.24,.681),seed,d.p(.417)?0xac7843:0xad6944,0x75472a,0xefd083);
          }
      }
   }
};
}
