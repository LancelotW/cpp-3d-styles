#pragma once
#include "materials.hpp"
#include "timeline.hpp"

namespace ford_audio {

// The painting's integer dice (parley/pigment.hpp). These are the same
// bubbles, sizes and launch instants as parley/muster/pour.hpp::gargle.
inline double gargleDie(int i,int j){
 uint32_t n=0x947e3a1u+uint32_t(i)*1290719u+uint32_t(j)*39597u;
 n^=n>>16;n*=0x7feb352du;n^=n>>15;n*=0x846ca68bu;n^=n>>16;
 return (n>>8)*0x1p-24;
}
inline void stoppedHorn(Mix&m){
 const double first=releaseTime(171.49),second=releaseTime(173.035);
 const double bell=.303;
 floodedNote(m,first,releaseTime(172.492)-first,.242,.086,false,15100);
 floodedNote(m,second,releaseTime(173.34)-second,.213,.111,true,15101);
 for(int k=0;k<24;++k){
  double time=k<20?171.51+.83*gargleDie(k,3):173.116+.089*gargleDie(k,77);
  double life=.13+.28*gargleDie(k,4),radius=.56+2.17*gargleDie(k,66);
  double pitch=1360./(radius+.32),power=.009+.016*radius;
  liquidCavity(m,releaseTime(time),pitch,power,bell,32100+k);
  if(radius>1. && k%4!=0)
   liquidCavity(m,releaseTime(time+life),pitch*1.73,power*.59,bell+.065,32200+k);
 }
 drop(m,releaseTime(173.57),1291.,.042,.31,32300);
}

inline void emptyBell(Mix&m){
 // The stream falls for 0.187 s in the source before the first impact.
 // New impacts damp the vibrating shield as the shallow pool fills.
 double tip=releaseTime(174.095),first=releaseTime(174.282);
 double last=releaseTime(175.15),bead=releaseTime(175.32);
 Random r(32400);Band rim(490,2.62),bore(878,2.23);
 Low flow(3280),flutter(38);
 m.add(Bus::Water,"water runs out over the lip",tip,last-tip,.11,.199,0,0,[&](double t){
  double u=t/(last-tip);
  double s=r.unit()<.087?r.noise()*3.07:0.,lump=clamp(.73+4.3*flutter(r.noise()),.17,1.24);
  return flow(rim(s)+.69*bore(s))*envelope(t,last-tip,.036,.24)*lump*(1.-.49*u);
 });
 Random g(32401);
 Mode plate(323,.098,.59),ring(554,.054,.38),lip(1123,.032,.16);
 Low water(3380);Band cup(590.,2.48),spray(1650.,1.11);
 double length=last-first;
 m.add(Bus::Water,"stream drums on the upturned shield",first,length+.19,.199,.282,0,0,[&](double t){
  double u=clamp(t/length);
  double w=g.unit()<.068?g.noise()*3.55:0.;
  double stream=envelope(t,length,.008,.146)*(.78+.14*sine(t*7.4)+.14*sine(t*13.13));
  double drops=std::exp(-sq((t-.003)/.0011))*.009+(g.unit()<.0028?.046*g.unit():0.);
  double hit=drops*stream*(1.-.63*u);
  double drum=plate(hit)+ring(hit)+lip(hit);
  return water(drum+stream*(.63*cup(w)+.24*spray(w)));
 });
 for(int j=0;j<156;++j){
  double u=r.unit(),pan=.209+r.range(-.069,.073);
  liquidCavity(m,first+length*u,(307.+966.*sq(r.unit()))*(.87+.66*u),
               r.range(.016,.050)*(1.-.46*u),pan,32500+j);
 }
 drop(m,bead,799,.080,.21,32600,true);
 metal(m,bead+.002,537.,.035,.21,false,32601);
}

inline void hornWater(Mix&m){
 // Blue sends the last jet out of the left of one frame. A reverse angle
 // picks it up entering over the right rim of the horn in the next one.
 const double launch=releaseTime(169.735),cut=2670./24.,hit=cut+.490;
 flight(m,launch,cut+.174,.16,-.72,.674,false,32000,"a last jet leaves blue's trunk");
 flight(m,cut+.103,hit,.79,.42,.517,false,32001,"the jet falls into the bell");
 liquidCavity(m,cut+.214,920,.018,.59,32002);
 splash(m,hit,.604,.635,.392,.83,32003,"water strikes the horn rim");
 drop(m,hit,477,.079,.405,32004,true);
 metal(m,hit+.002,721,.078,.389,true,32005);
 splash(m,hit+.098,.414,.250,.291,.46,32006,"water crowns the flooded horn",true);
 drop(m,hit+.091,1270,.021,.31,32007);
 drop(m,hit+.269,730,.025,.32,32010);
 drop(m,hit+.302,1130,.022,.24,32011);
 stoppedHorn(m);emptyBell(m);
}
}
