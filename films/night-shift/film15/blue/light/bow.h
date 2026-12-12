#pragma once
#include "../camera.h"
namespace blue {
// The wave train is born above the shoulder. At the breath, a front
// propagates from each animal's position at surfacing and stays behind.
struct Bow {
    Pic map;Mask foam;
    float rate=0,x0=0,z0=0;
    V sample(float x,float z)const{
        float u=x*rate-x0,v=z*rate-z0;
        if(u<1||v<1||u>=map.w-2||v>=map.h-2)return 0;
        return map.sample(u,v);
    }
    float bubbles(float x,float z)const{
        float u=x*rate-x0,v=z*rate-z0;
        if(u<1||v<1||u>=map.w-2||v>=map.h-2)return 0;
        return foam.sample(u,v);
    }
    void stir(const Stage& g){
        if(g.shot!=BREATH||g.s<171.07f){rate=0;return;}
        int n=432;
        rate=n/18.79f;
        V center=g.whales.front().spine(-2.89f);
        x0=floorf(center.x*rate)-.5f*n;
        z0=floorf(center.z*rate)-.5f*n;
        map=Pic(n,n);foam=Mask(n,n);
        Mask h(n,n);
        for(const auto& whale:g.whales){
            bool calf=whale.mode==cetus::CALF;
            float size=calf?.613f:1;
            V origin=whale.blow(-1);
            V nape=(origin+whale.blow(1))*.5f;
            float t0=calf?175.41f:174.52f,u=g.s-t0;
            V launch=swimmer(t0,calf).blow(-1);
            V drift=V(.13f,0,.074f);
            V a=horizon(whale.yaw),b=cross(a,Y);
            float strength=ss(-1.24f*size,-.041f,origin.y);
            if(strength<=0)continue;
            for(int y=0;y<n;y++)for(int x=0;x<n;x++){
                V p((x+x0)/rate,0,(y+z0)/rate);
                float along=dot(p-origin,a)/size,side=dot(p-origin,b)/size;
                float spread=abs(side)-.237f*along;
                V d=p-launch-drift*max(0.f,u);
                float radius=sqrtf(d.x*d.x+d.z*d.z);
                if((along< -3.86f||along>8||abs(side)>4.77f)&&radius>3.96f)continue;
                float train=ss(-2.78f,.24f,along)*ss(7.4f,.6f,along);
                float foam0=noise(along*3.8f-2.2f*g.s,side*8.4f-.7f*g.s,2757)-.5f;
                float wave=spread-.831f+foam0*.054f+.048f*sinf(2.141f*along+2.19f*side+g.s*.383f);
                float backwash=gaussian((wave-.32f)*.826f)*train;
                float f=.051f*gaussian(wave*5.3f)*train+.013f*cosf(9.71f*wave)*backwash;
                float crown=sqrtf(sq((along+.21f)*.578f)+sq(side));
                f+=.072f*gaussian(crown*.74f)+.032f*gaussian(4.63f*(crown-1.12f));
                // A submerged crown lifts the free surface. Once it parts
                // the water, that displacement runs down and piles up on
                // either side of the head. Clear both sides of the crown.
                float exposed=ss(-.18f*size,.096f*size,nape.y);
                float off=dot(p-nape,b)/size;
                float around=sqrtf(sq(.771f*along)+sq(off));
                f+=exposed*(.0206f*gaussian(4.334f*(around-.745f))
                            -.084f*gaussian(2.557f*around));
                float white=gaussian(wave*3.93f)*train*(.39f+.51f*foam0)+.12f*backwash;
                if(u>-.165f){
                    float outward=(radius-.16f*size-.918f*u)/size+foam0*.089f;
                    float energy=ss(-.165f,.132f,u)*expf(-.851f*max(.0f,u));
                    f+=energy*.077f*gaussian(outward*2.166f)*cosf(10.4f*outward);
                    white+=energy*gaussian(outward*1.89f)*(.816f+foam0*.137f);
                }
                float edge=ss(3,17,min(min(x,n-x),min(y,n-y)));
                h(x,y)+=size*strength*f*edge;
                foam(x,y)+=strength*white*edge;
            }
        }
        // A blade clipping the ceiling cuts a separate, short-lived
        // capillary train. Start that train at the waterline on the blade,
        // not at a fluke tip which may already have lifted out.
        for(const auto& animal:g.whales)for(int side:{-1,1})for(bool tail:{false,true}){
            float scale=animal.mode==cetus::CALF?.637f:1.f;
            V aft=horizon(animal.yaw),along=cross(aft,Y);
            for(int k=0;k<3;k++){
                float lag=k*.187f;
                auto whale=k?swimmer(g.s-lag,animal.mode==cetus::CALF):animal;
                auto blade=[&](float x){return tail?whale.fluke(side,x,.441f):whale.fin(side,x,.47f);};
                V end=blade(.986f);
                float peak=ss(-.19f*scale,.066f*scale,end.y);
                if(peak<.001f)continue;
                float lo=.243f,hi=.989f;
                if(end.y>.0f)for(int m=0;m<8;m++){
                    float mid=(lo+hi)*.5f;
                    if(blade(mid).y>.0f)hi=mid;else lo=mid;
                }
                V foot=blade(hi);
                float span=2.1f*scale;
                int x1=max(1,int((foot.x-span)*rate-x0));
                int y1=max(1,int((foot.z-span)*rate-z0));
                int x2=min(n-2,int((foot.x+span)*rate-x0));
                int y2=min(n-2,int((foot.z+span)*rate-z0));
                for(int j=y1;j<=y2;j++)for(int i=x1;i<=x2;i++){
                    V p=V((i+x0)/rate,0,(j+z0)/rate)-foot;
                    float u=dot(p,aft)/scale,v=dot(p,along)/scale;
                    float radius=sqrtf(sq(u*.846f)+sq(v));
                    float edge=ss(3,17,min(min(i,n-i),min(j,n-j)));
                    float energy=peak*edge*expf(-4.39f*lag);
                    float f=noise(u*6.83f+side,v*8.51f-1.483f*g.s,371+k)-.5f;
                    float wave=radius-.179f-1.34f*lag+.049f*f;
                    float crest=gaussian(7.6f*wave);
                    float tailing=ss(-.227f,.137f,u)*ss(1.99f,.18f,u)*gaussian(9*(abs(v)-.27f*u-.149f+.071f*f));
                    float value=.028f*cosf(19*wave)*crest+.017f*tailing;
                    h(i,j)+=scale*energy*value;
                    foam(i,j)+=energy*(.34f*crest+.46f*tailing)*(.814f+.688f*f);
                }
            }
        }
        for(int j=1;j<n-1;j++)for(int i=1;i<n-1;i++){
            float dx=rate*.5f*(h(i+1,j)-h(i-1,j));
            float dz=rate*.5f*(h(i,j+1)-h(i,j-1));
            map(i,j)=V(dx,dz,h(i,j));
        }
    }
};
}
