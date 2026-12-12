#pragma once
#include "acts.h"
#include <array>
#include <vector>
#include <utility>

namespace milo {
using stage::tri;using stage::quad;using stage::line;using stage::egg;using stage::rod;using stage::smooth;
using stage::MATTE;using stage::WOOD;using stage::PAINT;using stage::SKIN;using stage::WOOL;using stage::SILK;
using stage::VELVET;using stage::LINEN;using stage::LEATHER;using stage::HAIR;using stage::BRASS;
using stage::VARNISH;using stage::GLASS;using stage::IVORY;using stage::LACQUER;using stage::WETSKIN;
constexpr C milk{245,225,185},flax{222,193,152},espresso{48,29,24},earth{102,48,31};
constexpr C rubber[3]={{201,71,56},{228,161,53},{33,86,148}};
constexpr C stripe[3]={{170,49,40},{211,131,32},{23,52,85}};
constexpr C flesh[3]={{203,137,104},{216,153,113},{223,162,122}};
constexpr M cocoa{51,28,22,HAIR},grainBrown{94,53,32,HAIR},chestnut{119,73,45,HAIR};
inline float randomCut(int i,int j=0,int key=0){
    uint32_t a=0x4e22ef13u+uint32_t(i)*0xCAB351A9u+uint32_t(j)*0x9e3779b9u+uint32_t(key)*0x73f5cd11u;
    a=(a^(a>>16))*0x7feb352du;a=(a^(a>>15))*0x846ca68bu;
    return float((a^(a>>16))>>8)*0x1p-24f;
}
struct Chisel {
    int n=0,seed;
    explicit Chisel(int s):seed(s){}
    float operator()(float a=0,float b=1){return blend(a,b,randomCut(n++,seed));}
};
inline float tintCut(int i,int j,int seed,float k=.032f){return 1+k*(randomCut(i,j,seed)-.5f);}
inline M stain(M a,C b,float k){return {mix(a.rgb,b,sat(k)),a.kind};}

template<class T> inline T interpolate(const T* p,int n,float u){
    float x=sat(u)*(n-1);int i=min(n-2,int(x));float t=x-i,s=1-t;
    return p[i]*(s*s*(1+2*t)+.5f*t*t*s)+p[i+1]*(t*t*(1+2*s)+.5f*t*s*s)+
           p[max(i-1,0)]*(-.5f*t*s*s)+p[min(i+2,n-1)]*(-.5f*t*t*s);
}
template<class T,size_t N> inline T interpolate(const T(&p)[N],float u){return interpolate(p,N,u);}
struct Hoop {
    V p,w,d;
    V at(float a,float k=1)const{return p+(w*cosf(a)+d*sinf(a))*k;}
    Hoop operator*(float x)const{return {p*x,w*x,d*x};}
    Hoop operator+(const Hoop& q)const{return {p+q.p,w+q.w,d+q.d};}
};
struct Cut {
    V p;float w,d;
    Cut(V p={},float w=0,float d=-1):p(p),w(w),d(d<0?w:d){}
    Cut operator+(const Cut& q)const{Cut x;x.p=p+q.p;x.w=w+q.w;x.d=d+q.d;return x;}
    Cut operator*(float k)const{Cut x;x.p=p*k;x.w=w*k;x.d=d*k;return x;}
};
struct Skinning {
    std::vector<Hoop> rings;
    Hoop at(float v)const{return interpolate(rings.data(),int(rings.size()),v);}
    V P(float v,float a,float k=1)const{return at(v).at(a,k);}
};
// Adapt the resolution for a complete shot. Changing the number of strips
// mid-take would make all the little knife marks crawl across his face.
struct Bench {
    int quality;
    int n(int k,int floor=3)const{
        constexpr float factor[]={.219f,.333f,.53f,.76f,1.f};
        return max(floor,int(k*factor[quality]+.5f));
    }
    int count(int k,int floor=0)const{
        constexpr float factor[]={.032f,.104f,.286f,.565f,1.f};
        return max(floor,int(k*factor[quality]+.5f));
    }
    template<class Shape,class Colour>
    void grid(int nu,int nv,Shape shape,Colour colour,float bevel=.06f,bool loop=false,bool flip=false)const{
        int pitch=nu+1;
        std::vector<V> points(pitch*(nv+1)),normal(points.size());
        auto at=[&](int i,int j)->V&{return points[i+j*pitch];};
        float du=1.f/nu,dv=1.f/nv;
        for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++)at(i,j)=shape(du*i,dv*j);
        for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
            int r=i==nu?(loop?1:nu):i+1,l=i==0?(loop?nu-1:0):i-1;
            V a=at(r,j)-at(l,j),b=at(i,min(nv,j+1))-at(i,max(0,j-1));
            V n=flip?cross(b,a):cross(a,b);
            float length2=dot(n,n);
            normal[i+j*pitch]=length2>1.e-22f?n/sqrtf(length2):V{};
        }
        auto emit=[&](int a,int b,int c,M m){
            V face=cross(points[b]-points[a],points[c]-points[a]);
            float l=dot(face,face);
            if(l<1.e-22f)return;
            face*=float(flip?-1:1)/sqrtf(l);
            auto N=[&](int i){
                V v=normal[i];
                if(dot(v,v)<.45f||dot(v,face)<.02f)return face;
                return bevel>0?safe(mix(v,face,bevel),face):v;
            };
            smooth(points[a],points[b],points[c],N(a),N(b),N(c),m);
        };
        for(int j=0;j<nv;j++)for(int i=0;i<nu;i++){
            M m=colour((i+.5f)*du,(j+.5f)*dv,i,j);
            int a=i+pitch*j,b=a+1,c=b+pitch,d=a+pitch;
            if((i^j)&1){emit(a,b,c,m);emit(a,c,d,m);}
            else{emit(a,b,d,m);emit(b,c,d,m);}
        }
    }
    template<class F>
    void patch(int nu,int nv,F shape,M m,float bevel=.065f,bool loop=false,bool flip=false,float cut=.0f)const{
        grid(nu,nv,shape,[&](float,float,int i,int j){return m*tintCut(i,j,nu+nv,cut);},bevel,loop,flip);
    }
    template<class F>
    void seam(F path,int steps,float r,M m,bool full=false,bool dashed=false)const{
        steps=n(steps,4);V last=path(0.f);
        for(int i=1;i<=steps;i++){
            float v=i/float(steps);V p=path(v);
            if(!dashed||(i%2)){
                if(full)rod(last,p,r,m,quality>=3?6:5,false);
                else line(last,p,r,m);
            }
            last=p;
        }
    }
    template<class F>
    void filament(F path,float r,float tip,M paint,int pieces,bool full=false)const{
        int k=n(pieces,3);V last=path(0.f);
        for(int i=1;i<=k;i++){
            float t=i/float(k);V p=path(t);
            float ra=blend(r,tip,(i-1.f)/k),rb=blend(r,tip,t);
            if(full)rod(last,p,ra,max(.000012f,rb),paint,quality>=3?5:4,false);
            else line(last,p,.5f*(ra+rb),paint);
            last=p;
        }
    }
    void curl(V a,V b,V c,V d,float r,float tip,M paint,int pieces=8,bool full=false)const{
        filament([&](float u){return bez(a,b,c,d,u);},r,tip,paint,pieces,full);
    }
    void bead(V p,V r,V u,V dims,M m,int slices=15,int rings=9)const{
        egg(p,dims,m,safe(r,X),project(u,safe(r,X)),n(slices,6),n(rings,4));
    }
    Skinning pipe(std::initializer_list<Cut> cuts,V guide,M m,int count=15,int divisions=3,float facet=.11f,float rib=.007f,float twist=0)const{
        const Cut*co=cuts.begin();int kn=int(cuts.size());
        int steps=(kn-1)*max(1,int(.49f+divisions*(quality<=1?.41f:quality==2?.63f:quality==3?.77f:1.f)));
        Skinning result;result.rings.reserve(steps+1);
        V axis=guide,prev{};
        for(int i=0;i<=steps;i++){
            float v=i/float(steps);
            Cut k=interpolate(co,kn,v);
            V d=safe(interpolate(co,kn,v+.006f).p-interpolate(co,kn,v-.006f).p,i?prev:safe(co[kn-1].p-co[0].p));
            if(i&&dot(prev,d)>-.91f)axis-=(prev+d)*(dot(axis,d)/(1.f+dot(prev,d)));
            axis=project(axis,d);prev=d;
            V r=twist==0?axis:rot(axis,d,twist*v);
            result.rings.push_back({k.p,r*max(.000016f,k.w),cross(d,r)*max(.000016f,k.d)});
        }
        patch(n(count,6),steps,[&](float u,float v){
            auto&ring=result.rings[min(steps,int(.5f+v*steps))];float a=tau*u;
            float k=1+rib*(.58f*sinf(3*a+2.71f*v)+.31f*cosf(6*a-3*v)+.32f*cosf(7*a+v));
            return ring.at(a,k);
        },m,facet,true,false,.025f);
        return result;
    }
};
struct Maker {
    const stage::Cue&c;
    Pose p;
    const Measure&m;
    Bench face,limb,feet,hand;
    int who;
    float k;
    M skin,cap,knit,cream;
    explicit Maker(const stage::Cue&c):Maker(c,play(c)){}
    Maker(const stage::Cue&c,const Pose&pose):c(c),p(pose),m(p.m()),who(p.who),k(m.scale()),
       skin(flesh[who]*(1-.026f*p.act.wet),p.act.wet>.38f?WETSKIN:SKIN),
       cap(rubber[who],VARNISH),knit(stripe[who],WOOL),cream(milk,WOOL){
        using namespace stage;
        face.quality=limb.quality=feet.quality=hand.quality=2;
        switch(c.shot){
          case LIDO:face.quality=limb.quality=feet.quality=hand.quality=0;break;
          case SWAN:case PIKE:face.quality=1;limb.quality=2;hand.quality=feet.quality=1;break;
          case DEEP:face.quality=limb.quality=2;feet.quality=hand.quality=1;break;
          case ROSSO:case ORO:case AZZURRO:face.quality=3;limb.quality=2;feet.quality=0;break;
          case CLIMB:face.quality=3;hand.quality=3;break;
          case WALK:case REVERSE:case COUNT:face.quality=2;break;
          case TOES:face.quality=1;feet.quality=4;break;
          case SALT:case WITHDRAW:case MILO:case GIGGLES:
            face.quality=4;limb.quality=3;hand.quality=(c.shot==SALT||c.shot==WITHDRAW)?4:1;feet.quality=0;break;
          case FINGERS:hand.quality=4;limb.quality=3;feet.quality=face.quality=0;break;
          case EXCHANGE:case AIR:case MATCH:case SENTINELS:case TUCK:face.quality=3;feet.quality=1;break;
          case COSTUME:case COURAGE:case FAMILY:case FOAM:face.quality=2;feet.quality=hand.quality=1;break;
          case TANDEM:case TWO:face.quality=hand.quality=feet.quality=1;break;
          case COMPANY:case KNOCK:feet.quality=4;limb.quality=3;face.quality=hand.quality=0;break;
          case HEELS:feet.quality=4;limb.quality=3;face.quality=hand.quality=0;break;
          case PLAN:face.quality=limb.quality=feet.quality=hand.quality=0;break;
          case ARRIVAL:face.quality=3;hand.quality=2;break;
          default:break;
        }
    }
    void head()const;
    void eye(int i)const;
    void ear(int i)const;
    void capAndHair()const;
    void torso()const;
    void arm(int i)const;
    void palm(int i)const;
    void digits(int i)const;
    void leg(int i)const;
    void foot(int i,bool whole=false)const;
    void draw()const;
};
} // namespace milo
