#pragma once
#include "raster.h"
#include "surf_tide.h"
namespace wash {
struct WaterPoint {V p,n;float foam;};
struct Surface {
    int stride=0;
    vector<WaterPoint> v;
    V right,along;
    float nearLimit,farLimit,axial;
    void limits(const Camera&cam){
        along=un(V(cam.f.x,0,cam.f.z));
        if(len2(along)<.01f)along=Z;
        right=cross(Y,along);
        axial=dot(cam.f,along);
        nearLimit=1e6f;farLimit=-1e6f;
        float roof=max(.68f,7.66f*tide.windfall+4.52f*tide.refuge+.23f);
        for(float i:{0.f,float(cam.w)})for(float j:{0.f,float(cam.h)}){
            V r=cam.ray(i,j);
            float df=dot(r,along);
            if(r.y>=-.0001f)farLimit=8900;
            else{
                float lo=df*(max(.01f,cam.p.y-roof)/(-r.y)),hi=df*((cam.p.y+.67f)/(-r.y));
                nearLimit=min(nearLimit,min(lo,hi));
                farLimit=max(farLimit,max(lo,hi));
            }
        }
        if(nearLimit>1.e5f)nearLimit=.12f;
        if(roof>cam.p.y)nearLimit=min(nearLimit,.07f);
        nearLimit=max(-.8f*cam.p.y,nearLimit-.38f);
        farLimit=min(8900.f,farLimit+.84f);
    }
    bool possible(const Camera&cam){
        limits(cam);
        if(farLimit<=nearLimit)return false;
        float m=-1e5f;
        for(float d:{nearLimit,farLimit}){
            float span=(abs(cam.p.y*cam.f.y)+d*axial+1.3f)*(.55f*cam.w/cam.F);
            m=max(m,cam.p.z+along.z*d+abs(right.z)*span);
        }
        return m>tide.lo-.25f;
    }
    void build(const Camera&cam,float s,Raster& buffer){
        float half=cam.w*.5f/cam.F;
        stride=int(172+302*half+min(91.f,cam.w*.045f))|1;
        v.reserve(stride*612);
        const int n=stride;
        int rows=0;
        for(float a=nearLimit;a<=farLimit;){
            V p0=cam.p+along*a;p0.y=0;
            float plane=a*axial-cam.f.y*cam.p.y;
            float step=max(.038f,abs(plane)*(.00351f+.0088f*ss(40.f,183.f,a)));
            if(a>520.f)step=max(step,.019f*a);
            a+=step;
            float span=max(.09f,(plane+abs(cam.f.y)*(.4f+7.52f*tide.surge)+.29f)*half*1.053f);
            if(p0.z+abs(right.z)*span<tide.lo-.45f){
                if(rows==0)continue;
                if(along.z<-.6f)break;
            }
            rows++;
            for(int k=0;k<n;k++){
                float t=(k*2.f/(n-1)-1)*span;
                V p=p0+right*t;
                Section section=tide.row(p.x);
                Swell y=elevation(p.x,p.z,section,s);
                p.y=y.y;p.z-=y.travel;
                v.push_back({p,Y,y.foam});
            }
        }
        if(rows<2)return;
        vector<ScreenVertex> last(n),current(n);
        for(int j=0;j<rows;j++){
            for(int k=0;k<n;k++){
                int i=j*n+k;auto&a=v[i];
                V dx=v[i+(k<n-1)].p-v[i-(k>0)].p,dz=v[i+(j<rows-1)*n].p-v[i-(j>0)*n].p;
                a.n=un(cross(dz,dx));
                V q=cam.project(a.p);current[k]={q.x,q.y,q.z>.04f?1.f/q.z:0.f,0,0};
            }
            if(j!=0){
                for(int k=0;k<n-1;k++){
                    int base=(j-1)*n+k,opp=base+n+1;
                    if(max(max(v[base].foam,v[opp].foam),max(v[base+n].foam,v[base+1].foam))<0.f)continue;
                    auto a=last[k],b=last[k+1],c=current[k],d=current[k+1];
                    if(min(min(a.z,b.z),min(c.z,d.z))<=0)continue;
                    if(max(max(a.y,b.y),max(c.y,d.y))<0||min(min(a.y,b.y),min(c.y,d.y))>cam.h)continue;
                    b.u=b.z;c.v=c.z;
                    buffer.triangle(a,b,c,base+1);
                    b.u=0;c.v=0;c.u=c.z;b.v=b.z;
                    buffer.triangle(d,c,b,-opp-1);
                }
            }
            swap(last,current);
        }
    }
    inline WaterPoint sample(const RayHit&hit,float z)const{
        int i=abs(hit.id)-1,step=hit.id>0?1:-1;
        float u=hit.u*z,b=hit.v*z,a=1.f-u-b;
        auto &p=v[i],&q=v[i+step],&r=v[i+step*stride];
        return {p.p*a+q.p*u+r.p*b,p.n*a+q.n*u+r.n*b,p.foam*a+q.foam*u+r.foam*b};
    }
};
} // namespace wash
