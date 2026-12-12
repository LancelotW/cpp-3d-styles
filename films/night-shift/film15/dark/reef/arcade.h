#pragma once
#include "bone.h"

namespace reef {
inline Ring ribSection(const Pose&p,int i,float u,int side){
    auto f=ribFrame(p,i,u,side);
    float age=exposed(p);
    float q=1+(h(i,side,482)-.5f)*.124f;
    float tip=ss(.004f,.044f,u)*ss(.991f,.969f,u);
    float swell=1.f+.091f*cosf(u*19.62f+i*3.17f)+.045f*sinf(u*42.f+i*1.843f);
    float tubercle=gaussian((u-.074f)*29.41f);
    float root=gaussian((u-.026f)*27.14f);
    float neck=1+.19f*tubercle-.282f*root;
    float loss=1-.137f*age*ss(.73f,.98f,u);
    float cap=.81f+.19f*tip;
    float rim=1+.119f*ss(.77f,.924f,u);
    return {f.p,f.l,f.n,f.w*q*swell*neck*rim*loss*cap,f.r*cap*loss*(1+.133f*tubercle),1-.52f*gaussian((u-focusU)*14.f)};
}
inline V archPoint(const Pose&p,int i,float u,float theta,int side=-1){
    auto f=ribSection(p,i,u,side);
    float x=cosf(theta),y=sinf(theta);
    return f.p+f.l*(x*f.a)+f.n*(y*f.b);
}
inline V archNormal(const Pose&p,int i,float u,float theta,int side=-1){
    auto f=ribSection(p,i,u,side);
    return un(f.l*(cosf(theta)*f.b)+f.n*(sinf(theta)*f.a));
}
inline void ribs(Scene&s){
    auto&p=s.pose;
    for(int side:{-1,1})for(int i=0;i<14;i++){
        int id=(side<0?129:378)+i;
        bool close=s.shot==dark::VAULT||(s.shot==dark::PARISH&&i>=4&&i<=12);
        bool hero=side<0&&i==focusArch&&s.shot==dark::VAULT;
        V look=rib(p,i,.49f,side);
        if(!near(s,look,1.774f))continue;
        int steps=hero?186:close?66:s.shot==dark::CITY?34:48;
        int sides=hero?38:close?17:11;
        auto fracture=[&](float from,float to,bool split){
            vector<Ring>mesh;
            int n=max(4,int((to-from)*steps)+1);
            mesh.reserve(n+1);
            for(int j=0;j<=n;j++){
                float u=mix(from,to,float(j)/n);
                auto R=ribSection(p,i,u,side);
                if(split){
                    float start=ss(.754f,.96f,p.loss);
                    float w=ss(.14f,0.f,min(u-from,to-u));
                    R.rough+=w*start*1.481f;
                    R.a*=1-.19f*w*start;
                }
                mesh.push_back(R);
            }
            loft(s,mesh,sides,bone(id,arch,hero?1.09f:.997f),id,.045f,true,true,split);
        };
        bool snap=fractured(i,side);
        if(snap){
            float cut=breakAt(i,side);
            float open=ss(.611f,.935f,p.loss);
            float top=cut-.0017f-.034f*open;
            fracture(0,top,true);
            vector<Ring>loss;
            for(int j=0;j<=steps/2;j++){
                float u=mix(cut+.0017f+.011f*open,1.f,float(j)/(steps/2));
                auto R=ribSection(p,i,u,side);
                loss.push_back(R);
            }
            loft(s,loss,sides,bone(id+76,arch,.919f),id+76,.072f,true,true,true);
        }else fracture(0,1,false);
        auto f=ribFrame(p,i,.079f,side);
        if(!tipped(i,side)&&!(old(p)>.5f&&((side<0&&i==2)||(side>0&&i==6)))){
            auto m=bone(id,collar,.879f);
            V q=vertebra(p,7+i);
            V tub=f.p+f.n*.018f;
            V root=q+f.l*.018f+V(0,.029f,side*.069f);
            limb(s,root,tub,X,.048f,.043f,id+2573,close?8:6,.73f,collar,.879f);
            s.ball(tub,f.l*.052f,f.t*.053f,f.n*.047f,m,close?10:7,5);
        }
    }
}
}
