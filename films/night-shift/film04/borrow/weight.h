#pragma once
#include "models.h"
#include "../wash/honey.h"

// The animal never hangs its house from a point on its face. One address
// is the centre of the opening, where the last abdominal segments hook on.
// A second, well behind it, is the patch of whorl bearing on the grains.
// Every turn and every transfer retains both addresses.
namespace tenants {
inline float shelf(float x,float z){
    return ground(x,z)+honey::dent(x,z);
}
inline ShellPose make(int j,V centre,float heading,float pitch,float roll){
    ShellPose s;
    s.id=j;s.D=s.scale=size[j];s.visible=true;
    s.yaw=heading;s.pitch=pitch;s.roll=roll;
    s.p=flat(centre-s.rot(spiralCenter(j)*s.D));
    s.wet=j==5?.91f:j?.288f:.375f;
    return s;
}
inline void putCentre(ShellPose& s,V c){
    s.p+=flat(c-shellCenter(s));
}
inline void rotateAbout(ShellPose& s,V local,float heading,float incline,float bank){
    V past=s.rot(local*s.D);
    s.yaw=heading;s.pitch=incline;s.roll=bank;
    s.p+=flat(past-s.rot(local*s.D));
}
inline ShellPose arc(ShellPose a,const ShellPose& b,float u,V pivot){
    if(u<=0)return a;
    if(u>=1)return b;
    V hinge=mix(a.at(pivot*a.D),b.at(pivot*b.D),u);
    a.yaw=angle(a.yaw,b.yaw,u);a.pitch=mix(a.pitch,b.pitch,u);a.roll=mix(a.roll,b.roll,u);
    a.p=hinge-a.rot(pivot*a.D);
    return a;
}
inline const vector<V>& skin(int j){
    // A camera-independent copy of the sculpted outside, including the
    // radius of the rolled rim and the gap in the blue tamper band.
    static vector<V> points[6];auto& out=points[j];
    if(out.empty()){
        if(j){
            const auto&m=shellwork::surface(j,3);
            for(size_t k=0;k<m.local.size();k++) {
                if(m.zone[k]<-.055f||m.zone[k]>12.60f)continue;
                for(auto& a:m.local[k])if(a.p.y<.282f)out.push_back(a.p);
            }
        }else{
            for(int i=0;i<360;i++){
                float a=i*(TAU/360.f);
                if((a>1.579f&&a<4.714f)||(a>4.858f||a<1.349f))
                    for(auto q:{shellwork::CapPoint{.489f,0,0},{.497f,.004f,0},{.499f,.043f,0}})
                        out.push_back(shellwork::capPoint(a,q,4));
                out.push_back(shellwork::capPoint(a,{.493f,.075f,0}));
                out.push_back(shellwork::capPoint(a,{.489f,.17f,1}));
                out.push_back(shellwork::capPoint(a,{.475f,.386f,0}));
                out.push_back(shellwork::capPoint(a,{.452f,.394f,0}));
            }
        }
    }
    return out;
}
struct Support {
    V p=0;
    float height=0;
};
inline Support support(const ShellPose& s,bool fine=true){
    V r=s.r()*s.D,u=s.u()*s.D,f=s.f()*s.D;
    V y(r.y,u.y,f.y);
    float minY=10;
    auto& base=skin(s.id);
    for(auto q:base)minY=min(minY,dot(q,y));
    if(!fine)return {0,-minY};
    float band=s.p.x>4.8f?.192f:.069f;
    float best=-1.e6f;V point;
    for(auto pt:base){
        float alt=dot(y,pt);
        if(alt>minY+band)continue;
        V q=flat(s.p)+r*pt.x+u*pt.y+f*pt.z;
        float h=shelf(q.x,q.z)-alt;
        if(h>best){best=h;point=q;}
    }
    point.y+=best;
    return {point,best};
}
inline ShellPose seat(ShellPose s,float lift,bool fast){
    // Signed height in centimetres. Negative values displace a little
    // of the wet sand. Lift is measured from the actual resting surface.
    s.p.y=(fast?.296f*s.D:support(s).height)+lift;
    return s;
}
inline V pivot(int j){
    constexpr V fulcra[]={
        {0,-.50f,-.009f},{.258f,-.171f,-.275f},{.267f,-.183f,-.289f},
        {.206f,-.188f,-.279f},{.257f,-.179f,-.281f},{.28f,-.196f,-.267f}};
    return fulcra[j];
}
inline ShellPose keyPose(int j){
    if(j==5)return honey::rest();
    constexpr V turn[]={{0},{-9.79f,0,-.40f},{-6.197f,0,-.884f},{-1.819f,0,-.917f},{3.923f,0,.931f}};
    constexpr float yaw[]={0,-.794f,-.964f,-.681f,-.832f};
    constexpr float pitch[]={0,2.258f,5.602f,8.572f,8.962f};
    constexpr float roll[]={0,-27.845f,-25.859f,-24.406f,-23.519f};
    auto s=make(j,turn[j],yaw[j],pitch[j]*degree,roll[j]*degree);
    if(j==1)s.yaw=cue::landPose(1).yaw;
    return s;
}
inline float burrow(int i){return i==0?.020f:i==1?.041f:i==2?.064f:i==3?.083f:i==4?.098f:.112f;}
inline float speedAt(const cue::Travel&a,int i){return ss(.007f,.58f,a.speed/body[i]);}
inline float phase(int i,float t){
    constexpr float rate[]={2.16f,1.96f,1.79f,1.64f,1.36f};
    return (rate[i]*t+.3164f*i)*TAU+.092f*sinf(2.9f*t+2*i);
}
inline float tread(int i,float s,float motion){
    float w=phase(i,s);
    float carry=.51f+.46f*sinf(w)+.06f*cosf(2*w+.91f*i);
    return mix(-.0087f,-.009f+.035f*carry,motion)*body[i];
}

// Sweep the full cylinder of the screw top down through the opening.
// The first overlap of its rolled edge or lid with the nacre stops the
// descent. Positive d is the distance it can go before touching.
inline float insideClearance(const ShellPose& cap,const ShellPose& chamber){
    static const vector<V> throat=[](){
        vector<V> v;
        auto& m=shellwork::surface(5,4);
        for(auto& row:m.local)for(auto& pt:row)
            if(pt.p.z>-.51f&&pt.p.x>-.38f&&pt.p.x<.43f&&pt.p.y<.16f)v.push_back(pt.p*size[5]);
        return v;
    }();
    V o=chamber.to(cap.p),a=chamber.to(cap.p+cap.f())-o;
    V up(chamber.r().y,chamber.u().y,chamber.f().y);
    float f=cap.f().y,q=1-f*f;
    float inv=1.f/max(q,.0001f),ifwd=1.f/min(f,-.0001f);
    float z0=-.399f*cap.D,z1=.005f*cap.D,r2=sq(.5045f*cap.D);
    float limit=2.f;
    for(V point:throat){
        V v=point-o;
        float z=dot(v,a);
        float near=(z1-z)*ifwd,far=(z0-z)*ifwd;
        if(near>=limit||far<=0)continue;
        float b=dot(v,up)-z*f,c=len2(v)-z*z-r2;
        float det=b*b-q*c;if(det<0)continue;
        float root=sqrtf(det);
        near=max(near,(-b-root)*inv);far=min(far,(-b+root)*inv);
        if(near<far&&far>0)limit=min(limit,max(0.f,near));
    }
    return limit;
}
inline void shelter(ShellPose& cap,const ShellPose& target,float t,bool fast){
    cue::inside(cap,target,t);
    if(t<23.32f||t>26.878f||fast)return;
    float stand=pulse(t,23.64f,24.156f,24.313f,24.576f);
    float tip=pulse(t,24.627f,24.829f,25.764f,26.399f);
    float tumble=pulse(t,26.015f,26.411f,26.468f,26.809f);
    float floor=cap.p.y-support(cap).height;
    float nacre=(stand+tip)>.0001f?insideClearance(cap,target):1.f;
    float drag=min(nacre*.782f,.194f)*stand;
    float rock=.028f*gaussian((t-25.184f)*12.93f)+.041f*gaussian((t-25.472f)*15.14f);
    drag+=tip*max(0.f,nacre-.007f-rock);
    drag=mix(drag,floor+.024f,tumble);
    cap.p.y-=min(nacre,min(floor+.024f,drag));
    cap.p.y+=.033f*gaussian((t-26.484f)*32.1f);
}
} // namespace tenants
