#pragma once
#include "api.h"
struct RayHit{float iz,u,v;int id;};
inline bool leafCover(const FilmTri&t,float u,float v){
    // Irregular needle and leaf cover is fixed to every local branch plane,
    // including at the edges of adjacent triangles in a single burst.
    if(t.m.a!=3.f){
        float edge=ss(.003f,.19f,min(1-u-v,min(u,v)));
        return fb(u*9.31f,v*9.38f,t.m.seed)+.273f*edge>.61f;
    }
    float s=t.a.u*(1-u-v)+t.b.u*u+t.c.u*v-.5f;
    float w=t.a.v*(1-u-v)+t.b.v*u+t.c.v*v-.5f;
    float radius=abs(s)*1.97f+abs(w)*1.972f;
    float density=.801f-.271f*ss(.06f,.979f,radius);
    float field=fb(14.7f*s,15.43f*w,t.m.seed);
    float fine=noise(s*41.67f,w*48.15f,t.m.seed+39);
    return density+.492f*field+.187f*fine>1.013f;
}
// A small bank of cutout masks for the distant leaf clusters. These
// are made here once from the same analytical functions as the near
// branches. Each mask stays in the local UV frame of its own twigs.
struct Needles{
    static constexpr int side=92,area=side*side,variants=32;
    std::array<uint8_t,area*variants*2> atlas;
    Needles(){
        FilmTri sample{};
        for(int i=0;i<variants*2;i++){
            sample.m.seed=int(491+371*(i%variants));
            sample.m.a=i>=variants?3.f:0.f;
            sample.b.u=1;sample.c.v=1;
            for(int y=0;y<side;y++)for(int x=0;x<side;x++){
                atlas[i*area+y*side+x]=leafCover(sample,(x+.5f)/side,(y+.5f)/side);
            }
        }
    }
    inline bool fine(const FilmTri&t,float u,float v)const{
        FilmTri tile=t;
        tile.m.seed=491+371*int(mixhash(U(t.m.seed))&(variants-1));
        return leafCover(tile,u,v);
    }
    inline bool cover(const FilmTri&t,float u,float v)const{
        int j=(mixhash(U(t.m.seed))&(variants-1));
        if(t.m.a==3.f){
            j+=variants;
            float q=1-u-v;
            float a=t.a.u*q+t.b.u*u+t.c.u*v;
            v=t.a.v*q+t.b.v*u+t.c.v*v;u=a;
        }
        int x=std::clamp(int(u*side),0,side-1),y=std::clamp(int(v*side),0,side-1);
        return atlas[j*area+x+y*side];
    }
};
struct ScreenVertex{float x,y,z,u,v;};
struct Raster{
    Camera cam;
    const Stage* model=nullptr;
    Image<RayHit> image;
    Raster(Camera cam):cam(cam),image(cam.w,cam.h){}
    inline ScreenVertex projected(V p,float z,float u,float v)const{
        float d=1.f/z;
        return {cam.cx+dot(cam.r,p)*d*cam.F,cam.cy-dot(cam.u,p)*d*cam.F,d,u*d,v*d};
    }
    inline ScreenVertex proj(V p,float u,float v)const{
        p-=cam.p;float d=1.f/dot(p,cam.f);return {cam.cx+dot(cam.r,p)*d*cam.F,cam.cy-dot(cam.u,p)*d*cam.F,d,u*d,v*d};
    }
    void triangle(ScreenVertex a,ScreenVertex b,ScreenVertex c,int id){
        int w=cam.w,h=cam.h;
        int left=max(0,int(floorf(min(a.x,min(b.x,c.x)))));
        int right=min(w-1,int(floorf(max(a.x,max(b.x,c.x)))));
        if(left>right)return;
        int top=max(0,int(floorf(min(a.y,min(b.y,c.y)))));
        int bottom=min(h-1,int(floorf(max(a.y,max(b.y,c.y)))));
        if(top>bottom)return;
        float ax=b.x-a.x,ay=b.y-a.y,bx=c.x-a.x,by=c.y-a.y;
        float det=ax*by-ay*bx;if(abs(det)<1e-9f)return;
        float rx=by/det,ry=-bx/det,sx=-ay/det,sy=ax/det;
        float dr=b.z-a.z,ds=c.z-a.z,ur=b.u-a.u,us=c.u-a.u,vr=b.v-a.v,vs=c.v-a.v;
        bool leaf=model->faces[id-1].m.k==TWIG;
        bool detailed=leaf&&abs(det)>3081.f;
        bool slim=(right-left)*(bottom-top)>114&&abs(det)<.72f*((right-left)*(bottom-top));
        for(int y=top;y<=bottom;y++){
            int l=left,r=right;float yp=y+.5f-a.y;
            if(slim){
                float lo=-1e9f,hi=1e9f;
                auto edge=[&](float m,float q){
                    if(m>0)lo=max(lo,-q/m);else if(m<0)hi=min(hi,-q/m);else if(q<-.00002f)hi=-1e10f;
                };
                edge(rx,ry*yp);edge(sx,sy*yp);edge(-rx-sx,1-(ry+sy)*yp);
                if(lo>hi)continue;
                l=max(l,int(floorf(a.x+lo-.0005f)));r=min(r,int(floorf(a.x+hi+.0005f)));
            }
            auto*row=image.a.data()+y*w;
            for(int x=l;x<=r;x++){
                float xp=x+.5f-a.x;
                float u=xp*rx+yp*ry,v=xp*sx+yp*sy;
                if(u<-.000009f||v<-.000009f||u+v>1.000009f)continue;
                float z=a.z+u*dr+v*ds;
                if(z>row[x].iz){
                    float U=a.u+u*ur+v*us,V=a.v+u*vr+v*vs;
                    if(leaf){
                        static const Needles book;
                        const FilmTri& t=model->faces[id-1];
                        if(!(detailed?book.fine(t,U/z,V/z):book.cover(t,U/z,V/z)))continue;
                    }
                    row[x]={z,U,V,id};
                }
            }
        }
    }
    void draw(const Stage&g){
        model=&g;
        struct Clip{V p;float u,v;};
        constexpr float near=.055f;
        for(size_t i=0;i<g.faces.size();i++){
            auto&t=g.faces[i];V p=t.a.p,q=t.b.p,r=t.c.p;
            V P=p-cam.p,Q=q-cam.p,R=r-cam.p;
            float a=dot(P,cam.f),b=dot(Q,cam.f),c=dot(R,cam.f);
            if(min(a,min(b,c))>=near){
                triangle(projected(P,a,0,0),projected(Q,b,1,0),projected(R,c,0,1),int(i+1));
            }else if(max(a,max(b,c))>=near){
                Clip pts[3]={{p,0,0},{q,1,0},{r,0,1}};float d[3]={a,b,c};
                ScreenVertex v[6];int count=0;
                for(int j=0;j<3;j++){
                    int k=(j+1)%3;
                    auto A=pts[j],B=pts[k];
                    if(d[j]>=near)v[count++]=proj(A.p,A.u,A.v);
                    if((d[j]>=near)!=(d[k]>=near)){
                        float t=(near-d[j])/(d[k]-d[j]);
                        v[count++]=proj(mix(A.p,B.p,t),mix(A.u,B.u,t),mix(A.v,B.v,t));
                    }
                }
                for(int j=2;j<count;j++)triangle(v[0],v[j-1],v[j],int(i+1));
            }
        }
    }
};
struct SunMap{
    V origin,u,v,f;
    float zoom;int size;
    Mask z;
    Image<unsigned char> panel;
    SunMap()=default;
    void init(V target,V sun,float span,int count,const Stage&g){
        origin=target;f=un(sun);size=count;zoom=size/span;
        u=ortho(f);v=cross(f,u);
        // Lock the world-space projection to light texels as the tracking
        // camera moves. Keep fine struts registered to the same light samples.
        float a=dot(origin,u),b=dot(origin,v);
        origin+=u*(roundf(a*zoom)/zoom-a)+v*(roundf(b*zoom)/zoom-b);
        z=Mask(size,size);panel=Image<unsigned char>(size,size);
        std::fill(z.a.begin(),z.a.end(),-100000.f);
        for(auto&t:g.faces){
            if(t.m.k==LUMEN||t.m.k==MIST||t.m.k==SOIL)continue;
            V a=project(t.a.p),b=project(t.b.p),c=project(t.c.p);
            int l=max(0,int(floorf(min(a.x,min(b.x,c.x))))),r=min(size-1,int(floorf(max(a.x,max(b.x,c.x)))));
            if(l>r)continue;
            int top=max(0,int(floorf(min(a.y,min(b.y,c.y))))),bottom=min(size-1,int(floorf(max(a.y,max(b.y,c.y)))));
            if(top>bottom)continue;
            float ax=b.x-a.x,ay=b.y-a.y,bx=c.x-a.x,by=c.y-a.y;
            float det=ax*by-ay*bx;if(abs(det)<1.e-8f)continue;
            float rx=by/det,ry=-bx/det,sx=-ay/det,sy=ax/det,dr=b.z-a.z,ds=c.z-a.z;
            bool thin=(r-l)*(bottom-top)>324&&abs(det)<.729f*((r-l)*(bottom-top));
            for(int y=top;y<=bottom;y++){
                float yp=y+.5f-a.y;float*row=z.a.data()+y*size;
                int left=l,right=r;
                if(thin){
                    float lo=-1e9f,hi=1e9f;
                    auto edge=[&](float m,float q){
                        if(m>0)lo=max(lo,-q/m);else if(m<0)hi=min(hi,-q/m);else if(q<-.00002f)hi=-1e10f;
                    };
                    edge(rx,ry*yp);edge(sx,sy*yp);edge(-rx-sx,1-(ry+sy)*yp);
                    if(lo>hi)continue;
                    left=max(left,int(floorf(a.x+lo-.00055f)));right=min(right,int(floorf(a.x+hi+.00055f)));
                }
                for(int x=left;x<=right;x++){
                    float xp=x+.5f-a.x,U=xp*rx+yp*ry,V=xp*sx+yp*sy;
                    if(U<-.00003f||V<-.00003f||U+V>1.00003f)continue;
                    float depth=a.z+dr*U+ds*V;
                    if(depth>row[x]){row[x]=depth;panel(x,y)=t.m.k==LINEN||t.m.k==SAIL;}
                }
            }
        }
    }
    V project(V q)const{q-=origin;return {size*.5f+dot(q,u)*zoom,size*.5f+dot(q,v)*zoom,dot(q,f)};}
    float cast(V p,V normal,bool soft=false)const{
        V q=project(p);float a=q.x-.5f,b=q.y-.5f;
        if(a<2||b<2||a>size-3.01f||b>size-3.01f)return 1.f;
        int x=a,y=b;float s=a-x,t=b-y;
        float cos=abs(dot(normal,f));
        float bias=clip(.611f/max(.12f,cos),.78f,2.78f);
        const float*row=z.a.data()+y*size+x;
        const unsigned char*cloth=panel.a.data()+y*size+x;
        float threshold=q.z+bias/zoom+.0006f;
        auto at=[&](int i){return row[i]<=threshold?1.f:cloth[i]?.154f:0.f;};
        float A=mix(mix(at(0),at(1),s),mix(at(size),at(size+1),s),t);
        if(!soft)return A;
        float B=at(-1)+at(-1+size)+at(2)+at(2+size)+at(-size)+at(1-size)+at(2*size)+at(2*size+1);
        return A*.589f+B*.051375f;
    }
};
