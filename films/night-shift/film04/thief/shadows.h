#pragma once
#include "beats.h"
#define surfShade shoreShade
#include "../shore/surf_atmosphere.h"
#undef surfShade

namespace thief {
// All penumbrae lie on the beach plane. Projection back up the sunbeam in
// get() keeps the broken primaries in register across sand, crab and shell.
// The shoulder is slow. Individual primaries fan, twist and lag the wrist.
struct FlyingShade : wash::Canopy {
    bool active=false;
    float opacity=1;
    void reset(){
        active=false;
        light.w=W;light.h=H;light.a.assign(W*H,1.f);
    }
    void sweep(float s,float beat,V p,V right,float rate,float twist,float length=1.f){
        float t=(s-beat)*rate;
        if(abs(t)>.46f)return;
        active=true;
        float phase=ss(-.4f,.4f,t);
        V across=turn(right,Y,twist+.29f*(phase-.5f));
        V row=cross(across,Y);
        V wrist=p+across*(32.1f*t+3.8f*t*t)+row*(6.33f-1.47f*cosf(6.7f*t));
        float alpha=.922f+.066f*phase;
        for(int i=0;i<10;i++){
            float q=i/9.f,drag=(.13f+.13f*phase)*sq(q);
            float arc=.65f+.26f*sinf(5.86f*t+.31f*i);
            V joint=wrist+across*((q-.5f)*4.03f)+row*(.61f*sq(q));
            float fan=(q-.5f)*(8.21f+2.37f*arc);
            float aft=length*(6.87f+2.69f*sinf(q*2.27f+.25f)-1.04f*sq(q)+.37f*noise(i,12.6f));
            V tip=wrist+across*(fan-1.71f*q+drag*t*8.13f)+row*(-aft-.49f*sinf(q*PI+3.21f*t));
            float vane=(.858f-.237f*q)*(.97f+.07f*cosf(t*9.f+i*.91f));
            blade(joint,tip,vane,(-.44f+.06f*i+.19f*arc)*length,.244f+.087f*q,alpha);
            V side=un(cross(tip-joint,Y));
            // The strong leading vane keeps its shape as the trailing one opens.
            blade(joint+side*.12f,tip+side*.06f,vane*.74f,(-.61f+.053f*i+.19f*arc)*length,.277f,alpha);
        }
        V mid=wrist+row*2.66f;
        leaf(mid.x,mid.z,row.x,row.z,5.29f,3.36f,.979f,.611f);
        mid+=row*5.01f-across*1.049f;
        leaf(mid.x,mid.z,row.x,row.z,7.041f,3.87f,.99f,.712f);
    }
    void cover(float s,float arrives,float settles,float shakes,float leaves,V p,V right){
        if(s<=arrives||s>=leaves)return;
        active=true;
        float t=ss(arrives,settles,s)*ss(leaves,shakes,s);
        float hold=ss(settles,shakes,s);
        V row=cross(right,Y);
        V q=p-right*(12.01f-11.08f*t+.187f*sinf(s*7.23f))+row*(.884f-.312f*hold);
        V v=turn(row,Y,.39f-.19f*t);
        // Just the outer curve of the near shoulder, then a long folded neck.
        V c=q+row*2.f-right*2.31f;
        leaf(c.x,c.z,v.x,v.z,8.22f,4.221f,.711f,1.062f);
        c=q+row*.67f-right*1.83f;
        leaf(c.x,c.z,right.x,right.z,4.48f,2.33f,.792f,.708f);
        c=q+right*.873f-row*.733f;
        leaf(c.x,c.z,row.x,row.z,1.856f,1.521f,.687f,.447f);
    }
    void prepare(float s){
        if(!((s>4.2f&&s<7.54f)||(s>60.03f&&s<61.3f)||(s>66.65f&&s<71.36f))){
            active=false;return;
        }
        reset();
        opacity=s>58.f&&s<64.f?queuework::pulse(s,60.232f,60.333f,61.052f,61.164f):1.f;
        V p=V(-9.64f,0,.58f);
        sweep(s,4.75f,p,flank,1.13f,-.197f);
        sweep(s,5.33f,p+flank*.041f,flank,1.37f,.482f,.898f);
        cover(s,5.573f,6.142f,6.517f,7.171f,miss(),flank);
        sweep(s,60.688f,{-11.79f,0,-.19f},X,.792f,.247f,.841f);
        sweep(s,67.422f,{-15.19f,0,1.82f},back,1.34f,-.29f);
        cover(s,67.374f,68.092f,69.631f,70.763f,V(-14.97f,0,1.51f),back);
        sweep(s,70.21f,{-13.51f,0,2.31f},-back,1.278f,.796f,.811f);
    }
};
inline FlyingShade flight;
}
inline float surfShade(V p,float s){
    // The breaker in the first version cast a separate, broad darkening.
    // Here the shorebird is the only large object between us and the sun.
    float a=shoreShade(p,0);
    if(!thief::flight.active)return a;
    return a*mix(1.f,thief::flight.get(p,0),thief::flight.opacity);
}
