#pragma once
#include "mesh.h"
namespace animals::trawl {
// Two very different ways of making headway in the still water. The
// macrourid steers with the spiny pectorals, power a long way aft. The
// eelpout rower starts a bend very much closer to the head.
enum Kind { GRENADIER, EELPOUT };
enum Skin { ARMOUR=200, PELT, SAIL, FAN, IRIS, BROW, BONE, THROAT };
struct Station{float u,top,sole,beam;};
template<int N>inline V breadth(const Station(&p)[N],float u){
    int i=0;while(i+2<N&&u>p[i+1].u)++i;
    auto part=[&](int i){const auto& k=p[i];return V(k.top,k.sole,k.beam);};
    auto deriv=[&](int i){
        int a=max(0,i-1),b=min(N-1,i+1);
        return (part(b)-part(a))/(p[b].u-p[a].u);
    };
    float delta=p[i+1].u-p[i].u,t=sat((u-p[i].u)/delta);
    return mix(part(i),part(i+1),sm(t))+(deriv(i)*(1.f-t)-deriv(i+1)*t)*(t*(1.f-t)*delta);
}
// Dorsal, ventral and half breadth as fractions of relaxed length.
// A canted bony rostrum and a short underslung mouth. The second dorsal
// follows the long low line of the rat-tail, far beyond the viscera.
inline V section(Kind k,float u){
    static constexpr Station rat[]={
        {0,.0026f,.0017f,.0013f},{.006f,.0108f,.009f,.010f},
        {.022f,.023f,.0145f,.022f},{.035f,.0288f,.0265f,.0287f},
        {.055f,.0387f,.0345f,.0368f},{.081f,.0481f,.0413f,.0438f},
        {.122f,.0537f,.0554f,.048f},{.165f,.0603f,.0617f,.0468f},
        {.186f,.063f,.065f,.0446f},{.212f,.0645f,.0666f,.0424f},
        {.265f,.0621f,.062f,.041f},{.328f,.0523f,.051f,.0346f},
        {.411f,.042f,.0367f,.025f},{.517f,.0325f,.0286f,.0165f},
        {.642f,.024f,.0227f,.0102f},{.768f,.0164f,.0159f,.0064f},
        {.857f,.0116f,.0106f,.0045f},{.946f,.005f,.0046f,.0028f},
        {.991f,.0023f,.0022f,.0017f},{1,.0001f,.0001f,.0002f}};
    static constexpr Station pout[]={
        {0,.001f,.001f,.001f},{.004f,.012f,.0095f,.012f},
        {.014f,.0208f,.0175f,.021f},{.028f,.0304f,.0253f,.0289f},
        {.056f,.0376f,.0347f,.0359f},{.079f,.0409f,.0414f,.0361f},
        {.112f,.0429f,.0462f,.0386f},{.14f,.0427f,.0476f,.0389f},
        {.162f,.0437f,.0471f,.0363f},{.192f,.0446f,.0461f,.034f},
        {.252f,.0444f,.0434f,.0308f},{.37f,.041f,.039f,.024f},
        {.485f,.038f,.033f,.019f},{.588f,.0342f,.029f,.014f},
        {.737f,.028f,.023f,.0091f},{.873f,.0206f,.0181f,.0059f},
        {.936f,.0163f,.0159f,.0038f},{.971f,.0126f,.012f,.0025f},
        {.991f,.0074f,.0078f,.0015f},{1,.0002f,.0002f,.0002f}};
    return k==GRENADIER?breadth(rat,u):breadth(pout,u);
}
struct Motion{
    Kind kind;
    int id;
    float L,t,phase,swim,twist,tick,belly,beam,fade,operculum,opening;
    bool rat;
    V body,wing,lower;
    Motion(Kind k,int id,float L,float t,float tempo):kind(k),id(id),L(L),t(t),rat(k==GRENADIER){
        float offset=h(id,311)*TAU;
        float f=(rat?(1.058f+.372f*h(id,711)):(1.293f+.502f*h(id,46)))*tempo;
        tick=(t-90.f)*f*TAU;
        float shortPhase=offset+tick*.179f;
        phase=tick+offset+.91f*sinf(shortPhase)+.22f*cosf(shortPhase*1.86f);
        swim=.578f+.414f*ss(-.53f,.286f,sinf(shortPhase*1.21f+.5f));
        twist=.076f*sinf(phase*.42f+.24f)+.039f*cosf(shortPhase*1.23f);
        belly=.91f+.21f*h(id,938);
        beam=.91f+.208f*h(id,788);
        fade=h(id,921);
        float take=phase*.716f+offset;
        opening=.15f+.67f*q4(sin01(take+.36f))+.179f*sin01(phase*1.048f);
        operculum=.275f+.44f*sin01(take-.654f)+.282f*sin01(phase*.986f-.46f);
        if(rat){
            body=mix(rgb(80,69,62),rgb(144,134,120),fade)*(.94f+.17f*h(id,93));
            lower=mix(rgb(137,115,99),rgb(180,167,142),h(id,9));
            wing=mix(rgb(70,65,61),rgb(112,107,96),fade);
        }else{
            body=mix(rgb(95,60,38),rgb(151,121,91),fade)*(.884f+.21f*h(id,93));
            lower=mix(rgb(148,121,89),rgb(207,177,138),h(id,9));
            wing=mix(rgb(114,80,52),rgb(159,125,83),fade);
            if(id==75){
                body=rgb(81,50,36);wing=rgb(103,69,47);lower=rgb(132,97,71);
            }
        }
    }
    float eyeX()const{return rat?.079f:.0537f;}
    float eyeR()const{return rat?.0245f:.0138f;}
    float eyeA()const{return rat?1.196f:.948f;}
    float vent()const{return rat?.171f:.144f;}
    float valve(float y)const{
        float f=y+.115f;
        return vent()+(.013f-.058f*f*f)+.0065f*f;
    }
    V size(float u)const{
        V q=section(kind,u);
        float flesh=ss(.033f,.21f,u)*ss(.766f,.29f,u);
        q.y*=mix(1.f,belly,flesh);q.z*=mix(1.f,beam,.765f+.235f*flesh);
        q.y+=.0064f*opening*arc(u,rat?.021f:.003f,.044f,.066f,.143f);
        return q;
    }
};
struct Swimmer : Motion{
    static constexpr int count=56;
    struct Link{Axes f;V v;};
    Link ring[count+1];
    // History is sampled in physical seconds. Ease from a rigid opercular
    // skull into a sequence of delayed turns. Integrate unit tangents down
    // the notochord so amplitude never changes the arc length of the fish.
    template<class Path>
    Swimmer(Kind kind,int id,float L,float t,float tempo,Path path):Motion(kind,id,L,t,tempo){
        constexpr float dt=.0144f;
        auto integrate=[&](float sec,V out[count+1]){
            Motion beat(kind,id,L,sec,tempo);
            V tip=path(sec),v=(path(sec+.037f)-path(sec-.037f))/.074f;
            float speed=len(v);
            float history=L/(speed+.45f*L);
            V head=un(-v);if(len2(head)<.5f)head=un(path(sec-.12f)-path(sec+.12f));
            if(len2(head)<.5f)head=X;
            V dir[13];
            for(int i=0;i<=12;i++){
                float old=sec-(i/12.f)*history;
                V aft=un(path(old-.043f)-path(old+.043f));
                dir[i]=len2(aft)<.5f?head:aft;
            }
            float load=ss(.14f,1.3f,speed/L);
            float fluke=(rat?.682f:.946f)*(.61f+.49f*load)*beat.swim;
            float shear=rat?.83f:1.13f;
            out[0]=tip;
            for(int i=0;i<count;++i){
                float u=(i+.5f)/count;
                float wave=max(0.f,(u-(rat?.172f:.108f))/(rat?.828f:.892f));
                float lag=wave*wave*.345f+wave*.655f;
                V a=un(mix(head,spline(dir,lag),ss(.05f,.36f,wave)));
                Axes f=frame(out[i],a);
                float bend=fluke*wave*(1.314f-.307f*wave);
                float yaw=bend*sinf(beat.phase-TAU*shear*(.36f*u+.64f*wave))
                          +.189f*bend*sinf(beat.phase*1.353f-TAU*1.657f*u)
                          +.014f*sinf(beat.phase+1.207f);
                float turn=.036f*sinf(beat.phase-1.54f-6.13f*wave)*wave;
                V tangent=un(a*cosf(yaw)+f.c*sinf(yaw)+f.b*turn);
                out[i+1]=out[i]+tangent*(L/count);
            }
        };
        V p[count+1],a[count+1],b[count+1];integrate(t,p);integrate(t-dt,a);integrate(t+dt,b);
        V bank=un(p[0]-p[6]);
        float heel=.334f*dot(un(path(t+.126f)-path(t+.042f))-un(path(t-.042f)-path(t-.126f)),cross(bank,Y));
        for(int i=0;i<=count;i++){
            V d=un(p[min(i+1,count)]-p[max(i-1,0)]);
            float u=i/float(count),rot=twist+.051f*u*sinf(phase-5.83f*u)-heel*(1-u);
            ring[i]={frame(p[i],d,rot),(b[i]-a[i])*(.5f/dt)};
        }
    }
    Axes axis(float u)const{
        float q=sat(u)*count;int i=min(count-1,int(q));float t=q-i;
        const auto& a=ring[i].f;const auto& b=ring[i+1].f;
        return {mix(a.p,b.p,t),un(mix(a.a,b.a,t)),un(mix(a.b,b.b,t)),un(mix(a.c,b.c,t))};
    }
    V velocity(float u)const{
        float q=sat(u)*count;int i=min(count-1,int(q));return mix(ring[i].v,ring[i+1].v,q-i);
    }
    V bodyPoint(float u,float theta,float fat=0)const{
        Axes a=axis(u);V p=size(u);
        float y=cosf(theta),z=sinf(theta);
        float w=p.z,d=y*(y>0?p.x:p.y);
        if(u<.29f){
            float r=hypotf((u-eyeX())/eyeR(),(acosf(clip(y,-1,1))-eyeA())*(rat?1.85f:2.66f));
            float g=(u-valve(y))/.009f;
            w+=eyeR()*(.19f*gaussian((r-1.03f)*3.67f)-.071f*gaussian(1.15f*r));
            w+=arc(y,-.965f,-.654f,.616f,.977f)*(.0055f*gaussian(g+.5f)-.00272f*gaussian((g-.292f)*2.f))*operculum;
            float nose=ss(.069f,0,u);
            d+=nose*.0031f*rat;
            w+=.0031f*arc(u,.025f,.044f,.063f,.118f)*gaussian((y+.53f)*5.6f);
        }
        return a.at(0,L*(d+fat*y),L*z*(w+fat));
    }
};
}
