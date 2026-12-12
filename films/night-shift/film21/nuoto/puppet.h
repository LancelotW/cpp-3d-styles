#pragma once
#include <cmath>
#include <algorithm>
#include <cstdint>
#include <vector>
// Stage API. Human metres. Positive Y up. Positive Z into the stage. Positive X to the right
// in the audience view. sRGB albedo colours like those on the paintbox, on a 0..255 scale.
namespace stage {
struct V {
    float x,y,z;
    constexpr V(float x=0,float y=0,float z=0):x(x),y(y),z(z){}
    V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    V operator-()const{return {-x,-y,-z};}
    V operator*(float k)const{return {x*k,y*k,z*k};}
    V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
    V operator/(float k)const{return (*this)*(1.f/k);}
    V& operator+=(V b){x+=b.x;y+=b.y;z+=b.z;return *this;}
    V& operator-=(V b){x-=b.x;y-=b.y;z-=b.z;return *this;}
    V& operator*=(float k){x*=k;y*=k;z*=k;return *this;}
};
inline V operator*(float k,V p){return p*k;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V a){return sqrtf(dot(a,a));}
inline V unit(V a){return a/std::max(.00000001f,len(a));}
inline V mix(V a,V b,float t){return a+(b-a)*t;}
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
using C=V;
enum Mat:uint8_t { MATTE, WOOD, PAINT, SKIN, WOOL, SILK, VELVET, LINEN, LEATHER, HAIR, BRASS, VARNISH, GLASS, PAPER, IVORY, LIGHT, LACQUER, WETSKIN };
struct M {
  C rgb;Mat kind;
  constexpr M(C c,Mat k=MATTE):rgb(c),kind(k){}
  constexpr M(float r=0,float g=0,float b=0,Mat k=MATTE):rgb(r,g,b),kind(k){}
  M operator*(float s)const{return M(rgb*s,kind);}
};
// Surfaces are two-sided. Smooth vertices use WORLD space unit normals.
void tri(V a,V b,V c,M mat);
void smooth(V a,V b,V c,V na,V nb,V nc,M mat);
void quad(V a,V b,V c,V d,M mat);
void rect(V centre,V rightHalf,V upHalf,M mat);
void box(V centre,V rightHalf,V upHalf,V depthHalf,M mat);
// Round tapered rod, radii, sides and end caps.
void rod(V a,V b,float ra,float rb,M mat,int sides=8,bool cap=true);
void rod(V a,V b,float radius,M mat,int sides=8,bool cap=true);
// Smooth ellipse defined by radii and two orientation axes.
void egg(V centre,V radii,M mat,V right=X,V up=Y,int sides=12,int rings=0);
// Camera-facing fine wire stretched between points, radius in human metres.
void line(V a,V b,float radius,M mat);
V cameraPosition();
float projectedHeight(V centre,float size);
}
namespace stage {
enum Shot : int { PROGRAMME, LIDO, SWAN, DEEP, ROSSO, PIKE, ORO, LAST, CLIMB, WALK, TOES, MILO, READY, REVERSE, WITHDRAW, ARITHMETIC, RUN, RULES, GAIT, HEELS, BAND, PLAN, PATENT, ARRIVAL, AZZURRO, DRY, FINE, SALT, PATENT2, CABIN, RUNG, COMPANY, COSTUME, GIGGLES, COURAGE, DROP, KNOCK, EXCHANGE, FINGERS, COUNT, TANDEM, TWO, FOAM, AIR, SENTINELS, MATCH, TUCK, FAMILY, SHOT_COUNT };
struct Cue {
  Shot shot;
  float t,pose,start,end;
  V eye,aim;
  int w,h;  // native output size (before oversampling)
  float focal; // native output pixels. Centre at (w/2,h/2).
  V right,up,forward; // world-space optical basis, includes any roll
  int rasterW=0,rasterH=0;
};
// Shots in the duet with enough light and scale to read the top of
// the spine, the jaw and the inlaid eyes. Keep detail steady per lens.
inline bool duetPortrait(Shot s){
  return s==COSTUME||s==GIGGLES||s==COURAGE||s==EXCHANGE||s==COUNT||
         s==AIR||s==SENTINELS||s==MATCH||s==TUCK||s==FAMILY;
}
C sampleMirror(V worldAtSurface,V reflectedDirection);
C submerged(V projectedPoint,C fallback);
float solar(V world);
inline float pathU(float k){return std::clamp(k,0.f,1.f);}
inline float pathS(float k){k=pathU(k);return k*k*(3.f-2.f*k);}
inline float accel(float t,float l){return t<=0?0:t>=l?t-.5f*l:t*t/(2*l);}
inline V route(float t){
  if(t<=57.60f)return {10,.16f,8.54f};
  if(t<63.30f){
    // First run, then .82 seconds to brake on hearing the whistle.
    float u=(accel(t-57.6f,.57f)-accel(t-60.28f,.82f))/(3.50f-.285f-.41f);
    u=pathU(u);
    return {10.f-4.72f*u,.16f,8.54f-.64f*pathS(u*2.15f)};
  }
  if(t<73.25f){
    float u=accel(t-63.3f,.46f)/9.72f;
    return {5.28f-20.14f*u,.16f,7.9f};
  }
  if(t<74.75f){
    float a=(t-73.25f)*(1.57079632679f/1.5f);
    return {-14.86f-1.95f*sinf(a),.16f,5.95f+1.95f*cosf(a)};
  }
  float u=pathU((t-74.75f-accel(t-77.34f,.666f))/2.923f);
  return {-16.81f,.16f,5.95f*(1-u)};
}
inline V bearing(float t){
  if(t<58.07f){float a=1.57079632679f*pathS((t-57.27f)/.80f);return {-sinf(a),0,-cosf(a)};}
  if(t<73.25f)return -X;
  if(t<74.75f){float a=(t-73.25f)*(1.57079632679f/1.5f);return {-cosf(a),0,-sinf(a)};}
  float b=1.57079632679f*pathS((t-77.15f)/.98f);return {sinf(b),0,-cosf(b)};
}
}
