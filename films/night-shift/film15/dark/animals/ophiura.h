#pragma once
#include "pebble.h"
namespace animals::ophiura {
using driftwood::Space;
enum Surface {DISC=380,SHIELD,ABORAL,SPINE,PODIUM,GRANULE};
struct Brittle:driftwood::Studio{
    Orbit body;
    Mat disc,segment,crest,shard,barb,foot,wax;
    float R;
    int id;
    Brittle(Scene&s,const Plot&k,float span):Studio(s,span),body(k,s.shot,s.s),R(k.R),id(k.id){
        float tint=h(id,713),light=h(id,719),pearl=h(id,603);
        V cord=mix(rgb(147,83,68),rgb(197,152,99),tint);
        V spot=mix(rgb(145,81,59),rgb(191,141,88),light);
        if(id%3==1){
            spot=mix(rgb(92,47,44),rgb(147,77,54),tint);
            cord=mix(rgb(178,96,53),rgb(202,113,68),pearl);
        }
        if(id%3==0){
            spot=mix(rgb(119,102,99),rgb(157,121,94),light);
            cord=mix(rgb(191,159,115),rgb(168,151,130),pearl);
        }
        V lime=mix(rgb(221,201,166),rgb(218,189,143),tint);
        disc=Mat(spot,.221f,DISC,.531f,.132f);
        segment=Mat(cord,.231f,ABORAL,.48f,.177f);
        crest=Mat(mix(lime,spot,.442f),.332f,SHIELD,.418f,.138f);
        shard=Mat(mix(lime,cord,.289f),.268f,GRANULE,.453f,.112f);
        barb=Mat(mix(lime,cord,.484f),.351f,SPINE,.417f,.296f);
        foot=Mat(mix(spot,rgb(128,85,61),.542f),.361f,PODIUM,.372f,.287f);
        wax=Mat(mix(spot,cord,.258f),.293f,GRANULE,.39f,.199f);
    }
    Space facing(float angle)const{
        V a=horizon(angle);
        return {{body.centre,a,Y,cross(a,Y)},R};
    }
    void shield()const{
        auto b=facing(body.turn);
        int steps=max(5,2*g.sides-1);
        float phase=h(id,713)*21.f;
        net(s,steps,steps*2,disc,[&](float u,float v)->Point{
            float t=v*TAU;
            float y=-cosf(PI*u);
            float l=powf(max(.0001f,sinf(PI*u)),.535f);
            float band=cosf(5*t);
            float w=1.f+.049f*band+.026f*sinf(11*t+phase)+.014f*sinf(21*t+5.37f*u);
            float radius=l*w*(.902f+.054f*y);
            float height=.048f+y*(.286f+.096f*(1-l))-.041f*band*sq(l)*ss(-.44f,.46f,y);
            V uv(radius*cosf(t),height,radius*sinf(t));
            return {b.on(uv),uv};
        });
        if(g.q==0)return;
        for(int j=0;j<5;j++){
            auto a=facing(body.turn+TAU*j/5.f);
            for(int side:{-1,1}){
                auto x=a.moved({.652f,.299f,.177f*side}).yaw(.368f*side).pitch(-.251f);
                lens(x,{0,0,0},{.294f,.073f,.127f},crest,max(4,g.sides),4);
                if(g.q>=3)for(int k=0;k<4;k++){
                    lens(x,{.169f-.11f*k,.065f,.011f*side},{.062f,.021f,.039f},shard,5,3);
                }
            }
            if(g.q>=2){
                auto a1=facing(body.turn+TAU*(j+.531f)/5.f);
                lens(a1,{.247f,.408f,0},{.152f,.049f,.154f},wax,6,4);
                lens(a1,{.513f,.376f,0},{.104f,.041f,.181f},wax,6,4);
            }
        }
        if(g.q>=3){
            bool sh=s.shadow;s.shadow=false;
            int n=g.q>3?138:65;
            for(int j=0;j<n;j++){
                float angle=j*2.398284f;
                float r=.871f*sqrtf((j+.36f)/n);
                float rim=r/.954f;
                float height=.048f+(.286f+.096f*(1-rim))*sqrtf(max(0.f,1.f-powf(rim,3.738f)))
                    -.041f*cosf(5*angle)*sq(rim);
                V p=b.at(r*cosf(angle),height,r*sinf(angle));
                float radius=R*(.024f+.032f*h(j,id,37));
                s.ball(p,radius,j%7==2?shard:wax,5,3);
            }
            s.shadow=sh;
        }
    }
    void appendage(int i,const Ray&r,const Ray& before)const{
        int slices[]={12,18,29,47,83};
        int samples=slices[g.q],sides=max(4,g.sides);
        auto axes=[&](float u){
            V d=un(r.centre(u+.0084f)-r.centre(u-.0084f)),v=un(cross(d,Y));
            float twist=.26f*sinf(16.91f*u+body.beat+i*3.11f);
            V y=un(cross(v,d)),b=y*cosf(twist)+v*sinf(twist);
            return Axes{r.centre(u),d,b,un(cross(d,b))};
        };
        Mat plate=segment;plate.base*=.862f+.242f*r.age;
        V drift[84];
        for(int j=0;j<samples;j++){
            float u=(j+.5f)/samples;
            drift[j]=(r.centre(u)-before.centre(u))*80.f;
        }
        net(s,samples,sides,plate,[&](float u,float v)->Point{
            Axes a=axes(u);
            float tone=u*r.parts,angle=TAU*v;
            float y=cosf(angle),z=sinf(angle);
            float joint=.918f+.078f*sin01(tone*TAU);
            float height=.728f+.124f*q4(z)+.099f*ss(.461f,.79f,y);
            float rad=r.rad(u)*joint;
            float scute=rad*y*height*(1.f+.173f*sq(z));
            float keel=rad*(.101f-.071f*sq(z));
            return {a.at(0,keel+scute,z*rad),{tone,y,z}};
        },true,false,drift);
        if(g.q<1)return;
        bool old=s.shadow;s.shadow=false;
        int count=std::clamp(int(r.parts),16,67);
        int step=g.q==1?4:g.q==2?2:1;
        for(int j=2;j<count-1;j+=step){
            float u=(j+.381f)/count;
            float width=r.rad(u);
            if(width*detail(s,r.p[0])<.391f)break;
            Axes q=axes(u);
            s.velocity=drift[min(samples-1,int(u*samples))];
            if(g.q>=3&&j%2==0){
                V p=q.at(0,width*.673f,0);
                s.ball(p,q.a*(width*.642f),q.b*(width*.242f),q.c*(width*.622f),j%7<2?wax:shard,6,3);
            }
            for(int side:{-1,1}){
                int n=g.q>=3?3:g.q>=2?2:1;
                for(int k=0;k<n;k++){
                    float roll=.544f-.479f*k;
                    float f=h(j+93*side,i+67*k,id);
                    V from=q.at(-width*(.196f+.091f*k),width*roll,width*(.756f+.111f*k)*side);
                    V out=q.dir(.643f+.78f*f,.41f-.407f*k,(.86f+.497f*f)*side);
                    float reach=width*(1.118f+.637f*r.age)*(.766f+.5f*f);
                    V end=from+out*reach;
                    spike(from,end,width*(.17f-.018f*k),width*.0124f,barb,3);
                }
                if(g.q>=3&&u<.736f){
                    float phase=body.beat*2.795f-j*.658f;
                    V lower=q.at(.062f*width,-.151f*width,.673f*side*width);
                    V feel=lower+q.dir(.334f*sinf(phase),-.676f,side*(.503f+.295f*cosf(phase)))*width;
                    spike(lower,feel,.157f*width,.066f*width,foot,3);
                }
            }
        }
        s.shadow=old;
    }
    void draw()const{
        bool old=s.shadow;V v=s.velocity;
        Orbit oldPose(body.site,s.shot,s.s-.0125f);
        s.velocity=(body.centre-oldPose.centre)*80.f;
        shield();
        for(int i=0;i<5;i++)appendage(i,Ray(body,i),Ray(oldPose,i));
        s.velocity=v;s.shadow=old;
    }
};
inline void colour(const Hit&hit,Mat&m,V&n){
    V uv=hit.uv;
    float x=uv.x,y=uv.y,z=uv.z;
    if(m.tag==ABORAL){
        float joint=gaussian((fr(x+.061f*y+.064f*z)-.911f)*8.4f);
        float hoop=.56f+.404f*sin01(1.1421f*x+.873f*y);
        float fore=ss(.735f,.958f,abs(z));
        float rib=ss(.68f,.91f,y)*(.47f+.51f*sq(sinf(x*4.74f)));
        float ruddy=noise(.619f*x+.233f*y,2.331f*z+3.719f*y,926);
        V chalk=rgb(217,182,123);
        m.base=mix(m.base,chalk,.344f*fore+.361f*rib);
        m.base*=.341f+.68f*hoop+.228f*(ruddy-.5f)-.273f*joint;
        n=stipple(n,.088f*sinf(x*TAU)+.136f*joint,.088f*(ruddy-.5f));
    }else if(m.tag==DISC){
        float r=hypotf(x,z),a=atan2f(x,z);
        float under=ss(.223f,-.084f,y);
        float rough=fb(12.71f*x,13.26f*z,310);
        float shield=cosf(5*a+3.67f)+.362f*rough;
        float gaps=ss(.247f,.764f,r)*ss(.291f,.957f,shield);
        float whorl=sin01(32.f*r+2.331f*rough+1.76f*shield);
        m.base=mix(m.base,rgb(231,189,143),.241f*whorl+.228f*ss(.712f,.893f,rough));
        m.base*=.966f+.539f*(rough-.5f)-.339f*gaps-.384f*under;
        n=stipple(n,.23f*(rough-.5f),.118f*whorl);
    }else if(m.tag==SHIELD||m.tag==GRANULE){
        float flank=ss(.366f,.927f,abs(z));
        m.base*=1.035f-.361f*flank-.311f*ss(.317f,-.174f,y);
    }
}
constexpr Plot bank[]={
    {1,-.287893f,-.372678f,.0132f,-.482f,144.357f,-1,.736f},
    {2,.895158f,-.587003f,.0217f,-1.924f,146.128f,3,.961f},
    {3,1.889440f,-.725879f,.0175f,-.362f,148.773f,-1,.471f},
    {4,2.986158f,-.619180f,.0207f,2.604f,150.171f,-1,1.f},
    {5,3.726f,-.338f,.0131f,2.281f,150.865f,1,.858f}
};
constexpr Plot fringe[]={
    {6,-.448f,-1.269f,.0214f,1.593f,100.39f,-1,.934f},
    {7,-1.234f,-.036f,.0176f,-2.338f,102.711f,1,.496f},
    {8,-.041f,-1.513f,.0124f,.793f,101.271f,-1,.717f}
};
constexpr Plot sediment[]={
    {9,-1.604341f,-1.226446f,.0187f,1.331f,152.76f,-1,.886f},
    {10,-.454f,-1.513f,.0199f,-1.141f,153.78f,-1,.632f},
    {11,.351f,-1.649f,.0142f,2.27f,154.72f,0,.654f},
    {12,1.689f,-1.224f,.0214f,2.733f,155.903f,-1,.741f},
    {13,-.717f,-2.427f,.0173f,-.245f,154.018f,2,.611f},
    {14,-2.66f,-2.284f,.0179f,2.953f,155.082f,-1,.38f},
    {15,-2.368f,-3.738f,.0157f,-1.944f,158.64f,4,.671f},
    {16,-2.113f,-3.687f,.0241f,1.208f,158.177f,0,.947f},
    {17,-.018f,-3.651f,.0172f,.328f,158.965f,-1,.631f},
    {18,.361f,-4.033f,.0149f,2.18f,159.114f,-1,.567f},
    {19,-3.528f,-1.308f,.0232f,-.695f,155.25f,2,.719f},
    {20,-4.289f,-1.636f,.0168f,1.454f,154.802f,-1,.58f},
    {21,2.91f,-1.196f,.0178f,1.623f,155.083f,-1,.937f}
};
inline void bottom(Scene&s){
    auto sample=[&](const Plot&k){
        V origin=dark::ground(k.x,k.z);
        float span=k.R*15.6f*detail(s,origin);
        if(span<7.54f||!s.visible(origin,k.R*9.37f))return;
        Brittle(s,k,span).draw();
    };
    if(s.shot==dark::VAULT)for(auto&k:fringe)sample(k);
    if(s.shot==dark::PARISH||s.shot==dark::CITY)for(auto&k:bank)sample(k);
    if(s.shot==dark::CITY)for(auto&k:sediment)sample(k);
}
}
