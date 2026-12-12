#pragma once
#include "squat.h"
namespace animals::driftwood {
inline void Miner::abdomen()const{
    constexpr float width[]={.34f,.358f,.355f,.324f,.281f,.252f,.211f};
    constexpr float span[]={.113f,.129f,.131f,.127f,.116f,.132f};
    constexpr float bend[]={.143f,-.139f,-.578f,-1.067f,-1.855f,-2.657f};
    constexpr float height[]={.123f,.138f,.132f,.12f,.104f,.083f,.068f};
    V joint=b.at(.365f,.038f);
    Space aft=b;
    for(int j=0;j<6;j++){
        float twitch=.026f*sinf(t*.911f-j*.456f)+.014f*cosf(phase*.681f-j*.254f);
        Space a=b.pitch(bend[j]+twitch);
        a.f.p=joint;
        auto surface=[&](float u,float angle){
            float y=cosf(angle),z=sinf(angle);
            float w=mix(width[j],width[j+1],u);
            float side=q4(z)*(.837f+.163f*sin01(4.636f*u+j));
            float flare=.008f+.0152f*ss(.641f,.986f,u);
            float tip=(.076f-.004f*j)*side;
            float r=mix(height[j],height[j+1],u);
            float suture=.017f*gaussian((u-.77f)*13.96f)*ss(.112f,.788f,y);
            float x=mix(-.052f,span[j]+.048f,u)+(.027f+.068f*u)*side;
            float scale=z*(w+flare*side+.018f*ss(-.824f,-.231f,y));
            return a.at(x,(r+.015f*sinf(u*PI)+suture)*y-tip,scale);
        };
        int n=max(3,g.steps);
        net(s,n,g.rings,dye.cuticle,[&](float u,float v)->Point{
            float x=v*TAU;return {surface(u,x),{u,cosf(x),sinf(x)}};
        });
        if(g.q>=2){
            auto rim=[&](float u){return surface(.812f+.033f*sinf(14.93f*u+j),(u-.5f)*3.441f);};
            thread(s,g.steps+3,max(3,g.sides-3),dye.merus,rim,
                   [&](float u){return L*(.0054f+.012f*arc(u,.01f,.151f,.746f,.996f));},a.f.a);
            if(g.q>=3)for(int side:{-1,1})for(int i=0;i<6;i++){
                float u=.13f+.174f*i+.081f*h(i,j,id);
                V p=surface(.632f,u*side);
                V d=a.dir(.0153f,.023f,.017f*side);
                spike(p,p+d,L*.009f,L*.0012f,dye.thorn,4);
            }
        }
        joint=a.at(span[j]);aft=a;
    }
    Space pad=aft.pitch(-.357f);
    pad.f.p=joint;
    for(int j=0;j<8;j++){
        float side=(j-3.5f)/3.5f;
        float x=.191f-.052f*sq(side);
        petal(pad.at(-.04f,0,.132f*side),pad.at(x,.018f,.231f*side),pad.dir(0,0,.049f),
               pad.dir(0,.052f,.01f*side),dye.merus,L,.67f);
    }
}
// Mid-joint collars and the hard comb on each merus are part of the
// moving shell. The walking legs lead the folded grooming pair.
inline void Miner::stride(int i,const Limb& before)const{
    auto leg=w.foot[i];
    V chest=s.velocity;
    V coxa=(leg.coxa-before.coxa)*80.f,knee=(leg.knee-before.knee)*80.f;
    V wrist=(leg.wrist-before.wrist)*80.f,ankle=(leg.ankle-before.ankle)*80.f;
    V toeSpeed=(leg.point-before.point)*80.f;
    int side=w.side(i),j=i%3;
    float stock=(.927f+.147f*h(i,id,144))*(1-.048f*j);
    float scale=stock*L;
    V up=b.f.b;
    V axis=un(leg.knee-leg.coxa),normal=un(leg.wrist-leg.coxa);
    V out=un(cross(axis,b.f.a))*float(-side);
    if(dot(out,up)<0)out=-out;
    spike(leg.root,leg.coxa,scale*.081f,scale*.092f,dye.joint,g.sides);
    endcap(leg.coxa,scale*.079f,dye.carpus);
    s.velocity=(coxa+knee)*.5f;
    shank(leg.coxa,leg.knee,out*(scale*.047f),scale*.094f,scale*.068f,dye.merus);
    s.velocity=knee;
    endcap(leg.knee,scale*.075f,dye.joint);
    s.velocity=(knee+wrist)*.5f;
    shank(leg.knee,leg.wrist,b.f.c*(scale*.041f*side),scale*.081f,scale*.056f,dye.carpus);
    s.velocity=wrist;
    endcap(leg.wrist,.058f*scale,dye.joint);
    V bulge=un(b.f.c*float(side)+.36f*up);
    s.velocity=(wrist+ankle)*.5f;
    shank(leg.wrist,leg.ankle,bulge*(scale*.023f),scale*.051f,scale*.036f,dye.limb);
    s.velocity=ankle;
    endcap(leg.ankle,.0327f*scale,dye.joint);
    V hoof=leg.point;
    V angle=un(leg.point-leg.ankle);
    V front=b.f.a*scale;
    auto toe=[&](float u){
        return curve(leg.ankle,leg.ankle+angle*(scale*.094f)+.022f*front,hoof-.055f*front+up*(scale*.051f),hoof,u);
    };
    s.velocity=(ankle+toeSpeed)*.5f;
    thread(s,g.steps,max(3,g.sides-2),dye.talon,toe,
        [&](float u){return scale*(.00191f+.0263f*ss(1.f,.003f,u));},b.f.a);
    if(g.q<2)return;
    s.velocity=knee;
    V calf=un(leg.ankle-leg.wrist);
    V a=un(cross(calf,b.f.a));
    if(dot(a,bulge)<0)a=-a;
    for(int k=0;k<8;k++){
        float u=.095f+.113f*k;
        V p=mix(leg.coxa,leg.knee,u)+out*(scale*(.079f+.024f*sinf(PI*u)));
        float spur=.032f+.026f*h(i,k,id);
        spike(p,p+out*(scale*spur)+axis*(scale*.028f),scale*.0164f,scale*.0018f,dye.thorn,4);
        if(g.q>=3){
            V c=mix(leg.wrist,leg.ankle,u)+a*(scale*(.047f+.008f*sinf(PI*u)));
            float rail=.023f+.029f*h(k,i,id);
            spike(c,c+(a*rail+calf*.0187f)*scale,scale*.012f,scale*.00078f,dye.ridge,3);
        }
    }
    V bend=leg.knee-normal*(scale*.061f);
    for(int k=-1;k<=1;k++){
        V p=bend+front*(.042f*k);
        spike(p,p+(up*.099f+.036f*normal)*scale,.019f*scale,.0019f*scale,dye.thorn,4);
    }
    if(g.q>=3){
        bool sh=s.shadow;s.shadow=false;
        for(int k=0;k<9;k++){
            V p=toe(.118f+.087f*k);
            spike(p,p-front*(.032f-.0011f*k)+axis*(.007f*scale),.0076f*scale,.00032f*scale,dye.talon,3);
        }
        for(int k=0;k<10;k++){
            float u=.052f+.088f*k;
            V p=mix(leg.wrist,leg.ankle,u)+bulge*(scale*.039f);
            float reach=.031f+.079f*h(i,k,591);
            V d=bulge*reach+calf*(.031f+.046f*h(i,id,k))+b.f.a*(.063f*(h(i,k,77)-.5f));
            spike(p,p+d*scale,scale*.00341f,scale*.0004f,dye.bristle,3);
        }
        s.shadow=sh;
    }
    s.velocity=chest;
    if(j==2){
        float flex=sin01(t*2.658f+1.734f*side);
        V start=b.at(.285f,-.073f,.324f*side);
        V elbow=b.at(.514f,.019f,(.482f+.037f*flex)*side);
        V end=b.at(.227f+.147f*flex,.113f+.062f*flex,.405f*side);
        shank(start,elbow,b.dir(0,-.035f),L*.034f,L*.024f,dye.carpus);
        shank(elbow,end,b.dir(-.023f,.023f),L*.021f,L*.013f,dye.limb);
        for(int k=-1;k<=1;k+=2){
            spike(end,end+b.dir(-.074f,.021f*k,-.018f*side),.014f*L,.0031f*L,dye.ridge,4);
        }
    }
}
}
