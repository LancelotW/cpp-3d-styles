#pragma once
#include "../pass.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>
#include <vector>

// RIGHT OF WAY. Coachwork, running gear, optics and wet surface finishing.
// All local dimensions in metres. +X is the right seat, +Z the nose.
namespace garage {
using std::abs;
using std::max;
using std::min;
using std::sqrt;
using std::sin;
using std::cos;
constexpr V ox(1,0,0),oy(0,1,0),oz(0,0,1);
inline float ler(float a,float b,float t){return a+(b-a)*t;}
inline float sm(float lo,float hi,float x){float t=sat((x-lo)/(hi-lo));return t*t*(3-2*t);}
inline float range(float t,float a,float b,float soft){return sm(a-soft,a+soft,t)*sm(b+soft,b-soft,t);}
inline float bell(float a){a*=a;return 1.f/((1+a)*(1+a));}
inline float eighth(float x){x*=x; x*=x; return x*x;}
inline float sign1(float a){return a<0?-1.f:1.f;}
inline float powS(float a,float b){return sign1(a)*std::pow(abs(a),b);}
inline float frac(float x){return x-std::floor(x);}
inline V Rx(V p,float a){float c=cos(a),b=sin(a);return {p.x,c*p.y-b*p.z,c*p.z+b*p.y};}
inline V Ry(V p,float a){float c=cos(a),b=sin(a);return {p.x*c+p.z*b,p.y,-p.x*b+p.z*c};}
inline V Rz(V p,float a){float c=cos(a),b=sin(a);return {p.x*c-p.y*b,p.x*b+p.y*c,p.z};}
inline V safe(V a,V fallback=oy){float d=dot(a,a);return d>1e-19f?a*(1.f/sqrt(d)):fallback;}
inline V bodyDirection(const Car& c,V v){return Rz(Rx(v,-c.pitch),c.roll);}
inline V bodyLocal(const Car& c,V v){return Rx(Rz(v,-c.roll),c.pitch);}
enum Finishing {
    DEFAULT, BODY, TRIM, BLACKGLASS, WINDSCREEN, REARGLASS, SIDEGLASS, RIM, DISK, CARCASS, TREAD,
    WHITE_TAIL, RED_TAIL, FACE, PARK, PLATE, BADGE, PIPE, OUTLET, DRL, HOT, GRILL, STRUT, DASH, DEFROST, ROTOR
};
inline Mat mat(V v,float a,float b,float c,int kind,int tag=DEFAULT,V e=V()){
    Mat m(v,a,b,c,e,kind); m.tag=tag;return m;
}
inline Mat mat(int k,float a=.4f,float b=0,float c=.0f,int kind=K_STD,int tag=DEFAULT,V e=V()){
    return mat(rgb(k),a,b,c,kind,tag,e);
}
inline Mat glowMat(int k,V e,int tag=DEFAULT,int kind=K_LAMP){return mat(k,.15f,.08f,.84f,kind,tag,e);}
inline const Mat voided=mat(0x050608,.96f);
inline const Mat liner=mat(0x141516,.8f,0,.09f,K_RUBBER,TRIM);
inline const Mat seam=mat(0x07080a,.5f,0,.04f,K_RUBBER);
inline const Mat black=mat(0x151719,.29f,.14f,.62f,K_PAINT,TRIM);
inline const Mat dark=mat(0x242629,.42f,.58f,.27f,K_CHROME,TRIM);
inline const Mat silver=mat(0xcac8bd,.21f,.84f,.32f,K_CHROME,BADGE);
inline const Mat bright=mat(0xe6e1d6,.104f,.96f,.46f,K_CHROME,BADGE);
inline const Mat trim=mat(0x2a2929,.58f,0,.1f,K_RUBBER,TRIM);
inline const Mat glass=mat(0x11181c,.124f,.12f,.94f,K_GLASS,BLACKGLASS);
inline const Mat grille=mat(0x1d1d1b,.47f,.39f,.18f,K_STD,GRILL);

// Nonuniform Hermite stations. Zero tangents at peaks keep muscle lines clear of wheels.
struct Rib{float x,y;};
inline float rail(float x,std::initializer_list<Rib> k){
    auto p=k.begin(),e=k.end();if(x<=p->x)return p->y;
    while(p+1<e && x>(p+1)->x)p++;
    if(p+1>=e)return p->y;
    auto tangent=[&](const Rib* b){
        if(b==k.begin())return (b[1].y-b[0].y)/(b[1].x-b[0].x);
        if(b+1==e)return (b[0].y-b[-1].y)/(b[0].x-b[-1].x);
        float u=(b[0].y-b[-1].y)/(b[0].x-b[-1].x),v=(b[1].y-b[0].y)/(b[1].x-b[0].x);
        return u*v>0?2*u*v/(u+v):0.f;
    };
    float d=p[1].x-p[0].x,t=(x-p[0].x)/d;
    return ler(p[0].y,p[1].y,t*t*(3-2*t))+d*t*(1-t)*((1-t)*tangent(p)-t*tangent(p+1));
}

struct Coach {
    Scene& s; const Car& c;
    bool red,near,hero,far,remote,wheels=false;
    float nose,tail,axle,ride,tyre,arch,beam,px;
    V ro,rx,ry,rz,eye;
    Mat paint,lower,roof,wing;
    explicit Coach(Scene& s,const Car& c):s(s),c(c),red(c.red){
        nose=red?2.18f:2.15f; tail=red?-2.149f:-2.122f;
        axle=red?1.22f:1.20f;ride=red?.315f:.305f;tyre=ride+.011f;
        arch=red?.360f:.351f;beam=red?.758f:.747f;
        ro=c.p;rx=c.dir(bodyDirection(c,ox));ry=c.dir(bodyDirection(c,oy));rz=c.dir(bodyDirection(c,oz));
        eye=c.local(s.cam.p);float dist=len(eye-V(0,.55f,0));
        px=1.75f*s.cam.focal/max(.25f,dist);
        near=px>405; hero=px>890; far=px<156;remote=px<62;
        paint=red?mat(0xd51317,.191f,.18f,.94f,K_PAINT,BODY):mat(0xe3e2d4,.196f,.135f,.92f,K_PAINT,BODY);
        lower=red?mat(0x9b1015,.285f,.21f,.73f,K_PAINT,BODY):mat(0xbab9ac,.29f,.17f,.75f,K_PAINT,BODY);
        roof=paint;wing=red?paint:mat(0x222427,.238f,.26f,.76f,K_PAINT,TRIM);
    }
    V world(V p)const{return wheels?c.point(p):ro+rx*p.x+ry*p.y+rz*p.z;}
    V dir(V v)const{return wheels?c.dir(v):rx*v.x+ry*v.y+rz*v.z;}
    int steps(int k,int lo=1)const{return max(lo,int(k*(remote?.20f:far?.40f:near?1.f:.68f)+.5f));}
    void poly(V a,V b,V d,V e,Mat m){s.quad(world(a),world(b),world(d),world(e),m);}
    void tri(V a,V b,V d,Mat m){s.tri(world(a),world(b),world(d),m);}
    void block(V center,V x,V y,V z,Mat m){s.box(world(center),dir(x),dir(y),dir(z),m);}
    void box(V p,V h,Mat m){block(p,ox*h.x,oy*h.y,oz*h.z,m);}
    void rod(V a,V b,float r,Mat m,int sides=6){s.line(world(a),world(b),r,m,sides);}
    template<class F>void stroke(int n,F f,float r,Mat m,int sides=4){
        V a=f(0.f);
        for(int i=1;i<=n;i++){V b=f(i/(float)n);rod(a,b,r,m,sides);a=b;}
    }
    struct PN{V p,n;};
    std::vector<PN> gridBuffer;
    template<class F>void grid(int nx,int ny,F func,Mat m){
        int stride=nx+1;gridBuffer.resize((ny+1)*stride);
        auto g=gridBuffer.data();
        for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++)g[i+stride*j].p=func(i/(float)nx,j/(float)ny);
        auto delta=[&](PN* k,int i,int n,int d){
            if(i && i<n)return k[d].p-k[-d].p;
            if(n==1)return i?k[0].p-k[-d].p:k[d].p-k[0].p;
            return i?(k[0].p-k[-d].p)*4.f-(k[0].p-k[-2*d].p):(k[d].p-k[0].p)*4.f-(k[2*d].p-k[0].p);
        };
        for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
            PN* p=g+i+j*stride;
            p->n=dir(safe(cross(delta(p,i,nx,1),delta(p,j,ny,stride)),V()));
        }
        for(int i=0;i<(ny+1)*stride;i++)g[i].p=world(g[i].p);
        for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
            PN &a=g[i+j*stride], &b=g[i+j*stride+1],&d=g[i+(j+1)*stride+1],&e=g[i+(j+1)*stride];
            V q=a.n+b.n+d.n+e.n;
            if(dot(a.n,a.n)<.01f)a.n=safe(q);
            if(dot(b.n,b.n)<.01f)b.n=safe(q);
            if(dot(d.n,d.n)<.01f)d.n=safe(q);
            if(dot(e.n,e.n)<.01f)e.n=safe(q);
            s.quad(a.p,b.p,d.p,e.p,a.n,b.n,d.n,e.n,m);
        }
    }
    template<class F>void curved(int n,F fn,Mat m) {
        grid(n,1,[&](float u,float v){return fn(u,v);},m);
    }
    template<class F>void oval(int n,int bands,F fn,Mat m){
        grid(n,bands,[&](float u,float v){return fn(u*TAU,v);},m);
    }
    void spindle(V p,V ax,V ay,V az,float rad,float w,Mat m,int n){
        oval(n,1,[&](float a,float t){return p+ax*(rad*cos(a))+ay*(rad*sin(a))+az*(w*t);},m);
        for(int i=0;i<n;i++){float a=TAU*i/n,b=TAU*(i+1)/n;
            tri(p+az*w,p+az*w+ax*(rad*cos(a))+ay*(rad*sin(a)),p+az*w+ax*(rad*cos(b))+ay*(rad*sin(b)),m);}
    }
    void lens(V p,V xr,V yr,V zr,Mat m,int count=10){
        int n=steps(count,6);
        oval(n,max(4,n/2),[&](float a,float v){float t=PI*(v-.5f);
            return p+xr*(cos(t)*cos(a))+yr*(cos(t)*sin(a))+zr*sin(t);},m);
    }

    // Body shell and the tangent of its two wheel arches.
    float width(float z)const{
        return red?rail(z,{{tail,.812f},{-2.014f,.866f},{-1.70f,.893f},{-1.23f,.903f},{-.73f,.878f},{.08f,.852f},{.64f,.870f},{1.23f,.897f},{1.62f,.879f},{1.944f,.847f},{nose,.761f}}):
            rail(z,{{tail,.831f},{-1.96f,.867f},{-1.23f,.887f},{-.81f,.872f},{.0f,.851f},{.65f,.861f},{1.20f,.883f},{1.65f,.865f},{2.f,.843f},{nose,.796f}});
    }
    float deck(float z)const{
        return red?rail(z,{{tail,.783f},{-1.91f,.807f},{-1.52f,.816f},{-.91f,.810f},{.13f,.772f},{.79f,.722f},{1.165f,.670f},{1.67f,.595f},{2.022f,.533f},{nose,.503f}}):
            rail(z,{{tail,.778f},{-1.946f,.790f},{-1.477f,.80f},{-.8f,.791f},{.05f,.771f},{.955f,.724f},{1.26f,.683f},{1.706f,.611f},{2.064f,.545f},{nose,.514f}});
    }
    float shoulder(float z)const{
        return red?rail(z,{{tail,.765f},{-1.974f,.806f},{-1.32f,.848f},{-.86f,.829f},{-.12f,.781f},{.53f,.752f},{.852f,.782f},{1.22f,.800f},{1.43f,.771f},{1.72f,.673f},{nose,.503f}}):
            rail(z,{{tail,.766f},{-1.985f,.799f},{-1.334f,.819f},{-.71f,.800f},{.38f,.765f},{.894f,.750f},{1.20f,.761f},{1.44f,.739f},{1.67f,.668f},{nose,.513f}});
    }
    float join(float z)const{return shoulder(z)-(red?.078f:.046f);}
    float base(float z)const{return (red?.144f:.153f)+.044f*sm(-1.38f,tail,z)-.019f*sm(1.57f,nose,z);}
    float flankW(float z,float y)const{
        float x=width(z);
        float t=sat((join(z)-y)/(join(z)-base(z)));
        float amid=sm(-1.25f,-.735f,z)*sm(1.08f,.525f,z);
        float flare=sm(arch+.162f,arch-.008f,abs(abs(z)-axle));
        float a=red?.037f:.028f,b=red?.032f:.042f;
        float draw=a*t*t+b*sm(.21f,.85f,t)+amid*(red?.034f:.022f)*sq(sin(PI*t))-.016f*sm(.72f,.99f,t);
        return x-draw*(1-.59f*flare)+.009f*sq(sin(PI*t))*flare;
    }
    V bend(V p)const{
        // The side and the end cap share a rounded corner in plan. The two
        // square-to-disc branches have matching tangents where they join.
        bool fr=p.z>0;
        float z=p.z, m=fr?nose:-tail,d=abs(p.z);
        if(d<1.58f)return p;
        float x=abs(p.x),u=x/.841f;
        float t=sm(1.586f,m,d);
        float k=red?(fr?.302f:.264f):(fr?.169f:.146f);
        if(d>m-k && x>.616f){
            float w=flankW(z,p.y);
            float l=min(w-.051f,red?(fr?.632f:.684f):(fr?.684f:.716f));
            float a=sat((x-l)/(w-l)),b=sat((d-m+k)/k);
            p.x-=sign1(p.x)*(w-l)*a*(1-sqrt(max(0.f,1-.5f*b*b)));
            p.z-=(fr?1:-1)*k*b*(1-sqrt(max(0.f,1-.5f*a*a)));
        }
        if(fr){
            float lip=(red?.068f:.041f)*sm(.42f,.536f,p.y);
            float bumper=.046f*sm(.222f,.094f,p.y);
            p.z-=t*((red?.137f:.077f)*u*u+lip+bumper+.016f*eighth(u));
        }else{
            float recess=(red?.049f:.038f)*sm(.300f,.211f,x)*sm(.283f,.316f,p.y)*sm(.516f,.486f,p.y);
            float crown=(red?.026f:.018f)*sm(.654f,.81f,p.y);
            float lower=(red?.045f:.039f)*sm(.343f,.153f,p.y);
            float bulge=(red?.028f:.026f)*sm(.489f,.445f,p.y)*sm(.264f,.344f,p.y);
            p.z+=t*((red?.048f:.025f)*u*u+.018f*eighth(u)+crown+lower-bulge+recess);
        }
        return p;
    }
    float topH(float z,float q)const{
        q=abs(q);
        float d=deck(z),h=shoulder(z);
        float e=red?.794f:.846f;
        float v=sat(q/e);
        float y=ler(d,h,sm(.04f,.99f,v));
        float hood=sm(.53f,.98f,z)*sm(2.187f,1.731f,z);
        y+=hood*((red?.017f:.006f)*bell(q/.40f)-(red?.036f:.017f)*bell((q-(red?.493f:.527f))/.203f))*sm(e,e-.101f,q);
        if(q>e){float f=(q-e)/(1-e);y=ler(h,join(z),1-sqrt(max(0.f,1-f*f)));}
        return y;
    }
    V top(float z,float q,float rise=0)const{return bend({width(z)*q,topH(z,q)+rise,z});}
    V cover(float x,float z,float rise=0)const{return top(z,x/width(z),rise);}
    V flank(int h,float z,float y,float out=0)const{return bend({h*flankW(z,y),y,z})+ox*(h*out);}
    V end(bool front,float x,float y,float out=0)const{return bend({x,y,front?nose:tail})+oz*(front?out:-out);}
    // q=0 on the center line, q=1 on the plan fillet, q=1.5 at the wheel well.
    V wrapping(bool front,int h,float q,float y,float lip)const{
        float z=front?nose:tail;
        V p=q<1?end(front,h*q*flankW(z,y),y):
            flank(h,ler(z,(front?1:-1)*(axle+arch+.007f),(q-1)*2),y);
        V outward=norm(V(h*sm(front?.66f:.77f,1.19f,q),0,(front?1:-1)*sm(1.31f,.77f,q)));
        return p+outward*lip;
    }
    void shell();
    void daylight();
    void accessories();
    void wheelsAt(int h,bool fore);
    void nosework();
    void reargroup();
    void wingwork();
    void numberplate(bool front);
    void pipes();
    void marker(int h);
    void head(int h);
    void emblem(V p,V x,V y,V normal,float w);
    void finish();
};

inline void Coach::shell(){
    // Uniform longitudinal rulings, cosine-spaced transverse rulings at the rolled shoulders.
    int ng=steps(15,6),na=steps(42,14),nb=steps(29,5),nt=2*ng+2*na+nb;
    auto stationZ=[&](int i){
        if(i<=ng)return ler(tail,-axle-arch,float(i)/ng);i-=ng;
        if(i<=na)return -axle+arch*sin(PI*(float(i)/na-.5f));i-=na;
        if(i<=nb)return ler(-axle+arch,axle-arch,float(i)/nb);i-=nb;
        if(i<=na)return axle+arch*sin(PI*(float(i)/na-.5f));i-=na;
        return ler(axle+arch,nose,float(i)/ng);
    };
    grid(nt,steps(48,14),[&](float u,float v){
        return top(stationZ(int(u*nt+.5f)),sin(PI*(v-.5f)));
    },paint);
    for(int h:{-1,1}){
        auto station=[&](float a,float b,int n){
            grid(steps(n,5),steps(12,4),[&](float t,float v){
                float z=ler(a,b,t); return flank(h,z,ler(base(z),join(z),v));
            },paint);
        };
        station(tail,-axle-arch,15);station(-axle+arch,axle-arch,29);station(axle+arch,nose,15);
        for(int k:{-1,1}){

            auto wheelEdge=[&](float u,float t){
                float a=PI*(u-.5f),z=k*axle+arch*sin(a),y=ride+arch*cos(a);
                return flank(h,z,ler(y,join(z),t));
            };
            grid(na,steps(9,3),wheelEdge,paint);
            auto archpoint=[&](float u,float dz,float out){
                float a=PI*(u-.5f),z=k*axle+(arch+dz)*sin(a),y=ride+(arch+dz)*cos(a);
                return flank(h,z,y,out);
            };
            curved(na,[&](float u,float t){
                return archpoint(u,t*.018f,.0035f+.002f*(1-t));},paint);
            curved(na,[&](float u,float t){return archpoint(u,.018f*t-.004f,.005f-.0028f*t);},paint);
            // A rolled flange returns under the outer lip. Inside it the tub rises
            // behind the quarter panel, leaving room for the loaded tyre at dive.
            curved(na,[&](float u,float t){return archpoint(u,-.003f*t,.005f-.014f*t);},lower);
            auto well=[&](float u,float t){
                float a=PI*(u-.5f);
                V p=archpoint(u,-.003f,-.009f);
                float lift=.040f*t*(.30f+.70f*sat(1.45f*cos(a)));
                return p+V(-h*.040f*t,lift*cos(a),lift*sin(a));
            };
            curved(na,well,liner);
            auto ceiling=[&](float u,float t){
                V a=well(u,1);a.x=ler(a.x,h*.513f,t);return a;
            };
            curved(na,ceiling,liner);
            for(int j:{-1,1}){
                float z=k*axle+j*arch;
                float u0=j>0?1.f:0.f;
                V rim[4]={wheelEdge(u0,0),well(u0,0),well(u0,1),ceiling(u0,1)};
                grid(steps(5,2),3,[&](float u,float t){
                    int i=int(t*3+.5f); V p=rim[i];
                    p.y=ler(base(z),ride,u);
                    if(i<3)p.x+=flank(h,z,p.y).x-rim[0].x;
                    return p;
                },liner);
                if(!far)stroke(3,[&](float f){return flank(h,z,ler(base(z),ride,f),.003f);},.004f,lower);
            }
            for(int j=0;j<na;j++)
                tri({h*.513f,.159f,k*axle},ceiling(j/float(na),1),ceiling((j+1)/float(na),1),voided);
        }
        // Returned skirts and their dark longitudinal pinch welds.
        float a=-axle+arch,b=axle-arch;
        auto skirt=[&](float t,float v){
            float z=ler(a,b,t),y=ler(.117f,.224f,v)+.013f*t;
            float ends=sm(.269f,0,t)+sm(.765f,1.f,t);
            return flank(h,z,y,.007f+.016f*sin(PI*sqrt(v))+.017f*sm(.3f,.0f,v)+.012f*ends*(1-v));
        };
        grid(steps(23,5),steps(7,3),skirt,lower);
        curved(steps(24,5),[&](float u,float v){
            return mix(skirt(u,0),flank(h,ler(a,b,u),.149f,-.099f),v);
        },liner);
        curved(steps(24,5),[&](float u,float v){
            return mix(skirt(u,1),flank(h,ler(a,b,u),.239f+.014f*u,-.006f),v);
        },paint);
        if(!far){
            for(int k:{0,1})curved(7,[&](float v,float u){
                V p=skirt(k,v);p.x-=h*u*.123f;return p;
            },liner);
            stroke(19,[&](float u){return skirt(u,.96f);},.0027f,seam);
        }
        for(auto [za,zb]:{std::pair<float,float>{tail,-axle-arch},{-axle+arch,axle-arch},{axle+arch,nose}}){
            curved(steps(10,4),[&](float u,float t){
                float z=ler(za,zb,u);V a=flank(h,z,base(z));
                return mix(a,{h*.428f,.158f,a.z},t);
            },liner);
        }
    }
    // Full closures following the shoulder and the returning bumper.
    for(int fr:{0,1}){
        float z=fr?nose:tail,w=width(z);
        grid(steps(48,16),steps(fr?24:32,10),[&](float u,float v){
            float y=ler(base(z),join(z),v);
            return bend({sin(PI*(u-.5f))*flankW(z,y),y,z});
        },paint);
        grid(steps(48,16),3,[&](float u,float v){
            float q=sin(PI*(u-.5f));return bend({q*w,ler(join(z),topH(z,q),v),z});
        },paint);
    }
    box({0,.207f,.0f},{.589f,.069f,1.921f},voided);
    if(far)return;
    for(int k:{-1,1}) {
        box({0,.213f,k*axle},{.587f,.052f,.165f},liner);
        for(int h:{-1,1}){
            V hub={h*beam,ride,k*axle};
            for(int j:{-1,1}){
                rod({h*.36f,.183f,k*axle+j*.156f},hub-oy*.085f,.023f,dark);
                rod({h*.42f,.28f,k*axle+j*.192f},hub-oy*.017f,.014f,liner);
            }
            rod(hub-ox*(h*.11f),{h*.555f,.648f,k*axle+.07f},.035f,trim);
            rod(hub,{h*.20f,.304f,k*axle},.032f,dark);
        }
    }
    for(int h:{-1,1})rod({h*.52f,.135f,-1.72f},{h*.52f,.135f,1.73f},.012f,dark);
}

inline void Coach::daylight(){
    // Three pieces of bent glass close against the same cant rail. The sill never
    // floats above the deck even where the shoulder swells over a loaded wheel.
    float hFront=red?-.102f:.185f,hRear=red?-.829f:-.684f;
    float cowl=red?.785f:1.064f,back=red?-1.808f:-1.513f;
    float rw=red?.518f:.561f,fw=red?.561f:.593f;
    auto cap=[&](float t,float q){
        float b=q*q,a=1-b;
        float x=q*ler(rw,fw,t)*(1+.037f*sin(PI*t));
        float z=ler(hRear+.084f*b,hFront-.080f*b,t);
        float y=(red?1.185f:1.215f)+(red?.047f:.019f)*sin(PI*t)+.009f*t
                -(red?.051f:.031f)*b-.014f*b*b+.006f*a;
        return V(x,y,z);
    };
    auto screen=[&](bool fr,float t,float q){
        float b=q*q;
        V start=cap(fr?1:0,q);
        float x=(fr?(red?.764f:.778f):(red?.659f:.614f))*q;
        float z=fr?cowl-(red?.187f:.152f)*b:back+(red?.237f:.146f)*b;
        V end=cover(x,z,.0015f);
        end.y=fr?((red?.749f:.726f)+(red?.032f:.029f)*b):((red?.825f:.813f)+(red?.023f:.014f)*b);
        V p=mix(start,end,t);
        float f=4*t*(1-t);
        p.y+=f*(fr?(red?.056f:.018f):(red?.052f:.011f))*(1-.28f*b);
        p.x+=q*f*(red?.009f:.003f);
        p.z+=f*(fr?.023f:-.019f);
        return p;
    };
    Mat frontGlass=mat(0x1c2527,.116f,.12f,.985f,K_GLASS,WINDSCREEN);
    Mat backGlass=frontGlass;backGlass.tag=REARGLASS;
    Mat sideGlass=frontGlass;sideGlass.tag=SIDEGLASS;
    grid(steps(17,5),steps(24,9),[&](float u,float v){return cap(u,2*v-1);},roof);
    for(bool fr:{false,true}){
        float edge=fr?.940f:(red?.903f:.899f);
        grid(steps(38,14),steps(18,6),[&](float u,float v){return screen(fr,v,(2*u-1)*edge);},fr?frontGlass:backGlass);
        curved(steps(36,12),[&](float u,float v){
            V a=screen(fr,1,2*u-1);
            V b=cover(a.x,a.z+(fr?.032f:-.029f),-.002f);
            return mix(a,b,v);
        },fr?black:trim);
        for(int h:{-1,1}){
            grid(steps(15,4),3,[&](float u,float v){return screen(fr,u,h*ler(edge,1,v));},paint);
            if(!far){
                stroke(14,[&](float t){return screen(fr,t,h*edge);},.0115f,black);
                stroke(14,[&](float t){return screen(fr,t,h*(edge-.021f));},.0044f,seam);
            }
        }
        if(!far)for(int j:{0,1}){
            stroke(24,[&](float f){return screen(fr,j,edge*(2*f-1));},j?.014f:.009f,seam);
        }
    }
    auto boundary=[&](float t,int h){
        if(t<1)return screen(false,1-t,h);
        if(t>2)return screen(true,t-2,h);
        return cap(t-1,h);
    };
    auto side=[&](float t,float v,int h){
        V a=boundary(t,h);
        float w=sm(0,.61f,t)*sm(3,2.4f,t);
        float x=ler(abs(a.x),width(a.z)*(red?.884f:.898f),w);
        V b=cover(h*x,a.z,.001f);
        V p=mix(b,a,v);
        float slope=red?.466f:.427f;
        float nominal=x-slope*(a.y-b.y);
        float xx=x-slope*(p.y-b.y)+(abs(a.x)-nominal)*v*v*v;
        p.x=ler(p.x,h*xx,sm(.61f,1.26f,t));
        p.x+=h*(red?.011f:.007f)*sin(PI*v)*w;
        return p;
    };
    for(int h:{-1,1}){
        float post=red?1.019f:1.137f;
        auto panel=[&](float a,float b,float u,float v){
            auto adjust=[&](float z){return z+.145f*(1-v)*sm(.1f,1.f,z)*sm(2.1f,1.2f,z);};
            return side(ler(adjust(a),adjust(b),u),v,h);
        };
        float lp=red?.441f:.608f;
        auto band=[&](float a,float b,Mat m,int n){
            grid(steps(n,4),steps(10,4),[&](float u,float v){return panel(a,b,u,v);},m);};
        band(0,lp,paint,12);band(lp,post-.047f,red?sideGlass:glass,8);
        band(post-.047f,post+.034f,black,4);
        band(post+.034f,2.987f,sideGlass,40);band(2.987f,3,black,2);
        auto edge=[&](float u,float v){return side(u*3,v,h);};
        if(!far){
            stroke(45,[&](float u){return edge(u,1);},.0165f,black,5);
            stroke(45,[&](float u){return edge(u,.991f)+V(h*.003f,.010f,0);},.0085f,red?paint:trim,5);
            stroke(41,[&](float u){return edge(u,0)+ox*(h*.002f);},.0115f,black);
            stroke(12,[&](float v){return panel(lp,lp,.5f,v);},.0085f,black);
            stroke(12,[&](float v){return panel(post,post,.5f,v)+ox*(h*.004f);},.005f,trim);
            stroke(12,[&](float v){return panel(post+.034f,post+.034f,.5f,v);},.005f,seam);
            if(!red)for(int j=0;j<4;j++){
                float z=.15f+j*.164f;
                grid(7,3,[&](float u,float v){
                    V p=panel(lp+.048f+.081f*(1-z),post-.052f,u,z+.080f*v);
                    p.x+=h*(.008f+.016f*(1-v));return p;
                },black);
                curved(7,[&](float u,float v){
                    V p=panel(lp+.048f+.081f*(1-z),post-.052f,u,z+.001f);
                    p.x+=h*(.008f+.016f*v);return p;
                },trim);
            }
        }
    }
    if(!red){
        // The white car has a separate, steeply raked rear engine cover with
        // nine rain-dark anodised blades and two raised side rails.
        for(int j=0;j<9;j++){
            float a=.076f+.096f*j;
            auto louvre=[&](float u,float v,float d){
                V p=screen(false,a+.075f*v,1.775f*(u-.5f));
                p.y+=.011f+v*.032f+d;p.z-=.013f*v;return p;
            };
            grid(steps(16,4),2,[&](float u,float v){return louvre(u,v,0);},black);
            curved(steps(16,4),[&](float u,float v){return louvre(u,1,-.012f*v);},trim);
            if(!far)stroke(8,[&](float u){return louvre(u,1,.001f);},.0027f,dark);
        }
        for(int h:{-1,1})stroke(steps(10,4),[&](float t){return screen(false,t,h*.886f)+oy*.019f;},.017f,black);
    }
    if(!far){
        // Twin compound wiper linkages. Their return arcs are staggered at speed.
        float a=sin(s.time*(red?5.18f:4.84f)+(red?.6f:0));
        float rise=(.5f+.5f*a)*sm(red?87.09f:88.83f,red?86.28f:88.03f,s.time);
        for(int h:{-1,1}){
            float ang=.036f+(h==1?1.017f:1.22f)*rise;
            float x=h>0?.672f:-.177f;
            auto sweep=[&](float f){
                float v=.947f-(f+.15f)*.691f*sin(ang);
                float q=x-(f+.15f)*.711f*cos(ang);
                return screen(true,v,q)+V(0,.011f,.009f);
            };
            V foot=screen(true,.981f,x)+oy*.012f;
            lens(foot,ox*.016f,oy*.013f,oz*.016f,black,8);
            auto linkage=[&](float u){
                V a=mix(foot,sweep(.53f)+oy*.011f,u);
                a.y+=.019f*sin(PI*u);a.z+=.014f*sin(PI*u);
                return a;
            };
            stroke(7,linkage,.0062f,trim);
            rod(foot,linkage(.264f),.009f,black);
            rod(linkage(.487f),linkage(.957f),.0034f,dark);
            stroke(13,sweep,.0067f,seam);
            rod(sweep(.21f),sweep(.49f)+oy*.018f,.0055f,dark);
            rod(sweep(.49f)+oy*.018f,sweep(.83f),.0055f,dark);
        }
    }
}

// A rounded rectangle's four fillets can be reused for metal folds, rubber
// surrounds, glassware and the little injection-moulding grooves in a lens.
inline V fillet(float t,float wx,float wy,float r){
    float u=frac(t)*4; int i=min(3,int(u));float f=u-i;
    auto corner=[&](int k,float angle){
        float a=(k+angle)*PI*.5f;
        return V((k==0||k==3?1:-1)*(wx-r)+r*cos(a),(k<2?1:-1)*(wy-r)+r*sin(a),0);
    };
    return f<.75f?corner(i,f/.75f):mix(corner(i,1),corner((i+1)&3,0.f),(f-.75f)*4);
}
template<class F>inline void panel(Coach& g,F xyz,float x,float y,float r,float z,float e,Mat m,int n=32){
    int k=g.far?16:n;
    if(abs(e)>.0001f)g.grid(k,1,[&](float u,float v){
        V a=fillet(u,x,y,r);return xyz(a.x,a.y,z+e*v);},m);
    auto center=xyz(0,0,z+e);
    for(int i=0;i<k;i++){
        V a=fillet(float(i)/k,x,y,r),b=fillet(float(i+1)/k,x,y,r);
        g.tri(center,xyz(a.x,a.y,z+e),xyz(b.x,b.y,z+e),m);
    }
}
template<class F>inline void rimrect(Coach& g,F xyz,float x,float y,float r,float thick,float a,float b,Mat m,int n=32){
    g.grid(g.far?16:n,1,[&](float u,float v){
        V p=fillet(u,x-thick*v,y-thick*v,max(.0001f,r-thick*v));
        return xyz(p.x,p.y,ler(a,b,v));
    },m);
}

inline void Coach::emblem(V p,V x,V y,V normal,float w){
    auto q=[&](float u,float v,float z=.138f){return p+(x*u+y*v+normal*z)*w;};
    if(red){
        // Convex rotor-shaped red cloisonné, with a second ring of nickel.
        auto rotor=[&](float a,float scale){
            return q(scale*(.767f*sin(a)-.121f*sin(2*a)),scale*(.577f*cos(a)+.09f*cos(2*a)),.132f);
        };
        lens(p,x*(w*.936f),y*(w*.677f),normal*(w*.163f),black,16);
        for(float sc:{.663f,1.f}) stroke(24,[&](float t){return rotor(t*TAU,sc);},w*(sc>.8f?.055f:.031f),silver,5);
        lens(q(0,-.016f,.145f),x*(w*.167f),y*(w*.122f),normal*(w*.058f),mat(0x8b1317,.149f,.412f,.84f,K_PAINT),9);
    }else{
        lens(p,x*(w*1.034f),y*(w*.487f),normal*(w*.113f),dark,16);
        for(int h:{-1,1}){
            poly(q(.035f*h,-.312f),q(.191f*h,-.213f),q(.817f*h,.226f),q(.398f*h,.164f),silver);
            rod(q(.021f*h,-.340f),q(.82f*h,.233f),.037f*w,bright,6);
            rod(q(0,.039f),q(.323f*h,.279f),.044f*w,silver,5);
        }
    }
}
inline void Coach::head(int h){
    // The lens, bucket, crease and flush upper panel revolve about one spindle.
    float x=h*(red?.586f:.582f),hw=red?.1095f:.1155f,hh=red?.065f:.0685f;
    float z0=red?1.512f:1.537f,z1=red?1.953f:1.914f;
    float hw0=hw+.034f,hw1=hw+.033f;
    auto skin=[&](float u,float v){
        return cover(x+u*ler(hw0,hw1,v),ler(z0,z1,v),.0055f);
    };
    V hinge=skin(0,0),shut=skin(0,1),a=shut-hinge;
    float full=std::asin(((red?.674f:.681f)+hh+.023f-hinge.y)/len(a))-std::atan2(a.y,a.z);
    float p=sat(c.pop);
    auto open=[&](V q){return hinge+Rx(q-hinge,-full*p);};
    auto rot=[&](V q){return hinge+Rx(q-hinge,full*(1-p));};
    V east=hinge+Rx(a,-full);
    V P={x,east.y-hh-.023f,east.z+.006f};
    auto lamp=[&](float dx,float dy,float dz){
        float r=dx/hw1;
        return rot(P+V(dx,dy-.004f*r*r,dz-.045f*dy-h*(red?.187f:.102f)*dx));
    };
    grid(steps(11,5),steps(9,4),[&](float u,float v){return open(skin(2*u-1,v));},paint);
    if(!far){
        for(int q:{-1,1}){
            stroke(10,[&](float u){return open(skin(q,u));},.0038f,lower);
            stroke(10,[&](float u){return skin(q,u)-oy*.002f;},.0048f,seam);
        }
        for(int j=0;j<2;j++)stroke(10,[&](float u){return skin(2*u-1,j)-oy*.002f;},.0046f,seam);
    }
    if(p<.018f)return;
    grid(steps(11,5),1,[&](float u,float v){return mix(open(skin(2*u-1,1)),lamp((2*u-1)*hw1,hh+.013f,-.005f),v);},paint);
    for(int q:{-1,1})curved(steps(10,3),[&](float t,float v){
        V A=open(skin(q,t)),B=lamp(q*hw1,-hh-.022f,-.011f);
        return mix(A,mix(skin(q,0),B,t),v);
    },black);
    panel(*this,lamp,hw+.031f,hh+.014f,.014f,-.012f,.011f,black);
    curved(steps(12,5),[&](float u,float t){
        return mix(lamp((2*u-1)*hw1,-hh-.014f,-.005f),skin(2*u-1,.09f),t);
    },black);
    rimrect(*this,lamp,hw+.016f,hh+.013f,.012f,.008f,.0001f,.004f,dark);
    panel(*this,lamp,hw+.004f,hh+.005f,.014f,.002f,.004f,bright);
    float lit=c.lights;
    Mat reflector=glowMat(0xada98f,V(3.8f,3.36f,2.59f)*lit,FACE);
    auto optic=[&](float dx,float dy,float dz){return lamp(dx,dy,.008f+dz+.006f*(1-sq(dx/hw))+.003f*(1-sq(dy/hh)));};
    panel(*this,optic,hw,hh,.011f,0,.0004f,reflector);
    grid(steps(12,4),steps(6,3),[&](float u,float v){return optic(1.934f*hw*(u-.5f),1.93f*hh*(v-.5f),.0009f);},
         glowMat(0xd6d2bd,V(46,42,32)*lit,FACE));
    if(!far){
        for(int j=-1;j<=1;j++){
            float y=.033f*j;
            stroke(8,[&](float u){return optic(hw*(u-.5f)*1.884f,y,.0015f);},.00073f,reflector);
        }
        for(int k:{-1,1})for(int j:{-1,1})rod(lamp(k*(hw+.014f),j*(hh-.004f),.0003f),lamp(k*(hw+.014f),j*(hh-.004f),.004f),.0034f,silver,7);
    }
}
inline void Coach::marker(int h){
    float x=h*(red?.632f:.620f),y=red?.443f:.454f;
    auto F=[&](float u,float v,float d){return end(true,x+u,y+v,.009f+d);};
    float w=red?.114f:.125f,hh=red?.026f:.025f;
    panel(*this,F,w+.009f,hh+.008f,.016f,0,.007f,black);
    Mat m=glowMat(0xc0b69d,V(4.85f,3.37f,1.70f),PARK);
    grid(steps(13,4),4,[&](float u,float v){
        float q=2*u-1;
        return F(q*w,(v-.5f)*2*hh*(1-(red?.28f:.04f)*sq(q)),.011f+.004f*sin(PI*v));
    },m);
    grid(5,3,[&](float u,float v){return F(h*w*(.451f+.548f*u),(v-.5f)*hh*2*(1-(red?.28f:.04f)*u),.014f+.003f*sin(PI*v));},
          glowMat(0xb35115,V(.91f,.245f,.043f),PARK));
    if(!far)for(float a:{-.92f,.433f,.953f})rod(F(h*w*a,-hh,.018f),F(h*w*a,hh,.018f),.0012f,trim);
    // The white repeater mounts through the rubber rub strip, the red one
    // directly to the wing. A raised gasket seals the lens into either surface.
    auto S=[&](float u,float v,float d){
        return flank(h,1.839f+u,(red?.424f:.418f)+v,(red?.002f:.014f)+d);
    };
    if(!far)panel(*this,S,.052f,.016f,.009f,-.004f,.009f,black,16);
    panel(*this,S,.046f,.012f,.008f,.005f,.004f,glowMat(0xb25e19,V(.53f,.113f,.014f),PARK),16);
}
inline void Coach::nosework(){
    if(!s.visible(world({0,.48f,1.864f}),1.07f))return;
    for(int h:{-1,1}){head(h);marker(h);}
    // Deep center mouth behind a turned, body-colour return and two side ducts.
    for(int j:{0,-1,1}){
        float x=j*(red?.58f:.611f),y=j?(red?.281f:.294f):(red?.265f:.289f);
        float w=j?(red?.116f:.097f):(red?.397f:.408f);
        float hh=j?(red?.069f:.048f):(red?.084f:.074f);
        float r=j?(red?.044f:.014f):(red?.056f:.009f);
        auto F=[&](float a,float b,float d){
            float splay=red?.106f:-.084f;
            return end(true,x+a*(1+splay*b/hh),y+b+.014f*sq(a/w),d);
        };
        int nx=steps(j?16:38,j?6:12),ny=steps(12,5);
        // Share the same fillet between the opening, the rolled return and
        // the first row of radiator fins. This keeps the polished line clean.
        auto mouth=[&](float u,float v,float off,float dep){
            float a=(w+off)*u,b=(hh+off)*v,rr=r+off*.427f;
            float du=sat((abs(a)-w-off+rr)/rr),dv=sat((abs(b)-hh-off+rr)/rr);
            a-=sign1(a)*rr*du*(1-sqrt(1-.5f*dv*dv));
            b-=sign1(b)*rr*dv*(1-sqrt(1-.5f*du*du));
            return F(a,b,dep);
        };
        grid(nx,ny,[&](float u,float v){return mouth(2*u-1,2*v-1,0,.007f);},grille);
        for(int side=0;side<4;side++){
            int sign=side&1?1:-1,n=side>1?ny:nx;
            auto edge=[&](float t,float d,float z){
                return side>1?mouth(sign,2*t-1,d,z):mouth(2*t-1,sign,d,z);
            };
            grid(n,3,[&](float u,float v){return edge(u,.001f+.015f*v,.014f-.016f*v*v);},paint);
            grid(n,2,[&](float u,float v){return edge(u,.002f-.005f*v,.014f-.009f*v);},liner);
        }
        if(!far){
            int nf=j?2:4;
            for(int k=0;k<nf;k++){
                float b=(k+.5f)*2/nf-1;
                curved(j?11:20,[&](float u,float v){
                    return mouth(.952f*(2*u-1),b+.023f*v,0,.008f+.001f*v);
                },liner);
            }
            if(j==0)for(int k=-4;k<=4;k++){
                curved(6,[&](float t,float v){return mouth(k*.207f+.008f*v,.943f*(2*t-1),0,.011f);},liner);
            }
        }
    }
    // Full-width air dam and returned, rubber-edged lower chin.
    for(int h:{-1,1}){
        auto lip=[&](float u,float v){
            float q=1.498f*u,f=sm(.61f,1.466f,q);
            float y=.115f+.070f*v+.022f*f;
            return wrapping(true,h,q,y,(.032f*(1-v)+.018f*sin(v*PI))*(1-.33f*f));
        };
        grid(steps(39,11),steps(6,3),lip,lower);
        curved(steps(39,10),[&](float t,float v){V p=lip(t,0);p.y-=v*.012f;return p;},trim);
        curved(steps(32,9),[&](float t,float v){
            V p=lip(t,0)-oy*.011f;V q=p;q.x*=.935f;q.z-=.089f;q.y+=.025f;return mix(p,q,v);
        },liner);
        if(!far){
            stroke(19,[&](float u){return cover(h*ler(red?.661f:.685f,red?.444f:.433f,u),ler(red?.621f:.937f,red?1.518f:1.54f,u),.003f);},.00265f,seam);
            stroke(12,[&](float u){return cover(h*ler(.432f,0,u),(red?1.954f:1.916f)+.045f*u,.002f);},.0026f,seam);
            float by=red?.396f:.419f;
            stroke(36,[&](float t){float q=t*1.401f;
                return wrapping(true,h,q,by-.015f*sm(.61f,1.401f,q)-.007f*sm(.48f,.0f,q),.003f);
            },.00225f,seam);
            stroke(7,[&](float t){return flank(h,ler(1.642f,ler(nose,axle+arch+.007f,.802f),t),.159f+(by-.174f)*t,.002f);},.0024f,seam);
        }
        if(!red){
            grid(steps(27,9),5,[&](float t,float v){float q=ler(.998f,1.5f,t);
                return wrapping(true,h,q,.387f+.042f*v+.018f*t,.003f+.015f*sin(PI*v));
            },black);
        }
    }
    if(!far){
        // Bent enamel chevron in front of the upward-facing hood safety latch.
        V p=cover(0,2.032f,.006f);
        emblem(p,-ox,norm(oy*.182f-oz),norm(oy+oz*.182f),.040f);
    }
    numberplate(true);
}

inline void Coach::reargroup(){
    if(!s.visible(world({0,.48f,-1.936f}),1.036f))return;
    float ctrY=red?.643f:.632f;
    auto back=[&](float x,float y,float d){return end(false,x,y,d);};
    for(int h:{-1,1}){
        float last=red?1.274f:1.219f;
        auto sash=[&](float u,float v,float d){
            float q=u*last,t=sm(.837f,last,q);
            float y=ctrY+v*(red?.114f:.108f)*(1-(red?.507f:.252f)*t);
            y+=red?.009f*min(1.f,q*q)-.028f*t:.004f*q*q-.021f*t;
            return wrapping(false,h,q,y,d);
        };
        grid(steps(34,10),steps(7,4),[&](float u,float v){return sash(u,2*v-1,.0085f);},glass);
        for(int j:{-1,1}){
            curved(steps(34,11),[&](float u,float v){return sash(u,j*(1+.075f*v),.0085f-.009f*v);},black);
            if(!far)stroke(28,[&](float u){return sash(u,j*.999f,.009f);},.0021f,dark);
        }
        curved(7,[&](float v,float d){return sash(1,2*v-1,.009f*(1-d));},black);
        float b=red?.913f:.924f;
        auto marker=[&](float u,float v,float d){return sash(ler(b,.991f,u),-.281f+.645f*v,.010f+d);};
        grid(9,4,[&](float u,float v){return marker(u,v,.003f+.002f*sin(PI*v));},glowMat(0x721517,V(.39f,.009f,.002f),PARK,K_TAIL));
        if(!far){
            for(int j:{0,1})stroke(7,[&](float u){return marker(u,j,.004f);},.0022f,trim);
            for(int j=1;j<4;j++)stroke(5,[&](float v){return marker(.215f*j,v,.006f);},.0012f,black);
        }
        float t=c.brake;
        V redLight=V(1.f,.0125f,.0058f)*(red?1.0f:1.03f);
        if(red){
            for(int j:{0,1}){
                float x=h*(j?.667f:.454f);float y=ctrY+(j?.003f:0);
                auto lensP=[&](float a,float r,float d){
                    return back(x+cos(a)*r,y+sin(a)*r,.011f+d);
                };
                // Refractor, retaining ring, optical steps, centre filament chamber.
                auto band=[&](float a,float b,float f,float g,Mat m){
                    oval(steps(hero?64:44,16),1,[&](float q,float u){return lensP(q,ler(a,b,u),ler(f,g,u));},m);
                };
                auto ruby=[&](float intensity,int hex=0x84111a){
                    return glowMat(hex,redLight*intensity,RED_TAIL,K_TAIL);
                };
                float on=.941f+8.25f*t;
                band(.105f,.099f,.0002f,.010f,black);
                band(.099f,.096f,.010f,.011f,dark);
                band(.096f,.091f,.011f,.0125f,ruby(.111f*on,0x4f0d13));
                band(.091f,.086f,.0125f,.014f,ruby(.614f*on));
                band(.086f,.079f,.014f,.015f,ruby(2.29f*on,0xb4111e));
                band(.079f,.059f,.015f,.019f,ruby(3.71f*on,0xc91a1e));
                band(.059f,.053f,.019f,.020f,ruby(2.29f*on,0xb91819));
                band(.053f,.049f,.020f,.021f,ruby(1.64f*on));
                band(.049f,.038f,.021f,.022f,ruby(.19f*on));
                band(.038f,.026f,.022f,.023f,ruby(.40f*on));
                band(.026f,.0f,.023f,.025f,ruby(.279f*on));
            }
        }else{
            for(int j:{0,1}){
                float x=h*(j?.664f:.453f);float w=j?.098f:.099f;
                auto lensP=[&](float a,float b,float d){return back(x+a,ctrY+b,.012f+d);};
                auto ruby=[&](float k){return glowMat(0xad1721,redLight*k,WHITE_TAIL,K_TAIL);};
                float on=1.f+7.6f*t;
                panel(*this,lensP,w+.005f,.092f,.011f,0,.004f,black);
                rimrect(*this,lensP,w,.0875f,.009f,.005f,.004f,.007f,ruby(.42f*on));
                grid(steps(10,4),steps(6,3),[&](float u,float v){
                    return lensP((2*u-1)*(w-.005f),(2*v-1)*.082f,.008f+.004f*sin(PI*v));},ruby(2.08f*on));
                for(int k=-1;k<=1;k++)curved(steps(7,3),[&](float u,float v){
                    return lensP((2*u-1)*(w-.007f),.044f*k+.0045f*(v-.5f),.0125f);},ruby(.39f*on));
                if(!far){
                    for(int k:{-1,1})for(int l:{-1,1})
                        rod(lensP(k*(w-.013f),l*.073f,.012f),lensP(k*(w-.013f),l*.073f,.013f),.0027f,dark,7);
                }
            }
        }
        auto reverse=[&](float a,float b,float d){return back(h*(red?.294f:.290f)+a,ctrY+.001f+b,.014f+d);};
        float rw=red?.037f:.041f,rh=red?.030f:.041f;
        panel(*this,reverse,rw+.006f,rh+.007f,.010f,0,.004f,black,16);
        panel(*this,reverse,rw,rh,.007f,.004f,.004f,mat(0x474443,.174f,.291f,.793f,K_GLASS,PARK),16);
        rimrect(*this,reverse,rw,rh,.006f,.0026f,.008f,.009f,dark,16);
        if(!far){
            for(int j=-2;j<=2;j++)rod(reverse(-rw+.007f,j*rh*.333f,.008f),reverse(rw-.007f,j*rh*.333f,.008f),.0016f,mat(0x696258,.26f,.71f,.42f),5);
            for(int j=-2;j<=2;j++)rod(reverse(j*.011f,-rh+.004f,.009f),reverse(j*.011f,rh-.004f,.009f),.00074f,trim);
        }
        // Wrap the two-piece bumper all the way into the rear arch.
        auto belt=[&](float u,float v){
            float q=ler(.286f,1.497f,u);
            float y=red?.496f+.015f*v-.023f*sm(1.05f,1.50f,q):.452f+.039f*v+.006f*sm(.48f,.92f,q);
            return wrapping(false,h,q,y,.004f+(red?.005f:.013f)*sin(PI*v));
        };
        grid(steps(44,12),4,belt,red?lower:black);
        if(!far){
            stroke(36,[&](float u){return belt(u,.925f);},red?.0027f:.0023f,seam);
            stroke(35,[&](float u){return belt(u,.183f);},.0019f,red?lower:dark);
            curved(5,[&](float u,float v){V a=belt(0,u);a.z+=.024f*v;return a;},red?lower:black);
            float z0=axle+arch+.008f;
            stroke(7,[&](float u){return flank(h,-z0-.027f*sq(1-u),ler(.195f,red?.481f:.475f,u),.0018f);},.0021f,seam);
        }
    }
    // The center brake strip is unlit smoked red acrylic until the pedal goes down.
    float z=red?-1.999f:-2.f,y=red?.819f:.797f;
    auto strip=[&](float u,float v,float d){return V(u,y+v,z-d);};
    panel(*this,strip,.168f,.014f,.009f,0,.010f,black);
    panel(*this,strip,.158f,.009f,.006f,.011f,.006f,glowMat(0x660e18,V(12,.19f,.06f)*c.brake,PARK,K_TAIL));
    if(!far){
        for(int h:{-1,1}){
            // Turned edge of the license pocket.
            stroke(12,[&](float u){float q=ler(.203f,.249f,u);
                return back(h*q,.308f+.007f*sq(u),.002f);},.002f,lower);
        }
        V p=back(0,ctrY+.012f,.022f);
        emblem(p,ox,oy,-oz,.052f);
    }
    // Heat shield, rolled cut-out, and short tapering underside strakes.
    auto apron=[&](float u,float v){
        float q=2*u-1, x=.748f*q;
        float y=.191f+v*(.075f+.043f*sm(.254f,.146f,abs(x-(red?.54f:-.55f))))+.006f*eighth(q);
        return back(x,y,.008f);
    };
    grid(steps(66,16),steps(9,3),apron,liner);
    curved(steps(54,12),[&](float t,float v){V p=apron(t,1);return p+V(0,.008f*v,.009f*v);},lower);
    curved(steps(54,12),[&](float t,float v){V p=apron(t,0);return p+V(0,-.033f*v,.083f*v);},liner);
    if(!far){
        for(int j=-3;j<=3;j++){
            if(abs(j)==3&&((j>0)==red))continue;
            float x=j*.159f;
            for(int k:{-1,1})poly({x+k*.004f,.20f,tail+.036f},{x+k*.004f,.199f,tail+.359f},
                {x+k*.004f,.133f,tail+.321f},{x+k*.004f,.155f,tail+.071f},dark);
            rod({x,.19f,tail+.036f},{x,.154f,tail+.070f},.0049f,trim);
            rod({x,.154f,tail+.070f},{x,.133f,tail+.321f},.0049f,trim);
        }
        V eye=V(red?-.531f:.523f,.216f,tail-.001f);
        rod(eye+oz*.095f,eye,.014f,dark,9);
        stroke(18,[&](float f){return eye+V(.025f*cos(f*TAU),.022f*sin(f*TAU),-.014f);},.0049f,dark,6);
    }
    numberplate(false);pipes();
}
inline void Coach::numberplate(bool front){
    int h=front?1:-1;
    V C=front?V(red?-.172f:0,.329f,nose+.015f):V(0,.399f,tail+(red?.005f:-.003f));
    V X=ox*(-h),Y=oy,Z=oz*h;
    auto pl=[&](float u,float v,float d){return C+X*u+Y*v+Z*d;};
    Mat enamel=mat(0xabafa6,.44f,.14f,.26f,K_PLATE,PLATE);
    if(!front)enamel.emit=V(.067f,.062f,.048f);
    Mat letters=mat(0x17352b,.33f,.09f,.32f,K_STD);
    if(!front){
        panel(*this,pl,.207f,.095f,.013f,-.058f,.044f,liner);
        rimrect(*this,pl,.209f,.096f,.013f,.009f,-.012f,-.008f,lower);
    }
    panel(*this,pl,.177f,.088f,.011f,-.041f,.036f,black);
    panel(*this,pl,.169f,.083f,.008f,-.006f,.007f,enamel);
    if(remote)return;
    rimrect(*this,pl,.165f,.08f,.007f,.003f,.003f,.004f,mat(0x747468,.43f,.2f));
    for(int j:{-1,1}){
        V a=pl(.105f*j,.051f,.003f);
        spindle(a,X,Y,Z,j==1?.0058f:.009f,.0035f,silver,8);
        if(!far)rod(a-X*.004f+Z*.004f,a+X*.004f+Z*.004f,.0009f,dark,4);
    }
    // Embossed condensed numerals, and the regional die of Gunma above.
    auto mark=[&](float x,float y,float w,float h,float r,std::initializer_list<std::pair<float,float>> a){
        V prev;bool start=true;for(auto p:a){
            V b=pl(x+w*p.first,y+h*p.second,.0032f);
            if(!start){
                V d=safe(b-prev,X);V n=safe(cross(Z,d),Y)*r;
                poly(prev-n-d*(r*.36f),prev+n-d*(r*.36f),b+n+d*(r*.36f),b-n+d*(r*.36f),letters);
            }
            prev=b;start=false;
        }
    };
    auto digit=[&](int n,float x,float y,float w,float ht,float r){
        using Pair=std::pair<float,float>;
        auto line=[&](std::initializer_list<Pair> v){mark(x,y,w,ht,r,v);};
        switch(n){
            case 1:line({{.12f,.79f},{.53f,1},{.53f,0}});line({{.16f,0},{.91f,0}});break;
            case 2:line({{.03f,.78f},{.07f,.91f},{.24f,1},{.76f,1},{.97f,.9f},{.97f,.68f},{.8f,.53f},{.16f,.22f},{.03f,.04f},{.03f,0},{1,0}});break;
            case 3:line({{0,1},{.98f,1},{.98f,.963f},{.37f,.56f},{.76f,.56f},{1,.448f},{1,.142f},{.8f,0},{.22f,0},{0,.096f},{0,.17f}});break;
            case 4:line({{.779f,0},{.779f,1},{.652f,1},{.01f,.351f},{.01f,.306f},{1,.306f}});break;
            case 6:line({{.92f,.87f},{.78f,1},{.26f,1},{.06f,.9f},{.018f,.66f},{.018f,.145f},{.22f,.0f},{.72f,.0f},{.96f,.14f},{.96f,.397f},{.78f,.52f},{.27f,.52f},{.04f,.43f}});break;
            case 8:line({{.18f,.544f},{.04f,.652f},{.04f,.88f},{.22f,1},{.78f,1},{.96f,.88f},{.96f,.652f},{.82f,.544f},{.18f,.544f},{.0f,.408f},{.0f,.129f},{.21f,0},{.79f,0},{1,.129f},{1,.405f},{.82f,.54f}});break;
            case 9:line({{.98f,.58f},{.74f,.47f},{.2f,.47f},{.03f,.59f},{.03f,.869f},{.22f,1},{.744f,1},{.979f,.876f},{.979f,.22f},{.81f,.0f},{.21f,0},{.05f,.087f}});break;
        }
    };
    int id[4]={red?1:6,red?9:2,red?8:4,red?6:1};
    for(int j=0;j<4;j++)digit(id[j],-.096f+.052f*j+(j>1?.043f:0),-.055f,.035f,.069f,.00445f);
    mark(.002f,-.022f,.022f,0,.0034f,{{0,0},{1,0}});
    if(far)return;
    for(int j=0;j<2;j++)digit(3,.024f+j*.024f,.034f,.014f,.027f,.00185f);
    auto a=[&](std::initializer_list<std::pair<float,float>> l){mark(-.071f,.035f,.030f,.027f,.00147f,l);};
    a({{.03f,.94f},{.47f,.94f},{.47f,.54f},{.03f,.54f}}); a({{0,.75f},{.51f,.75f}});
    a({{.23f,.92f},{.16f,.52f},{0,.19f}});a({{.13f,0},{.13f,.34f},{.44f,.34f},{.44f,.05f},{.13f,.05f}});
    a({{.61f,1},{.68f,.81f}});a({{.92f,1},{.84f,.81f}});a({{.52f,.8f},{1,.8f}});
    a({{.55f,.56f},{.96f,.56f}});a({{.5f,.30f},{1,.30f}});a({{.759f,.78f},{.759f,0}});
    auto b=[&](std::initializer_list<std::pair<float,float>> l){mark(-.032f,.035f,.03f,.027f,.00143f,l);};
    b({{.90f,1},{.14f,1},{.14f,.38f},{.99f,.38f},{.939f,.034f},{.817f,.054f}});
    b({{.14f,.8f},{.82f,.8f}});b({{.14f,.59f},{.82f,.59f}});b({{.525f,.984f},{.525f,.401f}});
    for(int j=0;j<4;j++)b({{.15f+j*.182f,.259f},{(j?.18f:.071f)+j*.191f,.059f}});
    mark(-.146f,-.034f,.028f,.028f,.0022f,{{0,.81f},{1,.87f},{.63f,.68f},{.46f,.45f},{.48f,.2f},{.70f,.05f},{.95f,.01f}});
    if(!front){
        for(int k:{-1,1}){
            box(pl(.117f*k,.094f,.003f),{.036f,.007f,.016f},black);
            box(pl(.117f*k,.087f,.004f),{.027f,.0021f,.009f},glowMat(0x827454,V(.42f,.347f,.24f),PARK));
        }
    }
}

inline void Coach::pipes(){
    float go=red?(bell((s.time-70.82f)/.176f)+bell((s.time-71.99f)/.197f)):0;
    float running=sm(red?87.13f:88.88f,red?86.31f:88.06f,s.time);
    float move=running*(.0013f+go*.0053f)*sin((red?102.f:69.f)*s.time+1.7f*go);
    float center=red?.538f:-.552f;
    float y=(red?.197f:.202f)+move;
    float z=(red?-2.202f:-2.17f)+running*.002f*sin(82*s.time);
    Mat can=mat(0x514a42,.49f,.62f,.237f,K_CHROME,PIPE);
    Mat steel=mat(0xd6cebe,.198f,.93f,.54f,K_CHROME,PIPE);
    Mat soot=mat(0x151516,.578f,.36f,.02f,K_STD,OUTLET);
    if(!far){
        spindle({center,y+.036f,z+.716f},ox,oy,-oz,.109f,.459f,can,steps(34,12));
        box({center,y+.116f,z+.404f},{.165f,.017f,.27f},liner);
        for(float q:{.299f,.595f})rod({center,y+.036f,z+q},{center,y+.036f,z+q+.017f},.114f,dark,22);
        rod({center,y+.035f,z+.424f},{.255f,y+.044f,z+.831f},.058f,dark,14);
    }
    float fire=red?0.f:sm(26.767f,26.817f,s.time)*sm(26.988f,26.833f,s.time);
    int n=steps(hero?72:40,12);
    for(int h:{-1,1}){
        float r=red?.0615f:.0535f;
        V p(center+h*(red?.071f:.062f),y,z+h*.007f);
        auto P=[&](float a,float v,float f){return p+V(cos(a)*v,sin(a)*v,f-.13f*v*sin(a));};
        auto band=[&](float k0,float k1,float u0,float u1,Mat m){
            oval(n,1,[&](float a,float u){return P(a,r*ler(k0,k1,u),ler(u0,u1,u));},m);
        };
        band(.67f,.92f,.385f,.18f,can);
        band(.92f,1,.18f,.133f,can);band(1,1,.133f,.004f,steel);
        if(!far){
            band(1.001f,1.018f,.081f,.083f,dark);
            band(1.018f,1.018f,.083f,.086f,steel);
            band(1.018f,1,.086f,.087f,dark);
            band(1.003f,1.009f,.124f,.127f,can);
            for(int k:{-1,1}){
                V A=P(.5f*PI+k*.39f,r,.108f);
                rod(A,A+V(k*.009f,.045f,.057f),.0058f,dark,6);
            }
        }
        band(1,.985f,.004f,.001f,steel);band(.985f,.93f,.001f,0,bright);
        band(.93f,.89f,0,.004f,steel);
        band(.89f,.89f,.004f,.014f,can);band(.89f,.852f,.014f,.026f,soot);
        band(.852f,.845f,.026f,.163f,soot);
        band(.846f,0,.162f,.162f,mat(0x010101,.99f));
        if(!far){
            band(.886f,.886f,.012f,.0152f,steel);
            band(1.002f,1.004f,.107f,.114f,dark);
            for(int j=0;j<26;j++){
                float a=TAU*j/26;
                poly(P(a,.846f*r,.018f),P(a+.098f,.846f*r,.018f),P(a+.098f,.846f*r,.056f),P(a,.846f*r,.056f),voided);
            }
        }
        if(fire>.005f){
            // A charge of unburned mixture catches in the hot manifold. The blue
            // reaction front breaks into a few incandescent, curling filaments.
            // Each point is an optically thin parcel of gas. No opaque flame shell.
            float phase=(s.time-26.767f)*7.25f;
            float power=fire*(h<0?1.f:.611f);
            float extent=(.059f+.228f*power)*(h<0?1:.828f);
            auto emit=[&](V q,V e,float dia){
                s.glow(world(p+q),e*(power*.124f),dia);
            };
            for(int j=0;j<55;j++){
                float r0=.018f+.019f*rnd(j*39+41);
                float a0=TAU*(j/55.f+.109f*phase);
                V q(r0*cos(a0),r0*sin(a0),.021f-.042f*rnd(j*296+313));
                emit(q,V(.134f,.343f,.895f),.005f+.003f*rnd(j*117+63));
            }
            for(int j=0;j<7;j++){
                uint32_t seed=2137u*uint32_t(j+7)+391u*uint32_t(h+2);
                float radius=.032f*sqrt(rnd(seed+4)),a=TAU*rnd(seed+171);
                float pitch=TAU*rnd(seed+13),speed=.66f+.656f*rnd(seed+29);
                float length=extent*ler(.392f,1.07f,rnd(seed+880));
                if(j==0)length=extent*1.076f;
                for(int k=0;k<39;k++){
                    float t=(k+.48f)/39.f;
                    float w=t*length,offset=9.3f*t-11*phase*speed;
                    float rad=radius*(.757f+.64f*t);
                    float g=a+.644f*t+.322f*sin(2.84f*t+pitch-phase);
                    V loc(rad*cos(g)+(.0048f+.009f*t)*sin(offset+pitch),
                          rad*sin(g)+.076f*w+(.0037f+.008f*t)*cos(offset*.764f+pitch),
                          .011f-w);
                    loc.x+=.0047f*sin(offset*1.973f+j+12*phase);
                    loc.y+=.0042f*sin(offset*2.712f+3.1f*j);
                    float hue=sm(.014f,.084f,w+.021f*sin(pitch));
                    float edge=sm(.56f,1.f,t);
                    V e=mix(V(.207f,.486f,1.f),V(1,.581f,.148f),hue);
                    e=mix(e,V(.993f,.178f,.026f),edge);
                    float intensity=(.355f+.584f*rnd(seed+331*k))*(1-.843f*edge);
                    float r0=(.0125f-.009f*t)*(.64f+.418f*rnd(seed+377*k))*(1.27f-.55f*edge);
                    emit(loc,e*intensity,r0);
                    if(j<3)emit(loc+V(.002f,-.003f,.0017f),e*intensity,r0*.682f);
                }
            }
            for(int j=0;j<4;j++){
                float start=TAU*rnd(j*151+22*h+89),off=TAU*rnd(j*43+71*h+98);
                float r0=.007f+.021f*rnd(j*3+99*h+187);
                float length=extent*(j==0?1.17f:.40f+.61f*rnd(j*353+31*h+182));
                for(int k=0;k<76;k++){
                    float t=(k+.49f)/76.f,q=phase*13.f-t*(11.6f+.42f*j);
                    float a=start+.26f*sin(q+off),f=t*length;
                    V r(r0*cos(a)+.021f*t*sin(5*t+off)+.006f*sin(q+.87f*off),
                        r0*sin(a)+f*(.037f+.037f*sin(off))+.014f*t*sin(6*t+off-.73f)+.008f*sin(q*.87f+start),
                        -.011f-f);
                    float heat=sm(.012f,.072f,f);
                    float attenuation=sm(1,.73f,t);
                    V hue=mix(V(.052f,.175f,.699f),V(.973f,.412f,.025f),heat);
                    hue=mix(hue,V(.878f,.122f,.009f),sm(.68f,.96f,t));
                    float rad=(.0071f-.0057f*t)*(1+.32f*sin(q+start)+.15f*sin(q*1.81f));
                    float strength=(.577f+.413f*sin(q*.72f+off))*attenuation;
                    for(int d=-1;d<=1;d++){
                        V u=r+V(.0011f*d,.0008f*d*cos(q),.00051f*d);
                        s.glow(world(p+u),hue*(strength*power*.194f),rad);
                    }
                }
            }
            // Minute detached particles, hot only for a fraction of a second.
            for(int j=0;j<5;j++){
                uint32_t k=377u*j+39u*(h+3);
                float t=phase+.206f*rnd(k)-.371f;
                if(t<0||t>1.18f)continue;
                V d(.061f*(rnd(k+21)-.5f),.092f*(rnd(k+44)-.27f),-.18f-.343f*rnd(k+47));
                for(int b=0;b<12;b++)emit(d*(t+b*.0043f)+V(.007f,.001f,0),V(1,.403f,.061f)*(.96f-.069f*b),.0018f);
            }
            s.lamp(world(p-oz*.132f),V(.293f,.084f,.014f)*power,.68f);
            s.lamp(world(p-oz*.031f),V(.058f,.117f,.357f)*power,.42f);
        }
    }
}

inline void Coach::wingwork(){
    float span=red?.813f:.805f;
    auto wingP=[&](float q,float v,float d){
        float x=q*span;
        float y=(red?.984f:1.009f)-(red?.062f:.009f)*sq(q)+.006f*sin(PI*v)-v*(red?.014f:.026f);
        float z=(red?-2.088f:-2.075f)+(red?.159f:.058f)*sq(q)+(red?.186f:.213f)*v;
        float t=(red?.038f:.034f)*sqrt(max(0.f,v))*(1.212f-v)+.005f;
        return V(x,y+t*d,z);
    };
    for(int h:{1,-1}){
        grid(steps(25,8),steps(9,4),[&](float u,float v){return wingP(2*u-1,v,h);},wing);
        curved(steps(22,8),[&](float u,float t){return wingP(2*u-1,h>0?1:0,2*t-1);},wing);
        curved(steps(8,4),[&](float v,float t){return wingP(h,v,2*t-1);},wing);
        float point=red?.875f:.751f;
        // Tapered uprights follow the deck and overhang the tail trim.
        oval(steps(24,8),steps(9,4),[&](float a,float t){
            float q=point+(red?.056f:.002f)*t;
            V b=wingP(h*q,.55f,0);
            float z=b.z+(red?.095f:.046f)*(1-t);
            V c=cover(h*q*span,z,-.012f);
            float k=1+.308f*sq(2*t-1);
            V p=mix(c,b,t);
            return p+V((red?.038f:.023f)*k*powS(cos(a),.59f),.001f,(red?.071f:.068f)*k*powS(sin(a),.59f));
        },wing);
        if(!red){
            V base=wingP(h,.51f,0);
            block(base,ox*.007f,V(0,.040f,.008f),V(0,-.019f,.128f),black);
            if(!far)for(int j:{-1,1})rod(base+V(.007f*h,.0f,j*.05f),base+V(.011f*h,.0f,j*.05f),.0048f,dark);
        }
        if(!far)stroke(15,[&](float t){return wingP(t*h,1,-.71f);},.0026f,lower);
    }
}

inline void Coach::wheelsAt(int h,bool fore){
    float z=(fore?1:-1)*axle;
    V center(h*beam,ride,z);
    if(!s.visible(c.point(center),.431f))return;
    wheels=true;
    float steer=fore?c.steer:0;
    float hw=red?(fore?.1125f:.1265f):(fore?.1075f:.1175f);
    float rim=red?.222f:.208f;
    V axis=Ry(ox*float(h),steer),fo=Ry(oz,steer);
    V side=axis*(hw-.010f),P=center+side;
    auto tireP=[&](float a,float r,float d){
        V p=P+axis*d+oy*(r*cos(a))+fo*(r*sin(a));
        if(p.y<.054f){
            float w=sat((.054f-p.y)/.067f);
            p+=axis*(.004f*w*w*sign1(hw+d));
            p.y=.0008f+.5f*(p.y+sqrt(p.y*p.y+9e-6f));
        }
        return p;
    };
    auto RP=[&](float a,float r,float d){return P+axis*d+oy*(r*cos(a))+fo*(r*sin(a));};
    int n=steps(hero?76:54,16);
    bool outside=h*eye.x>.55f||abs(eye.z-z)<.69f;
    if(!outside)n=max(16,n*2/3);
    Mat rubber=mat(0x272728,.516f,.016f,.192f,K_RUBBER,CARCASS);
    Mat wet=mat(0x292b2b,.402f,.017f,.267f,K_TREAD,TREAD);
    Mat turned=mat(0xbcb6a5,.256f,.818f,.266f,K_CHROME,RIM);
    Mat spun=mat(0xe2dfd3,.165f,.934f,.277f,K_CHROME,RIM);
    Mat cast=red?mat(0x868787,.294f,.69f,.291f,K_CHROME,RIM):mat(0xb69e77,.319f,.708f,.247f,K_CHROME,RIM);
    Mat bead=mat(0x4a4744,.343f,.68f,.165f,K_CHROME,RIM);
    Mat rimBlack=mat(0x141615,.465f,.272f,.15f,K_STD,RIM);
    // The flattened tread block compresses without deforming the rim.
    struct Knot{float r,d;};
    auto lathe=[&](Mat m,std::initializer_list<Knot> profile,bool soft=false){
        auto p=profile.begin();int nProfile=int(profile.size())-1;
        oval(n,nProfile,[&](float a,float t){
            const auto v=p[min(nProfile,int(.5f+t*nProfile))];
            return soft?tireP(a,v.r,v.d):RP(a,v.r,v.d);
        },m);
    };
    float r=tyre;
    lathe(rubber,{{rim-.002f,-.011f},{rim+.005f,.002f},{rim+.012f,.006f},{rim+.034f,.012f},
               {r-.057f,.013f},{r-.036f,.011f},{r-.022f,.005f},{r-.013f,-.005f},{r-.009f,-.012f}},true);
    lathe(wet,{{r-.009f,-.012f},{r-.003f,-.021f},{r-.001f,-.032f},{r,-hw+.010f},
               {r-.001f,-2*hw+.051f},{r-.004f,-2*hw+.031f},{r-.014f,-2*hw+.022f},{r-.034f,-2*hw+.009f}},true);
    lathe(rubber,{{r-.034f,-2*hw+.009f},{r-.058f,-2*hw+.002f},{rim-.005f,-2*hw+.017f},{.002f,-2*hw+.03f}},true);
    Mat barrel=dark;barrel.tag=RIM;
    lathe(barrel,{{rim+.007f,-.011f},{rim-.009f,-.159f},{.0f,-.164f}});
    if(!outside&&!hero){wheels=false;return;}
    lathe(spun,{{rim+.004f,-.012f},{rim+.005f,-.003f},{rim+.003f,.002f},{rim-.001f,.003f},{rim-.004f,.002f}});
    lathe(turned,{{rim-.004f,.002f},{rim-.009f,-.003f},{rim-.012f,-.017f},{rim-.013f,-.027f}});
    lathe(bead,{{rim-.013f,-.027f},{rim-.018f,-.031f},{rim-.019f,-.103f}});
    if(!far){
        for(float d:{.018f,.024f,.066f}){
            float q=rim+d,te=d>.06f?.012f:.009f;
            lathe(rubber,{{q-.0015f,te-.0003f},{q,te+.001f},{q+.0016f,te-.0005f}},true);
        }
        lathe(spun,{{rim-.014f,-.023f},{rim-.016f,-.023f},{rim-.016f,-.028f}});
    }
    float disk=fore?.149f:.138f;
    Mat rotor=mat(0x746f68,.412f,.765f,.069f,K_CHROME,ROTOR);
    lathe(rotor,{{disk,-.108f},{disk,-.093f},{disk-.003f,-.091f},{.075f,-.091f}});
    lathe(barrel,{{.084f,-.09f},{.077f,-.079f},{.052f,-.07f},{0,-.068f}});
    if(!far){
        V rotorPos=P-axis*.083f+fo*((fore?-1:1)*(disk-.027f));
        Mat jaw=red?mat(0xa03925,.39f,.361f,.247f,K_PAINT):mat(0x57514a,.39f,.57f,.21f,K_CHROME);
        jaw.tag=DISK;
        block(rotorPos,axis*.031f,oy*.079f,fo*.033f,jaw);
        for(int j:{-1,1})lens(rotorPos+oy*(.056f*j),axis*.037f,oy*.031f,fo*.027f,jaw,9);
    }
    int ns=red?5:8;
    for(int i=0;i<ns;i++){
        float a=c.spin+i*TAU/ns+.041f*h;
        // Five lightly dished forgings on Red, a deeper eight-blade turbine on White.
        struct Edge{float x,z;};
        Edge rib[]={{-1.10f,-.036f},{-1.046f,-.006f},{-.833f,-.001f},{-.54f,.0004f},
                    {.67f,.0007f},{1,-.003f},{1.045f,-.037f},{-1.1f,-.036f}};
        auto spoke=[&](float t,float w,float d){
            float rr=ler(.038f,rim-.008f,t);
            float edge=(red?.024f:.014f)+(red?.007f:.005f)*sq(2*t-1);
            float b=a+h*((red?.088f:-.143f)*t+.041f*sin(PI*t));
            float dep=red?-.025f+.025f*sin(PI*t*.89f)-.025f*t*t*t:-.023f+.021f*sin(PI*t)-.015f*t*t;
            V pt=RP(b,rr,dep+d+.0015f*w);
            return pt+(fo*cos(b)-oy*sin(b))*(edge*w);
        };
        if(far){
            curved(4,[&](float t,float u){return spoke(t,2*u-1,0);},cast);
        }else for(int j=0;j<7;j++){
            curved(steps(6,3),[&](float t,float u){
                return spoke(t,ler(rib[j].x,rib[j+1].x,u),ler(rib[j].z,rib[j+1].z,u));
            },j==1||j==4?turned:j==3||j==2?cast:bead);
        }
    }
    lathe(cast,{{.066f,-.061f},{.066f,-.028f},{.059f,-.017f},{.035f,-.014f},{0,-.014f}});
    lathe(spun,{{.033f,-.015f},{.032f,-.010f},{.029f,-.009f}});
    lathe(rimBlack,{{.029f,-.009f},{0,-.009f}});
    if(!far){
        for(int i=0;i<5;i++){
            float a=c.spin+(i+.5f)*TAU/5;
            V b=RP(a,.047f,-.017f);
            spindle(b,oy,fo,axis,.0109f,.0038f,rimBlack,9);
            spindle(b+axis*.003f,oy,fo,axis,.0075f,.005f,turned,6);
        }
        for(int j:{-1,1})rod(RP(c.spin+j*.823f,.022f,-.008f),RP(c.spin+PI,.018f,-.008f),.0027f,turned);
        if(!red)for(int k=0;k<24;k++){
            V p=RP(c.spin+k*TAU/24,rim-.008f,-.006f);spindle(p-axis*.002f,oy,fo,axis,.0031f,.005f,spun,6);
        }
        rod(RP(c.spin+.754f,rim-.012f,-.014f),RP(c.spin+.754f,rim-.018f,.003f),.0034f,rimBlack);
    }
    wheels=false;
}

inline void Coach::accessories(){
    for(int h:{-1,1}){
        // Tapering painted mirror shell around tinted glass and a black foot.
        float x=red?.926f:.912f,y=red?.846f:.852f,z=red?.532f:.721f;
        V center(h*x,y,z);
        float hw=red?.098f:.094f;
        V A=V(h*.754f,.784f,z+.033f),B=center+V(-h*.052f,-.026f,.008f);
        rod(A,B,.027f,black,7);
        lens(A,ox*.026f,oy*.042f,oz*.061f,black);
        auto mirror=[&](float a,float radius,float d){
            float dx=hw*radius*powS(cos(a),red?.79f:.56f),dy=.051f*radius*powS(sin(a),red?.801f:.57f);
            return center+V(h*dx,dy+.105f*dx,d-.23f*dx);
        };
        oval(steps(26,9),steps(6,3),[&](float a,float t){return mirror(a,cos(1.5708f*t),-.023f+.103f*sin(1.5708f*t));},paint);
        oval(steps(26,9),2,[&](float a,float t){return mirror(a,1-.11f*t,-.023f-.014f*t);},black);
        oval(steps(28,12),4,[&](float a,float t){return mirror(a,.897f*(1-t),-.036f-.006f*(1-sq(1-t)));},mat(0x829091,.082f,.934f,.88f,K_CHROME,BADGE));
        if(far)continue;
        // Complete door shutline, key escutcheon, flush handle and rain strip.
        float za=red?-.681f:-.491f,zb=red?.653f:.813f;
        for(int k:{0,1}){
            float z=k?zb:za;
            stroke(14,[&](float t){
                float y=ler(.225f,join(z),t);
                float q=z+(k?-.066f:.094f)*(1-t)*(1-t)-.018f*sin(t*PI);
                return flank(h,q,y,.0026f);
            },.0032f,seam);
            stroke(12,[&](float t){
                float q=1-(k&&red?.153f:.121f)*t*t;
                V p=top(z+(k?.014f:0)*t,h*q,.0033f);
                return p;
            },.0031f,seam);
        }

        auto handle=[&](float u,float v,float d){return flank(h,za+.151f+u,join(za+.151f)-.063f+v,.003f+d);};
        panel(*this,handle,.072f,.019f,.011f,.002f,.004f,black,16);
        panel(*this,handle,.063f,.009f,.005f,.007f,.005f,red?paint:dark,16);
        spindle(handle(-.09f,.003f,.004f),oy,oz,ox*h,.0092f,.0032f,silver,10);
        if(near)rod(handle(-.09f,-.002f,.0075f),handle(-.09f,.007f,.0075f),.001f,seam,4);
        if(!red){
            float a=-axle+arch+.008f,b=axle-arch-.008f;
            grid(steps(29,6),4,[&](float u,float v){
                float z=ler(a,b,u);
                return flank(h,z,.434f+.041f*v-.013f*z,.005f+.012f*sin(v*PI));
            },black);
            stroke(steps(21,6),[&](float u){float z=ler(a,b,u);return flank(h,z,.454f-.013f*z,.017f);},.0018f,dark);
            auto vent=[&](float u,float v,float d){return flank(h,-.815f+.230f*u+.046f*v,.248f+.182f*v,.008f+d);};
            grid(9,5,[&](float u,float v){return vent(u,v,.004f);},grille);
            for(int k=0;k<4;k++){
                float a=k*.238f;
                curved(9,[&](float u,float v){return vent(u,a+.126f*v,.004f+.011f*v);},lower);
                curved(9,[&](float u,float v){return vent(u,a+.127f,.004f+.011f*v);},paint);
            }
            for(int j:{0,1}){
                auto rolled=[&](float u,float v){
                    return vent(j+(j?1:-1)*.086f*sin(1.54f*v),u,-.009f+.028f*cos(1.54f*v));
                };
                grid(9,5,rolled,paint);
                curved(9,[&](float u,float v){return vent(j,u,.019f-.016f*v);},liner);
                curved(9,[&](float u,float v){return vent(u,j+(j?1:-1)*.044f*v,.005f-.014f*v);},lower);
                if(near)stroke(8,[&](float u){return rolled(u,.11f);},.0016f,paint);
            }
        }else{
            auto vent=[&](float u,float v,float d){
                float e=1-.59f*v*v;return flank(h,.676f+.131f*e*u+.063f*v,.256f+.243f*v,.004f+d);
            };
            grid(7,8,[&](float u,float v){return vent(u,v,.004f);},grille);
            for(int k=0;k<2;k++)curved(9,[&](float u,float v){return vent(k*.319f+.286f+.115f*v,u,.003f+.008f*v);},black);
            for(int j:{0,1}){
                grid(9,5,[&](float u,float v){
                    return vent(j+(j?1:-1)*.141f*sin(1.54f*v),u,-.005f+.019f*cos(1.54f*v));
                },paint);
                curved(9,[&](float u,float v){return vent(j,u,.014f-.012f*v);},liner);
            }
            curved(9,[&](float u,float v){return vent(u,1-v*.051f,.005f+.008f*v);},paint);
        }
        if(h==1){
            float z=red?-1.522f:-1.590f;
            stroke(24,[&](float t){return flank(h,z+.079f*cos(TAU*t),.647f+.064f*sin(TAU*t),.002f);},.0021f,seam);
        }
        if(!far){
            float r=red?.091f:.084f;
            V p=cover(h*.669f,-1.717f,.013f);
            if(h<0){
                rod(p-oy*.017f,p+oy*.021f,.014f,black,7);
                rod(p,p+V(h*.015f,r*2.52f,-.073f),.0022f,trim);
            }
        }
    }
}

inline bool wheelMat(const Mat& m){return m.tag==TREAD||m.tag==CARCASS||m.tag==RIM||m.tag==ROTOR||m.tag==DISK;}
inline V previous(const Scene& s,int obj,V p,const Mat& m){
    if(obj<1||obj>2)return p;
    const Car& c=s.car[obj-1];const Car& q=s.prevCar[obj-1];
    V here=c.local(p);
    if(wheelMat(m)){
        bool red=c.red;
        V center={sign1(here.x)*(red?.758f:.747f),red?.315f:.305f,sign1(here.z)*(red?1.22f:1.20f)};
        V v=Ry(here-center,here.z>0?-c.steer:0.f);
        if(m.tag!=DISK)v=Rx(v,q.spin-c.spin);
        return q.point(center+Ry(v,here.z>0?q.steer:0.f));
    }
    return q.point(bodyDirection(q,bodyLocal(c,here)));
}
inline uint32_t bits(int x,int y,uint32_t seed=119){return hash32(uint32_t(x)*0xb5297a4du+uint32_t(y)*0x68e31da4u+seed);}
inline float unorm(uint32_t x){return float(x>>8)*0x1p-24f;}
inline float pepper(float a,float b){return unorm(bits(int(std::floor(a)),int(std::floor(b))));}
inline float grain(float x,float y){
    int a=int(std::floor(x)),b=int(std::floor(y));float k=x-a,j=y-b;
    k=k*k*(3-2*k);j=j*j*(3-2*j);
    auto val=[](int a,int b){return unorm(bits(a,b));};
    return ler(ler(val(a,b),val(a+1,b),k),ler(val(a,b+1),val(a+1,b+1),k),j);
}
struct Speck {
    float x,y,r,mask,seed;
    Speck(float u,float v,float scale,float ratio,float pix,uint32_t salt){
        u*=scale;v*=scale*ratio;
        int i=int(std::floor(u)),j=int(std::floor(v));
        uint32_t h=bits(i,j,salt);
        seed=float(h&511)*(.0019569472f);
        r=.037f+.176f*sq(float((h>>9)&127)/127.f);
        x=u-i-(.217f+.566f*float((h>>16)&255)/255);
        y=v-j-(.217f+.566f*float(h>>24)/255);
        float d2=x*x+y*y,z=max(.0013f,scale*pix*r);
        mask=sm(r*r+z,r*r-z,d2);
    }
};
inline float triWave(float x){return 2.f*abs(frac(x)-.5f);}
inline float visorHit(V origin,V ray,V center,V r){
    V a=(origin-center)/r,b=ray/r;float u=dot(b,b),v=dot(a,b),q=dot(a,a)-1,disc=v*v-u*q;
    if(disc<=0)return 1e6f;
    float t=(-v-sqrt(disc))/u;return t>0?t:1e6f;
}
inline void cabinSurface(const Scene& s,const Car& c,V p,V Veye,Mat& m){
    // Trace the short refracted view into the dark cockpit in vehicle space.
    // The visors are deliberately stronger than the faces behind them.
    V r=-Veye;
    float dz=c.red?-.186f:-.042f;
    m.base=V(.007f,.012f,.016f);
    float dash=(.767f-p.y)/min(r.y,-.0001f);
    V at=p+r*dash;
    if(r.y<0&&dash>0&&abs(at.x)<.755f&&abs(at.z)<.94f){
        m.base=V(.021f,.026f,.027f)*(at.z>dz+.32f?1.03f:.49f);
        float hood=bell((at.z-dz-.421f)/.113f)*bell((at.x-.353f)/.167f);
        m.base*=1-.56f*hood;
        if(m.tag==SIDEGLASS&&at.z>dz+.27f&&at.z<dz+.52f&&abs(at.x-.352f)<.14f)
            m.emit+=V(.008f,.004f,.0012f)*hood;
    }
    float near=6.f;
    for(int h:{-1,1}){
        V center(h*.355f,.834f,dz-.226f);
        float k=visorHit(p,r,center,{.215f,.296f,.10f});
        if(k<near){
            V q=p+r*k-center;
            float pipe=.34f*sm(.103f,.14f,abs(q.x))+.18f*sm(.14f,.16f,q.y);
            m.base=V(.016f,.018f,.020f)*(1+pipe);
            if(abs(q.x)<.115f&&q.y>.143f&&q.y<.16f)m.base*=.32f;
            near=k;
        }
    }
    V head(.348f+.022f*c.steer-.183f*c.roll,(c.red?.977f:.993f)+std::min(.017f,abs(c.pitch)*.35f),dz+.022f*c.brake);
    V size(.118f,.147f,.146f);
    float d=visorHit(p,r,head,size);
    // Passenger harness slots and the bolsters are outlined by the opposite window.
    for(int h:{-1,1}){
        V seat(h*.355f,.897f,dz-.218f);
        for(int side:{-1,1}){
            V bolster=seat+V(.144f*side,-.039f,.044f);
            float depth=visorHit(p,r,bolster,{.067f,.124f,.071f});
            if(depth<near){
                V q=p+r*depth-bolster;
                m.base=V(.020f,.023f,.024f)*(1+.48f*sm(-.054f,.004f,side*q.x));
                if(abs(q.x+side*.054f)<.0055f)m.base=V(.047f,.043f,.040f);
                near=depth;
            }
        }
    }
    for(int h:{-1,1}){
        V shoulder=head+V(.125f*h,-.167f,.016f);
        float depth=visorHit(p,r,shoulder,{.098f,.088f,.172f});
        if(depth<near){
            V q=p+r*depth-shoulder;
            m.base=V(.019f,.021f,.022f);
            if(abs(q.x+h*.033f)<.030f)m.base=c.red?V(.051f,.021f,.019f):V(.026f,.030f,.032f);
            near=depth;
        }
    }
    if(d<near){
        V q=Ry((p+r*d-head)/size,-c.steer*.71f+(c.red?.078f:-.046f));
        q=Rx(q,c.red?-.052f:.021f);
        float e=sm(-.46f,.78f,q.y-.48f*q.x);
        m.base=V(.035f,.042f,.048f)*(.29f+e*.89f);
        if(q.z>.20f&&abs(q.y-.103f+.105f*q.z)<.246f){
            V tint=c.red?V(.048f,.068f,.082f):V(.063f,.073f,.102f);
            m.base=V(.004f,.008f,.013f)+tint*bell((q.y-.066f+(c.red?.164f:.078f)*q.x)*33.f);
            float b=bell((q.y+.089f+.215f*q.x)*27.f)*bell((q.x-.374f)*11);
            m.emit+=V(.096f,.042f,.017f)*b;
        }
        if(q.z>.54f&&q.y<-.48f&&q.y>-.62f&&abs(q.x)<.375f)m.base*=.144f+.53f*triWave(q.x*10);
        if(abs(q.x)>.952f&&abs(q.y)<.205f)m.base*=2.4f;
        near=d;
    }
    V hub(.354f,.769f,dz+.384f);V axis(0,.423f,-.906f),up(0,.906f,.423f);
    float lock=7.4f*c.steer;
    float align=dot(r,axis);
    if(abs(align)>.005f){
        float u=dot(hub-p,axis)/align;
        if(u>0&&u<near){V q=p+r*u-hub; float rad=len(q);
            float spoke=q.x*sin(lock)+dot(up,q)*cos(lock);
            if(abs(rad-.169f)<.012f||rad<.054f||(rad<.166f&&abs(spoke+.024f)<.017f)){
                m.base=V(.008f,.011f,.013f);near=u;
            }
        }
    }
    // A near-black cuff and glove curl round the rim in the same rotated plane.
    // Through the side window this breaks the clean circle into a held wheel.
    if(m.tag!=REARGLASS)for(int h:{-1,1}){
        float a=h*(c.red?1.305f:1.433f)+lock;
        V A=ox*sin(a)+up*cos(a),B=ox*cos(a)-up*sin(a);
        V grip=hub+A*.169f+axis*.004f;
        V v=p-grip;
        V o(dot(v,A),dot(v,B),dot(v,axis)),dir(dot(r,A),dot(r,B),dot(r,axis));
        float z=visorHit(o,dir,V(),{.033f,.058f,.042f});
        if(z<near){
            V q=o+dir*z;
            float knuckle=sm(-.017f,.031f,q.x)*sm(.050f,.028f,abs(q.y));
            float seam=bell((q.x-.016f+q.z*.33f)/.0028f);
            m.base=V(.012f,.014f,.016f)*(1+knuckle*.81f+seam*.58f);
            near=z;
        }
        V elbow=head+V(h*.172f,-.282f,.153f);
        V mid=(elbow+grip)*.5f,C=safe(grip-elbow,oz),D=safe(cross(oy,C),ox),E=cross(C,D);
        v=p-mid;
        V arm(dot(v,D),dot(v,E),dot(v,C)),along(dot(r,D),dot(r,E),dot(r,C));
        float l=.5f*len(grip-elbow);
        float d=visorHit(arm,along,V(),{.044f,.052f,l+.021f});
        if(d<near){
            V q=arm+along*d;
            m.base=V(.015f,.017f,.019f)*(1+.48f*sm(.001f,.045f,q.y));
            if(abs(q.z-l+.057f)<.004f)m.base*=1.84f;
            near=d;
        }
    }
}
// The maker's shallow moulded sidewall copy is cut on a cylindrical die.
// A few single-line glyphs are enough for both tyre codes and the radial marking.
struct GlyphCut {
    float x,y,dist=1,dx=0,dy=0;
    void cut(float a,float b,float c,float d){
        float u=x-a,v=y-b,h=c-a,k=d-b;
        float t=sat((u*h+v*k)/(h*h+k*k));
        float i=u-h*t,j=v-k*t,q=i*i+j*j;
        if(q<dist){dist=q;dx=i;dy=j;}
    }
    void shape(char ch){
        auto path=[&](std::initializer_list<std::pair<float,float>> p){
            auto a=p.begin();for(auto b=a+1;b<p.end();b++,a++)cut(a->first,a->second,b->first,b->second);
        };
        switch(ch){
          case 'R':path({{0,0},{0,1},{.58f,1},{.75f,.89f},{.75f,.67f},{.57f,.53f},{0,.53f}});cut(.31f,.53f,.78f,0);break;
          case 'A':path({{0,0},{.306f,1},{.438f,1},{.769f,0}});cut(.14f,.328f,.63f,.328f);break;
          case 'D':path({{0,0},{0,1},{.49f,1},{.73f,.82f},{.73f,.21f},{.53f,0},{0,0}});break;
          case 'I':cut(.349f,0,.349f,1);break;
          case 'L':path({{0,1},{0,0},{.75f,0}});break;
          case 'S':path({{.73f,.938f},{.58f,1},{.16f,1},{0,.851f},{0,.679f},{.166f,.534f},{.59f,.488f},{.739f,.389f},{.739f,.144f},{.57f,0},{.14f,0},{0,.114f}});break;
          case 'P':path({{0,0},{0,1},{.58f,1},{.75f,.85f},{.75f,.67f},{.57f,.49f},{0,.49f}});break;
          case 'O':case '0':path({{.15f,0},{0,.172f},{0,.837f},{.162f,1},{.58f,1},{.745f,.836f},{.745f,.179f},{.567f,0},{.15f,0}});break;
          case 'T':cut(0,1,.78f,1);cut(.39f,1,.39f,0);break;
          case 'Z':path({{.013f,.982f},{.729f,.982f},{0,.012f},{.76f,.012f}});break;
          case '/':cut(.0f,-.10f,.74f,1.08f);break;
          case '1':path({{0,.79f},{.36f,.99f},{.36f,0}});break;
          case '2':path({{0,.841f},{.16f,1},{.56f,1},{.75f,.86f},{.75f,.683f},{0,.156f},{0,0},{.767f,0}});break;
          case '3':path({{.009f,.909f},{.133f,1},{.705f,1},{.705f,.91f},{.283f,.56f},{.555f,.56f},{.742f,.417f},{.742f,.147f},{.548f,0},{.157f,0},{.012f,.128f}});break;
          case '4':path({{.57f,0},{.57f,1},{.48f,1},{0,.429f},{0,.35f},{.774f,.35f}});break;
          case '5':path({{.71f,1},{.073f,1},{.027f,.531f},{.56f,.531f},{.736f,.399f},{.736f,.143f},{.561f,0},{.16f,0},{.008f,.127f}});break;
          case '6':path({{.72f,.92f},{.56f,1},{.15f,1},{0,.8f},{0,.12f},{.13f,0},{.6f,0},{.742f,.16f},{.742f,.405f},{.59f,.51f},{.15f,.51f},{.01f,.42f}});break;
          case '7':path({{0,1},{.768f,1},{.294f,0}});break;
        }
    }
};
inline void sidewallCode(const Car& c,V p,float pix,float r,float rim,float turns,bool fore,Mat& m,V& n){
    float step=.0217f;
    float scale=TAU*(rim+.045f)/step;
    float t=frac(turns+.031f);
    bool brand=t<.5f;
    float u=(brand?t:t-.5f)*scale;
    float v=(r-rim-(brand?.031f:.034f))/(brand?.025f:.021f);
    if(u<-.16f||u>13.91f||v<-.137f||v>1.147f)return;
    const char* txt=brand?"SPORT  RADIAL ":
        (c.red?(fore?"225/45 ZR17   ":"255/40 ZR17   "):(fore?"215/45 ZR16   ":"235/45 ZR16   "));
    float coord=u+.099f-.125f*(v-.5f);
    int k=int(std::floor(coord));
    if(k<0||k>=14||txt[k]==' ')return;
    GlyphCut letter{coord-k-.099f,v};letter.shape(txt[k]);
    float d=sqrt(letter.dist);
    float radius=brand?.083f:.067f,soft=max(.024f,pix/step);
    float raised=sm(radius+soft,radius-soft,d);
    float rimlet=bell((d-radius)/max(.023f,soft));
    float sign=sign1(p.x);
    V basis=V(0,p.y,p.z)/max(.01f,r);
    V tangent=V(0,-basis.z,basis.y)*sign;
    V dn=tangent*letter.dx+basis*letter.dy;
    float q=sm(.0047f,.0013f,pix);
    n=safe(n+c.dir(Ry(dn,fore?c.steer:0))*(rimlet*.188f*q/max(.014f,d)),n);
    m.base*=1+raised*.271f;m.rough+=.041f*raised;
}
inline void wheelSurface(const Car& c,V local,float pix,Mat& m,V& n){
    bool red=c.red,h=local.x>0,fore=local.z>0;
    float x=red?.758f:.747f,y=red?.315f:.305f,z=red?1.22f:1.2f;
    V center((h?1:-1)*x,y,(fore?1:-1)*z);
    V p=Ry(local-center,fore?-c.steer:0);
    float r=sqrt(p.y*p.y+p.z*p.z);
    if(m.tag==RIM){
        if(pix<.004f){
            float a=pepper((r+p.x*.41f)*891,p.z*861+p.y*1301);
            float lathe=triWave(r*623.f);
            m.base*=.81f+.22f*a+.13f*lathe;m.rough+=.077f*(a-.38f)+sm(3,18,c.speed)*sm(.131f,.209f,r)*.065f;
        }
        m.base*=.62f+.38f*sm(.006f,.22f,r);return;
    }
    float spin=c.spin;
    float th=std::atan2(p.z,p.y);
    if(m.tag==DISK||m.tag==ROTOR){
        if(pix<.004f){
            float groove=.74f+.26f*triWave(r*441.3f);
            float b=triWave((th-spin)*(24/TAU)+.57f*triWave(r*37));
            if(r>.096f&&b<.16f&&triWave(r*82)<.28f)groove*=.11f;
            m.base*=groove;
        }
        return;
    }
    float arc=(th-spin)*(.316f);
    float roll=(th-spin)*(1/TAU);
    float ax=p.x;
    if(m.tag==TREAD){
        // Four circumferential drainage channels and the little chevrons feeding them.
        float t=ax/(red?(fore?.1125f:.1265f):(fore?.1075f:.1175f));
        float u=roll*73+.82f*abs(t)+.48f*sm(.42f,.93f,abs(t))+.378f*(t>0);
        float path=abs(t);
        float d=min(abs(path-.204f),abs(path-.609f));
        float b=triWave(u);
        float circum=sm(.056f,.025f,d);
        float transverse=sm(.228f,.069f,b)*sm(.00f,.067f,path)*sm(1.f,.82f,path);
        float sipe=sm(.18f,.048f,triWave(u*2+.23f))*sm(.36f,.576f,path);
        float groove=1-.88f*max(circum,max(transverse,.59f*sipe));
        m.base*=groove;m.coat*=.40f+.72f*groove;
        if(pix<.004f){
            float edge=sm(.052f,.008f,abs(d-.041f))*sign1(frac(path*2.44f)-.45f);
            V along=V(0,-p.z,p.y)/max(.2f,r);
            float slit=sm(.25f,.124f,b)*sign1(frac(u)-.5f);
            n=norm(n+c.dir(Ry(ox*(.232f*edge*sign1(t))+along*(.216f*slit),fore?c.steer:0)));
        }
    }else{
        float rim=red?.222f:.208f;
        float v=(r-rim)/.081f;
        float band=sm(.07f,.37f,v)*sm(1.0f,.73f,v);
        float t=frac(roll*2);
        float rib=triWave(roll*264.f);
        float mold=(.82f+.2f*band)*(.83f+.17f*triWave((r-rim)*86));
        if(t>.27f&&t<.92f&&band>.72f)mold+=.16f*sm(.39f,.096f,rib);
        if(pix<.0045f && abs(p.x)>.072f)
            sidewallCode(c,p,pix,r,rim,(h?1.f:-1.f)*roll,fore,m,n);
        m.base*=mold;
    }
    if(pix<.004f){
        float n0=pepper(arc*574,r*845+ax*551);
        m.rough+=.109f*(n0-.5f);m.base*=.82f+.283f*n0;
    }
}

inline void surface(const Scene& s,const Hit& hit,Mat& m,V& n){
    const Car& c=s.car[hit.object-1];V local=c.local(hit.p);
    float pix=max(.00001f,hit.pixel);
    if(wheelMat(m)){wheelSurface(c,local,pix,m,n);return;}
    if(!m.tag)return;
    V p=bodyLocal(c,local),N=bodyLocal(c,c.localDir(n));
    float ax=abs(N.x),ay=abs(N.y),az=abs(N.z);
    bool side=ax>ay&&ax>az,top=ay>ax&&ay>az;
    float u=side?p.z:p.x,v=top?p.z:p.y;
    V U=side?oz:ox,W=top?oz:oy;
    bool glassy=m.tag==WINDSCREEN||m.tag==REARGLASS||m.tag==SIDEGLASS;
    if(m.tag==WINDSCREEN||m.tag==REARGLASS){
        U=ox;W=V(0,.471f,m.tag==WINDSCREEN?-.882f:.882f);
        u=dot(p,U);v=dot(p,W);top=true;
    }else if(m.tag==SIDEGLASS){
        U=oz;W=V(-.305f*sign1(p.x),.952f,0);
        u=dot(p,U);v=dot(p,W);
    }
    if(m.tag==SIDEGLASS){
        // The sheet is rolled in one direction. Keep the normal continuous
        // across the point where the cant rail turns into the A pillar.
        float back=sm(-.44f,-1.27f,p.z);
        float slope=(c.red?.386f:.355f)+(c.red?.173f:.128f)*sm(.738f,1.114f,p.y);
        float longitudinal=.034f+.043f*p.z-.201f*back;
        V shell=safe(V(sign1(p.x),slope-.043f*back,longitudinal));
        if(dot(shell,N)<0)shell=-shell;
        N=safe(mix(shell,N,.13f));
        n=c.dir(bodyDirection(c,N));
    }
    if(glassy)cabinSurface(s,c,p,bodyLocal(c,c.localDir(hit.view)),m);
    if(glassy){
        // The second reflection off the laminated screen shows slits of steel
        // sky and vertical cedar trunks sweeping above the dark interior.
        V ray=n*(2*dot(n,hit.view))-hit.view;
        float vx=dot(ray,hit.r),vz=dot(ray,hit.f),vy=dot(ray,c.u);
        float wall=(4.58f-sign1(vx)*hit.x)/max(.127f,abs(vx));
        float arc=hit.station+wall*vz,high=p.y+wall*vy;
        float drift=arc+.044f*high;
        float low=grain(.216f*drift,.122f*high);
        float canopy=sm(.19f,.725f,.67f*low+.33f*grain(.817f*arc,high*.383f))*
                     sm(.63f,2.01f,high);
        float stems=triWave(.427f*drift+.064f*low);
        float thickness=.072f+.15f*sm(15.f,3.f,high);
        float gap=sm(.009f,thickness,stems)*(.326f+.674f*sm(.0f,.35f,triWave(.286f*drift+.157f*low)));
        float strength=.84f+.63f*sq(1-sat(dot(n,hit.view)));
        float ribbon=bell((vy-.39f+.027f*vx)*17.f);
        float bar=bell((high-.658f)/.057f)+.39f*bell((high-.863f)/.037f);
        m.emit+=V(.010f,.019f,.032f)*(strength*((.12f+.973f*gap)*canopy*(.49f+.79f*ribbon)+bar*.49f));
        m.rough*=.818f;m.metal*=.57f;
    }
    if(c.red && m.tag==REARGLASS && pix<.007f){
        float w=(p.z+.846f-.332f*p.x*p.x)/.060f;
        float stripe=max(0.f,1-abs(frac(w)-.5f)*.06f/max(.00036f,pix));
        float amount=stripe*min(1.f,.00079f/pix)*sm(.588f,.561f,abs(p.x))*sm(-.922f,-1.03f,p.z)*sm(-1.656f,-1.52f,p.z);
        m.base=mix(m.base,V(.065f,.046f,.026f),amount*.9f);m.rough+=amount*.055f;
    }
    bool taillight=m.tag==RED_TAIL||m.tag==WHITE_TAIL;
    if(taillight){
        float x=abs(p.x),dx=x-(x>.56f?(c.red?.667f:.664f):(c.red?.454f:.453f));
        float dy=p.y-(c.red?(x>.56f?.646f:.643f):.632f);
        float rr=sqrt(dx*dx+dy*dy);
        float shape;
        if(c.red){
            float a=std::atan2(dy,dx)/TAU;
            float ring=sm(.043f,.064f,rr);
            float optics=sm(.0059f,.0012f,pix);
            shape=.69f+.335f*ring+.33f*bell((rr-.071f)/.015f);
            shape*=1+optics*(.58f*(triWave(68*a)-.5f)+.53f*(triWave(rr*248.f)-.5f));
            shape+=.56f*bell((rr-.070f)/.0031f);
            shape*=.843f+.238f*triWave(8*a+.15f);
            shape+=.46f*bell((dy+.020f)/.037f)*bell((dx+.061f)/.031f);
            shape+=.75f*bell((rr-.029f)/.0032f)+1.47f*bell(dx/.011f)*bell(dy/.011f);
            m.rough=.132f+.112f*triWave(rr*139.f);
        }else{
            float cut=sm(.012f,.006f,abs(dx)-.082f)*sm(.018f,.008f,abs(dy)-.067f);
            float optics=sm(.006f,.0014f,pix);
            float lens=.483f*triWave(dx*108.8f)+.312f*triWave(dy*84.7f);
            shape=(.814f+.47f*optics*lens)*(.66f+.769f*bell(dx/.074f)*bell(dy/.074f));
            shape+=.416f*bell((dx-.042f)/.026f)*bell((dy+.025f)/.035f);
            shape*=.47f+.53f*cut;
        }
        float fleck=sm(.581f,.819f,grain(p.x*147.f,p.y*169.f))*sm(.0057f,.0012f,pix);
        shape*=1-.553f*fleck;
        m.emit*=shape;
        m.emit+=V(.019f,.0054f,.0022f)*sq(min(1.4f,shape))*max(0.f,m.emit.x-1.1f);
    }else if(m.tag==FACE){
        // Tracking the housing back to its deployed coordinates keeps the square
        // Fresnel flutes, shield and prismatic foot attached during the final nod.
        V pivot(sign1(p.x)*(c.red?.586f:.582f),c.red?.691f:.683f,c.red?1.512f:1.537f);
        V q=pivot+Rx(p-pivot,-(1-c.pop)*(c.red?.471f:.529f));
        float dx=abs(q.x)-(c.red?.586f:.582f),dy=q.y-(c.red?.674f:.681f);
        float radial=sqrt(sq(dx/.122f)+sq(dy/.081f));
        float fluting=.389f*triWave(dx*106)+.194f*triWave(dy*101);
        float zone=.095f+fluting+.961f*bell(dx/.071f)*bell(dy/.062f);
        float aperture=sm(1.26f,.77f,radial);
        float flux=(.25f+.75f*aperture)*zone;
        float foil=.18f+.727f*triWave(3.31f*radial+1.22f*dx)+.231f*triWave(dy*138);
        float cap=sm(.023f,.016f,sqrt(sq(dx)+sq(dy+.002f)));
        foil=ler(foil,.112f+.441f*triWave(dx*24.7f),cap);
        m.emit*=flux*(.726f+.43f*triWave(dy*128));
        m.base*=.146f+.52f*foil+.2f*fluting;
        m.metal=.635f;m.rough=.165f+.118f*triWave(dx*123);m.coat=.88f;
        n=safe(n+c.r*((triWave(dx*92)-.5f)*.128f)+c.u*((triWave(dy*159)-.5f)*.081f),n);
    }else if(m.tag==PARK){
        m.emit*=.62f+.67f*triWave(u*122)+.36f*triWave(v*131);
    }else if(m.tag==GRILL){
        if(p.z>1.71f){
            // Expanded aluminium screen. Two staggered triangular lattices give
            // the true hexagonal Voronoi cell, a wet chamfer and a recessed wall
            // with view-dependent parallax in front of the radiator core.
            float pitch=c.red?.023f:.021f;
            float hx=p.x/pitch,hy=(p.y-.004f)/pitch;
            constexpr float rt=1.732050808f;
            float x0=rt*(frac(hx/rt+.5f)-.5f),y0=frac(hy+.5f)-.5f;
            float x1=x0-sign1(x0)*.8660254f,y1=y0-sign1(y0)*.5f;
            bool alt=x1*x1+y1*y1<x0*x0+y0*y0;
            float a=alt?x1:x0,b=alt?y1:y0;
            float bevel=.8660254f*abs(a)+.5f*abs(b);
            bool diagonal=bevel>abs(b);
            float e=.5f-max(bevel,abs(b));
            V outward=diagonal?V(.8660254f*sign1(a),.5f*sign1(b),0):V(0,sign1(b),0);
            float aa=std::clamp(pix*.524f/pitch,.009f,.36f);
            float face=sm(.053f+aa,.053f-aa,e);
            float ridged=sm(.0115f,.004f,pix);
            V view=bodyLocal(c,c.localDir(hit.view));
            float z=.379f/max(.19f,abs(view.z));
            float backX=a-view.x*z,backY=b-view.y*z;
            float wall=sm(.424f-aa,.456f+aa,max(.8660254f*abs(backX)+.5f*abs(backY),abs(backY)));
            float cells=ler(.187f,face,ridged);
            float light=sm(-.89f,.8f,-outward.y);
            float rib=sm(.31f,.056f,triWave(146.f*p.y))*sm(.006f,.0018f,pix);
            V radiator=V(.0018f,.0020f,.0026f)+V(.007f,.009f,.012f)*rib;
            V lining=V(.011f,.013f,.014f)*(.733f+.44f*light);
            V finish=V(.127f,.133f,.147f)*(.365f+1.08f*light);
            m.base=mix(mix(radiator,lining,wall),finish,cells);
            m.metal=.31f+.394f*cells;
            m.rough=.715f-.481f*cells;
            m.coat=.076f+.48f*cells;
            V toEye=outward-N*dot(N,outward);
            V rolled=safe(N-toEye*((.52f+.35f*sm(.0f,.042f,e))*face*ridged));
            n=c.dir(bodyDirection(c,rolled));
        }else{
            float a=triWave(u*121+v*84),b=triWave(u*121-v*84);
            m.base*=pix<.005f?((a<.13f||b<.15f)?1.345f:.126f):.31f;
        }
        return;
    }else if(m.tag==PIPE){
        float axis=c.red?.538f:-.552f;
        float a=p.z+(c.red?2.202f:2.170f)-.007f*sign1(p.x-axis);
        float tempered=bell((a-.026f)/.022f);
        float bronze=bell((a-.069f)/.033f);
        float edge=sm(.133f,.024f,a);
        m.base*=mix(V(.813f,.718f,.607f),V(1.04f,1.02f,.96f),edge);
        m.base*=V(1)-V(.24f,.239f,.029f)*tempered-V(.05f,.17f,.346f)*bronze;
        m.base*=.65f+.25f*sm(.127f,.244f,p.y)+.116f*triWave(a*818);
        m.rough+=.071f*triWave(a*1044)+sm(.116f,.27f,a)*.071f;
    }else if(m.tag==OUTLET){
        float d=p.z+(c.red?2.202f:2.170f);
        m.base*=.019f+.084f*triWave(p.z*214);
        m.rough=.971f;m.coat=.0f;m.metal=0;
        if(!c.red){
            float fire=sm(26.764f,26.813f,s.time)*sm(26.969f,26.813f,s.time);
            m.emit+=V(.021f,.082f,.254f)*fire*sm(.122f,.023f,d);
        }
        return;
    }
    else if(m.tag==HOT||m.tag==BADGE)return;
    if(m.tag==BODY){
        // Warm bounced road dirt and occlusion where a tire disappears into its arch.
        float dz=abs(abs(p.z)-(c.red?1.22f:1.2f)),dy=p.y-(c.red?.315f:.305f);
        float r=sqrt(sq(dz)+sq(max(0.f,dy)));
        float l=sm(.65f,.841f,abs(p.x))*sm(.45f,.35f,r);
        m.base*=1.f-.12f*l;
        m.base*=.77f+.23f*sm(.136f,.5f,p.y);
    }
    if(pix>.010f)return;
    float dust=(.065f+.935f*sm(.67f,.138f,p.y))*(1-.6f*ay);
    if(taillight||m.tag==PLATE)dust+=.186f;
    if(glassy)dust*=.145f;
    if(dust>.08f){
        float cloud=grain(17*u+8*v,23*v+7*u);
        // A drifting fan of iron dust and fine grit follows the trailing edge
        // of each tyre. Capillary streaks below the fascia break up its deposit.
        if(m.tag==BODY||taillight||m.tag==PLATE||m.tag==BLACKGLASS){
            float rear=sm(-1.62f,-2.f,p.z);
            float d=p.z<-.88f?(-1.227f-p.z):(1.227f-p.z);
            float fan=sm(.238f,.512f,d)*sm(2.31f,1.08f,d)*sm(.53f+.18f*d,.193f,p.y)*sm(.68f,.87f,abs(p.x));
            float field=sm(.07f,.66f,abs(p.x))*rear;
            float accumulated=(.76f*fan+.53f*field)*(.41f+.67f*cloud);
            float run=grain(46*u+24*v,17.f*v-1.9f*u);
            accumulated*=.4f+.94f*run;
            m.base=mix(m.base,V(.055f,.041f,.031f),sat(accumulated*.276f));
            m.coat*=1.f-.234f*accumulated;
            m.rough+=.096f*accumulated;
            if(pix<.0045f&&accumulated>.059f){
                Speck grit(u+.58f*v+cloud*.023f,v+.019f*run,83.7f,.823f,pix,4712);
                float strike=grit.mask*sat(2.19f*accumulated)*sm(.23f,.55f,grit.seed);
                m.base=mix(m.base,V(.032f,.022f,.014f),.94f*strike);
                m.emit*=1-.966f*strike;
                m.rough+=.163f*strike;
            }
        }
        float scatter=pepper(u*331,v*451);
        float mud=dust*(.076f+.18f*cloud+.143f*sm(.66f,.89f,scatter));
        m.base=mix(m.base,V(.112f,.09f,.073f),mud*.72f);
        m.rough+=mud*.291f;m.coat*=1.f-mud*.46f;
        if(pix<.0039f){
            Speck chip(u+.16f*v,v,116,.93f,pix,6743);
            float amount=min(1.f,dust*3.8f)*chip.mask;
            m.base=mix(m.base,V(.095f,.076f,.059f),amount*.77f);
            m.emit*=1-.985f*amount;
        }
    }
    if(pix>.0046f)return;
    float wipe=0;
    if(m.tag==WINDSCREEN){
        float t=sat((p.y-.736f)/.428f);
        float q=p.x/ler(c.red?.764f:.774f,c.red?.565f:.593f,t);
        for(int k:{-1,1}){
            float dx=((k>0?.672f:-.177f)-q)/.712f,dy=(t-.023f)/.711f;
            float rr=dx*dx+dy*dy;
            float edge=sm(1.40f,1.24f,rr)*sm(.005f,.046f,rr)*sm(-.01f,.027f,dx-.43f*dy)*sm(-.01f,.014f,dy);
            wipe=max(wipe,edge);
        }
        wipe*=1-sm(87+float(!c.red)*1.67f,95.f,s.time)*.68f;
    }
    float gust=c.station*(glassy?.00067f:.000284f),drop=s.time*(glassy?.0039f:.0014f);
    if(side)u+=gust;
    if(top)v+=gust*(m.tag==WINDSCREEN?-1.f:1.f);else v+=drop;
    // Break up the field with the channels left by larger, coalescing drops.
    float scale=glassy?89.f:125.f;
    float channels=grain(u*19.3f+v*.779f,v*8.67f+u*3.31f);
    u+=(channels-.5f)*.008f;
    v+=(channels-.5f)*.006f;
    Speck bead(u+.236f*v,v,scale,top?.865f:.679f,pix,1594);
    float amp=bead.mask*sm(.0047f,.00091f,pix)*(1-.918f*wipe)*sm(.123f,.417f,channels);
    if(amp>.0004f){
        float d=max(bead.r,.026f);
        V dv=U*(bead.x/d)+W*(.832f*bead.y/d);
        V dn=dv-N*dot(dv,N);
        n=safe(n+c.dir(bodyDirection(c,dn))*(amp*.85f),n);
        m.rough=ler(m.rough,.079f,amp*.91f);m.coat=ler(m.coat,1.f,amp);
        m.base*=1-.32f*amp;
        if(taillight)m.emit*=1-amp*.54f;
        float flare=bell((bead.x/d+.16f)*3.5f)*bell((bead.y/d-.427f)*4.2f);
        m.emit+=V(.157f,.268f,.409f)*(flare*amp);
    }
    // A sparse second field of large drops has a thin tail bent by the slipstream.
    if((glassy||m.tag==BODY||taillight||m.tag==BLACKGLASS)&&pix<.0036f){
        float a=u+.329f*v+gust*.47f,b=v+(top?.01f:drop*.82f);
        Speck lobe(a,b,48.f,.605f,pix,0x7322);
        if(lobe.seed>.691f){
            float f=sm(.0036f,.0012f,pix)*(1-.96f*wipe);
            float r=max(.041f,lobe.r),dx=lobe.x/r,dy=lobe.y/r;
            float smear=bell((dx+.134f*dy)*4.1f)*sm(3.95f,.4f,dy)*sm(.15f,.94f,dy);
            float mask=f*(.44f*smear+lobe.mask);
            if(mask>.00045f){
                V dv=U*dx+W*(.519f*dy);
                V dn=dv-N*dot(dv,N);
                n=safe(n+c.dir(bodyDirection(c,dn))*(mask*.795f),n);
                m.rough=ler(m.rough,.083f,sat(mask));m.coat=ler(m.coat,1.f,sat(mask));
                m.base*=1-.36f*mask;
                float rim=bell((dx*dx+dy*dy-.625f)*5.7f);
                float flare=bell((dx+.237f)*4.1f)*bell((dy-.428f)*5.8f);
                m.emit+=V(.23f,.347f,.55f)*(mask*(.141f*rim+1.43f*flare));
            }
        }
    }
    if(pix<.002f){
        float spark=pepper(1027*u,1067*v);
        m.rough+=.043f*(spark-.5f);
        if(m.tag==BODY)m.base*=.948f+.088f*spark;
    }
}
inline void Coach::finish(){
    if(!s.visible(c.point({0,.578f,0}),2.51f))return;
    shell(); daylight(); accessories(); wingwork();
    for(int h:{-1,1})for(bool fore:{false,true})wheelsAt(h,fore);
    reargroup();nosework();
}
inline void build(Scene& s){
    for(int i=0;i<2;i++){
        s.object=i+1;
        Coach coach(s,s.car[i]);coach.finish();
    }
    s.object=0;
}
} // namespace garage
