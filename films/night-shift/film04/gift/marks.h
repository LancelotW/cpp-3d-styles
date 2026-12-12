#pragma once
#include "../thief/shadows.h"

// Every department works in the original shoreline clock. The editor adds
// eight seconds at release. Times denote exposures, including exact strikes.
namespace gift {
using queuework::flat;
using queuework::pulse;
using queuework::angle;
using queuework::yawDelta;
using thief::turn;
using thief::bed;
using thief::orient;
constexpr float littlest=1.73f;
constexpr float body=2.4f;
constexpr float stop=67.75f, dive=69.75f;
constexpr float grip=72+4/24.f, scrape=72+20/24.f, second=73+10/24.f;
constexpr float topple=74+10/24.f, close=75+8/24.f, knock=75+11/24.f;
constexpr float peep=78, signal=peep-8/24.f, respond=peep+5/24.f, rise=peep+12/24.f;
constexpr float touch=81+15/24.f, brush=82+5/24.f;
constexpr float wait=85+20/24.f, catchUp=87.75f;
struct Cut{const char*name; int frame,count;};
constexpr Cut cuts[]={{"notice",1536,108},{"return",1644,72},{"heave",1716,66},{"shield",1782,48},
                     {"listen",1830,96},{"touch",1926,90},{"together",2016,144}};
constexpr int cutAt(float t){int j=0;while(j<6&&cuts[j+1].frame<=24*t)++j;return j;}

// Across goes out of the mouth of the old upturned cap. Its tarnished
// ring spans the depth axis. Everything else is marked from that object.
constexpr V origin(-13.72f,0,.05f);
constexpr float zero=1.452f-1.570796327f;
const V across=horizon(zero),away=cross(across,Y);
inline V point(float x,float y,float z){return origin+across*x+Y*y+away*z;}
inline V mark(float x,float z){return bed(point(x,0,z));}
inline V local(V p){V q=p-origin;return {dot(across,q),q.y,dot(away,q)};}
inline float wiggle(float t,float f=.83f){return .7f*sinf(t*f)+.3f*sinf(2.72f*t*f+.71f);}

// Shape-preserving cubic tangents. At a stop, feet stay in place. A mark
// partway through a dash does not cause a false stutter.
struct Key { float t,x,z,yaw; };
inline float slope(float a,float b,float u,float v){
    if(a*b<=0)return 0;
    return 3.f*(u+v)/((u+2*v)/a+(v+2*u)/b);
}
inline float cubic(float x,float y,float v,float w,float t){
    return mix(x,y,t*t*(3-2*t))+t*(1-t)*(v-(v+w)*t);
}
inline Key path(float t,std::initializer_list<Key> m){
    const Key* b=m.begin();const Key* e=m.end()-1;
    if(t<=b->t)return *b;if(t>=e->t)return *e;
    const Key* p=b;
    while(t>p[1].t)++p;
    float d=p[1].t-p->t,a=(t-p->t)/d;
    auto eval=[&](float Key::*field){
        float l=p->*field,r=p[1].*field,q=(r-l)/d;
        float u=p==b?0:slope((l-p[-1].*field)/(p->t-p[-1].t),q,p->t-p[-1].t,d);
        float v=p+1==e?0:slope(q,(p[2].*field-r)/(p[2].t-p[1].t),d,p[2].t-p[1].t);
        return cubic(l,r,d*u,d*v,a);
    };
    return {t,eval(&Key::x),eval(&Key::z),eval(&Key::yaw)};
}
inline float curve(float t,std::initializer_list<pair<float,float>>m){
    auto b=m.begin(),e=m.end()-1;
    if(t<=b->first)return b->second;if(t>=e->first)return e->second;
    auto p=b;while(t>p[1].first)++p;
    float d=p[1].first-p->first,w=(t-p->first)/d;
    float l=p->second,r=p[1].second,q=(r-l)/d;
    float u=p==b?0:slope((l-p[-1].second)/(p->first-p[-1].first),q,p->first-p[-1].first,d);
    float v=p+1==e?0:slope(q,(p[2].second-r)/(p[2].first-p[1].first),d,p[2].first-p[1].first);
    return cubic(l,r,d*u,d*v,w);
}
}
