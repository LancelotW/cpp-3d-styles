// BREAD. A single hand-scored loaf at four stages of its life.
// Local millimetre-scale deformations and colour stay with the dough as it rises.
#include "../bake.h"
#include <algorithm>
#include <array>
#include <cstddef>
namespace baker {
namespace dough {
static constexpr float pi=3.14159265358979f,tau=pi*2;
using std::max;using std::min;
inline float sq(float x){return x*x;}
inline float clamp(float a){return min(1.f,max(0.f,a));}
inline float smooth(float a,float b,float x){x=clamp((x-a)/(b-a));return x*x*(3-2*x);}
template<class T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
inline float bell(float x){return expf(-x*x);}
inline float len(float x,float y){return sqrtf(x*x+y*y);}
inline float cutout(float x,float y,float w,float h,float corner){
    float a=fabsf(x)-w+corner,b=fabsf(y)-h+corner;
    return min(0.f,max(a,b))+len(max(a,0.f),max(b,0.f))-corner;
}
} }
#include "seal.h"
#include "malt.h"
#include "foam.h"
#include "split.h"
namespace baker { namespace dough {
struct Rise{
    float bake,heat,release,coal,sx,sy;
    Rise(const Request&r){
        coal=r.charred?1.f:0.f;bake=coal>0?1.f:clamp(r.bake);
        release=r.charred||bake>.001f?1.f:clamp(r.release);
        heat=1-sq(1-bake);
        sx=.899f+.121f*heat-.058f*coal;
        sy=.727f+.286f*heat-.179f*coal;
    }
};
struct Profile{float r,h;};
static constexpr Profile profile[]={
    {0,3.84f},{.96f,5.12f},{2.05f,5.74f},{3.11f,6.06f},{4.31f,6.23f},
    {5.40f,6.28f},{6.43f,6.21f},{7.45f,6.00f},{8.47f,5.68f},{9.32f,5.29f},
    {9.78f,4.87f},{10.116f,4.409f},{10.356f,3.987f},{10.488f,3.612f},
    {10.484f,3.333f},{10.357f,3.103f},{10.104f,2.927f},{10.048f,2.734f},{10.322f,2.531f},
    {10.497f,2.23f},{10.518f,1.87f},{10.405f,1.27f},{10.117f,.71f},
    {9.48f,.23f},{8.51f,.035f},{7.54f,0},{5.f,0},{0,0}
};
inline float spline(float a,float b,float c,float d,float t){
    return b+.5f*t*((c-a)+t*((2.f*a-5.f*b+4.f*c-d)+t*(3.f*(b-c)+d-a)));
}
inline Profile section(float t){
    int i=min(26,int(t));float q=t-i;
    auto a=profile[max(0,i-1)],b=profile[i],c=profile[i+1],d=profile[min(27,i+2)];
    return {spline(a.r,b.r,c.r,d.r,q),max(0.f,spline(a.h,b.h,c.h,d.h,q))};
}
inline Mark plate(const Rise&life){
    Mark m;
    m.width=5.30f*life.sx/.899f;m.height=1.8032f*life.sx/.899f;
    m.depth=.31f-.178f*life.release+.018f*life.heat-.014f*life.coal;
    m.p={-.083f*life.sx,5.99f*life.sy-m.depth,7.39f*life.sx};
    m.down=norm({0.f,-.249f*life.sy/life.sx,1.f});
    return m;
}
// Unfold the meridian beneath the brow, keeping the coordinates on top in
// the original plane. The vertical walls and lip of the waist get their own
// continuous strip of skin. No seam can face an oblique camera.
inline float run(float t,float r){
    if(t<=7)return r;
    static constexpr float along[]={6.43f,7.45f,8.51f,9.45f,10.33f,11.03f,11.52f,11.92f,
        12.38f,13.10f,13.51f,13.87f,14.3f,14.67f,15.07f,15.72f,16.38f,
        17.22f,18.22f,19.204f,21.744f,26.74f};
    int i=min(20,int(t)-6);
    return spline(along[i-1],along[i],along[i+1],along[min(i+2,21)],t-6-i);
}
struct Loaf{
    const Request q;
    Rise life;
    Mark m;
    Loaf(const Request&r):q(r),life(q),m(plate(life)){}
    Vertex grain(float angle,float t) const;
};
}
Mark mark(const Request&r){return dough::plate(dough::Rise(r));}
}
#include "shape.h"
#include "chaff.h"
#include "tessellate.h"
#include "crust.h"
