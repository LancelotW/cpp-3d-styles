#pragma once
#include "hills.h"
#include "charge.h"
#include "fallout.h"
struct Weather:vesuvio::Day{
    vesuvio::Dome vault;
    vesuvio::Shore range;
    vesuvio::Fog ash;
    vesuvio::Fallout wake;
    explicit Weather(const Stage& g):Day(g),vault(*this),range(*this),ash(*this,g),wake(*this,ash){}
    inline V sky(V unitDir)const{
        V outside=range.trace(unitDir,vault.get(unitDir));
        return ash.reflected(cam,unitDir,outside);
    }
    void composite(Frame& frame)const{
        for(int y=0;y<frame.h;y++)for(int x=0;x<frame.w;x++){
            float z=frame.z(x,y);
            V d=cam.ray(x+.5f,y+.5f);float k=len(d);d=d/k;
            float depth=z>=FAR-.01f?FAR:k*z;
            V c;
            if(z>=FAR-.01f)c=range.trace(d,vault.get(d),&depth);
            else{
                c=path(frame.color(x,y),depth,d);
                if(depth>345.f&&d.y<.32f){
                    float terrain=FAR;
                    V far=range.trace(d,vault.get(d),&terrain);
                    if(terrain<depth-.01f){
                        c=far;depth=terrain;
                    }
                }
            }
            if((shot==COAST||shot==TREE)&&depth>=FAR-.01f){
                c=vault.streamers(*this,x+.5f,y+.5f,d,c);
                if(shot==COAST||shot==TREE)c+=vault.photosphere(*this,d);
            }
            if(shot==TREE&&depth>334.f&&depth<11500.f){
                V land=cam.p+d*depth;
                float near=ash.umbra.at(land);
                float transit=ss(2190.f,3520.f,land.z);
                float dark=1.f-mix(near,ash.shadow(land),transit);
                float obscure=dark*ss(334.f,1190.f,depth);
                float opened=ss(640.f,6120.f,depth);
                c*=V(1.f)-V(.669f,.594f,.449f)*(obscure*(1.f-.26f*opened));
                c+=V(.022f,.027f,.036f)*(obscure*opened);
                float sediment=ss(50.21f,56.94f,time)*ss(483.f,6100.f,depth);
                c*=mix(V(1.f),V(.813f,.751f,.699f),sediment);
            }
            if(shot==TREE)c=wake.over(x+.5f,y+.5f,depth,c);
            frame.color(x,y)=ash.over(x+.5f,y+.5f,depth,c);
        }
        if(shot==TREE&&flash>.028f)vesuvio::Leader(*this,ash,frame).draw();
    }
};
