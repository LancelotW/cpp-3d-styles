#pragma once
#include "stage.h"

namespace coast {
// Reconstruct all four real toe placements from the same alternating support
// phases as the rig, once for a render process. This is independent of edit order.
struct StepMark{V p,dir;float width,depth,time;};
inline const vector<StepMark>& tracks(){
    static const auto list=[](){
        vector<StepMark> list;
        const int freq=16;
        auto prev=block(0);
        for(int it=1;it<88*freq;it++){
            float s=it/float(freq);
            Blocking b=block(s);
            for(int id=0;id<5;id++){
                auto &a=prev.crabs[id],&c=b.crabs[id];
                if(!c.visible||!a.visible||c.legs<.68f||c.p.y>.165f||c.phase-a.phase<.0003f)continue;
                for(int j:{-1,1})for(int pair=0;pair<=1;pair++){
                    float phase=(j==1?.0f:.5f)+(pair?.48f:0.f)+.047f*pair*j;
                    float t=floorf(c.phase+phase-.292f)-phase+.292f;
                    if(t<=a.phase)continue;
                    float u=sat((t-a.phase)/(c.phase-a.phase));
                    V f=un(mix(facing(a.yaw),facing(c.yaw),u)),r=cross(f,Y);
                    float side=.311f+(pair?0:.027f)+.018f*h(1,j,27+id+pair);
                    float lead=pair?-.083f:.263f;
                    V p=mix(a.p,c.p,u)+(r*(side*j)+f*lead)*c.D;
                    V dir=un(mix(f,un(c.velocity),.27f)+r*(j*.57f));
                    float accent=(.64f+.34f*h(it,id,j*3-pair))*(s>78&&id==0?1.24f:1.f);
                    list.push_back({p,dir,c.D*(id==0?(s>78?.0521f:.0341f):.0298f),accent,s-(1-u)/freq});
                }
            }
            prev=b;
        }
        return list;
    }();
    return list;
}
// The contact field and crushed wet grains are registered to world-space. The
// small lip of sand facing away from every footprint catches a line of sunlight.
struct Pressure{
    static constexpr int W=1920,H=1260;
    static constexpr float R=28.0f,Ox=24.2f,Oz=34.55f;
    Pic imprint;
    Pressure():imprint(W,H){}
    void dimple(V p,V dir,float r,float amount,float shape=1.74f){
        float x=(p.x+Ox)*R,z=(p.z+Oz)*R;
        int extent=ceilf(r*R*(shape+.35f))+1;
        if(x<-extent||z<-extent||x>W+extent||z>H+extent)return;
        float inv=1.f/(r*R),il=1.f/shape;
        for(int j=max(0,int(z)-extent);j<=min(H-1,int(z)+extent);j++){
            for(int i=max(0,int(x)-extent);i<=min(W-1,int(x)+extent);i++){
                float dx=(i-x)*inv,dz=(j-z)*inv;
                float a=(dx*dir.x+dz*dir.z)*il,b=dx*dir.z-dz*dir.x;
                b+=a*a*.247f;
                float length=a*a+b*b*(1.f+.363f*a);
                if(length>1.42f)continue;
                float rim=ss(1.26f,.668f,length),dent=ss(.834f,.04f,length);
                float tilt=amount*(rim*2.44f-dent*4.79f)*(1-.327f*a);
                V uv(a*il*dir.x+b*dir.z, a*il*dir.z-b*dir.x,dent);
                V& line=imprint(i,j);
                if(line.z<=uv.z*amount+.051f){
                    line=V(uv.x*tilt,uv.y*tilt,amount*(dent*.83f-.144f*rim));
                }
            }
        }
    }
    void history(float s){
        auto&steps=tracks();
        for(auto&a:steps){
            if(a.time>s)break;
            float age=s-a.time;if(age>39.4f)continue;
            float amount=a.depth*ss(0,.062f,age)*ss(39.4f,21.f,age);
            if(s>16.3f&&a.time<16.3f)amount*=1-ss(-3.f,1.f,a.p.z);
            if(s>68.4f&&a.time<68.4f&&a.p.x< -7)amount*=1-ss(-3.f,.35f,a.p.z);
            if(s>78&&a.time<78)amount*=ss(87,79,s);
            if(amount>.015f)dimple(a.p,a.dir,a.width,amount);
        }
        if(s<16.8f){
            for(int i=0;i<104;i++){
                float a=TAU*i/104;
                V p=V(-10,0,2.85f)+horizon(a)*(1.208f+.016f*sinf(a*8));
                dimple(p,horizon(a+PI/2),.096f,.75f*ss(16.8f,8.f,s),1.13f);
            }
        }
        if(s>17.45f&&s<55){
            float amount=ss(17.46f,18.21f,s)*ss(55,43,s);
            for(int i=0;i<42;i++){
                float u=i/42.f;
                V p=V(9.851f+1.337f*u,0,2.21f-2.63f*u);
                dimple(p,un(V(.39f,0,-1)),.346f-.087f*u,amount*(.64f+.08f*sinf(7*u)));
            }
        }
        if(s>63.03f){
            for(int i=0;i<100;i++){
                float a=TAU*i/100;
                V p=V(-13.72f,0,.05f)+horizon(a)*(1.151f+.018f*sinf(a*11));
                dimple(p,horizon(a+PI/2),.104f,.71f*ss(62.98f,63.37f,s)*ss(72.51f,67.93f,s),1.15f);
            }
        }
    }
    inline V read(float x,float z)const{
        x=(x+Ox)*R;z=(z+Oz)*R;
        if(x<.5f||x>=W-1.1f||z<.5f||z>=H-1.1f)return 0;
        return imprint.sample(x,z);
    }
};
}
