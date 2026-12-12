#pragma once
#include <cstdint>
#include <cmath>
#include <vector>
namespace baker {
// centimetres, Y up, +Z towards camera, base y=0, round centred on x=z=0.
// In the inscription +X reads to the right and +Z toward bottom of letters.
struct V {
    float x=0,y=0,z=0;
    constexpr V()=default;
    explicit constexpr V(float s):x(s),y(s),z(s){}
    constexpr V(double a,double b,double c=0):x(a),y(b),z(c){}
    V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
    V operator*(float s)const{return {x*s,y*s,z*s};}
    V operator/(float s)const{return *this*(1/s);}
    V operator-()const{return {-x,-y,-z};}
    V& operator+=(V b){return *this=*this+b;}
    V& operator-=(V b){return *this=*this-b;}
    V& operator*=(float s){return *this=*this*s;}
    V& operator*=(V b){return *this=*this*b;}
};
inline V operator*(float s,V v){return v*s;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float length(V a){return std::sqrt(dot(a,a));}
inline V norm(V a){return a/std::sqrt(1.e-22f+dot(a,a));}
struct Vertex {
    V p;             // bread-space position
    V n;             // unit normal out of the loaf
    V a,b;           // six custom floats interpolated to the surface
};
struct Tri {int i,j,k;};
struct Mesh {
    std::vector<Vertex> verts;
    std::vector<Tri> tris;
    int add(Vertex v){int i=int(verts.size());verts.push_back(v);return i;}
    void tri(int i,int j,int k){tris.push_back({i,j,k});}
};
enum Shot {STAMP, OVEN, HEARTH, TABLE, TREMOR, BLAST, COAL, CASE, RELIC, NAME};
struct Request {
    Shot shot=STAMP;
    double t=0;           // absolute film second
    float bake=0;         // 0 raw, 1 fully baked
    float release=0;      // 0 pressed, 1 free
    bool charred=false;   // surviving carbonised loaf
    int hero=1;           // 1 main loaf, >1 distinct low detail oven extras
};
struct Mark {
    V p;                        // centre of impressed plate at bottom of depression
    V right={1,0,0};            // +x in inscription
    V down={0,0,1};             // +z in inscription. Outward normal = down x right
    float width=5,height=2;     // actual outer dimensions of pressure plate
    float depth=.22f;           // depression depth (cm)
};
struct Surface {
    V color;              // linear RGB albedo
    V n;                  // local normal including bump
    float rough=.72f;     // 0-1, high is rough
    float ao=1;           // 0-1, high is bright
};
void bread(Mesh&,const Request&);
Mark mark(const Request&);
float relief(float x,float z);
Surface crust(Vertex v,const Request&,float footprint);
} // namespace baker
