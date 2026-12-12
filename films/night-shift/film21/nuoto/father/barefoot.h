#pragma once
#include "atelier.h"
#include "sole.h"
namespace father {
inline void Maker::bareFoot(int side)const{
    const Sole& l=f.foot(side);
    float s=side;
    const auto& H=l.boot;SoleForm shoe{H,s};
    surface(res(35,13),res(51,16),[&](float u,float v){
        return shoe.point(tau*u,lerp(-70.f,172.f,v));
    },[&](float u,float v,int i,int j){
        float a=tau*u,h=sinf(a),x=cosf(a),z=lerp(-70.f,172.f,v);
        C tone=mix(V(196,125,90),V(216,151,119),.66f*step(.13f,-.61f,h));
        tone=mix(tone,V(168,85,64),(.31f*g(z,-41,34)+.23f*g(z,128,24))*step(.0f,-.61f,h));
        tone=mix(tone,V(211,147,106),.37f*g(x,-.31f,.43f)*g(z,73,41));
        return M(tone*(.984f+.031f*noise(i,j,374)),SKIN);
    },.041f,true,side<0);
    if(lod>=1){
        for(int j=0;j<4;j++){
            auto tendon=[&](float u,float k){
                float x=-20.6f+11.8f*j+(j-1.6f)*6.f*u;
                float z=57.f+89.f*u;
                return shoe.top(x+k,z,.00034f+.00061f*sinf(u*pi));
            };
            seam([&](float u){return tendon(u,0);},17,.00076f,fade(flesh,honey,.71f));
            seam([&](float u){return tendon(.06f+.86f*u,1.23f);},17,.00042f,fade(flesh,sienna,.41f));
        }
        for(int j=0;j<4;j++)seam([&](float u){
            float x=-24.f+43.f*u,z=45.f+3.93f*j+3.4f*sinf(pi*u);
            return shoe.top(x,z,.00033f);
        },17,.00031f,M(161,91,63,SKIN));
    }
    for(int k=0;k<5;k++){
        auto T=SoleForm::toes[k];
        surface(res(k?17:23,8),res(k?15:21,7),[&](float u,float v){
            return shoe.digit(k,tau*u,v);
        },[&](float u,float v,int i,int j){
            float q=step(.36f,.71f,v);
            C tone=mix(V(203,134,96),V(198,108,79),.67f*q);
            tone=mix(tone,V(218,141,105),.71f*step(.24f,-.72f,sinf(u*tau)));
            return M(tone,SKIN);
        },.049f,true,side<0);
        if(!lod&&k>0)continue;
        auto bed=[&](float u,float v){
            float a=lerp(.877f,2.238f,u),q=2*u-1;
            float dr=lerp(.68f,.947f,v)-.032f*sq(q)+.051f*sq(q)*(1-v);
            return shoe.digit(k,a,dr,.00044f+.00042f*sinf(v*pi));
        };
        patch(res(9),res(7),bed,M(211,151,115,SKIN),.051f);
        seam([&](float u){return bed(u,.91f)+H.y*.00013f;},11,k?.0004f:.00059f,M(234,197,153,IVORY));
        seam([&](float u){return bed(u,.046f)+H.y*.00008f;},10,.00034f,M(163,91,69,SKIN));
        for(int fold:{0,1})seam([&](float u){
            return shoe.digit(k,lerp(.62f,2.56f,u),.49f+.073f*fold+.021f*sinf(pi*u),.00041f);
        },9,.00032f,fold?M(185,111,78,SKIN):M(153,78,54,SKIN));
    }
    if(lod==3){
        Random rnd(side+1982);
        for(int i=0;i<67;i++){
            float x=rnd(-35.f,24.f),z=rnd(40.f,114.f),r=rnd(.00011f,.00022f);
            V b=shoe.top(x,z,.00034f),e=shoe.top(x+rnd(-2.1f,1.3f),z+rnd(-7.f,-2.f),.00049f);
            cord(b,mix(b,e,.36f)+H.y*.0017f,mix(b,e,.71f)+H.y*.00191f,e,r,.00006f,
                 fade(umber,M(175,132,96,HAIR),rnd(.34f,.91f)),4);
        }
    }
}
} // namespace father
