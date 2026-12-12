#pragma once
#include "autumn_garden.h"

namespace october {
namespace garden {
inline float wind(float t){
    return .37f+.31f*window(t,19.73,21.36,25.32,28.36)
             +.36f*window(t,32.74,35.75,39.95,42.25)
             +.81f*window(t,40.23,46.41,51.34,54.77)
             +.17f*bell((t-47.53f)/.62f)+.24f*bell((t-49.38f)/.54f);
}
inline float breeze(V p,float t){
    float a=t*2.78f-p.x*.701f-p.z*.469f;
    return .58f*std::sin(a)+.296f*std::sin(1.675f*a+.565f*p.y)+.307f*std::sin(.876f*t+p.z*.55f);
}
inline V bend(V p,float t,float give){
    float d=(.87f+breeze(p,t))*(give*wind(t));
    return p+V(.67f*d,-.168f*d-.16f*d*d,.73f*d);
}
inline void stick(Scene&s,V a,V b,float r,float rr,int c,int n=4){
    V axis=norm(b-a),u=norm(cross(axis,std::abs(axis.y)>.91f?X:Y)),v=cross(axis,u),prior=u;
    Mat m(c,.86f,0,0,BARK);
    for(int i=1;i<=n;i++){
        float ang=i*tau/n;V d=i==n?u:u*std::cos(ang)+v*std::sin(ang);
        V p=a+prior*r,q=a+d*r,k=b+d*rr,l=b+prior*rr;
        s.smooth(p,q,k,prior,d,d,m);s.smooth(p,k,l,prior,d,prior,m); prior=d;
    }
}
inline void bole(Scene&s,V root,V tip,float radius,float twist,Rng&r){
    int n=16;
    auto mid=[&](float t){return mix(root,tip,t)+V(.054f*std::sin(t*7+twist),0,.086f*std::cos(5*t+twist))*std::sin(t*pi);};
    auto rr=[&](float a,float u){
        float ridges=.062f*std::sin(3*a+u*2)+.063f*std::cos(7*a+u*2.42f+twist)+.021f*std::sin(13*a+u*4.4f);
        return radius*(1.14f-.448f*u+.51f*std::exp(-u*18)+ridges+.099f*bell((u-.952f)/.125f));};
    auto skin=[&](float a,float u,float w=0){return mid(u)+horiz(a)*(rr(a,u)+w);};
    int bark=blend(0x43392c,0x766444,r.f());
    for(int i=0;i<n;i++)for(int j=0;j<13;j++){
        float a=i*tau/n,b=(i+1)*tau/n,u=j/13.f,v=(j+1)/13.f;
        V na=horiz(a),nb=horiz(b),A=skin(a,u),B=skin(b,u),C=skin(b,v),D=skin(a,v);
        Mat m(tint(bark,.97f+.118f*std::sin(11.4f*i+twist)+.065f*r.pm()),.801f,0,0,BARK);
        s.smooth(A,B,C,na,nb,nb,m);s.smooth(A,C,D,na,nb,na,m);
    }
    // The scales on a London plane peel off in irregular plates.
    for(int i=0;i<136;i++){
        float a=r.f(0,tau),w=r.f(.062f,.371f),u=r.f(.034f,.934f),h=r.f(.017f,.089f);
        float d=r.pm()*.166f;
        int colours[]={0x938671,0x75654c,0x61533f,0x88795d,0x392e24,0x4b3724};
        Mat m(tint(colours[r.i(6)],r.f(.88,1.129)),.845,0,0,BARK);
        V a0=skin(a,u,.0028f),a1=skin(a-w*.59f,u+h*.257f,.003f),
          a2=skin(a-w*.398f+d,u+h*.87f,.003f),a3=skin(a+d+w*.288f,u+h,.004f),
          a4=skin(a+w*.5f,u+h*.335f,.003f),e=skin(a+d*.22f,u+h*.5f,.0034f);
        s.tri(a0,a1,e,m);s.tri(a1,a2,e,m);s.tri(a2,a3,e,m);s.tri(a3,a4,e,m);s.tri(a4,a0,e,m);
    }
    for(int j=0;j<8;j++){
        float a=tau*(j+r.f(-.4,.4))/8;
        V p=skin(a,.104f),q=root+horiz(a)*radius*r.f(2.34f,4.02f);
        q.y=-.049f;
        V k=mix(p,q,.511f)-Y*.098f;
        stick(s,p,k,radius*.54f,radius*.33f,bark,7);stick(s,k,q,radius*.33f,.021f,bark,6);
    }
}

// One spray is several close groups on an elbowed twig. The green interiors
// are retained in the gold plane trees. Red trees carry copper in the depths.
inline void spray(Scene&s,V tip,float t,float size,int colour,int count,int quality,Rng&r){
    float g=wind(t),v=breeze(tip,t),phase=r.f(0,tau);r.f();
    float sway=.19f*g*std::sin(4.348f*t+1.07f*tip.x+.73f*tip.y);
    V ctr=tip+V(.48f*sway,-.35f*std::abs(sway),.62f*sway);
    V loc[5];int hue[5];
    for(int i=0;i<5;i++){
        loc[i]=r.jitter()*V(.43,.334,.397);
        hue[i]=tint(blend(colour,0xe5bd43,r.f(0,.114f)),r.f(.763f,1.175f),r.pm()*8.69f);
    }
    for(int i=0;i<count;i++){
        V q=loc[i%5]+r.jitter()*V(.498f,.393f,.478f);
        V p=ctr+q*size;
        p.y-=size*(.067f+.186f*std::abs(q.x*q.z));
        float flutter=std::sin((8.392f+2.449f*r.f())*t+phase+r.f(0,5.23f));
        p+=V(.025,.073,.027)*(flutter*g);
        float angle=r.f(0,tau)+.43f*g*(flutter+v);
        V flat=horiz(angle),tangent=side(angle);
        float a=.26f-.87f*r.f()+.502f*flutter*g+.251f*v;
        float b=.54f*r.pm()+.353f*flutter*g;
        float radius=r.f(.058f,.139f)*(quality==2?.93f:quality==1?1.19f:1.55f)*(1.0f+.169f*q.y);
        V u=tangent*(radius*(.662f+r.f()*.35f))+Y*(radius*b);
        V w=(flat*std::cos(a)+Y*std::sin(a))*radius;
        int pigment=tint(hue[i%5],r.f(.835f,1.139f)+.198f*q.y+.052f*q.z);
        if(r.f()<.089f)pigment=blend(pigment,0x768231,r.f(.35f,.852f));
        Mat m(pigment,.77f,0,0,FOLIAGE);
        V l=p-u*.857f,k=p+u*.91f,tail=p-w*.83f,point=p+w*1.235f;
        s.tri(l,tail,k,m);
        s.tri(l,k,point+Y*(radius*.24f),m);
        if(quality==2&&i%6==1){
            V h=p+u*.268f+w*.611f;
            s.tri(h,h+u*.716f+w*.248f,h+u*.157f-w*.61f,m);
        }
    }
}

struct Tree {
    V p;
    float height,radius,girth,twist;
    int colour,quality;
};
inline void plane(Scene&s,float t,Tree tree,int n){
    Rng r(n);auto [p,h,span,w,phase,c,level]=tree;
    int arms=level==2?9:level==1?7:6;
    V top=p+V(.162*std::sin(phase*2),h,.131f*std::cos(phase));
    if(level>=1)bole(s,p,top,w,phase,r);
    else stick(s,p,top,1.13f*w,.71f*w,0x554233,8);
    // The trees have been pollarded back from the diagonal walk. Their
    // windward branches leave a narrow gap facing the late sun.
    const bool west=p.x-.535f*p.z<-.56f;
    auto trim=[&](V pt){
        float edge=(west?-2.82f:1.208f)+.197f*std::sin(2.13f*pt.z+pt.y);
        float q=pt.x-.535f*pt.z-edge;
        float cut=west?-std::max(0.f,q):std::max(0.f,-q);
        return pt+V(.739f,0,-.373f)*cut;
    };
    for(int i=0;i<arms;i++){
        float angle=tau*(i+r.f(-.24,.23))/arms+phase;
        V d=horiz(angle),across=side(angle);
        float a=r.f(.82f,.991f),len=span*r.f(.679f,1.12f),slope=r.f(.44f,.922f);
        if(i==0||i==arms-1){len*=.51f;slope*=2.12f;}
        if(i==2||i==3)slope*=.61f;
        V base=mix(p,top,a);
        V elbow=base+d*(len*.244f)+across*r.f(-.247,.257)+Y*(slope*len*.48f);
        V fork=base+d*(len*.624f)+across*r.f(-.351,.339)+Y*(slope*len*.717f);
        V end=base+d*len+across*r.f(-.287,.294)+Y*(slope*len);
        elbow=trim(elbow);fork=trim(fork);end=trim(end);
        V e1=bend(elbow,t,.015f),f1=bend(fork,t,.042f),t1=bend(end,t,.091f);
        float g=w*r.f(.345f,.532f);
        int bark=tint(0x51402a,r.f(.751f,1.192f));
        stick(s,base,e1,g,g*.65f,bark,level?7:5);
        stick(s,e1,f1,g*.689f,g*.399f,bark,level?6:4);
        stick(s,f1,t1,g*.411f,g*.109f,bark,4);
        int nc=level==2?6:level==1?5:4;
        for(int j=0;j<nc;j++){
            float u=(j+r.f(.141f,.909f))/nc;
            auto key=[&](V a,V b,V c){return u<.43f?mix(a,b,u/.43f):mix(b,c,(u-.43f)/.57f);};
            V root=key(elbow,fork,end),k=key(e1,f1,t1);
            float z=r.f(.255f,.701f),hand=j%2?1:-1;
            V dst=root+d*(z*span*.409f)+across*(span*hand*r.f(.211f,.507f));
            dst.y+=span*r.f(-.1f,.364f);
            dst=trim(dst);
            V node=mix(root,dst,.549f)+Y*.213f+across*r.f(-.221f,.208f);
            node=trim(node);
            V b1=bend(node,t,.108f),d1=bend(dst,t,.135f);
            stick(s,k,b1,g*.261f,g*.143f,bark,4);
            stick(s,b1,d1,g*.143f,g*.052f,bark,3);
            int nt=level==2?5:level==1?4:3;
            int major=blend(c,r.f()<.6f?0xf2b62b:0x88451b,r.f(.02f,.301f));
            for(int l=0;l<nt;l++){
                float t0=(l+r.f(.13f,.907f))/nt;
                V join=mix(b1,d1,t0);
                V twig=mix(node,dst,t0)+r.jitter()*V(.545,.486,.528)*(span*.356f);
                twig.y+=r.f(-.317,.281);
                V tip=bend(trim(twig),t,.216f);
                stick(s,join,tip,g*.091f,g*.019f,bark,3);
                int pigment=tint(major,r.f(.825f,1.174f));
                int leaves=level==2?69:level==1?56:41;
                if(level==0)leaves=34;
                spray(s,tip,t,r.f(.437,.819)*(span*.393f),pigment,leaves,level,r);
            }
        }
    }
}
inline void cypress(Scene&s,float t,V p,float h,float width,int id){
    Rng r(id);
    stick(s,p,p+Y*(h*.87f),width*.141f,.041f,0x483928,6);
    constexpr int n=11;
    V prev[n];for(auto&a:prev)a=p+Y*(h*.049f);
    for(int j=1;j<=18;j++){
        float y=j/18.f;
        float rad=width*std::pow(std::max(0.f,std::sin(y*pi)),.456f)*(1.23f-.604f*y);
        V tip=bend(p+Y*(h*y),t,.181f*y*y);
        V next[n];
        for(int i=0;i<n;i++)next[i]=tip+horiz(i*tau/n+.11f*r.pm())*(rad*r.f(.838,1.151))+Y*(.21f*r.pm());
        for(int i=0;i<n;i++){
            int k=(i+1)%n;
            int c=tint(0x3f552f,r.f(.71f,1.136f)+.067f*y);
            V na=norm(horiz(i*tau/n)+Y*.11f),nb=norm(horiz(k*tau/n)+Y*.11f);
            if(j>1)s.smooth(prev[i],prev[k],next[k],na,nb,nb,Mat(c,.88f,0,0,FOLIAGE));
            s.smooth(prev[i],next[k],next[i],na,nb,na,Mat(c,.88f,0,0,FOLIAGE));
            if(j>1)for(int l=0;l<5;l++){
                V a=mix(prev[i],next[i],r.f());
                s.tri(a+X*.066,a-X*.082,a+Y*r.f(.045,.263)+horiz(i*tau/n)*.115f,
                      Mat(tint(c,r.f(.76,1.31)),.83f,0,0,FOLIAGE));
            }
        }
        for(int i=0;i<n;i++)prev[i]=next[i];
    }
}
inline void shrub(Scene&s,V p,float h,float radius,int pigment,float t,Rng&r){
    s.ball(p+Y*(.29f*h),V(radius,h*.561f,radius*.79f),Mat(tint(pigment,.714f),.92f,0,0,FOLIAGE),7,4);
    float dx=.024f*wind(t)*breeze(p,t);
    for(int i=0;i<218;i++){
        V d=norm(V(r.pm(),r.f(-.13f,1),r.pm()));
        V q=p+Y*(.23f*h)+d*V(radius,h*.66f,radius*.808f)*r.f(.887f,1.215f)+X*dx;
        V u=horiz(r.f(0,tau))*r.f(.023,.077),k=Y*r.f(.036,.101)+d*.031f;
        s.tri(q-u,q+u,q+k,Mat(tint(pigment,r.f(.681,1.244)+.136f*d.y),.89f,0,0,FOLIAGE));
    }
}
inline void planting(Scene&s,float t){
    Rng r(93502);
    for(int i=0;i<96;i++){
        bool edge=i<55;
        float z=edge?r.f(-7.96f,-7.16f):r.f(-18.43f,-8.15f);
        float x=edge?r.f(-13.0f,13.0f):r.f(-15.5f,15.5f);
        if(std::abs(walk(z)-x)<1.74f)continue;
        int colours[]={0x51682f,0x6c7230,0x606727,0x75823a,0x364b29,0x87772e,0x916426};
        shrub(s,V(x,-.04,z),r.f(.369,.98),r.f(.42,.96),colours[r.i(7)],t,r);
    }
    for(int i=0;i<17;i++){
        float x=r.f(-18.68f,18.68f),z=r.f(-24.8f,-13.7f);
        float u=x-.535f*z;
        if(u>-3.291f&&u<1.462f)x+=u<-.9f?-3.291f-u:1.462f-u;
        cypress(s,t,{x,-.06,z},r.f(3.746f,8.1f),r.f(.485f,1.033f),11132+i*14);
    }
    cypress(s,t,{2.853,-.013,-17.85},5.793f,1.121f,18419);
    cypress(s,t,{4.668,-.006,-18.4},5.192f,.643f,17258);
    for(int i=0;i<65;i++)shrub(s,V(r.f(-13.7f,13.7f),-.015,r.f(-26.f,-20.45f)),
                               r.f(1.1f,2.38f),r.f(.83f,1.85f),i%3?0x465a30:0x887731,t,r);
    // Above the avenue a low copper-orange limb frames the doors. Keep an
    // opening in the opposite crown for the shaft of light across the floor.
    Tree forms[]={
        {{3.892,-.011,-5.205},1.922,2.989,.218,1.968,0xe29418,2},
        {{-5.783,-.011,-5.462},2.321,2.622,.254,3.241,0xde7822,2},
        {{-2.95,-.03,-9.317},1.863,2.746,.192,4.378,0xd7a218,1},
        {{1.843,-.04,-8.276},2.826,2.437,.143,2.774,0xcc9c28,1},
        {{7.96,-.008,-5.193},1.773,2.646,.183,4.784,0xd7ac28,1},
        {{-8.831,-.025,-8.671},2.078,2.900,.173,1.338,0xb38416,1},
        {{-2.382,-.027,-14.171},2.121,3.213,.153,1.336,0x99a328,1},
        {{5.445,-.036,-12.94},1.713,3.348,.149,2.786,0xc5ad30,0},
        {{-6.13,-.02,-15.86},1.863,3.051,.211,4.131,0xc36019,0},
        {{-11.064,-.023,-11.451},1.913,3.23,.184,2.138,0xd3821c,0},
        {{10.624,-.037,-9.904},1.874,3.76,.162,1.518,0x8e8026,0},
        {{4.162,-.042,-19.137},1.688,3.111,.139,1.671,0x9c561d,0},
        {{-2.289,-.017,-23.113},2.016,4.105,.264,3.378,0xbf861b,0},
        {{-16.831,-.022,-5.19},1.782,2.685,.188,1.691,0x9a7926,0},
        {{-21.571,-.025,-5.577},1.618,3.146,.236,5.745,0x9f8626,0},
        {{-16.362,-.025,-10.441},1.927,3.368,.194,1.268,0xbe831c,0}};
    int seed=9182;
    for(auto &tree:forms)plane(s,t,tree,seed+=49317);
}
} // garden
} // october
