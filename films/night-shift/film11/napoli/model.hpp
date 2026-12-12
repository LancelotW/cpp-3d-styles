#pragma once
#include "gallery.hpp"
namespace salone {
struct SurfaceNode { V p,n; };
struct Course {float y,x,z,x0=0,z0=0;};
struct Edge {float r,y;};
// All of the room, clothes and mounts are built as solids. A brush
// has a local orientation so the small details ride their supports.
struct Brush {
    Scene& s;
    Basis b;
    Brush over(Basis h) const{return {s,b*h};}
    Brush at(V p)const{return over(moveTo(p));}
    Brush at(float x,float y,float z)const{return at({x,y,z});}
    V operator()(V p)const{return b.point(p);}
    V operator()(float x,float y,float z)const{return b.point(x,y,z);}
    void quad(V a,V c,V d,V e,Mat m)const{s.quad(b.point(a),b.point(c),b.point(d),b.point(e),m);}
    void solid(V p,V full,Mat m)const{
        s.box(b.point(p),b.r*(.5f*full.x),b.u*(.5f*full.y),b.f*(.5f*full.z),m);
    }
    void line(V a,V c,float r,Mat m,int n=8)const{s.line(b.point(a),b.point(c),r,m,n);}
    template<class F>void grid(int n,int h,Mat m,F fn)const{
        std::vector<SurfaceNode> edge(n+1);
        for(int j=0;j<=h;j++){
            SurfaceNode last,back;
            for(int i=0;i<=n;i++){
                auto q=fn(float(i)/n,float(j)/h);
                SurfaceNode node{b.point(q.p),b.dir(q.n)};
                if(i&&j)s.quad(back.p,edge[i].p,node.p,last.p,back.n,edge[i].n,node.n,last.n,m);
                back=edge[i];edge[i]=node;last=node;
            }
        }
    }
    template<class F>void fabric(int n,int h,Mat m,F fn,bool wrap=true)const{
        std::vector<V> p((n+1)*(h+1)),normal(p.size());
        for(int j=0,k=0;j<=h;j++)for(int i=0;i<=n;i++)p[k++]=b.point(fn(float(i)/n,float(j)/h));
        for(int j=0,k=0;j<=h;j++)for(int i=0;i<=n;i++){
            V du=p[k+(i<n?1:wrap?1-n:0)]-p[k-(i>0?1:wrap?1-n:0)],dv=p[k+(j<h?n+1:0)]-p[k-(j?n+1:0)];
            normal[k]=norm(cross(dv,du));
            if(i&&j){
                int a=k-n-2,d=k-1;
                s.quad(p[a],p[a+1],p[k],p[d],normal[a],normal[a+1],normal[k],normal[d],m);
            }
            k++;
        }
    }
    void ball(V p,V axes,Mat m,int n=14,int h=0)const{
        if(h<2)h=std::max(4,n/2);
        grid(n,h,m,[&](float u,float v){
            float a=u*TAU,t=(v-.5f)*PI,g=cosf(t);
            V d(cosf(a)*g,sinf(t),sinf(a)*g);
            return SurfaceNode{p+axes*d,norm(d/axes)};
        });
    }
    void bevel(V p,V size,float r,Mat m,int res=3)const{
        r=std::min({r,.499f*size.x,.499f*size.y,.499f*size.z});
        if(r<.0001f){solid(p,size,m);return;}
        V radius=size*.5f,core=radius-V(r);
        // 6 flat fields, 12 quarter cylinders and 8 octants.
        V a[3]={X,Y,Z};
        for(int i=0;i<3;i++){
            int j=(i+1)%3,k=(i+2)%3;
            V d=a[i],u=a[j],v=a[k];
            for(int xp:{-1,1}){
                V c=p+d*(radius[i]*xp);
                V x=u*core[j],y=v*core[k];
                quad(c-x-y,c+x-y,c+x+y,c-x+y,m);
                for(int yp:{-1,1}){
                    V centre=p+d*(core[i]*xp)+u*(core[j]*yp);
                    grid(res,1,m,[&](float f,float t){
                        float angle=f*1.57079633f;
                        V n=d*(xp*cosf(angle))+u*(yp*sinf(angle));
                        return SurfaceNode{centre+n*r+y*(t*2-1),n};
                    });
                }
            }
        }
        for(int i:{-1,1})for(int j:{-1,1})for(int k:{-1,1}){
            V c=p+core*V(i,j,k);
            grid(res,res,m,[&](float x,float y){
                float a=x*1.57079633f,b=y*1.57079633f;
                V n(cosf(a)*cosf(b)*i,sinf(a)*cosf(b)*j,sinf(b)*k);
                return SurfaceNode{c+n*r,n};
            });
        }
    }
    template<class F>void profile(int n,int rings,Mat m,F fn)const{
        std::vector<V> old(n+1),ns(n+1);
        for(int j=0;j<rings;j++){
            auto at=fn(j),lo=fn(std::max(0,j-1)),hi=fn(std::min(rings-1,j+1));
            float height=hi.y-lo.y,slope=lo.r-hi.r;
            V q,qn,t,tn;
            for(int i=0;i<=n;i++){
                float u=TAU*float(i)/n;
                V d=cosf(u)*b.r+sinf(u)*b.f;
                V pt=b.p+d*at.r+b.u*at.y,nm=norm(d*height+b.u*slope);
                if(i&&j)s.quad(t,old[i],pt,q,tn,ns[i],nm,qn,m);
                t=old[i];tn=ns[i];q=old[i]=pt;qn=ns[i]=nm;
            }
        }
    }
    void lathe(std::initializer_list<Edge> rings,Mat m,int n=40)const{
        profile(n,int(rings.size()),m,[&](int i){return rings.begin()[i];});
    }
    void disc(float radius,float y,float thick,Mat m,int n=36,float ch=0)const{
        float a=y-thick*.5f,c=y+thick*.5f;ch=std::min(.49f*thick,ch);
        if(ch<=.0001f){
            lathe({{0,a},{radius,a},{radius,a},{radius,c},{radius,c},{0,c}},m,n);
        }else lathe({{0,a},{radius-ch,a},{radius,a+ch},{radius,c-ch},{radius-ch,c},{0,c}},m,n);
    }
    void ring(float rad,float y,float thick,Mat m,int n=48,int h=8)const{
        grid(n,h,m,[&](float x,float t){
            V d(cosf(TAU*x),0,sinf(TAU*x));V normal=d*cosf(TAU*t)+Y*sinf(TAU*t);
            return SurfaceNode{Y*y+d*rad+normal*thick,normal};
        });
    }
    template<class A,class B>void tube(A centre,B radius,Mat m,int n,int sections,V initial)const{
        V r=initial;std::vector<SurfaceNode> old(n+1);
        for(int j=0;j<=sections;j++){
            float u=float(j)/sections;V p=centre(u);
            V t=norm(centre(std::min(1.f,u+.014f))-centre(std::max(0.f,u-.014f)));
            V z=cross(r,t);if(norm2(z)<1.e-4f)z=ortho(t);else z=norm(z);
            r=cross(t,z);
            SurfaceNode last,prev;
            for(int i=0;i<=n;i++){
                float theta=TAU*i/n;
                V d=b.dir(r*cosf(theta)+z*sinf(theta)),q=b.point(p)+d*radius(u);
                if(i&&j)s.quad(prev.p,old[i].p,q,last.p,prev.n,old[i].n,d,last.n,m);
                prev=old[i];last=old[i]={q,d};
            }
        }
    }
    void pipe(V a,V e,float low,float high,Mat m,int n=10)const{
        tube([&](float t){return mix(a,e,t);},[&](float t){return mix(low,high,t);},m,n,1,ortho(norm(e-a)));
    }
    void bend(V a,V c,V d,V e,float r,Mat m,int steps=18,int n=7)const{
        tube([&](float t){return bezier(a,c,d,e,t);},[&](float){return r;},m,n,steps,X);
    }
    void ribbon(V a,V c,V d,V e,float width,V across,Mat m,int steps=18)const{
        auto point=[&](float x){return bezier(a,c,d,e,x);};
        fabric(1,steps,m,[&](float v,float t){
            V l=norm(point(t+.001f)-point(t-.001f));
            return point(t)+norm(across-l*dot(across,l))*((v-.5f)*width);
        },false);
    }
};
}
