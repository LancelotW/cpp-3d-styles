#pragma once
#include "../reef/arcade.h"
#include "../reef/congregation.h"
#include "limb.h"
#include "railing.h"
namespace animals::driftwood {
// Ground plan, in multiples of carapace length. The same chart also
// unrolls an arc of rib into a moving tangent plane for the tiny climbers.
struct Parade{
    int id;
    float L,x,z,way,look,bend,pace;
    float t0,t1,t2,t3;
    int run,sprint;
    int rib=-1;
    float station=0,az=0;
    float cycle(float s)const{
        float a=ss(t0,t1,s),b=ss(t2,t3,s);
        return .078f+run*a+sprint*b;
    }
    float length()const{return run+sprint;}
    float aim(float q)const{
        float u=q/max(1.f,length());
        return look+bend*(ss(.052f,.481f,u)-.387f*ss(.652f,.976f,u))+.147f*sinf(q*.741f+id);
    }
    V shift(float q)const{
        V along=horizon(way),across=cross(along,Y);
        float turn=.051f*sinf(id*4.34f+q)+.042f*q*q/max(1.f,length());
        return V(x,0,z)+L*(along*(pace*q)+across*(turn+.137f*sinf(.615f*q+id)));
    }
    V offset(float q,float forward,float across)const{
        V a=-horizon(aim(q)),v=cross(a,Y);
        return shift(q)+L*(a*forward+v*across);
    }
};
inline constexpr Parade scout={1,.0713f,-0.698764f,-0.394681f,-0.826171f,-1.854667f,-.603f,.751f,141.183f,143.081f,143.694f,145.26f,3,3};
struct Terrace{
    const Parade&k;
    const Scene&s;
    float slope=1,bow=.04f,hand=1;
    Terrace(const Parade& k,const Scene&s):k(k),s(s){
        if(k.rib<0)return;
        const auto&p=s.pose;
        V top=reef::archPoint(p,k.rib,k.station,k.az);
        V t=reef::archPoint(p,k.rib,k.station+.002f,k.az)-top;
        V n=reef::archNormal(p,k.rib,k.station,k.az);
        V c=un(cross(t,n));
        V d=reef::archPoint(p,k.rib,k.station,k.az+.02f)-top;
        slope=len(t)*500;hand=dot(d,c)<0?-1.f:1.f;
        bow=max(.024f,len(d)*50.f);
    }
    Axes ground(V v,bool shell=false)const{
        if(k.rib<0){
            V n=dark::normal(v.x,v.z,max(.021f,.76f*k.L)),z=un(cross(X,n));
            float y=shell?reef::bedTop(v.x,v.z,s.s):dark::bed(v.x,v.z);
            return {{v.x,y,v.z},un(cross(n,z)),n,z};
        }
        float u=clip(k.station+v.x/slope,.006f,.983f);
        float theta=k.az+hand*v.z/bow;
        auto&p=s.pose;
        V at=reef::archPoint(p,k.rib,u,theta);
        V n=reef::archNormal(p,k.rib,u,theta);
        V t=reef::archPoint(p,k.rib,u+.0009f,theta)-at;
        V c=un(cross(t,n));
        V place=shell?holds(s.shot).seat(k.rib,at,n):at;
        return {place,un(cross(n,c)),n,c};
    }
    V surfaceNormal(V p)const{
        auto r=reef::ribFrame(s.pose,k.rib,k.station,-1);
        float u=k.station+dot(p-r.p,r.t)/slope;
        auto a=reef::ribSection(s.pose,k.rib,u,-1);
        V d=p-a.p;
        return un(a.l*(dot(d,a.l)/sq(a.a))+a.n*(dot(d,a.n)/sq(a.b)));
    }
    Axes court(float q)const{
        auto ref=ground(k.shift(q));
        float z=k.aim(q);
        V a=-un(ref.a*cosf(z)+ref.c*sinf(z));
        return {ref.p,a,ref.b,un(cross(a,ref.b))};
    }
    V contact(float q,float x,float z)const{
        return ground(k.offset(q,x,z),true).p;
    }
    // Rounded upper envelope of every clam below the thorax and the
    // folded tail. Its extent is tested in the benthic animal's frame.
    // A narrow lip lifts the body before the tucked telson reaches it.
    float lift(Axes a)const{
        if(k.rib>=0)return .337f*k.L;
        float L=k.L;
        float need=0;
        const auto& shoal=reef::town();
        int x=int(floorf(a.p.x/reef::Town::step))+reef::Town::nx/2;
        int z=int(floorf(a.p.z/reef::Town::step))+reef::Town::nz/2;
        int n=1+(L>.057f);
        for(int j=max(0,z-n);j<=min(reef::Town::nz-1,z+n);j++){
            for(int i=max(0,x-n);i<=min(reef::Town::nx-1,x+n);i++){
                for(int h=shoal.head[i+reef::Town::nx*j];h>=0;h=shoal.list[h].next){
                    const auto& site=shoal.list[h];
                    if(len2(site.p-a.p)>sq(1.51f*L+site.radius*1.54f))continue;
                    if(!reef::emerged(site,s.shot))continue;
                    auto f=reef::specimen(site,s.shot,s.s).f;
                    V d=f.p-a.p;
                    float x=dot(a.a,d)/L,z=dot(a.c,d)/L;
                    float dx=max(0.f,abs(x-.119f)-.69f);
                    float dz=max(0.f,abs(z)-.398f);
                    float r=hypotf(dx,dz);
                    if(r>.403f+1.079f*site.radius/L)continue;
                    float height=f.radius*sqrtf(sq(f.u.y)+sq(f.v.y*f.slender)+sq(f.w.y*f.inflation));
                    float over=dot(a.b,d)+height;
                    float reach=sat(ss(.393f+site.radius/L,.013f,r));
                    float tail=ss(.14f,.72f,x);
                    float clearance=.177f+.206f*tail;
                    need=max(need,(over+L*clearance)*reach);
                }
            }
        }
        return need;
    }
};
struct Limb{
    V root,coxa,knee,wrist,ankle,point;
    float power=0,phase=0;
};
struct FloatStep{
    V from,to,point;float release,phase;
};
struct Walker{
    const Parade&k;const Scene&s;Terrace land;
    float q,L,t,tick,phase;
    Space m;V velocity;
    Limb foot[6];
    inline int side(int i)const{return i>=3?1:-1;}
    float order(int i)const{
        float seed=h(k.id,54,i)-.5f;
        return ((i%3+(i>=3?1:0))%2?.498f:0.f)+.029f*seed;
    }
    V pad(float measure,int i)const{
        const int j=i%3;
        constexpr float x[]={-.799f,.019f,.899f};
        constexpr float z[]={1.077f,1.212f,1.039f};
        float d=.063f*(h(i,k.id,133)-.5f);
        float b=.149f*(h(i,k.id,29)-.5f);
        float stride=.041f*sinf(measure*4.636f+i);
        return land.contact(measure,x[j]+d,(z[j]+b+stride)*side(i));
    }
    FloatStep step(float q,int i,V up)const{
        float phase=q+order(i);
        float u=fr(phase);
        float a=floorf(phase)-order(i)+.333f;
        V take=pad(a,i);
        if(u<=.684f)return {take,take,take,0,u};
        V plant=pad(a+1,i);
        float step=(u-.684f)/.316f,progress=sm(step);
        float high=sq(sinf(PI*step));
        V toe=mix(take,plant,progress);
        float raise=(.191f+.063f*h(i,k.id,79))*L+abs(dot(plant-take,up))*.339f;
        toe+=up*(high*raise);
        if(k.rib<0&&high>.001f){
            float floor=reef::bedTop(toe.x,toe.z,s.s);
            toe.y=max(toe.y,floor+high*.0026f);
        }
        return {take,plant,toe,high,u};
    }
    Space posture(float q)const{
        auto a=land.court(q);
        float raise=land.lift(a);
        float elevation=L*(.498f+.015f*cosf(q*TAU*2-.638f)+.018f*sinf(1.431f*tick));
        elevation=max(elevation,raise+.076f*L);
        float roll=.033f*sinf(phase)+.012f*sinf(tick*1.869f);
        float tilt=.034f*cosf(phase*2)+.013f*sinf(1.1f*tick);
        V up=a.b*cosf(roll)+a.c*sinf(roll);
        Space origin=local(a.p+a.b*elevation+a.c*(.021f*L*cosf(phase-.12f)),a.a,up,L);
        return origin.pitch(tilt);
    }
    Walker(const Parade&k,const Scene&s,float dt=0):k(k),s(s),land(k,s){
        t=s.s+dt;q=k.cycle(t);L=k.L;phase=q*TAU+k.id*.697f;
        tick=(t-k.t0)*(3.176f+.812f*h(k.id,128))+TAU*h(k.id,37);
        m=posture(q);
        velocity=(land.court(k.cycle(t+.016f)).p-land.court(k.cycle(t-.016f)).p)/.032f;
        for(int i=0;i<6;i++)foot[i]=leg(i);
    }
    Limb leg(int i)const{
        int j=i%3,z=side(i);
        constexpr float rootX[]={-.239f,.011f,.25f};
        constexpr float swerve[]={-.184f,.027f,.167f};
        constexpr float length[]={.621f,.679f,.613f};
        auto at=step(q,i,m.f.b);
        V origin=m.at(rootX[j],-.087f,.333f*z);
        V a=origin+m.dir(swerve[j]*.442f,-.023f,z*.116f);
        V p=at.point;
        V up=m.f.b;
        V axis=un((p-a)-up*dot(p-a,up));
        V longitudinal=un(cross(axis,up))*float(z);
        V tip=p+L*(up*(.196f-.047f*at.release)-axis*.067f+longitudinal*.027f);
        if(k.rib>=0){
            V normal=un(land.surfaceNormal(p)*.838f+up*.162f);
            tip=p+L*(normal*(.216f-.045f*at.release)-axis*.044f+longitudinal*.022f);
        }
        V e=tip-a;
        float span=len(e);V direct=e/max(.00001f,span);
        float l0=L*length[j],l1=L*(.728f+.081f*(j==1));
        float lengthen=max(1.f,span/(l0+l1)*1.006f);
        l0*=lengthen;l1*=lengthen;
        float along=.5f*(span+(l0*l0-l1*l1)/max(.0001f,span));
        float high=sqrtf(max(0.f,l0*l0-along*along));
        V bow=up+longitudinal*(swerve[j]+.13f*at.release);
        V bend=un(bow-direct*dot(bow,direct));
        V knee=a+direct*along+bend*high;
        V wrist=mix(knee,tip,.303f)+L*(axis*.079f+longitudinal*(.017f+.021f*at.release));
        return {origin,a,knee,wrist,tip,p,1-at.release,at.phase};
    }
};
}
