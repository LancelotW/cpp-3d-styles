#pragma once
#include "amphipod.h"
#include "terraces.h"
namespace animals::amphipods {
// On a shell or in the lee of a rib. Each animal releases its hold on
// the surface, doubles under for an instant, then opens into the water.
// Its next point of contact has already been found on the actual floor.
struct Patchwork {
    int id,count;
    float x,z,radius,first,interval,heading,spread,L;
    int rib=-1;
    unsigned blocked=0;
};
struct Hold {
    V point,up;
};
struct Errand {
    int id,host;
    float L,t0,duration,yaw,curve,height,tilt,rhythm,phase;
    Hold a,b;
    static Hold sand(float x,float z,float L,float sec){
        float y=reef::bedTop(x,z,sec);
        float d=.243f*L;
        float left=reef::bedTop(x-d,z,sec),right=reef::bedTop(x+d,z,sec);
        float front=reef::bedTop(x,z-d,sec),behind=reef::bedTop(x,z+d,sec);
        float c=1.f/(1.94f*d);
        V n=un(V(clip((left-right)*c,-.398f,.398f),1.f,clip((front-behind)*c,-.446f,.446f)));
        float shelf=max(max(left,right),max(front,behind));
        y=max(y,shelf-.211f*L);
        return {{x,y,z},n};
    }
    static Hold arch(int id,int shot,float u,float az){
        auto p=dark::whale(dark::starts[shot]+.135f);
        V face=reef::archPoint(p,id,u,az);
        V n=reef::archNormal(p,id,u,az);
        return {driftwood::holds(shot).seat(id,face,n),n};
    }
    struct Flight {float beat,t,u,air;};
    Flight clock(float sec)const{
        float q=(sec-t0)/duration;
        float w=sat(q);
        float u=sm(1.468f*w-.468f*w*w);
        return {phase+(sec-t0)*rhythm,q,u,ss(.0f,.19f,q)*ss(.978f,.712f,q)};
    }
    V point(const Flight&f,float rise)const{
        float v=f.u;
        V p=mix(a.point,b.point,v);
        V normal=un(mix(a.up,b.up,v));
        V tangent=un(b.point-a.point);
        V side=un(cross(tangent,normal));
        float h=sinf(PI*v);
        float lift=h*(1.146f-.391f*v);
        float sway=h*(curve*(.696f+.429f*v)+.268f*sinf(f.beat*.89f));
        float drive=1.f+.052f*sinf(f.beat*2.183f+.622f);
        float extension=rise*lift*drive;
        float nibble=.0184f*sinf(f.beat*2.316f)+.0278f*cosf(f.beat*1.293f);
        float launch=gaussian((f.t+.015f)*14.f);
        float perch=.248f+nibble-.021f*launch;
        return p+normal*(extension+L*perch)+side*(L*sway);
    }
    Amphipod sample(float sec)const{
        auto f=clock(sec);
        V position=point(f,height);
        V velocity=(point(clock(sec+.0055f),height)-point(clock(sec-.0055f),height))*(1.f/.011f);
        V up=un(mix(a.up,b.up,f.u));
        V across=b.point-a.point;
        V tangent=un(across-up*dot(across,up)),side=un(cross(tangent,up));
        float angle=tilt*(1.f-f.u)+yaw*f.u+.225f*sinf(.462f*f.beat)+.162f*cosf(f.beat*.763f+phase);
        V idle=-tangent*cosf(angle)-side*sinf(angle)+up*(.071f+.059f*sinf(f.beat*1.89f));
        float steep=clip(dot(un(velocity),up),-.842f,.885f);
        V wake=un(-tangent-up*steep*1.42f-side*(.172f*sinf(f.beat)+.34f*curve*(1.f-2.f*f.u)));
        V aft=un(mix(idle,wake,f.air));
        V crosswise=un(cross(aft,up));
        float bank=.113f*sinf(f.beat*.881f)+(.279f*sinf(f.beat*1.737f)+.427f*curve)*f.air;
        up=un(up*cosf(bank)+crosswise*sinf(bank));
        float jump=gaussian((f.t-.026f)*9.637f);
        float land=gaussian((f.t-.918f)*9.118f);
        float curl=.162f+.177f*sin01(f.beat*2.038f)+.486f*jump+.281f*land-.091f*f.air;
        return {id,L,sec,curl,.314f+.655f*f.air,position,aft,up,velocity};
    }
    Errand(const Patchwork&k,int index,int shot){
        id=1304+k.id*47+index;host=k.rib;
        RNG dice(key(id,181,91));
        float r=k.radius*sqrtf(dice()),dir=dice(0,TAU);
        float x=k.x+r*cosf(dir),z=k.z+r*sinf(dir);
        L=k.L*dice(.748f,1.341f);
        float turn=k.heading+dice(-k.spread,k.spread);
        float run=dice(1.912f,6.269f)*L;
        duration=dice(.341f,.779f)+1.372f*run;
        t0=k.first+k.interval*(.667f*dice()+.371f*dice());
        if(k.id==15&&index==1)t0+=.117f;
        yaw=dice(-1.19f,1.298f);tilt=dice(-.998f,.936f);
        curve=dice(-1.02f,1.05f);
        phase=TAU*dice();rhythm=4.361f+4.825f*dice();
        height=L*dice(1.231f,3.798f);
        float dx=run*cosf(turn),dz=run*sinf(turn);
        if(host<0){
            a=sand(x,z,L,t0);
            b=sand(x+dx,z+dz,L,t0+duration);
            // Account for a projecting shell lip anywhere along the stroke.
            // Reject bad seats once at casting, without runtime corrections.
            for(int j=1;j<14;j++){
                float q=j/14.f;
                auto f=clock(t0+duration*q);
                V test=point(f,height);
                float gap=reef::bedTop(test.x,test.z,t0+duration*q)+.209f*L-test.y;
                if(gap>0)height+=gap/max(.045f,sinf(f.u*PI)*.719f);
            }
        }else{
            float u=k.x+(x-k.x)*.433f,az=k.z+(z-k.z)/.073f;
            a=arch(host,shot,u,az);
            b=arch(host,shot,u+dx*.441f,az+dz/.073f);
        }
    }
};
constexpr Patchwork vaultSites[]={
    {0,5,-.59f,-1.537f,.113f,100.384f,1.314f,-1.26f,1.199f,.0154f},
    {1,5,.58f,1.30f,.091f,101.813f,1.392f,.42f,.813f,.0127f,6},
    {2,6,.505f,1.491f,.084f,102.869f,1.287f,-.173f,1.211f,.0098f,7},
    {3,6,.498f,1.986f,.053f,103.521f,.716f,.136f,1.14f,.0118f,10},
    {4,3,.68f,.925f,.062f,102.831f,1.527f,2.299f,1.838f,.011f,5}
};
constexpr Patchwork parishSites[]={
    // The longer finger of the first cheliped reaches the sand at
    // (-.677,-.547) and t=143.286. A handful nearby scatter in response.
    {5,5,-.704f,-.572f,.025f,143.298f,.271f,-2.229f,.802f,.0112f},
    {6,5,-.806f,-.394f,.079f,141.873f,1.268f,2.387f,1.374f,.0092f},
    {7,8,-.346f,-.635f,.081f,143.687f,.847f,.781f,1.018f,.0129f,-1,1U<<5},
    {8,4,-.139f,-.509f,.048f,143.977f,1.194f,-.415f,.689f,.0092f},
    {9,4,.626f,-.708f,.065f,145.286f,1.292f,-.438f,1.495f,.0168f},
    {10,7,1.124f,-.759f,.132f,146.516f,2.173f,-.211f,1.448f,.0124f},
    {11,4,1.718f,-.596f,.061f,148.107f,.943f,-.873f,1.941f,.017f},
    {12,6,2.204f,-.67f,.19f,149.17f,1.637f,1.273f,1.717f,.0183f},
    {13,4,3.228f,-.529f,.123f,150.116f,.927f,-.817f,1.517f,.0142f},
    {14,3,.603f,-2.257f,.087f,141.162f,1.176f,1.377f,.902f,.0098f,6},
    {15,4,.407f,-1.899f,.067f,141.541f,1.029f,-.356f,1.228f,.0086f,10}
};
constexpr Patchwork citySites[]={
    {16,8,-.248f,-1.134f,.168f,151.246f,1.296f,.776f,1.782f,.015f,-1,1U<<6},
    {17,6,-1.688f,-1.184f,.086f,152.314f,2.119f,.932f,2.476f,.0183f},
    {18,5,.839f,-1.573f,.208f,153.741f,1.264f,.793f,.983f,.0164f}
};
template<size_t N> inline vector<Errand> errands(int shot,const Patchwork(&sites)[N]){
    vector<Errand> field;
    for(auto&k:sites)for(int i=0;i<k.count;i++){
        // Two otherwise good sites fall under a sharp valve and a rib tip.
        if((k.blocked>>i)&1u)continue;
        Errand q(k,i,shot);
        if(q.height>.098f||len(q.b.point-q.a.point)<q.L*1.21f)continue;
        bool open=true;
        for(auto&b:field){
            float r=.783f*(q.L+b.L);
            if(min(len2(b.a.point-q.a.point),len2(b.b.point-q.b.point))<r*r)open=false;
        }
        if(open)field.push_back(q);
    }
    return field;
}
inline const vector<Errand>& occupations(int shot){
    if(shot==dark::VAULT){static const auto group=errands(shot,vaultSites);return group;}
    if(shot==dark::CITY){static const auto group=errands(shot,citySites);return group;}
    static const auto group=errands(dark::PARISH,parishSites);return group;
}
inline void pick(Scene&s){
    if(s.shot<dark::VAULT)return;
    V previous=s.velocity;bool cast=s.shadow;
    for(auto&r:occupations(s.shot)){
        V start=r.a.point;
        if(!s.visible(start,.226f))continue;
        Amphipod v=r.sample(s.s);
        if(!s.visible(v.centre,v.L+.013f)||v.L*detail(s,v.centre)<1.635f)continue;
        Hopper(s,v).draw();
    }
    s.velocity=previous;s.shadow=cast;
}
}
