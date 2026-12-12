#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <iomanip>
#include <iostream>
#include "timeline.hpp"

struct Pair {float l,r;};
struct Stat {uint64_t n=0;long double l=0,r=0,lr=0,meanL=0,meanR=0,mono=0;double peak=0;void add(double a,double b){++n;l+=a*a;r+=b*b;lr+=a*b;meanL+=a;meanR+=b;mono+=(a+b)*(a+b)*.25;peak=std::max({peak,std::abs(a),std::abs(b)});}};
double db(double a){return 20*std::log10(std::max(1.e-30,a));}
constexpr double clearings[9][2]={{35.10,63.99},{69.15,70.75},{71.45,73.10},{95.05,98.65},{111.50,116.50},{118.40,120.80},{124.10,124.70},{134.20,135.98},{143.94,144.00}};
int main(){
 std::array<Pair,16384>b;Stat all;std::array<Stat,ford_audio::edit.size()> shots;std::array<double,9> quiet{};
 uint64_t total=0,bad=0;double jump=0,endPeak=0;Pair first{},last{};int shot=0;
 while(size_t n=std::fread(b.data(),sizeof(Pair),b.size(),stdin))for(size_t i=0;i<n;++i){
  Pair p=b[i];if(total==0)first=p;double t=total/48000.;
  while(shot+1<int(ford_audio::edit.size())&&t>=ford_audio::edit[shot+1].ri/24.)++shot;
  if(!std::isfinite(p.l)||!std::isfinite(p.r))++bad;
  else {all.add(p.l,p.r);shots[shot].add(p.l,p.r);if(total)jump=std::max({jump,std::abs(double(p.l)-last.l),std::abs(double(p.r)-last.r)});
   if(t>=143.98)endPeak=std::max({endPeak,std::abs(double(p.l)),std::abs(double(p.r))});
   for(int k=0;k<9;++k)if(t>=clearings[k][0]&&t<clearings[k][1])quiet[k]=std::max({quiet[k],std::abs(double(p.l)),std::abs(double(p.r))});
  }
  last=p;++total;
 }
 auto rms=[](long double v,uint64_t n){return std::sqrt(double(v/std::max<uint64_t>(1,n)));};
 double L=rms(all.l,all.n),R=rms(all.r,all.n),stereo=rms((all.l+all.r)/2,all.n),mono=rms(all.mono,all.n);
 std::cout<<std::setprecision(12)<<"{\n\"frames\":"<<total<<",\n\"nonfinite_frames\":"<<bad<<",\n\"duration_seconds\":"<<total/48000.<<",\n\"sample_peak_dbfs\":"<<db(all.peak)<<",\n\"rms_dbfs\":"<<db(stereo)<<",\n\"left_rms_dbfs\":"<<db(L)<<",\n\"right_rms_dbfs\":"<<db(R)<<",\n\"balance_db\":"<<db(L/R)<<",\n\"mono_loss_db\":"<<db(mono/stereo)<<",\n\"correlation\":"<<double(all.lr)/std::sqrt(double(all.l*all.r))<<",\n\"dc_left\":"<<double(all.meanL/all.n)<<",\n\"dc_right\":"<<double(all.meanR/all.n)<<",\n\"maximum_adjacent_jump\":"<<jump<<",\n\"first_pair\":["<<first.l<<','<<first.r<<"],\n\"last_pair\":["<<last.l<<','<<last.r<<"],\n\"final_20ms_peak_dbfs\":"<<db(endPeak)<<",\n\"clearings\":[";
 for(int k=0;k<9;++k){if(k)std::cout<<',';std::cout<<"{\"start\":"<<clearings[k][0]<<",\"end\":"<<clearings[k][1]<<",\"peak_dbfs\":"<<db(quiet[k])<<'}';}
 std::cout<<"],\n\"shots\":[";
 for(int k=0;k<int(ford_audio::edit.size());++k){if(k)std::cout<<',';const auto&s=shots[k];std::cout<<"{\"shot\":\""<<ford_audio::edit[k].name<<"\",\"start\":"<<ford_audio::edit[k].ri/24.<<",\"end\":"<<ford_audio::edit[k].ro/24.<<",\"frames\":"<<s.n<<",\"rms_dbfs\":"<<db(rms((s.l+s.r)/2,s.n))<<",\"peak_dbfs\":"<<db(s.peak)<<'}';}
 std::cout<<"]\n}\n";return bad?2:0;
}
