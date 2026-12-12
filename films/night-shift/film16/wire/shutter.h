#pragma once
#include "press.h"
#include "performer/body.h"
#include "gull/rig.hpp"

// A short shutter on the moving plates. Draw every exposure at its exact
// middle, then integrate the tangent of the projection across the gate.
// The black line is protected from the motion of the city behind it.
namespace wire::gate {
struct Motion {
    V before,after;
};
struct Bones {
    struct Piece {
        V p,length;
        Motion dp,dl;
        double inv;
    };
    Piece bones[16];
    int used=0;
    void add(V a,V b,V a0,V b0,V a1,V b1){
        V len=b-a;
        bones[used++]={a,len,{a0-a,a1-a},{b0-a0-len,b1-a1-len},1./std::max(1.e-14,len2(len))};
    }
    void fit(const Frame& mid,const Frame& first,const Frame& last){
        artist::Actor c(mid),a(first),b(last);
        for(int i:{0,1}){
            auto heel=[](const artist::Foot&f){return f.at(-.115,.033);};
            auto toe=[](const artist::Foot&f){return f.at(.119,.025);};
            auto &q=c.foot[i],&r=a.foot[i],&s=b.foot[i];
            add(heel(q),toe(q),heel(r),toe(r),heel(s),toe(s));
            add(q.ankle,c.knee[i],r.ankle,a.knee[i],s.ankle,b.knee[i]);
            add(c.knee[i],c.hip[i],a.knee[i],a.hip[i],b.knee[i],b.hip[i]);
            add(c.shoulder[i],c.elbow[i],a.shoulder[i],a.elbow[i],b.shoulder[i],b.elbow[i]);
            add(c.elbow[i],c.wrist[i],a.elbow[i],a.wrist[i],b.elbow[i],b.wrist[i]);
        }
        add(c.hips,c.ear,a.hips,a.ear,b.hips,b.ear);
        for(int j=0;j<4;++j){
            double x=(.5*j-1.)*artist::Cane::half,y=x+.5*artist::Cane::half;
            add(c.pole.at(x),c.pole.at(y),a.pole.at(x),a.pole.at(y),b.pole.at(x),b.pole.at(y));
        }
    }
    // The eye rides the skull. The two wing tips can travel in entirely
    // different directions during the same short exposure.
    void wings(double mid,double first,double last){
        gull::Actor c(mid),a(first),b(last);
        auto body=[&](auto mark,auto end){
            add(mark(c),end(c),mark(a),end(a),mark(b),end(b));
        };
        auto tail=[](const gull::Actor&v){return v.spine(-.289,0,0);};
        auto chest=[](const gull::Actor&v){return v.spine(.048,0,0);};
        auto eye=[](const gull::Actor&v){return v.skull.p;};
        auto bill=[](const gull::Actor&v){return v.skull(.109,-.021,0);};
        body(tail,chest);body(chest,eye);body(eye,bill);
        for(int side:{-1,1}){
            gull::WingRig centre(c,side),start(a,side),finish(b,side);
            constexpr double shaft[][2]={
                {0,18},{-19,138},{11,292},{34,411},{-12,530},{-102,645},{-211,755}
            };
            auto at=[&](const gull::WingRig& r,int n){
                return r.place(shaft[n][0],0.,shaft[n][1]);
            };
            for(int i=1;i<7;++i)
                add(at(centre,i-1),at(centre,i),at(start,i-1),at(start,i),at(finish,i-1),at(finish,i));
        }
    }
    Motion delta(V q)const{
        double best=1.e20,u=0.;
        int k=0;
        for(int i=0;i<used;++i){
            auto&b=bones[i];
            V a=q-b.p;
            double t=sat(dot(a,b.length)*b.inv);
            double dist=len2(a-b.length*t);
            if(dist<best){k=i;u=t;best=dist;}
        }
        auto&b=bones[k];
        return {b.dp.before+b.dl.before*u,b.dp.after+b.dl.after*u};
    }
};
struct Ink {
    float r=0,g=0,b=0,a=0;
    void add(const U8 *pixel,float w) {
        r+=w*pixel[0];g+=w*pixel[1];b+=w*pixel[2];a+=w;
    }
    void lay(U8 *pixel,float gain)const {
        if(a<=.0001f)return;
        float q=gain/a;
        pixel[0]=channel(pixel[0]*(1.f-gain)+r*q);
        pixel[1]=channel(pixel[1]*(1.f-gain)+g*q);
        pixel[2]=channel(pixel[2]*(1.f-gain)+b*q);
    }
};
struct Projection {
    V eye,px,py,t;
    double u,v;
    Projection(const Camera&mid,const Camera&c,double s):
        eye(mid.eye-c.eye),px(c.right*(c.focal*s)),py(c.up*(-c.focal*s)),
        t(c.forward),u(c.cx*s),v(c.cy*s){}
    void project(V q,V delta,double z,float&x,float&y)const{
        V r=q+(eye+delta)*z;
        double k=1./dot(t,r);
        x=u+dot(px,r)*k;y=v+dot(py,r)*k;
    }
};
using std::min;
using std::max;
using std::abs;
template<class Bath>
void expose(const Film& neg,const Bath& base,const vector<Layer>&tag,vector<U8>& out){
    auto& f=neg.f;
    double t=f.t;
    int W=f.w,H=f.h;
    if(t<3.25)return;
    bool live=t<133.;
    bool wing=(t>50.9&&t<57.3)||(t>79.35&&t<82.76)||(t>132.8&&t<141.5);
    double near=smooth(12.54,10.46,t)+smooth(75.55,77.14,t)*smooth(86.50,85.17,t);
    double move=smooth(3.25,4.04,t)*smooth(133.,128.,t);
    double travel=smooth(7.70,8.52,t);
    double wire=smooth(3.25,3.87,t)*(smooth(11.36,10.01,t)+smooth(75.43,77.04,t)*smooth(86.63,85.67,t));
    double step=.059/24.;
    Frame first=view(t-step,W,H),last=view(t+step,W,H);
    Bones bones;
    if(live)bones.fit(f,first,last);
    Bones bird;
    if(wing)bird.wings(t,t-step,t+step);
    double mag=W/designW;
    Projection start(f.cam,first.cam,mag),finish(f.cam,last.cam,mag);
    vector<U8> exposure;
    vector<Ink> spill;
    // Use one continuum across the plates. Only an independently moving
    // subject can deposit colour over the pale air or another plate.
    for(int j=0;j<H;++j)for(int i=0;i<W;++i){
        int idx=j*W+i;
        Layer id=tag[idx];
        if(id==Layer::Air)continue;
        float z=base[idx].z;
        if(z<=0.)continue;
        V ray=neg.zero+neg.dx*((i+.5)*neg.ss)+neg.dy*((j+.5)*neg.ss);
        Motion subject{};
        float gain=.96f;
        bool moving=false;
        if(id==Layer::Figure){
            if(!live)continue;
            subject=bones.delta(f.cam.eye+ray/z);
            moving=true;
            gain=move*(.57+.32*near);
        }else if(id==Layer::Bird){
            if(!wing)continue;
            subject=bird.delta(f.cam.eye+ray/z);moving=true;
            gain=.72f;
        }else if(id==Layer::Line){
            // The projection along an unbroken cable is tangential to its
            // own lay. Hold the walking surface at the middle of exposure.
            if(wire<=0)continue;
            gain=.56f*wire;
        }else{
            // The distant print is already open under a very wide lens.
            if(travel<=0)continue;
            gain*=travel;
        }
        float x0,y0,x1,y1;
        start.project(ray,subject.before,z,x0,y0);
        finish.project(ray,subject.after,z,x1,y1);
        float dx=x1-x0,dy=y1-y0;
        float radius2=dx*dx+dy*dy;
        if(radius2<.49f)continue;
        float length=std::sqrt(radius2);
        float k=1.;
        if(id==Layer::Bird)k=.74f;
        if(id==Layer::Figure)k=.65f+.31f*near;
        if(id==Layer::Line)k=.54f;
        float limit=(moving?22.f:7.2f)*mag;
        k=min(k,limit/length);
        length*=k;dx*=k;dy*=k;
        if(length<.72f)continue;
        float strength=float(smooth(.72,2.06,length))*gain;
        if(strength<.003f)continue;
        if(exposure.empty())exposure=out;
        if(moving&&spill.empty())spill.resize(size_t(W)*H);
        // Partition the travelled distance into cells with a sample at
        // each midpoint. The two end cells grow continuously from zero,
        // so a change of speed never shifts every tap at the same instant.
        float cells=std::clamp(length*1.22f+.36f,3.f,29.f);
        int span=int(std::ceil(.5f*(cells-1.f)));
        float scale=1.f/cells;
        Ink struck;
        const U8* src=&out[3*idx];
        struck.add(src,1.);
        for(int tap=-span;tap<=span;++tap){
            if(!tap)continue;
            float weight=min(1.f,.5f*(cells+1.f)-abs(tap));
            float v=(tap-std::copysign(.5f*(1.f-weight),float(tap)))*scale;
            float x=std::clamp(i+v*dx,0.f,float(W-1));
            float y=std::clamp(j+v*dy,0.f,float(H-1));
            int a=int(x),b=int(y);
            int c=min(a+1,W-1),d=min(b+1,H-1);
            float fx=x-a,fy=y-b;
            auto pass=[&](int q,float w){
                w*=weight;
                if(w<=.0001f)return;
                auto sample=tag[q];
                if(moving){
                    if(base[q].z>z*1.26f&&sample!=id)return;
                    if(sample!=id)spill[q].add(src,w*scale*strength);
                }else{
                    if(sample==Layer::Figure||sample==Layer::Bird||(sample==Layer::Line&&id!=sample))return;
                    if(sample!=id&&base[q].z>1.6f*z)return;
                }
                struck.add(&out[3*q],w);
            };
            pass(b*W+a,(1.-fx)*(1.-fy));pass(b*W+c,fx*(1.-fy));
            pass(d*W+a,(1.-fx)*fy);pass(d*W+c,fx*fy);
        }
        struck.lay(&exposure[3*idx],strength);
    }
    if(!spill.empty())for(size_t i=0;i<spill.size();++i){
        if(spill[i].a>.0001f)spill[i].lay(&exposure[3*i],min(1.f,spill[i].a));
    }
    if(!exposure.empty())out.swap(exposure);
}
}
