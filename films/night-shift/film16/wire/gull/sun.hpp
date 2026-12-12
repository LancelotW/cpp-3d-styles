#pragma once
#include "route.hpp"
#include <vector>
namespace wire::gull {
// A small travelling proof of the silhouette as seen from the morning
// sun. The wing's shadow crosses the opposite arm, belly and webbed feet
// while the neck turns in the light. Every exposure has its own proof.
class Sun {
    static constexpr int N=416;
    static constexpr double scl=N/1.708;
    V o,x,y,z;
    std::vector<float> depth;
    V point(V p)const{p-=o;return {N*.5+dot(x,p)*scl,N*.5+dot(y,p)*scl,dot(z,p)};}
    void tri(V a,V b,V c){
        int left=std::max(0,int(std::min({a.x,b.x,c.x})));
        int right=std::min(N-1,int(std::max({a.x,b.x,c.x})));
        int top=std::max(0,int(std::min({a.y,b.y,c.y})));
        int bottom=std::min(N-1,int(std::max({a.y,b.y,c.y})));
        V u=b-a,v=c-a;double det=u.x*v.y-u.y*v.x;
        if(std::abs(det)<1e-9)return;
        double inv=1/det;
        for(int j=top;j<=bottom;++j){
            float* row=depth.data()+j*N;
            for(int i=left;i<=right;++i){
                double a0=i+.5-a.x,a1=j+.5-a.y;
                double m=(a0*v.y-a1*v.x)*inv,n=(a1*u.x-a0*u.y)*inv;
                if(m<0||n<0||m+n>1)continue;
                row[i]=std::max(row[i],float(a.z+m*u.z+n*v.z));
            }
        }
    }
public:
    Sun(const Actor&a,V light):o(a.spine.p),x(norm(cross(Y,light))),y(cross(light,x)),z(light){}
    template<class F>void sheet(int m,int n,F fn) {
        if(depth.empty())depth.assign(N*N,-1.f);
        std::vector<V> strip(n+1);
        for(int i=0;i<=m;++i){
            V last{},prev{};
            for(int j=0;j<=n;++j){
                V p=point(fn(i/double(m),j/double(n)));
                if(i&&j){tri(prev,last,p);tri(prev,p,strip[j]);}
                prev=strip[j];strip[j]=p;last=p;
            }
        }
    }
    double shade(V p)const{
        if(depth.empty())return 0;
        V q=point(p);
        int i=int(q.x-.5),j=int(q.y-.5);
        if(i<1||j<1||i+2>=N||j+2>=N)return 0;
        double d=0;
        for(int v=j-1;v<=j+2;v++){
            const float* row=depth.data()+N*v;
            double w=2.-std::abs(v+.5-q.y);
            for(int u=i-1;u<=i+2;u++){
                double y=row[u]-q.z;
                if(y>.0047)d+=w*(2.-std::abs(u+.5-q.x))*smooth(.0047,.023,y);
            }
        }
        return d/16.;
    }
};
}
