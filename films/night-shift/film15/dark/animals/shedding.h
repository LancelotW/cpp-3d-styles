#pragma once
#include "trawl.h"
namespace animals::trawl {
// At the cut away from the cleft, several of the same species are at
// work on the costal wall. Each withdraws independently. During the turn
// the jaw is almost fixed to the moving surface, then the bend streams
// down the animal, bringing the head clear before the long tail follows.
struct Mouthful {
    float x,theta,L,release,dir,speed,lift;
};
constexpr Mouthful company[]={
    {-1.81f,1.213f,.491f,90.26f,-1.f,.76f,.717f},
    {-1.653f,1.251f,.607f,87.76f,1.f,.684f,.442f},
    {-1.398f,1.274f,.514f,88.419f,1.f,.839f,.681f},
    {-1.447f,1.387f,.616f,89.239f,-1.f,.782f,.598f},
    {-1.231f,1.493f,.384f,90.331f,-1.f,1.061f,.752f},
    {-1.026f,1.644f,.473f,91.373f,1.f,.91f,.275f},
    {-.888f,1.597f,.478f,89.993f,1.f,.844f,.186f},
    {-.789f,1.664f,.451f,88.136f,1.f,.941f,.123f},
    {-.751f,1.429f,.358f,89.244f,-1.f,.911f,.231f},
    {-.64f,1.531f,.571f,91.526f,1.f,.712f,.928f},
    {-.568f,1.454f,.46f,87.957f,1.f,.873f,.671f},
    {-.383f,1.369f,.599f,90.844f,-1.f,.829f,.845f},
    {-.353f,1.248f,.424f,89.078f,1.f,.659f,.357f},
    {-.281f,1.261f,.504f,88.625f,1.f,.768f,.272f},
    {-.062f,1.321f,.494f,90.801f,1.f,.874f,.712f},
    {.087f,1.69f,.509f,91.808f,1.f,.688f,.155f},
    {.417f,1.264f,.667f,92.004f,1.f,.627f,.51f},
    {.844f,1.453f,.511f,91.348f,-1.f,.778f,.393f},
    {.587f,1.631f,.4f,90.774f,1.f,.961f,.716f}
};
inline void tend(sleeve::Eel&e,const Mouthful&k,int id,float t,V*pos){
    float a=t-k.release,seed=h(id,294)*TAU;
    float bite=(t-87)*(.86f+.37f*h(id,23))*TAU+seed;
    float phase=1.683f*bite+.323f*sinf(.323f*bite);
    float hold=min(k.release+.232f,t);
    auto whale=dark::whale(hold);
    float f=(hold-87)*(.89f+.22f*h(id,91))*TAU+seed;
    float x=k.x+.022f*sinf(.476f*f)+.006f*sinf(f);
    float ang=k.theta+.023f*sinf(.36f*f)+.004f*sinf(2.7f*f);
    V at=whale.skin(x,ang);
    V n=un(V(0,cosf(ang)-.042f,-sinf(ang)));
    float thrust=k.speed*max(.0f,a+.2f)*ss(-.2f,.61f,a);
    float rising=ss(-.61f,.63f,a);
    float gap=.004f+.0025f*sinf(f*1.07f)+.008f*q4(sin01(f*.441f))+.156f*rising*rising;
    float dive=(.983f*k.lift-.436f);
    float rise=dive*(.718f+.41f*cosf(.816f*a+.31f*seed));
    float low=ss(1.334f,1.67f,ang);
    float bow=.089f*sinf(1.82f*a+seed)+.049f*sinf(3.376f*a+.38f*seed);
    V shift=V(k.dir*thrust,.214f*rising*(k.lift-.43f)+rise*min(thrust,3.18f)+low*.16f*rising+bow*rising,
              -(.41f+.179f*sinf(1.937f*id))*ss(-.06f,2.326f,a)-(.07f+.17f*h(id,813))*thrust-.281f*k.lift*rising);
    V base=at+n*gap+shift;
    float limit=.027f+dark::bed(base.x,base.z)+.059f*low;
    float stop=max(0.f,.18f+limit-base.y);
    base.y+=stop*(1.f-.126f/(stop+.126f));
    rise*=ss(limit,limit+.31f,base.y);
    base.y=max(limit,base.y);
    pos[0]=base;
    V release=un(V(-k.dir,-rise,.173f+.25f*ss(2.513f,.17f,a)));
    float twist=(h(id,448)-.414f)*1.13f+.276f*sinf(.288f*bite);
    V cling=un(n*.473f-X*k.dir*.327f+Y*(twist-.052f));
    V turn=un(mix(n,cling,ss(-.782f,-.251f,a)));
    for(int j=0;j<sleeve::nodes;j++){
        float u=(j+.5f)/sleeve::nodes;
        float soft=ss(-.326f,.427f,a-u*.597f);
        float peel=ss(.0f,.37f,u);
        V tail=un(mix(turn,cling,peel));
        V aft=un(mix(tail,release,soft));
        V across=un(cross(aft,Y));
        V up=un(cross(across,aft));
        float swing=phase-(8.1f+2.8f*h(id,73))*u;
        float amp=(.513f+.584f*ss(.11f,.781f,u))*(1-(.152f+.271f*h(id,152))*soft);
        float yaw=.066f*sinf(phase*.45f)+amp*sinf(swing);
        float pitch=(.386f+.249f*h(id,355))*cosf(swing*.84f+seed)+(.156f+.156f*h(id,784))*sinf(swing*1.341f);
        V dir=un((aft*cosf(yaw)+across*sinf(yaw))*cosf(pitch)+up*sinf(pitch));
        V next=pos[j]+dir*(e.L/sleeve::nodes);
        if(a<.56f){
            float z=.0098f+.017f*ss(0,.143f,u)-dot(next-at,n);
            if(z>0)next+=n*z;
        }
        next.y=max(dark::bed(next.x,next.z)+e.r[j+1]+.0048f,next.y);
        pos[j+1]=next;
    }
}
// One late fish traces the original footprint in the mud just as the
// shoulder and the outer ribs come adrift. The path is measured along
// the bed rather than through the flank.
inline sleeve::Eel last(Scene&s){
    using namespace sleeve;
    static constexpr Mark course[]={
        {87,{5.31f,.18f,-.799f}},{89,{3.86f,.232f,-1.233f}},
        {91.48f,{2.346f,.158f,-1.509f}},{92.793f,{1.514f,.093f,-1.676f}},
        {93.69f,{.666f,.057f,-1.688f}},{94.721f,{-.191f,.066f,-1.797f}},
        {95.522f,{-.692f,.109f,-1.61f}},{95.944f,{-.769f,.174f,-1.36f}},
        {96.391f,{-.718f,.286f,-1.156f}},{97.177f,{-.512f,.31f,-1.129f}},
        {97.843f,{-.299f,.26f,-1.103f}},{99.048f,{.478f,.177f,-.908f}},
        {100.4f,{1.524f,.164f,-.865f}}};
    Eel e(41,.617f,.031f,s.s-87.f,rgb(119,95,93));
    auto solve=[&](float t,V*pos){
        t+=.287f*arc(t,90.5f,94.8f,97.1f,100.f);
        // The late hagfish pulls ahead of the falling arch. Sample the
        // same faster passage for each trailing link of the spine.
        auto shelter=[&](float u){
            return trawl::track(course,u)+V(.261f,.013f,.008f)*arc(u,96.09f,96.82f,97.51f,98.99f);
        };
        V q=shelter(t);
        q.y+=dark::bed(q.x,q.z);
        pos[0]=q;
        for(int j=0;j<nodes;j++){
            float u=(j+.5f)/nodes;
            float h=t-.831f*u;
            V d=un(shelter(h-.035f)-shelter(h+.035f));
            V z=un(cross(d,Y));
            float a=7.86f*(t-87.f)-8.966f*u;
            float yaw=(.417f+.574f*u)*sinf(a);
            V p=pos[j]+un(d*cosf(yaw)+z*sinf(yaw)+Y*(.245f*sinf(a*1.31f+u)))*(e.L/nodes);
            p.y=max(p.y,dark::bed(p.x,p.z)+.002f+e.r[j+1]);
            pos[j+1]=p;
        }
    };
    V prev[nodes+1];solve(s.s,e.p);solve(s.s-.018f,prev);
    for(int j=0;j<=nodes;j++)e.drift[j]=(e.p[j]-prev[j])/.018f;
    e.velocity=e.drift[0];e.bounds();
    return e;
}
inline void untangle(vector<sleeve::Eel>&pack,const Cast&cast){
    using namespace sleeve;
    struct Pair{int a,b,i,j;float distance;};
    vector<Pair> pairs;
    int n=pack.size();
    for(int i=0;i<n;i++){
        auto&a=pack[i];
        for(int j=0;j<i;j++){
            auto&b=pack[j];
            bool near=true;
            for(int k=0;k<3;k++)if(a.low[k]>b.high[k]+.056f||b.low[k]>a.high[k]+.056f)near=false;
            if(!near)continue;
            for(int x=0;x<=nodes;++x)for(int y=0;y<=nodes;y++){
                float d=(a.r[x]+b.r[y])*1.04f;
                if(len2(a.p[x]-b.p[y])<sq(d+.022f))pairs.push_back({i,j,x,y,d});
            }
        }
    }
    struct Pin{int a,i;V p;float d;};
    vector<Pin> obstacles;
    for(const auto& f:cast.company){
        for(int j=0;j<=f.count;j++){
            float u=j/float(f.count);
            V p=f.ring[j].f.p;
            auto q=f.size(u);
            float wall=max(q.x,max(q.y,q.z))*f.L+.0045f;
            for(int i=0;i<n;i++){
                auto&a=pack[i];
                if(p.z<a.low.z-.15f||p.z>a.high.z+.15f||
                   p.y<a.low.y-.15f||p.y>a.high.y+.15f||
                   p.x<a.low.x-.15f||p.x>a.high.x+.15f)continue;
                for(int k=0;k<=nodes;k++){
                    float d=wall+a.r[k];
                    if(len2(p-a.p[k])<sq(d+.014f))obstacles.push_back({i,k,p,d});
                }
            }
        }
    }
    if(pairs.empty()&&obstacles.empty())return;

    for(auto&e:pack)for(int i=0;i<=nodes;i++)e.rest[i]=e.p[i];
    for(int iter=0;iter<13;iter++){
        for(auto&e:pack){
            for(int i=1;i<nodes;i++){
                V lap=(e.p[i-1]-e.rest[i-1])+(e.p[i+1]-e.rest[i+1])-2*(e.p[i]-e.rest[i]);
                e.p[i]+=lap*.342f+(e.rest[i]-e.p[i])*.019f;
            }
            for(int i=1;i<=nodes;i++){
                V d=e.p[i]-e.p[i-1];
                float target=len(e.rest[i]-e.rest[i-1]);
                V fix=d*(.46f*(1-target/max(.000001f,len(d))));
                e.p[i]-=fix;
                if(i>1)e.p[i-1]+=fix;
            }
        }
        for(auto&v:obstacles){
            auto& p=pack[v.a].p[v.i];
            V d=p-v.p;float l=len2(d);
            if(l>1.e-11f&&l<v.d*v.d)p+=d*((v.d/sqrtf(l)-1)*.954f);
        }
        for(auto q:pairs){
            auto&a=pack[q.a];auto&b=pack[q.b];
            V delta=a.p[q.i]-b.p[q.j];
            float sqd=len2(delta);
            if(sqd>=q.distance*q.distance||sqd<1.e-12f)continue;
            V nudge=delta*((q.distance/sqrtf(sqd)-1.f)*.811f);
            float wa=ss(0,6,q.i),wb=ss(0,6,q.j),w=1/max(.0001f,wa+wb);
            a.p[q.i]+=nudge*(wa*w);
            b.p[q.j]-=nudge*(wb*w);
        }
    }
    for(auto&e:pack)e.bounds();
}
inline vector<sleeve::Eel> released(Scene&s,const Cast&cast){
    using namespace sleeve;
    vector<Eel> pack;
    pack.push_back(last(s));
    if(s.s>97.4f)return pack;
    for(int i=0;i<int(std::size(company));i++){
        auto k=company[i];
        float d=(s.s-k.release)*k.speed;
        if(d>6.162f)continue;
        V pigment=mix(rgb(64,45,58),rgb(132,96,97),h(i,73));
        Eel e(i+21,k.L,.024f+.0089f*h(i,691),s.s-87.f,pigment);
        V prior[nodes+1];tend(e,k,i,s.s,e.p);tend(e,k,i,s.s-.021f,prior);
        for(int j=0;j<=nodes;j++)e.drift[j]=(e.p[j]-prior[j])*(1/.021f);
        e.velocity=e.drift[0];
        e.bounds();
        pack.push_back(e);
    }
    untangle(pack,cast);
    return pack;
}
inline vector<sleeve::Eel> shedding(Scene&s,const Cast&cast){
    auto pack=released(s,cast);
    for(const auto &e:pack)sleeve::animal(s,nullptr,e);
    return pack;
}
}
