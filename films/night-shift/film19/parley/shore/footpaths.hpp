#pragma once
#include "weald.hpp"
namespace shore::ridgeRoad {
using namespace ford;
using namespace courtArt;
// Soil reclaimed from the slope, with a trace of a mule path seen now
// and then below a clump of trees. The ledges hold the white dwellings
// against the hill even when they are scarcely a handful of strokes.
inline void slopes(int n,double incline,int id,const Paint&base){
   double radius=.38*n;
   if(screen(1.)<1.25)return;
   Dice d(133u*uint32_t(id)+93u);
   C soil=tint(base.earth,0x726c44,.29);
   C tawny=tint(base.wall,0xbea455,.63);
   C pasture=tint(0x768c45,base.plaster,.251);
   C warm=tint(0xac984a,base.light,.373);
   C hedge=tint(0x345e37,base.earth,.47);
   double shiver=.517+.257*cos(id*1.511);
   auto track=[&](double x,double drop=0.){
      double y=x*incline+.417*drop+.119*cos(x*1.331+id+drop*.47)+.074*sin(x*2.113-id);
      return P{x,y};
   };
   double side=id%4<2?-1.:1.;
   // A softened band of patchwork leading down through the folds.
   for(int j=0;j<3;j++){
      double width=radius*d.f(1.27,1.92);
      C tint0=j==0?soil:j==1?pasture:tawny;
      P l=track(-width,j*.27),r=track(width,.11-j*.13);
      Opacity frost(.21+.07*j);
      blade(l,track(.257*radius,.472+.63*shiver),r,(2.37-.68*j)*(.891+.046*n),tint0);
   }
   {
      int count=3+d.pick(4);
      for(int j=0;j<count;j++){
         double x=d.f(-radius*1.31,radius*1.029),y=d.f(.17,1.43);
         double w=d.f(.671,1.73),h=d.f(.511,1.641);
         auto at=[&](double u,double v){return track(x+w*u+v*.16,y+h*v+.143*cos(4.16*u+id));};
         auto f=at(0.,1.),r=at(1.,1.);
         C crop=d.p(.42)?pasture:warm;
         {Opacity field(d.f(.311,.571));
         swatch(at(0.,0.),at(1.,.0),r,f,tint(soil,crop,.59),crop,tint(crop,base.light,.136),crop);}
         {Opacity levee(.419);line(f,r,hedge,.066);line(f-P{0,.061},r-P{0,.061},base.light,.037);}
         if(screen(1.)>4.16){
            Opacity rows(.321);
            for(int k=1;k<6;k++)line(at(.157*k,.163),at(.157*k,.843),base.light,.033);
         }
      }
   }
   // A trace becomes two where dust catches the light below the bend.
   P p=track(.213*side,.029);double offset=d.f(.581,1.177);
   Stroke path(p);
   path.B(track(-.75*side,.991),track(1.43*side,.614),track(1.17*side,1.32),9)
       .B(track(.27*side,2.72),track(-(radius+.9)*side,1.74),track(-side*radius,3.04),12)
       .B(track(-side*(radius-.87),4.477),track(1.34*side,3.14),track(1.53*side,4.74*offset),11);
   {
      Opacity shadow(.347);
      taper(shore::offset(path,{.021,.056}),soil,.181,.021);
   }
   {Opacity dust(.653);taper(path,tint(base.light,0xeac077,.537),.156,.016);}
   auto green=woods::hue(id).veil(.421,0xaca668);
   for(int k=0;k<4;k++){
      double x=side*d.f(-1.13,1.48)*radius;
      P p=track(x,d.f(1.261,2.837));
      double w=d.f(.137,.619);
      if(k==0)weald::thicket(p,.633,.317,.086,id+73,green);
      else weald::seedling(p,w,d.f(.331,1.147),id+716+k,green);
   }
   // Ochre scars directly below the houses.
   for(int k=0;k<7;k++){
      P l=track(d.f(-radius-.39,radius),d.f(.01,.471));
      P r=l+P{d.f(.39,1.7),d.f(-.161,.041)};
      P f=mix(l,r,d.f(.333,.847))+P{.0,d.f(.136,.497)};
      Opacity scar(.33);
      paint({l,r,f},d.p(.33)?hedge:soil);
      line(l,r,base.light,.031);
   }
}
}
