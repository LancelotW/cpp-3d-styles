#pragma once
#include "stage.h"
#include "polisher.h"
#include "yoke.h"
namespace solaire {
// Short running shutter. Reproject the actual dolly, the sprung chassis,
// the two separately spinning yarn wheels and the measured velocity of
// each airborne leaf. Integrate the line of sight before the focus pass.
inline void shutter(Frame&b,const Scene&s,const Stage&a,const Lens&l){
    constexpr float dt=.0042f;
    Stage next=blocking(s.shot,a.t+dt);
    if(a.shot==9&&a.t<67.875f&&next.t>=67.875f)return;
    Lens l2(b.w,b.h,next.cam);
    bool move=length(l2.eye-l.eye)>1e-7f||length(l2.front-l.front)>1e-7f||abs(l2.f-l.f)>.0001f;
    float walk=length(next.machine-a.machine),turn=next.yaw-a.yaw;
    auto m=automatic64::pose(a.t);
    auto h=automatic64::pose(a.t+dt);
    bool performance=a.t>=63.5f;
    Attitude from(m),to(h);
    float stroke=.18f*(h.reach-m.reach);
    bool articulated=performance&&(abs(h.turret-m.turret)+abs(h.incline-m.incline)+
                    abs(h.jack-m.jack)+abs(h.pitch-m.pitch)+abs(h.heave-m.heave)+abs(stroke)>1.e-6f);
    bool spin=m.brush>.0001f;
    float door=next.door-a.door,lift=next.lift-a.lift;
    if(!articulated&&!move&&walk<.000001f&&abs(turn)<1e-5f&&s.drifts.empty()&&!spin&&abs(door)+abs(lift)<.00001f)return;
    V right{cosf(a.yaw),0,sinf(a.yaw)},front{right.z,0,-right.x};
    V roll[]={a.machine+front*.198f-right*.154f,a.machine+front*.198f+right*.154f};
    float cs=cosf(turn),sn=sinf(turn);
    vector<V>dv;
    if(!s.drifts.empty()){
        dv.resize(s.faces.size()-s.machineEnd);
        for(const auto&d:s.drifts){
            if(d.begin<s.machineEnd||d.end>(int)s.faces.size())continue;
            std::fill(dv.begin()+d.begin-s.machineEnd,dv.begin()+d.end-s.machineEnd,d.velocity*dt);
        }
    }
    vector<V>out=b.rgb;
    for(int y=0,i=0;y<b.h;y++)for(int x=0;x<b.w;x++,i++){
        int k=b.id[i];
        if(k<0)continue;
        bool body=k>=s.machineStart&&k<s.machineEnd;
        bool airborne=k>=s.machineEnd&&!dv.empty()&&dot(dv[k-s.machineEnd],dv[k-s.machineEnd])>1e-11f;
        if(!move&&!body&&!airborne&&abs(door)+abs(lift)<.000001f)continue;
        float inv=b.inv[i];V p=l.eye+l.pixelRay(x,y)/inv,dp;
        bool rope=false;
        if(body&&performance&&k>=s.joints.sprung){
            dp=from.transport(k,s.joints,to,p)-p;
        }else if(body){
            V d=p-a.machine;
            dp=next.machine-a.machine+V((cs-1)*d.x-sn*d.z,0,(cs-1)*d.z+sn*d.x);
            if(performance&&abs(stroke)>1.e-7f&&p.y<.090f&&abs(dot(d,right))<.066f)
                dp+=front*(stroke*step(.326f,.346f+float(m.reach)*.18f,dot(d,front)));
            if(spin&&p.y<.069f&&s.faces[k].m.texture==BRUSH){
                int j=dot(d,right)>0?1:0;
                V r=p-roll[j];float dist=sq(r.x)+sq(r.z);
                if(dist<.037f){
                    dp+=V(r.z,0,-r.x)*(float(m.brush)*(j?1:-1)*28.90265f*dt);rope=true;
                }
            }
        }else if(airborne)dp=dv[k-s.machineEnd];
        else if(k<s.machineStart&&p.z>.027f&&p.z<.124f&&p.y<2.708f&&p.y>.009f&&abs(door)>.000001f)
            dp.x=(p.x>0?1:-1)*1.67f*door;
        else if(k<s.machineStart&&p.z>8.93f&&p.z<9.05f&&abs(p.x)<.866f&&abs(lift)>.000001f)
            dp.x=(p.x>0?1:-1)*.865f*lift;
        else if(!move)continue;
        V q=l2.view(p+dp);if(q.z<.037f)continue;
        q=l2.screen(q);
        float gain=airborne?(a.shot==9?.41f:.942f):rope?.34f:.68f;
        float dx=(q.x-x)*gain,dy=(q.y-y)*gain,dist2=dx*dx+dy*dy;
        if(dist2<.118f)continue;
        float len=sqrtf(dist2);
        float cap=b.w*(airborne?.013f:rope?(a.shot==0?.0032f:.0047f):.0088f);
        float scale=cap/std::sqrt(cap*cap+dist2);dx*=scale;dy*=scale;len*=scale;
        int taps=min(11,max(1,int(1.5f+len*.584f)));
        V sum=b.rgb[i]*1.14f;float den=1.14f;
        for(int j=1;j<=taps;j++){
            float f=j/(taps+.286f),weight=1-.431f*sq(f);
            for(int sign:{-1,1}){
                float u=x+dx*(sign*f),v=y+dy*(sign*f);
                int m0=max(0,min(b.w-1,int(u+.5f)))+b.w*max(0,min(b.h-1,int(v+.5f)));
                float ww=(b.inv[m0]>inv*1.073f&&!body)?.065f:1.f;
                if(rope&&b.id[m0]>=0&&s.faces[b.id[m0]].m.texture!=BRUSH)ww*=.132f;
                sum+=b.pixel(u,v)*(weight*ww);den+=weight*ww;
            }
        }
        out[i]=sum/den;
    }
    out.swap(b.rgb);
}
}
