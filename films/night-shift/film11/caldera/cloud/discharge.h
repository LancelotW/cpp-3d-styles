#pragma once
#include "fountain.h"
namespace vesuvio {
// Two discharges, separated by three exposures. The first is largely
// inside the column. The return stroke follows it part of the way before
// running along the horizontal boundary beneath the overshoot.
struct Discharge {
    static constexpr V first[]={{-113,2891,135},{323,2641,-538},{512,2397,-818},
        {551,2174,-1163},{787,2121,-1235},{894,1826,-1035},{1073,1761,-813},
        {1372,1897,-841},{1770,2451,-536},{1984,2861,317}};
    static constexpr V second[]={{787,2121,-1235},{748,1953,-1208},{510,1904,-1002},
        {286,1663,-757},{-276,2013,-274},{-586,1936,363}};
    static float shine(V p,V a,V b) {
        V d=b-a,r=p-a;
        float w=sat(dot(r,d)/len2(d));
        return 1.f/(1.f+len2((r-d*w)*.00428f));
    }
    static float irradiance(V p,float s){
        float up=shine(p,first[0],first[2]);
        float bow=max(shine(p,first[2],first[5]),shine(p,first[5],first[7]));
        float far=shine(p,first[7],first[9]);
        float main=max(max(bow,up),far);
        float recoil=max(shine(p,second[0],second[3]),shine(p,second[3],second[5]));
        float a=spark(s,54.458333f,.056f),b=spark(s,54.583333f,.044f);
        return main*(a+.191f*b)+.721f*recoil*b;
    }

    template<class Medium> struct Shutter {
        const Medium& gas;
        Frame& film;
        const Mask& wall;
        const Camera& c;
        float scale;
        Shutter(const Medium& gas,Frame& f,const Mask& wall):
            gas(gas),film(f),wall(wall),c(gas.day.cam),scale(c.w/1998.f){}
        // Integrate a subpixel luminous thread through the foreground ash
        // to the camera. Core and glow share the same depth and cover.
        void expose(V a,V b,float power)const {
            a+=vent;b+=vent;
            V mid=(a+b)*.5f-c.p;
            V x=c.project(a),y=c.project(b);
            float d=len(mid);
            if(x.z<0||y.z<0||d<=.001f)return;
            float visibility=gas.ray(mid/d,d,int(x.x),int(x.y)).w;
            float energy=power*(max(0.f,visibility-.0063f))*expf(-d*.000084f);
            if(energy<.00016f)return;
            V delta=V(x.x-y.x,x.y-y.y,0);
            float l2=len2(delta);
            if(l2<.0001f)return;
            float r0=.319f+.294f*scale,r1=.326f+2.068f*scale;
            float rad=ceilf(2.3f*r1);
            int x0=max(0,int(min(x.x,y.x)-rad)),x1=min(c.w-1,int(max(x.x,y.x)+rad));
            int y0=max(0,int(min(x.y,y.y)-rad)),y1=min(c.h-1,int(max(x.y,y.y)+rad));
            float length=sqrtf(l2);
            float l0=energy*scale*min(1.f,length/r0)/r0;
            float l1=energy*scale*min(1.f,length/r1)/r1;
            for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
                if(wall(i,j)<d)continue;
                V p(i+.5f-y.x,j+.5f-y.y,0);
                float along=dot(p,delta)/l2;
                float a=clip(along,0,1);
                float d2=len2(p-a*delta);
                float w=(along<0||along>1)?.52f:1.f;
                float v0=w*l0*expf(-d2/(r0*r0));
                float v1=w*l1*expf(-d2/(r1*r1));
                film.color(i,j)+=V(1.f,.918f,1.06f)*v0+V(.146f,.213f,.41f)*v1;
            }
        }
        void fracture(V a,V b,int n,float power,U seed,int branch=0)const{
            if(n<=0){expose(a,b,power);return;}
            RNG r(seed);
            float s=len(b-a);
            V u=un(b-a),v=ortho(u),w=cross(u,v);
            float along=r(.32f,.677f);
            V p=mix(a,b,along)+(v*r(-1,1)+w*r(-1,1))*(s*.195f);
            float drift=r(.83f,1.052f);
            fracture(a,p,n-1,power,mixhash(seed+14),branch);
            fracture(p,b,n-1,power*drift,mixhash(seed-37),branch);
            if(branch<2&&s>57.f&&r.test(.159f)){
                V edge=u*r(.047f,.671f)+v*r(-.46f,.52f)+w*r(-.48f,.31f);
                V end=p+edge*(s*1.491f);
                fracture(p,end,n-1,power*.237f,mixhash(seed-56536),branch+1);
            }
        }
        void open()const{
            float s=gas.day.time;
            float pulse=spark(s,54.458333f,.026f);
            float turn=spark(s,54.583333f,.022f);
            if(pulse>.017f||turn>.122f){
                for(int i=1;i<10;i++){
                    float power=(pulse+(i<5?.412f:.21f)*turn)*1.983f;
                    fracture(first[i-1],first[i],5,power,key(i,130322));
                }
            }
            if(turn>.013f){
                for(int i=1;i<6;i++)
                    fracture(second[i-1],second[i],5,1.51f*turn,key(i,13813));
            }
        }
    };
};
}
