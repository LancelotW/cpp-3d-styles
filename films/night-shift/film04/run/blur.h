#pragma once
#include "perform.h"
namespace lowtide {
// A short shutter. Independent movement for each mandible and the blade.
// The main body of the leaf rotates about its stem before the wind takes it.
inline void expose(Frame&frame,Slate cue,const Blocking&b,const Camera&cam,
                   const thief::Strike& attacker,const coast::Exposure& film){
    float width=getenv("SHORE_SHUTTER")?float(atof(getenv("SHORE_SHUTTER"))):.241f;
    if(width<.004f||getenv("SHARP")||cam.w<468)return;
    auto a=cue.moved(-.5f*width),d=cue.moved(.5f*width);
    auto past=blocking(a.k),future=blocking(d.k);
    auto open=shoot(a,cam.w,cam.h,past),close=shoot(d,cam.w,cam.h,future);
    coast::Motion current,left,right;
    current.poses(b);left.poses(past);right.poses(future);
    auto before=bird(a.k),after=bird(d.k);
    Leaf here(cue.k),was(a.k),will(d.k);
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
        }else if(key==15){
            V v=p-here.anchor-here.fall;
            V local=here.anchor+turn(turn(turn(v,Y,-here.turning),X,-here.roll),Z,-here.rock);
            l=was.carry(local);r=will.carry(local);
        }else if(key>=12&&key<=14){
            auto basis=[&](const thief::Strike& q){return key==14?q.skull:q.jaw[key-12];};
            V q=basis(attacker).local(p);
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
