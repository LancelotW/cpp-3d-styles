#pragma once
#include "studio.h"
namespace loge {
// Utrecht silver wool. Each broad lock carries its own score marks,
// darker roots and several filaments drawn just clear of the mass.
inline void Maker::coif()const{
    const auto&H=f.head;
    Random rng(85694);
    auto p=[&](float x,float y,float z){return H(x,y,z);};
    auto root=[&](float a){
        float edge=.107f-.038f*sq(sinf(a))-.105f*step(.994f,2.272f,abs(a))-.052f*step(1.72f,2.74f,abs(a));
        return edge+.0038f*sinf(a*3-.072f)+.0028f*cosf(a*7.f+.37f);
    };
    auto hair=[&](float u,float v){
        float a=(2*u-1)*pi,fall=root(a);
        float b=asinf(clamp((fall-.003f)/.166f,-.987f,.987f));
        float phi=lerp(b,pi*.499f,v);
        float lobe=.0043f*cosf(a*13.204f-2.5f*phi)+.0024f*sinf(28*a+1.619f*phi);
        float grow=.0037f*step(.11f,.71f,v);
        float z=(.139f+lobe)*cosf(a)*cosf(phi)-.0101f-.013f*step(1.1f,2.86f,abs(a));
        return p((.144f+lobe)*sinf(a)*cosf(phi)+.0041f*cosf(phi),.003f+(.166f+grow)*sinf(phi),z);
    };
    surface(res(77,31),res(31,13),hair,[&](float u,float v,int i,int j){
        float light=.34f+.46f*v+.13f*noise(i,j,71)+.081f*sinf(21*u*tau+3*v);
        return fade(dusk,white,clamp(light));
    },.143f,true);
    auto lock=[&](V p0,V p1,V p2,V p3,float fullWidth,float lift,
                  float curl,float taper,M colour,int tufts,float air=0.f){
        int nu=res(16,7),nv=res(20,7);
        V centre=H.p-H.z*.009f;
        float seed=rng(-pi,pi);
        auto section=[&](float q){
            V c=bez(p0,p1,p2,p3,q);
            V d=unit(bez(p0,p1,p2,p3,min(1.f,q+.007f))-bez(p0,p1,p2,p3,max(0.f,q-.007f)));
            V n=normalTo(c-centre,d);
            V wide=spin(unit(cross(d,n)),d,curl*(q-.39f));
            n=unit(cross(wide,d));
            float w=.60f+.44f*sinf(pi*powf(q,.774f));
            w*=1.f-taper*step(.60f,1.f,q);
            float h=.57f+.48f*sinf(pi*powf(q,.842f));
            // The buried end of each wave disappears beneath the next.
            // Avoid an exposed flat cut at short locks near the temples.
            float root=.047f+.953f*step(0.f,air>1.11f?.131f:.069f,q);
            h*=root;w*=sqrtf(root);
            return Slice{c,wide*(w*fullWidth),n*(h*lift)};
        };
        auto fibre=[&](float a,float t,float r=1.f){
            auto k=section(t);
            float angle=a+.173f*sinf(5.27f*t+seed)*(.21f+.79f*t);
            float rough=.047f*sinf(11*angle+3*t+seed)+.0381f*cosf(6*angle-2*t)+.0133f*cosf(19*angle+1.78f*t+seed);
            return k.p+(k.u*cosf(angle)+k.v*sinf(angle))*(r+rough);
        };
        surface(nu,nv,[&](float q,float t){return fibre(tau*q,t);},[&](float q,float t,int i,int j){
            float lift=.249f+.51f*sinf(pi*q)+.19f*sinf(pi*t)+.16f*noise(i,j,9142);
            return fade(dusk,colour,clamp(lift))*(.94f+.109f*noise(i,241));
        },.224f,true);
        int count=trim(tufts);
        for(int i=0;i<count;i++){
            float a=pi*(i+rng(.052f,.947f))/count;
            float start=rng(.003f,.29f),end=rng(.61f,.99f);
            if(i%8==0){start=.0f;end=1.f;}
            float r=rng(.984f,1.113f),width=rng(.00024f,.00079f);
            float slip=rng(-.027f,.057f);
            if(i%9==0){r+=rng(.063f,.17f)+air*.04f;width*=.654f;}
            M dye=fade(dusk,white,rng(.19f,1.f));
            if(i%7==0)dye=M(234,224,205,HAIR);
            if(i%13==0)dye=M(103,89,80,HAIR);
            V prev=fibre(a,start,r);
            int kmax=res(12,5);
            for(int j=1;j<=kmax;j++){
                float t=lerp(start,end,float(j)/kmax);
                float bump=sinf(pi*float(j)/kmax);
                V q=fibre(a+slip*t+.018f*sinf(15.2f*t+a),t,r+.036f*bump);
                line(prev,q,width*(.52f+.59f*bump),dye);
                prev=q;
            }
        }
    };
    // Low, looped chignon, just below the arch of the crown.
    float motion=.0032f*f.hairDrag;
    V bun=p(-.003f,-.034f+motion,-.143f);
    stud(bun,H.x,H.y,{.114f,.099f,.087f},grey,27,19);
    for(int k=0;k<7;k++){
        float u=k/6.f,side=k%2?1:-1;
        float rise=.0073f*side;
        V a=p(-.082f+.004f*k,.014f-.013f*k,-.115f);
        V d=p(.08f,-.053f+.013f*k,-.091f);
        lock(a,bun+H.orient({-.145f,rise+.101f-.199f*u,-.091f}),
               bun+H.orient({.113f,rise+.155f-.263f*u,-.101f}),d,.025f,.014f,63,.41f,white,18);
    }
    for(int side:{-1,1}){
        float s=side;
        auto q=[&](float x,float y,float z){return p(s*x,y,z);};
        // A fan from an off-centre part, turning back over the ear in
        // finger waves. Different lengths on the two sides betray her
        // hat pin. The forward roll dips just above the arched brow.
        for(int k=0;k<6;k++){
            float w=k/5.f,stagger=side<0?.006f:.0f;
            float dx=.0118f-.0061f*w;
            V a=p(-dx,.094f+.085f*w-.015f*w*w+.0021f*s,.103f-.129f*w);
            V b=q(.034f+.013f*w,.146f+.047f*w,.134f-.077f*w);
            V c=q(.135f+.022f*w,.130f+.029f*w+stagger,.071f-.065f*w);
            V d=q(.115f+.002f*w,.024f+.0151f*w+stagger,.036f-.128f*w);
            lock(a,b,c,d,.0242f+.0075f*(1-w),.0138f+.0032f*(1-w),
                 33*s-.86f*k,.27f,fade(grey,white,.76f+.17f*w),46,1);
        }
        // The shadow under the roll gives the lower hairline its edge.
        lock(p(-.006f,.096f,.085f),q(.044f,.107f,.131f),
             q(.115f,.109f,.087f),q(.124f,.033f,.048f),.0191f,.0123f,18.1f*s,.34f,
             fade(grey,white,.33f),39);
        for(int k=0;k<4;k++){
            float w=k/3.f;
            V a=q(.062f+.025f*w,.091f-.041f*w,.078f-.008f*w);
            V b=q(.114f+.010f*w,.082f-.047f*w,.071f+.009f*s);
            V c=q(.174f-.009f*w,.047f-.035f*w,-.021f-.011f*w);
            V d=q(.110f+.007f*w,-.067f-.013f*w+motion,-.121f-.017f*w);
            lock(a,b,c,d,.0214f-.0041f*w,.0191f-.0047f*w,-35.f*s,.57f,fade(grey,white,.89f-.174f*w),41,1.32f);
        }
        // Two peeking temple curls and an escaped wisp.
        lock(q(.091f,.059f,.065f),q(.128f,.042f,.049f),q(.102f,.021f,.062f),
             q(.113f,-.008f,.022f),.0112f,.0083f,44.f*s,.929f,grey,28);
        V hook=q(.1137f,.041f,.034f);
        cord(hook,q(.134f,.001f,.041f),q(.1008f,.003f,.046f),q(.106f,-.026f+motion,.036f),
             .00166f,.00018f,white,16,true);
        V curl=q(.126f,-.043f,-.058f);
        lock(q(.136f,.008f,-.017f),q(.161f,-.053f,-.037f),q(.124f,-.106f,-.097f+motion),
             q(.086f,-.071f,-.117f),.0212f,.014f,85.f*s,.23f,grey,28,1.f);
        for(int k=0;k<trim(12);k++){
            V p0=curl+H.x*rng(-.004f,.011f);
            cord(p0,q(.153f,-.052f,-.026f),q(.119f,-.101f,-.081f+motion),q(.091f,-.071f,-.126f),
                 rng(.00027f,.00061f),.00013f,fade(grey,white,rng()),10);
        }
    }
}
}
