#pragma once
#include "trades.h"
namespace capua {
inline V breeze(const Stage&g,V p,float strength){
    float a=.75f*g.s+.61f*p.x+.33f*p.z+.87f*p.y;
    float b=1.77f*g.s+.47f*p.z+.94f*p.y;
    V drift=V(sinf(a)+.51f*sinf(b),.051f*cosf(1.59f*a),.27f*sinf(.81f*b))*strength*gale(g);
    if(g.shot==SURGE){
        float wind=gust(g,p);
        float twist=sinf(9.73f*g.s+.42f*p.x+.927f*p.z);
        drift+=V(4.41f+2.16f*twist,-3.31f+1.47f*twist,-18.36f)*strength*wind;
    }
    return drift;
}
inline void tangle(Stage&g,V p,V radius,V colour,int id,int bunch,int thorn=0){
    RNG r(key(id,73));
    for(int i=0;i<bunch;i++){
        float alpha=i*2.3999632f+r(-.39f,.39f);
        float low=r(-.68f,.75f);
        V dir=horizon(alpha)*sqrtf(1-low*low)+Y*low;
        V nose=p+radius*dir*r(.59f,1.23f);
        V side=radius*horizon(alpha+PI*.5f)*r(.126f,.411f);
        V high=radius*(Y+dir*.21f)*r(.16f,.52f);
        V near=mix(p,nose,.34f);
        V normal=un(dir+Y*.32f);
        M leaf(colour*r(.58f,1.29f),TWIG,id+i);
        g.smooth(near-side,nose+side,nose+high,normal,dir,un(dir+Y),leaf);
        if(thorn)g.smooth(near-side,nose+side,near-high*.37f,normal,dir,un(dir-Y*.51f),leaf);
    }
}
#include "pine.h"
#include "olea.h"
inline void olive(Stage&g,V foot,float H,int id,int lod=1){
    RNG r(key(id,33));
    int limbs=lod==2?9:lod==1?7:4;
    V split=foot+V(r(-.041f,.081f),r(.21f,.39f),r(-.048f,.056f))*H;
    if(lod>=2){detailedOlive(g,foot,split,H,id);return;}
    M bark(rgb(117,98,76),TRUNK,id);
    g.cyl(foot-Y*.319f,split,.043f*H,bark,lod?9:4,.021f*H,false);
    for(int b=0;b<limbs;b++){
        float dir=b*2.399963f+r(-.517f,.561f);
        V out=horizon(dir),side=horizon(dir+PI*.5f);
        V end=foot+out*r(.23f,.487f)*H+Y*r(.64f,1.06f)*H;
        V elbow=mix(split,end,r(.36f,.674f))+side*r(-.143f,.142f)*H;
        if(lod){
            g.cyl(split,elbow,H*.021f,bark,5,H*.012f,false);
            g.cyl(elbow,end,H*.014f,bark,5,H*.008f,false);
        }else g.wire(split,end,H*.024f,bark);
        V colour=rgb(104,121,73)*r(.711f,1.12f);
        {
            V s=end+breeze(g,end,H*.0069f);
            V extent=V(.277f,r(.144f,.281f),.244f)*H;
            tangle(g,s,extent,colour,id*59+b,lod?121:27,lod);
            if(lod)g.oval(s,X*extent.x*.759f,Y*extent.y*.768f,Z*extent.z*.79f,M(colour*.798f,TWIG,id),5,4);
        }
    }
}
inline void hedge(Stage&g,V a,V b,float H,int seed){
    RNG r(key(seed,83));
    int n=max(2,int(len(a-b)/.43f));
    for(int i=0;i<n;i++){
        V p=mix(a,b,(i+.5f)/n)+Y*(H*.41f);
        V e=V(r(.416f,.621f),H*r(.42f,.617f),r(.31f,.62f));
        g.oval(p,X*e.x,Y*e.y,Z*e.z,M(leaf(seed)*r(.768f,.961f),LEAF,seed),5,3);
        tangle(g,p,e*1.2f,leaf(seed+1),seed*801+i,21);
    }
}
}
