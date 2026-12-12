#pragma once
#include "abyss.h"
#include "reef/bone.h"
#include <memory>
namespace dark {
// The finest segmented antennae project to substantially less than a
// pixel. Retain a separate depth and surface sample at eight positions
// inside each pixel touched by those structures, or by the vermilion
// plumes. Only pages with real coverage exist. Each tap gets its own
// specular, light visibility, absorption path and water integral.
struct Filament {
    struct Tap{
        float z=FAR;
        V n,uv,velocity;
        Mat m;
        int part;
        int curve;
    };
    struct Pixel{
        int k;
        float bed=0;
        V normal;
        Tap tap[8];
    };
    static constexpr int page=256;
    static constexpr V pos[8]={
        {1,-3,0},{-3,3,0},{5,1,0},{-7,-1,0},{-5,5,0},{-1,-7,0},{3,7,0},{7,-5,0}
    };
    // Retain the moving surface and the substrate separately where an
    // antenna or swimmer crosses several pixels in a single exposure.
    struct Exposure{
        int k,under,curve;
        V floor,drift,light,velocity;
        float bed,z,alpha;
    };
    int curve=-1;
    vector<Exposure> shuttle;
    vector<int> address;
    vector<std::unique_ptr<Pixel[]>> packets;
    int count=0;
    bool enable=!getenv("DARK_CENTRE");
    inline bool catches(int obj,int tag)const{
        if(obj==ANIMAL)return tag>=300&&enable;
        if(obj!=REEF||!enable)return false;
        auto t=reef::kind(tag);
        return (t>=reef::gillstem&&t<=reef::branchlet)||t==reef::lip;
    }
    inline Pixel& cell(int index){return packets[index/page][index%page];}
    inline Pixel& locate(int k,int n){
        if(address.empty())address.assign(n,-1);
        int i=address[k];
        if(i>=0)return cell(i);
        if(count%page==0)packets.push_back(std::make_unique<Pixel[]>(page));
        Pixel& px=cell(count);
        px.k=k;address[k]=count++;
        return px;
    }
    void raster(const Vertex& a,const Vertex& b,const Vertex& c,const Mat& m,int part,V v,
                int w,int h,const float* z,float A,float B,float C,float ax,float ay,float bx,float by,float cx,float cy){
        float xmin=max(0.f,min({ax,bx,cx})-.4375f),xmax=min(w-1.f,max({ax,bx,cx})+.4375f);
        float ymin=max(0.f,min({ay,by,cy})-.4375f),ymax=min(h-1.f,max({ay,by,cy})+.4375f);
        if(xmin>xmax||ymin>ymax)return;
        float dx=bx-ax,dy=by-ay,fx=cx-ax,fy=cy-ay;
        float det=dx*fy-dy*fx;
        if(abs(det)<1.e-9f)return;
        float inv=1.f/det,sx=fy*inv,sy=-fx*inv,tx=-dy*inv,ty=dx*inv;
        int x0=ceilf(xmin),y0=ceilf(ymin),x1=floorf(xmax),y1=floorf(ymax);
        for(int y=y0;y<=y1;y++)for(int x=x0,k=x+y*w;x<=x1;x++,k++){
            float u=x-ax,l=y-ay;
            float s0=u*sx+l*sy,t0=u*tx+l*ty;
            Pixel* pixel=nullptr;
            for(int j=0;j<8;j++){
                float rx=pos[j].x*(1.f/16),ry=pos[j].y*(1.f/16);
                float s=s0+sx*rx+sy*ry,t=t0+tx*rx+ty*ry,r=1-s-t;
                if(s<-.000018f||t<-.000018f||r<-.000018f)continue;
                float Z=1.f/(A*r+B*s+C*t);
                if(Z>=z[k])continue;
                if(!pixel)pixel=&locate(k,w*h);
                Tap& hit=pixel->tap[j];
                if(Z>=hit.z)continue;
                r*=Z*A;s*=Z*B;t*=Z*C;
                hit={Z,a.n*r+b.n*s+c.n*t,a.uv*r+b.uv*s+c.uv*t,v,m,part,curve};
            }
        }
    }
    // The little crowns still close off a solid angle of the surrounding
    // water to their host. Form a representative canopy for the horizon
    // search, then recover the complete substrate for colour integration.
    void canopy(Frame& f){
        for(int index=0;index<count;index++){
            Pixel& p=cell(index);
            Tap* near=nullptr;
            int amount=0;
            for(auto& h:p.tap){
                if(h.z>=f.z[p.k])continue;
                if(!near)near=&h;
                amount++;
            }
            if(amount<5)continue;
            p.bed=f.z[p.k];p.normal=f.n[p.k];
            f.z[p.k]=near->z;f.n[p.k]=near->n;
        }
    }
    void substrate(Frame& f){
        for(int index=0;index<count;index++){
            Pixel& p=cell(index);
            if(!p.bed)continue;
            f.z[p.k]=p.bed;f.n[p.k]=p.normal;
        }
    }
    // Keep the first occupied sample near the optical centre for the
    // depth and velocity of fine oblique contours through the shutter.
    template<class GateT,class Light>void integrate(GateT& s,Pic& film,Light light){
        for(int index=0;index<count;index++){
            Pixel& p=cell(index);int k=p.k,x=k%s.w,y=k/s.w;
            float behind=s.plate.z[k];
            V sum=0,speed=0;
            int amount=0;
            Tap* near=nullptr;
            for(int j=0;j<8;j++){
                Tap& h=p.tap[j];
                if(h.z>=behind)continue;
                if(!near)near=&h;
                V dir=s.cam.ray(x+.5f+pos[j].x/16.f,y+.5f+pos[j].y/16.f);
                V view=-un(dir);V n=un(h.n);
                if(dot(n,view)<0)n=-n;
                Hit hit{s.cam.p+dir*h.z,n,view,h.uv,h.z,h.z/s.cam.F,h.m.tag};
                sum+=light(x,y,k,hit,h.m,h.part);speed+=h.velocity;amount++;
            }
            if(near){
                if((s.shot==PARISH||s.shot==VAULT)&&near->part==ANIMAL)
                    shuttle.push_back({k,s.data[k].object,near->curve,film[k],s.data[k].velocity,sum*.125f,
                                      speed/float(amount),behind,near->z,amount*.125f});
                film[k]=(sum+film[k]*(8-amount))*.125f;
                if(amount>=3){
                    s.plate.z[k]=near->z;
                    s.data[k]={near->uv,near->velocity,near->m.rough,near->m.trans,near->m.tag,near->part};
                }
            }
        }
        packets.clear();count=0;vector<int>().swap(address);
    }
};
}
