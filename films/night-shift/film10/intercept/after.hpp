#pragma once
namespace choice {
using namespace photography;
inline float parking(const Car& c){return .019f+.981f*c.lights;}
inline void settleLights(Scene& s,Stage& stage){
 // One filament dies a fraction of a second before its bucket folds.
 // The remaining light comes from the street and the tiny pilot lamps.
 for(const Glow& glow:s.glows)photons(s,stage,glow.p,glow.radiance,glow.radius,glow.object==4?4:0);
 for(int i=0;i<2;i++){
  const auto& c=s.car[i];
  for(int side:{-1,1}){
   V p=lampFront(c,side),toward=norm(s.cam.p-p);float a=dot(toward,c.f);
   if(a>-.08f)photons(s,stage,p,lightColor(i)*27,.116f,1,c.lights*smooth(-.08f,.78f,a));
   p=c.point(side*(i?.632f:.620f),i?.443f:.454f,i?2.067f:2.087f);
   photons(s,stage,p,V(4.15f,2.21f,.57f),.056f,3,smooth(-.16f,.65f,a)*parking(c));
   for(int j=0;j<2;j++){
    p=lampRear(c,side,j);a=dot(norm(s.cam.p-p),-c.f);
    if(a>.05f)photons(s,stage,p,V(1,.042f,.019f)*(1.81f+8.3f*c.brake),.09f,2,smooth(.05f,.73f,a));
   }
  }
 }
 shafts(s);
}
}
