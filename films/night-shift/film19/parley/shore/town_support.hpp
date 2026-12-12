#pragma once
#include "borough.hpp"
namespace shore::courtArt {
using namespace ford;
// The second portal sits on a deep platform. The flight of stairs is
// wrapped around the end of the retaining wall and flanked by cypresses.
inline void platform(const View&v,int which){
   auto gate=east(v,which);
   P center=gate.origin;
   double k=gate.scale;
   if(!v.sees(center,k*2114.))return;
   Place corner(center,k);
   auto g=gate.g;
   Paint pale=ivory(g,.58);
   if(which==1){
       // The first gateway is raised just a couple of stone courses.
       plinth({-17,124.},2160.,159.,g);
       plinth({664.,85.},931.,97.,g);
       plinth({-786.,89.},623.,93.,g);
       return;
   }
   // The light top edge of the ramp can be followed up the hill behind it.
   footing({-77.,461.},2609.,501.,11,g);
   parapet({-67.,-71.},2541.,104.,21,pale);
   for(int i:{-1,1}){
      auto q=P{1231.*i,432.};
      Bastion{q,338.,681.,521+i,g}.paintStone(1);
      if(i<0)pavilion(q-P{0,677.},247.,151.,729,pale,0,1,false);
      woods::spindle(q+P{i*196.,64.},421.,.132,118+i,woods::fig.veil(.081));
      banks::shrub(q+P{89.*i,68.},184.,1202+i,woods::hue(i*371).veil(.061));
   }
   stairs({-804.,511.},{-567.,69.},298.,16,pale);
   plinth({-42.,91.},2117.,113.,g);
   for(int i=0;i<12;i++){
      double x=-1223.+i*214.;
      banks::shrub({x,523.+11.*cos(i*1.44)},51.+91.*rnd(i,174),30187+i,woods::hue(i+3).veil(.11));
   }
}
inline void curtain(const View&v){
   if(v.calf||v.right()<2814.||v.top()>v.waterY(710.)+473.)return;
   platform(v,2);platform(v,1);
}
}
