#define BELLINI_FOLLOW 1
#include "geometry.h"
#include "adriatic.h"
#include <ctime>
#ifndef TESTCAM
#define USE_SUMMER
#define USE_STAFF
#define USE_SISTERS
#define USE_FATHER
#define USE_MILO
#define USE_WATER
#endif
#if defined(USE_SUMMER)
#include "summer/summer.h"
#else
namespace summer { inline void draw(const stage::Cue&){} }
#endif
#if defined(USE_STAFF)
#include "staff/staff.h"
#else
namespace staff { inline void draw(const stage::Cue&){} }
#endif
#if defined(USE_FATHER)
#include "father/father.h"
#else
namespace father { inline void draw(const stage::Cue&){} }
#endif
#if defined(USE_MILO)
#include "milo/milo.h"
#else
namespace milo { inline void draw(const stage::Cue&){} }
#endif
#if defined(USE_WATER)
#include "water/water.h"
#else
namespace water { inline void draw(const stage::Cue&){} }
#endif
#ifndef USE_WATER
namespace water {
using namespace stage;
inline float focus(V,float d){return d;}
inline C wet(V,V,C c){return c;}
inline C pixel(V o,V v,C c,float stop){
 if(v.y<-.0001f){
    float s=-o.y/v.y;V q=o+v*s;
    if(s>0.f&&s<stop&&abs(q.x)<12.5f&&abs(q.z)<6.25f){
       float w=stage::grain(q.x*.93f,q.z*1.69f+.91f*stage::cam.cue.t);
       return mix({.011f,.41f,.516f},{.063f,.637f,.687f},w);
    }
 }
 return c;
}
}
#endif
#ifdef USE_SISTERS
#include "sisters/sisters.h"
#endif
#include "cabina.h"
#include "camera.cpp.h"
int main(int argc,char**argv){
 using namespace stage;
 if(argc!=7)return 2;
 int W=atoi(argv[2]),H=atoi(argv[3]),n=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
 int id=0;while(id<SHOT_COUNT&&strcmp(argv[1],slate[id].name))id++;
 if(id>=SHOT_COUNT||W<8||H<8||n<1||first<0||count<0||first>n||count>n-first)return 2;
 for(int i=0;i<512*512;i++)noise[i]=random(i,17);
 mesh.reserve(1100000);
 for(int f=first;f<first+count;f++)negative(Shot(id),W,H,f);
 return ferror(stdout)?3:0;
}
