#pragma once
#include "lens.h"
namespace coast {
// A short wildlife shutter. The camera, the cap, each home and each body
// have a different optical flow. Damped positions are evaluated on both sides
// of the shutter instant so a tracked face stays sharp while the sand moves.
struct ProjectionBasis {
    V o,x,y,z;
    ProjectionBasis()=default;
    explicit ProjectionBasis(const Pose&p):o(p.p),x(p.r()),y(p.u()),z(p.f()){}
    inline V from(V local)const{return o+x*local.x+y*local.y+z*local.z;}
    inline V to(V world)const{
        V q=world-o;return V(dot(x,q),dot(y,q),dot(z,q));
    }
};
struct Motion {
    ProjectionBasis basis[12];
    void poses(const Blocking&pose){
        for(auto&c:pose.crabs)basis[c.id+1]=ProjectionBasis(c);
        for(auto&s:pose.shells)basis[s.id+6]=ProjectionBasis(s);
    }
};
struct Exposure {
    Image<unsigned char> part;
    vector<unsigned char> face;
    explicit Exposure(const Camera&cam):part(cam.w,cam.h){}
    void registerPart(int end,int group){face.resize(end+1,(unsigned char)group);}
    struct Weighted {
        V c;float a;
        void add(V other,float w){c+=other*w;a+=w;}
    };
    void roll(Frame&frame,const Shot&shot,const Blocking&b,const Camera&cam)const{
        constexpr float width=.209f;
        float shutter=getenv("SHORE_SHUTTER")?float(atof(getenv("SHORE_SHUTTER"))):width;
        if(shutter<.004f||getenv("SHARP")||cam.w<588)return;
        float f=shot.local*24;
        Shot a(shot.id,max(0.f,f-.5f*shutter));
        Shot d(shot.id,min(24*takes[shot.id].length-1.f,f+.5f*shutter));
        auto past=block(a.seconds),future=block(d.seconds);
        auto open=a.lens(cam.w,cam.h,past),close=d.lens(cam.w,cam.h,future);
        Motion current,left,right;
        current.poses(b);left.poses(past);right.poses(future);
        int w=frame.w,h=frame.h;
        Image<Weighted> response(w,h);
        const float maximum=w*.00713f;
        bool changed=false;
        auto emit=[&](int x,int y,V color,float wgt){
            response(x,y).add(color,wgt);
        };
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int key=part(x,y);
            float dist=frame.z(x,y);
            V ray=cam.ray(x+.5f,y+.5f);
            V p=cam.p+ray*(dist>0?dist:28341.f);
            V start=p,end=p;
            if(key){
                V local=current.basis[key].to(p);
                start=left.basis[key].from(local);end=right.basis[key].from(local);
            }
            V op=open.project(start),cl=close.project(end);
            float vx=cl.x-op.x,vy=cl.y-op.y;
            if(key&&key<6){vx*=.689f;vy*=.689f;}
            float r2=vx*vx+vy*vy;
            V col=frame.color(x,y);
            if(r2<.456f||op.z<.06f||cl.z<.06f){
                emit(x,y,col,1);continue;
            }
            float d=sqrtf(r2);
            float mix=ss(.662f,1.91f,d);
            if(d>maximum){float s=maximum/d;vx*=s;vy*=s;d=maximum;}
            // A little more time is spent near the centre than at the two
            // swinging edges of the mechanical shutter.
            float center=1.f-mix*.84f;
            emit(x,y,col,center);changed=true;
            int n=2*min(7,max(1,int(.394f*d+1)));
            float wgt=(1-center)/n;
            for(int k=0;k<n;k++){
                float t=(k+.399f)/n-.5f;
                float dx=x+t*vx,dy=y+t*vy;
                int i=int(floorf(dx)),j=int(floorf(dy));
                if((unsigned)i>=(unsigned)(w-1)||(unsigned)j>=(unsigned)(h-1))continue;
                float u=dx-i,v=dy-j;
                float low=wgt*(1-v),high=wgt*v;
                emit(i,j,col,low*(1-u));emit(i+1,j,col,low*u);
                emit(i,j+1,col,high*(1-u));emit(i+1,j+1,col,high*u);
            }
        }
        if(changed){
            for(int i=0;i<w*h;i++){
                auto q=response[i];
                if(q.a>.00001f)frame.color[i]=q.c/q.a;
            }
        }
    }
};
}
