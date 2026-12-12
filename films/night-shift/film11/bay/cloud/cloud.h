#pragma once
#include "hills.h"
#include "charge.h"
#include "fallout.h"
struct Weather:vesuvio::Day{
    vesuvio::Dome vault;
    vesuvio::Shore range;
    vesuvio::Fog ash;
    vesuvio::Fallout wake;
    explicit Weather(const Stage& g):Day(g),vault(*this),range(*this),ash(*this),wake(*this,ash){}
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
                if(shot==COAST)c+=vault.photosphere(*this,d);
            }
            if(shot==TREE&&depth>2750.f&&depth<11500.f){
                float obscure=1.f-ash.shadow(cam.p+d*depth);
                c*=V(1.f)-V(.422f,.368f,.288f)*obscure;
            }
            if(shot==TREE)c=wake.over(x+.5f,y+.5f,depth,c);
            frame.color(x,y)=ash.over(x+.5f,y+.5f,depth,c);
        }
        if(shot==TREE&&flash>.028f)vesuvio::Leader(*this,ash,frame).draw();
    }
};
