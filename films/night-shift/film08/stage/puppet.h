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
enum Mat:uint8_t { MATTE, WOOD, PAINT, SKIN, WOOL, SILK, VELVET, LINEN, LEATHER, HAIR, BRASS, VARNISH, GLASS, PAPER, IVORY, LIGHT, LACQUER };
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
namespace orchestra { inline void draw(float t); }
namespace maestro { inline void draw(float t); }
