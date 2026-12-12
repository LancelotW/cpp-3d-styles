#pragma once
#include "stage.h"
struct RayHit{float iz,u,v;int id;};
struct ScreenVertex{float x,y,z,u,v;};
struct Raster{
    Camera cam;
    Image<RayHit> image;
    Raster(Camera cam):cam(cam),image(cam.w,cam.h){}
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
                if(z>row[x].iz)row[x]={z,a.u+u*ur+v*us,a.v+u*vr+v*vs,id};
            }
        }
    }
    void draw(const Stage&g){
        struct Clip{V p;float u,v;};
        constexpr float near=.055f;
        for(size_t i=0;i<g.faces.size();i++){
            auto&t=g.faces[i];V p=t.a.p,q=t.b.p,r=t.c.p;
            float a=dot(p-cam.p,cam.f),b=dot(q-cam.p,cam.f),c=dot(r-cam.p,cam.f);
            if(min(a,min(b,c))>=near){
                triangle(proj(p,0,0),proj(q,1,0),proj(r,0,1),int(i+1));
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
    SunMap()=default;
    void init(V target,V sun,float span,int count,const Stage&g){
        origin=target;f=un(sun);size=count;zoom=size/span;
        u=ortho(f);v=cross(f,u);
        // Lock the world-space projection to light texels as the tracking
        // camera moves. Stationary grains should never crawl in their shadows.
        float a=dot(origin,u),b=dot(origin,v);
        origin+=u*(roundf(a*zoom)/zoom-a)+v*(roundf(b*zoom)/zoom-b);
        z=Mask(size,size);
        std::fill(z.a.begin(),z.a.end(),-100000.f);
        for(auto&t:g.faces){
            if((t.m.k==SAND&&f.y<0)||t.m.k==HAIR||t.m.k==DROP||t.m.k==FOAM||t.m.k==WATER||t.m.k==LUMINOUS)continue;
            V a=project(t.a.p),b=project(t.b.p),c=project(t.c.p);
            int l=max(0,int(floorf(min(a.x,min(b.x,c.x))))),r=min(size-1,int(floorf(max(a.x,max(b.x,c.x)))));
            if(l>r)continue;
            int top=max(0,int(floorf(min(a.y,min(b.y,c.y))))),bottom=min(size-1,int(floorf(max(a.y,max(b.y,c.y)))));
            if(top>bottom)continue;
            float ax=b.x-a.x,ay=b.y-a.y,bx=c.x-a.x,by=c.y-a.y;
            float det=ax*by-ay*bx;if(abs(det)<1.e-8f)continue;
            float rx=by/det,ry=-bx/det,sx=-ay/det,sy=ax/det,dr=b.z-a.z,ds=c.z-a.z;
            for(int y=top;y<=bottom;y++){
                float yp=y+.5f-a.y;float*row=z.a.data()+y*size;
                for(int x=l;x<=r;x++){
                    float xp=x+.5f-a.x,U=xp*rx+yp*ry,V=xp*sx+yp*sy;
                    if(U<-.00003f||V<-.00003f||U+V>1.00003f)continue;
                    row[x]=max(row[x],a.z+dr*U+ds*V);
                }
            }
        }
    }
    V project(V q)const{q-=origin;return {size*.5f+dot(q,u)*zoom,size*.5f+dot(q,v)*zoom,dot(q,f)};}
    float cast(V p,V normal,bool soft=false)const{
        V q=project(p);float a=q.x-.5f,b=q.y-.5f;
        if(a<1||b<1||a>size-3||b>size-3)return 1;
        int x=a,y=b;float u=a-x,v=b-y;
        float threshold=q.z+(.52f+.56f*(1-abs(dot(normal,f))))/zoom+.0011f;
        const float*row=z.a.data()+y*size+x;
        auto pc=[&](int k){return float(row[k]<=threshold);};
        float A=mix(mix(pc(0),pc(1),u),mix(pc(size),pc(size+1),u),v);
        if(!soft)return A;
        float near=max(0.f,row[0]-threshold);
        if(near<.022f&&A>.99f)return A;
        float B=pc(-1)+pc(2)+pc(-size)+pc(2*size)+pc(-1+size)+pc(2+size)+pc(1-size)+pc(1+size*2);
        return A*.64f+B*.045f;
    }
};
#include "contact.h"
struct Illumination{
    Footing contact;
    struct Mouth{V center,axis;float invD,radius,tucked;};
    Mouth entries[6];
    int count=0;
    float chamber(V p)const{
        float ambient=1;
        for(int i=0;i<count;i++){
            const auto&m=entries[i];
            V q=(p-m.center)*m.invD;
            float depth=-dot(q,m.axis);
            if(depth<-.049f||depth>.693f)continue;
            float rr=len2(q)-depth*depth;
            if(rr>m.radius)continue;
            float radial=ss(m.radius,m.radius*.447f,rr);
            float inset=ss(-.046f,.167f,depth);
            float shade=ss(-.046f,.051f,depth);
            float attenuation=mix(.78f*inset,.737f*shade+.242f*inset,m.tucked);
            ambient*=1-radial*attenuation;
        }
        return max(.012f,ambient);
    }
    SunMap key,full,sk1,sk2;
    void build(const Stage&g){
        auto&cam=g.cam;
        Blocking scene=block(g.s);
        count=0;
        for(auto&sh:scene.shells)if(sh.visible){
            float tucked=sh.owner<0?0.f:ss(.47f,.01f,scene.crabs[sh.owner].emerge);
            entries[count++]={sh.p,sh.f(),1.f/sh.D,sq(sh.id?.311f:.519f),tucked};
        }
        float pivot=cam.focus;
        if(g.s>=8&&g.s<14.f)pivot=len(cam.p-V(-6,0,0));
        V focus=cam.p+cam.f*pivot;
        float width=cam.w*pivot/cam.F;
        float diam=clip(1.429f*width+1.6f,6.81f,170.f);
        constexpr float spans[11]={13.6f,47.5f,36.5f,22.2f,20.3f,56.25f,29.73f,25.8f,15.18f,14.6f,13.8f};
        if(g.s<79.f){
           constexpr int end[11]={8,14,20,28,34,41,48,58,64,72,79};
           int cut=0;
           while(cut<10&&g.s>=end[cut])cut++;
           diam=spans[cut];
        }
        int size=cam.w<1000?1220:1880;
        contact.build(g,focus,diam,cam.w<900?524:836);
        key.init(focus,sunlight,diam,size,g);
        full.init(focus,{.05f,1.f,.125f},diam*1.14f,size/2,g);
        sk1.init(focus,{.81f,.81f,-.17f},diam,size/3,g);
        sk2.init(focus,{-.31f,.58f,-.79f},diam,size/3,g);
    }
    float ao(V p,V n)const{
        V q=p+n*.009f;
        float a=full.cast(q,n),b=sk1.cast(q,n),c=sk2.cast(q,n);
        return .426f+.244f*a+.189f*b+.141f*c;
    }
};
