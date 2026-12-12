#pragma once
#include <array>
#include <cmath>
namespace ford_audio {
// The 50-shot bravura edit: integer frames, source in inclusive and out exclusive.
struct CutSlice { const char* name; const char* take; int si,so,ri,ro; double rate()const {return double(ro-ri)/(so-si);} };
inline constexpr std::array<CutSlice,50> edit = {{
 {"ripples","tremor",66,162,0,84},
 {"hoof","madder",178,228,84,120},
 {"drum","indigo",387,450,120,165},
 {"bugle","madder",237,300,165,210},
 {"scarlet","madder",300,384,210,267},
 {"blue","indigo",462,594,267,351},
 {"prince","crowns",630,708,351,399},
 {"rajah","crowns",729,834,399,465},
 {"country","ford",840,972,465,552},
 {"west","ford",990,1028,552,582},
 {"east","ford",1032,1076,582,612},
 {"ride","ford",1076,1104,612,633},
 {"earth","charge",1116,1182,633,678},
 {"feet","charge",1182,1227,678,708},
 {"saddle","charge",1227,1290,708,750},
 {"shield","charge",1290,1350,750,789},
 {"approach","charge",1350,1392,789,819},
 {"halt","check",1392,1536,819,939},
 {"point","orders",1644,1740,939,1011},
 {"pat","orders",1740,1794,1011,1050},
 {"notch","distance",1806,1860,1050,1095},
 {"crescent","distance",1872,1929,1095,1140},
 {"reach","distance",1932,2037,1140,1212},
 {"call","question",2046,2127,1212,1287},
 {"answer","question",2127,2208,1287,1362},
 {"step","question",2217,2268,1362,1398},
 {"loop","old",2301,2520,1398,1578},
 {"below","below",2520,2775,1578,1779},
 {"squirt","little",2808,2979,1779,1899},
 {"reply","little",2979,3144,1899,2016},
 {"game","summer",3144,3252,2016,2094},
 {"garland","summer",3252,3384,2094,2202},
 {"rally","signal",3384,3492,2202,2277},
 {"draw","signal",3492,3576,2277,2334},
 {"rain","first",3576,3690,2334,2418},
 {"slipper","first",3690,3762,2418,2466},
 {"ready","first",3768,3840,2466,2508},
 {"deluge","second",3840,3963,2508,2592},
 {"feather","second",3963,4096,2592,2670},
 {"drench","trumpet",4080,4104,2670,2694},
 {"horn","trumpet",4104,4239,2694,2790},
 {"standdown","trumpet",4239,4314,2790,2838},
 {"drop","dignity",4344,4404,2838,2886},
 {"moustache","dignity",4404,4458,2886,2931},
 {"smile","dignity",4458,4524,2931,2982},
 {"replysmile","dignity",4524,4560,2982,3012},
 {"bank","evening",4569,4648,3012,3063},
 {"friends","evening",4650,4848,3063,3216},
 {"sail","regalia",4856,5006,3216,3342},
 {"gold","memory",5016,5130,3342,3456},
}};
inline const CutSlice* sourceSlice(double at) {
 const double frame=at*24.; for(const auto& q:edit)if(frame+1.e-8>=q.si && frame<q.so-1.e-8)return &q; return nullptr;
}
inline double onRelease(const CutSlice& q,double at){return (q.ri+(at*24.-q.si)*q.rate())/24.;}
inline double releaseTime(double at){const auto* q=sourceSlice(at);return q?onRelease(*q,at):-1.;}
inline double releaseLength(const CutSlice& q,double length){return std::max(.025,length*q.rate());}
}
