#pragma once
#include "set.h"

namespace thief {
// Short exposure, with individual rigid transforms for each mandible, the
// head and the departing cap. Background motion follows the revised lens.
inline void expose(Frame&frame,const Take&take,const Blocking&b,const Camera&cam,
                   const Strike& bird,const coast::Exposure& film){
    auto& shot=take.shot;
    if(!((shot.id==0&&shot.seconds>4.f)||(shot.id==9&&shot.seconds>65.82f)||shot.id==10)){
        film.roll(frame,shot,b,cam);return;
    }
    float width=getenv("SHORE_SHUTTER")?float(atof(getenv("SHORE_SHUTTER"))):.209f;
    if(width<.004f||getenv("SHARP")||cam.w<588)return;
    float f=shot.local*24;
    Shot a(shot.id,max(0.f,f-.5f*width));
    Shot d(shot.id,min(24*coast::takes[shot.id].length-1.f,f+.5f*width));
    auto past=block(a.seconds),future=block(d.seconds);
    auto open=Take(a).lens(cam.w,cam.h,past),close=Take(d).lens(cam.w,cam.h,future);
    coast::Motion current,left,right;
    current.poses(b);left.poses(past);right.poses(future);
    Strike before(a.seconds),after(d.seconds);
    int w=frame.w,h=frame.h;
    Image<coast::Exposure::Weighted> response(w,h);
    auto put=[&](int x,int y,V c,float k){response(x,y).add(c,k);};
    bool changed=false;
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        int key=film.part(x,y);float dist=frame.z(x,y);
        V ray=cam.ray(x+.5f,y+.5f);
        V p=cam.p+ray*(dist>0?dist:28341.f);
        V l=p,r=p;
        if(key&&key<12){
            V local=current.basis[key].to(p);
            l=left.basis[key].from(local);r=right.basis[key].from(local);
        }else if(key>=12){
            auto basis=[&](const Strike& q){return key==14?q.skull:q.jaw[key-12];};
            V q=basis(bird).local(p);
            l=basis(before).at(q);r=basis(after).at(q);
        }
        V op=open.project(l),cl=close.project(r);
        float vx=cl.x-op.x,vy=cl.y-op.y;
        if(key&&key<6){vx*=.689f;vy*=.689f;}
        float m=vx*vx+vy*vy;
        V col=frame.color(x,y);
        if(m<.456f||op.z<.06f||cl.z<.06f){put(x,y,col,1);continue;}
        float len=sqrtf(m);
        float blend=ss(.662f,1.91f,len);
        float lim=w*(key>=12?.0301f:key==6?.0172f:.00713f);
        if(len>lim){float a=lim/len;vx*=a;vy*=a;len=lim;}
        float centre=1.f-blend*(key>=12?.971f:.84f);
        put(x,y,col,centre);changed=true;
        int n=2*min(key>=12?26:11,max(1,int(.442f*len+1)));
        float wt=(1-centre)/n;
        for(int k=0;k<n;k++){
            float t=(k+.485f)/n-.5f;
            float dx=x+t*vx,dy=y+t*vy;
            int i=int(floorf(dx)),j=int(floorf(dy));
            if((unsigned)i>=(unsigned)(w-1)||(unsigned)j>=(unsigned)(h-1))continue;
            float u=dx-i,v=dy-j,low=wt*(1-v),high=wt*v;
            put(i,j,col,low*(1-u));put(i+1,j,col,low*u);
            put(i,j+1,col,high*(1-u));put(i+1,j+1,col,high*u);
        }
    }
    if(changed)for(int i=0;i<w*h;i++){
        auto q=response[i];
        if(q.a>.00001f)frame.color[i]=q.c/q.a;
    }
}
}
