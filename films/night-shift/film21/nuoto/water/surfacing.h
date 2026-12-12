#pragma once
#include "curtain.h"
#include "airpath.h"
namespace water::pool {
// In the final close view a bead falling from a chin may take five
// exposures to reach the water. It leaves from the moving wet skin,
// flies under gravity and drag, then makes a ring at its landing place.
struct Surfacing {
    Beads& b;
    const Impact& hit;
    Roil bed;
    struct Flight {
        V p,v;
        float loss;
        inline V position(float t)const{
            float fraction=-expm1f(-loss*t)/loss;
            return p+v*fraction-Y*(9.80665f*(t-fraction)/loss);
        }
        inline V velocity(float t)const{
            float fade=expf(-loss*t);
            return v*fade-Y*(9.80665f*(1.f-fade)/loss);
        }
        float down()const{
            if(p.y<0.f){
                if(v.y<=.0f||position(log1pf(loss*v.y/9.80665f)/loss).y<=.0f)return -1.f;
            }
            float t=(v.y+sqrtf(std::max(.0f,v.y*v.y+19.6133f*std::max(.0f,p.y))))/9.80665f;
            for(int k=0;k<6;k++){
                float y=position(t).y;
                if(fabsf(y)<.000001f)break;
                t-=y/std::min(-.005f,velocity(t).y);
            }
            return t;
        }
    };
    void loose(V p,V speed,float t,float radius,float amount,float tint,uint32_t salt,bool splash=true,
               Beads::Kind kind=Beads::SPRAY)const{
        if(t<.0f||t>.86f||radius<.00021f||p.y<-.014f)return;
        Flight jet{p,speed,.339f+.447f*(.0029f/radius)};
        V q=jet.position(t),v=jet.velocity(t);
        if(splash&&t>.021f&&v.y<0&&q.y<.041f&&radius>.00183f){
            float end=jet.down();
            if(end>0.f&&t>=end){
                V where=jet.position(end);
                bed.contact(where,t-end,radius,-jet.velocity(end).y,salt);
            }
        }
        if(q.y<-.044f)return;
        float dx=dot(b.c.right,v),dy=dot(b.c.up,v);
        float aspect=1.f+std::min(5.11f,.00271f*sqrtf(dx*dx+dy*dy)/radius);
        float fade=ramp(.0f,.012f,t)*ramp(-.033f,.019f,q.y);
        b.drop(q,radius,amount*fade,tint,kind,aspect,atan2f(dx,dy));
    }
    // His first breath comes in spurts. Each small fan of air and water
    // starts on the lips as he lifts his chin. A much finer mist answers
    // the first and second laughs once the two swimmers have seen each other.
    void splutter()const{
        struct Breath{float at,span,speed,width,amount;int count;};
        constexpr Breath pulses[]={
            {102.525f,.074f,.682f,.194f,.83f,23},
            {102.616f,.094f,.982f,.194f,.92f,37},
            {102.741f,.087f,1.813f,.163f,1.f,96},
            {102.837f,.047f,1.327f,.157f,.92f,28},
            {102.957f,.081f,.943f,.145f,.69f,18},
            {103.072f,.049f,.66f,.211f,.54f,12},
            {103.731f,.046f,.74f,.184f,.32f,7},
            {104.017f,.052f,.68f,.171f,.26f,5}
        };
        for(int k=0;k<int(std::size(pulses));k++){
            const auto& z=pulses[k];
            if(hit.t<z.at||hit.t>z.at+z.span+.66f)continue;
            for(int i=0;i<z.count;i++){
                Random rng{uint32_t(7642537+391103*k+34613*i)};
                float exposure=(i+rng())/z.count;
                float at=z.at+exposure*z.span;
                float t=hit.t-at;
                if(t<.0f||t>.654f)continue;
                Ports port;port.get(b.c,at,1);
                V p=port.lips+port.forward*.006f;
                float across=.016f*rng.normal();
                p+=port.right*across+port.up*(.0033f*rng.normal()-.0027f);
                float fan=rng.normal()*.529f+.085f*sinf(9*exposure+k);
                float up=rng.normal()*.684f+(.111f-.207f*exposure);
                V v=port.forward+port.right*(fan*z.width*2.1f)+port.up*(up*z.width*2.91f);
                float pulse=.54f+.46f*bell((exposure-.438f)/.361f);
                v*=z.speed*rng(.481f,1.43f)*pulse;
                v+=Y*(.21f*window(at,102.507f,102.56f,102.669f,102.759f));
                float radius=.00028f+.00143f*sqr(rng())+.00181f*fourth(rng());
                float energy=z.amount*rng(.571f,.993f);
                float tint=rng(.047f,.911f);
                loose(p,v,t,radius,energy,tint,rng.s,true,Beads::SPUTTER);
                // Short beads that have not quite divided at the rim.
                if (radius>.0022f){
                    float offset=.0031f+rng()*.011f;
                    float time=t-offset;
                    loose(p,v*.928f,time,radius*.61f,energy*.89f,.66f,rng.s+17,false);
                }
            }
        }
    }
    void drain(int j)const{
        auto&a=hit.swimmers[j];
        if(a.breach<.091f)return;
        for(int k=0;k<74;k++){
            Random rng{uint32_t(3814727+124199*k+359357*j)};
            int index=k%5,side=k&1;
            float u=(k+rng())/74.f;
            float at=(j?hairTime:capTime)+.103f+1.982f*u*u;
            float t=hit.t-at;
            if(t<.0f||t>.497f)continue;
            Ports anchor;anchor.get(b.c,at,j);
            Ports when;when.get(b.c,at-.017f,j);
            auto point=[&](const Ports& port){
                if(index==0)return port.chin+port.forward*.0048f;
                if(index==1||index==2)return port.ear[side]+port.right*((side?1.f:-1.f)*(j?.018f:.012f));
                return mix(port.ear[side],port.chin,.514f)+port.right*((side?1.f:-1.f)*.022f)+port.forward*.012f;
            };
            V p=point(anchor);
            if(p.y<.007f)continue;
            V speed=(p-point(when))*(.413f/.017f);
            speed+=anchor.forward*rng(.016f,.138f)+anchor.right*((side?1.f:-1.f)*rng(.025f,.176f))-Y*rng(.08f,.52f);
            float r=(.00092f+.0026f*sqr(rng()))*(j?1.f:.817f);
            float alpha=rng(.41f,.961f)*(1.f-.62f*u);
            loose(p,speed,t,r,alpha,rng(.061f,.946f),rng.s);
        }
    }
    void spray(int j)const{
        auto&a=hit.swimmers[j];
        float q=a.breach;
        if(q<-.041f||q>.921f)return;
        int n=j?129:106;
        for(int i=0;i<n;i++){
            Random rng{uint32_t(312403+183131*j+29647*i)};
            float phase=turn*(i+rng())/n;
            float delay=.037f+.023f*sinf(phase*3.17f+1.11f*j)+.016f*std::max(.0f,cosf(phase));
            float start=delay+rng(-.028f,.137f);
            float time=q-start;
            if(time<-.031f||time>.59f)continue;
            auto pose=milo::jumperAt((j?hairTime:capTime)+start,j);
            V outward=around(phase);
            float radius=(j?.104f:.079f)+.263f*std::max(.0f,start-.055f);
            V p=flat(pose.head)+outward*radius+Y*rng(.014f,.068f);
            float energy=rng();
            float rise=(j?1.177f:.878f)*(.196f+.882f*energy);
            float spill=(j?.636f:.514f)*rng(.251f,1.417f);
            float lateral=rng.normal()*.268f;
            V velocity=outward*spill+Y*rise+cross(outward,Y)*lateral;
            int count=int(rng(2.6f,8.72f));
            for(int k=0;k<count;k++){
                float tau=time-rng(-.017f,.027f);
                V v=velocity+V(rng.normal(),rng.normal(),rng.normal())*rng(.027f,.288f);
                float r=.00039f+.00245f*sqr(rng())+.00192f*fourth(rng());
                float amount=rng(.278f,.816f);
                float colour=rng(.093f,.886f);
                loose(p,v,tau,r,amount,colour,rng.s,k==0);
            }
        }
    }
    void shoulders(int j)const{
        auto&a=hit.swimmers[j];
        for(int k=0;k<4;k++){
            auto&arm=a.arms[k];
            if(arm.height<.00031f)continue;
            float wet=clip(arm.height/(j?.021f:.014f));
            for(int i=0;i<57;i++){
                Random rng{uint32_t(715139+317497*j+1399711*k+39133*i)};
                float angle=turn*(i+rng())/57;
                float tremor=1.f+.141f*sinf(angle*6.f+hit.t*8.81f);
                V corner=arm.along*(arm.w*cosf(angle))+arm.across*(arm.h*sinf(angle));
                V source=arm.centre+corner*tremor;
                int n=int(rng(2.3f,7.41f));
                for(int r=0;r<n;r++){
                    V p=source+V(rng.normal(),0,rng.normal())*.025f;
                    float size=rng(.00081f,.0037f);
                    float strength=rng(.185f,.687f)*wet;
                    float seed=rng(.167f,.782f);
                    bed.cell(p,size,strength,seed,.797f,rng.normal()*.371f);
                }
            }
        }
    }
    // The water cannot leave the rim of the cap all at once. A film
    // remains attached on the sides while the opening at the brow clears.
    static bool covers(float q){return q>-.016f&&q<.336f;}
    void collar(int j)const{
        const auto&a=hit.swimmers[j];
        float q=a.breach;
        if(!covers(q))return;
        const auto&ports=a.ports;
        float time=window(q,-.016f,.043f,.154f,.336f);
        constexpr int N=99,M=14;
        struct K { V p;float alpha,edge,air,seed;FilmSample wet,dry; };
        std::vector<K> samples(N*(M+1));
        auto get=[&](int i,int k)->K&{return samples[(i+N)%N+k*N];};
        V junction=(ports.ear[0]+ports.ear[1])*.5f;
        V right=normXZ(ports.right),front=normXZ(ports.forward);
        for(int i=0;i<N;i++){
            float theta=turn*i/N;
            float u=cosf(theta),v=sinf(theta);
            float wave=.46f*cosf(7*theta+.813f*j)+.32f*sinf(11*theta-.141f*j)+.18f*sinf(21*theta+1.638f*j);
            V out=unit(right*u+front*v);
            float width=j?.096f:.076f,depth=j?.115f:.088f;
            float eye=window(q,.018f,.062f,.067f,.133f)*ramp(.391f,.971f,v);
            float side=1.f-ramp(.215f,.789f,v)*ramp(.032f,.127f,q);
            float attached=lerp((j?.076f:.059f),-(j?.086f:.055f),ramp(.018f,.213f,q));
            V lip=junction+right*(u*width)+front*(v*depth)+Y*(attached+.023f*wave);
            float roll=(.023f+.079f*ramp(.039f,.222f,q))*(1.f+.441f*wave);
            V tip=flat(lip)+out*roll;
            tip.y=bed.level(tip)-.009f;
            float height=lip.y-tip.y;
            for(int k=0;k<=M;k++){
                float s=k/float(M),f=1.f-s;
                float random=cloud(7.47f*u+3.63f*f-2.79f*q,8.69f*v+5.33f*f-4.37f*q,471+192*j);
                float ripple=sin(3.14159f*s)*(.0071f*wave+.0191f*(random-.5f));
                V p=mix(lip,tip,f)+out*(ripple-.38f*s*f*roll);
                float torn=ramp(.13f,.324f,q)*(.69f+.37f*s+.14f*wave);
                float wet=time*side*(1.f-.67f*eye)*(1.f-ramp(random+.041f,random+.33f,torn));
                wet*=ramp(.0f,.037f,height)*(.58f+.47f*random);
                auto& a=get(i,k);
                a.p=p;a.alpha=wet;a.edge=.51f*bell((s-.73f)/.183f)*(.64f+.52f*wave);
                a.air=.092f+.273f*f+.198f*random;a.seed=random;
            }
        }
        for(int i=0;i<N;i++)for(int k=0;k<=M;k++){
            auto &a=get(i,k);
            V along=get(i+1,k).p-get(i-1,k).p;
            V up=get(i,std::min(M,k+1)).p-get(i,std::max(0,k-1)).p;
            V normal=unit(cross(along,up));
            a.wet=b.sheets.front.sample(a.p,normal,a.air,a.alpha,a.edge,a.seed);
            a.dry=b.sheets.reflection.sample(a.p,normal,a.air,a.alpha,a.edge,a.seed);
        }
        auto face=[&](const K&a,const K&d,const K&e){
            b.sheets.front.face(a.wet,d.wet,e.wet);
            b.sheets.reflection.face(a.dry,d.dry,e.dry);
        };
        for(int i=0;i<N;i++)for(int k=0;k<M;k++){
            auto&a=get(i,k);auto&d=get(i+1,k);auto&e=get(i,k+1);auto&f=get(i+1,k+1);
            face(a,d,e);face(d,f,e);
        }
    }
    void rise()const{
        if(hit.t<capTime-.296f)return;
        if(covers(hit.swimmers[0].breach)||covers(hit.swimmers[1].breach))
            b.sheets.begin(b.c);
        for(int j=0;j<2;j++){
            bed.patch(j);
            spray(j);drain(j);shoulders(j);collar(j);
        }
        splutter();
    }
};
} // namespace water::pool
