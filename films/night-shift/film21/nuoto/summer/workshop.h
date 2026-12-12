#pragma once
#include "../puppet.h"
#include <array>
#include <initializer_list>
#include <string_view>

// The Lido Aurora.  Grained limewash, celluloid signs, nickel tube,
// cuffed canvas and profiled cement.  Dimensions are in full-size metres.
namespace summer {
using namespace stage;

constexpr float piS=3.141592653589793f, turnS=2*piS;
constexpr M lime{241,226,194,MATTE}, salt{243,234,207,PAINT}, foglia{202,216,185,PAINT};
constexpr M edge{252,240,210,IVORY}, china{236,229,206,LACQUER}, cement{193,175,146,MATTE};
constexpr M warm{220,182,144,MATTE}, crema{247,203,141,MATTE}, ice{165,215,208,IVORY};
constexpr M miele{235,160,50,PAINT}, aprica{233,132,78,PAINT}, corallo{205,68,47,PAINT};
constexpr M russet{163,62,42,PAINT}, cinnabar{188,55,42,LACQUER}, rose{241,153,124,PAINT};
constexpr M riviera{82,164,160,PAINT}, verde{42,130,129,LACQUER}, bottle{35,87,83,PAINT};
constexpr M ottanio{37,102,116,PAINT}, navy{27,65,87,PAINT}, blue{42,91,135,PAINT};
constexpr M nickel{166,187,184,BRASS}, shine{206,209,191,BRASS}, steel{86,115,120,BRASS};
constexpr M brass{195,139,64,BRASS}, aged{120,89,60,BRASS}, oak{164,99,62,WOOD};
constexpr M walnut{111,69,51,VARNISH}, ink{41,57,62,MATTE}, sand{232,209,170,MATTE};
constexpr M fr{244,231,192,LINEN}, fragola{218,74,56,LINEN}, limone{244,181,61,LINEN};
constexpr M skyCloth{75,161,176,LINEN}, salvia{99,141,105,PAINT};
constexpr M ocra{222,152,67,MATTE}, mattone{180,86,54,MATTE};
inline float range(float x,float f=0,float t=1){return std::clamp(x,f,t);}
inline float ease(float a){a=range(a);return a*a*(3-2*a);}
inline float along(float x,float y,float v){return x+(y-x)*v;}
inline float sqrS(float q){return q*q;}
inline M glaze(M a,M b,float s){return M(mix(a.rgb,b.rgb,range(s)),a.kind);}
inline V horizontal(float a){return {cosf(a),0,sinf(a)};}
inline V curve(V a,V b,V c,V d,float u){
    float s=1-u;return a*(s*s*s)+b*(3*s*s*u)+c*(3*s*u*u)+d*(u*u*u);
}
inline uint32_t avalanche(uint32_t v){
    v^=v>>16;v*=0x7feb352dU;v^=v>>15;v*=0x846ca68bU;return v^(v>>16);
}
inline float grainS(int i,int j=0,int k=0){
    return (avalanche(73991U+uint32_t(i)*0x9e3779b9U+uint32_t(j)*2971215073U+uint32_t(k)*49979687U)>>8)*0x1p-24f;
}
struct Tin {
    uint32_t seed;
    explicit Tin(int s):seed(uint32_t(s)){}
    float r(float a=0,float b=1){seed+=0x9e3779b9U;return along(a,b,(avalanche(seed)>>8)*0x1p-24f);}
};
inline void pan(V c,float width,float height,float depth,M m){
    box(c,X*(width*.5f),Y*(height*.5f),Z*(depth*.5f),m);
}
inline void banded(V p,V q,float r,float u,M m,int n=8){rod(p,q,r,u,m,n,false);}
inline void strip(V p,V q,V d,M m){quad(p-d,q-d,q+d,p+d,m);}
inline void disc(V p,V r,V h,M m,int n=24,float a=0,float b=turnS){
    V v=p+r*cosf(a)+h*sinf(a);
    for(int i=1;i<=n;++i){
        float u=along(a,b,float(i)/n);V w=p+r*cosf(u)+h*sinf(u);
        tri(p,v,w,m);v=w;
    }
}
inline void ribbon(V p,V r,V h,float a,float b,float f,M m,int n=24){
    V prev=r*cosf(a)+h*sinf(a);
    for(int i=1;i<=n;++i){
        float u=along(a,b,float(i)/n);V v=r*cosf(u)+h*sinf(u);
        quad(p+prev,p+v,p+v*f,p+prev*f,m);prev=v;
    }
}
template<class F>
inline void stringer(int pieces,float r,F point,M m){
    V f=point(0.f);
    for(int i=1;i<=pieces;++i){V g=point(float(i)/pieces);line(f,g,r,m);f=g;}
}
// Longitudinally continuous polished pipe, including the milled bends.
// The normal frame is carried by a minimum-rotation transport, so the
// highlight runs straight through a change of plane in the tube.
template<class Point, class Tangent>
inline void sweep(int n,int sides,float r,Point p,Tangent tangent,V v,M m){
    V last=p(0),d=unit(tangent(0));v=unit(v-d*dot(v,d));V w=cross(d,v);
    for(int k=1;k<=n;k++){
        float t=float(k)/n;V next=p(t),D=unit(tangent(t));
        V a=v-(D+d)*(dot(v,D)/std::max(.0001f,1+dot(d,D)));
        a=unit(a);V b=cross(D,a);V old=v,then=a;
        for(int j=1;j<=sides;++j){
            float f=turnS*j/sides;
            V s=v*cosf(f)+w*sinf(f),e=a*cosf(f)+b*sinf(f);
            smooth(last+old*r,next+then*r,next+e*r,old,then,e,m);
            smooth(last+old*r,next+e*r,last+s*r,old,e,s,m);
            old=s;then=e;
        }
        v=a;w=b;last=next;d=D;
    }
}
inline void bend(V c,V first,V last,float r,M m,int n=8,int ns=10){
    sweep(n,ns,r,[&](float t){return c+first*cosf(.5f*piS*t)+last*sinf(.5f*piS*t);},
       [&](float t){return last*cosf(.5f*piS*t)-first*sinf(.5f*piS*t);},unit(cross(first,last)),m);
}
template<class F>
inline void pipe(int count,int sides,float r,F f,V v,M m){
    sweep(count,sides,r,f,[&](float t){return f(range(t+.0005f))-f(range(t-.0005f));},v,m);
}
inline void lathe(V c,V axis,V guide,M m,std::initializer_list<V> pattern,int n=14){
    V side=cross(axis,guide);
    auto a=pattern.begin();
    for(auto b=a+1;b<pattern.end();++a,++b){
        V f=guide;float inv=1.f/std::max(.00002f,sqrtf(sqrS(b->x-a->x)+sqrS(b->y-a->y)));
        auto norm=[&](V s){return (s*(b->y-a->y)-axis*(b->x-a->x))*inv;};
        for(int i=1;i<=n;i++){
            float k=turnS*i/n;V g=guide*cosf(k)+side*sinf(k);
            V p=c+axis*a->y+f*a->x,q=c+axis*a->y+g*a->x;
            V u=c+axis*b->y+g*b->x,v=c+axis*b->y+f*b->x;
            V na=norm(f),nb=norm(g);
            if(a->x>0)smooth(p,q,u,na,nb,nb,m);
            if(b->x>0)smooth(u,v,p,nb,na,na,m);
            f=g;
        }
    }
}
// Local shop front. +r is the viewer's right. +f points into daylight.
struct Front {
    V o,r,f;
    Front(V centre,V right=X):o(centre),r(right),f(cross(Y,right)){}
    V at(float x=0,float y=0,float d=0)const{return o+r*x+Y*y+f*d;}
    Front shift(float x,float y,float z)const{return Front(at(x,y,z),r);}
    void block(float x,float y,float z,float w,float h,float d,M m)const{
        box(at(x,y,z),r*(w*.5f),Y*(h*.5f),f*(d*.5f),m);
    }
    void pane(float x,float y,float z,float w,float h,M m)const{
        rect(at(x,y,z),r*(w*.5f),Y*(h*.5f),m);
    }
    void joint(float x,float y,float x2,float y2,float z,float w,M m)const{
        V a=at(x,y,z),b=at(x2,y2,z);strip(a,b,unit(cross(b-a,f))*(w*.5f),m);
    }
    void lip(float x,float y,float z,float w,float h,M m,int n=20)const{
        disc(at(x,y,z),r*(w*.5f),Y*(h*.5f),m,n);
    }
};
// Rounded horizontal ledge. Four independent corners are joined by
// straight wall panels so that long limestone sills keep their flat faces.
inline void sill(V p,V right,V front,float width,float depth,float h,float radius,M m,int n=4){
    float w=width*.5f,d=depth*.5f;V Yh=Y*(h*.5f);
    float a=std::min({w,d,radius});
    auto pt=[&](int side,int i){
        float t=piS*.5f*(side+float(i)/n);
        return p+right*((side==0||side==3?w-a:a-w)+a*cosf(t))
                +front*((side<2?d-a:a-d)+a*sinf(t));
    };
    V last=pt(3,n);
    for(int s=0;s<4;s++)for(int i=0;i<=n;i++){
        V q=pt(s,i);
        quad(last-Yh,q-Yh,q+Yh,last+Yh,m);
        tri(p+Yh,last+Yh,q+Yh,m);tri(p-Yh,q-Yh,last-Yh,m);
        last=q;
    }
}
struct Workshop {
    const Cue& c;
    float xx,yy,t;
    explicit Workshop(const Cue& cue):c(cue),xx(c.w*.5f/std::max(1.f,c.focal)),yy(c.h*.5f/std::max(1.f,c.focal)),t(c.t){}
    // Keep a generous band for moving shutters and their shadows.
    bool sees(V pt,float radius,float pad=.09f)const{
        V v=pt-c.eye;float z=dot(c.forward,v);if(z+radius<.01f)return false;
        float w=xx*(1+pad),h=yy*(1+pad);
        return std::abs(dot(c.right,v))<=z*w+radius*sqrtf(1+w*w)
            && std::abs(dot(c.up,v))<=z*h+radius*sqrtf(1+h*h);
    }
    bool casting(V pt,float radius,float reach=0)const{
        if(sees(pt,radius))return true;
        float y=std::max(0.f,pt.y+radius-.15f);
        V ray=V{.654f,-1,.462f}*(reach>0?std::min(reach,y):y);
        V v=pt-c.eye,b=v+ray;
        float z=dot(c.forward,v),Zb=dot(c.forward,b);
        if(std::max(z,Zb)+radius<.01f)return false;
        auto planes=[&](V axis,float gap){
            float d=dot(axis,v),e=dot(axis,b),margin=radius*sqrtf(1+gap*gap);
            return std::min(d-z*gap,e-Zb*gap)<margin&&std::min(-d-z*gap,-e-Zb*gap)<margin;
        };
        return planes(c.right,1.12f*xx)&&planes(c.up,1.12f*yy);
    }
    float px(V v)const{
        return c.focal*2076.f/std::max(1,c.w)/std::max(1.f,dot(c.forward,v-c.eye));
    }
    void tower()const;
    void stairs()const;
    void tiles()const;
    void bath()const;
    void gallery()const;
    void boardwalk()const;
    void lemonade()const;
    void gardens()const;
    void porto()const;
    void coast()const;
    void drawSet()const;
};
} // namespace summer
