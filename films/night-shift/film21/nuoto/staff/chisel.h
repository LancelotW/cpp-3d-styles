#pragma once
#include "../puppet.h"
#include <array>
#include <initializer_list>

namespace staff {
using namespace stage;
using std::abs;
using std::min;
using std::max;
constexpr float pi=3.141592653589793238f, tau=2*pi, deg=pi/180.f;
constexpr M snow{251,239,203,LINEN}, cream{237,223,184,LINEN}, navy{24,49,68,WOOL},
            poppy{203,46,32,WOOL}, cinnabar{181,44,32,PAINT}, inky{22,28,32,PAINT},
            brass{213,149,57,BRASS}, gild{237,186,88,BRASS}, nickel{174,183,176,BRASS},
            cord{210,161,82,SILK}, shadow{62,38,31,HAIR}, coal{36,25,24,HAIR};
inline float lerp(float a,float b,float f){return a+(b-a)*f;}
inline float sat(float x,float a=0.f,float b=1.f){return std::clamp(x,a,b);}
inline float sstep(float a,float b,float t){float f=sat((t-a)/(b-a));return f*f*(3.f-2*f);}
inline float span(float a,float b,float c,float d,float t){return sstep(a,b,t)*sstep(d,c,t);}
inline float sq(float x){return x*x;}
inline float bell(float x,float m,float w){float q=(x-m)/w;return abs(q)>3.6f?0.f:expf(-q*q);}
inline float bell(float x){return bell(x,0,1);}
inline float part(float x){return x-floorf(x);}
inline M dye(M m,M b,float t){return {mix(m.rgb,b.rgb,sat(t)),m.kind};}
inline V flat(V a,V n){
    V b=a-n*dot(a,n);
    if(dot(b,b)<1.e-8f)b=cross(n,abs(n.y)>.9f?Z:Y);
    return unit(b);
}
inline V turn(V p,V a,float degrees){
    float t=degrees*deg,c=cosf(t);return p*c+cross(a,p)*sinf(t)+a*(dot(a,p)*(1-c));
}
inline V joint(V root,V end,V bend,float first,float last){
    V d=end-root;float h=max(len(d),.0001f);d=d/h;
    float x=sat((h*h+first*first-last*last)/(2*h),-.975f*first,.998f*first);
    return root+d*x+flat(bend,d)*sqrtf(max(.000001f,first*first-x*x));
}
inline V cubic(V a,V b,V c,V d,float t){
    float v=1-t;return a*(v*v*v)+b*(3*v*v*t)+c*(3*v*t*t)+d*(t*t*t);
}
template<class T> inline T cat(T a,T b,T c,T d,float t){
    float v=1-t;
    return a*(-.5f*t*v*v)+b*(v*v*(1+2*t)+.5f*t*t*v)+c*(t*t*(1+2*v)+.5f*t*v*v)+d*(-.5f*t*t*v);
}
template<class T> inline T through(const T* p,int n,float t) {
    float k=sat(t)*(n-1);int i=min(n-2,int(k));
    return cat(p[max(0,i-1)],p[i],p[i+1],p[min(n-1,i+2)],k-i);
}
struct Key{float t,q;};
inline float curve(float t,std::initializer_list<Key> marks){
    auto i=marks.begin();if(t<i->t)return i->q;
    for(;i+1<marks.end();i++)if(t<(i+1)->t)return lerp(i->q,(i+1)->q,sstep(i->t,(i+1)->t,t));
    return i->q;
}
inline uint32_t hashBits(uint32_t k){
    k+=0x9e3779b9U;k=(k^(k>>16))*0x7feb352dU;k=(k^(k>>15))*0x846ca68bU;return k^(k>>16);
}
inline float speck(int a,int b=0,int c=0){return (hashBits(0x9e3779b1U*a+0x41c64e6dU*b+0xcc9e2d51U*c)>>8)*(1/16777216.f);}
struct Roller {
    uint32_t r;
    explicit Roller(uint32_t i):r(i){}
    float operator()(float a=0,float b=1){r=hashBits(r);return lerp(a,b,(r>>8)*(1/16777216.f));}
};
// Frames use the actor's left as +x and his gaze as +z. The face of an
// upright figure at rest therefore looks back across the water towards -Z.
struct Frame {
    V p,x,y,z;
    explicit Frame(V P={},float yaw=0,float tilt=0,float bank=0):p(P){
        yaw*=deg;tilt*=deg;bank*=deg;
        V r{cosf(yaw),0,sinf(yaw)};
        z={sinf(yaw)*cosf(tilt),sinf(tilt),-cosf(yaw)*cosf(tilt)};
        V u=cross(r,z);
        x=r*cosf(bank)+u*sinf(bank);y=u*cosf(bank)-r*sinf(bank);
    }
    Frame(V P,V R,V U,V F):p(P),x(R),y(U),z(F){}
    V dir(V d)const{return x*d.x+y*d.y+z*d.z;}
    V operator()(V v)const{return p+dir(v);}
    V operator()(float a,float b,float c)const{return p+x*a+y*b+z*c;}

    Frame at(V q)const{return{q,x,y,z};}
};
inline bool seen(const Cue& c,V centre,float radius,float guard=0){
    V d=centre-c.eye;
    float z=dot(c.forward,d);
    if(z+radius<.01f)return false;
    float fx=.5f*c.w/max(1.f,c.focal),fy=.5f*c.h/max(1.f,c.focal);
    return abs(dot(d,c.right))<=z*fx+radius*sqrtf(1+fx*fx)+guard
        && abs(dot(d,c.up))<=z*fy+radius*sqrtf(1+fy*fy)+guard;
}
// Photographic miniature, distant figure, supporting actor, portrait.
// Resolution is locked by shot. A moving lens must never remesh a face.
struct Carve {
    int level=3;
    int n(int a,int b,int c,int d)const{return level==3?d:level==2?c:level==1?b:a;}
    int face(int a,int lo=4)const{return max(lo,int(.5f+a*n(15,27,55,100)*.01f));}
    template<class P,class Colour> void field(int nx,int ny,P point,Colour paint,float rough=.04f,bool closed=false)const{
        int w=nx+1;
        struct Corner{V p,n;};
        std::vector<Corner> mesh(w*(ny+1));
        for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++)mesh[i+j*w].p=point(float(i)/nx,float(j)/ny);
        for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
            int l=i==0?(closed?nx-1:0):i-1,r=i==nx?(closed?1:nx):i+1;
            V a=mesh[r+j*w].p-mesh[l+j*w].p,b=mesh[i+min(ny,j+1)*w].p-mesh[i+max(0,j-1)*w].p;
            mesh[i+j*w].n=unit(cross(a,b));
        }
        auto emit=[&](Corner a,Corner b,Corner c,M m){
            V normal=unit(cross(b.p-a.p,c.p-a.p));
            auto norm=[&](Corner v){return dot(v.n,v.n)<.24f?normal:unit(mix(v.n,normal,rough));};
            smooth(a.p,b.p,c.p,norm(a),norm(b),norm(c),m);
        };
        for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
            int a=i+j*w;auto A=mesh[a],B=mesh[a+1],C=mesh[a+1+w],D=mesh[a+w];
            M m=paint((i+.5f)/nx,(j+.5f)/ny,i,j);
            if((i+j)&1){emit(A,B,D,m);emit(B,C,D,m);}else{emit(A,B,C,m);emit(A,C,D,m);}
        }
    }
    template<class P> void plane(int nx,int ny,P point,M mat,float rough=.08f,bool closed=false,float rag=0)const{
        field(nx,ny,point,[&](float u,float v,int i,int j){return mat*(1+rag*(speck(i,j,nx)-.5f));},rough,closed);
    }
    void marble(V p,V radius,V x,V y,M m,int count=16,int rows=11)const{
        egg(p,radius,m,unit(x),flat(y,unit(x)),face(count,5),face(rows,3));
    }
    struct Pin{
        V p;float a,b;
        Pin(V q={},float x=0,float y=-1):p(q),a(x),b(y<0?x:y){}
        Pin operator+(Pin k)const{return {p+k.p,a+k.a,b+k.b};}
        Pin operator*(float v)const{Pin a=*this;a.p*=v;a.a*=v;a.b*=v;return a;}
    };
    struct Section{V p,x,y;};
    // Sweeping rings in a parallel-transport frame protects the elbow
    // crook, tuba bows and brass braid from flips on a banked armature.
    void sweep(const Pin* pins,int count,V guide,M mat,int around,int steps=1,float wrinkle=0,float bevel=.055f)const{
        int n=(count-1)*steps;
        std::vector<Section> rows(n+1);
        V old,axis=guide;
        for(int j=0;j<=n;j++){
            float u=j/float(n);Pin q=through(pins,count,u);
            V dir=unit(through(pins,count,u+.009f).p-through(pins,count,u-.009f).p);
            if(dot(dir,dir)<.10f)dir=j?old:Y;
            float co=dot(old,dir);
            if(j&&co>-.98f)axis-=(dir+old)*(dot(dir,axis)/(1+co));
            axis=flat(axis,dir);
            rows[j]={q.p,axis*max(.00003f,q.a),cross(dir,axis)*max(.00003f,q.b)};
            old=dir;
        }
        plane(around,n,[&](float u,float v){
            Section a=rows[int(v*n+.5f)];float k=tau*u;
            float d=1+wrinkle*(.53f*cosf(3*k+5*v)+.31f*sinf(7*k+2*v)+.18f*sinf(12*k-3*v));
            return a.p+(a.x*cosf(k)+a.y*sinf(k))*d;
        },mat,bevel,true,wrinkle*.75f);
    }
    void tube(std::initializer_list<Pin> path,V axis,M mat,int sides=14,int steps=2,float wrinkle=.012f,float bevel=.075f)const{
        sweep(path.begin(),int(path.size()),axis,mat,face(sides,5),level<2?1:level<3?max(1,steps-1):steps,wrinkle,bevel);
    }
    template<class F> void seam(F path,int count,float r,M m,bool skip=false)const{
        V a=path(0.f);
        for(int j=1;j<=count;j++){
            V b=path(j/float(count));if(!(skip&&(j&1)))line(a,b,r,m);a=b;
        }
    }
    void braid(V a,V b,V c,V d,float ra,float rb,M m,int samples=10,int sides=0)const{
        V p=a;
        for(int j=1;j<=samples;j++){
            float t=j/float(samples);V q=cubic(a,b,c,d,t);
            if(sides>0)rod(p,q,lerp(ra,rb,t-1.f/samples),lerp(ra,rb,t),m,sides,false);
            else line(p,q,lerp(ra,rb,t-.5f/samples),m);
            p=q;
        }
    }
    void ring(V p,V x,V y,float r,M m,int count=28,int facets=0,float start=0,float end=tau)const{
        auto at=[&](float u){float a=lerp(start,end,u);return p+x*cosf(a)+y*sinf(a);};
        if(!facets){seam(at,count,r,m);return;}
        plane(count,facets,[&](float u,float t){
            V a=at(u);V tangent=unit(at(u+.001f)-at(u-.001f));
            V v=unit(cross(x,y)),w=cross(v,tangent);
            return a+(v*cosf(t*tau)+w*sinf(t*tau))*r;
        },m,.025f,false);
    }
};
} // namespace staff
