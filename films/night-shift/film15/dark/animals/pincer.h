#pragma once
#include "joint.h"
namespace animals::driftwood {
struct Grip{
    V base,elbow,wrist;
    Space pad;
    float clench,spread,probe;
};
inline Grip arm(const Walker&w,int side){
    float t=w.tick,L=w.L;
    auto b=w.m;
    float shift=side>0?0:.278f;
    float hold=w.k.t1+.266f+shift;
    float near=gaussian((w.t-hold)/.249f);
    float sweep=sin01(t*.813f+side*1.979f+w.k.id);
    float flick=sin01(1.778f*t+side*.913f);
    float open=.317f+.423f*sweep+.117f*flick;
    float probe=arc(w.t,hold-.33f,hold-.085f,hold+.087f,hold+.375f);
    float close=ss(hold-.049f,hold+.074f,w.t)*ss(hold+.743f,hold+.272f,w.t);
    float raise=arc(w.t,hold+.014f,hold+.241f,hold+.469f,hold+.847f);
    float widen=ss(hold-.358f,hold-.102f,w.t)*ss(hold+.02f,hold-.062f,w.t);
    open=sat(mix(open,.968f,widen)*(1-.914f*close));
    float span=(side==1?1.012f:.955f)*(.938f+.082f*h(w.k.id,303,side));
    float length=(1.452f+.118f*sweep+.044f*flick-.111f*raise)*span;
    float spread=.487f+.167f*flick+.116f*sweep-.147f*raise+.093f*near;
    float y=-.136f+.117f*sinf(t+1.892f*side)+.039f*open+.236f*raise;
    V wanted=b.at(-length,y,side*spread);
    V floor=w.land.contact(w.q,-length,side*spread);
    V u=b.f.b;
    float scrape=w.k.id==1&&side>0?near:0;
    float margin=(.054f-.027f*scrape)*L;
    V brush=floor+u*(margin+.096f*L*q4(1.f-near));
    wanted=mix(wanted,brush,probe*(side>0?.961f+.018f*scrape:.712f));
    if(w.k.rib<0){
        wanted.y=max(wanted.y,brush.y);
    }else{
        float k=dot(wanted-floor,u);
        wanted+=u*max(0.f,.061f*L-k);
    }
    V start=b.at(-.294f,-.111f,.255f*side);
    V socket=b.at(-.862f,-.021f+.054f*sweep+.147f*raise,side*(.584f+.146f*sweep));
    V direction=un(wanted-socket);
    V wrist=wanted-direction*(.579f*L*span);
    float twist=side*(.428f+.308f*open+.094f*cosf(t*.69f)-.391f*probe);
    V right=un(cross(direction,u));
    V normal=un(cross(right,direction));
    Space palm=local(wrist,direction,normal*cosf(twist)+right*sinf(twist),L*span);
    V elbow=mix(start,wrist,.578f)+b.dir(.038f,.158f+.119f*sin01(t+.843f*side),side*.206f);
    return {start,elbow,wrist,palm,close,open,probe};
}
inline void Miner::chela(int side,const Walker& before)const{
    Grip a=arm(w,side);
    Grip prev=arm(before,side);
    V shoulder=s.velocity,elbow=(a.elbow-prev.elbow)*80.f,wrist=(a.wrist-prev.wrist)*80.f;
    s.velocity=(shoulder+elbow)*.5f;
    float l=a.pad.L;
    auto p=a.pad;
    V n=p.f.b,c=p.f.c;
    V far=b.f.c*float(side);
    shank(a.base,a.elbow,far*(.052f*L),.119f*L,.101f*L,dye.merus);
    s.velocity=elbow;
    endcap(a.elbow,.116f*L,dye.joint);
    s.velocity=(elbow+wrist)*.5f;
    shank(a.elbow,a.wrist,b.f.b*(.024f*L),.117f*L,.083f*L,dye.carpus);
    s.velocity=wrist;
    endcap(a.wrist,.087f*L,dye.joint);
    s.velocity=(p.at(.269f)-prev.pad.at(.269f))*80.f;
    auto thumb=[&](float u,float theta){
        float y=cosf(theta),z=sinf(theta);
        float width=.076f+.063f*sinf(.72f*PI*u)+.022f*sin01(5.182f*u);
        float high=.061f+.023f*sinf(.81f*PI*u);
        float flare=.027f*sinf(1.073f*PI*u);
        float x=-.047f+.359f*u+.026f*y*ss(.321f,.923f,u);
        width*=.83f+.17f*ss(.021f,.328f,u);
        float boom=.019f*ss(.067f,.934f,u);
        return p.at(x,high*y+flare-.018f,side*(width*z-boom));
    };
    net(s,g.steps+2,g.rings,dye.palm,[&](float u,float v)->Point{
        float theta=TAU*v;return {thumb(u,theta),{u,cosf(theta),sinf(theta)}};
    });
    // A spoon-like fixed finger meets a jointed dactyl. Each carries its
    // own scalloped cutting edge and brush of short sensory filaments.
    for(int sign:{-1,1}){
        float gape=sign>0?.218f*a.spread:0;
        auto trace=[&](float u){
            float inside=.063f*(1-u)+.0147f+.016f*sinf(PI*u);
            float z=sign*inside+gape*u-.019f;
            float y=.013f*sinf(PI*u)+.012f*sign*u;
            return p.at(.246f+.348f*u,y,side*z);
        };
        auto radius=[&](float u){
            float r=.021f+.047f*q4(1-u)+.013f*gaussian((u-.883f)*9.453f);
            return l*r*(.028f+.972f*ss(1,.899f,u));
        };
        if(sign>0){
            V knuckle=trace(.058f);
            s.ball(knuckle,p.f.a*(l*.073f),n*(l*.065f),c*(l*.062f),dye.joint,max(6,g.sides),4);
        }
        thread(s,g.steps+3,max(4,g.rings-3),dye.spoon,trace,radius,n);
        if(g.q<2)continue;
        V edge=c*float(-sign*side);
        for(int i=0;i<8;i++){
            float u=.246f+.092f*i;
            V point=trace(u)+edge*(radius(u)*.641f);
            spike(point,point+edge*(l*.0236f)+p.dir(.012f),l*.012f,l*.0015f,dye.thorn,4);
        }
        if(g.q>=3){
            bool sh=s.shadow;s.shadow=false;
            for(int i=0;i<21;i++){
                float u=.348f+.565f*h(i,id,sign);
                float lip=h(i,58,side)*2-1;
                V start=trace(u)+(n*lip-edge*(1-abs(lip)))*radius(u);
                V dir=p.dir(.039f+.071f*h(i,288),.071f*lip,.043f*sign*side);
                spike(start,start+dir,l*.0048f,l*.00018f,dye.brush,3);
            }
            s.shadow=sh;
        }
    }
    if(g.q<2)return;
    for(int i=0;i<7;i++){
        float u=.094f+i*.12f;
        V point=mix(a.elbow,a.wrist,u)+b.f.b*(L*(.081f+.013f*sinf(PI*u)));
        V ray=b.dir(-.047f,.074f,.042f*side);
        spike(point,point+ray,L*.021f,L*.0012f,dye.thorn,4);
    }
    for(int j=0;j<5;j++){
        float t=j*.177f+.14f;
        for(int sign:{-1,1}){
            V point=thumb(t,sign*(.793f+.244f*h(j,id,sign)));
            V d=p.dir(.016f,.033f,.034f*sign);
            spike(point-.211f*d,point+d,l*.0144f,l*.0015f,dye.thorn,4);
        }
    }
}
inline void Miner::feed(int side)const{
    float sweep=sin01(2.571f*t+side*1.573f);
    for(int j=0;j<3;j++){
        float reach=sin01(3.163f*t+.721f*j+side);
        V root=b.at(-.362f,-.061f,side*(.042f+.053f*j));
        V knee=b.at(-.522f,-.172f-.074f*reach,side*(.117f+.058f*j));
        V end=b.at(-.63f-.124f*sweep,-.131f-.113f*reach+.028f*j,side*(.038f+.096f*sweep));
        spike(root,knee,L*.043f,L*.035f,dye.carpus,g.sides);
        spike(knee,end,L*.031f,L*.022f,dye.limb,g.sides);
        if(g.q>=2)for(int k=0;k<5;k++){
            V v=end-b.dir(.036f+.011f*k,-.042f+.021f*k,.036f*side);
            spike(end,v,L*.005f,L*.001f,dye.brush,3);
        }
    }
}
inline void Miner::draw()const{
    V old=s.velocity;bool shadow=s.shadow;
    // The shutter moves with each articulation. A planted foot stays
    // quite still even as the rest of the animal rushes over it.
    Walker before(w.k,s,w.t-s.s-.0125f);
    V chest=(b.f.p-before.m.f.p)*80.f;
    s.velocity=chest;
    armour();nose();abdomen();
    for(int side:{-1,1}){
        s.velocity=chest;
        sensilla(side);feed(side);chela(side,before);
    }
    for(int i=0;i<6;i++){
        s.velocity=chest;
        stride(i,before.foot[i]);
    }
    s.shadow=shadow;s.velocity=old;
}
}
