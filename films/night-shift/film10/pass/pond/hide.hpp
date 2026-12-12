#pragma once
#include "life.hpp"
namespace pond {
enum Region { Hide=1,Leg,Arm,Toe,Brow,OrbitL,OrbitR,Lid,Crease,Drum,Snout,Naris,Gland,Membrane,Collar,WaterBead,BackFold,FootSole,LeafBlade,LeafRib,Simple,DarkToe };
inline constexpr int TAG=32;
inline constexpr int MaxPopulation=1400;
inline std::array<Life,MaxPopulation> occupants;
inline std::array<Life,MaxPopulation> lastPose;
// Retain the high-resolution animal's undisturbed surface through every
// contraction of the throat, eyelids and legs. This also supplies the lens
// with the previous position of the piece of skin it is actually looking at.
struct Registration {
    struct Face {int a,b,c;};
    std::vector<V> neutral,previous,current;
    std::vector<Face> triangles;
    std::vector<float> seam;
    enum { PartOffset=4096 };
    int trackedID=0;
    void prepare(int id) {
        if(id!=trackedID){neutral.clear();trackedID=id;}
        triangles.clear();previous.clear();current.clear();seam.clear();
        if(triangles.capacity()<160000)triangles.reserve(160000);
        if(previous.capacity()<94000){seam.reserve(94000);previous.reserve(94000);current.reserve(94000);neutral.reserve(94000);}
    }
    static bool tracked(int tag){return tag>=(PartOffset*TAG);}
    V at(int tag,V world,bool prior,float* weight=nullptr)const{
        size_t k=tag/TAG-PartOffset;
        const Face& f=triangles[k];
        V p0=current[f.a],e0=current[f.b]-p0,e1=current[f.c]-p0,w=world-p0;
        V n=cross(e0,e1);
        float s=1.f/std::max(1.e-28f,dot(n,n));
        float x=dot(cross(w,e1),n)*s, y=dot(cross(e0,w),n)*s;
        if(weight)*weight=seam[f.a]*(1.f-x-y)+seam[f.b]*x+seam[f.c]*y;
        const auto& pts=prior?previous:neutral;
        return pts[f.a]*(1.f-x-y)+pts[f.b]*x+pts[f.c]*y;
    }
};
inline Registration skinBinding;
inline V previous(const Scene&,V p,const Mat& m) {
    if(Registration::tracked(m.tag))return skinBinding.at(m.tag,p,true);
    if(m.kind==K_LEAF)return p;
    const int id=m.tag/TAG;if(id<0||id>=MaxPopulation-1)return p;
    const Life& a=occupants[id];const Life& b=lastPose[id];
    if(dot(b.Y,b.Y)<.9f)return p;
    return b.world(a.local(p));
}
inline Mat hide(int tag,int reg=Hide,float shade=1.f) {
    const bool eye=(reg==OrbitL || reg==OrbitR),leaf=(reg==LeafBlade||reg==LeafRib);
    return Mat((eye?V(.053f,.032f,.012f):V(.164f,.119f,.079f))*shade,eye?.085f:.42f,0,eye?.98f:.5f,0,
           leaf?K_LEAF:eye?K_EYE:reg==Simple?K_TOAD:K_SKIN,tag*TAG+reg);
}
inline unsigned hashCell(int x,int y,int z) {
    return unsigned(x)*2692739u+unsigned(y)*802919u+unsigned(z)*110507u;
}
inline float tinyHash(unsigned h) { h^=h>>15;h*=0x9e3779b9u;h^=h>>12;return float(h>>8)*(1.f/16777216.f); }
inline float poly(float p) {return p*p*(3.f-2.f*p);}
inline V abs3(V a) {return V(fabsf(a.x),fabsf(a.y),fabsf(a.z));}
inline V floor3(V p) {return V(floorf(p.x),floorf(p.y),floorf(p.z));}
inline float field(V p,V* gradient=nullptr) {
    V q=floor3(p), f=p-q;
    unsigned i=hashCell(int(q.x),int(q.y),int(q.z));
    float u=poly(f.x),v=poly(f.y),w=poly(f.z);
    constexpr unsigned X=2692739u,Y=802919u,Z=110507u;
    float a=tinyHash(i), b=tinyHash(i+X),c=tinyHash(i+Y),d=tinyHash(i+X+Y);
    float e=tinyHash(i+Z),g=tinyHash(i+X+Z), h=tinyHash(i+Y+Z),j=tinyHash(i+X+Y+Z);
    float ab=mix(a,b,u), cd=mix(c,d,u),eg=mix(e,g,u),hj=mix(h,j,u);
    float mn=mix(ab,cd,v),mx=mix(eg,hj,v);
    if(gradient) *gradient=V(mix(mix(b-a,d-c,v),mix(g-e,j-h,v),w),mix(cd-ab,hj-eg,w),mx-mn)*(f*(V(1)-f))*6;
    return mix(mn,mx,w);
}
// Rounded clumps in the skin. Sample all neighbours whose support can reach
// this point. The nearest kernel supplies both a contour and its derivative.
inline float verruca(V p,V* gradient=nullptr,float* trait=nullptr) {
    V q=floor3(p), f=p-q;
    int ax=int(q.x),ay=int(q.y),az=int(q.z);
    int sx=f.x<.5f?-1:1,sy=f.y<.5f?-1:1,sz=f.z<.5f?-1:1;
    float r=1.f, attr=0; V v;
    for(int i=0;i<8;i++){
        int dx=(i&1)?sx:0,dy=(i&2)?sy:0,dz=(i&4)?sz:0;
        unsigned h=hash32(hashCell(ax+dx,ay+dy,az+dz));
        V e=f-V(dx,dy,dz)-V(.2175f)-V(h&255u,(h>>8)&255u,(h>>16)&255u)*(.565f/255);
        float a=(h>>24)/255.f;
        float rad=.200f+.318f*a;
        float d=dot(e,e);
        if(d<r*rad*rad){r=d/(rad*rad);attr=a;v=e*(-2.f/(rad*rad));}
    }
    if(gradient)*gradient=v;
    if(trait)*trait=attr;
    return 1.f-r;
}
inline float wart(V p) {
    float v=verruca(p*V(.206f,.261f,.245f));
    float w=verruca(p*.112f+V(.2f,8.f,1.4f));
    return 1.21f*v*v+1.42f*w*w+.313f*(field(p*.68f)-.5f);
}
inline float signPow(float n,float e){return copysignf(powf(fabsf(n),e),n);}
inline float mouth(float x) {
    return 31.5f+3.32f*pulse(33.3f,67.6f,x)-.93f*puff((x-34.f)*.103f)+.32f*std::sin(.27f*x);
}
struct Socket {
    V c,H,U,F;
    float blink=0,side=1;
    explicit Socket(const Life& a,int s) {
        side=s;blink=s>0?a.rightBlink:a.leftBlink;
        F=norm(V(.539f,.094f,.84f*side)); H=norm(V(F.z*side,0,-F.x*side)); U=cross(F,H)*side;
        c=eyeSocket(s)-F*(.88f*blink)-U*(.64f*blink);
    }
    V ray(float lon,float lat)const{return H*sinf(lon)+(U*sinf(lat)+F*cosf(lat))*cosf(lon);}
    V at(float lon,float lat,float r)const{return c+ray(lon,lat)*r;}
    float aperture(float lon,int d)const{
        float edge=std::min(1.f,fabsf(lon)*.657f);
        float rise=d>0?.684f:-.625f;
        rise*=1-.33f*edge*edge;
        return mix(rise,.273f+.058f*std::cos(2*lon),blink)+.018f*std::sin(lon*4.f+.7f*side);
    }
};
}
