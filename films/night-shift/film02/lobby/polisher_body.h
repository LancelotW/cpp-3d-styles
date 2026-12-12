#pragma once
#include "polisher.h"
#include <array>
#include <initializer_list>
#include <utility>

namespace officina {
using std::sin;using std::cos;using std::abs;using std::min;using std::max;
using std::vector;using std::initializer_list;using automatic64::Pose;
constexpr float pi=3.14159265358979f,tau=2*pi;
constexpr V R{1,0,0},U{0,1,0},F{0,0,1};
constexpr Mat
    ox(0xA01F22,.235,.135,0,ENAMEL), wine(0x73121B,.259,.12,0,ENAMEL),
    garnet(0xB52824,.219,.09,0,ENAMEL), black(0x171818,.665,.06,0,LEATHER),
    bone(0xE9DCB9,.284,.11,0,ENAMEL), cream(0xF0E8CF,.259,.066,0,ENAMEL),
    nickel(0xE0DFD5,.167,.88,0,BRASS), chrome(0xECF0ED,.113,.94,0,BRASS),
    satin(0xB4B7B2,.288,.72,0,BRASS), zinc(0x8A8981,.344,.70,0,BRASS),
    iron(0x333A38,.367,.49,0,ENAMEL), soot(0x101415,.61,.15,0,MESH),
    graphite(0x34342F,.634,.11,0,LEATHER), aluminium(0xD7D1BC,.294,.72,0,BRASS),
    bronze(0xA56D36,.316,.71,0,BRASS), brass(0xD4A64F,.23,.76,0,BRASS),
    petrol(0x164344,.31,.24,0,ENAMEL), tobacco(0x67432F,.47,.12,0,LEATHER);
inline float rand64(unsigned k) {
    k^=k>>16;k*=0x7feb352dU;k^=k>>15;k*=0x846ca68bU;k^=k>>16;
    return (k>>8)*5.960464478e-8f;
}
inline Mat tint(Mat m,float gain) {
    auto f=[&](int b){return std::clamp(int(((m.hex>>b)&255)*gain+.5f),0,255);};
    m.hex=(f(16)<<16)|(f(8)<<8)|f(0);return m;
}
inline V basis(V n) {return abs(n.y)<.95f?norm(cross(n,U)):norm(cross(n,F));}
inline V turn(V a,float q) {return {a.x*cos(q)+a.z*sin(q),a.y,a.z*cos(q)-a.x*sin(q)};}
inline V wave(V axesA,V axesB,float q){return axesA*cos(q)+axesB*sin(q);}
inline V toV(const automatic64::Point& q){return {q.x,q.y,q.z};}
struct Ring {float d,r;Mat m;};
struct Mold {float y,rx,tail,nose;Mat m;};
struct Vertex {V p,n;};
struct Jig {
    Scene& s;
    V o,x,y,z;
    int quality;
    Jig(Scene& sc,const Pose& p,bool sprung,int q):s(sc),quality(q) {
        if(sprung) {
            o=toV(automatic64::mount(p,0,0,0));x=toV(automatic64::mount(p,1,0,0))-o;
            y=toV(automatic64::mount(p,0,1,0))-o;z=toV(automatic64::mount(p,0,0,1))-o;
        } else {
            o={p.x,0,p.z};x={cos(p.yaw),0,sin(p.yaw)};y=U;z={sin(p.yaw),0,-cos(p.yaw)};
        }
    }
    Jig(const Jig& j,V pivot,V X,V Y,V Z):s(j.s),o(j.at(pivot)),x(j.dir(X)),y(j.dir(Y)),z(j.dir(Z)),quality(j.quality){}
    V dir(V v)const{return x*v.x+y*v.y+z*v.z;}
    V at(V v)const{return o+dir(v);}
    V at(float r,float h,float f)const{return o+x*r+y*h+z*f;}
    int lod(int lo,int mid,int high)const{return quality==0?lo:(quality==1?mid:high);}
    void box(V p,V size,Mat m)const{s.oriented(at(p),x*(size.x*.5f),y*(size.y*.5f),z*(size.z*.5f),m);}
    void orient(V p,V X,V Y,V Z,Mat m)const{s.oriented(at(p),dir(X),dir(Y),dir(Z),m);}
    void rod(V a,V b,float radius,Mat m,int n=10)const{s.tube(at(a),at(b),radius,m,n);}
    void knob(V v,float r,Mat m,int n=10)const{s.ball(at(v),{r,r,r},m,n,n/2+1);}
    void tri(V a,V b,V c,Mat m)const{s.tri(at(a),at(b),at(c),m);}
    void quad(V a,V b,V c,V d,Mat m)const{s.quad(at(a),at(b),at(c),at(d),m);}
    void bar(V a,V b,float wide,float deep,V up,Mat m)const{
        V d=b-a,side=norm(cross(d,up));orient((a+b)*.5f,d*.5f,side*(wide*.5f),norm(cross(d,side))*(deep*.5f),m);
    }
    void pair(const Vertex& a,const Vertex& b,const Vertex& c,const Vertex& d,Mat m)const{
        s.smooth(a.p,b.p,d.p,a.n,b.n,d.n,m);s.smooth(d.p,b.p,c.p,d.n,b.n,c.n,m);
    }
    // Rolled or stamped section around any spindle, with an individually
    // specified finish per band. Normals follow the die through small radii.
    void spin(V base,V axis,initializer_list<Ring> tiers,int n=40)const{
        V A=norm(dir(axis)),B=basis(A),C=cross(A,B),O=at(base);
        vector<Vertex> prev(n),next(n);int k=0;
        auto first=tiers.begin();
        vector<V> radial(n);
        for(int i=0;i<n;i++)radial[i]=wave(B,C,i*tau/n);
        for(auto& t:tiers) {
            const auto &a=first[max(0,k-1)],&b=first[min((int)tiers.size()-1,k+1)];
            float vy=b.d-a.d,vr=b.r-a.r;
            float inv=1.f/sqrtf(vy*vy+vr*vr+1.e-18f);
            for(int i=0;i<n;i++){
                next[i]={O+A*t.d+radial[i]*t.r, (radial[i]*vy-A*vr)*inv};
            }
            if(k){
                for(int i=0;i<n;i++){
                    int j=i+1==n?0:i+1;
                    if(first[k-1].r<.000001f)s.smooth(prev[i].p,next[i].p,next[j].p,prev[i].n,next[i].n,next[j].n,t.m);
                    else if(t.r<.000001f)s.smooth(prev[i].p,next[i].p,prev[j].p,prev[i].n,next[i].n,prev[j].n,t.m);
                    else pair(prev[i],prev[j],next[j],next[i],t.m);
                }
            }
            ++k;prev.swap(next);
        }
    }
    // Press tool contours. Each horizontal section is a Lamé curve, with a
    // shift at the shoulder and an independent radius at each draw depth.
    static V profile(const Mold& a,float angle,float degree){
        float l=cos(angle),w=sin(angle),k=powf(powf(abs(l),degree)+powf(abs(w),degree),-1.f/degree);
        return {a.rx*l*k,a.y,(a.nose+a.tail)*.5f+(a.nose-a.tail)*.5f*w*k};
    }
    static float edge(float u,float degree){return powf(max(0.f,1-powf(abs(u),degree)),1.f/degree);}
    void stamp(initializer_list<Mold> form,float degree,int n=72,bool close=true)const{
        vector<V> row(n*form.size());
        vector<Vertex> prev(n),next(n);
        for(int i=0;i<n;i++){
            float q=i*tau/n,l=cos(q),w=sin(q),k=powf(powf(abs(l),degree)+powf(abs(w),degree),-1.f/degree);
            int j=0;for(const auto& a:form)row[n*(j++)+i]=at(a.rx*l*k,a.y,(a.nose+a.tail)*.5f+(a.nose-a.tail)*.5f*w*k);
        }
        const int size=(int)form.size();
        for(int r=0;r<size;r++) {
            auto &d=form.begin()[r];
            for(int i=0;i<n;i++){
                V v=row[min(size-1,r+1)*n+i]-row[max(0,r-1)*n+i];
                V w=row[r*n+(i+1)%n]-row[r*n+(i+n-1)%n];
                next[i]={row[r*n+i],norm(cross(w,v))};
            }
            if(r) for(int i=0;i<n;i++){
                int j=i+1==n?0:i+1;
                pair(prev[i],prev[j],next[j],next[i],d.m);
            }
            if(close&&(r==0||r==size-1)){
                V a=at(0,d.y,(d.nose+d.tail)*.5f),normal=y*(r==0?-1:1);
                for(int i=0;i<n;i++){
                    int j=i+1==n?0:i+1;s.smooth(a,next[i].p,next[j].p,normal,normal,normal,d.m);
                }
            }
            prev.swap(next);
        }
    }
    // Parallel-transported section of wire, rope, bent sheet edge or a seal.
    void cable(const V* line,int count,float radius,Mat m,int n=6,float taper=1)const{
        if(count<2)return;
        V V0=at(line[0]),axis=norm(dir(line[1]-line[0])),normal=basis(axis);
        std::array<Vertex,18> a,b; std::array<float,18> cs,sn;
        for(int i=0;i<n;i++){cs[i]=cos(tau*i/n);sn[i]=sin(tau*i/n);}
        for(int j=0;j<count;j++){
            V p=j?at(line[j]):V0;
            V tangent=norm(dir(line[min(j+1,count-1)]-line[max(0,j-1)]));
            V q=norm(cross(tangent,normal)); normal=cross(q,tangent);
            float r=radius*(1+(taper-1)*j/(count-1.f));
            for(int i=0;i<n;i++){
                V h=normal*cs[i]+q*sn[i],P=p+h*r;
                // A felt-like pressure curve tightens the stroke where
                // the fibre rolls over into the terrazzo. Even its bottom
                // half remains above the mirror plane of the floor.
                if(m.texture==BRUSH&&P.y<.0025f) {
                    float slope=std::exp(P.y/.00046f);
                    P.y=.000015f+.00046f*std::log1p(slope);
                    h.y*=(1+slope)/std::max(.012f,slope);h=norm(h);
                }
                b[i]={P,h};
            }
            Mat grade=m;
            if(m.texture==BRUSH){
                float u=(j-.5f)/(count-1.f);
                float k=1.f-.28f*std::pow(1.f-u,4.f)-.35f*std::pow(u,4.f);
                grade=tint(m,k);
            }
            if(j)for(int i=0;i<n;i++){int k=(i+1==n)?0:i+1;pair(a[i],a[k],b[k],b[i],grade);}
            a.swap(b);
        }
    }
    void wire(initializer_list<V> pts,float r,Mat m,int n=6,float taper=1)const{
        cable(pts.begin(),(int)pts.size(),r,m,n,taper);
    }
    void trace(V centre,V axis,float radius,float section,Mat m,int n=36,int k=6)const{
        V N=norm(axis),A=basis(N),B=cross(A,N);
        vector<V> path(n+1);
        for(int i=0;i<=n;i++)path[i]=centre+wave(A,B,tau*i/n)*radius;
        cable(path.data(),n+1,section,m,k);
    }
    // Slotted machine screws, including a cupped washer and a dark cut in
    // the head. The angle is kept fixed in the cast part as it turns.
    void screw(V p,V n,float r,float twist=0,Mat m=nickel,bool washer=true)const{
        V N=norm(n),a=basis(N),b=cross(a,N),edge=wave(a,b,twist);
        int k=lod(7,9,13);
        if(washer&&quality)rod(p-N*.0008f,p+N*(r*.13f),r*1.21f,iron,k);
        rod(p,p+N*(.45f*r),r,m,k);
        if(quality)orient(p+N*(.46f*r),edge*(.78f*r),cross(edge,N)*(.135f*r),N*(.04f*r),soot);
    }
};
} // namespace officina
