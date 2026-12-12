#pragma once
#include <cmath>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdint>

struct V {
    float x,y,z;
    constexpr V(double X=0, double Y=0, double Z=0):x(X),y(Y),z(Z){}
    V operator+(V b) const {return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b) const {return {x-b.x,y-b.y,z-b.z};}
    V operator-() const {return {-x,-y,-z};}
    V operator*(float k) const {return {x*k,y*k,z*k};}
    V operator*(V b) const {return {x*b.x,y*b.y,z*b.z};}
    V operator/(float k) const {return *this*(1.f/k);}
    V& operator+=(V b){return *this=*this+b;}
    V& operator-=(V b){return *this=*this-b;}
    V& operator*=(float k){return *this=*this*k;}
    V& operator*=(V k){return *this=*this*k;}
    V& operator/=(float k){return *this=*this/k;}
};
inline V operator*(float k,V a){return a*k;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float length(V a){return std::sqrt(dot(a,a));}
inline V norm(V a){return a/std::sqrt(std::max(dot(a,a),1e-25f));}
inline V mix(V a,V b,float f){return a+(b-a)*f;}
struct Mat {
    int hex;
    float rough,metal,emit;
    int texture;
    constexpr Mat(int color=0xFFFFFF,float r=.55f,float m=0,float e=0,int tex=0):
        hex(color),rough(r),metal(m),emit(e),texture(tex) {}
};
enum Finish {
    PLAIN=0, LEAF=1, BARK=2, ENAMEL=3, BRASS=4, FABRIC=5, BRUSH=6,
    STONE=7, WALNUT=8, PLASTER=9, GLASS=10, SILL=11, FLOOR=12, LEATHER=13,
    MESH=14, COLOURGLASS=15, FOLIAGE=16, LIFT_BRASS=17
};
struct Facet {V a,b,c,na,nb,nc; Mat m;};
struct Contact {V p; float rx,rz,strength;};
struct DriftTag {int begin,end;V velocity;};
struct Scene {
    V eye, look; int width=0,height=0; std::string shot;
    std::vector<Facet> faces;
    std::vector<DriftTag> drifts;
    int machineStart=0,machineEnd=0;
    struct {int sprung=0,socket=0,arm=0,optics=0,wire=0,visor=0;} joints;
    void drift(size_t start,V velocity){drifts.push_back({int(start),int(faces.size()),velocity});}
    std::vector<Contact> contacts;
    void tri(V a,V b,V c,Mat m){V n=norm(cross(b-a,c-a));faces.push_back({a,b,c,n,n,n,m});}
    void smooth(V a,V b,V c,V na,V nb,V nc,Mat m){faces.push_back({a,b,c,na,nb,nc,m});}
    void quad(V a,V b,V c,V d,Mat m){tri(a,b,c,m);tri(a,c,d,m);}
    void shadow(V p,float rx,float rz,float strength=.45f){contacts.push_back({p,rx,rz,strength});}
    void oriented(V center,V halfX,V halfY,V halfZ,Mat m);
    void box(V center,V fullSize,Mat m);
    void tube(V a,V b,float r,Mat m,int sides=16);
    void cone(V a,V b,float rA,float rB,Mat m,int sides=16);
    void ball(V center,V radii,Mat m,int slices=16,int rings=10);
};
