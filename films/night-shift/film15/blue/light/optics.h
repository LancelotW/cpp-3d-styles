#pragma once
#include "sea.h"

namespace blue {
// Stochastic waves are generated once at the actual shutter time. Propagate
// a sheet of light particles from that same surface to folds in the water.
// Shear the volume parallel to the refracted solar direction so its central
// columns are stationary and the mip footprint stays small down the beam.
struct Flux {
    struct Photon{float x,z,u,v;};
    int n=0,m=0;
    float ox=0,oz=0,scale=1,sx=0,sz=0,step=1;
    vector<Mask> layers;
    void expose(const Sea& sea, V sun,V center,int size,float extent,int count,float inc,bool fine){
        n=size;m=count;step=inc;sx=sun.x/sun.y;sz=sun.z/sun.y;
        scale=n/extent;ox=floorf((center.x-center.y*sx)*scale)-n*.5f;
        oz=floorf((center.z-center.y*sz)*scale)-n*.5f;
        V sky=toSky(sun);int r=n*2;
        vector<Photon> rays(size_t(r)*r);
        for(int j=0;j<r;j++)for(int i=0;i<r;i++){
            float x=(ox+(i+.5f)*.5f)/scale,z=(oz+(j+.5f)*.5f)/scale;
            V a=sea.swell.get(x,z),b=sea.chop.get(x,z);
            V slope=a+b*(fine?.33f:.16f);
            V w=toSun(sky,un(V(-slope.x,1,-slope.y)));
            float u=w.x/w.y,v=w.z/w.y;
            rays[i+j*r]={(x-u*slope.z)*scale-ox-.5f,(z-v*slope.z)*scale-oz-.5f,(sx-u)*scale,(sz-v)*scale};
        }
        layers.reserve(m);
        Mask tmp(n,n);
        for(int k=0;k<m;k++){
            float depth=fine?(.1f+k*inc):inc*sq(k+.61f);
            Mask map(n,n);
            for(const auto& p:rays){
                float x=p.x+depth*p.u,y=p.z+depth*p.v;
                if(x<0||y<0||x>=n-1||y>=n-1)continue;
                int i=x,j=y;
                float u=x-i,v=y-j;
                float* b=map.a.data()+j*n+i;
                b[0]+=(1-u)*(1-v);b[1]+=u*(1-v);b[n]+=(1-u)*v;b[n+1]+=u*v;
            }
            // The finite angular diameter of the star and small slopes not
            // resolved in the photon lattice soften the singularities.
            float f=min(.298f,(fine?.137f:.18f)+depth*(fine?.034f:.015f));
            int times=1+int(.139f*depth+.0078f*sq(depth*scale*.1f));
            for(int iter=0;iter<min(4,times);iter++){
                float b=1-2*f;
                for(int j=1;j<n-1;j++)for(int i=1;i<n-1;i++){
                    int l=j*n+i;tmp[l]=map[l]*b+(map[l-1]+map[l+1])*f;
                }
                float gain=iter?1.f:.25f;
                for(int j=1;j<n-1;j++)for(int i=1;i<n-1;i++){
                    int l=j*n+i;map[l]=(tmp[l]*b+(tmp[l-n]+tmp[l+n])*f)*gain;
                }
            }
            layers.emplace_back(std::move(map));
        }
    }
    inline float value(float x,float z,float a)const{
        int i=x,j=z,k=int(a),l=i+j*n;
        float u=x-i,v=z-j;
        auto get=[&](int index){
            const float *b=layers[index].a.data()+l;
            return mix(mix(b[0],b[1],u),mix(b[n],b[n+1],u),v);
        };
        return mix(get(k),get(k+1),a-k);
    }
    inline float lookup(V p,bool fine=false,float base=1.f)const{
        if(!n)return base;
        float d=-p.y;
        float u=(p.x+d*sx)*scale-ox-.5f,v=(p.z+d*sz)*scale-oz-.5f;
        float edge=min(min(u,n-1-u),min(v,n-1-v));
        if(edge<2)return base;
        float a=fine?(d-.1f)/step:sqrtf(max(.0001f,d/step))-.61f;
        if(a>=m-1)return base;
        float strength=ss(3,n*.163f,edge)*ss(float(m)-1,m-2.75f,a);
        return mix(base,value(u,v,max(0.f,a)),strength);
    }
};
inline V vmin(V a,V b){return {min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
inline V vmax(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
struct Range{
    V lo=V(FAR),hi=V(-FAR);
    void add(V p){lo=vmin(lo,p);hi=vmax(hi,p);}
    void grow(const Range& b){lo=vmin(lo,b.lo);hi=vmax(hi,b.hi);}
    float hit(V origin,V inverse)const{
        V a=(lo-origin)*inverse,b=(hi-origin)*inverse;
        V c=vmin(a,b),d=vmax(a,b);
        float t=max(0.f,peak(c));
        return t>min(d.x,min(d.y,d.z))?FAR:t;
    }
};
struct Mirror{
    // A secondary ray from the actual wrinkled air/water interface. The
    // reflected ceiling sees dorsal pigmentation invisible from the camera.
    struct Node{Range box;int left=-1,right=0,start=0,count=0;};
    struct T{V o,u,v,c,mid;};
    vector<T> triangles;vector<Node> tree;
    int split(int start,int end){
        int idx=int(tree.size());
        Node n;n.start=start;n.count=end-start;
        Range mid;
        for(int j=start;j<end;j++){
            auto& a=triangles[j];n.box.add(a.o);n.box.add(a.o+a.u);n.box.add(a.o+a.v);mid.add(a.mid);
        }
        tree.push_back(n);
        if(end-start>6){
            V extent=mid.hi-mid.lo;int a=extent.x>extent.y?0:1;if(extent.z>extent[a])a=2;
            float ctr=.5f*(mid.hi[a]+mid.lo[a]);
            auto b=triangles.begin();
            int k=int(std::partition(b+start,b+end,[&](const T& t){return t.mid[a]<ctr;})-b);
            if(k==start||k==end)k=(start+end)/2;
            int l=split(start,k),r=split(k,end);
            tree[idx].left=l;tree[idx].right=r;
        }
        return idx;
    }
    void build(const vector<ShadowTri>& tris){
        triangles.reserve(tris.size());tree.reserve(tris.size()/2);
        for(auto& t:tris)triangles.push_back({t.a,t.b-t.a,t.c-t.a,t.albedo,(t.a+t.b+t.c)/3});
        if(!triangles.empty())split(0,int(triangles.size()));
    }
    inline float trace(V p,V d,V& n,V& pigment)const{
        if(tree.empty())return FAR;
        V inv(1/d.x,1/d.y,1/d.z);
        if(tree[0].box.hit(p,inv)>24)return FAR;
        int stack[66],nr=0,i=0,nearest=-1;
        float depth=24;
        for(;;){
            const Node& node=tree[i];
            if(node.left<0){
                for(int j=node.start;j<node.start+node.count;j++){
                    const auto& t=triangles[j];V a=cross(d,t.v);
                    float det=dot(a,t.u);if(abs(det)<1.e-10f)continue;
                    V q=p-t.o;float u=dot(a,q)/det;if(u<0||u>1)continue;
                    a=cross(q,t.u);float v=dot(d,a)/det;if(v<0||u+v>1)continue;
                    float z=dot(t.v,a)/det;if(z>.001f&&z<depth){depth=z;nearest=j;}
                }
            }else{
                int l=node.left,r=node.right;
                float a=tree[l].box.hit(p,inv),b=tree[r].box.hit(p,inv);
                if(b<a){swap(a,b);swap(l,r);}
                if(b<depth)stack[nr++]=r;
                if(a<depth){i=l;continue;}
            }
            if(nr<=0)break;
            i=stack[--nr];
        }
        if(nearest<0)return FAR;
        auto& t=triangles[nearest];n=un(cross(t.u,t.v));if(dot(d,n)>0)n=-n;
        pigment=t.c;return depth;
    }
};

struct Shadow {
    Mask z;
    float sx=0,sz=0,ox=0,oz=0,scale=1,delta=.013f;
    void expose(const vector<ShadowTri>& tris,V sun,V center,int n,float width){
        if(tris.empty())return;
        sx=sun.x/sun.y;sz=sun.z/sun.y;
        scale=n/width;ox=n*.5f-floorf((center.x-center.y*sx)*scale);
        oz=n*.5f-floorf((center.z-center.y*sz)*scale);
        delta=1.45f/scale;
        z=Mask(n,n);std::fill(z.a.begin(),z.a.end(),-FAR);
        auto clipTo=[&](V p){return V((p.x-p.y*sx)*scale+ox,(p.z-p.y*sz)*scale+oz,p.y);};
        for(auto& t:tris){
            V a=clipTo(t.a),b=clipTo(t.b),c=clipTo(t.c);
            V low=vmin(a,vmin(b,c)),high=vmax(a,vmax(b,c));
            int x0=max(0,int(ceilf(low.x))),x1=min(n-1,int(floorf(high.x)));
            int y0=max(0,int(ceilf(low.y))),y1=min(n-1,int(floorf(high.y)));
            if(x0>x1||y0>y1)continue;
            V u=b-a,v=c-a;float det=u.x*v.y-u.y*v.x;
            if(abs(det)<1.e-8f)continue;
            float ix=v.y/det,jx=-u.y/det,iy=-v.x/det,jy=u.x/det;
            for(int y=y0;y<=y1;y++){
                float l=(x0-a.x)*ix+(y-a.y)*iy,r=(x0-a.x)*jx+(y-a.y)*jy;
                float* out=&z(x0,y);
                for(int x=x0;x<=x1;x++){
                    if(l>=-.00001f&&r>=-.00001f&&l+r<=1.00001f)*out=max(*out,a.z+u.z*l+v.z*r);
                    out++;l+=ix;r+=jx;
                }
            }
        }
    }
    inline float visibility(V p)const{
        float x=(p.x-p.y*sx)*scale+ox,y=(p.z-p.y*sz)*scale+oz;
        if(x<0||x>=z.w-1||y<0||y>=z.h-1)return 1;
        int i=x,j=y;const float* q=z.a.data()+i+j*z.w;float high=p.y+delta;
        return mix(mix(float(q[0]<high),float(q[1]<high),x-i),mix(float(q[z.w]<high),float(q[z.w+1]<high),x-i),y-j);
    }
    inline float light(V p,V n)const{
        p+=n*delta;
        float a=visibility(p);
        if(a>.999f)return 1;
        float b=delta*1.42f;
        return .36f*a+.16f*(visibility(p+X*b)+visibility(p-X*b)+visibility(p+Z*b)+visibility(p-Z*b));
    }
};
}
