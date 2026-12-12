#pragma once
#include "loaf.h"
#include "orchard.h"
#include "wear.h"
namespace pompeii {
inline void oliveLeaf(const Pen&p,V start,V tip,V middle,float width,M pigment){
    V normal=norm(cross(tip-start,Y));
    V last[7];Rand g{81374};
    for(int i=0;i<=22;i++){
        float u=i/22.f;
        V ridge=bezier(start,mix(start,middle,.83f),mix(tip,middle,.61f),tip,u);
        float breadth=width*sqrtf(max(0.f,1-sq(2*u-1)))*(.494f+.221f*u);
        V prev;
        for(int j=0;j<=6;j++){
            float v=j/3.f-1;
            V q=ridge+normal*(v*breadth)+Y*breadth*(.31f*v*v+.21f*v*sinf(6*u)+.027f*sinf(u*21.75f));
            if(i&&j)p.quad(last[j-1],last[j],q,prev,pigment.dim(g(.841f,1.177f)));
            if(i&&j==3)p.rod(q,last[j],.017f*(1.1f-.79f*u),pigment.dim(1.729f),4);
            if(j)last[j-1]=prev;
            if(j==6)last[j]=q;
            prev=q;
        }
    }
}
inline void olive(const Pen&p,float k,float pick){
    M green(mix(V(.047,.049,.013),V(.241,.197,.041),pick));
    green=green.finish(OLIVE);green.metal=.032f;green.rough=.257f;
    if(pick<.23f)green=M({.052,.025,.024},.024,.224,OLIVE);
    auto r=p.shift(rx(pi*.5f));
    r.profile({{0,-1.24f*k},{.194f*k,-1.21f*k},{.547f*k,-.977f*k},{.727f*k,-.614f*k},
        {.823f*k,.086f*k},{.771f*k,.581f*k},{.593f*k,.947f*k},{.397f*k,1.089f*k},{.206f*k,1.122f*k},
        {.14f*k,1.058f*k},{.044f*k,1.037f*k},{0,1.023f*k}},green,27,.017f);
    r.bulb({0,1.059f*k,0},{.094f,.052f,.097f},burnt,10,6);
}
inline T sprigPose(const Beat&a){
    // A cut end rests under two olives. The exposed tip lifts, turns and
    // folds down in the wind, with only a little flex at the pinned end.
    if(a.shot!=BLAST)return {};
    float t=float(a.t);
    float wind=.163f*pulse(t,80.807f,.047f)+.329f*pulse(t,81.37f,.12f)
               +.623f*pulse(t,81.56f,.134f)+.867f*pulse(t,81.859f,.138f);
    float flutter=.731f+.197f*sinf(36.428f*t)+.092f*cosf(58.351f*t);
    float damp=smooth(82.22f,81.964f,t);
    float snap=wind*flutter*damp;
    float spill=smooth(81.756f,82.213f,t);
    V heel(-4.596f,2.29f,-1.38f);
    return at(heel)*ry(-.519f*snap-.874f*spill)*rx(.492f*snap+.077f*spill)*
           rz(-.184f*snap+.091f*spill)*at(-heel);
}
inline void plate(const Pen&base,const Beat&a) {
    auto q=base.local(a.tray);auto lathe=q.shift(rx(-pi*.5f));
    M black({.068,.032,.017},.061,.336,GLAZED);
    q.profile({{.01f,.137f},{2.87f,.147f},{2.98f,.015f},{3.26f,.015f},{3.36f,.327f},{4.23f,.391f},
        {5.626f,.722f},{6.738f,1.176f},{7.43f,1.692f},{7.589f,1.911f},{7.506f,2.01f},{7.27f,1.981f},{6.32f,1.474f},
        {5.487f,1.147f},{4.11f,.916f},{2.497f,.833f},{0,.821f}},black,105,.0051f);
    lathe.torus(7.489f,1.955f,.091f,clay.dim(.953f),137,9);
    lathe.torus(6.783f,1.707f,.061f,clay.dim(.673f),133,7);
    lathe.torus(3.163f,.139f,.112f,clay.dim(.663f),127,9);
    fig(q.local(at({-2.231f,1.095f,-2.847f})*rz(.157f)*rx(-.036f)),1.786f);
    fig(q.local(at({1.877f,1.113f,-2.7f})*rz(-.331f)*ry(.395f)),1.774f);
    fig(q.local(at({.057f,1.277f,2.133f})*ry(.245f)*rx(-.831f)*rz(-.496f)),1.95f,true);
    constexpr V olives[]={{-4.531,1.884,-1.07},{-4.238,1.911,1.37},{-3.08,1.791,3.524},{-1.168,1.82,4.657},
        {1.277,1.853,4.233},{2.551,1.916,2.671},{3.98,1.92,1.155},{4.83,2.137,-.832},{-2.546,1.774,1.313},{2.61,1.768,.557}};
    Rand g{256735};
    for(auto v:olives)olive(q.local(at(v)*ry(g(-1.98f,1.98f))*rx(g(-.27f,.26f))),g(.791f,1.112f),g());
    M leaf=M({.097,.121,.041},.013,.572,LEAF);
    auto stem=q.shift(sprigPose(a));
    if(a.shot==BLAST)stem.g=base.s.add(stem.f,-4518);
    stem.rope({-4.596f,2.29f,-1.38f},{-5.786f,2.13f,-2.583f},{-6.344f,2.214f,-4.21f},{-9.451f,3.091f,-6.114f},.091f,leaf.dim(.642f),16,6);
    for(int i=0;i<10;i++){
        float t=i*.0971f,u=.352f*i;
        V from=bezier({-4.596f,2.29f,-1.38f},{-5.786f,2.13f,-2.583f},{-6.344f,2.214f,-4.21f},{-9.451f,3.091f,-6.114f},t);
        V to=from+ground((i%2?2.87f:4.62f)+.096f*sinf(u))*g(2.693f,4.61f)+Y*g(-.734f,1.482f);
        oliveLeaf(stem,from,to,(from+to)*.5f+Y*g(.547f,1.871f),g(.597f,1.044f),leaf.dim(g(.74f,1.46f)));
    }
}
inline void selvedge(const Pen&p,const Beat&a){
    auto q=p.local(a.desk);
    constexpr int width=72,height=121;
    V prev[width+1];
    auto drape=[&](float u,float v){
        float x=20.763f+u*9.04f-.996f*v;
        float w=sin(u*4.504f+.863f*sin(v*5.1f)+.22f*u*v);
        float edge=powf(abs(u),9.53f);
        float z=-22.149f+v*53.61f+1.427f*u;
        float t=smooth(6.731f,11.873f,z);
        float y=.055f+.0141f*sin(x*1.9f+z);
        y+=t*(.143f+.132f*u+.073f*sq(w));
        y+=t*(.391f*fall(u+.326f+v*.162f,.182f)+.873f*fall(u-.373f-.418f*(v-.667f),.113f)
           +.294f*fall(u-.13f+.537f*(v-.511f),.117f)+.326f*fall(u+.742f-.177f*sinf(5.3f*v),.096f));
        y+=t*(.106f*sq(sinf(13.7f*u+1.73f*v))+.076f*noise(7*u,5*v));
        y+=t*.28f*edge;
        y+=.021f*sinf(u*32+v*23);
        x+=.72f*sinf(z*.155f)*t+.168f*edge*sinf(z*.719f);
        float twist=smooth(7.887f,24.911f,z)*smooth(81.62f,82.673f,a.t);
        y+=twist*(.331f+.662f*sq(sinf(4.019f*u+6.317f*v-a.t*7.284f))+.19f*cosf(u*21.7f-a.t*4.171f));
        x+=twist*(.813f+.349f*sinf(3.446f*a.t+6.713f*v));
        if(a.shot==BLAST){
            // The oblique heel of the pressure wave catches the free
            // selvedge. The plate pins the far half. Woven material
            // pulled into a fold shortens in the direction of the gust.
            float hinge=smooth(10.43f,16.9f,z);
            float adv=float(a.t)-81.477f-.097f*u-.0047f*(z-15.f);
            float luff=fall(adv,.077f)+.528f*fall(adv-.124f,.061f);
            float crest=fall(z-17.449f-3.427f*u-24.38f*adv,3.466f);
            float free=fall(u+.86f,.963f);
            float high=hinge*(.479f+.521f*free)*luff*smooth(81.781f,81.658f,a.t);
            float dent=fall(u+.743f-.026f*(z-12.f)-.11f*sin(adv*22.f),.147f);
            float prickle=hinge*fall(float(a.t)-80.795f-.017f*u,.071f);
            y+=high*(.219f+3.179f*crest+1.167f*free+.724f*dent-.216f*w)
              +prickle*(.213f+.329f*free+.093f*w);
            x+=high*(1.092f+.614f*crest+.322f*dent)+prickle*.196f;
            z-=high*(.482f+1.248f*smooth(10.f,21.f,z));
        }
        if(z>25.3f){
            float b=z-25.3f;float l=min(1.f,b*.214f);
            z=25.3f+1.498f*sinf(l*1.678f)+.343f*sq(w)*b;
            y-=l*.81f+b*smooth(0,1.11f,b);
        }
        return V(x,y,z);
    };
    M azure({.022,.066,.104},.02,.83,LINEN);
    for(int j=0;j<=height;j++){
        V last;
        for(int i=0;i<=width;i++){
            V v=drape(i*2.f/width-1,float(j)/height);
            int band=min(i,width+1-i);
            M m=(band==2||band==5||band==7)?linen.dim(1.857f):band==6?clay.finish(LINEN):azure;
            if(j&&i)q.quad(prev[i-1],prev[i],v,last,m);
            if(j&&(i==1||i==width))q.rod(v,prev[i],.071f,azure.dim(1.19f),5);
            if(i)prev[i-1]=last;
            if(i==width)prev[i]=v;
            last=v;
        }
    }
    Rand g{34565};
    for(int edge:{-1,1})for(int i=0;i<209;i++){
        float v=g(.106f,.998f),t=min(1.f,v+g(.002f,.012f));
        V start=drape(edge,v),end=drape(edge,t);
        V out=X*(edge*g(.026f,.191f))+Y*g(.036f,.147f);
        q.rope(start,mix(start,end,.31f)+out,mix(start,end,.56f)+out*.54f,end,g(.006f,.017f),i%6?azure.dim(1.28f):linen,5,3);
    }
    for(int i=0;i<121;i++){
        V v=drape(2.f*i/120-1,1);
        q.rod(v,v+V(g(-.167f,.16f),-g(.378f,1.173f),g(-.123f,.15f)),g(.013f,.026f),i%5?azure:linen,4);
    }
}
inline void slab(const Pen&p,const Beat&a){
    auto q=p.local(a.desk);
    for(int i=0;i<5;i++){
        float z=-27.148f+11.67f*i;
        q.shift(at({0,-1.268f,z})*rx(-pi*.5f)).bevel({0,0,0},{96.9f,11.623f,2.536f},.167f,.094f,oak.dim(.872f+.08f*h2(i,33)),oak.dim(.61f));
    }
    q.box({0,-3.841f,-3.98f},{95.96f,3.729f,58.047f},oak.dim(.464f));
    Rand g{937772};
    for(int i=0;i<946;i++){
        float radius=g(.017f,.091f),angle=g(-pi,pi),r=g(10.181f,17.31f);
        V c=V(2,0,.79f)+ground(angle)*r;
        if(c.x<-7.1f&&c.z>1.86f)continue;
        if(i%4)radius*=.531f;
        c.y+=.012f*radius;
        q.bulb(c,{radius*1.31f,radius*.537f,radius},grit.dim(g(.351f,1.167f)),4,3);
    }
    useMarks(q);selvedge(p,a);
}
}
